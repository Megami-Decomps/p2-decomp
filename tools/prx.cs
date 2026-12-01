// ELF and PSP PRX tool of the build (configure.cs publishes it as tools/bin/prx, native AOT).
//
//     prx relocate PRX OUT         the PRX loaded at Base with its relocations applied (build/GAME/target.bin)
//     prx write ELF MAP SPEC OUT   the PSP PRX for a linked ELF (see WritePrx)
//     prx check GAME               build/GAME/GAME.elf against the original: section layout, entry, relocated
//                                  image; writes build/GAME/check.txt on a match, else reports the differences
//                                  and exits 1
//     prx check-prx GAME           build/GAME/EBOOT.elf against the original byte for byte; writes
//                                  build/GAME/prx_check.txt on a match, else reports where they differ
//
// For the maintainers' tools, as TSV with hex numbers (see Dump):
//     prx sections FILE            section headers
//     prx segments FILE            program headers
//     prx symbols FILE             defined, named symbols
//     prx relocs FILE              relocation tables of loaded sections, in table order
//     prx spec PRX                 config/<game>/prx.txt without the .rel.text moves
//     prx order-text FILE RELOCS   per "START END" line on stdin, the relocations of RELOCS in that range
//                                  in the order Sony as writes them (RELOCS "-": stdin up to an empty line)

using System.Buffers.Binary;
using System.Text;
using System.Globalization;

const uint Base = 0x08804000;   // where the build links the image

try
{
    if (args.Length == 5 && args[0] == "write")
    {
        var spec = PrxSpec.Read(File.ReadAllText(args[3]));
        var objects = Prx.ReadMapObjects(File.ReadAllBytes(args[2]));
        File.WriteAllBytes(args[4], Prx.WritePrx(new Elf(File.ReadAllBytes(args[1])), spec, Base, objects));
        return 0;
    }
    if (args.Length == 3 && args[0] == "relocate")
    {
        File.WriteAllBytes(args[2], Image.Relocate(new Elf(File.ReadAllBytes(args[1])), Base).Memory);
        return 0;
    }
    if (args.Length == 2 && args[0] == "check")
        return Check.CheckElf(args[1], Base);
    if (args.Length == 2 && args[0] == "check-prx")
        return Check.CheckPrx(args[1]);
    if (args.Length == 2 && args[0] is "sections" or "segments" or "symbols" or "relocs" or "spec")
    {
        var elf = new Elf(File.ReadAllBytes(args[1]));
        var output = new StringBuilder();
        switch (args[0])
        {
            case "sections": Dump.WriteSections(output, elf); break;
            case "segments": Dump.WriteSegments(output, elf); break;
            case "symbols": Dump.WriteSymbols(output, elf); break;
            case "relocs": Dump.WriteRelocs(output, elf, Base); break;
            case "spec": Dump.WriteSpec(output, elf); break;
        }
        Console.Out.Write(output);
        return 0;
    }
    if (args.Length == 3 && args[0] == "order-text")
        return Dump.OrderText(new Elf(File.ReadAllBytes(args[1])), args[2] == "-" ? Dump.ReadRows() : File.ReadAllText(args[2]), Base);
}
catch (Exception e) when (e is IOException or InvalidDataException or KeyNotFoundException)
{
    Console.Error.WriteLine($"prx: {e.Message}");
    return 1;
}
Console.Error.WriteLine("usage: prx relocate PRX OUT | prx write ELF MAP SPEC OUT | prx check GAME | prx check-prx GAME\n" +
                        "       prx sections|segments|symbols|relocs FILE | prx spec PRX | prx order-text FILE RELOCS");
return 2;

record Section(string Name, uint Type, uint Flags, uint Addr, uint Offset, uint Size, uint Link, uint Info, uint Align,
               uint Entsize)
{
    public const uint Nobits = 8, Rel = 9, PspRel = 0x700000A0, Alloc = 2;
    public bool IsAlloc => (Flags & Alloc) != 0;
    public bool HasBytes => Type != Nobits;
}

record Segment(uint Type, uint Offset, uint Vaddr, uint Filesz, uint Memsz);

class Elf
{
    public const uint PtLoad = 1;
    public readonly byte[] Data;
    public const ushort EtPspPrx = 0xFFA0;
    public readonly uint Entry, Flags, Phoff, Shoff;
    public readonly ushort Type, Phnum, Phentsize, Shnum;
    public readonly List<Segment> Segments = new();
    public readonly List<Section> Sections = new();

    public Elf(byte[] data)
    {
        Data = data;
        if (data.Length < 52 || data[0] != 0x7F || data[1] != 'E' || data[2] != 'L' || data[3] != 'F')
            throw new InvalidDataException("not an ELF file");
        Type = U16(16);
        Entry = U32(24);
        Phoff = U32(28);
        Shoff = U32(32);
        Flags = U32(36);
        Phentsize = U16(42);
        Phnum = U16(44);
        Shnum = U16(48);
        int shentsize = U16(46), shstrndx = U16(50);
        for (int i = 0; i < Phnum; i++)
        {
            int p = (int)Phoff + i * Phentsize;
            Segments.Add(new Segment(U32(p), U32(p + 4), U32(p + 8), U32(p + 16), U32(p + 20)));
        }
        uint names = Shnum > 0 ? U32((int)Shoff + shstrndx * shentsize + 16) : 0;
        for (int i = 0; i < Shnum; i++)
        {
            int s = (int)Shoff + i * shentsize;
            Sections.Add(new Section(ReadCString(data, (int)(names + U32(s))), U32(s + 4), U32(s + 8), U32(s + 12),
                                     U32(s + 16), U32(s + 20), U32(s + 24), U32(s + 28), U32(s + 32), U32(s + 36)));
        }
    }

    public uint U32(int offset) => BinaryPrimitives.ReadUInt32LittleEndian(Data.AsSpan(offset));
    public ushort U16(int offset) => BinaryPrimitives.ReadUInt16LittleEndian(Data.AsSpan(offset));

    public Section? GetSection(string name) => Sections.FirstOrDefault(s => s.Name == name);

    /// (offset, info) of each entry of a relocation table.
    public List<(uint Offset, uint Info)> GetRels(Section s)
    {
        var rels = new List<(uint, uint)>((int)(s.Size / 8));
        for (uint at = s.Offset; at + 8 <= s.Offset + s.Size; at += 8)
            rels.Add((U32((int)at), U32((int)at + 4)));
        return rels;
    }

