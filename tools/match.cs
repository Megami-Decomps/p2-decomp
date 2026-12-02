// Function matching tool (configure.cs publishes it as tools/bin/match, native AOT).
//
//     match check UNIT FUNC [options]   compile the unit, compare FUNC's words with the asm object: prints
//                                       "N of M words differ" and the first differences; exit 0 on a match
//     match unit UNIT [options]         every function of the unit as TSV: name, words, differing words,
//                                       register-only differences, source (c, asm or missing)
//     match splice UNIT FUNC DRAFT      put DRAFT's definition of FUNC in the unit source in place of its
//                                       INCLUDE_ASM (or its NON_MATCHING block, or its C definition); other
//                                       items above it go to the top of the unit when it lacks them
//     match proto UNIT FUNC FILE        FUNC's prototype as FILE defines it, and its header line when the
//                                       types differ (exit 1)
//     match includes UNIT               set the unit's #include lines of include/<game>/ headers to the ones
//                                       declaring the symbols its C uses (splice does this too)
//     match m2c UNIT FUNC...            m2c's C for the functions, typed from the game's headers: a starting point
//                                       without IDA (with IDA, Hex-Rays after tools/ida_import.py is the default);
//                                       the preprocessed headers are in build/match/ctx_<game>.c
//
// Every function and global is declared in the generated include/<game>/<unit>.h headers. A draft holding a
// prototype or an extern is refused. check compiles FUNC against its own definition: the header line of
// FUNC is replaced by the draft's in a copy under build/match/inc/.
//
// UNIT is the game and unit path, as in objdiff.json: is/battle/btlPadSe. Options:
//     --draft FILE        check: compile the unit with DRAFT spliced in (build/match/<UNIT>.<FUNC>.c), not src/
//     --src FILE          the unit source (default src/<UNIT>.c)
//     -D NAME             define NAME when compiling (repeatable), e.g. -D NON_MATCHING
//     -n N                check: differences to print (default 8)
//     --side [N]          check: side by side view of the whole function (or its first N words)
//     --asm               splice: put INCLUDE_ASM(FUNC); in place of the definition (DRAFT is not read)
//     --nonmatching TEXT  splice: wrap the definition in #ifdef NON_MATCHING with TEXT as its comment
//     --out FILE          splice: write here instead of the unit source
//
// Words compare the relocatable objects, so a word with a relocation matches when its relocation has the
// same type and symbol. A jump into the unit's own .text compares its target relative to the function.

using System.Buffers.Binary;
using System.Diagnostics;
using System.Text;
using System.Text.RegularExpressions;

string root = Path.GetFullPath(Path.Combine(AppContext.BaseDirectory, "..", ".."));
string cwd = Directory.GetCurrentDirectory();

try
{
    var opt = Options.Parse(args, cwd);
    if (opt is null)
    {
        Console.Error.WriteLine("usage: match check UNIT FUNC [--draft FILE] [--src FILE] [-D NAME] [-n N] [--side [N]]\n" +
                                "       match unit UNIT [--src FILE] [-D NAME]\n" +
                                "       match splice UNIT FUNC DRAFT [--nonmatching TEXT] [--src FILE] [--out FILE]\n" +
                                "       match includes UNIT [--src FILE] | match proto UNIT FUNC FILE | match m2c UNIT FUNC...\n" +
                                "m2c gives a starting draft without IDA; with IDA, start from Hex-Rays after tools/ida_import.py.");
        return 2;
    }
    Directory.SetCurrentDirectory(root);
    return opt.Command switch
    {
        "check" => Commands.Check(opt),
        "unit" => Commands.ListUnit(opt),
        "splice" => Commands.Splice(opt),
        "includes" => Commands.SetIncludes(opt),
        "proto" => Commands.ComparePrototype(opt),
        "m2c" => Commands.RunM2c(opt),
        _ => 2,
    };
}
catch (Exception e) when (e is IOException or InvalidDataException or KeyNotFoundException or ArgumentException)
{
    Console.Error.WriteLine($"match: {e.Message}");
    return 2;
}

class Options
{
    public string Command = "", Unit = "", Func = "", Draft = "", Src = "", Nonmatching = "", Out = "";
    public bool HasNonmatching, Asm;
    public List<string> Defines = new();
    public List<string> Funcs = new();    // m2c: every function named
    public int Shown = 8;
    public int Side = -1;    // -1 off, 0 whole function

    public static Options? Parse(string[] args, string cwd)
    {
        if (args.Length < 2)
            return null;
        var opt = new Options { Command = args[0] };
        var positional = new List<string>();
        string Full(string path) => Path.GetFullPath(path, cwd);
        for (int i = 1; i < args.Length; i++)
        {
            string a = args[i];
            string Next() => i + 1 < args.Length ? args[++i] : throw new ArgumentException($"{a} needs a value");
            switch (a)
            {
                case "--draft": opt.Draft = Full(Next()); break;
                case "--src": opt.Src = Full(Next()); break;
                case "--out": opt.Out = Full(Next()); break;
                case "-D": opt.Defines.Add(Next()); break;
                case "-n": opt.Shown = int.Parse(Next()); break;
                case "--asm": opt.Asm = true; break;
                case "--nonmatching": opt.Nonmatching = Next(); opt.HasNonmatching = true; break;
                case "--side":
                    opt.Side = i + 1 < args.Length && int.TryParse(args[i + 1], out int n) ? n : 0;
                    if (opt.Side > 0)
                        i++;
                    break;
                default:
                    if (a.StartsWith('-'))
                        throw new ArgumentException($"unknown option {a}");
                    positional.Add(a);
                    break;
            }
        }
        int want = opt.Command switch { "check" => 2, "unit" => 1, "includes" => 1, "splice" => 3, "proto" => 3, _ => -1 };
        if (opt.Command == "m2c" && positional.Count >= 2)
            want = positional.Count;
        if (positional.Count != want)
            return null;
        opt.Funcs = positional.Skip(1).ToList();
        opt.Unit = positional[0].Trim('/');
        if (!opt.Unit.Contains('/'))
            return null;
        if (want >= 2)
            opt.Func = positional[1];
        if (want == 3)
            opt.Draft = Full(positional[2]);
        if (opt.Src == "")
            opt.Src = Path.GetFullPath($"src/{opt.Unit}.c", AppContext.BaseDirectory + "../../");
        return opt;
    }
}

