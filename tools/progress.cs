// Decompilation progress (configure.cs publishes it as tools/bin/progress, native AOT). Run it after ninja.
//
//     progress report [--out FILE]   measure every game, write the report (default build/progress.json) and
//                                    print the totals
//     progress site DIR [--history FILE] [--repo URL] [--commit SHA] [--date ISO-8601]
//                                    the progress page: DIR/index.html, DIR/report.json, DIR/badges/GAME-code.json
//                                    and GAME-functions.json (shields.io endpoints, "matched% (decompiled% with drafts)") and DIR/history.json,
//                                    FILE's entries with this commit's added (replacing a rerun of the same
//                                    commit); --repo, --commit and --date default to GitHub Actions and git
//     progress badge DIR [--report FILE]
//                                    DIR/GAME-code.svg and DIR/GAME-functions.svg from the report
//                                    (default build/progress.json), the same percentages as the site's JSON,
//                                    plus GAME-KIND-code.svg and GAME-KIND-functions.svg for firmware and middleware
//
// Totals are game functions only; the firmware and middleware libraries (units under lib/) have their own.
//
// The units are the ones of objdiff.json. A function is in C when the unit's C object defines it without the
// NAME.NON_MATCHING marker its INCLUDE_ASM brings; a draft is one the source keeps behind #ifdef NON_MATCHING,
// built from asm. Bytes are the function sizes in the unit's asm object. C counts only for a game whose build
// passed `prx check` (build/GAME/check.txt), which proves the linked image equals the original.

using System.Buffers.Binary;
using System.Globalization;
using System.Net;
using System.Text;
using System.Text.Encodings.Web;
using System.Text.Json;
using System.Text.RegularExpressions;

string root = Path.GetFullPath(Path.Combine(AppContext.BaseDirectory, "..", ".."));
const string Usage = "usage: progress report [--out FILE]\n" +
                     "       progress site DIR [--history FILE] [--repo URL] [--commit SHA] [--date ISO-8601]\n" +
                     "       progress badge DIR [--report FILE]";
try
{
    if (args.Length == 0 || args[0] is not ("report" or "site" or "badge"))
    {
        Console.Error.WriteLine(Usage);
        return 2;
    }
    var options = new Dictionary<string, string>();
    string? dir = null;
    for (int i = 1; i < args.Length; i++)
    {
        if (args[i] is ("--out" or "--report" or "--history" or "--repo" or "--commit" or "--date") && i + 1 < args.Length)
            options[args[i]] = args[++i];
        else if (args[0] is "site" or "badge" && dir is null && !args[i].StartsWith('-'))
            dir = args[i];
        else
        {
            Console.Error.WriteLine(Usage);
            return 2;
        }
    }
    var games = Measure.Run(root);
    if (args[0] == "report")
    {
        string output = options.GetValueOrDefault("--out", Path.Combine(root, "build", "progress.json"));
        File.WriteAllText(output, Report.Write(games, null, null));
        Report.PrintTotals(games);
        return 0;
    }
    if (dir is null)
    {
        Console.Error.WriteLine(Usage);
        return 2;
    }
    if (args[0] == "badge")
    {
        Badge.Write(File.ReadAllText(options.GetValueOrDefault("--report", Path.Combine(root, "build", "progress.json"))), dir);
        Console.WriteLine($"wrote {dir}");
        return 0;
    }
    var unverified = games.Where(g => !g.Verified).Select(g => g.Id).ToList();
    if (unverified.Count > 0)
        throw new InvalidDataException($"no passing prx check for {string.Join(' ', unverified)}: run ninja first");
    string commit = options.GetValueOrDefault("--commit") ?? Git.Run(root, "rev-parse", "HEAD");
    string date = options.GetValueOrDefault("--date") ?? Git.Run(root, "show", "-s", "--format=%cI", commit);
    string? repo = options.GetValueOrDefault("--repo");
    if (repo is null && Environment.GetEnvironmentVariable("GITHUB_REPOSITORY") is string name)
        repo = $"{Environment.GetEnvironmentVariable("GITHUB_SERVER_URL") ?? "https://github.com"}/{name}";
    Directory.CreateDirectory(dir);
    string? previous = options.GetValueOrDefault("--history") is string h ? File.ReadAllText(h) : null;
    var history = History.Merge(previous, games, commit, date);
    File.WriteAllText(Path.Combine(dir, "history.json"), history);
    File.WriteAllText(Path.Combine(dir, "report.json"), Report.Write(games, commit, date));
    Directory.CreateDirectory(Path.Combine(dir, "badges"));
    foreach (var g in games)
    {
        File.WriteAllText(Path.Combine(dir, "badges", $"{g.Id}-code.json"),
                          Report.WriteBadge($"{g.Id} code", g.Totals.CBytes, g.Totals.DraftBytes, g.Totals.Bytes));
        File.WriteAllText(Path.Combine(dir, "badges", $"{g.Id}-functions.json"),
                          Report.WriteBadge($"{g.Id} functions", g.Totals.CFunctions, g.Totals.Drafts, g.Totals.Functions));
    }
    File.WriteAllText(Path.Combine(dir, "index.html"), Page.Render(games, JsonDocument.Parse(history).RootElement, repo, commit, date));
    Report.PrintTotals(games);
    Console.WriteLine($"wrote {dir}: {JsonDocument.Parse(history).RootElement.GetArrayLength()} history entries");
    return 0;
}
catch (Exception e) when (e is IOException or InvalidDataException or JsonException or FormatException)
{
    Console.Error.WriteLine($"progress: {e.Message}");
    return 1;
}