    /// (address, name) of the defined, named symbols in .symtab, sorted.
    public List<(uint Addr, string Name)> GetSymbols()
    {
        var symbols = new List<(uint, string)>();
        if (GetSection(".symtab") is not Section symtab)
            return symbols;
        uint strtab = Sections[(int)symtab.Link].Offset;
        for (uint at = symtab.Offset; at + 16 <= symtab.Offset + symtab.Size; at += 16)
            if (U32((int)at) != 0 && U16((int)at + 14) != 0)
                symbols.Add((U32((int)at + 4), ReadCString(Data, (int)(strtab + U32((int)at)))));
        symbols.Sort();
        return symbols;
    }

    public static string ReadCString(byte[] data, int offset)
    {
        int end = Array.IndexOf(data, (byte)0, offset);
        return Encoding.Latin1.GetString(data, offset, end - offset);
    }

    /// (vaddr, type, symbol value) of the PRX-type relocations of a linked ELF (--emit-relocs), in its order.
    public List<Reloc> GetRelocs()
    {
        var symtab = GetSection(".symtab") ?? throw new InvalidDataException("no .symtab");
        var relocs = new List<Reloc>();
        foreach (var s in Sections)
        {
            if (s.Type != Section.Rel || !Sections[(int)s.Info].IsAlloc)
                continue;
            foreach (var (offset, info) in GetRels(s))
                if ((info & 0xFF) is Mips.R32 or Mips.R26 or Mips.Hi16 or Mips.Lo16)
                    relocs.Add(new Reloc(offset, (int)(info & 0xFF), U32((int)(symtab.Offset + (info >> 8) * 16 + 4))));
        }
        return relocs;
    }
}

record struct Reloc(uint Addr, int Kind, uint Value);

static class Mips
{
    public const int None = 0, R16 = 1, R32 = 2, R26 = 4, Hi16 = 5, Lo16 = 6, Gprel16 = 7;
    public const int Branch = -1;   // a fixup the assembler resolves itself
    public const long NoTarget = -1;

    /// Whether Sony as keeps a fixup for this instruction until the end: a conditional or PC-relative
    /// branch (beq, bne, blez, bgtz and the likely forms, REGIMM bltz/bgez forms, bc1 and VFPU bv).
    public static bool IsBranch(uint word)
    {
        uint op = word >> 26;
        if (op is 4 or 5 or 6 or 7 or 20 or 21 or 22 or 23)
            return true;
        if (op == 1)
            return ((word >> 16) & 31) is 0 or 1 or 2 or 3 or 16 or 17 or 18 or 19;
        return op is 17 or 18 && ((word >> 21) & 31) == 8;
    }
}

record PrxSpec(uint Flags, List<(string Name, uint Type, uint Flags, uint Align, uint Entsize)> Sections,
               List<string> Comments, List<(uint Addr, long Next)> Moves)
{
    public static PrxSpec Read(string text)
    {
        uint flags = 0;
        var sections = new List<(string, uint, uint, uint, uint)>();
        var comments = new List<string>();
        var moves = new List<(uint, long)>();
        foreach (var line in text.Split('\n'))
        {
            int space = line.IndexOf(' ');
            string key = space < 0 ? line : line[..space], rest = space < 0 ? "" : line[(space + 1)..];
            var f = rest.Split(' ');
            switch (key)
            {
                case "flags": flags = Hex(rest); break;
                case "section": sections.Add((f[0], Hex(f[1]), Hex(f[2]), uint.Parse(f[3]), uint.Parse(f[4]))); break;
                case "comment": comments.Add(rest); break;
                case "move": moves.Add((Hex(f[0]), f[1] == "end" ? -1 : Hex(f[1]))); break;
            }
        }
        return new PrxSpec(flags, sections, comments, moves);
    }

    static uint Hex(string s) => Convert.ToUInt32(s.StartsWith("0x") ? s[2..] : s, 16);
}

static class Prx
{
    const uint MachineMips = 8, PfRwx = 7, PfRw = 6, SegmentAlign = 0x40, RelAlign = 0x10;
    const int HeaderSize = 0xC0, ElfHeaderSize = 52, ProgramHeaderSize = 32, SectionHeaderSize = 40;

    /// (start, end) of the non-empty input .text sections in a GNU ld map.
    public static List<(uint Start, uint End)> ReadMapObjects(byte[] map)
    {
        var objects = new List<(uint, uint)>();
        ReadOnlySpan<byte> prefix = "\n .text "u8;
        var rest = map.AsSpan();
        for (int at; (at = rest.IndexOf(prefix)) >= 0;)
        {
            rest = rest[(at + prefix.Length)..];
            int eol = rest.IndexOf((byte)'\n');
            var line = Encoding.Latin1.GetString(eol < 0 ? rest : rest[..eol]);
            var f = line.Split(' ', StringSplitOptions.RemoveEmptyEntries);
            if (f.Length != 3 || !f[0].StartsWith("0x") || !f[1].StartsWith("0x"))
                continue;
            uint a = uint.Parse(f[0].AsSpan(2), NumberStyles.HexNumber);
            uint n = uint.Parse(f[1].AsSpan(2), NumberStyles.HexNumber);
            if (a != 0 && n != 0)
                objects.Add((a, a + n));
        }
        return objects;
    }

    /// Target address of each HI16 and LO16 relocation, from linked words in assembler order (each HI16
    /// before a LO16 of the same target). A LO16 targets the address with its low half at most 0xFFFF past
    /// the symbol; a HI16 the target of the next LO16.
    public static long[] GetRelocTargets(List<Reloc> relocs, Func<uint, uint> readU32)
    {
        var targets = new long[relocs.Count];
        long nextLo = Mips.NoTarget;
        for (int i = relocs.Count - 1; i >= 0; i--)
        {
            var r = relocs[i];
            targets[i] = Mips.NoTarget;
            if (r.Kind == Mips.Lo16)
                targets[i] = nextLo = r.Value + (((long)readU32(r.Addr) - r.Value) & 0xFFFF);
            else if (r.Kind == Mips.Hi16)
                targets[i] = nextLo;
        }
        return targets;
    }