static class Commands
{
    public static int Check(Options opt)
    {
        string src = opt.Src, include = "";
        if (opt.Draft != "")
        {
            string draft = File.ReadAllText(opt.Draft);
            string spliced = Splicer.Splice(File.ReadAllText(opt.Src), opt.Func, draft, null, Headers.GetGame(opt.Unit));
            src = $"build/match/{opt.Unit}.{opt.Func}.{Environment.ProcessId}.c";    // per process: two drafts of one function can be checked at once
            Directory.CreateDirectory(Path.GetDirectoryName(src)!);
            File.WriteAllText(src, spliced);
            File.WriteAllText($"build/match/{opt.Unit}.{opt.Func}.c", spliced);    // last checked, to read
            include = Headers.WriteOverride(opt.Unit, opt.Func, Splicer.GetPrototype(draft, opt.Func));
        }
        var target = Build.LoadTarget(opt.Unit);
        var ours = Build.Compile(opt.Unit, src, opt.Defines, opt.Func, include, Splicer.GetLineRange(File.ReadAllText(src), opt.Func));
        if (opt.Draft != "")
        {
            File.Delete(src);
            if (include != "")
                Directory.Delete(include, true);
        }
        if (ours is null)
            return 2;
        if (!target.Funcs.ContainsKey(opt.Func))
            throw new KeyNotFoundException($"{opt.Func} is not a function of {opt.Unit}");
        if (!ours.Funcs.ContainsKey(opt.Func))
        {
            Console.WriteLine($"{opt.Func}: missing from the compiled unit");
            return 1;
        }
        var diff = Compare.Run(target, ours, opt.Func);
        var (tf, of) = (target.Funcs[opt.Func], ours.Funcs[opt.Func]);
        string size = tf.Size == of.Size ? "" : $", size {of.Size / 4} words, target {tf.Size / 4}";
        string regs = diff.RegisterOnly > 0 ? $" ({diff.RegisterOnly} register-only)" : "";
        Console.WriteLine(diff.Differ == 0 ? $"{opt.Func}: match, {diff.Words} words"
                                           : $"{opt.Func}: {diff.Differ} of {diff.Words} words differ{regs}{size}");
        if (diff.Differ == 0 && opt.Side < 0)
            return 0;
        var tText = Disasm.Run(target, opt.Func);
        var oText = Disasm.Run(ours, opt.Func);
        string Text(Dictionary<uint, string> text, uint? off) => off is uint o && text.TryGetValue(o, out var s) ? s : "";
        if (opt.Side >= 0)
        {
            int rows = opt.Side == 0 ? diff.Rows.Count : Math.Min(opt.Side, diff.Rows.Count);
            Console.WriteLine($"{"",6} {"target",-44} ours");
            for (int i = 0; i < rows; i++)
            {
                var r = diff.Rows[i];
                char mark = r.Kind switch { RowKind.Same => ' ', RowKind.Registers => 'r', _ => '*' };
                Console.WriteLine($"{mark}{i * 4,5:x} {Text(tText, r.Target),-44} {Text(oText, r.Ours)}");
            }
        }
        else
        {
            foreach (var (r, i) in diff.Rows.Select((r, i) => (r, i)).Where(x => x.r.Kind != RowKind.Same).Take(opt.Shown))
                Console.WriteLine($"  +{i * 4:x3} {Text(tText, r.Target),-44} | {Text(oText, r.Ours)}");
        }
        return diff.Differ == 0 ? 0 : 1;
    }

    public static int ListUnit(Options opt)
    {
        var target = Build.LoadTarget(opt.Unit);
        var ours = Build.Compile(opt.Unit, opt.Src, opt.Defines, null);
        if (ours is null)
            return 2;
        var output = new StringBuilder("name\twords\tdiffer\tregisters\tsource\n");
        foreach (var (name, f) in target.Funcs.Where(kv => kv.Value.Size > 0).OrderBy(kv => kv.Value.Value))
        {
            if (!ours.Funcs.ContainsKey(name))
            {
                output.Append($"{name}\t{f.Size / 4}\t{f.Size / 4}\t0\tmissing\n");
                continue;
            }
            var diff = Compare.Run(target, ours, name);
            string source = ours.SymbolNames.Contains(name + ".NON_MATCHING") ? "asm" : "c";
            output.Append($"{name}\t{f.Size / 4}\t{diff.Differ}\t{diff.RegisterOnly}\t{source}\n");
        }
        Console.Out.Write(output);
        return 0;
    }

    public static int Splice(Options opt)
    {
        if (opt.Asm)
        {
            File.WriteAllText(opt.Out != "" ? opt.Out : opt.Src, Splicer.SpliceAsm(File.ReadAllText(opt.Src), opt.Func));
            return 0;
        }
        string text = Splicer.Splice(File.ReadAllText(opt.Src), opt.Func, File.ReadAllText(opt.Draft),
                                     opt.HasNonmatching ? opt.Nonmatching : null, Headers.GetGame(opt.Unit));
        File.WriteAllText(opt.Out != "" ? opt.Out : opt.Src, text);
        return 0;
    }

    public static int ComparePrototype(Options opt)
    {
        string game = Headers.GetGame(opt.Unit);
        string proto = Splicer.GetPrototype(File.ReadAllText(opt.Draft), opt.Func);
        if (!Headers.GetIndex(game).TryGetValue(opt.Func, out var entry))
        {
            Console.WriteLine($"{opt.Func}\tmissing\t\t{proto}");
            return 1;
        }
        bool same = Headers.GetTypes(entry.Decl) == Headers.GetTypes(proto);
        Console.WriteLine($"{opt.Func}\t{(same ? "same" : "differs")}\t{entry.Decl}\t{proto}");
        return same ? 0 : 1;
    }

    static readonly string[] RegisterNames =
        "zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra".Split(' ');