record Func(string Name, long Size, string State, long Addr = -1);    // State: c, asm or draft

record Unit(string Name, string Category, string? Kind, List<Func> Funcs)
{
    public Totals Totals => Totals.Of(Funcs);
}

record Totals(int Functions, int CFunctions, long Bytes, long CBytes, int Drafts, long DraftBytes)
{
    /// Matched plus non-matching drafts.
    public int DecompiledFunctions => CFunctions + Drafts;
    public long DecompiledBytes => CBytes + DraftBytes;

    public static Totals Of(IEnumerable<Func> funcs)
    {
        var list = funcs.ToList();
        return new(list.Count, list.Count(f => f.State == "c"), list.Sum(f => f.Size),
                   list.Where(f => f.State == "c").Sum(f => f.Size), list.Count(f => f.State == "draft"),
                   list.Where(f => f.State == "draft").Sum(f => f.Size));
    }
}

/// The game functions (and, apart, the firmware and middleware library functions) a list of runtime addresses falls in; Excluded counts addresses in a library or in no unit.
record LibKind(Totals Totals, List<string> Asm);

record Profile(string Name, Totals Totals, int Excluded, List<string> Asm, LibKind Firmware, LibKind Middleware);

record Game(string Id, string Name, bool Verified, bool PrxMatch, List<Unit> Units, List<Profile> Profiles,
            Totals Firmware, Totals Middleware)
{
    public Totals Totals => Totals.Of(Units.Where(u => u.Category != "lib").SelectMany(u => u.Funcs));
}

static class Measure
{
    static readonly Regex Draft = new(@"^#ifdef NON_MATCHING\b.*?^#else[ \t]*\n\s*INCLUDE_ASM\(\s*(\w+)\s*\)",
                                      RegexOptions.Multiline | RegexOptions.Singleline);

    public static List<Game> Run(string root)
    {
        using var config = JsonDocument.Parse(File.ReadAllText(Path.Combine(root, "objdiff.json")));
        var names = config.RootElement.GetProperty("progress_categories").EnumerateArray()
                          .ToDictionary(c => c.GetProperty("id").GetString()!, c => c.GetProperty("name").GetString()!);
        var units = new Dictionary<string, List<Unit>>();
        var kinds = new Dictionary<string, Dictionary<string, string>>();
        foreach (var u in config.RootElement.GetProperty("units").EnumerateArray())
        {
            string full = u.GetProperty("name").GetString()!;
            string game = full.Split('/')[0], name = full[(game.Length + 1)..];
            string category = u.GetProperty("metadata").GetProperty("progress_categories").EnumerateArray()
                               .Select(c => c.GetString()!).First(c => c != game);
            if (!kinds.TryGetValue(game, out var gameKinds))
                kinds[game] = gameKinds = LibKinds(root, game);
            var target = new ElfSymbols(Path.Combine(root, u.GetProperty("target_path").GetString()!));
            ElfSymbols? c = u.TryGetProperty("base_path", out var b) ? new ElfSymbols(Path.Combine(root, b.GetString()!)) : null;
            var drafts = new HashSet<string>();
            string source = Path.Combine(root, "src", game, name + ".c");
            if (c is not null && File.Exists(source))
                foreach (Match m in Draft.Matches(File.ReadAllText(source)))
                    drafts.Add(m.Groups[1].Value);
            var addrs = SymbolAddrs(root, game);
            var funcs = target.Funcs.Select(f => new Func(f.Name, f.Size,
                c is not null && c.Names.Contains(f.Name) && !c.Names.Contains(f.Name + ".NON_MATCHING") ? "c"
                : drafts.Contains(f.Name) ? "draft" : "asm", FindAddr(addrs, f.Name))).ToList();
            if (funcs.Count == 0)
                continue;
            if (!units.TryGetValue(game, out var list))
                units[game] = list = new();
            list.Add(new Unit(name, category, LibKindOf(gameKinds, game, name, category), funcs));
        }
        return units.Select(kv => new Game(kv.Key, names.GetValueOrDefault(kv.Key, kv.Key),
                                           IsMatch(root, kv.Key, "check.txt", "image: match"),
                                           IsMatch(root, kv.Key, "prx_check.txt", "prx: match"), kv.Value,
                                           Profiles(root, kv.Key, kv.Value),
                                           Totals.Of(kv.Value.Where(u => u.Kind == "firmware").SelectMany(u => u.Funcs)),
                                           Totals.Of(kv.Value.Where(u => u.Kind == "middleware").SelectMany(u => u.Funcs))))
                     .ToList();
    }

    static readonly Dictionary<string, Dictionary<string, long>> SymbolCache = new();
    static readonly Regex Symbol = new(@"^(\w+)\s*=\s*0x([0-9A-Fa-f]+);");

    static Dictionary<string, long> SymbolAddrs(string root, string game)
    {
        if (SymbolCache.TryGetValue(game, out var cached))
            return cached;
        var map = new Dictionary<string, long>();
        string path = Path.Combine(root, "config", game, "symbol_addrs.txt");
        if (File.Exists(path))
            foreach (var line in File.ReadLines(path))
                if (Symbol.Match(line) is { Success: true } m)
                    map[m.Groups[1].Value] = long.Parse(m.Groups[2].Value, NumberStyles.HexNumber, CultureInfo.InvariantCulture);
        return SymbolCache[game] = map;
    }

    /// The symbol's address, or the hex suffix of a func_XXXXXXXX name, else -1.
    static long FindAddr(Dictionary<string, long> addrs, string name)
    {
        if (addrs.TryGetValue(name, out long a))
            return a;
        var m = Regex.Match(name, @"_([0-9A-Fa-f]{8})$");
        return m.Success ? long.Parse(m.Groups[1].Value, NumberStyles.HexNumber, CultureInfo.InvariantCulture) : -1;
    }