    /// Indexes of one object's fixups (address order, branches as Mips.Branch) in the order Sony as 2.14 writes
    /// them. mips_frob_file lists the HI16s, a HI16 directly followed by a LO16 of its target giving way to the
    /// next HI16. From the last listed: a HI16 now directly followed by such a LO16 stays; any other moves before
    /// the first LO16 of its target not preceded by another HI16 of that target, else the first such LO16.
    static List<int> OrderLikeSonyAs(List<(uint Addr, int Kind)> fixups, List<long> targets)
    {
        int count = fixups.Count, head = count > 0 ? 0 : -1;
        var prev = new int[count];
        var next = new int[count];
        for (int i = 0; i < count; i++)
        {
            prev[i] = i - 1;
            next[i] = i + 1 < count ? i + 1 : -1;
        }
        var los = new Dictionary<long, List<int>>();
        for (int i = 0; i < count; i++)
            if (fixups[i].Kind == Mips.Lo16)
            {
                if (!los.TryGetValue(targets[i], out var list))
                    los[targets[i]] = list = new List<int>();
                list.Add(i);
            }

        bool IsFollowedByLo(int hi)
        {
            int i = next[hi];
            return i >= 0 && fixups[i].Kind == Mips.Lo16 && targets[i] == targets[hi];
        }

        bool IsPaired(int lo, int hi)
        {
            int i = prev[lo] == hi ? prev[hi] : prev[lo];
            return i >= 0 && fixups[i].Kind == Mips.Hi16 && targets[i] == targets[hi];
        }

        var his = new List<int>();
        for (int i = 0; i < count; i++)
            if (fixups[i].Kind == Mips.Hi16)
            {
                if (his.Count > 0 && IsFollowedByLo(his[^1]))
                    his[^1] = i;
                else
                    his.Add(i);
            }
        for (int h = his.Count - 1; h >= 0; h--)
        {
            int hi = his[h];
            if (IsFollowedByLo(hi) || !los.TryGetValue(targets[hi], out var found))
                continue;
            int lo = found[0];
            foreach (int i in found)
                if (!IsPaired(i, hi))
                {
                    lo = i;
                    break;
                }
            if (prev[hi] < 0)
                head = next[hi];
            else
                next[prev[hi]] = next[hi];
            if (next[hi] >= 0)
                prev[next[hi]] = prev[hi];
            prev[hi] = prev[lo];
            next[hi] = lo;
            if (prev[lo] < 0)
                head = hi;
            else
                next[prev[lo]] = hi;
            prev[lo] = hi;
        }
        var order = new List<int>(count);
        for (int i = head; i >= 0; i = next[i])
            order.Add(i);
        return order;
    }

    /// Indexes of relocs in the order of a link of objects assembled by Sony as. objects: sorted (start, end) of
    /// each input .text section; a reloc outside them keeps its place by address.
    public static List<int> OrderTextRelocs(List<Reloc> relocs, long[] targets, List<(uint Start, uint End)> objects,
                                     List<uint> branches)
    {
        var byAddr = new ulong[relocs.Count];   // address, then index: a stable sort
        for (int k = 0; k < relocs.Count; k++)
            byAddr[k] = (ulong)relocs[k].Addr << 32 | (uint)k;
        Array.Sort(byAddr);
        uint GetAddr(int i) => (uint)(byAddr[i] >> 32);
        int GetIndex(int i) => (int)(uint)byAddr[i];

        var order = new List<int>(relocs.Count);
        var fixups = new List<(uint Addr, int Kind)>();
        var ids = new List<long>();
        var indexes = new List<int>();
        int i = 0;
        foreach (var (start, end) in objects)
        {
            while (i < byAddr.Length && GetAddr(i) < start)
                order.Add(GetIndex(i++));
            // the object's relocations and the branches at other addresses, by address
            fixups.Clear();
            ids.Clear();
            indexes.Clear();
            int b = LowerBound(branches, start);
            while (i < byAddr.Length && GetAddr(i) < end || b < branches.Count && branches[b] < end)
            {
                uint at = i < byAddr.Length && GetAddr(i) < end ? GetAddr(i) : uint.MaxValue;
                if (b < branches.Count && branches[b] < end && branches[b] < at)
                {
                    fixups.Add((branches[b++], Mips.Branch));
                    ids.Add(Mips.NoTarget);
                    indexes.Add(-1);
                    continue;
                }
                if (b < branches.Count && branches[b] == at)
                    b++;
                int k = GetIndex(i++);
                fixups.Add((at, relocs[k].Kind));
                ids.Add(targets[k]);
                indexes.Add(k);
            }
            foreach (int j in OrderLikeSonyAs(fixups, ids))
                if (indexes[j] >= 0)
                    order.Add(indexes[j]);
        }
        while (i < byAddr.Length)
            order.Add(GetIndex(i++));
        return order;
    }

    public static int LowerBound(List<uint> sorted, uint value)
    {
        int lo = 0, hi = sorted.Count;
        while (lo < hi)
        {
            int mid = (lo + hi) / 2;
            if (sorted[mid] < value)
                lo = mid + 1;
            else
                hi = mid;
        }
        return lo;
    }

    /// order with each moved relocation (by address) put right before its successor (end: last), last move first.
    static List<int> ApplyOrderMoves(List<int> order, List<Reloc> relocs, List<(uint Addr, long Next)> moves)
    {
        int count = order.Count, head = count, end = count + 1;   // linked list of positions in order
        var position = new Dictionary<uint, int>(count);
        var next = new int[count + 2];
        var prev = new int[count + 2];
        for (int p = 0; p < count; p++)
        {
            position[relocs[order[p]].Addr] = p;
            next[p] = p + 1;
            prev[p] = p == 0 ? head : p - 1;
        }
        next[head] = count > 0 ? 0 : end;
        prev[end] = count > 0 ? count - 1 : head;
        if (count > 0)
            next[count - 1] = end;
        for (int m = moves.Count - 1; m >= 0; m--)
        {
            int x = position[moves[m].Addr], succ = moves[m].Next < 0 ? end : position[(uint)moves[m].Next];
            next[prev[x]] = next[x];
            prev[next[x]] = prev[x];
            int before = prev[succ];
            next[before] = x;
            prev[x] = before;
            next[x] = succ;
            prev[succ] = x;
        }
        var moved = new List<int>(count);
        for (int x = next[head]; x != end; x = next[x])
            moved.Add(order[x]);
        return moved;
    }