    /// m2c reads named registers; the split writes numbers for the Sony assembler.
    public static int RunM2c(Options opt)
    {
        string game = Headers.GetGame(opt.Unit), dir = $"build/match/m2c/{opt.Unit}";
        Directory.CreateDirectory(dir);
        var files = new List<string>();
        foreach (var func in opt.Funcs)
        {
            string asm = $"asm/{game}/nonmatchings/{opt.Unit[(game.Length + 1)..]}/{func}.s";
            if (!File.Exists(asm))
                throw new FileNotFoundException($"no asm for {func} in {opt.Unit} ({asm})");
            string text = Regex.Replace(File.ReadAllText(asm), @"\$(\d+)\b", m => "$" + RegisterNames[int.Parse(m.Groups[1].Value)]);
            text += GetJumpTables(game, text);
            text = Regex.Replace(text, @"\blit_Jtbl", "jtbl_");    // m2c finds a jump table by its name
            files.Add($"{dir}/{func}.s");
            File.WriteAllText(files[^1], text);
        }
        string python = ".venv/bin/python";
        if (!File.Exists(python) || Build.Run(python, ["-c", "import m2c.main"], quiet: true).Code != 0)
            throw new FileNotFoundException("no m2c in .venv: run dotnet configure.cs (it installs requirements.txt)");
        string context = Build.WriteContext(opt.Unit);
        var (code, _) = Build.Run(python, ["-m", "m2c.main", "-t", "mipsel-gcc-c", "--context", context, .. files], quiet: false);
        return code == 0 ? 0 : 2;
    }

    /// The .rodata of each jump table the function reads, from the data asm of the unit that holds it.
    static string GetJumpTables(string game, string text)
    {
        var tables = Regex.Matches(text, @"%hi\((lit_Jtbl\w+)\)").Select(m => m.Groups[1].Value).Distinct().ToList();
        if (tables.Count == 0)
            return "";
        var result = new StringBuilder();
        foreach (var path in Directory.GetFiles($"asm/{game}", "*.data.s", SearchOption.AllDirectories))
        {
            string data = File.ReadAllText(path);
            foreach (var name in tables.Where(t => data.Contains($"dlabel {t}\n")).ToList())
            {
                var block = Regex.Match(data, $@"dlabel {name}\n(.*?)enddlabel {name}", RegexOptions.Singleline);
                result.Append($"\n.section .rodata\nglabel {name}\n{block.Groups[1].Value}");
                tables.Remove(name);
            }
            if (tables.Count == 0)
                break;
        }
        return result.ToString();
    }

    public static int SetIncludes(Options opt)
    {
        string text = File.ReadAllText(opt.Src);
        string updated = Headers.SetIncludes(text, Headers.GetGame(opt.Unit));
        if (updated != text)
            File.WriteAllText(opt.Src, updated);
        return 0;
    }
}

static class Build
{
    /// The unit's asm object, built by ninja when missing or older than its asm.
    public static ObjectFile LoadTarget(string unit)
    {
        string obj = $"build/asm/{unit}.o", asm = $"asm/{unit}.s";
        if (!File.Exists(asm))
            throw new FileNotFoundException($"no unit {unit} ({asm})");
        if (!File.Exists(obj) || File.GetLastWriteTimeUtc(obj) < File.GetLastWriteTimeUtc(asm))
            Run("tools/bin/ninja", ["-v", obj], quiet: true);
        var target = new ObjectFile(obj);
        string data = $"build/asm/{unit}.data.o", dataAsm = $"asm/{unit}.data.s";
        if (!File.Exists(data) && File.Exists(dataAsm))    // a data unit links its data from C
        {
            data = $"build/match/{unit}.data.o";
            Directory.CreateDirectory(Path.GetDirectoryName(data)!);
            if (!File.Exists(data) || File.GetLastWriteTimeUtc(data) < File.GetLastWriteTimeUtc(dataAsm))
                Run("tools/bin/psp-as", ["-EL", "-march=allegrex", "-Ibuild/include", "-o", data, dataAsm], quiet: false);
        }
        if (File.Exists(data))
            target.DataObject = new ObjectFile(data);
        return target;
    }

    /// Compiles SRC with the unit's cc command from build.ninja into build/match/<unit>.o; null on an error.
    public static ObjectFile? Compile(string unit, string src, List<string> defines, string? func, string include = "", (int First, int Last)? lines = null)
    {
        var (command, cflags, includes) = ReadCcCommand(unit);
        if (include != "")
            includes = $"-I{include} {includes}";
        string obj = $"build/match/{unit}.{func}.{Environment.ProcessId}.o";
        Directory.CreateDirectory(Path.GetDirectoryName(obj)!);
        File.Delete(obj);
        string flags = cflags + string.Concat(defines.Select(d => $" -D{d}"));
        string line = command.Replace("$cflags", flags).Replace("$includes", includes)
                             .Replace("$out", obj).Replace("$in", ShellQuote(src));
        var (code, output) = Run("/bin/sh", ["-c", line], quiet: true);
        var bad = func is null ? [] : GetBadWarnings(output, src, lines);
        if (code != 0 || !File.Exists(obj) || bad.Count > 0)
        {
            foreach (var l in (code != 0 || !File.Exists(obj) ? output.Split('\n').Where(l => l != "") : bad).Take(func is null ? 400 : 30))
                Console.WriteLine(l);
            return null;
        }
        var result = new ObjectFile(obj);
        AppDomain.CurrentDomain.ProcessExit += (_, _) => File.Delete(obj);    // the disassembler reads it until exit
        File.Delete(obj + ".d");
        return result;
    }