    static List<string> AsmNames(IEnumerable<Func> funcs) =>
        funcs.Where(f => f.State == "asm").OrderBy(f => f.Addr).Select(f => f.Name).ToList();

    static LibKind MakeLibKind(HashSet<Func> funcs) => new(Totals.Of(funcs), AsmNames(funcs));

    /// config/GAME/lib_kinds.txt: DIR KIND per line, DIR a directory under lib/.
    static Dictionary<string, string> LibKinds(string root, string game)
    {
        var kinds = new Dictionary<string, string>();
        string file = Path.Combine(root, "config", game, "lib_kinds.txt");
        if (!File.Exists(file))
            return kinds;
        foreach (var line in File.ReadLines(file))
        {
            string text = line.Trim();
            if (text.Length == 0 || text[0] == '#')
                continue;
            var parts = text.Split((char[]?)null, StringSplitOptions.RemoveEmptyEntries);
            if (parts.Length != 2 || parts[1] is not ("firmware" or "middleware"))
                throw new InvalidDataException($"{file}: bad line '{text}'");
            kinds[parts[0]] = parts[1];
        }
        return kinds;
    }

    /// The kind of a unit under lib/, or null for a game unit.
    static string? LibKindOf(Dictionary<string, string> kinds, string game, string name, string category)
    {
        if (category != "lib")
            return null;
        string dir = name.Split('/')[1];
        return kinds.TryGetValue(dir, out var kind) ? kind
            : throw new InvalidDataException($"config/{game}/lib_kinds.txt: no kind for lib/{dir}");
    }

    /// One profile per config/GAME/profile_NAME.txt: each address maps to the function that starts at or contains it.
    static List<Profile> Profiles(string root, string game, List<Unit> units)
    {
        var result = new List<Profile>();
        string dir = Path.Combine(root, "config", game);
        if (!Directory.Exists(dir))
            return result;
        var sorted = units.SelectMany(u => u.Funcs.Where(f => f.Addr >= 0).Select(f => (Func: f, u.Kind)))
                          .OrderBy(x => x.Func.Addr).ToList();
        var starts = sorted.Select(x => x.Func.Addr).ToList();
        foreach (string file in Directory.GetFiles(dir, "profile_*.txt").Order())
        {
            var hit = new HashSet<Func>();
            var libHit = new Dictionary<string, HashSet<Func>> { ["firmware"] = new(), ["middleware"] = new() };
            int excluded = 0;
            foreach (var line in File.ReadLines(file))
            {
                string text = line.Trim();
                if (text.Length == 0 || text[0] == '#')
                    continue;
                if (!long.TryParse(text.StartsWith("0x") ? text[2..] : text, NumberStyles.HexNumber, CultureInfo.InvariantCulture, out long addr))
                    throw new InvalidDataException($"{file}: bad address '{text}'");
                int i = starts.BinarySearch(addr);
                if (i < 0)
                    i = ~i - 1;
                if (i >= 0 && addr < sorted[i].Func.Addr + sorted[i].Func.Size && sorted[i].Kind is not null)
                {
                    libHit[sorted[i].Kind!].Add(sorted[i].Func);
                    excluded++;
                }
                else if (i >= 0 && addr < sorted[i].Func.Addr + sorted[i].Func.Size)
                    hit.Add(sorted[i].Func);
                else
                    excluded++;
            }
            string name = Path.GetFileNameWithoutExtension(file)["profile_".Length..];
            result.Add(new Profile(name, Totals.Of(hit), excluded,
                AsmNames(hit), MakeLibKind(libHit["firmware"]), MakeLibKind(libHit["middleware"])));
        }
        return result;
    }

    /// The check's output says it matched and is not older than the ELF it checked.
    static bool IsMatch(string root, string game, string file, string line)
    {
        string path = Path.Combine(root, "build", game, file), elf = Path.Combine(root, "build", game, game + ".elf");
        return File.Exists(path) && File.Exists(elf) && File.GetLastWriteTimeUtc(path) >= File.GetLastWriteTimeUtc(elf)
               && File.ReadAllLines(path).Contains(line);
    }
}

/// The defined function symbols of an ELF32 little-endian object's .text, and every defined symbol name.
class ElfSymbols
{
    public readonly List<(string Name, long Size)> Funcs = new();
    public readonly HashSet<string> Names = new();

    public ElfSymbols(string path)
    {
        byte[] d = File.ReadAllBytes(path);
        if (d.Length < 52 || d[0] != 0x7F || d[1] != 'E' || d[4] != 1 || d[5] != 1)
            throw new InvalidDataException($"{path}: not an ELF32 little-endian file");
        uint U32(long at) => BinaryPrimitives.ReadUInt32LittleEndian(d.AsSpan((int)at));
        ushort U16(long at) => BinaryPrimitives.ReadUInt16LittleEndian(d.AsSpan((int)at));
        string Str(long at) => Encoding.UTF8.GetString(d, (int)at, Array.IndexOf(d, (byte)0, (int)at) - (int)at);
        long shoff = U32(32);
        int shentsize = U16(46), shnum = U16(48), shstrndx = U16(50);
        long Header(int i) => shoff + (long)i * shentsize;
        long names = U32(Header(shstrndx) + 16);
        int text = Enumerable.Range(0, shnum).FirstOrDefault(i => Str(names + U32(Header(i))) == ".text", -1);
        int symtab = Enumerable.Range(0, shnum).FirstOrDefault(i => U32(Header(i) + 4) == 2, -1);
        if (symtab < 0)
            return;
        long at = U32(Header(symtab) + 16), end = at + U32(Header(symtab) + 20);
        long strtab = U32(Header((int)U32(Header(symtab) + 24)) + 16);
        for (at += 16; at < end; at += 16)
        {
            uint size = U32(at + 8);
            byte info = d[at + 12];
            ushort shndx = U16(at + 14);
            if (shndx == 0)
                continue;
            string name = Str(strtab + U32(at));
            Names.Add(name);
            if ((info & 0xF) == 2 && shndx == text && size > 0)
                Funcs.Add((name, size));
        }
    }
}