    /// relocs with those in the import stub table as the original linker wrote them: every library name
    /// pointer in table order, then per library, sorted by name, its function table and NID table pointers.
    static List<(uint Addr, int Kind, int Seg)> OrderStubRelocs(List<(uint Addr, int Kind, int Seg)> relocs,
                                                                Section stub, Func<uint, uint> readU32,
                                                                Func<uint, string> readName)
    {
        var names = new SortedList<uint, string>();
        for (uint addr = stub.Addr; addr < stub.Addr + stub.Size; addr += 4 * (readU32(addr + 8) & 0xFF))
            names[addr] = readName(readU32(addr));
        var starts = names.Keys.ToList();

        (int, string, long) GetKey(uint addr)
        {
            uint entry = starts[UpperBound(starts, addr) - 1];
            return addr == entry ? (0, "", addr) : (1, names[entry], (long)entry - addr);
        }

        var outside = new List<(uint Addr, int Kind, int Seg)>(relocs.Count);
        var inside = new List<((uint Addr, int Kind, int Seg) Reloc, (int, string, long) Key)>();
        foreach (var r in relocs)
            if (stub.Addr <= r.Addr && r.Addr < stub.Addr + stub.Size)
                inside.Add((r, GetKey(r.Addr)));
            else
                outside.Add(r);
        outside.AddRange(inside.OrderBy(p => p.Key.Item1).ThenBy(p => p.Key.Item2, StringComparer.Ordinal)
                               .ThenBy(p => p.Key.Item3).Select(p => p.Reloc));
        return outside;
    }

    public static int UpperBound(List<uint> sorted, uint value)
    {
        int lo = 0, hi = sorted.Count;
        while (lo < hi)
        {
            int mid = (lo + hi) / 2;
            if (sorted[mid] <= value)
                lo = mid + 1;
            else
                hi = mid;
        }
        return lo;
    }

    /// Turn the words at the relocations of a linked image back into what the PRX stores: values relative
    /// to the target segment. relocs in PRX table order; a HI16 pairs with the next LO16, as the loader does.
    static void Unrelocate(byte[] memory, uint start, List<(uint Addr, int Kind, int Seg)> relocs, uint[] segBases)
    {
        var linked = (byte[])memory.Clone();
        uint? nextLo = null;
        for (int i = relocs.Count - 1; i >= 0; i--)
        {
            var (addr, kind, seg) = relocs[i];
            uint word = Read(addr), b = segBases[seg];
            switch (kind)
            {
                case Mips.R32:
                    word -= b;
                    break;
                case Mips.R26:
                    word = (word & 0xFC000000) | (((word & 0x03FFFFFF) - (b >> 2)) & 0x03FFFFFF);
                    break;
                case Mips.Lo16:
                    word = (word & 0xFFFF0000) | ((word - b) & 0xFFFF);
                    nextLo = addr;
                    break;
                case Mips.Hi16:
                    if (nextLo is not uint lo)
                        throw new InvalidDataException($"HI16 at {addr:x8} without a LO16 after it");
                    long target = ((long)(word & 0xFFFF) << 16) + (short)(Read(lo) & 0xFFFF) - b;
                    word = (word & 0xFFFF0000) | (uint)(((target + 0x8000) >> 16) & 0xFFFF);
                    break;
            }
            BinaryPrimitives.WriteUInt32LittleEndian(memory.AsSpan((int)(addr - start)), word);
        }

        uint Read(uint addr) => BinaryPrimitives.ReadUInt32LittleEndian(linked.AsSpan((int)(addr - start)));
    }