    /// build/match/ctx_<game>.c: common.h and every header of the game, preprocessed with the unit's flags.
    public static string WriteContext(string unit)
    {
        string game = Headers.GetGame(unit), ctx = $"build/match/ctx_{game}.c";
        var headers = Directory.GetFiles($"include/{game}", "*.h", SearchOption.AllDirectories).Order(StringComparer.Ordinal).ToList();
        var newest = headers.Concat(Directory.GetFiles("include", "*.h")).Max(File.GetLastWriteTimeUtc);
        if (File.Exists(ctx) && File.GetLastWriteTimeUtc(ctx) > newest)
            return ctx;
        var (command, cflags, includes) = ReadCcCommand(unit);
        string src = ctx + ".in";
        Directory.CreateDirectory(Path.GetDirectoryName(ctx)!);
        File.WriteAllText(src, "#include \"common.h\"\n" +
            string.Concat(headers.Select(h => $"#include \"{Path.GetRelativePath($"include/{game}", h)}\"\n")));
        string compiler = command.Split(' ')[0];
        string flags = string.Join(' ', (cflags + " " + includes).Split(' ').Where(f => f.StartsWith("-I") || f.StartsWith("-D") && !f.Contains("ASM_DIR")));
        var (code, output) = Run("/bin/sh", ["-c", $"{compiler} -E -P {flags} -x c {ShellQuote(src)} -o {ShellQuote(ctx)}"], quiet: true);
        File.Delete(src);
        if (code != 0)
            throw new InvalidDataException($"{nameof(WriteContext)}: preprocessing the headers failed\n{output}");
        return ctx;
    }

    /// Warnings that change the object (int/pointer conversions, implicit declarations) on a line of the
    /// function; the rest of the unit may have its own.
    static List<string> GetBadWarnings(string output, string src, (int First, int Last)? lines)
    {
        var bad = new List<string>();
        if (lines is null)
            return bad;
        var at = new Regex(@"^(.*?):(\d+): warning: (.*)$");
        foreach (var l in output.Split('\n'))
        {
            var m = at.Match(l);
            if (!m.Success || Path.GetFullPath(m.Groups[1].Value) != Path.GetFullPath(src))
                continue;
            int line = int.Parse(m.Groups[2].Value);
            if (line >= lines.Value.First && line <= lines.Value.Last &&
                Regex.IsMatch(m.Groups[3].Value, "makes (pointer from integer|integer from pointer)|implicit declaration of function"))
                bad.Add(l);
        }
        return bad;
    }

    static string ShellQuote(string s) => "'" + s.Replace("'", "'\\''") + "'";

    static (string Command, string Cflags, string Includes) ReadCcCommand(string unit)
    {
        string command = "", cflags = "", includes = "";
        string head = $"build build/src/{unit}.o: cc ";
        bool inRule = false, inBuild = false;
        foreach (var line in File.ReadLines("build.ninja"))
        {
            if (line.StartsWith("rule "))
                inRule = line == "rule cc";
            else if (line.StartsWith("build "))
            {
                if (inBuild)
                    break;
                inBuild = line.StartsWith(head);
            }
            else if (inRule && line.StartsWith("  command = "))
                command = line["  command = ".Length..];
            else if (inBuild && line.StartsWith("  cflags = "))
                cflags = line["  cflags = ".Length..];
            else if (inBuild && line.StartsWith("  includes = "))
                includes = line["  includes = ".Length..];
        }
        if (command == "" || includes == "")
            throw new KeyNotFoundException($"build.ninja has no C object for {unit}");
        return (command, cflags, includes);
    }

    public static (int Code, string Output) Run(string file, string[] args, bool quiet)
    {
        var start = new ProcessStartInfo(file, args)
        {
            RedirectStandardOutput = true,
            RedirectStandardError = true,
        };
        using var p = Process.Start(start)!;
        var err = p.StandardError.ReadToEndAsync();
        string output = p.StandardOutput.ReadToEnd();
        p.WaitForExit();
        output += err.Result;
        if (!quiet && output != "")
            Console.Write(output);
        return (p.ExitCode, output);
    }
}

record struct Symbol(string Name, uint Value, uint Size, byte Info, ushort Shndx)
{
    public bool IsSection => (Info & 0xF) == 3;
    public bool IsFunc => (Info & 0xF) == 2;
}

record struct Rel(int Type, Symbol Sym);

/// A relocatable MIPS object: .text, its functions and the relocations of .text by offset.
class ObjectFile
{
    public readonly string Path = "";
    public readonly byte[] Data;
    public readonly int TextIndex = -1;
    public readonly uint TextOffset, TextSize;
    public readonly Dictionary<string, Symbol> Funcs = new();
    public readonly Dictionary<string, Symbol> Symbols = new();
    public ObjectFile? DataObject;    // the unit's data object, for a target
    public readonly HashSet<string> SymbolNames = new();
    public readonly Dictionary<uint, Rel> Rels = new();
    public readonly Dictionary<uint, uint?> HiPairs = new();    // offset of the LO16 entry after each HI16 entry
    public readonly List<string> SectionNames = new();

    public ObjectFile(string path)
    {
        Path = path;
        Data = File.ReadAllBytes(path);
        var data = Data;
        if (data.Length < 52 || data[0] != 0x7F || data[1] != 'E')
            throw new InvalidDataException("not an ELF file");
        uint shoff = U32(32);
        int shentsize = U16(46), shnum = U16(48), shstrndx = U16(50);
        var sections = new List<(uint Name, uint Type, uint Offset, uint Size, uint Link, uint Info)>();
        for (int i = 0; i < shnum; i++)
        {
            int s = (int)shoff + i * shentsize;
            sections.Add((U32(s), U32(s + 4), U32(s + 16), U32(s + 20), U32(s + 24), U32(s + 28)));
        }
        uint names = sections[shstrndx].Offset;
        foreach (var s in sections)
            SectionNames.Add(ReadCString((int)(names + s.Name)));
        TextIndex = SectionNames.IndexOf(".text");
        if (TextIndex >= 0)
            (TextOffset, TextSize) = (sections[TextIndex].Offset, sections[TextIndex].Size);
        int symtab = sections.FindIndex(s => s.Type == 2);
        var symbols = new List<Symbol>();
        if (symtab >= 0)
        {
            var st = sections[symtab];
            uint strtab = sections[(int)st.Link].Offset;
            for (uint at = st.Offset; at + 16 <= st.Offset + st.Size; at += 16)
            {
                var info = Data[at + 12];
                ushort shndx = U16((int)at + 14);
                string name = (info & 0xF) == 3 ? SectionNames[shndx] : ReadCString((int)(strtab + U32((int)at)));
                var sym = new Symbol(name, U32((int)at + 4), U32((int)at + 8), info, shndx);
                symbols.Add(sym);
                if (name != "")
                    SymbolNames.Add(name);
                if (name != "" && shndx != 0 && !sym.IsSection)
                    Symbols[name] = sym;
                if (sym.IsFunc && shndx == TextIndex)
                    Funcs[name] = sym;
            }
        }
        foreach (var s in sections)
            if (s.Type == 9 && s.Info == TextIndex)
                for (uint at = s.Offset; at + 8 <= s.Offset + s.Size; at += 8)
                {
                    uint info = U32((int)at + 4);
                    Rels[U32((int)at)] = new Rel((int)(info & 0xFF), symbols[(int)(info >> 8)]);
                    if ((info & 0xFF) == 5)
                        HiPairs[U32((int)at)] = at + 16 <= s.Offset + s.Size && (U32((int)at + 12) & 0xFF) == 6 ? U32((int)at + 8) : null;
                }
    }