/// Flat shields-style SVG badges, read from the report so they carry the site's values without a server.
static class Badge
{
    // Approximate Verdana 11px advance widths; textLength pins the real width.
    static readonly double[] Widths = new double[128];

    static Badge()
    {
        for (int c = '0'; c <= '9'; c++)
            Widths[c] = 7.0;
        foreach (char c in " !\"'#$%&()*+,-./:;<=>?@")
            Widths[c] = 4.3;
        foreach (char c in "ABCDEFGHIJKLMNOPQRSTUVWXYZ")
            Widths[c] = 7.5;
        foreach (char c in "abcdefghijklmnopqrstuvwxyz")
            Widths[c] = 6.4;
        foreach (char c in "MWmw")
            Widths[c] = 9.6;
        foreach (char c in "ijlI")
            Widths[c] = 3.2;
        Widths['%'] = 9.2;
        Widths['-'] = 4.7;
        Widths['.'] = 3.6;
        Widths[' '] = 3.6;
    }

    public static void Write(string report, string dir)
    {
        using var doc = JsonDocument.Parse(report);
        Directory.CreateDirectory(dir);
        foreach (var g in doc.RootElement.GetProperty("games").EnumerateArray())
        {
            string id = g.GetProperty("id").GetString()!;
            WriteGame(dir, id, "", id, g);
            foreach (string kind in new[] { "firmware", "middleware" })
                WriteGame(dir, id, kind + "-", $"{id} {kind}", g.GetProperty(kind));
        }
    }

    static void WriteGame(string dir, string id, string prefix, string label, JsonElement t)
    {
        File.WriteAllText(Path.Combine(dir, $"{id}-{prefix}code.svg"),
            Svg($"{label} code", Report.BadgeMessage(t.GetProperty("c_bytes").GetInt64(), Count(t, "draft_bytes"), t.GetProperty("bytes").GetInt64())));
        File.WriteAllText(Path.Combine(dir, $"{id}-{prefix}functions.svg"),
            Svg($"{label} functions", Report.BadgeMessage(t.GetProperty("c_functions").GetInt64(), Count(t, "drafts"), t.GetProperty("functions").GetInt64())));
    }

    static long Count(JsonElement t, string name) => t.TryGetProperty(name, out var v) ? v.GetInt64() : 0;

    static double TextWidth(string text) => text.Sum(c => c < 128 && Widths[c] > 0 ? Widths[c] : 8.0);

    static string Svg(string label, string message)
    {
        double labelText = TextWidth(label), messageText = TextWidth(message);
        int labelWidth = (int)Math.Ceiling(labelText) + 10, messageWidth = (int)Math.Ceiling(messageText) + 10;
        int width = labelWidth + messageWidth;
        string lx = (labelWidth / 2.0).ToString("0.#", CultureInfo.InvariantCulture);
        string mx = (labelWidth + messageWidth / 2.0).ToString("0.#", CultureInfo.InvariantCulture);
        string lw = labelText.ToString("0.#", CultureInfo.InvariantCulture);
        string mw = messageText.ToString("0.#", CultureInfo.InvariantCulture);
        return $"""
            <svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="20" role="img" aria-label="{Escape(label)}: {Escape(message)}">
              <title>{Escape(label)}: {Escape(message)}</title>
              <linearGradient id="s" x2="0" y2="100%"><stop offset="0" stop-color="#bbb" stop-opacity=".1"/><stop offset="1" stop-opacity=".1"/></linearGradient>
              <clipPath id="r"><rect width="{width}" height="20" rx="3" fill="#fff"/></clipPath>
              <g clip-path="url(#r)">
                <rect width="{labelWidth}" height="20" fill="#555"/>
                <rect x="{labelWidth}" width="{messageWidth}" height="20" fill="#007ec6"/>
                <rect width="{width}" height="20" fill="url(#s)"/>
              </g>
              <g fill="#fff" text-anchor="middle" font-family="Verdana,Geneva,DejaVu Sans,sans-serif" font-size="11">
                <text aria-hidden="true" x="{lx}" y="15" fill="#010101" fill-opacity=".3" textLength="{lw}" lengthAdjust="spacingAndGlyphs">{Escape(label)}</text>
                <text x="{lx}" y="14" textLength="{lw}" lengthAdjust="spacingAndGlyphs">{Escape(label)}</text>
                <text aria-hidden="true" x="{mx}" y="15" fill="#010101" fill-opacity=".3" textLength="{mw}" lengthAdjust="spacingAndGlyphs">{Escape(message)}</text>
                <text x="{mx}" y="14" textLength="{mw}" lengthAdjust="spacingAndGlyphs">{Escape(message)}</text>
              </g>
            </svg>

            """;
    }

    static string Escape(string text) => text.Replace("&", "&amp;").Replace("<", "&lt;").Replace(">", "&gt;")
                                                .Replace("\"", "&quot;").Replace("'", "&apos;");
}