    /// A PSP PRX from an ELF linked at `bas` with --emit-relocs, laid out like the original that `spec`
    /// describes: segment 0 holds the sections before .data, segment 1 the rest. objects: (start, end) of
    /// each input .text section, whose relocations are ordered as the original assembler did.
    public static byte[] WritePrx(Elf elf, PrxSpec spec, uint bas, List<(uint Start, uint End)> objects)
    {
        var byName = new Dictionary<string, Section>();
        foreach (var s in elf.Sections.Where(s => s.IsAlloc))
            byName[s.Name] = s;
        uint dataStart = byName[".data"].Addr - bas;
        uint[] segVaddrs = [0, dataStart];
        uint imageStart = byName.Values.Min(s => s.Addr);
        uint imageEnd = byName.Values.Where(s => s.HasBytes).Max(s => s.Addr + s.Size);
        var memory = new byte[imageEnd - imageStart];
        foreach (var s in byName.Values.Where(s => s.HasBytes))
            Array.Copy(elf.Data, s.Offset, memory, s.Addr - imageStart, s.Size);

        int GetSegment(long vaddr) => vaddr - bas >= dataStart ? 1 : 0;
        uint ReadU32(uint addr) => BinaryPrimitives.ReadUInt32LittleEndian(memory.AsSpan((int)(addr - imageStart)));

        var all = elf.GetRelocs();
        var branches = new List<uint>();
        for (int at = 0; at + 4 <= memory.Length; at += 4)
            if (Mips.IsBranch(BinaryPrimitives.ReadUInt32LittleEndian(memory.AsSpan(at))))
                branches.Add(imageStart + (uint)at);
        objects.Sort();
        var order = OrderTextRelocs(all, GetRelocTargets(all, ReadU32), objects, branches);
        if (spec.Moves.Count > 0)
            order = ApplyOrderMoves(order, all, spec.Moves);
        // relocations against symbols outside the image, like split constants (D_13BA0C), only took part in
        // the ordering; the original has constants there
        uint imageEndAll = byName.Values.Max(s => s.Addr + s.Size);
        var relocs = new List<(uint Addr, int Kind, int Seg)>(order.Count);
        foreach (int i in order)
            if (imageStart <= all[i].Value && all[i].Value < imageEndAll)
                relocs.Add((all[i].Addr, all[i].Kind, GetSegment(all[i].Value)));
        if (byName.TryGetValue(".lib.stub", out var stub))
            relocs = OrderStubRelocs(relocs, stub, ReadU32, a => Elf.ReadCString(memory, (int)(a - imageStart)));
        Unrelocate(memory, imageStart, relocs, [bas + segVaddrs[0], bas + segVaddrs[1]]);

        var rels = new Dictionary<string, MemoryStream>();
        var sections = byName.Values.Where(s => s.Size > 0).OrderBy(s => s.Addr).ToList();
        var starts = sections.Select(s => s.Addr).ToList();
        Span<byte> entry = stackalloc byte[8];
        foreach (var (addr, kind, seg) in relocs)
        {
            string owner = sections[UpperBound(starts, addr) - 1].Name;
            int ofsSeg = GetSegment(addr);
            BinaryPrimitives.WriteUInt32LittleEndian(entry, addr - bas - segVaddrs[ofsSeg]);
            BinaryPrimitives.WriteUInt32LittleEndian(entry[4..], (uint)(kind | ofsSeg << 8 | seg << 16));
            if (!rels.TryGetValue(owner, out var list))
                rels[owner] = list = new MemoryStream();
            list.Write(entry);
        }

        uint dataFileEnd = HeaderSize + imageEnd - bas;
        uint relOffset = (dataFileEnd + RelAlign - 1) & ~(RelAlign - 1);
        var output = new MemoryStream();
        output.Write(new byte[HeaderSize]);
        output.Write(memory);
        var names = spec.Sections.Select(s => s.Name).ToList();
        byte[] shstrtab = Encoding.Latin1.GetBytes("\0" + string.Concat(names.Select(n => n + "\0")));
        byte[] comment = Encoding.Latin1.GetBytes("\0" + string.Concat(spec.Comments.Select(c => c + "\0")));
        var headers = new List<uint[]>();
        uint prevEnd = 0;
        foreach (var (name, kind, flags, align, entsize) in spec.Sections)
        {
            uint info = 0, addr, size;
            uint? offset;
            if (byName.TryGetValue(name, out var s))
            {
                addr = s.Addr - bas;
                size = s.Size;
                offset = s.HasBytes ? HeaderSize + addr : dataFileEnd;
                prevEnd = addr + size;
            }
            else if (kind == Section.Nobits)
                (addr, size, offset) = ((prevEnd + 15) & ~15u, 0, dataFileEnd);
            else if (kind == Section.PspRel)
            {
                var data = rels.Remove(name[4..], out var list) ? list.ToArray() : [];
                info = (uint)names.IndexOf(name[4..]) + 1;
                (addr, size, offset) = (0, (uint)data.Length, relOffset);
                output.Write(new byte[relOffset - output.Length]);
                output.Write(data);
                relOffset += size;
            }
            else
            {
                byte[] data = name == ".comment" ? comment : name == ".shstrtab" ? shstrtab : [];
                offset = name == ".gcc_compiled_long32" ? null : (uint)output.Length;
                if (offset != null)
                    output.Write(data);
                (addr, size) = (0, (uint)data.Length);
            }
            uint nameOffset = (uint)IndexOf(shstrtab, Encoding.Latin1.GetBytes("\0" + name + "\0")) + 1;
            headers.Add([nameOffset, kind, flags, addr, offset ?? uint.MaxValue, size, 0, info, align, entsize]);
        }
        if (rels.Count > 0)
            throw new InvalidDataException($"no PRX section for the relocations of {string.Join(' ', rels.Keys)}");
        output.Write(new byte[(4 - output.Length % 4) % 4]);
        uint shoff = (uint)output.Length;
        foreach (var h in headers)
            if (h[4] == uint.MaxValue)
                h[4] = shoff + (uint)(headers.Count + 1) * SectionHeaderSize;
        output.Write(new byte[SectionHeaderSize]);
        foreach (var h in headers)
            foreach (uint v in h)
                AddU32(output, v);

        uint relStart = (dataFileEnd + RelAlign - 1) & ~(RelAlign - 1);
        uint moduleInfo = byName[".rodata.sceModuleInfo"].Addr - bas + HeaderSize;
        uint bssEnd = byName.Values.Max(s => s.Addr + s.Size) - bas;
        uint textEnd = byName.Values.Where(s => (long)s.Addr - bas < dataStart).Max(s => s.Addr + s.Size) - bas;
        uint[][] phdrs =
        [
            [Elf.PtLoad, HeaderSize, 0, moduleInfo, textEnd, textEnd, PfRwx, SegmentAlign],
            [Elf.PtLoad, HeaderSize + dataStart, dataStart, 0, imageEnd - bas - dataStart, bssEnd - dataStart, PfRw,
             SegmentAlign],
            [Section.PspRel, relStart, 0, 0, relOffset - relStart, 0, 0, RelAlign],
        ];
        var bytes = output.ToArray();
        var header = bytes.AsSpan();
        ((ReadOnlySpan<byte>)[0x7F, (byte)'E', (byte)'L', (byte)'F', 1, 1, 1]).CopyTo(header);
        BinaryPrimitives.WriteUInt16LittleEndian(header[16..], Elf.EtPspPrx);
        BinaryPrimitives.WriteUInt16LittleEndian(header[18..], (ushort)MachineMips);
        uint[] words = [1, elf.Entry - bas, ElfHeaderSize, shoff, spec.Flags];
        for (int i = 0; i < words.Length; i++)
            BinaryPrimitives.WriteUInt32LittleEndian(header[(20 + 4 * i)..], words[i]);
        ushort[] halves = [ElfHeaderSize, ProgramHeaderSize, (ushort)phdrs.Length, SectionHeaderSize,
                           (ushort)(headers.Count + 1), (ushort)(names.IndexOf(".shstrtab") + 1)];
        for (int i = 0; i < halves.Length; i++)
            BinaryPrimitives.WriteUInt16LittleEndian(header[(40 + 2 * i)..], halves[i]);
        for (int i = 0; i < phdrs.Length; i++)
            for (int j = 0; j < 8; j++)
                BinaryPrimitives.WriteUInt32LittleEndian(header[(ElfHeaderSize + i * ProgramHeaderSize + 4 * j)..],
                                                         phdrs[i][j]);
        return bytes;
    }

    static int IndexOf(byte[] haystack, byte[] needle) => haystack.AsSpan().IndexOf(needle);

    static void AddU32(MemoryStream output, uint value)
    {
        Span<byte> b = stackalloc byte[4];
        BinaryPrimitives.WriteUInt32LittleEndian(b, value);
        output.Write(b);
    }
}

/// Memory image of the PT_LOAD segments of an ELF at `bas` (for a PRX, segment vaddrs are offsets from its base).
class Image
{
    public readonly uint Start;
    public readonly byte[] Memory;
    readonly uint?[] segmentAddrs;