    public uint U32(int offset) => BinaryPrimitives.ReadUInt32LittleEndian(Data.AsSpan(offset));
    public ushort U16(int offset) => BinaryPrimitives.ReadUInt16LittleEndian(Data.AsSpan(offset));
    public uint GetWord(uint textOffset) => U32((int)(TextOffset + textOffset));

    string ReadCString(int offset)
    {
        int end = Array.IndexOf(Data, (byte)0, offset);
        return Encoding.Latin1.GetString(Data, offset, end - offset);
    }
}

enum RowKind { Same, Registers, Differ }

record struct Row(uint? Target, uint? Ours, RowKind Kind);

record FuncDiff(int Words, int Differ, int RegisterOnly, List<Row> Rows);

static class Compare
{
    const int R26 = 4, HI16 = 5, LO16 = 6, PC16 = 10;

    public static FuncDiff Run(ObjectFile target, ObjectFile ours, string func)
    {
        var (t, o) = (target.Funcs[func], ours.Funcs[func]);
        int tn = (int)(t.Size / 4), on = (int)(o.Size / 4), n = Math.Max(tn, on);
        var rows = new List<Row>(n);
        int differ = 0, registers = 0;
        for (int i = 0; i < n; i++)
        {
            uint? ta = i < tn ? t.Value + (uint)i * 4 : null, oa = i < on ? o.Value + (uint)i * 4 : null;
            var kind = RowKind.Differ;
            if (ta is uint a && oa is uint b)
            {
                var (tk, tw) = GetKey(target, a, t.Value);
                var (ok, ow) = GetKey(ours, b, o.Value);
                bool paired = IsSamePair(target, a, t.Value, ours, b, o.Value);
                if (paired && (tk == ok && tw == ow || IsSameData(target, ours, a, b) || IsSameBranch(target, a, t.Value, ours, b, o.Value)))
                    kind = RowKind.Same;
                else if (paired && tk == ok && Mips.MaskRegisters(tw) == Mips.MaskRegisters(ow))
                    kind = RowKind.Registers;
            }
            if (kind != RowKind.Same)
                differ++;
            if (kind == RowKind.Registers)
                registers++;
            rows.Add(new Row(ta, oa, kind));
        }
        return new FuncDiff(tn, differ, registers, rows);
    }

    /// The relocation of a word as text and the word, with the target field of a jump into .text replaced by
    /// its distance from the function start.
    static (string Key, uint Word) GetKey(ObjectFile obj, uint offset, uint funcStart)
    {
        uint word = obj.GetWord(offset);
        if (!obj.Rels.TryGetValue(offset, out var rel))
            return ("", word);
        if (rel.Type == R26 && rel.Sym.IsSection && rel.Sym.Shndx == obj.TextIndex)
        {
            long distance = (long)((word & 0x03FFFFFF) << 2) - funcStart;
            return ($"{rel.Type}:.text{distance:+0;-0}", word & 0xFC000000);
        }
        if (rel.Type == R26 && !rel.Sym.IsSection && rel.Sym.Shndx == obj.TextIndex && IsInFunc(obj, rel.Sym.Value, funcStart))
        {
            long distance = rel.Sym.Value + (long)((word & 0x03FFFFFF) << 2) - funcStart;    // a label inside the function
            return ($"{rel.Type}:.text{distance:+0;-0}", word & 0xFC000000);
        }
        return ($"{rel.Type}:{rel.Sym.Name}", word);
    }

    static bool IsInFunc(ObjectFile obj, uint address, uint funcStart) =>
        obj.Funcs.Values.Any(f => f.Value == funcStart && address >= funcStart && address < funcStart + f.Size);

    /// GAS puts each HI16 entry before a LO16 with the same symbol and addend, and the PRX writer takes the HI16's
    /// target from that LO16. A HI16 whose LO16 has another target reorders the PRX relocations; which of several
    /// LO16s of one target it pairs with does not (Sony as 2.14 picks the first, binutils 2.44 the last).
    static bool IsSamePair(ObjectFile target, uint tOffset, uint tStart, ObjectFile ours, uint oOffset, uint oStart)
    {
        bool tHi = target.HiPairs.TryGetValue(tOffset, out var tp), oHi = ours.HiPairs.TryGetValue(oOffset, out var op);
        if (!tHi || !oHi)
            return true;
        (string, uint)? GetLoTarget(ObjectFile obj, uint? lo) =>
            lo is uint at ? (obj.Rels[at].Sym.Name, obj.GetWord(at) & 0xFFFF) : null;
        return GetLoTarget(target, tp) == GetLoTarget(ours, op);
    }