static class Report
{
    public static string Write(List<Game> games, string? commit, string? date)
    {
        using var stream = new MemoryStream();
        using (var w = new Utf8JsonWriter(stream, new JsonWriterOptions { Encoder = JavaScriptEncoder.UnsafeRelaxedJsonEscaping }))
        {
            w.WriteStartObject();
            if (commit is not null)
                w.WriteString("commit", commit);
            if (date is not null)
                w.WriteString("date", date);
            w.WriteStartArray("games");
            foreach (var g in games)
            {
                w.WriteStartObject();
                w.WriteString("id", g.Id);
                w.WriteString("name", g.Name);
                w.WriteBoolean("image_match", g.Verified);
                w.WriteBoolean("prx_match", g.PrxMatch);
                WriteTotals(w, g.Totals);
                foreach (var (key, t) in new[] { ("firmware", g.Firmware), ("middleware", g.Middleware) })
                {
                    w.WriteStartObject(key);
                    WriteTotals(w, t);
                    w.WriteEndObject();
                }
                w.WriteStartArray("profiles");
                foreach (var p in g.Profiles)
                {
                    w.WriteStartObject();
                    w.WriteString("name", p.Name);
                    WriteTotals(w, p.Totals);
                    w.WriteNumber("excluded", p.Excluded);
                    w.WriteStartArray("asm");
                    foreach (string n in p.Asm)
                        w.WriteStringValue(n);
                    w.WriteEndArray();
                    foreach (var (key, lib) in new[] { ("firmware", p.Firmware), ("middleware", p.Middleware) })
                    {
                        w.WriteStartObject(key);
                        WriteTotals(w, lib.Totals);
                        w.WriteEndObject();
                        w.WriteStartArray(key + "Asm");
                        foreach (string n in lib.Asm)
                            w.WriteStringValue(n);
                        w.WriteEndArray();
                    }
                    w.WriteEndObject();
                }
                w.WriteEndArray();
                w.WriteStartArray("units");
                foreach (var u in g.Units)
                {
                    w.WriteStartObject();
                    w.WriteString("name", u.Name);
                    w.WriteString("category", u.Category);
                    WriteTotals(w, u.Totals);
                    w.WriteStartArray("functions");
                    foreach (var f in u.Funcs)
                    {
                        w.WriteStartObject();
                        w.WriteString("name", f.Name);
                        w.WriteNumber("size", f.Size);
                        w.WriteString("state", f.State);
                        w.WriteEndObject();
                    }
                    w.WriteEndArray();
                    w.WriteEndObject();
                }
                w.WriteEndArray();
                w.WriteEndObject();
            }
            w.WriteEndArray();
            w.WriteEndObject();
        }
        return Encoding.UTF8.GetString(stream.ToArray()) + "\n";
    }

    /// The C share in percent, as both badge kinds print it.
    public static string Percent(long part, long whole) =>
        (whole == 0 ? 0 : 100.0 * part / whole).ToString("0.00", CultureInfo.InvariantCulture);

    /// A shields.io endpoint badge.
    public static string WriteBadge(string label, long part, long drafts, long whole) =>
        $"{{\"schemaVersion\": 1, \"label\": \"{label}\", \"message\": \"{BadgeMessage(part, drafts, whole)}\", \"color\": \"blue\"}}\n";

    /// "2.33% (4.10% with drafts)": matched, then matched plus drafts.
    public static string BadgeMessage(long part, long drafts, long whole) =>
        $"{Percent(part, whole)}% ({Percent(part + drafts, whole)}% with drafts)";

    public static void WriteTotals(Utf8JsonWriter w, Totals t)
    {
        w.WriteNumber("functions", t.Functions);
        w.WriteNumber("c_functions", t.CFunctions);
        w.WriteNumber("bytes", t.Bytes);
        w.WriteNumber("c_bytes", t.CBytes);
        w.WriteNumber("drafts", t.Drafts);
        w.WriteNumber("draft_bytes", t.DraftBytes);
    }

    public static void PrintTotals(List<Game> games)
    {
        Console.WriteLine("game\tunits\tc_functions\tfunctions\tc_bytes\tbytes\tdrafts\tdraft_bytes\tmatched_fn%\tdecompiled_fn%\tmatched_bytes%\tdecompiled_bytes%\timage\tprx");
        foreach (var g in games)
        {
            PrintLine(g.Id, g.Units.Count(u => u.Category != "lib"), g.Totals, g);
            foreach (var kind in new[] { "firmware", "middleware" })
                PrintLine($"{g.Id} {kind}", g.Units.Count(u => u.Kind == kind),
                          kind == "firmware" ? g.Firmware : g.Middleware, g);
        }
        foreach (var g in games)
            foreach (var p in g.Profiles)
                Console.WriteLine($"{g.Id} {p.Name} profile: {Summary(p.Totals)}, {p.Excluded} excluded");
        foreach (var g in games)
            foreach (var p in g.Profiles)
                foreach (var (key, lib) in new[] { ("firmware", p.Firmware), ("middleware", p.Middleware) })
                    Console.WriteLine($"{g.Id} {p.Name} profile {key}: {Summary(lib.Totals)}");
    }

    static string Pct(long part, long whole) => Percent(part, whole) + "%";

    static string Summary(Totals t) =>
        $"{t.CFunctions} of {t.Functions} functions in C ({Pct(t.CFunctions, t.Functions)}, {Pct(t.DecompiledFunctions, t.Functions)} with drafts), " +
        $"{t.CBytes} of {t.Bytes} bytes ({Pct(t.CBytes, t.Bytes)}, {Pct(t.DecompiledBytes, t.Bytes)} with drafts), " +
        $"{t.Drafts} drafts ({t.DraftBytes} bytes)";