    public Image(Elf elf, uint bas)
    {
        var loads = elf.Segments.Where(p => p.Type == Elf.PtLoad).ToList();
        Start = bas + loads.Min(p => p.Vaddr);
        Memory = new byte[bas + loads.Max(p => p.Vaddr + p.Filesz) - Start];
        foreach (var p in loads)
            Array.Copy(elf.Data, p.Offset, Memory, bas + p.Vaddr - Start, p.Filesz);
        segmentAddrs = elf.Segments.Select(p => p.Type == Elf.PtLoad ? bas + p.Vaddr : (uint?)null).ToArray();
    }

    /// A PRX loaded at `bas` with its relocation tables applied.
    public static Image Relocate(Elf prx, uint bas)
    {
        if (prx.Type != Elf.EtPspPrx)
            throw new InvalidDataException($"{nameof(Relocate)}: e_type 0x{prx.Type:x4} is not a PSP PRX");
        var image = new Image(prx, bas);
        foreach (var s in prx.Sections.Where(s => s.Type == Section.PspRel && prx.Sections[(int)s.Info].IsAlloc))
            image.ApplyRelocs(prx.GetRels(s));
        return image;
    }

    bool IsValid(long addr, uint size) => Start <= addr && addr + size <= Start + Memory.Length;
    uint? GetSegmentAddr(uint index) => index < segmentAddrs.Length ? segmentAddrs[index] : null;
    uint ReadU32(uint addr) => BinaryPrimitives.ReadUInt32LittleEndian(Memory.AsSpan((int)(addr - Start)));

    /// Apply one PSP relocation table the way PPSSPP's ElfReader::LoadRelocations does: every word is read
    /// before any is written, and a HI16 pairs with the next LO16 (or R_MIPS_16) of the table.
    void ApplyRelocs(List<(uint Offset, uint Info)> rels)
    {
        int count = rels.Count;
        var targets = new uint[count];
        var words = new uint[count];
        for (int i = 0; i < count; i++)
        {
            var (offset, info) = rels[i];
            uint? seg = GetSegmentAddr((info >> 8) & 0xFF);
            uint addr = seg is uint a ? a + offset : 0;
            if (seg is null || ((addr & 3) != 0 && (info & 0xFF) != Mips.R32) || !IsValid(addr, 4))
                throw new InvalidDataException($"{nameof(ApplyRelocs)}: bad relocation {offset:x} {info:x}");
            targets[i] = addr;
            words[i] = ReadU32(addr);
        }
        var nextLo = new int[count + 1];
        nextLo[count] = -1;
        for (int i = count - 1; i >= 0; i--)
            nextLo[i] = (rels[i].Info & 0xFF) is Mips.Lo16 or Mips.R16 ? i : nextLo[i + 1];
        for (int i = 0; i < count; i++)
        {
            uint info = rels[i].Info, word = words[i], b = GetSegmentAddr((info >> 16) & 0xFF) ?? 0;
            switch ((int)(info & 0xFF))
            {
                case Mips.R32:
                    word += b;
                    break;
                case Mips.R26:
                    word = (word & 0xFC000000) | (((word & 0x03FFFFFF) + (b >> 2)) & 0x03FFFFFF);
                    break;
                case Mips.Hi16:
                    int lo = nextLo[i + 1];
                    if (lo < 0)
                        throw new InvalidDataException($"{nameof(ApplyRelocs)}: unpaired HI16 at {targets[i]:x8}");
                    uint full = (word << 16) + (uint)(short)words[lo] + b;
                    word = (word & 0xFFFF0000) | ((full + 0x8000) >> 16);
                    break;
                case Mips.Lo16 or Mips.R16:
                    word = (word & 0xFFFF0000) | ((word + b) & 0xFFFF);
                    break;
                case Mips.None or Mips.Gprel16:
                    break;
                default:
                    throw new InvalidDataException($"{nameof(ApplyRelocs)}: unknown relocation type {info & 0xFF}");
            }
            BinaryPrimitives.WriteUInt32LittleEndian(Memory.AsSpan((int)(targets[i] - Start)), word);
        }
    }
}

static class Check
{
    const int MaxReported = 10;

    /// Level 2: section layout, entry and the image against build/GAME/target.bin (the original relocated
    /// to `bas`), plus how many original relocations the link has. check.txt gets the report on a match.
    public static int CheckElf(string game, uint bas)
    {
        string build = Path.Combine("build", game);
        var prx = new Elf(File.ReadAllBytes(Path.Combine("orig", game, "EBOOT.elf")));
        var elf = new Elf(File.ReadAllBytes(Path.Combine(build, game + ".elf")));
        var origLayout = GetLayout(prx, bas);
        var layout = CompareLayout(origLayout, GetLayout(elf, 0));
        if (elf.Entry != prx.Entry + bas)
            layout.Add($"  entry {elf.Entry:x8}, original {prx.Entry + bas:x8}");
        var target = File.ReadAllBytes(Path.Combine(build, "target.bin"));
        uint origStart = bas + prx.Segments.Where(p => p.Type == Elf.PtLoad).Min(p => p.Vaddr);
        var image = CompareImage(origStart, target, new Image(elf, 0), elf);

        uint imageEnd = origLayout.Values.Max(v => v.Addr + v.Size);
        var addrs = prx.Segments.Select(p => p.Vaddr).ToList();
        var origRelocs = prx.Sections.Where(s => s.Type == Section.PspRel).SelectMany(prx.GetRels)
            .Select(r => (bas + addrs[(int)((r.Info >> 8) & 0xFF)] + r.Offset, (int)(r.Info & 0xFF))).ToHashSet();
        var relocs = elf.GetRelocs().Where(r => bas <= r.Value && r.Value < imageEnd)
            .Select(r => (r.Addr, r.Kind)).ToHashSet();
        int found = relocs.Count(origRelocs.Contains);

        var report = new StringBuilder();
        report.Append(layout.Count == 0 ? "layout: match\n" : "layout: differs\n");
        layout.ForEach(l => report.Append(l).Append('\n'));
        report.Append(image.Count == 0 ? "image: match\n" : "image: differs\n");
        image.ForEach(l => report.Append(l).Append('\n'));
        report.Append($"relocations: {found} of {origRelocs.Count} original, {relocs.Count - found} extra\n");
        return Finish(game, report.ToString(), layout.Count + image.Count == 0, Path.Combine(build, "check.txt"));
    }