    /// A branch to a global label of the unit keeps an R_MIPS_PC16 relocation in one object and is resolved
    /// in the other: compares the opcode, registers and target relative to the function.
    static bool IsSameBranch(ObjectFile target, uint tOffset, uint tStart, ObjectFile ours, uint oOffset, uint oStart)
    {
        bool tRel = target.Rels.TryGetValue(tOffset, out var tr) && tr.Type == PC16;
        bool oRel = ours.Rels.TryGetValue(oOffset, out var or) && or.Type == PC16;
        if (!tRel && !oRel)
            return false;
        uint tw = target.GetWord(tOffset), ow = ours.GetWord(oOffset);
        if ((tw & 0xFFFF0000) != (ow & 0xFFFF0000))
            return false;
        long? GetDistance(ObjectFile obj, bool hasRel, Rel rel, uint offset, uint word, uint start) =>
            !hasRel ? offset + 4 + (short)(word & 0xFFFF) * 4L - start
            : rel.Sym.Shndx == obj.TextIndex && !rel.Sym.IsSection ? (long)rel.Sym.Value - start : null;
        var td = GetDistance(target, tRel, tr, tOffset, tw, tStart);
        var od = GetDistance(ours, oRel, or, oOffset, ow, oStart);
        return td is not null && td == od;
    }

    /// A data unit's C object refers to its own data by section (.rodata+8) where the asm object names the
    /// label of the unit's data object: compares the label's section and offset instead.
    static bool IsSameData(ObjectFile target, ObjectFile ours, uint tOffset, uint oOffset)
    {
        if (!target.Rels.TryGetValue(tOffset, out var tr) || !ours.Rels.TryGetValue(oOffset, out var or) ||
            tr.Type != or.Type || !or.Sym.IsSection || tr.Sym.IsSection || target.DataObject is not ObjectFile data ||
            !data.Symbols.TryGetValue(tr.Sym.Name, out var label) || data.SectionNames[label.Shndx] != or.Sym.Name)
            return false;
        uint tw = target.GetWord(tOffset), ow = ours.GetWord(oOffset);
        if ((tw & 0xFFFF0000) != (ow & 0xFFFF0000))
            return false;
        uint address = label.Value + (uint)(short)(tw & 0xFFFF);
        return or.Type switch
        {
            HI16 => (ow & 0xFFFF) == (((address + 0x8000) >> 16) & 0xFFFF),
            LO16 => (ow & 0xFFFF) == (address & 0xFFFF),
            _ => false,
        };
    }
}

static class Mips
{
    /// The word without its register fields, to tell differences in register allocation alone.
    public static uint MaskRegisters(uint word)
    {
        uint op = word >> 26;
        return op switch
        {
            0 or 0x1C or 0x1F => word & ~0x03FFF800u,           // rs, rt, rd
            2 or 3 => word,                                     // j, jal
            0x11 => word & (((word >> 21) & 0x1F) >= 0x10 ? ~0x001FFFC0u : ~0x001FF800u),  // ft fs fd; rt fs
            0x18 or 0x19 or 0x1B or 0x3C or 0x3D or 0x3F => word & ~0x007F7F7Fu,          // VFPU vt vs vd
            _ => word & ~0x03FF0000u,                           // rs, rt
        };
    }
}

static class Disasm
{
    static readonly Regex InsnLine = new(@"^\s*([0-9a-f]+):\t[0-9a-f]{8} \t(.*)$");
    static readonly Regex RelLine = new(@"^\s*([0-9a-f]+): (R_MIPS_\w+)\s+(\S+)");

    /// Text of each instruction of FUNC by .text offset, with its relocation symbol.
    public static Dictionary<uint, string> Run(ObjectFile obj, string func)
    {
        var f = obj.Funcs[func];
        var (_, output) = Build.Run("tools/bin/psp-objdump",
            ["-d", "-r", "-z", "-j", ".text", $"--start-address=0x{f.Value:x}", $"--stop-address=0x{f.Value + f.Size:x}", obj.Path],
            quiet: true);
        var text = new Dictionary<uint, string>();
        uint last = 0;
        foreach (var line in output.Split('\n'))
        {
            if (InsnLine.Match(line) is { Success: true } m)
            {
                last = Convert.ToUInt32(m.Groups[1].Value, 16);
                text[last] = m.Groups[2].Value.Replace('\t', ' ').Trim();
            }
            else if (RelLine.Match(line) is { Success: true } r && text.ContainsKey(last))
            {
                string kind = r.Groups[2].Value switch { "R_MIPS_HI16" => "hi", "R_MIPS_LO16" => "lo",
                                                         "R_MIPS_26" => "j", var k => k };
                string sym = r.Groups[3].Value;
                if (kind == "j" && sym == ".text")
                    continue;
                string pair = kind == "hi" && obj.HiPairs.TryGetValue(last, out var lo)
                    ? lo is uint l ? $" lo {((long)l < f.Value ? "-" : "+")}{Math.Abs((long)l - f.Value):x3}" : " no lo" : "";
                text[last] = kind == "j" ? Regex.Replace(text[last], @" .*", " " + sym) : $"{text[last]} [{kind} {sym}{pair}]";
            }
        }
        return text;
    }
}

enum ItemKind { Directive, Decl, IncludeAsm, Func }

record Item(int Start, int End, ItemKind Kind, string Name)
{
    public string GetText(string s) => s[Start..End];
}

/// Splits C source into top-level items and puts a draft's definition into a unit.
static class Splicer
{
    static readonly Regex IncludeAsm = new(@"^INCLUDE_ASM\(\s*(\w+)\s*\)\s*;");
    static readonly Regex Ident = new(@"(\w+)\s*$");

    static readonly Regex Prototype = new(@"^[^=]*\w\s*\([^{}]*\)\s*(__attribute__\s*\(\(.*\)\))?\s*;$", RegexOptions.Singleline);

    /// A prototype or extern: what the generated headers declare and a unit must not.
    public static bool IsDeclaration(string item)
    {
        string text = Normalize(item);
        return text.StartsWith("extern ") || !text.StartsWith("typedef ") && !text.StartsWith("INCLUDE_") && Prototype.IsMatch(text);
    }

    /// The prototype of FUNC's definition in the draft, normalized to one line.
    public static string GetPrototype(string draft, string func)
    {
        var item = Parse(draft).First(i => i.Kind == ItemKind.Func && i.Name == func);
        string text = StripComments(item.GetText(draft));
        return Normalize(text[..text.IndexOf('{')]) + ";";
    }