    static void PrintLine(string name, int units, Totals t, Game g) =>
        Console.WriteLine($"{name}\t{units}\t{t.CFunctions}\t{t.Functions}\t{t.CBytes}\t{t.Bytes}\t{t.Drafts}\t{t.DraftBytes}\t" +
                          $"{Pct(t.CFunctions, t.Functions)}\t{Pct(t.DecompiledFunctions, t.Functions)}\t{Pct(t.CBytes, t.Bytes)}\t{Pct(t.DecompiledBytes, t.Bytes)}\t" +
                          $"{(g.Verified ? "match" : "unchecked")}\t{(g.PrxMatch ? "match" : "unchecked")}");
}

static class History
{
    /// FILE's entries without one for COMMIT, plus COMMIT's totals, oldest first.
    public static string Merge(string? previous, List<Game> games, string commit, string date)
    {
        var entries = new List<(DateTimeOffset Date, JsonElement? Old)>();
        using var doc = previous is null ? null : JsonDocument.Parse(previous);
        if (doc is not null)
            foreach (var e in doc.RootElement.EnumerateArray())
                if (e.GetProperty("commit").GetString() != commit)
                    entries.Add((DateTimeOffset.Parse(e.GetProperty("date").GetString()!, CultureInfo.InvariantCulture), e));
        entries.Add((DateTimeOffset.Parse(date, CultureInfo.InvariantCulture), null));
        using var stream = new MemoryStream();
        using (var w = new Utf8JsonWriter(stream, new JsonWriterOptions { Indented = true, Encoder = JavaScriptEncoder.UnsafeRelaxedJsonEscaping }))
        {
            w.WriteStartArray();
            foreach (var (_, old) in entries.OrderBy(e => e.Date))
            {
                if (old is JsonElement o)
                {
                    o.WriteTo(w);
                    continue;
                }
                w.WriteStartObject();
                w.WriteString("commit", commit);
                w.WriteString("date", date);
                w.WriteStartObject("games");
                foreach (var g in games)
                {
                    w.WriteStartObject(g.Id);
                    Report.WriteTotals(w, g.Totals);
                    foreach (var p in g.Profiles)
                    {
                        w.WriteStartObject(p.Name + "_profile");
                        Report.WriteTotals(w, p.Totals);
                        w.WriteNumber("excluded", p.Excluded);
                        w.WriteEndObject();
                    }
                    w.WriteEndObject();
                }
                w.WriteEndObject();
                w.WriteEndObject();
            }
            w.WriteEndArray();
        }
        return Encoding.UTF8.GetString(stream.ToArray()) + "\n";
    }
}

static class Git
{
    public static string Run(string root, params string[] args)
    {
        var start = new System.Diagnostics.ProcessStartInfo("git", args) { WorkingDirectory = root, RedirectStandardOutput = true };
        using var process = System.Diagnostics.Process.Start(start) ?? throw new IOException("cannot start git");
        string output = process.StandardOutput.ReadToEnd().Trim();
        process.WaitForExit();
        if (process.ExitCode != 0)
            throw new IOException($"git {string.Join(' ', args)} failed: pass --commit and --date");
        return output;
    }
}

static class Page
{
    static string H(string s) => WebUtility.HtmlEncode(s);
    static string N(long v) => v.ToString("N0", CultureInfo.InvariantCulture);
    static double Percent(long part, long whole) => whole == 0 ? 0 : 100.0 * part / whole;
    static string P(long part, long whole) => Percent(part, whole).ToString("0.00", CultureInfo.InvariantCulture) + "%";
    static string F(double v) => v.ToString("0.###", CultureInfo.InvariantCulture);
    static string Bar(long part, long whole, long decompiled = 0) =>
        $"<span class=\"bar\">" + (decompiled > part ? $"<span class=\"draft\" style=\"width:{F(Percent(decompiled, whole))}%\"></span>" : "") +
        $"<span style=\"width:{F(Percent(part, whole))}%\"></span></span>";

    static string Library(string kind, Totals t) =>
        $"{kind}: {P(t.CBytes, t.Bytes)} matched, {P(t.DecompiledBytes, t.Bytes)} decompiled of {N(t.Bytes)} code bytes; " +
        $"functions {N(t.CFunctions)} matched, {N(t.DecompiledFunctions)} decompiled of {N(t.Functions)}<br>";