    /// build/GAME/EBOOT.elf against the original byte for byte; on a difference, which region of the
    /// original it is in and how each relocation table differs.
    public static int CheckPrx(string game)
    {
        string build = Path.Combine("build", game);
        var a = File.ReadAllBytes(Path.Combine("orig", game, "EBOOT.elf"));
        var b = File.ReadAllBytes(Path.Combine(build, "EBOOT.elf"));
        if (a.AsSpan().SequenceEqual(b))
            return Finish(game, "prx: match\n", true, Path.Combine(build, "prx_check.txt"));
        var orig = new Elf(a);
        var ours = new Elf(b);
        var report = new StringBuilder("prx: differs\n");
        if (a.Length != b.Length)
            report.Append($"  size {b.Length}, original {a.Length}\n");
        var regions = new List<(string Name, uint Start, uint End)>
        {
            ("ELF and program headers", 0, orig.Phoff + (uint)orig.Phnum * orig.Phentsize),
            ("section headers", orig.Shoff, orig.Shoff + (uint)orig.Shnum * 40),
        };
        regions.AddRange(orig.Sections.Skip(1).Where(s => s.HasBytes && s.Size > 0)
                             .Select(s => (s.Name, s.Offset, s.Offset + s.Size)));
        foreach (var (name, start, end) in regions)
        {
            int differ = 0;
            uint first = 0;
            for (uint i = start; i < end; i++)
                if ((i >= b.Length || a[i] != b[i]) && differ++ == 0)
                    first = i;
            if (differ > 0)
                report.Append($"  {name}: {differ} bytes differ, first at file offset 0x{first:x}\n");
        }
        foreach (var s in orig.Sections.Where(s => s.Type == Section.PspRel))
        {
            if (ours.GetSection(s.Name) is not Section mine)
                continue;
            List<(uint, uint)> x = orig.GetRels(s), y = ours.GetRels(mine);
            if (x.SequenceEqual(y))
                continue;
            int inPlace = x.Zip(y).Count(p => p.First == p.Second);
            bool sameSet = x.Order().SequenceEqual(y.Order());
            report.Append($"  {s.Name}: {y.Count} entries, original {x.Count}, {inPlace} in place, "
                          + $"{(sameSet ? "same" : "different")} entries\n");
        }
        return Finish(game, report.ToString(), false, null);
    }

    static int Finish(string game, string report, bool match, string? path)
    {
        Console.Write($"{game}: {report}");
        if (!match)
            return 1;
        File.WriteAllText(path!, report);
        return 0;
    }

    static Dictionary<string, (uint Addr, uint Size)> GetLayout(Elf elf, uint bas)
    {
        var layout = new Dictionary<string, (uint, uint)>();
        foreach (var s in elf.Sections.Where(s => s.IsAlloc && s.Size > 0))
            layout[s.Name] = (s.Addr + bas, s.Size);
        return layout;
    }

    static List<string> CompareLayout(Dictionary<string, (uint Addr, uint Size)> orig,
                                      Dictionary<string, (uint Addr, uint Size)> ours)
    {
        static string Format((uint Addr, uint Size)? v) => v is { } x ? $"{x.Addr:x8}+{x.Size:x}" : "missing";
        return orig.Keys.Union(ours.Keys)
            .Select(name => (name, a: orig.TryGetValue(name, out var a) ? a : ((uint, uint)?)null,
                             b: ours.TryGetValue(name, out var b) ? b : ((uint, uint)?)null))
            .Where(d => !Nullable.Equals(d.a, d.b))
            .OrderBy(d => (d.a ?? d.b)!.Value.Item1)
            .Select(d => $"  {d.name}: original {Format(d.a)}, built {Format(d.b)}").ToList();
    }

    /// The image size and the first differing words, each with the nearest symbol of the linked ELF before it.
    static List<string> CompareImage(uint origStart, byte[] orig, Image ours, Elf elf)
    {
        if (origStart != ours.Start)
            return [$"  image starts at {ours.Start:x8}, original {origStart:x8}"];
        var lines = new List<string>();
        byte[] b = ours.Memory;
        if (orig.Length != b.Length)
            lines.Add($"  image size 0x{b.Length:x}, original 0x{orig.Length:x}");
        int size = Math.Min(orig.Length, b.Length) & ~3;
        if (orig.AsSpan(0, size).SequenceEqual(b.AsSpan(0, size)))
            return lines;
        var differ = new List<int>();
        for (int i = 0; i < size; i += 4)
            if (!orig.AsSpan(i, 4).SequenceEqual(b.AsSpan(i, 4)))
                differ.Add(i);
        var symbols = elf.GetSymbols().Where(s => !s.Name.EndsWith(".NON_MATCHING")).ToList();
        var addrs = symbols.Select(s => s.Addr).ToList();
        lines.Add($"  {differ.Count} words differ");
        foreach (int i in differ.Take(MaxReported))
        {
            uint addr = origStart + (uint)i;
            int k = Prx.UpperBound(addrs, addr) - 1;
            string symbol = k >= 0 ? $"{symbols[k].Name}+0x{addr - symbols[k].Addr:x}" : "?";
            lines.Add($"  {addr:x8} {symbol}: original {Convert.ToHexStringLower(orig, i, 4)}, "
                      + $"built {Convert.ToHexStringLower(b, i, 4)}");
        }
        return lines;
    }
}

/// ELF contents as TSV for the maintainers' tools; numbers are hex.
static class Dump
{
    /// name, type, flags, addr, offset, size, link, info, align, entsize per section header.
    public static void WriteSections(StringBuilder output, Elf elf)
    {
        foreach (var s in elf.Sections)
            output.Append($"{s.Name}\t{s.Type:x}\t{s.Flags:x}\t{s.Addr:x}\t{s.Offset:x}\t{s.Size:x}\t{s.Link:x}\t{s.Info:x}\t" +
                          $"{s.Align:x}\t{s.Entsize:x}\n");
    }

    /// type, offset, vaddr, filesz, memsz per program header.
    public static void WriteSegments(StringBuilder output, Elf elf)
    {
        foreach (var p in elf.Segments)
            output.Append($"{p.Type:x}\t{p.Offset:x}\t{p.Vaddr:x}\t{p.Filesz:x}\t{p.Memsz:x}\n");
    }