    public static string Splice(string unit, string func, string draft, string? nonmatching, string game)
    {
        var draftItems = Parse(draft);
        var local = draftItems.Where(i => i.Kind == ItemKind.Decl && IsDeclaration(i.GetText(draft))).ToList();
        if (local.Count > 0)
            throw new ArgumentException($"the draft declares {string.Join(", ", local.Select(i => $"`{Normalize(i.GetText(draft))}`"))}; " +
                                        $"include/{game}/ declares every function and global (no local prototypes or externs)");
        int defIndex = draftItems.FindIndex(i => i.Kind == ItemKind.Func && i.Name == func);
        if (defIndex < 0)
            throw new ArgumentException($"the draft has no definition of {func}");
        var def = draftItems[defIndex];
        string body = draft[def.Start..(draftItems.Count > defIndex + 1 ? draftItems[^1].End : def.End)].TrimEnd();
        if (nonmatching is not null)
            body = $"#ifdef NON_MATCHING\n/* {nonmatching.Replace("*/", "* /")} */\n{body}\n#else\nINCLUDE_ASM({func});\n#endif";

        unit = unit.Replace("#include \"include_asm.h\"", "#include \"common.h\"");
        var items = Parse(unit);
        var have = items.Select(i => Normalize(i.GetText(unit))).ToHashSet();
        var (start, end) = FindSlot(unit, items, func);
        string before = unit[..start].TrimEnd('\n'), after = unit[end..].TrimStart('\n');
        unit = before + (before == "" ? "" : "\n\n") + body + (after == "" ? "\n" : "\n\n" + after);

        var add = draftItems.Take(defIndex)
                            .Where(i => !have.Contains(Normalize(i.GetText(draft))) &&
                                        Normalize(i.GetText(draft)) != "#include \"common.h\"")
                            .Select(i => i.GetText(draft).TrimEnd()).ToList();
        if (add.Count == 0)
            return Headers.SetIncludes(unit, game);
        items = Parse(unit);
        var first = items.FirstOrDefault(i => i.Kind is ItemKind.IncludeAsm or ItemKind.Func ||
                                              Normalize(i.GetText(unit)) == "#ifdef NON_MATCHING");
        int at = first is null ? unit.Length : first.Start;
        string text = string.Join("\n", add);
        bool afterDecl = items.Any(i => i.End <= at && i.Kind == ItemKind.Decl);
        return Headers.SetIncludes(unit[..at].TrimEnd('\n') + (afterDecl ? "\n" : "\n\n") + text + "\n\n" + unit[at..], game);
    }

    /// The first and last line of FUNC's C definition in the unit; null when it is INCLUDE_ASM.
    public static (int First, int Last)? GetLineRange(string unit, string func)
    {
        var def = Parse(unit).FirstOrDefault(i => i.Kind == ItemKind.Func && i.Name == func);
        if (def is null)
            return null;
        int Line(int offset) => unit.AsSpan(0, offset).Count('\n') + 1;
        return (Line(def.Start), Line(Math.Max(def.Start, def.End - 1)));
    }

    public static string SpliceAsm(string unit, string func)
    {
        var (start, end) = FindSlot(unit, Parse(unit), func);
        return unit[..start] + $"INCLUDE_ASM({func});" + unit[end..];
    }

    /// The text range FUNC takes in the unit: its NON_MATCHING block, INCLUDE_ASM line or C definition.
    static (int Start, int End) FindSlot(string unit, List<Item> items, string func)
    {
        int i = items.FindIndex(x => x.Kind == ItemKind.IncludeAsm && x.Name == func);
        if (i >= 0)
        {
            if (i >= 2 && i + 1 < items.Count && Normalize(items[i - 1].GetText(unit)) == "#else" &&
                Normalize(items[i + 1].GetText(unit)) == "#endif")
            {
                for (int j = i - 2; j >= 0 && items[j].Kind != ItemKind.IncludeAsm; j--)
                    if (Normalize(items[j].GetText(unit)) == "#ifdef NON_MATCHING")
                        return (items[j].Start, items[i + 1].End);
            }
            return (items[i].Start, items[i].End);
        }
        i = items.FindIndex(x => x.Kind == ItemKind.Func && x.Name == func);
        if (i >= 0)
            return (items[i].Start, items[i].End);
        throw new ArgumentException($"the unit has no INCLUDE_ASM or definition of {func}");
    }

    public static string Normalize(string s) => Regex.Replace(StripComments(s), @"\s+", " ").Trim();

    public static string StripComments(string s) => Regex.Replace(s, @"/\*.*?\*/|//[^\n]*", "", RegexOptions.Singleline);

    /// Top-level items: preprocessor lines, declarations ending in ';' and function definitions. A comment
    /// belongs to the item after it.
    public static List<Item> Parse(string s)
    {
        var items = new List<Item>();
        int i = 0;
        while (true)
        {
            while (i < s.Length && char.IsWhiteSpace(s[i]))
                i++;
            if (i >= s.Length)
                break;
            int start = i;
            i = SkipComments(s, i);
            if (i >= s.Length)
                break;
            if (s[i] == '#')
            {
                while (i < s.Length && s[i] != '\n')
                    i += s[i] == '\\' && i + 1 < s.Length ? 2 : 1;
                items.Add(new Item(start, i, ItemKind.Directive, ""));
                continue;
            }
            int head = i, braces = 0, parens = 0, firstBrace = -1;
            while (i < s.Length)
            {
                char c = s[i];
                if (c == '/' && i + 1 < s.Length && (s[i + 1] == '*' || s[i + 1] == '/'))
                {
                    i = SkipComments(s, i);
                    continue;
                }
                if (c is '"' or '\'')
                {
                    i = SkipLiteral(s, i);
                    continue;
                }
                i++;
                if (c == '(') parens++;
                else if (c == ')') parens--;
                else if (c == '{')
                {
                    if (braces == 0 && firstBrace < 0)
                        firstBrace = i - 1;
                    braces++;
                }
                else if (c == '}')
                {
                    braces--;
                    if (braces == 0 && firstBrace >= 0 && StripComments(s[head..firstBrace]).TrimEnd().EndsWith(')'))
                    {
                        items.Add(new Item(start, i, ItemKind.Func, GetFuncName(StripComments(s[head..firstBrace]))));
                        break;
                    }
                }
                else if (c == ';' && braces == 0 && parens == 0)
                {
                    var m = IncludeAsm.Match(s[head..i]);
                    items.Add(new Item(start, i, m.Success ? ItemKind.IncludeAsm : ItemKind.Decl,
                                       m.Success ? m.Groups[1].Value : ""));
                    break;
                }
            }
            if (items.Count == 0 || items[^1].Start != start)
                items.Add(new Item(start, i, ItemKind.Decl, ""));
        }
        return items;
    }