    public static string Render(List<Game> games, JsonElement history, string? repo, string commit, string date)
    {
        var s = new StringBuilder();
        string commitText = H(commit.Length > 12 ? commit[..12] : commit);
        if (repo is not null)
            commitText = $"<a href=\"{H(repo)}/commit/{H(commit)}\">{commitText}</a>";
        s.Append(Head.Replace("{date}", H(date[..Math.Min(10, date.Length)])).Replace("{commit}", commitText));
        s.Append("<div class=\"cards\">");
        foreach (var g in games)
        {
            var t = g.Totals;
            s.Append($"<div class=\"card\"><h2>{H(g.Name)} <code>{H(g.Id)}</code></h2>" +
                     $"<div class=\"big\">{P(t.CBytes, t.Bytes)}</div>{Bar(t.CBytes, t.Bytes, t.DecompiledBytes)}" +
                     $"<p>matched, {P(t.DecompiledBytes, t.Bytes)} decompiled (with drafts)<br>" +
                     $"{N(t.CBytes)} matched, {N(t.DecompiledBytes)} decompiled of {N(t.Bytes)} code bytes<br>" +
                     $"{N(t.CFunctions)} matched ({P(t.CFunctions, t.Functions)}), {N(t.DecompiledFunctions)} decompiled " +
                     $"({P(t.DecompiledFunctions, t.Functions)}) of {N(t.Functions)} functions<br>" +
                     $"{N(t.Drafts)} non-matching drafts, {N(t.DraftBytes)} bytes<br>" +
                     Library("firmware", g.Firmware) + Library("middleware", g.Middleware) +
                     $"PRX {(g.PrxMatch ? "byte-identical" : "not byte-identical")}" +
                     string.Concat(g.Profiles.Select(p => $"<br>{H(p.Name)} profile: {N(p.Totals.CFunctions)} matched " +
                         $"({P(p.Totals.CFunctions, p.Totals.Functions)}), {N(p.Totals.DecompiledFunctions)} decompiled " +
                         $"({P(p.Totals.DecompiledFunctions, p.Totals.Functions)}) of {N(p.Totals.Functions)} functions; bytes " +
                         $"{P(p.Totals.CBytes, p.Totals.Bytes)} matched, {P(p.Totals.DecompiledBytes, p.Totals.Bytes)} decompiled; " +
                         $"{N(p.Totals.Drafts)} drafts, {N(p.Excluded)} excluded")) + "</p></div>");
        }
        s.Append("</div>\n<h2>History</h2>\n<p class=\"muted\">");
        foreach (var (g, i) in games.Select((g, i) => (g, i)))
            s.Append($"<span class=\"c{i}\">&#9632; {H(g.Name)}</span> ");
        s.Append("&middot; solid: code bytes, dashed: functions, bold: matched, faint: decompiled (with drafts)</p>\n").Append(Chart(games, history)).Append('\n');
        foreach (var g in games)
        {
            s.Append($"<h2>{H(g.Name)} units</h2>\n<table class=\"units\" data-game=\"{H(g.Id)}\">\n<thead><tr>" +
                     "<th data-key=\"name\">Unit</th><th data-key=\"category\">Category</th><th data-key=\"share\">C bytes</th>" +
                     "<th class=\"num\" data-key=\"bytes\">Bytes</th><th class=\"num\" data-key=\"functions\">Functions</th>" +
                     "<th class=\"num\" data-key=\"drafts\">Drafts</th></tr></thead>\n<tbody>\n");
            foreach (var u in g.Units)
            {
                var t = u.Totals;
                s.Append($"<tr data-name=\"{H(u.Name.ToLowerInvariant())}\" data-category=\"{H(u.Category)}\" " +
                         $"data-share=\"{F(Percent(t.CBytes, t.Bytes))}\" data-bytes=\"{t.Bytes}\" data-functions=\"{t.Functions}\" " +
                         $"data-drafts=\"{t.Drafts}\"><td>{H(u.Name)}</td><td>{H(u.Category)}</td>" +
                         $"<td>{Bar(t.CBytes, t.Bytes, t.DecompiledBytes)} {P(t.CBytes, t.Bytes)}</td><td class=\"num\">{N(t.CBytes)} / {N(t.Bytes)}</td>" +
                         $"<td class=\"num\">{N(t.CFunctions)} / {N(t.Functions)}</td><td class=\"num\">{N(t.Drafts)}</td></tr>\n");
            }
            s.Append("</tbody>\n</table>\n");
        }
        return s.Append(Tail).ToString();
    }

    /// Inline SVG, per game: C share of code bytes (solid) and of functions (dashed) over time.
    static string Chart(List<Game> games, JsonElement history)
    {
        var entries = history.EnumerateArray().ToList();
        if (entries.Count < 2)
            return "<p class=\"muted\">The chart starts with the second published commit.</p>";
        const int Width = 900, Height = 240, Left = 44, Right = 12, Top = 12, Bottom = 28;
        var times = entries.Select(e => DateTimeOffset.Parse(e.GetProperty("date").GetString()!, CultureInfo.InvariantCulture)
                                         .ToUnixTimeSeconds()).ToList();
        double Share(JsonElement e, string game, string part, string whole, string? draft = null)
        {
            if (!e.GetProperty("games").TryGetProperty(game, out var t))
                return double.NaN;
            long extra = 0;
            if (draft is not null)
            {
                if (!t.TryGetProperty(draft, out var d))
                    return double.NaN;
                extra = d.GetInt64();
            }
            return Percent(t.GetProperty(part).GetInt64() + extra, t.GetProperty(whole).GetInt64());
        }
        var series = games.SelectMany((g, i) => new[]
        {
            (Class: $"c{i}", Values: entries.Select(e => Share(e, g.Id, "c_bytes", "bytes")).ToList()),
            (Class: $"c{i} dash", Values: entries.Select(e => Share(e, g.Id, "c_functions", "functions")).ToList()),
            (Class: $"c{i} faint", Values: entries.Select(e => Share(e, g.Id, "c_bytes", "bytes", "draft_bytes")).ToList()),
            (Class: $"c{i} dash faint", Values: entries.Select(e => Share(e, g.Id, "c_functions", "functions", "drafts")).ToList()),
        }).ToList();
        double highest = series.SelectMany(x => x.Values).Where(v => !double.IsNaN(v)).DefaultIfEmpty(0).Max();
        int ceiling = Math.Max(10, (int)Math.Ceiling(highest / 10) * 10);
        double span = Math.Max(1, times[^1] - times[0]);
        double X(long t) => Left + (t - times[0]) / span * (Width - Left - Right);
        double Y(double v) => Top + (1 - v / ceiling) * (Height - Top - Bottom);
        var s = new StringBuilder($"<svg class=\"chart\" viewBox=\"0 0 {Width} {Height}\" role=\"img\" aria-label=\"Progress over time\">");
        for (int step = 0; step <= ceiling; step += ceiling / 5)
            s.Append($"<line class=\"grid\" x1=\"{Left}\" x2=\"{Width - Right}\" y1=\"{F(Y(step))}\" y2=\"{F(Y(step))}\"/>" +
                     $"<text x=\"{Left - 6}\" y=\"{F(Y(step) + 4)}\" text-anchor=\"end\">{step}%</text>");
        foreach (var (i, anchor) in new[] { (0, "start"), (entries.Count - 1, "end") })
            s.Append($"<text x=\"{F(X(times[i]))}\" y=\"{Height - 8}\" text-anchor=\"{anchor}\">" +
                     $"{H(entries[i].GetProperty("date").GetString()![..10])}</text>");
        foreach (var (cls, values) in series)
        {
            var points = times.Zip(values).Where(p => !double.IsNaN(p.Second)).Select(p => $"{F(X(p.First))},{F(Y(p.Second))}");
            s.Append($"<polyline class=\"{cls}\" points=\"{string.Join(' ', points)}\"/>");
        }
        return s.Append("</svg>").ToString();
    }