    /// value, type (STT_*) and name of each defined, named symbol, in table order.
    public static void WriteSymbols(StringBuilder output, Elf elf)
    {
        if (elf.GetSection(".symtab") is not Section symtab)
            return;
        uint strtab = elf.Sections[(int)symtab.Link].Offset;
        for (uint at = symtab.Offset; at + 16 <= symtab.Offset + symtab.Size; at += 16)
            if (elf.U32((int)at) != 0 && elf.U16((int)at + 14) != 0)
                output.Append($"{elf.U32((int)at + 4):x8}\t{elf.Data[at + 12] & 0xF:x}\t" +
                              $"{Elf.ReadCString(elf.Data, (int)(strtab + elf.U32((int)at)))}\n");
    }

    /// Per entry of each relocation table of a loaded section, in table order. A PRX: table, address (loaded
    /// at bas), type, target segment. A linked ELF (--emit-relocs), only the types a PRX has: table, address,
    /// type, symbol value and, for HI16 and LO16, the target (Prx.GetRelocTargets; "-" when unknown).
    public static void WriteRelocs(StringBuilder output, Elf elf, uint bas)
    {
        bool prx = elf.Type == Elf.EtPspPrx;
        var symtab = elf.GetSection(".symtab");
        foreach (var s in elf.Sections)
        {
            if (s.Type != (prx ? Section.PspRel : Section.Rel) || !elf.Sections[(int)s.Info].IsAlloc)
                continue;
            if (prx)
            {
                foreach (var (offset, info) in elf.GetRels(s))
                    output.Append($"{s.Name}\t{bas + elf.Segments[(int)((info >> 8) & 0xFF)].Vaddr + offset:x8}\t{info & 0xFF:x}\t" +
                                  $"{(info >> 16) & 0xFF:x}\n");
                continue;
            }
            if (symtab is null)
                throw new InvalidDataException("no .symtab");
            var relocs = new List<Reloc>();
            foreach (var (offset, info) in elf.GetRels(s))
                if ((info & 0xFF) is Mips.R32 or Mips.R26 or Mips.Hi16 or Mips.Lo16)
                    relocs.Add(new Reloc(offset, (int)(info & 0xFF), elf.U32((int)(symtab.Offset + (info >> 8) * 16 + 4))));
            var targets = Prx.GetRelocTargets(relocs, addr => ReadU32(elf, addr));
            for (int i = 0; i < relocs.Count; i++)
                output.Append($"{s.Name}\t{relocs[i].Addr:x8}\t{relocs[i].Kind:x}\t{relocs[i].Value:x8}\t" +
                              (targets[i] == Mips.NoTarget ? "-\n" : $"{targets[i]:x8}\n"));
        }
    }

    static uint ReadU32(Elf elf, uint addr)
    {
        foreach (var s in elf.Sections)
            if (s.IsAlloc && s.HasBytes && s.Addr <= addr && addr + 4 <= s.Addr + s.Size)
                return elf.U32((int)(s.Offset + addr - s.Addr));
        throw new InvalidDataException($"{nameof(ReadU32)}: no section holds {addr:x8}");
    }

    /// What the PRX writer takes from the original besides code, data and relocations: e_flags, the section
    /// header rows in order and the .comment strings (config/<game>/prx.txt, whose "move" lines come after).
    public static void WriteSpec(StringBuilder output, Elf prx)
    {
        output.Append($"flags 0x{prx.Flags:x8}\n");
        foreach (var s in prx.Sections.Skip(1))
            output.Append($"section {s.Name} 0x{s.Type:x} 0x{s.Flags:x} {s.Align} {s.Entsize}\n");
        if (prx.GetSection(".comment") is not Section comment)
            return;
        var strings = Encoding.Latin1.GetString(prx.Data, (int)comment.Offset + 1, (int)comment.Size - 1).Split('\0');
        foreach (var text in strings[..^1])
            output.Append($"comment {text}\n");
    }

    /// RELOCS: "ADDR KIND TARGET" rows (TARGET "-" when unknown). For each "START END" line on stdin, writes
    /// the row indexes (decimal, from 0) of the relocations in [START, END) in the order Sony as writes those
    /// of one object there; branches come from the .text section of file (a PRX is taken as loaded at bas).
    public static int OrderText(Elf elf, string relocsText, uint bas)
    {
        var relocs = new List<Reloc>();
        var targets = new List<long>();
        foreach (var line in relocsText.Split('\n', StringSplitOptions.RemoveEmptyEntries))
        {
            var f = line.Split('\t');
            relocs.Add(new Reloc(Hex(f[0]), (int)Hex(f[1]), 0));
            targets.Add(f[2] == "-" ? Mips.NoTarget : Hex(f[2]));
        }
        var byAddr = Enumerable.Range(0, relocs.Count).OrderBy(i => relocs[i].Addr).ToArray();
        var addrs = byAddr.Select(i => relocs[i].Addr).ToList();

        var text = elf.GetSection(".text") ?? throw new InvalidDataException("no .text");
        uint textAddr = text.Addr + (elf.Type == Elf.EtPspPrx ? bas : 0);
        var branches = new List<uint>();
        for (uint at = 0; at + 4 <= text.Size; at += 4)
            if (Mips.IsBranch(elf.U32((int)(text.Offset + at))))
                branches.Add(textAddr + at);

        using var output = new StreamWriter(Console.OpenStandardOutput());
        for (string? line; (line = Console.In.ReadLine()) != null;)
        {
            var f = line.Split(' ', StringSplitOptions.RemoveEmptyEntries);
            if (f.Length != 2)
                continue;
            uint start = Hex(f[0]), end = Hex(f[1]);
            int lo = Prx.LowerBound(addrs, start), hi = Prx.LowerBound(addrs, end);
            var rows = byAddr[lo..hi];
            var order = Prx.OrderTextRelocs(rows.Select(i => relocs[i]).ToList(), rows.Select(i => targets[i]).ToArray(),
                                            [(start, end)], branches);
            output.Write(string.Join(' ', order.Select(k => rows[k])));
            output.Write('\n');
            output.Flush();
        }
        return 0;
    }

    /// Lines of stdin up to the first empty one.
    public static string ReadRows()
    {
        var rows = new StringBuilder();
        for (string? line; (line = Console.In.ReadLine()) is { Length: > 0 };)
            rows.Append(line).Append('\n');
        return rows.ToString();
    }

    static uint Hex(string s) => Convert.ToUInt32(s, 16);
}