    /// The name before the parameter list: the identifier before the first '(' that does not open a
    /// pointer declarator, so `void (*f(s32 a))(void)` gives f.
    static string GetFuncName(string head)
    {
        for (int i = 0; i < head.Length; i++)
        {
            if (head[i] != '(' || head[(i + 1)..].TrimStart().StartsWith('*'))
                continue;
            var m = Ident.Match(head[..i]);
            if (m.Success)
                return m.Groups[1].Value;
        }
        return "";
    }

    static int SkipComments(string s, int i)
    {
        while (i + 1 < s.Length && s[i] == '/')
        {
            if (s[i + 1] == '*')
            {
                int end = s.IndexOf("*/", i + 2, StringComparison.Ordinal);
                i = end < 0 ? s.Length : end + 2;
            }
            else if (s[i + 1] == '/')
            {
                int end = s.IndexOf('\n', i);
                i = end < 0 ? s.Length : end;
            }
            else
                break;
            while (i < s.Length && char.IsWhiteSpace(s[i]))
                i++;
        }
        return i;
    }

    static int SkipLiteral(string s, int i)
    {
        char quote = s[i++];
        while (i < s.Length && s[i] != quote)
            i += s[i] == '\\' ? 2 : 1;
        return i + 1;
    }
}

/// The generated declaration headers, include/<game>/<unit>.h: which one declares a symbol.
static class Headers
{
    static readonly Regex DeclName = new(@"([A-Za-z_]\w*)(?=[(\[;)])");
    static readonly Regex Word = new(@"\b[A-Za-z_]\w*\b");
    static readonly Regex NotCode = new(@"/\*.*?\*/|//[^\n]*|""(\\.|[^""\\])*""|'(\\.|[^'\\])*'|^\s*#[^\n]*|INCLUDE_(ASM|DATA)\(\s*\w+\s*\)",
                                        RegexOptions.Singleline | RegexOptions.Multiline);
    static readonly Regex IncludeLine = new(@"^#include ""([^""]+)""[ \t]*\n", RegexOptions.Multiline);
    static readonly Dictionary<string, Dictionary<string, (string Header, string Decl)>> Indexes = new();

    public static string GetGame(string unit) => unit.Split('/')[0];

    /// symbol -> (header path under include/<game>, its declaration line)
    public static Dictionary<string, (string Header, string Decl)> GetIndex(string game)
    {
        if (Indexes.TryGetValue(game, out var index))
            return index;
        Indexes[game] = index = new();
        string dir = $"include/{game}";
        if (!Directory.Exists(dir))
            return index;
        foreach (var path in Directory.EnumerateFiles(dir, "*.h", SearchOption.AllDirectories))
        {
            string header = Path.GetRelativePath(dir, path).Replace('\\', '/');
            foreach (var line in File.ReadLines(path))
                if (line.Length > 0 && line[0] is not ('#' or '/') && line.EndsWith(';') && DeclName.Match(line) is { Success: true } m)
                    index.TryAdd(m.Groups[1].Value, (header, line));
        }
        return index;
    }

    /// TEXT with its includes of include/<game>/ headers replaced by the headers declaring the symbols its C uses,
    /// sorted, after the common.h include.
    public static string SetIncludes(string text, string game)
    {
        const string common = "#include \"common.h\"\n";
        int at = text.IndexOf(common, StringComparison.Ordinal);
        if (at < 0)
            return text;
        var index = GetIndex(game);
        var used = Word.Matches(NotCode.Replace(text, " ")).Select(m => m.Value).ToHashSet();
        var headers = used.Where(index.ContainsKey).Select(n => index[n].Header).Distinct().Order(StringComparer.Ordinal).ToList();
        string before = text[..(at + common.Length)], after = text[(at + common.Length)..];
        after = IncludeLine.Replace(after, m => File.Exists($"include/{game}/{m.Groups[1].Value}") ? "" : m.Value);
        return before + string.Concat(headers.Select(h => $"#include \"{h}\"\n")) + "\n" + after.TrimStart('\n');
    }

    /// For a check of FUNC: a copy of FUNC's header under build/match/inc/<unit>.<func>/ with FUNC declared as
    /// PROTOTYPE, the draft's definition. Returns the directory to put first on the include path, or "".
    public static string WriteOverride(string unit, string func, string prototype)
    {
        string game = GetGame(unit);
        if (!GetIndex(game).TryGetValue(func, out var entry) || Splicer.Normalize(entry.Decl) == prototype)
            return "";
        if (GetTypes(entry.Decl) != GetTypes(prototype))
            Console.WriteLine($"{func}: prototype differs from include/{game}/{entry.Header}: {entry.Decl}");
        string dir = $"build/match/inc/{unit}.{func}.{Environment.ProcessId}";
        string path = $"{dir}/{entry.Header}";
        Directory.CreateDirectory(Path.GetDirectoryName(path)!);
        var lines = File.ReadAllLines($"include/{game}/{entry.Header}").Select(l => l == entry.Decl ? prototype : l);
        File.WriteAllText(path, string.Join('\n', lines) + "\n");
        return dir;
    }

    /// A prototype without parameter names and spaces, to compare types.
    public static string GetTypes(string decl) =>
        Regex.Replace(Regex.Replace(Splicer.Normalize(decl), @"(?<=[\w*]\s*[\s*])[A-Za-z_]\w*(?=\s*[,)])", ""), @"\s+", "");
}