    const string Head = """
        <!doctype html>
        <html lang="en">
        <head>
        <meta charset="utf-8">
        <meta name="viewport" content="width=device-width, initial-scale=1">
        <title>Persona 2 PSP decompilation progress</title>
        <style>
        :root { color-scheme: light dark; --fg: #1f2328; --muted: #656d76; --border: #d0d7de; --surface: #f6f8fa;
          --accent: #0969da; --ok: #1a7f37; --c0: #0969da; --c1: #bf3989; }
        @media (prefers-color-scheme: dark) { :root { --fg: #e6edf3; --muted: #8d96a0; --border: #30363d;
          --surface: #161b22; --accent: #4493f8; --ok: #3fb950; --c0: #4493f8; --c1: #db61a2; } }
        body { font: 15px/1.5 system-ui, sans-serif; color: var(--fg); max-width: 1100px; margin: 0 auto; padding: 24px; }
        a { color: var(--accent); }
        h1 { margin: 0 0 4px; font-size: 1.6em; }
        .muted { color: var(--muted); }
        .cards { display: grid; grid-template-columns: repeat(auto-fit, minmax(300px, 1fr)); gap: 16px; margin: 24px 0; }
        .card { border: 1px solid var(--border); border-radius: 8px; padding: 16px; background: var(--surface); }
        .card h2 { margin: 0; font-size: 1em; color: var(--muted); }
        .card p { margin: 8px 0 0; }
        .big { font-size: 2.2em; font-weight: 600; margin: 4px 0 8px; }
        .card .bar { display: block; width: 100%; height: 10px; }
        .bar { display: inline-block; width: 100px; height: 8px; background: var(--border); border-radius: 4px;
          overflow: hidden; vertical-align: middle; }
        .bar { position: relative; }
        .bar span { position: absolute; left: 0; top: 0; height: 100%; background: var(--ok); }
        .bar span.draft { background: var(--ok); opacity: .4; }
        .chart { width: 100%; height: auto; }
        .chart text { fill: var(--muted); font-size: 12px; }
        .chart .grid { stroke: var(--border); }
        .chart polyline { fill: none; stroke-width: 2; }
        .chart .dash { stroke-dasharray: 6 4; }
        .chart .faint { stroke-opacity: .45; stroke-width: 1.5; }
        .chart .c0 { stroke: var(--c0); } .chart .c1 { stroke: var(--c1); }
        .c0 { color: var(--c0); } .c1 { color: var(--c1); }
        input { font: inherit; color: inherit; background: var(--surface); border: 1px solid var(--border);
          border-radius: 6px; padding: 4px 8px; }
        table { border-collapse: collapse; width: 100%; }
        th, td { text-align: left; padding: 4px 8px; border-bottom: 1px solid var(--border); }
        th { cursor: pointer; user-select: none; }
        td:nth-child(3) { white-space: nowrap; }
        .num { text-align: right; font-variant-numeric: tabular-nums; white-space: nowrap; }
        </style>
        </head>
        <body>
        <h1>Persona 2 PSP decompilation</h1>
        <p class="muted">commit {commit} &middot; {date}</p>
        <p>Matching C covers a function when the build compiles it from C and the linked image equals the
        original. A non-matching draft is kept in the source behind <code>#ifdef NON_MATCHING</code>; the
        build takes its assembly, so it is not matched. <em>Matched</em> counts C only; <em>decompiled</em> adds
        the drafts. The main totals count game functions only; the
        firmware and middleware libraries are listed apart.</p>

        """;

    const string Tail = """
        <script>
        const filter = document.createElement("input");
        filter.type = "search";
        filter.placeholder = "Filter units";
        document.querySelector("table.units").before(filter);
        filter.addEventListener("input", () => {
          const text = filter.value.toLowerCase();
          for (const row of document.querySelectorAll("table.units tbody tr"))
            row.hidden = !row.dataset.name.includes(text);
        });
        for (const th of document.querySelectorAll("table.units th")) {
          th.addEventListener("click", () => {
            const key = th.dataset.key;
            const body = th.closest("table").tBodies[0];
            const rows = [...body.rows];
            rows.sort(key === "name" || key === "category"
              ? (a, b) => a.dataset[key].localeCompare(b.dataset[key])
              : (a, b) => Number(b.dataset[key]) - Number(a.dataset[key]));
            body.append(...rows);
          });
        }
        </script>
        </body>
        </html>

        """;
}
