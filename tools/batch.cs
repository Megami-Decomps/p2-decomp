// Batch function matching on IS (configure.cs publishes it as tools/bin/batch, native AOT).
//
//     batch clusters [--near D] [--near-max W]   WORK/clusters_is.tsv: IS functions grouped by opcode shape
//     batch plan [--mode similarity|unit] [--count K] [--size N] [--min-words W] [--max-words W]
//                                                appends K batches of up to N functions to WORK/batches.tsv;
//                                                --names FILE: P batches of FILE's functions (name, or cluster, name, reason)
//     batch init ID [--refresh-pc]               WORK/batches/ID/: pseudocode, asm, declarations and struct cuts,
//                                                results.tsv and notes.md; the precheck marks rows a header gap
//                                                stops `blocked header` (D/header_gaps.tsv); --refresh-pc: rewrite
//                                                only pc/ of an existing batch (results, drafts, notes stay)
//     batch next D [--tier T]                    the next open cluster at the tier: rows, the seed's pc files, capped
//     batch test D [--tier T] NAME... [match options]
//                                                tools/bin/match check of D/NAME.c, logged to D/log.tsv; with a
//                                                tier (D/.tier) a match records itself and the check budget holds;
//                                                `--side [N]` prints a side by side and records nothing
//     batch rec D NAME TIER [NOTE]               checks NAME.c (logged) and records the result in D/results.tsv;
//                                                a draft that does not compile is recorded error
//     batch rec D NAME TIER skip|error NOTE      records the result without a draft or check: `skip` leaves the row
//                                                to a later tier, `error` is a header gap
//     batch land ID [--revert] [--export]        splices the batch into src/is, checks it, records it; on a DECIDE
//                                                the units go back to D/land/base and it exits 1; --export: export
//                                                the headers first when the fix files changed
//     batch feedback ID|--all                    collects D/proto_fixes.tsv and D/header_gaps.tsv into WORK
//     batch propagate CLUSTER...|--all [--size N] [--land]
//                                                matches the asm members of exact clusters from a matched member's
//                                                C (names, callees, data and constants substituted); new T batches
//     batch pool --tier T ID... [--max N]        one new R batch of the rows of IDs that do not match
//     batch retest ID|--all [--skip ID,ID]       checks the drafts of rows that did not match, records matches, and error rows
//                                                that compile now as nonmatch N; skips batches changed in the last 5 min;
//                                                prechecks `blocked header` rows again and sets the clean ones to todo
//     batch check-nonmatching [--out FILE]       compiles the units holding NON_MATCHING bodies with -DNON_MATCHING;
//                                                lists the errors by unit and function, exit 1 when one fails
//     batch header-pr PR|--commit REV [--base REV] [--dry-run]
//                                                carries a contributor's include/ edit (a pull request through gh, or
//                                                BASE..REV, default REV^1) into WORK: changed include/is declarations
//                                                become proto_fixes.tsv rows, changed types a header_proposals file
//
// With the default work dir, plan, init, land, propagate and pool update the batch claims in claims.tsv
// (tools/bin/claim batches). plan and propagate leave out functions someone else claims there.
// D is a batch id or directory. WORK is the local work dir, `--work DIR` (default .agents/match in the repo),
// created when missing; it is not in git. Maintainer inputs from the IDB, read when present: WORK/snapshot/
// (pseudocode.txt.zst, scan.tsv) for clusters and init, WORK/repo_export.cs for the header export in land --export.

using System.Diagnostics;
using System.Globalization;
using System.Security.Cryptography;
using System.Text;
using System.Text.RegularExpressions;

Config cfg;
try
{
    (cfg, args) = Config.Read(args);
    if (args.Length == 0)
        return Usage();
    var rest = args[1..];
    int code = args[0] switch
    {
        "clusters" => Clusters.Run(cfg, rest),
        "plan" => Planner.Run(cfg, rest),
        "init" when rest.Length == 1 => Scaffold.Run(cfg, rest[0], false),
        "init" when rest.Length == 2 && rest[1] == "--refresh-pc" => Scaffold.Run(cfg, rest[0], true),
        "test" when rest.Length >= 2 => Drafts.TestAll(cfg, rest[0], rest[1..]),
        "rec" when rest.Length is 3 or 4 => Drafts.Record(cfg, rest[0], rest[1], rest[2], rest.Length == 4 ? rest[3] : ""),
        "rec" when rest.Length == 5 && rest[3] is "skip" or "error" => Drafts.Record(cfg, rest[0], rest[1], rest[2], rest[4], unchecked_: rest[3]),
        "land" when rest.Length >= 1 => Lander.Run(cfg, rest[0], rest[1..]),
        "feedback" when rest.Length == 1 => Feedback.Run(cfg, rest[0]),
        "propagate" when rest.Length >= 1 => Propagator.Run(cfg, rest),
        "pool" when rest.Length >= 3 => Pooler.Run(cfg, rest),
        "retest" when rest.Length >= 1 => Drafts.Retest(cfg, rest[0], rest[1..]),
        "next" when rest.Length is 1 or 3 => Next.Run(cfg, rest[0], rest[1..]),
        "check-nonmatching" => NonMatchingCheck.Run(cfg, rest),
        "header-pr" when rest.Length >= 1 => HeaderPr.Run(cfg, rest),
        _ => Usage(),
    };
    if (args[0] is "plan" or "init" or "land" or "propagate" or "pool")
        ClaimFile.SetBatchClaims(cfg);
    return code;
}
catch (Exception e) when (e is IOException or InvalidDataException or KeyNotFoundException or ArgumentException)
{
    Console.Error.WriteLine($"batch: {e.Message}");
    return 2;
}

static int Usage()
{
    Console.Error.WriteLine("usage: batch [--work DIR] COMMAND (default work dir .agents/match)\n" +
                            "       batch clusters [--near D] [--near-max W]\n" +
                            "       batch plan [--mode similarity|unit] [--count K] [--size N] [--per-cluster P] [--min-words W] [--max-words W] [--names FILE]\n" +
                            "       batch init ID [--refresh-pc] | batch next D [--tier T] | batch rec D NAME TIER [NOTE] | batch rec D NAME TIER skip|error NOTE\n" +
                            "       batch test D [--tier T] NAME... [-n N] | batch test D NAME --side [N]\n" +
                            "       batch land ID [--revert] [--export] | batch feedback ID|--all\n" +
                            "       batch propagate CLUSTER...|--all [--take BATCH]... [--size N] [--land] | batch pool --tier T ID... [--max N]\n" +
                            "       batch retest ID|--all [--skip ID,ID] | batch check-nonmatching [--out FILE]\n" +
                            "       batch header-pr PR|--commit REV [--base REV] [--dry-run]");
    return 2;
}

class Config
{
    public string Repo = "", Work = "", DotnetDir = "";
    public string Game = "is";
    public string MatchTool => Path.Combine(Repo, "tools/bin/match");
    public string Templates => Path.Combine(Repo, "tools/batch_templates");
    public string ClustersTsv => Path.Combine(Work, "clusters_is.tsv");
    public string BatchesTsv => Path.Combine(Work, "batches.tsv");
    public string ProtoFixesTsv => Path.Combine(Work, "proto_fixes.tsv");
    public string HeaderGapsTsv => Path.Combine(Work, "header_gaps.tsv");
    public string Snapshot => Path.Combine(Work, "snapshot");
    public string ExportTool => Path.Combine(Work, "repo_export.cs");

    /// The options before or after the command (only --work); returns the other arguments.
    public static (Config, string[]) Read(string[] args)
    {
        string repo = Path.GetFullPath(Path.Combine(AppContext.BaseDirectory, "..", ".."));
        string work = Path.Combine(repo, ".agents", "match");
        var rest = new List<string>();
        for (int i = 0; i < args.Length; i++)
            if (args[i] == "--work" && i + 1 < args.Length)
                work = Path.GetFullPath(args[++i]);
            else
                rest.Add(args[i]);
        Directory.CreateDirectory(Path.Combine(work, "batches"));
        string dotnetDir = Environment.GetEnvironmentVariable("DOTNET_ROOT") ??
                           Path.Combine(Environment.GetEnvironmentVariable("HOME") ?? "", ".local", "bin");
        return (new Config { Repo = repo, Work = work, DotnetDir = dotnetDir }, rest.ToArray());
    }

    public string GetBatchDir(string idOrPath) =>
        Directory.Exists(idOrPath) && File.Exists(Path.Combine(idOrPath, "results.tsv"))
            ? Path.GetFullPath(idOrPath) : Path.Combine(Work, "batches", idOrPath);
}

/// claims.tsv in the repo (tools/claim.cs): batches leave alone the functions others claim, and their own rows
/// are claims too.
static class ClaimFile
{
    /// The functions of every batch and those claimed by someone else (a claim of 30 days or less, not a batch's).
    public static HashSet<string> GetPlanned(Config cfg, List<Dictionary<string, string>> batches)
    {
        var planned = batches.Select(r => r["name"]).ToHashSet();
        foreach (var row in Tsv.Read(Path.Combine(cfg.Repo, "claims.tsv")))
            if (!row["by"].StartsWith("batch:") && DateTime.TryParse(row["date"], CultureInfo.InvariantCulture, DateTimeStyles.None, out var d)
                && (DateTime.UtcNow.Date - d).TotalDays <= 30)
                planned.Add(row["name"]);
        return planned;
    }

    /// Only for the default work dir: the claims are the maintainers' batches, not a trial work dir's.
    public static void SetBatchClaims(Config cfg)
    {
        string tool = Path.Combine(cfg.Repo, "tools/bin/claim");
        if (!File.Exists(tool) || Path.GetFullPath(cfg.Work) != Path.Combine(cfg.Repo, ".agents", "match"))
            return;
        var start = new ProcessStartInfo(tool, ["batches", "--work", cfg.Work]) { RedirectStandardOutput = true, RedirectStandardError = true };
        using var p = Process.Start(start)!;
        string output = p.StandardOutput.ReadToEnd() + p.StandardError.ReadToEnd();
        p.WaitForExit();
        Console.Error.Write($"claims: {output}");
    }
}

/// A contributor's include/ edit carried into the maintainers' inputs, so the next export keeps it: changed or new
/// declarations of include/is become WORK/proto_fixes.tsv rows, changed or new types of the type headers a
/// numbered WORK/header_proposals file with a README row. Read from a pull request through gh, or from commits.
static class HeaderPr
{
    static readonly string[] TypeHeaders = ["include/p2_structs.h", "include/p2_enums.h", "include/psp_types.h"];

    public static int Run(Config cfg, string[] rest)
    {
        string? pr = null, commit = null, baseRev = null;
        bool dryRun = false;
        for (int i = 0; i < rest.Length; i++)
        {
            string a = rest[i];
            string Next() => i + 1 < rest.Length ? rest[++i] : throw new ArgumentException($"{a} needs a value");
            switch (a)
            {
                case "--commit": commit = Next(); break;
                case "--base": baseRev = Next(); break;
                case "--dry-run": dryRun = true; break;
                default:
                    if (a.StartsWith('-') || pr is not null)
                        throw new ArgumentException($"unexpected {a}");
                    pr = a;
                    break;
            }
        }
        if ((pr is null) == (commit is null))
            throw new ArgumentException("header-pr takes a pull request number or --commit REV");

        string id, source, oldRev, newRev;
        if (pr is not null)
        {
            var (code, json) = Proc.Run("gh", ["pr", "view", pr, "--json", "number,state,author,title,baseRefOid,headRefOid"], cfg.Repo);
            if (code != 0)
                throw new IOException($"gh pr view {pr} failed:\n{json}");
            var root = System.Text.Json.JsonDocument.Parse(json).RootElement;
            int number = root.GetProperty("number").GetInt32();
            string state = root.GetProperty("state").GetString() ?? "";
            if (state != "MERGED")
                Console.WriteLine($"PR #{number} is {state.ToLowerInvariant()}, not merged");
            newRev = root.GetProperty("headRefOid").GetString() ?? "";
            if (Proc.Run("git", ["cat-file", "-e", newRev + "^{commit}"], cfg.Repo).Code != 0)
                Git(cfg, "fetch", "--quiet", "origin", $"pull/{number}/head");
            oldRev = Git(cfg, "merge-base", root.GetProperty("baseRefOid").GetString() ?? "", newRev).Trim();
            id = $"pr{number}";
            source = $"PR #{number} by {root.GetProperty("author").GetProperty("login").GetString()}: {root.GetProperty("title").GetString()}";
        }
        else
        {
            newRev = Git(cfg, "rev-parse", "--short", commit!).Trim();
            oldRev = Git(cfg, "rev-parse", "--short", baseRev ?? commit + "^1").Trim();
            id = $"commit-{newRev}";
            source = $"commits {oldRev}..{newRev}: {Git(cfg, "log", "-1", "--format=%s", newRev).Trim()}";
        }

        var rows = new List<Dictionary<string, string>>();
        var types = new List<(string File, Statement Stmt)>();
        var removed = new List<string>();
        foreach (var line in Git(cfg, "diff", "--name-status", "--no-renames", oldRev, newRev, "--", "include/").Split('\n', StringSplitOptions.RemoveEmptyEntries))
        {
            var f = line.Split('\t');
            string path = f[1];
            var before = f[0] == "A" ? [] : Parse(Git(cfg, "show", $"{oldRev}:{path}"));
            var after = f[0] == "D" ? [] : Parse(Git(cfg, "show", $"{newRev}:{path}"));
            var changed = after.Values.Where(s => !before.TryGetValue(s.Key, out var o) || o.Text != s.Text).ToList();
            removed.AddRange(before.Keys.Where(k => !after.ContainsKey(k)).Select(k => $"{path}: {k}"));
            if (path.StartsWith("include/is/"))
                rows.AddRange(changed.Select(s => new Dictionary<string, string>
                {
                    ["name"] = s.Name, ["decl"] = Regex.Replace(s.Code, @"\s+", " "), ["batch"] = id, ["note"] = source,
                }));
            else if (TypeHeaders.Contains(path))
                types.AddRange(changed.Select(s => (path, s)));
            else
                Console.WriteLine($"{path}: not recorded ({(path.StartsWith("include/ep/") ? "EP declarations have no fix file" : "written by hand, kept by git")})");
        }

        foreach (var r in rows)
            Console.WriteLine($"proto_fixes.tsv: {r["name"]}\t{r["decl"]}");
        foreach (var (file, s) in types)
            Console.WriteLine($"{Path.GetFileName(file)}: {s.Key}");
        foreach (var k in removed)
            Console.WriteLine($"removed, not recorded (drop it in the IDB): {k}");
        if (dryRun)
            return 0;
        int added = Feedback.Add(cfg.ProtoFixesTsv, rows, Console.WriteLine);
        Console.WriteLine($"{added} new rows in {cfg.ProtoFixesTsv}");
        if (types.Count > 0)
            Console.WriteLine($"types: {WriteProposal(cfg, id, source, types, removed)}");
        return 0;
    }

    /// WORK/header_proposals/NN-ID.h with the new text of each changed type, and its README row.
    static string WriteProposal(Config cfg, string id, string source, List<(string File, Statement Stmt)> types, List<string> removed)
    {
        string dir = Path.Combine(cfg.Work, "header_proposals");
        Directory.CreateDirectory(dir);
        int number = Directory.GetFiles(dir, "*.h").Select(p => Regex.Match(Path.GetFileName(p), @"^(\d+)-"))
                              .Where(m => m.Success).Select(m => int.Parse(m.Groups[1].Value)).DefaultIfEmpty(0).Max() + 1;
        string name = $"{number:00}-{id}.h";
        var sb = new StringBuilder($"/* {source}\n   The new text of the types it changes, to carry into the IDB. */\n");
        foreach (var group in types.GroupBy(t => t.File))
        {
            sb.Append($"\n/* ---- {group.Key} ---- */\n");
            foreach (var (_, s) in group)
                sb.Append(s.Condition == "" ? $"\n{s.Text}\n" : $"\n#if {s.Condition}\n{s.Text}\n#endif\n");
        }
        if (removed.Count > 0)
            sb.Append($"\n/* removed: {string.Join(", ", removed)} */\n");
        File.WriteAllText(Path.Combine(dir, name), sb.ToString());
        string readme = Path.Combine(dir, "README.md");
        if (File.Exists(readme))
        {
            string text = File.ReadAllText(readme);
            string row = $"| {number} | `{name}` | {source.Replace("|", "/")} | {string.Join(", ", types.Select(t => t.Stmt.Name).Distinct())} |\n";
            File.WriteAllText(readme, text.EndsWith('\n') ? text + row : text + "\n" + row);
        }
        return Path.Combine(dir, name);
    }

    static string Git(Config cfg, params string[] args)
    {
        var start = new ProcessStartInfo("git", args) { RedirectStandardOutput = true, RedirectStandardError = true, WorkingDirectory = cfg.Repo };
        using var p = Process.Start(start)!;
        var err = p.StandardError.ReadToEndAsync();
        string output = p.StandardOutput.ReadToEnd();
        p.WaitForExit();
        return p.ExitCode == 0 ? output : throw new IOException($"git {string.Join(' ', args)}: {err.Result.Trim()}");
    }

    /// One top-level statement: its name, the #if condition around it ("" for none), its text with the comment
    /// just above it, and its code without comments.
    public record Statement(string Name, string Condition, string Text, string Code)
    {
        public string Key => Condition == "" ? Name : $"{Name} (#if {Condition})";
    }

    /// The top-level declarations and #defines of a header by key; include guards and #include lines are left out.
    public static Dictionary<string, Statement> Parse(string text)
    {
        var result = new Dictionary<string, Statement>();
        var conditions = new List<string>();
        var comment = new List<string>();
        var body = new List<string>();
        bool inComment = false;
        int depth = 0;
        foreach (var raw in text.Split('\n'))
        {
            string line = raw.TrimEnd('\r');
            if (body.Count == 0)
            {
                string t = line.Trim();
                if (inComment || t.StartsWith("/*") && !Regex.IsMatch(t, @"\*/\s*\S"))
                {
                    comment.Add(line);
                    inComment = !t.Contains("*/");
                    continue;
                }
                if (t == "")
                {
                    comment.Clear();
                    continue;
                }
                if (t.StartsWith('#'))
                {
                    var d = Regex.Match(t, @"^#\s*(\w+)\s*(.*?)\s*(/\*.*)?$");
                    string directive = d.Groups[1].Value, arg = d.Groups[2].Value;
                    switch (directive)
                    {
                        case "ifdef": conditions.Add($"defined({arg})"); break;
                        case "ifndef": conditions.Add($"!defined({arg})"); break;
                        case "if": conditions.Add(arg); break;
                        case "elif" when conditions.Count > 0: conditions[^1] = arg; break;
                        case "else" when conditions.Count > 0: conditions[^1] = Negate(conditions[^1]); break;
                        case "endif" when conditions.Count > 0: conditions.RemoveAt(conditions.Count - 1); break;
                        case "define" when Regex.Match(arg, @"^(\w+)") is { Success: true } m && !IsGuard(conditions, m.Groups[1].Value):
                            Add(result, m.Groups[1].Value, conditions, comment, [line], t);
                            break;
                    }
                    comment.Clear();
                    continue;
                }
            }
            body.Add(line);
            string code = StripComments(line);
            depth += code.Count(c => c == '{') - code.Count(c => c == '}');
            if (depth == 0 && code.TrimEnd().EndsWith(';'))
            {
                string all = StripComments(string.Join('\n', body)).Trim();
                if (GetName(all) is string name)
                    Add(result, name, conditions, comment, body, all);
                body.Clear();
                comment.Clear();
            }
        }
        return result;
    }

    static string Negate(string condition) =>
        Regex.IsMatch(condition, @"^!?defined\(\w+\)$") ? (condition[0] == '!' ? condition[1..] : "!" + condition) : $"!({condition})";

    static bool IsGuard(List<string> conditions, string name) => conditions.Contains($"!defined({name})") && name.EndsWith("_H");

    static void Add(Dictionary<string, Statement> result, string name, List<string> conditions, List<string> comment, List<string> body, string code)
    {
        string condition = string.Join(" && ", conditions.Where(c => !Regex.IsMatch(c, @"^!defined\(\w+_H\)$")));
        var s = new Statement(name, condition, string.Join('\n', comment.Concat(body)), code);
        result[s.Key] = s;
    }

    static string StripComments(string text) => Regex.Replace(Regex.Replace(text, @"/\*.*?\*/", " ", RegexOptions.Singleline), @"//.*", "");

    /// The name a statement declares: a function pointer's or a function's name, a struct tag, or the last word.
    static string? GetName(string code)
    {
        string s = code.TrimEnd(';').Trim();
        while (Regex.IsMatch(s, @"\{[^{}]*\}"))
            s = Regex.Replace(s, @"\{[^{}]*\}", " ");
        if (Regex.Match(s, @"\(\s*\*\s*(\w+)\s*\)") is { Success: true } fp)
            return fp.Groups[1].Value;
        if (Regex.Match(s, @"^[^(]*?(\w+)\s*\(") is { Success: true } fn)
            return fn.Groups[1].Value;
        if (Regex.Match(s, @"^(struct|union|enum)\s+(\w+)\s*$") is { Success: true } tag)
            return $"{tag.Groups[1].Value} {tag.Groups[2].Value}";
        s = Regex.Replace(s, @"(\s*\[[^\]]*\])+\s*$|\s*:\s*\w+\s*$|\s*=.*$", "", RegexOptions.Singleline);
        return Regex.Match(s, @"(\w+)\s*$") is { Success: true } last ? last.Groups[1].Value : null;
    }
}

static class Tsv
{
    public static List<Dictionary<string, string>> Read(string path)
    {
        var rows = new List<Dictionary<string, string>>();
        if (!File.Exists(path))
            return rows;
        var lines = File.ReadAllLines(path);
        if (lines.Length == 0)
            return rows;
        var head = lines[0].Split('\t');
        foreach (var line in lines.Skip(1).Where(l => l != ""))
        {
            var cells = line.Split('\t');
            var row = new Dictionary<string, string>();
            for (int i = 0; i < head.Length; i++)
                row[head[i]] = i < cells.Length ? cells[i] : "";
            rows.Add(row);
        }
        return rows;
    }

    public static void Write(string path, string[] head, IEnumerable<Dictionary<string, string>> rows)
    {
        var sb = new StringBuilder(string.Join('\t', head) + "\n");
        foreach (var row in rows)
            sb.Append(string.Join('\t', head.Select(h => row.GetValueOrDefault(h, ""))) + "\n");
        File.WriteAllText(path, sb.ToString());
    }
}

static class Proc
{
    public static (int Code, string Output) Run(string file, IEnumerable<string> args, string? cwd = null)
    {
        var start = new ProcessStartInfo(file, args) { RedirectStandardOutput = true, RedirectStandardError = true };
        if (cwd is not null)
            start.WorkingDirectory = cwd;
        using var p = Process.Start(start)!;
        var err = p.StandardError.ReadToEndAsync();
        string output = p.StandardOutput.ReadToEnd();
        p.WaitForExit();
        return (p.ExitCode, output + err.Result);
    }
}

/// One IS function from its split asm file.
class AsmFunc
{
    public string Name = "", Unit = "", Path = "";
    public uint Addr;
    public List<string> Shape = new();      // instructions with immediates, symbols and labels masked
    public int Calls, Lits;
    public bool Jtbl;
    public List<string> Callees = new(), DataRefs = new();
    public List<string> Labels = new(), Refs = new();     // alabel names it defines; symbols it names
    public int Words => Shape.Count;
}

static class AsmReader
{
    static readonly Regex Insn = new(@"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+(\S+)\s*(.*)$");
    static readonly Regex Label = new(@"^\s*(?:jlabel\s+)?(\.L\w+):?\s*$");
    static readonly Regex Reloc = new(@"%(hi|lo|gp_rel)\(([^)]+)\)");
    static readonly Regex Number = new(@"(?<![\w$.])-?(0x[0-9A-Fa-f]+|\d+)\b");
    static readonly Regex LocalLabel = new(@"\.L\w+");
    static readonly Regex Alabel = new(@"^\s*alabel\s+(\w+)");
    static readonly Regex Symbol = new(@"(?<![\w$.%])([A-Za-z_]\w*)");

    /// Every function under asm/is/nonmatchings, by name.
    public static Dictionary<string, AsmFunc> ReadAll(Config cfg)
    {
        string root = Path.Combine(cfg.Repo, "asm", cfg.Game, "nonmatchings");
        var files = Directory.GetFiles(root, "*.s", SearchOption.AllDirectories);
        var funcs = new System.Collections.Concurrent.ConcurrentDictionary<string, AsmFunc>();
        Parallel.ForEach(files, file =>
        {
            var f = Read(file);
            if (f is not null)
            {
                f.Unit = Path.GetRelativePath(root, Path.GetDirectoryName(file)!);
                funcs[f.Name] = f;
            }
        });
        return new Dictionary<string, AsmFunc>(funcs);
    }

    public static AsmFunc? Read(string file)
    {
        var lines = File.ReadAllLines(file);
        if (!lines.Any(l => l.StartsWith("glabel ")))
            return null;
        var f = new AsmFunc { Path = file, Name = System.IO.Path.GetFileNameWithoutExtension(file) };
        var labels = new Dictionary<string, int>();
        var raw = new List<(string Op, string Args)>();
        foreach (var line in lines)
        {
            if (Label.Match(line) is { Success: true } l)
                labels[l.Groups[1].Value] = raw.Count;
            else if (Alabel.Match(line) is { Success: true } al)
                f.Labels.Add(al.Groups[1].Value);
            else if (Insn.Match(line) is { Success: true } m)
            {
                if (raw.Count == 0)
                    f.Addr = Convert.ToUInt32(m.Groups[1].Value, 16);
                raw.Add((m.Groups[2].Value, m.Groups[3].Value.Trim()));
            }
        }
        if (raw.Count == 0)
            return null;
        for (int i = 0; i < raw.Count; i++)
        {
            var (op, a) = raw[i];
            if (op is "jal" or "jalr" or "bal")
            {
                f.Calls++;
                if (op == "jal")
                    f.Callees.Add(a);
            }
            foreach (Match r in Reloc.Matches(a))
            {
                string sym = r.Groups[2].Value;
                if (sym.StartsWith("lit_Jtbl"))
                    f.Jtbl = true;
                else if (sym.StartsWith("lit_"))
                    f.Lits++;
                if (!f.DataRefs.Contains(sym))
                    f.DataRefs.Add(sym);
            }
            foreach (Match sm in Symbol.Matches(Reloc.Replace(a, r => r.Groups[2].Value)))
                if (!f.Refs.Contains(sm.Value))
                    f.Refs.Add(sm.Value);
            string norm = Reloc.Replace(a, r => $"%{r.Groups[1].Value}(S)");
            if (op is "j" or "jal" && !a.StartsWith(".L"))
                norm = "F";
            int index = i;
            norm = LocalLabel.Replace(norm, m => labels.TryGetValue(m.Value, out int t) ? $"@{t - index}" : "@?");
            norm = Number.Replace(norm, "#");
            f.Shape.Add(op + " " + norm);
        }
        return f;
    }
}

/// Address, EP twin and Hex-Rays text of each function in the pseudocode snapshot.
static partial class Snapshot
{
    /// Each pseudocode block of the snapshot by address; none when the work dir has no snapshot.
    public static void ReadBlocks(Config cfg, Action<uint, string> onBlock)
    {
        string path = Path.Combine(cfg.Snapshot, "pseudocode.txt.zst");
        if (!File.Exists(path))
        {
            Console.Error.WriteLine($"batch: no {path}: no pseudocode or EP twins (an IDB export, maintainer step)");
            return;
        }
        var (code, text) = Proc.Run("zstd", ["-dc", path]);
        if (code != 0)
            throw new IOException("zstd -dc of the pseudocode snapshot failed");
        int at = 0;
        while (at < text.Length)
        {
            int next = text.IndexOf("\n//// ", at, StringComparison.Ordinal);
            int end = next < 0 ? text.Length : next + 1;
            if (text.AsSpan(at).StartsWith("//// "))
            {
                int tab = text.IndexOfAny(['\t', '\n'], at + 5);
                uint addr = Convert.ToUInt32(text[(at + 5)..tab], 16);
                onBlock(addr, text[at..end]);
            }
            at = end;
        }
    }

    public static Dictionary<uint, (string Addr, string Kind)> ReadTwins(Config cfg)
    {
        var twins = new Dictionary<uint, (string, string)>();
        var re = new Regex(@"^// EP (0x[0-9a-fA-F]+) (\w+)", RegexOptions.Multiline);
        ReadBlocks(cfg, (addr, block) =>
        {
            var m = re.Match(block);
            if (m.Success && m.Index < 200)
                twins[addr] = (m.Groups[1].Value, m.Groups[2].Value);
        });
        return twins;
    }

    /// Prototype of each function by name from scan.tsv, as "RET(ARGS)".
    public static Dictionary<string, string> ReadPrototypes(Config cfg)
    {
        var protos = new Dictionary<string, string>();
        string path = Path.Combine(cfg.Snapshot, "scan.tsv");
        if (!File.Exists(path))
            return protos;
        foreach (var line in File.ReadLines(path))
        {
            var c = line.Split('\t');
            if (c.Length > 6 && c[0] == "F")
                protos[c[2]] = c[6];
        }
        return protos;
    }

    /// The C declaration of NAME from a scan.tsv prototype ("void(s32 a)" or "void (*(void (*a1)()))()").
    public static string Declare(string name, string proto)
    {
        proto = SetProjectTypes(proto);
        int ptr = proto.IndexOf("(*(", StringComparison.Ordinal);
        if (ptr >= 0)
            return proto[..(ptr + 2)] + name + proto[(ptr + 2)..] + ";";
        int open = proto.IndexOf('(');
        return open < 0 ? $"/* {name}: {proto} */" : $"{proto[..open].TrimEnd()} {name}{proto[open..]};";
    }
}

static partial class Snapshot
{
    static readonly (Regex From, string To)[] Types =
    [
        (new(@"\bunsigned __int8\b"), "u8"), (new(@"\bunsigned __int16\b"), "u16"), (new(@"\bunsigned int\b"), "u32"),
        (new(@"\b__int8\b"), "s8"), (new(@"\b__int16\b"), "s16"), (new(@"\bint\b"), "s32"), (new(@"\b_BYTE\b"), "u8"),
        (new(@"\b_WORD\b"), "u16"), (new(@"\b_DWORD\b"), "u32"), (new(@"\b__fastcall\s*"), ""),
    ];

    /// IDA's integer types as the project's s32, u8 and so on.
    public static string SetProjectTypes(string text) => Types.Aggregate(text, (t, r) => r.From.Replace(t, r.To));
}

/// Unit sources: which functions are C, NON_MATCHING drafts or asm.
static class Sources
{
    static readonly Regex IncludeAsm = new(@"INCLUDE_ASM\(\s*(\w+)\s*\)");
    static readonly Regex NonMatching = new(@"#ifdef NON_MATCHING.*?INCLUDE_ASM\(\s*(\w+)\s*\)", RegexOptions.Singleline);

    public static string GetState(Config cfg, string unit, string name, Dictionary<string, string> cache)
    {
        if (!cache.TryGetValue(unit, out var text))
        {
            string path = Path.Combine(cfg.Repo, "src", cfg.Game, unit + ".c");
            cache[unit] = text = File.Exists(path) ? File.ReadAllText(path) : "";
        }
        if (NonMatching.Matches(text).Any(m => m.Groups[1].Value == name))
            return "nm";
        return IncludeAsm.Matches(text).Any(m => m.Groups[1].Value == name) || text == "" ? "asm" : "c";
    }
}

static class Clusters
{
    public static readonly string[] Head = ["name", "addr", "words", "unit", "exact", "exact_n", "near", "near_n",
                                            "dist", "leaf", "calls", "lits", "jtbl", "shared_label", "ep", "ep_kind", "state"];

    public static int Run(Config cfg, string[] args)
    {
        double near = 0.1;
        int nearMax = 400;
        for (int i = 0; i < args.Length; i++)
            switch (args[i])
            {
                case "--near": near = double.Parse(args[++i], CultureInfo.InvariantCulture); break;
                case "--near-max": nearMax = int.Parse(args[++i]); break;
                default: throw new ArgumentException($"unknown option {args[i]}");
            }
        var sw = Stopwatch.StartNew();
        var funcs = AsmReader.ReadAll(cfg);
        var twins = Snapshot.ReadTwins(cfg);
        Console.Error.WriteLine($"read {funcs.Count} functions, {twins.Count} twins in {sw.ElapsedMilliseconds} ms");

        // Exact clusters: the same masked shape. Ids by size, then smallest function first.
        var exact = funcs.Values.GroupBy(f => string.Join('\n', f.Shape))
                         .Select(g => g.OrderBy(f => f.Addr).ToList())
                         .OrderByDescending(g => g.Count).ThenBy(g => g[0].Words).ThenBy(g => g[0].Addr).ToList();
        var exactId = new Dictionary<string, (string Id, int N, int Index)>();
        for (int i = 0; i < exact.Count; i++)
            foreach (var f in exact[i])
                exactId[f.Name] = ($"E{i + 1:d5}", exact[i].Count, i);

        // Near groups over the exact clusters: leader clustering by normalised edit distance of the shapes.
        var tokens = new Dictionary<string, int>();
        int[] Encode(List<string> shape) => shape.Select(s => tokens.TryGetValue(s, out int t) ? t : tokens[s] = tokens.Count).ToArray();
        var reps = exact.Select((g, i) => (Index: i, Seq: Encode(g[0].Shape))).OrderBy(r => r.Seq.Length).ToList();
        var leaders = new List<(int Index, int[] Seq, int[] Hist)>();
        var nearOf = new int[exact.Count];
        var distOf = new double[exact.Count];
        foreach (var (index, seq) in reps)
        {
            var hist = GetHistogram(seq);
            int best = -1;
            double bestDist = 2;
            if (seq.Length <= nearMax && seq.Length >= 4)
            {
                int budget = (int)(near * seq.Length);
                foreach (var l in leaders)
                {
                    if (l.Seq.Length < seq.Length - budget || l.Seq.Length > seq.Length)
                        continue;
                    if (GetHistogramDistance(hist, l.Hist) / 2 > budget)
                        continue;
                    int d = GetEditDistance(l.Seq, seq, budget);
                    if (d <= budget && (double)d / seq.Length < bestDist)
                        (best, bestDist) = (l.Index, (double)d / seq.Length);
                }
            }
            if (best < 0)
            {
                leaders.Add((index, seq, hist));
                (nearOf[index], distOf[index]) = (index, 0);
            }
            else
                (nearOf[index], distOf[index]) = (best, bestDist);
        }
        var nearCount = new Dictionary<int, int>();
        for (int i = 0; i < exact.Count; i++)
            nearCount[nearOf[i]] = nearCount.GetValueOrDefault(nearOf[i]) + exact[i].Count;

        // A label inside a function that another function names: that function cannot become C alone.
        var labelOwner = new Dictionary<string, string>();
        foreach (var f in funcs.Values)
            foreach (var l in f.Labels)
                labelOwner[l] = f.Name;
        var shared = new HashSet<string>();
        foreach (var f in funcs.Values)
            foreach (var r in f.Refs)
                if (labelOwner.TryGetValue(r, out var owner) && owner != f.Name)
                    shared.Add(owner);
        var states = new Dictionary<string, string>();
        var rows = new List<Dictionary<string, string>>();
        foreach (var f in funcs.Values)
        {
            var (id, n, index) = exactId[f.Name];
            int lead = nearOf[index];
            twins.TryGetValue(f.Addr, out var twin);
            rows.Add(new Dictionary<string, string>
            {
                ["name"] = f.Name, ["addr"] = $"{f.Addr:x8}", ["words"] = f.Words.ToString(), ["unit"] = f.Unit,
                ["exact"] = id, ["exact_n"] = n.ToString(), ["near"] = exactId[exact[lead][0].Name].Id,
                ["near_n"] = nearCount[lead].ToString(), ["dist"] = distOf[index].ToString("0.000", CultureInfo.InvariantCulture),
                ["leaf"] = f.Calls == 0 ? "1" : "0", ["calls"] = f.Calls.ToString(), ["lits"] = f.Lits.ToString(),
                ["jtbl"] = f.Jtbl ? "1" : "0", ["shared_label"] = shared.Contains(f.Name) ? "1" : "0", ["ep"] = twin.Addr ?? "", ["ep_kind"] = twin.Kind ?? "",
                ["state"] = Sources.GetState(cfg, f.Unit, f.Name, states),
            });
        }
        rows = rows.OrderBy(r => r["near"]).ThenBy(r => r["exact"]).ThenBy(r => r["addr"]).ToList();
        Tsv.Write(cfg.ClustersTsv, Head, rows);

        int inExact = rows.Count(r => r["exact_n"] != "1"), inNear = rows.Count(r => r["near_n"] != "1");
        Console.WriteLine($"{rows.Count} functions, {exact.Count} shapes, {exact.Count(g => g.Count > 1)} exact clusters " +
                          $"({inExact} functions), {leaders.Count} near groups, {inNear} functions in a group of 2+; " +
                          $"{sw.ElapsedMilliseconds} ms -> {cfg.ClustersTsv}");
        return 0;
    }

    static int[] GetHistogram(int[] seq)
    {
        var h = new int[64];
        foreach (int t in seq)
            h[t & 63]++;
        return h;
    }

    static int GetHistogramDistance(int[] a, int[] b)
    {
        int d = 0;
        for (int i = 0; i < 64; i++)
            d += Math.Abs(a[i] - b[i]);
        return d;
    }

    /// Levenshtein distance, or limit + 1 once it is known to exceed limit.
    static int GetEditDistance(int[] a, int[] b, int limit)
    {
        var prev = new int[b.Length + 1];
        var cur = new int[b.Length + 1];
        for (int j = 0; j <= b.Length; j++)
            prev[j] = j;
        for (int i = 1; i <= a.Length; i++)
        {
            cur[0] = i;
            int rowMin = i;
            for (int j = 1; j <= b.Length; j++)
            {
                int v = Math.Min(Math.Min(prev[j] + 1, cur[j - 1] + 1), prev[j - 1] + (a[i - 1] == b[j - 1] ? 0 : 1));
                cur[j] = v;
                rowMin = Math.Min(rowMin, v);
            }
            if (rowMin > limit)
                return limit + 1;
            (prev, cur) = (cur, prev);
        }
        return prev[b.Length];
    }
}

static class Planner
{
    public static readonly string[] Head = ["batch", "name", "addr", "words", "unit", "cluster", "near", "note"];

    public static int Run(Config cfg, string[] args)
    {
        string mode = "similarity";
        int count = 10, size = 80, minWords = 1, maxWords = 80, perCluster = 1;
        string? namesFile = null;
        for (int i = 0; i < args.Length; i++)
            switch (args[i])
            {
                case "--mode": mode = args[++i]; break;
                case "--count": count = int.Parse(args[++i]); break;
                case "--size": size = int.Parse(args[++i]); break;
                case "--max-words": maxWords = int.Parse(args[++i]); break;
                case "--min-words": minWords = int.Parse(args[++i]); break;
                case "--per-cluster": perCluster = int.Parse(args[++i]); break;
                case "--names": namesFile = args[++i]; break;
                default: throw new ArgumentException($"unknown option {args[i]}");
            }
        if (mode is not ("similarity" or "unit"))
            throw new ArgumentException($"unknown mode {mode}");
        if (namesFile is not null)
            return PlanNames(cfg, namesFile, count, size);
        var batches = Tsv.Read(cfg.BatchesTsv);
        var planned = ClaimFile.GetPlanned(cfg, batches);
        var dataUnits = ReadDataUnits(cfg);
        var rows = Tsv.Read(cfg.ClustersTsv);
        if (rows.Count == 0)
            throw new FileNotFoundException($"no {cfg.ClustersTsv}; run batch clusters");
        // Candidates: still asm, not SDK or library code, no label another function names, no jump table outside
        // a data unit (C cannot name it).
        var todo = rows.Where(r => r["state"] == "asm" && !r["unit"].StartsWith("lib/") && !planned.Contains(r["name"]) &&
                                   r["shared_label"] == "0" && (r["jtbl"] == "0" || dataUnits.Contains(r["unit"])))
                       .ToList();
        // A cluster with a matched member, or a member planned and not yet failed, goes to `batch propagate`;
        // members propagate could not template come back.
        var templates = Propagator.GetTemplates(cfg);
        var results = Results.ReadAll(cfg);
        var unpropagated = Propagator.ReadFailed(cfg);
        bool IsPending(string name) => planned.Contains(name) &&
            (!results.TryGetValue(name, out var rs) || rs.Any(x => x is "todo" or "match"));
        var covered = rows.Where(r => templates.ContainsKey(r["name"]) || IsPending(r["name"])).Select(r => r["exact"]).ToHashSet();
        int skipped = todo.Count(r => covered.Contains(r["exact"]) && !unpropagated.Contains(r["name"]));
        todo = todo.Where(r => !covered.Contains(r["exact"]) || unpropagated.Contains(r["name"])).ToList();
        string prefix = mode == "similarity" ? "S" : "U";
        int next = batches.Select(r => r["batch"]).Where(b => b.StartsWith(prefix))
                          .Select(b => int.Parse(b[1..])).DefaultIfEmpty(0).Max() + 1;
        var groups = new List<List<Dictionary<string, string>>>();
        if (mode == "similarity")
        {
            // Exact clusters of 2+ functions, smallest shape first, PERCLUSTER members each; propagate does the rest.
            var clusters = todo.Where(r => int.Parse(r["words"]) is int w && w >= minWords && w <= maxWords)
                               .GroupBy(r => r["exact"]).Where(g => int.Parse(g.First()["exact_n"]) >= 2)
                               .OrderBy(g => int.Parse(g.First()["words"])).ThenBy(g => g.First()["near"]).ThenBy(g => g.Key);
            var current = new List<Dictionary<string, string>>();
            foreach (var g in clusters)
                foreach (var r in g.OrderBy(r => r["addr"]).Take(perCluster))
                {
                    current.Add(r);
                    if (current.Count == size)
                    {
                        groups.Add(current);
                        current = new();
                    }
                }
            if (current.Count > 0)
                groups.Add(current);
        }
        else
        {
            foreach (var g in todo.GroupBy(r => r["unit"]).OrderBy(g => g.Sum(r => int.Parse(r["words"]))))
                groups.AddRange(g.OrderBy(r => r["addr"]).Chunk(size).Select(c => c.ToList()));
        }
        var added = new List<Dictionary<string, string>>();
        foreach (var g in groups.Take(count))
        {
            string id = $"{prefix}{next++:d4}";
            foreach (var r in g.OrderBy(r => r["unit"]).ThenBy(r => r["addr"]))
                added.Add(new Dictionary<string, string>
                {
                    ["batch"] = id, ["name"] = r["name"], ["addr"] = r["addr"], ["words"] = r["words"],
                    ["unit"] = r["unit"], ["cluster"] = r["exact"], ["near"] = r["near"],
                });
        }
        Tsv.Write(cfg.BatchesTsv, Head, batches.Concat(added));
        foreach (var g in added.GroupBy(r => r["batch"]))
            Console.WriteLine($"{g.Key}\t{g.Count()} functions\t{g.Sum(r => int.Parse(r["words"]))} words\t" +
                              $"{g.Select(r => r["cluster"]).Distinct().Count()} clusters\t{g.Select(r => r["unit"]).Distinct().Count()} units");
        Console.WriteLine($"{todo.Count - added.Count} candidates left unplanned; {skipped} skipped in {covered.Count} clusters for propagate");
        return 0;
    }

    /// P batches of the functions FILE names, in file order: lines of one name, or cluster, name, reason (as
    /// propagate/failed.tsv). Functions unknown, still C, already planned or matched are left out. The reason, else
    /// the function's propagate/failed.tsv reason, becomes the row note.
    static int PlanNames(Config cfg, string file, int count, int size)
    {
        var batches = Tsv.Read(cfg.BatchesTsv);
        var planned = ClaimFile.GetPlanned(cfg, batches);
        var results = Results.ReadAll(cfg);
        var clusters = Tsv.Read(cfg.ClustersTsv).ToDictionary(r => r["name"]);
        string failedPath = Path.Combine(cfg.Work, "propagate", "failed.tsv");
        var failed = (File.Exists(failedPath) ? File.ReadLines(failedPath) : []).Select(l => l.Split('\t')).Where(f => f.Length >= 3)
                         .GroupBy(f => f[1]).ToDictionary(g => g.Key, g => g.Last()[2]);
        var todo = new List<(Dictionary<string, string> Row, string Note)>();
        var skipped = new Dictionary<string, int>();
        foreach (var f in File.ReadLines(file).Select(l => l.Trim().Split('\t')).Where(f => f[0] != ""))
        {
            string name = f.Length == 1 ? f[0] : f[1];
            if (name == "name")
                continue;
            string? why = !clusters.TryGetValue(name, out var r) ? "unknown" : r["state"] != "asm" ? "C" :
                planned.Contains(name) ? "planned" : results.TryGetValue(name, out var rs) && rs.Contains("match") ? "matched" :
                todo.Any(t => t.Row["name"] == name) ? "repeated" : null;
            if (why is not null)
            {
                skipped[why] = skipped.GetValueOrDefault(why) + 1;
                continue;
            }
            todo.Add((r!, f.Length > 2 ? f[2] : failed.GetValueOrDefault(name, "")));
        }
        int next = batches.Select(r => r["batch"]).Where(b => b.StartsWith('P')).Select(b => int.Parse(b[1..])).DefaultIfEmpty(0).Max() + 1;
        var added = new List<Dictionary<string, string>>();
        foreach (var chunk in todo.Chunk(size).Take(count))
        {
            string id = $"P{next++:d4}";
            foreach (var (r, note) in chunk)
                added.Add(new()
                {
                    ["batch"] = id, ["name"] = r["name"], ["addr"] = r["addr"], ["words"] = r["words"],
                    ["unit"] = r["unit"], ["cluster"] = r["exact"], ["near"] = r["near"], ["note"] = note,
                });
        }
        Tsv.Write(cfg.BatchesTsv, Head, batches.Concat(added));
        foreach (var g in added.GroupBy(r => r["batch"]))
            Console.WriteLine($"{g.Key}\t{g.Count()} functions\t{g.Sum(r => int.Parse(r["words"]))} words\t" +
                              $"{g.Select(r => r["cluster"]).Distinct().Count()} clusters\t{g.Select(r => r["unit"]).Distinct().Count()} units");
        Console.WriteLine($"{todo.Count - added.Count} named functions left unplanned; {skipped.Values.Sum()} skipped" +
                          (skipped.Count > 0 ? $" ({string.Join(", ", skipped.Select(kv => $"{kv.Value} {kv.Key}"))})" : ""));
        return 0;
    }

    public static HashSet<string> ReadDataUnits(Config cfg)
    {
        string path = Path.Combine(cfg.Repo, "config", cfg.Game, "unit_options.txt");
        return File.ReadLines(path).Where(l => !l.StartsWith('#') && l.Split(' ').Skip(1).Contains("data"))
                   .Select(l => l.Split(' ')[0]).ToHashSet();
    }
}

static class Scaffold
{
    public static readonly string[] ResultsHead = ["name", "words", "unit", "result", "tier", "attempts", "checks",
                                                   "minutes", "note"];

    public static int Run(Config cfg, string id, bool refreshPc)
    {
        var rows = Tsv.Read(cfg.BatchesTsv).Where(r => r["batch"] == id).ToList();
        if (rows.Count == 0)
            throw new KeyNotFoundException($"no batch {id} in {cfg.BatchesTsv}");
        string dir = Path.Combine(cfg.Work, "batches", id);
        bool exists = File.Exists(Path.Combine(dir, "results.tsv"));
        if (exists && !refreshPc)
            throw new ArgumentException($"{dir} exists; delete it to scaffold again, or use --refresh-pc");
        if (!exists && refreshPc)
            throw new ArgumentException($"{dir} has no results.tsv; run init without --refresh-pc");
        Directory.CreateDirectory(Path.Combine(dir, "pc"));
        var clusters = Tsv.Read(cfg.ClustersTsv).ToDictionary(r => r["name"]);
        var protos = Snapshot.ReadPrototypes(cfg);
        var headers = Headers.Read(cfg);
        var addrs = rows.ToDictionary(r => Convert.ToUInt32(r["addr"], 16), r => r["name"]);
        var pseudo = new Dictionary<string, string>();
        Snapshot.ReadBlocks(cfg, (addr, block) =>
        {
            if (addrs.TryGetValue(addr, out var name))
                pseudo[name] = block;
        });

        var notes = new StringBuilder($"# Batch {id}\n\n| name | words | unit | cluster | near | leaf | lits | EP twin |\n|-|-|-|-|-|-|-|-|\n");
        foreach (var r in rows)
        {
            string name = r["name"], unit = r["unit"];
            var c = clusters[name];
            string asmPath = Path.Combine(cfg.Repo, "asm", cfg.Game, "nonmatchings", unit, name + ".s");
            var f = AsmReader.Read(asmPath) ?? throw new InvalidDataException($"no asm for {name}");
            File.Copy(asmPath, Path.Combine(dir, "pc", name + ".s"), true);
            string head = $"// {cfg.Game}/{unit} {name} 0x{r["addr"]}, {r["words"]} words, cluster {c["exact"]} " +
                          $"({c["exact_n"]}), near {c["near"]} ({c["near_n"]}){(c["ep"] != "" ? $", EP {c["ep"]} {c["ep_kind"]}" : "")}\n" +
                          $"// prototype: {(headers.TryGetValue(name, out var h) ? $"{h.Decl} ({h.Path}:{h.Line})" : protos.TryGetValue(name, out var p) ? Snapshot.Declare(name, p) + " (IDB; no header line)" : "unknown")}\n";
            string pcPath = Path.Combine(dir, "pc", name + ".c");
            // the precheck's hint lines survive a refresh
            if (refreshPc && File.Exists(pcPath))
                head += string.Concat(File.ReadLines(pcPath).Where(l => l.StartsWith("// hint") || l.StartsWith("// not declared")).Select(l => l + "\n"));
            File.WriteAllText(pcPath, head + (pseudo.TryGetValue(name, out var pc) ? Snapshot.SetProjectTypes(pc) : "// no pseudocode\n"));
            File.WriteAllText(Path.Combine(dir, "pc", name + ".h"), GetDeclarations(f, headers));
            // propagate's last draft of a cluster member it could not match is the first draft
            string propagated = Path.Combine(cfg.Work, "propagate", c["exact"], name + ".c");
            if (!refreshPc && File.Exists(propagated))
                File.Copy(propagated, Path.Combine(dir, name + ".c"), true);
            notes.Append($"| {name} | {r["words"]} | {unit} | {c["exact"]} ({c["exact_n"]}) | {c["near"]} ({c["near_n"]}) | " +
                         $"{c["leaf"]} | {c["lits"]} | {c["ep_kind"]} |\n");
        }
        if (refreshPc)
        {
            StructCut.Write(cfg, dir, rows.Select(r => r["name"]).ToList());
            Console.WriteLine($"{dir}: pc/ rewritten for {rows.Count} functions");
            return 0;
        }
        notes.Append("\nClusters: same `cluster` = same masked opcode shape (one C template, other constants and symbols).\n\n" +
                     "## Findings\n\n");
        File.WriteAllText(Path.Combine(dir, "notes.md"), notes.ToString());
        Tsv.Write(Path.Combine(dir, "results.tsv"), ResultsHead, rows.Select(r => new Dictionary<string, string>
        {
            ["name"] = r["name"], ["words"] = r["words"], ["unit"] = r["unit"], ["result"] = "todo",
            ["tier"] = "", ["attempts"] = "0", ["checks"] = "0", ["minutes"] = "0", ["note"] = r.GetValueOrDefault("note", ""),
        }));
        StructCut.Write(cfg, dir, rows.Select(r => r["name"]).ToList());
        var (blocked, _) = Precheck.Run(cfg, dir, false);
        Console.WriteLine($"{dir}: {rows.Count} functions, {pseudo.Count} with pseudocode, {blocked} blocked by a header gap");
        return 0;
    }

    /// Where the headers declare the callees and data of F; the unit gets the includes from match splice.
    static string GetDeclarations(AsmFunc f, Dictionary<string, (string Path, int Line, string Decl)> headers)
    {
        var sb = new StringBuilder("/* declared in these headers; match splice adds the includes, never declare them in the draft */\n");
        var names = f.Refs.Where(d => !d.StartsWith("lit_") && d != f.Name).ToList();
        foreach (var name in names.Where(headers.ContainsKey))
            sb.Append($"{headers[name].Decl}  /* {headers[name].Path}:{headers[name].Line} */\n");
        var missing = names.Where(n => !headers.ContainsKey(n)).ToList();
        if (missing.Count > 0)
            sb.Append("/* in no header (add them to D/header_gaps.tsv): " + string.Join(", ", missing) + " */\n");
        return sb.ToString();
    }
}

/// The generated declaration headers include/is/<unit>.h.
static class Headers
{
    static readonly Regex DeclName = new(@"([A-Za-z_]\w*)(?=[(\[;)])");

    /// symbol -> (header path in the repo, line, declaration)
    public static Dictionary<string, (string Path, int Line, string Decl)> Read(Config cfg)
    {
        var index = new Dictionary<string, (string, int, string)>();
        string dir = Path.Combine(cfg.Repo, "include", cfg.Game);
        foreach (var path in Directory.EnumerateFiles(dir, "*.h", SearchOption.AllDirectories))
        {
            int n = 0;
            string rel = Path.GetRelativePath(cfg.Repo, path);
            foreach (var line in File.ReadLines(path))
            {
                n++;
                if (line.Length > 0 && line[0] is not ('#' or '/') && line.EndsWith(';') && DeclName.Match(line) is { Success: true } m)
                    index.TryAdd(m.Groups[1].Value, (rel, n, line));
            }
        }
        return index;
    }

    /// Rewrites the headers with the export (repo_export.cs --headers): the IDB's declarations with
    /// WORK/proto_fixes.tsv and WORK/header_gaps.tsv over them.
    public static bool Export(Config cfg, Action<string> say)
    {
        if (!File.Exists(cfg.ExportTool))
        {
            say($"export: no {cfg.ExportTool}: the header export needs the IDB (maintainer step)");
            return false;
        }
        // run the script at its own path: it finds its work dir from there
        string tool = new FileInfo(cfg.ExportTool).ResolveLinkTarget(true)?.FullName ?? cfg.ExportTool;
        // under the lock export_headers.sh takes, so the two never write include/ at once
        var start = new ProcessStartInfo("flock", [Path.Combine(cfg.Work, "export.lock"), Path.Combine(cfg.DotnetDir, "dotnet"), tool, "--", "--headers", cfg.Game])
        {
            WorkingDirectory = cfg.Repo, RedirectStandardOutput = true, RedirectStandardError = true,
        };
        start.Environment["PATH"] = cfg.DotnetDir + ":" + Environment.GetEnvironmentVariable("PATH");
        using var p = Process.Start(start)!;
        var err = p.StandardError.ReadToEndAsync();
        string output = p.StandardOutput.ReadToEnd();
        p.WaitForExit();
        foreach (var line in (output + err.Result).Split('\n').Where(l => l != ""))
            say("export: " + line);
        string rejectedPath = Path.Combine(cfg.Work, $"{cfg.Game}_decls_rejected.tsv");
        if (File.Exists(rejectedPath))
        {
            var rejected = File.ReadAllLines(rejectedPath).Skip(1).Where(l => l != "").Select(l => l.Split('\t')).ToList();
            if (rejected.Count > 0)
                say($"export: {rejected.Count} rows rejected ({rejectedPath}): " + string.Join(", ", rejected.Select(r => $"{r[0]} ({r[^1]})")));
        }
        File.WriteAllText(Path.Combine(cfg.Work, "headers.stamp"), GetFixesHash(cfg));
        return p.ExitCode == 0;
    }

    /// Hash of the fix files the export reads; headers.stamp holds it as of the last export.
    public static string GetFixesHash(Config cfg) =>
        Convert.ToHexString(SHA1.HashData(Encoding.UTF8.GetBytes(string.Concat(
            new[] { cfg.ProtoFixesTsv, cfg.HeaderGapsTsv }.Select(f => File.Exists(f) ? File.ReadAllText(f) : "")))))[..12];

    public static bool IsStale(Config cfg)
    {
        string stamp = Path.Combine(cfg.Work, "headers.stamp");
        return !File.Exists(stamp) || File.ReadAllText(stamp) != GetFixesHash(cfg);
    }
}

/// Prototype fixes and header gaps the drafters found, collected from D/proto_fixes.tsv and D/header_gaps.tsv
/// (columns name, prototype or declaration, evidence) into WORK with the batch id.
static class Feedback
{
    public static readonly string[] Head = ["name", "decl", "batch", "note"];

    public static int Run(Config cfg, string arg)
    {
        var dirs = arg == "--all"
            ? Directory.GetDirectories(Path.Combine(cfg.Work, "batches")).Order().ToList()
            : [cfg.GetBatchDir(arg)];
        int added = dirs.Sum(d => Collect(cfg, d, Console.WriteLine));
        Console.WriteLine($"{added} new rows in {cfg.ProtoFixesTsv} and {cfg.HeaderGapsTsv}");
        return 0;
    }

    /// Adds the batch's rows not yet collected; returns how many.
    public static int Collect(Config cfg, string dir, Action<string> say)
    {
        string id = Path.GetFileName(dir);
        int added = 0;
        foreach (var (file, target, isProto) in new[] { ("proto_fixes.tsv", cfg.ProtoFixesTsv, true), ("header_gaps.tsv", cfg.HeaderGapsTsv, false) })
        {
            string path = Path.Combine(dir, file);
            if (!File.Exists(path))
                continue;
            var lines = File.ReadAllLines(path).Where(l => l.Trim() != "").ToList();
            if (lines.Count < 2)
                continue;
            var head = lines[0].Split('\t').Select(h => h.Trim().ToLowerInvariant()).ToArray();
            // the declaration column: the last one named like a prototype or declaration, else the second
            int declCol = Array.FindLastIndex(head, h => h.Contains("correct") || h.Contains("prototype") || h.Contains("decl"));
            if (declCol < 0 || head[declCol].Contains("idb"))
                declCol = head.Length > 1 && !head[1].Contains("idb") ? 1 : -1;
            var rows = new List<Dictionary<string, string>>();
            foreach (var line in lines.Skip(1))
            {
                var c = line.Split('\t');
                string name = c[0].Trim();
                string decl = declCol >= 0 && declCol < c.Length ? GetDeclaration(name, c[declCol].Trim(), isProto) : "";
                if (isProto && decl != "" && Regex.Match(decl, @"^[^()]*?(\w+)\s*\(") is { Success: true } pm && pm.Groups[1].Value != name)
                {
                    say($"proto_fixes.tsv: {id}: {name}: decl declares {pm.Groups[1].Value}, not merged: {decl}");
                    continue;
                }
                string raw = declCol >= 0 && declCol < c.Length ? c[declCol].Trim() : "";
                if (decl == "" && !isProto && IsDeclaration(raw))
                    decl = raw;
                if (!isProto && raw != "" && (decl == "" || !IsDeclaration(decl)))
                {
                    say($"header_gaps.tsv: {id}: {name}: decl is not one C declaration, moved to the note: {raw}");
                    decl = "";
                }
                string key = name;
                if (!isProto && decl != "" && Regex.Match(decl, @"^extern\b.*?(\w+)\s*(\[[^\]]*\]\s*)*;$") is { Success: true } dm && dm.Groups[1].Value != name)
                {
                    // the export applies a row by the name it declares and rejects one keyed by the function that needs it
                    name = dm.Groups[1].Value;
                    say($"header_gaps.tsv: {id}: {key}: declares {name}, recorded under {name}");
                }
                string note = string.Join("; ", c.Skip(1).Where((_, i) => i + 1 != declCol || decl == "").Select(x => x.Trim()).Where(x => x != ""));
                if (key != name)
                    note = $"from {key}: " + note;
                rows.Add(new() { ["name"] = name, ["decl"] = decl, ["batch"] = id, ["note"] = note });
            }
            added += Add(target, rows, say);
        }
        return added;
    }

    /// True when TEXT looks like one C declaration ending in `;` (array, pointer, function pointer, prototype,
    /// bitfield, qualifiers), not prose.
    static bool IsDeclaration(string text)
    {
        if (!text.EndsWith(';') || text.Contains('\n') || text.AsSpan().ContainsAny("`\"") || text.Contains("->"))
            return false;
        if (!text.Contains('{') && text.Count(ch => ch == ';') != 1)
            return false;
        string outside = Regex.Replace(Regex.Replace(text, @"\([^)]*\)", ""), @"\{[^}]*\}", "");
        if (Regex.IsMatch(outside, @"\b(is|are|the|but|should|because|which|not|has|have|with|need|needs|must|here|wrong|then|when|no|reads|as|in|and|or|to|for|from|at)\b") ||
            Regex.IsMatch(text, @":(?!\s*\d+\s*;$)") ||
            Regex.IsMatch(text, @"[.!?]\s+[A-Z]|\.;$"))
            return false;
        // a type word followed by a declarator: name, (*name), or *name, then ; [ , ( : = or {
        return Regex.IsMatch(text, @"^[\w \t*]*[\w\*\)]\s*(\(\s*\*+\s*\w+\s*\)|\w+)\s*([\[\(,:=;{]|$)") &&
               Regex.IsMatch(text, @"^\s*(?:(?:const|volatile|unsigned|signed|struct|union|enum|static|extern)\s+)*[A-Za-z_]\w*[\s*]");
    }

    /// Moves a prose decl in a row of WORK/header_gaps.tsv to its note.
    public static void CleanGaps(Config cfg, Action<string> say)
    {
        var all = Tsv.Read(cfg.HeaderGapsTsv);
        bool changed = false;
        foreach (var r in all.Where(r => r["decl"] != "" && !IsDeclaration(r["decl"])))
        {
            say($"header_gaps.tsv: {r["batch"]}: {r["name"]}: decl is not one C declaration, moved to the note: {r["decl"]}");
            r["note"] = r["note"] == "" ? r["decl"] : r["decl"] + "; " + r["note"];
            r["decl"] = "";
            changed = true;
        }
        if (changed)
            Tsv.Write(cfg.HeaderGapsTsv, Head, all);
    }

    /// TEXT plus its `;`, as written: a proto_fixes row may declare another name than its key. For header_gaps
    /// rows "" when TEXT does not mention NAME.
    static string GetDeclaration(string name, string text, bool isProto)
    {
        text = text.Trim().TrimEnd(';').Trim();
        if (text == "" || !Regex.IsMatch(name, @"^[A-Za-z_]\w*$"))
            return "";
        return isProto || Regex.IsMatch(text, $@"\b{Regex.Escape(name)}\b") ? text + ";" : "";
    }

    /// Appends ROWS to the TSV at PATH unless a row with the same name and declaration (or note) is there,
    /// or a blanked row of that name recorded the declaration as its "decl was".
    public static int Add(string path, List<Dictionary<string, string>> rows, Action<string> say)
    {
        var all = Tsv.Read(path);
        var have = all.Select(r => (r["name"], r["decl"] != "" ? r["decl"] : r["note"])).ToHashSet();
        int added = 0;
        foreach (var r in rows)
        {
            if (r["decl"] != "" && all.Any(o => o["name"] == r["name"] && o["decl"] == "" && o["note"].StartsWith("blanked:") && o["note"].Contains($"decl was `{r["decl"]}`")))
            {
                say($"{Path.GetFileName(path)}: {r["name"]}: {r["batch"]} row skipped, blanked in the global file: {r["decl"]}");
                continue;
            }
            if (!have.Add((r["name"], r["decl"] != "" ? r["decl"] : r["note"])))
                continue;
            var other = all.FirstOrDefault(o => o["name"] == r["name"] && o["decl"] != "" && r["decl"] != "" && o["decl"] != r["decl"]);
            if (other is not null)
                say($"{Path.GetFileName(path)}: {r["name"]}: {r["batch"]} has `{r["decl"]}`, {other["batch"]} had `{other["decl"]}` (the later row wins)");
            all.Add(r);
            added++;
        }
        if (added > 0)
            Tsv.Write(path, Head, all);
        return added;
    }
}

static class Drafts
{
    static readonly Regex Result = new(@": (match), (\d+) words|: (\d+) of (\d+) words differ");

    // checks per function and tier before batch test refuses
    static readonly Dictionary<string, int> Budget = new() { ["haiku"] = 4, ["sonnet"] = 6, ["opus"] = 8 };

    /// DIR/.tier: the tier of the run and when it started (unix seconds); null when no run set one.
    public static (string Tier, long Start)? ReadTier(string dir)
    {
        string path = Path.Combine(dir, ".tier");
        var f = File.Exists(path) ? File.ReadAllText(path).Trim().Split('\t') : [];
        return f.Length == 2 && long.TryParse(f[1], out var start) ? (f[0], start) : null;
    }

    static void SetTier(string dir, string tier)
    {
        if (ReadTier(dir)?.Tier != tier)
            File.WriteAllText(Path.Combine(dir, ".tier"), $"{tier}\t{DateTimeOffset.UtcNow.ToUnixTimeSeconds()}\n");
    }

    /// batch test DIR [--tier T] NAME... [options]: checks each NAME; returns the largest exit code.
    public static int TestAll(Config cfg, string dirArg, string[] args)
    {
        string dir = cfg.GetBatchDir(dirArg);
        var names = new List<string>();
        int i = 0;
        for (; i < args.Length && (args[i] == "--tier" || !args[i].StartsWith('-')); i++)
            if (args[i] == "--tier" && i + 1 < args.Length)
                SetTier(dir, args[++i]);
            else
                names.Add(args[i]);
        var extra = args[i..];
        var tier = ReadTier(dir);
        int worst = 0;
        foreach (var name in names)
        {
            if (tier is var (t, start) && Budget.TryGetValue(t, out int budget))
            {
                int used = File.Exists(Path.Combine(dir, "log.tsv"))
                    ? File.ReadLines(Path.Combine(dir, "log.tsv")).Select(l => l.Split('\t')).Count(c => c.Length > 1 && c[1] == name && long.Parse(c[0]) >= start)
                    : 0;
                if (used >= budget)
                {
                    Console.WriteLine($"{name}: budget spent ({used} of {budget}): batch rec D {name} {t} \"note\"");
                    worst = Math.Max(worst, 3);
                    continue;
                }
            }
            var (code, output) = Test(cfg, dir, name, extra);
            worst = Math.Max(worst, code);
            if (code == 0 && tier is var (rt, _) && !extra.Contains("--side"))
                Record(cfg, dir, name, rt, "match", (code, output));
        }
        return worst;
    }

    /// match check of DIR/NAME.c, printed and logged as one line; exit code 2 is a compile error.
    public static (int Code, string Output) Test(Config cfg, string dirArg, string name, string[] extra)
    {
        string dir = cfg.GetBatchDir(dirArg);
        var (unit, draft) = GetDraft(cfg, dir, name);
        var (code, output) = Proc.Run(cfg.MatchTool, new[] { "check", unit, name, "--draft", draft }.Concat(extra));
        Console.Write(output);
        string hash = Convert.ToHexString(SHA1.HashData(File.ReadAllBytes(draft)))[..8];
        var m = Result.Match(output);
        string result = code == 2 ? "error" : m.Success ? (m.Groups[1].Success ? "0" : m.Groups[3].Value) : "error";
        File.AppendAllText(Path.Combine(dir, "log.tsv"),
                           $"{DateTimeOffset.UtcNow.ToUnixTimeSeconds()}\t{name}\t{hash}\t{result}\n");
        return (code, output);
    }

    /// Checks the draft of every nonmatch or error row (after a header or tool change). Matches are recorded with
    /// tier `retest`; an error row that compiles now becomes `nonmatch N` with the note `retest`. Batches in
    /// --skip, or with a results.tsv changed in the last 5 minutes, are left alone.
    public static int Retest(Config cfg, string arg, string[] opts)
    {
        var skip = new HashSet<string>();
        for (int i = 0; i + 1 < opts.Length; i++)
            if (opts[i] == "--skip")
                skip.UnionWith(opts[i + 1].Split(',', StringSplitOptions.RemoveEmptyEntries));
        var dirs = arg == "--all"
            ? Directory.GetDirectories(Path.Combine(cfg.Work, "batches")).Order().ToList()
            : [cfg.GetBatchDir(arg)];
        dirs = dirs.Where(dir =>
        {
            string results = Path.Combine(dir, "results.tsv");
            string id = Path.GetFileName(dir);
            if (skip.Contains(id))
                Console.WriteLine($"{id}: skipped (--skip)");
            else if (File.Exists(results) && DateTime.UtcNow - File.GetLastWriteTimeUtc(results) < TimeSpan.FromMinutes(5))
                Console.WriteLine($"{id}: skipped, results.tsv changed in the last 5 minutes");
            else
                return true;
            return false;
        }).ToList();
        int tried = 0, matched = 0, compiled = 0;
        foreach (var dir in dirs)
            foreach (var r in Tsv.Read(Path.Combine(dir, "results.tsv")))
            {
                if (!(r["result"].StartsWith("nonmatch") || r["result"] == "error") || r.GetValueOrDefault("landed", "") != "" ||
                    !File.Exists(Path.Combine(dir, r["name"] + ".c")))
                    continue;
                tried++;
                var (unit, draft) = ($"{cfg.Game}/{r["unit"]}", Path.Combine(dir, r["name"] + ".c"));
                var (code, output) = Proc.Run(cfg.MatchTool, ["check", unit, r["name"], "--draft", draft, "-n", "0"]);
                if (code == 2 || Result.Match(output) is not { Success: true } m)
                    continue;
                if (m.Groups[1].Success)
                {
                    Console.Write($"{Path.GetFileName(dir)}\t");
                    Record(cfg, dir, r["name"], "retest", $"match on retest (was {r["result"]}): {r["note"]}", (code, output));
                    matched++;
                }
                else if (r["result"] == "error")
                {
                    Console.Write($"{Path.GetFileName(dir)}\t");
                    Record(cfg, dir, r["name"], "retest", "retest", (code, output), keepTier: true);
                    compiled++;
                }
            }
        Console.WriteLine($"{matched} of {tried} rows match now, {compiled} error rows compile now");
        foreach (var dir in dirs)
            if (Precheck.Run(cfg, dir, true) is var (b, u) && b + u > 0)
                Console.WriteLine($"{Path.GetFileName(dir)}: {u} rows unblocked, {b} still blocked by a header gap");
        return 0;
    }

    static (string Unit, string Draft) GetDraft(Config cfg, string dir, string name)
    {
        var row = Tsv.Read(Path.Combine(dir, "results.tsv")).FirstOrDefault(r => r["name"] == name)
                  ?? throw new KeyNotFoundException($"{name} is not in {dir}/results.tsv");
        string draft = Path.Combine(dir, name + ".c");
        if (!File.Exists(draft))
            throw new FileNotFoundException($"no draft {draft}");
        return ($"{cfg.Game}/{row["unit"]}", draft);
    }

    /// Writes NAME's row from CHECK (a check of NAME.c just made) or a new logged check: result (error when the
    /// draft does not compile), tier, rewrites and checks since the last record, minutes. UNCHECKED (`skip` for a row
    /// left to a later tier, `error` for a header gap) is recorded as the result without a draft or check.
    public static int Record(Config cfg, string dirArg, string name, string tier, string note, (int Code, string Output)? check = null,
                             string? unchecked_ = null, bool keepTier = false)
    {
        string dir = cfg.GetBatchDir(dirArg);
        if (!keepTier && Budget.ContainsKey(tier))
            SetTier(dir, tier);
        string results = Path.Combine(dir, "results.tsv");
        var rows = Tsv.Read(results);
        var row = rows.FirstOrDefault(r => r["name"] == name) ?? throw new KeyNotFoundException($"{name} is not in {results}");
        string draft = Path.Combine(dir, name + ".c");
        if (unchecked_ is null && !File.Exists(draft))
            throw new FileNotFoundException($"no draft {draft}; a row left undrafted: batch rec D {name} {tier} skip|error \"note\"");
        int code = 0;
        string result = unchecked_ ?? "";
        if (unchecked_ is null)
        {
            (code, var output) = check ?? Test(cfg, dir, name, ["-n", "0"]);
            var m = Result.Match(output);
            result = code == 2 || !m.Success ? "error" : m.Groups[1].Success ? "match" : $"nonmatch {m.Groups[3].Value}";
        }

        // Log lines of NAME since its previous record: checks, distinct drafts, minutes from the first.
        string historyPath = Path.Combine(dir, "history.tsv");
        long since = File.Exists(historyPath)
            ? File.ReadLines(historyPath).Select(l => l.Split('\t')).Where(c => c[1] == name).Select(c => long.Parse(c[0])).DefaultIfEmpty(0).Max()
            : 0;
        var log = File.Exists(Path.Combine(dir, "log.tsv"))
            ? File.ReadLines(Path.Combine(dir, "log.tsv")).Select(l => l.Split('\t')).Where(c => c[1] == name && long.Parse(c[0]) > since).ToList()
            : new List<string[]>();
        long now = DateTimeOffset.UtcNow.ToUnixTimeSeconds();
        int checks = log.Count, attempts = log.Select(c => c[2]).Distinct().Count();
        double minutes = log.Count == 0 ? 0 : (now - long.Parse(log[0][0])) / 60.0;
        row["result"] = result;
        row["tier"] = keepTier ? row["tier"] : row["tier"] == "" ? tier : $"{row["tier"]},{tier}";
        row["attempts"] = (int.Parse(row["attempts"]) + attempts).ToString();
        row["checks"] = (int.Parse(row["checks"]) + checks).ToString();
        row["minutes"] = (double.Parse(row["minutes"], CultureInfo.InvariantCulture) + minutes).ToString("0.0", CultureInfo.InvariantCulture);
        if (note != "")
            row["note"] = note.Replace('\t', ' ').Replace('\n', ' ');
        Tsv.Write(results, File.ReadLines(results).First().Split('\t'), rows);
        File.AppendAllText(historyPath, $"{now}\t{name}\t{tier}\t{result}\t{attempts}\t{checks}\t{row["note"]}\n");
        Directory.CreateDirectory(Path.Combine(dir, "drafts"));
        if (unchecked_ is null)
            File.Copy(draft, Path.Combine(dir, "drafts", $"{name}.{tier}.c"), true);
        Console.WriteLine($"{name}\t{result}\t{tier}\trewrites {attempts}\tchecks {checks}{(code == 2 ? "\tdoes not compile" : "")}");
        return 0;
    }
}

static class Lander
{
    static readonly Regex Differ = new(@"(\d+) of (\d+) words differ");
    // a top-level prototype or extern in a unit: the headers declare those
    static readonly Regex LocalDecl = new(@"^(extern\b.*|(?!INCLUDE_|typedef\b|return\b)[A-Za-z_][\w \t*]*\b\w+\s*\([^;{}=]*\)\s*;)\s*$", RegexOptions.Multiline);
    static readonly Regex ConflictName = new(@"^(?:conflicting types for|previous declaration of) '(\w+)'");
    static readonly Regex StubLine = new(@"^(#include ""(include_asm|common)\.h""|INCLUDE_(ASM|DATA)\(\w+\);|)$");

    public static int Run(Config cfg, string id, string[] args)
    {
        string dir = cfg.GetBatchDir(id);
        string landDir = Path.Combine(dir, "land");
        bool revert = args.Contains("--revert");
        var results = Tsv.Read(Path.Combine(dir, "results.tsv"));
        var rows = results.Where(r => r["result"] == "match" || r["result"].StartsWith("nonmatch"))
                          .Where(r => File.Exists(Path.Combine(dir, r["name"] + ".c"))).ToList();
        var units = rows.Select(r => r["unit"]).Distinct().Order().ToList();
        var timer = Stopwatch.StartNew();
        var report = new StringBuilder();
        void Say(string line)
        {
            Console.WriteLine(line);
            lock (report)
                report.Append(line + "\n");
        }
        var shown = new HashSet<CompileError>();
        void SayErrors(IEnumerable<CompileError> errors)
        {
            var list = errors.Where(shown.Add).ToList();
            foreach (var e in list.Take(12))
                Say($"  {e.Line}");
            if (list.Count > 12)
                Say($"  ... {list.Count - 12} more");
        }
        var allUnits = results.Select(r => r["unit"]).Distinct().ToList();
        var original = results.ToDictionary(r => r, r => new Dictionary<string, string>(r));
        // On a DECIDE not tied to one unit the units go back to the base and the base is dropped: src is as before the
        // land, and a rerun saves a fresh base that keeps src edits made in between (renames).
        int Fail()
        {
            foreach (var unit in allUnits)
            {
                File.Copy(GetBase(landDir, unit), GetSource(cfg, unit), true);
                File.SetLastWriteTimeUtc(GetSource(cfg, unit), DateTime.UtcNow);
            }
            Directory.Delete(Path.Combine(landDir, "base"), true);
            Say($"restored {allUnits.Count} units from {landDir}/base; src is as before the land");
            return Finish(dir, landDir, report, 1);
        }
        // A DECIDE in one unit puts that unit back to the base and its rows back to what results.tsv has.
        var restored = new HashSet<string>();
        void RestoreUnit(string unit)
        {
            if (!restored.Add(unit))
                return;
            File.Copy(GetBase(landDir, unit), GetSource(cfg, unit), true);
            File.SetLastWriteTimeUtc(GetSource(cfg, unit), DateTime.UtcNow);
            units.Remove(unit);
            foreach (var r in results.Where(r => r["unit"] == unit))
            {
                r.Clear();
                foreach (var (k, v) in original[r])
                    r[k] = v;
                rows.Remove(r);
            }
            Say($"{unit}: restored from {landDir}/base");
        }
        // An error row whose function is C in src goes back to INCLUDE_ASM.
        var putBack = new List<Dictionary<string, string>>();
        bool TryPutBack(Dictionary<string, string> r)
        {
            var (code, output) = Proc.Run(cfg.MatchTool, ["splice", $"{cfg.Game}/{r["unit"]}", r["name"], Path.Combine(dir, r["name"] + ".c"), "--asm"]);
            if (code != 0)
                Say($"DECIDE splice {r["name"]}: {output.Trim()}");
            return code == 0;
        }

        // Base: each unit's source as this run finds it, so src edits since an earlier run (renames, header fixes)
        // stay. A successful land moves it to base.landed, which --revert restores; splice replaces this batch's
        // functions in place.
        string baseDir = Path.Combine(landDir, "base"), baseLanded = Path.Combine(landDir, "base.landed");
        if (revert)
        {
            if (!Directory.Exists(baseDir) && Directory.Exists(baseLanded))
                Directory.Move(baseLanded, baseDir);
            if (!Directory.Exists(baseDir))
                throw new DirectoryNotFoundException($"no {baseLanded} to revert to");
            foreach (var unit in allUnits.Where(u => File.Exists(GetBase(landDir, u))))
            {
                File.Copy(GetBase(landDir, unit), GetSource(cfg, unit), true);
                File.SetLastWriteTimeUtc(GetSource(cfg, unit), DateTime.UtcNow);    // the copy keeps the base's time
            }
        }
        else
        {
            if (Directory.Exists(baseDir))
                Directory.Delete(baseDir, true);
            foreach (var unit in allUnits)
            {
                Directory.CreateDirectory(Path.GetDirectoryName(GetBase(landDir, unit))!);
                File.Copy(GetSource(cfg, unit), GetBase(landDir, unit));
            }
        }
        if (revert)
        {
            Directory.Delete(Path.Combine(landDir, "base"), true);    // the units are the base now; a later land saves a fresh one
            Say($"reverted {allUnits.Count} units to {landDir}/base");
            return RunNinja(cfg, Say) ? 0 : 1;
        }
        // A row whose function is already plain C in src keeps it (src may have been edited since the draft); a
        // match replaces a NON_MATCHING body. A nonmatch or error row that is C in src is demoted.
        var kept = new HashSet<Dictionary<string, string>>();
        var forced = new HashSet<Dictionary<string, string>>();
        foreach (var r in results.Where(r => r["result"] == "error" || r["result"].StartsWith("nonmatch") || r["result"] == "match"))
        {
            if (restored.Contains(r["unit"]) || GetSlot(File.ReadAllText(GetSource(cfg, r["unit"])), r["name"]) != "c")
                continue;
            if (r["result"] == "match" && rows.Contains(r))
            {
                kept.Add(r);
                Say($"{r["name"]}: src already has a C definition; kept");
            }
            else if (r["result"].StartsWith("nonmatch") && rows.Contains(r))
                forced.Add(r);
            else if (r["result"] == "error" && File.Exists(Path.Combine(dir, r["name"] + ".c")))
            {
                if (!TryPutBack(r))
                {
                    RestoreUnit(r["unit"]);
                    continue;
                }
                putBack.Add(r);
                r.Remove("landed");
                Say($"{r["name"]}: recorded {r["result"]}; C in src put back to INCLUDE_ASM");
            }
        }
        if (rows.Count == 0 && restored.Count == 0 && !results.Any(r => r["result"] == "error"))
        {
            Say("nothing to land");
            return 0;
        }
        bool TrySpliceRow(Dictionary<string, string> r, string? nonmatching, Action<string> say) =>
            kept.Contains(r) || TrySplice(cfg, dir, r, nonmatching, say);
        // The unit from the base with its put back error rows and its rows spliced as plain C; restored on a DECIDE.
        void ResetUnit(string unit)
        {
            File.Copy(GetBase(landDir, unit), GetSource(cfg, unit), true);
            if (!putBack.Where(r => r["unit"] == unit).All(TryPutBack) ||
                !rows.Where(r => r["unit"] == unit).All(r => TrySpliceRow(r, null, Say)))
                RestoreUnit(unit);
        }

        // Prototypes: the batch's fixes, and each definition whose types differ from its header line.
        Feedback.CleanGaps(cfg, Say);
        Feedback.Collect(cfg, dir, Say);
        var fixes = new List<Dictionary<string, string>>();
        foreach (var r in rows.Where(r => !kept.Contains(r)))
        {
            var (code, output) = Proc.Run(cfg.MatchTool, ["proto", $"{cfg.Game}/{r["unit"]}", r["name"], Path.Combine(dir, r["name"] + ".c")]);
            var f = output.TrimEnd('\n').Split('\t');
            if (code == 1 && f.Length == 4)
                fixes.Add(new() { ["name"] = r["name"], ["decl"] = f[3], ["batch"] = id, ["note"] = $"definition (header had `{f[2]}`)" });
        }
        // A definition never replaces another batch's row from caller or asm evidence: that row decides the type.
        var proven = Tsv.Read(cfg.ProtoFixesTsv).Where(p => p["batch"] != id && p["decl"] != "" && !p["note"].StartsWith("definition"))
                        .GroupBy(p => p["name"]).ToDictionary(g => g.Key, g => g.Last());
        foreach (var f in fixes.ToList())
            if (proven.TryGetValue(f["name"], out var p) && p["decl"] != f["decl"])
            {
                Say($"DECIDE {f["name"]}: the draft defines `{f["decl"]}`, {p["batch"]} proved `{p["decl"]}` ({p["note"]}); fix the draft");
                RestoreUnit(results.First(r => r["name"] == f["name"])["unit"]);
            }
        fixes.RemoveAll(f => !rows.Any(r => r["name"] == f["name"]));
        if (Feedback.Add(cfg.ProtoFixesTsv, fixes, Say) > 0)
            Say($"{fixes.Count} definitions differ from their header line; added to {cfg.ProtoFixesTsv}");
        // The IS writer exports the headers (export_headers.sh); an export here reads the IDB, maybe mid-edit.
        bool export = Headers.IsStale(cfg) && args.Contains("--export");
        if (Headers.IsStale(cfg) && !export)
            Say("header fixes changed since the last export; not exported (the IS writer exports them, or --export)");
        // With new headers every unit holding C is measured, else the batch's units.
        var measured = export ? units.Union(GetCUnits(cfg)).Distinct().Order().ToList() : units;
        var before = Measure(cfg, measured, u => units.Contains(u) ? GetBase(landDir, u) : GetSource(cfg, u), false);
        if (export && !Headers.Export(cfg, Say))
        {
            Say("DECIDE header export failed");
            return Fail();
        }

        // Splice every draft as plain C, measure in the unit, then wrap the ones that differ.
        foreach (var r in rows.ToList())
            if (!restored.Contains(r["unit"]) && !TrySpliceRow(r, null, Say))
                RestoreUnit(r["unit"]);
        var plainBuild = Compile(cfg, units, u => GetSource(cfg, u), false);
        // A draft with errors of its own stays as in the base and is recorded error: one whose prototype differs from
        // the header until the header matches (the proto_fixes row is pending). The unit is compiled again without it.
        while (true)
        {
            bool IsConflict(Dictionary<string, string> r) =>
                plainBuild[r["unit"]].Errors.Any(e => ConflictName.Match(e.Message) is { Success: true } m && m.Groups[1].Value == r["name"]);
            var bad = rows.Where(r => IsConflict(r) || plainBuild[r["unit"]].Errors.Any(e => e.Func == r["name"])).ToList();
            if (bad.Count == 0)
                break;
            foreach (var r in bad)
            {
                if (IsConflict(r))
                {
                    Say($"{r["name"]}: prototype differs from header; proto_fixes pending; left as INCLUDE_ASM");
                    r["note"] = "prototype differs from header; proto_fixes pending";
                }
                else
                {
                    var errors = plainBuild[r["unit"]].Errors.Where(e => e.Func == r["name"]).ToList();
                    Say($"{r["name"]}: does not compile in {r["unit"]}; recorded error, left as in the base");
                    SayErrors(errors);
                    r["note"] = $"land: {errors[0].Message}";
                }
                r["result"] = "error";
                r.Remove("landed");
                rows.Remove(r);
            }
            var redo = bad.Select(r => r["unit"]).Distinct().ToList();
            foreach (var u in redo)
                ResetUnit(u);
            redo.RemoveAll(restored.Contains);
            foreach (var (u, b) in Compile(cfg, redo, u => GetSource(cfg, u), false))
                plainBuild[u] = b;
        }
        var plain = plainBuild.ToDictionary(kv => kv.Key, kv => kv.Value.Funcs);
        bool decide = false;
        // Rows recorded as not matching are wrapped first: a differing draft can spoil a neighbor (a HI16 that
        // pairs with the neighbor's LO16), so the rest are measured again without them.
        var unmatched = rows.Where(r => r["result"] != "match" && plain[r["unit"]].TryGetValue(r["name"], out var m) && m.Differ > 0).ToList();
        // a nonmatch row whose C now matches in the unit (a header fix) stays C
        foreach (var r in forced.Where(r => !unmatched.Contains(r)))
            Say($"{r["name"]}: recorded {r["result"]} but matches in the unit; kept C");
        foreach (var r in unmatched)
        {
            if (restored.Contains(r["unit"]))
                continue;
            var m = plain[r["unit"]][r["name"]];
            string note = r["note"] != "" ? $": {r["note"]}" : "";
            if (!TrySpliceRow(r, $"{m.Differ} of {m.Words} words differ{note}", Say))
                RestoreUnit(r["unit"]);
            else
                r["landed"] = $"nm {m.Differ}";
        }
        if (unmatched.Count > 0)
        {
            var again = Measure(cfg, unmatched.Select(r => r["unit"]).Distinct().Where(units.Contains).ToList(), u => GetSource(cfg, u), false);
            foreach (var (u, funcs) in again)
                plain[u] = funcs;
        }
        foreach (var r in rows.Except(unmatched).ToList())
        {
            if (restored.Contains(r["unit"]))
                continue;
            if (!plain[r["unit"]].TryGetValue(r["name"], out var m))
            {
                // a function without errors of its own in a unit that fails is left to the unit's DECIDE
                var unit = plainBuild[r["unit"]];
                if (unit.Failed && !unit.Errors.Any(e => e.Func == r["name"]))
                    continue;
                Say($"DECIDE {r["name"]}: {(unit.Failed ? "does not compile" : "missing")} in {r["unit"]}");
                SayErrors(unit.Errors.Where(e => e.Func == r["name"]));
                RestoreUnit(r["unit"]);
                continue;
            }
            if (m.Differ == 0 || kept.Contains(r))
            {
                r["landed"] = "c";
                continue;
            }
            string note = r["note"] != "" ? $": {r["note"]}" : "";
            if (!TrySpliceRow(r, $"{m.Differ} of {m.Words} words differ{note}", Say))
            {
                RestoreUnit(r["unit"]);
                continue;
            }
            r["landed"] = $"nm {m.Differ}";
            if (r["result"] == "match")
                Say($"{r["name"]}: recorded match but {m.Differ} of {m.Words} words differ in the unit; wrapped NON_MATCHING");
        }
        // No local prototypes or externs: the headers declare every function and global.
        foreach (var u in units.ToList())
        {
            var had = LocalDecl.Matches(File.ReadAllText(GetBase(landDir, u))).Select(m => m.Value.Trim()).ToHashSet();
            var local = LocalDecl.Matches(File.ReadAllText(GetSource(cfg, u))).Select(m => m.Value.Trim()).Where(d => !had.Contains(d)).ToList();
            foreach (var d in local)
                Say($"DECIDE {u}: local declaration `{d}`; declare it in the headers (D/proto_fixes.tsv, D/header_gaps.tsv)");
            if (local.Count > 0)
                RestoreUnit(u);
        }
        // Regression: no function outside the batch may get worse; NON_MATCHING bodies must compile. A DECIDE in a
        // batch unit restores that unit; in another unit (new headers) it restores the batch.
        var batchNames = rows.Select(r => r["name"]).ToHashSet();
        var after = Compile(cfg, measured, u => GetSource(cfg, u), false);
        var nonmatching = Compile(cfg, units, u => GetSource(cfg, u), true);
        foreach (var u in measured.ToList())
        {
            bool unitDecide = false;
            void Decide()
            {
                if (units.Contains(u))
                    RestoreUnit(u);
                else
                    decide = true;
            }
            if (after[u].Failed)
            {
                var errors = after[u].Errors.Where(e => !shown.Contains(e)).ToList();
                Say($"DECIDE {u}: does not compile{(errors.Count > 0 ? "" : " (errors above)")}");
                SayErrors(errors);
                Decide();
                continue;
            }
            // A NON_MATCHING body that failed before the batch too (a header changed under it) does not block.
            if (units.Contains(u) && nonmatching[u].Failed)
            {
                var had = MeasureUnit(cfg, u, GetBase(landDir, u), true).Errors;
                var caused = nonmatching[u].Errors.Where(e => batchNames.Contains(e.Func) ||
                                                              !had.Any(h => h.Func == e.Func && h.Message == e.Message)).ToList();
                foreach (var e in nonmatching[u].Errors.Except(caused))
                    Say($"{u} {(e.Func != "" ? e.Func : "(top level)")}: NON_MATCHING error from before the batch: {e.Message}");
                if (caused.Count > 0)
                {
                    Say($"DECIDE {u}: does not compile with -DNON_MATCHING");
                    SayErrors(caused);
                    unitDecide = true;
                }
            }
            foreach (var (name, b) in before[u])
            {
                var a = after[u].Funcs.GetValueOrDefault(name, (Words: b.Words, Differ: b.Words));
                if (a.Differ > b.Differ)
                {
                    Say($"DECIDE {u} {name}: {b.Differ} -> {a.Differ} differing words{(batchNames.Contains(name) ? " (batch)" : "")}");
                    unitDecide = true;
                }
                else if (a.Differ < b.Differ && !batchNames.Contains(name))
                    Say($"{u} {name}: {b.Differ} -> {a.Differ} differing words");
            }
            if (unitDecide)
                Decide();
        }
        bool built = !decide && RunNinja(cfg, Say);
        int c = rows.Count(r => r.GetValueOrDefault("landed") == "c"), nm = rows.Count(r => r.GetValueOrDefault("landed", "").StartsWith("nm"));
        Say($"{id}: {c} C, {nm} NON_MATCHING, {results.Count - rows.Count} left asm; {units.Count} units, {restored.Count} restored" +
            $"{(export ? $", new headers, {measured.Count} units measured" : "")}; " +
            $"{(built ? "build and checks pass" : "not built")}; {timer.Elapsed.TotalSeconds:0.0} s");
        if (built)
        {
            var head = Scaffold.ResultsHead.Append("landed").ToArray();
            Tsv.Write(Path.Combine(dir, "results.tsv"), head, results);
            string log = Path.Combine(cfg.Work, "landed.tsv");
            string[] logHead = ["date", "batch", "name", "unit", "words", "landed", "tier"];
            var logRows = Tsv.Read(log).Where(r => r["batch"] != id).ToList();
            logRows.AddRange(rows.Select(r => new Dictionary<string, string>(r)
            {
                ["date"] = $"{DateTime.UtcNow:yyyy-MM-dd}", ["batch"] = id,
            }));
            Tsv.Write(log, logHead, logRows);
        }
        if (built)
        {
            if (Directory.Exists(baseLanded))
                Directory.Delete(baseLanded, true);
            Directory.Move(Path.Combine(landDir, "base"), baseLanded);
        }
        return built ? Finish(dir, landDir, report, 0) : Fail();
    }

    static int Finish(string dir, string landDir, StringBuilder report, int code)
    {
        Directory.CreateDirectory(landDir);
        File.WriteAllText(Path.Combine(landDir, "report.txt"), report.ToString());
        return code;
    }

    /// Units whose source holds C (any line besides the includes and INCLUDE_ASM/INCLUDE_DATA).
    static List<string> GetCUnits(Config cfg)
    {
        string src = Path.Combine(cfg.Repo, "src", cfg.Game);
        return Directory.EnumerateFiles(src, "*.c", SearchOption.AllDirectories)
                        .Where(f => File.ReadLines(f).Any(l => !StubLine.IsMatch(l)))
                        .Select(f => Path.ChangeExtension(Path.GetRelativePath(src, f), null)).ToList();
    }

    static Dictionary<string, Dictionary<string, (int Words, int Differ)>> Measure(Config cfg, List<string> units, Func<string, string> src, bool nonmatching) =>
        Compile(cfg, units, src, nonmatching).ToDictionary(kv => kv.Key, kv => kv.Value.Funcs);

    public static Dictionary<string, UnitBuild> Compile(Config cfg, List<string> units, Func<string, string> src, bool nonmatching)
    {
        var result = new System.Collections.Concurrent.ConcurrentDictionary<string, UnitBuild>();
        Parallel.ForEach(units, new ParallelOptions { MaxDegreeOfParallelism = Environment.ProcessorCount },
                         u => result[u] = MeasureUnit(cfg, u, src(u), nonmatching));
        return new(result);
    }

    static bool TrySplice(Config cfg, string dir, Dictionary<string, string> r, string? nonmatching, Action<string> say)
    {
        try
        {
            Splice(cfg, dir, r, nonmatching);
            return true;
        }
        catch (ArgumentException e)
        {
            say($"DECIDE {e.Message}");
            return false;
        }
    }

    /// How the unit text holds FUNC: "asm" (INCLUDE_ASM), "nm" (NON_MATCHING block) or "c" (plain definition).
    static string GetSlot(string text, string func)
    {
        var lines = text.Split('\n');
        int i = Array.FindIndex(lines, l => l.Trim() == $"INCLUDE_ASM({func});");
        if (i < 0)
            return "c";
        return i > 0 && i + 1 < lines.Length && lines[i - 1].Trim() == "#else" && lines[i + 1].Trim() == "#endif" ? "nm" : "asm";
    }

    static string GetSource(Config cfg, string unit) => Path.Combine(cfg.Repo, "src", cfg.Game, unit + ".c");

    static string GetBase(string landDir, string unit) => Path.Combine(landDir, "base", unit + ".c");

    static void Splice(Config cfg, string dir, Dictionary<string, string> r, string? nonmatching)
    {
        var args = new List<string> { "splice", $"{cfg.Game}/{r["unit"]}", r["name"], Path.Combine(dir, r["name"] + ".c") };
        if (nonmatching is not null)
            args.AddRange(["--nonmatching", nonmatching]);
        var (code, output) = Proc.Run(cfg.MatchTool, args);
        if (code != 0)
            throw new ArgumentException($"splice {r["name"]}: {output.Trim()}");
    }

    /// (words, differing words) per function of the unit compiled from SRC; none and the compiler's errors when it
    /// does not compile.
    static UnitBuild MeasureUnit(Config cfg, string unit, string src, bool nonmatching)
    {
        var args = new List<string> { "unit", $"{cfg.Game}/{unit}", "--src", src };
        if (nonmatching)
            args.AddRange(["-D", "NON_MATCHING"]);
        var (code, output) = Proc.Run(cfg.MatchTool, args);
        var result = new UnitBuild();
        if (code != 0)
        {
            result.Errors = CompileErrors.Read(output, cfg.Repo);
            return result;
        }
        foreach (var line in output.Split('\n').Skip(1).Where(l => l != ""))
        {
            var c = line.Split('\t');
            result.Funcs[c[0]] = (int.Parse(c[1]), int.Parse(c[2]));
        }
        return result;
    }

    static bool RunNinja(Config cfg, Action<string> say)
    {
        var (code, output) = Proc.Run(Path.Combine(cfg.Repo, "tools/bin/ninja"), [], cfg.Repo);
        var lines = output.Split('\n').Where(l => l != "" && !l.Contains("no .eh_frame_hdr")).ToList();
        if (code != 0)
            foreach (var l in lines.TakeLast(20))
                say(l);
        say(code == 0 ? $"ninja: ok ({lines.Count(l => l.StartsWith('['))} steps)" : "DECIDE ninja failed");
        return code == 0;
    }
}

/// A unit compiled by `match unit`: (words, differing words) per function, or the compiler's errors.
class UnitBuild
{
    public Dictionary<string, (int Words, int Differ)> Funcs = new();
    public List<CompileError> Errors = new();
    public bool Failed => Funcs.Count == 0;
}

/// One compiler error: the function it is in ("" at top level), FILE:LINE, and the message.
record CompileError(string Func, string Where, string Message)
{
    public string Line => Where != "" ? $"{Where}: error: {Message}" : Message;
}

static class CompileErrors
{
    static readonly Regex InFunction = new(@": In function '(\w+)':$");
    static readonly Regex TopLevel = new(@": At top level:$");
    static readonly Regex Error = new(@"^(.+?):(\d+): error: (.*)$");
    static readonly Regex Declaration = new(@"^(conflicting types for|previous declaration of|redefinition of|previous definition of) '(\w+)'");

    /// The error lines of gcc OUTPUT with the function each is in; paths relative to REPO.
    public static List<CompileError> Read(string output, string repo)
    {
        var errors = new List<CompileError>();
        string func = "";
        foreach (var line in output.Split('\n'))
        {
            if (InFunction.Match(line) is { Success: true } f)
                func = f.Groups[1].Value;
            else if (TopLevel.IsMatch(line))
                func = "";
            else if (Error.Match(line) is { Success: true } e && !e.Groups[3].Value.StartsWith("(Each undeclared") &&
                     !e.Groups[3].Value.StartsWith("for each function it appears in"))
            {
                string path = e.Groups[1].Value.StartsWith(repo + "/") ? e.Groups[1].Value[(repo.Length + 1)..] : e.Groups[1].Value;
                // a declaration error outside a function belongs to the function it names
                string owner = func == "" && Declaration.Match(e.Groups[3].Value) is { Success: true } d ? d.Groups[2].Value : func;
                errors.Add(new(owner, $"{path}:{e.Groups[2].Value}", e.Groups[3].Value));
            }
        }
        if (errors.Count == 0 && output.Trim() != "")
            errors.Add(new("", "", output.Trim().Split('\n')[0]));
        return errors;
    }
}

static class NonMatchingCheck
{
    /// batch check-nonmatching [--out FILE]: compiles each unit holding a NON_MATCHING body with -DNON_MATCHING and
    /// lists the errors by unit and function (FILE: TSV unit, func, where, error); exit 1 when a unit fails.
    public static int Run(Config cfg, string[] args)
    {
        string? output = null;
        for (int i = 0; i < args.Length; i++)
            output = args[i] == "--out" && i + 1 < args.Length ? Path.GetFullPath(args[++i]) : throw new ArgumentException($"unknown option {args[i]}");
        string src = Path.Combine(cfg.Repo, "src", cfg.Game);
        var units = Directory.EnumerateFiles(src, "*.c", SearchOption.AllDirectories)
                             .Where(f => File.ReadAllText(f).Contains("#ifdef NON_MATCHING"))
                             .Select(f => Path.ChangeExtension(Path.GetRelativePath(src, f), null)).Order().ToList();
        var builds = Lander.Compile(cfg, units, u => Path.Combine(src, u + ".c"), true);
        var rows = builds.Where(kv => kv.Value.Failed).OrderBy(kv => kv.Key)
                         .SelectMany(kv => kv.Value.Errors.Select(e => new Dictionary<string, string>
                         {
                             ["unit"] = kv.Key, ["func"] = e.Func != "" ? e.Func : "-", ["where"] = e.Where, ["error"] = e.Message,
                         })).ToList();
        foreach (var r in rows)
            Console.WriteLine($"{r["unit"]}\t{r["func"]}\t{r["where"]}: {r["error"]}");
        int failed = builds.Count(kv => kv.Value.Failed);
        Console.WriteLine($"{units.Count} units with NON_MATCHING bodies; {failed} do not compile with -DNON_MATCHING " +
                          $"({rows.Count} errors in {rows.Select(r => (r["unit"], r["func"])).Distinct().Count()} functions)");
        if (output is not null)
            Tsv.Write(output, ["unit", "func", "where", "error"], rows);
        return failed > 0 ? 1 : 0;
    }
}

/// A C function definition split into its parts, for rewriting a template.
class CFunc
{
    public string Before = "", Return = "", Name = "", After = "", Body = "";
    public List<(string Type, string Name)> Params = new();
    public bool Void;   // (void)

    static readonly HashSet<string> TypeWords = ["const", "volatile", "struct", "union", "enum", "signed", "unsigned", "char", "short",
                                                 "int", "long", "float", "double", "void", "register"];

    /// The definition of NAME in TEXT (head "RET NAME(PARAMS)", then the body from '{'), or null.
    public static CFunc? Parse(string text, string name)
    {
        foreach (Match m in Regex.Matches(text, $@"(?m)^([^\n;{{}}#]*?)\b{Regex.Escape(name)}\s*\("))
        {
            int open = m.Index + m.Length - 1, close = FindClose(text, open);
            if (close < 0)
                continue;
            int brace = close + 1;
            while (brace < text.Length && char.IsWhiteSpace(text[brace]))
                brace++;
            if (brace >= text.Length || text[brace] != '{')
                continue;
            var f = new CFunc { Before = text[..m.Index], Return = m.Groups[1].Value.Trim(), Name = name, Body = text[brace..] };
            var ps = SplitParams(text[(open + 1)..close]);
            f.Void = ps.Count == 1 && ps[0].Trim() == "void" || ps.Count == 0;
            if (!f.Void)
                for (int i = 0; i < ps.Count; i++)
                    f.Params.Add(SplitParam(ps[i], i));
            return f;
        }
        return null;
    }

    /// A header prototype "RET NAME(PARAMS);" with parameter names a1.. where it has none.
    public static CFunc? ParseDecl(string decl, string name)
    {
        decl = decl.Trim().TrimEnd(';');
        var m = Regex.Match(decl, $@"^(.*?)\b{Regex.Escape(name)}\s*\(");
        if (!m.Success)
            return null;
        int open = m.Index + m.Length - 1, close = FindClose(decl, open);
        if (close != decl.Length - 1)
            return null;    // a function returning a function pointer
        var f = new CFunc { Return = m.Groups[1].Value.Trim(), Name = name };
        var ps = SplitParams(decl[(open + 1)..close]);
        f.Void = ps.Count == 1 && ps[0].Trim() == "void" || ps.Count == 0;
        if (!f.Void)
            for (int i = 0; i < ps.Count; i++)
                f.Params.Add(SplitParam(ps[i], i));
        return f;
    }

    static int FindClose(string s, int open)
    {
        int depth = 0;
        for (int i = open; i < s.Length; i++)
            if (s[i] == '(') depth++;
            else if (s[i] == ')' && --depth == 0) return i;
        return -1;
    }

    static List<string> SplitParams(string s)
    {
        var list = new List<string>();
        int depth = 0, start = 0;
        for (int i = 0; i < s.Length; i++)
        {
            if (s[i] == '(') depth++;
            else if (s[i] == ')') depth--;
            else if (s[i] == ',' && depth == 0)
            {
                list.Add(s[start..i]);
                start = i + 1;
            }
        }
        if (s.Trim() != "")
            list.Add(s[start..]);
        return list;
    }

    /// (declaration with NAME where the name goes, name); a1, a2.. when the parameter has none.
    static (string Type, string Name) SplitParam(string p, int index)
    {
        p = Regex.Replace(p.Trim(), @"\s+", " ");
        var fp = Regex.Match(p, @"\(\s*\*\s*(\w*)\s*\)");
        if (fp.Success)
        {
            string n = fp.Groups[1].Value != "" ? fp.Groups[1].Value : $"a{index + 1}";
            return (p[..fp.Index] + "(*NAME)" + p[(fp.Index + fp.Length)..], n);
        }
        var arr = Regex.Match(p, @"(\[[^\]]*\])+$");
        string suffix = arr.Success ? arr.Value : "";
        string core = arr.Success ? p[..arr.Index].TrimEnd() : p;
        var words = Regex.Matches(core, @"[A-Za-z_]\w*").Select(m => m.Value).ToList();
        var last = Regex.Match(core, @"([A-Za-z_]\w*)$");
        bool named = last.Success && words.Count >= 2 && !TypeWords.Contains(last.Value) &&
                     words.Take(words.Count - 1).Any(w => !(w is "const" or "volatile" or "register"));
        if (named)
            return (core[..last.Index].TrimEnd() + " NAME" + suffix, last.Value);
        return (core + " NAME" + suffix, $"a{index + 1}");
    }

    public string FormatHead(string ret, string name, List<(string Type, string Name)> ps, bool isVoid)
    {
        string args = isVoid || ps.Count == 0 ? "void" : string.Join(", ", ps.Select(p => p.Type.Replace("NAME", p.Name).Replace("* ", "*").Replace(" *", " *")));
        return $"{ret}{(ret.EndsWith('*') ? "" : " ")}{name}({args})";
    }
}

/// Matches the asm members of exact clusters from a matched member's C: the template's function name, callees,
/// data symbols and constants become the member's (paired by position in the two asm files, which have the same
/// masked shape); the head takes the member's header prototype where it fits. Each variant is checked;
/// members that match go to new T batches with tier `template`, the others stay for the model ladder.
static class Propagator
{
    static readonly Regex Insn = new(@"^\s*/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/\s+(\S+)\s*(.*)$");
    static readonly Regex Token = new(@"%(?:hi|lo|gp_rel)\(([A-Za-z_]\w*)(?: \+ (0x[0-9A-Fa-f]+))?\)|(?<![\w$.%])(-?(?:0x[0-9A-Fa-f]+|\d+))\b|(?<![\w$.%])([A-Za-z_]\w*)");
    static readonly Regex CNumber = new(@"(?<![\w.])(0[xX][0-9A-Fa-f]+|\d+)(?![\w.])");

    public static int Run(Config cfg, string[] args)
    {
        int size = 200;
        bool all = false, land = false;
        var ids = new List<string>();
        var take = new HashSet<string>();
        for (int i = 0; i < args.Length; i++)
            switch (args[i])
            {
                case "--all": all = true; break;
                case "--land": land = true; break;
                case "--take": take.Add(args[++i]); break;
                case "--size": size = int.Parse(args[++i]); break;
                default: ids.Add(args[i]); break;
            }
        var timer = Stopwatch.StartNew();
        var clusters = Tsv.Read(cfg.ClustersTsv);
        var batches = Tsv.Read(cfg.BatchesTsv);
        var planned = ClaimFile.GetPlanned(cfg, batches);
        var dataUnits = Planner.ReadDataUnits(cfg);
        var templates = GetTemplates(cfg);
        var headers = Headers.Read(cfg);
        // `todo` rows of the --take batches (planned, no drafter on them) may propagate; their rows then point at the T batch
        var undrafted = take.SelectMany(b => Tsv.Read(Path.Combine(cfg.GetBatchDir(b), "results.tsv")))
                            .Where(r => r["result"] == "todo").Select(r => r["name"]).ToHashSet();
        var members = clusters.GroupBy(r => r["exact"]).ToDictionary(g => g.Key, g => g.ToList());
        if (all)
            ids = members.Where(kv => kv.Value.Count > 1 && kv.Value.Any(r => templates.ContainsKey(r["name"]))).Select(kv => kv.Key).Order().ToList();
        string AsmPath(Dictionary<string, string> r) => Path.Combine(cfg.Repo, "asm", cfg.Game, "nonmatchings", r["unit"], r["name"] + ".s");

        var matched = new System.Collections.Concurrent.ConcurrentBag<(string Cluster, Dictionary<string, string> Row, string Draft, string Template, int Checks)>();
        var failed = new System.Collections.Concurrent.ConcurrentBag<(string Cluster, string Name, string Why)>();
        int tried = 0;
        foreach (var id in ids)
        {
            if (!members.TryGetValue(id, out var rows))
                throw new KeyNotFoundException($"no cluster {id} in {cfg.ClustersTsv}");
            var temps = rows.Where(r => templates.ContainsKey(r["name"])).Take(4)
                            .Select(r => (Row: r, Text: File.ReadAllText(templates[r["name"]]), Tokens: ReadTokens(AsmPath(r)))).ToList();
            if (temps.Count == 0)
            {
                Console.WriteLine($"{id}: no matched member to use as template");
                continue;
            }
            // a hand-written template (tools/batch_templates/NAME.c) of a function still in asm lands with the rest
            string handDir = cfg.Templates;
            foreach (var r in rows.Where(r => r["state"] == "asm" && !planned.Contains(r["name"]) &&
                                              templates.TryGetValue(r["name"], out var tp) && tp.StartsWith(handDir)))
                if (Proc.Run(cfg.MatchTool, ["check", $"{cfg.Game}/{r["unit"]}", r["name"], "--draft", templates[r["name"]], "-n", "1"]).Code == 0)
                    matched.Add((id, r, File.ReadAllText(templates[r["name"]]), r["name"], 1));
            var todo = rows.Where(r => r["state"] == "asm" && (!planned.Contains(r["name"]) || undrafted.Contains(r["name"])) &&
                                       !templates.ContainsKey(r["name"]) &&
                                       !r["unit"].StartsWith("lib/") && r["shared_label"] == "0" &&
                                       (r["jtbl"] == "0" || dataUnits.Contains(r["unit"]))).ToList();
            tried += todo.Count;
            string work = Path.Combine(cfg.Work, "propagate", id);
            Directory.CreateDirectory(work);
            Parallel.ForEach(todo, new ParallelOptions { MaxDegreeOfParallelism = Environment.ProcessorCount }, r =>
            {
                var tokens = ReadTokens(AsmPath(r));
                string why = "";
                int checks = 0;
                foreach (var t in temps)
                {
                    foreach (var draft in GetVariants(t.Row["name"], t.Text, t.Tokens, r["name"], tokens, headers))
                    {
                        string path = Path.Combine(work, r["name"] + ".c");
                        File.WriteAllText(path, draft);
                        checks++;
                        var (code, output) = Proc.Run(cfg.MatchTool, ["check", $"{cfg.Game}/{r["unit"]}", r["name"], "--draft", path, "-n", "1"]);
                        if (code == 0)
                        {
                            matched.Add((id, r, draft, t.Row["name"], checks));
                            return;
                        }
                        why = output.Split('\n').FirstOrDefault(l => l.Contains("words differ") || l.Contains("error")) ?? output.Split('\n')[0];
                    }
                    if (checks >= 6)
                        break;
                }
                failed.Add((id, r["name"], checks == 0 ? "no variant (asm tokens differ)" : why.Trim()));
            });
        }
        string failedPath = Path.Combine(cfg.Work, "propagate", "failed.tsv");
        var kept = File.Exists(failedPath) ? File.ReadLines(failedPath).Where(l => !ids.Contains(l.Split('\t')[0])).ToList() : [];
        File.WriteAllLines(failedPath, kept.Concat(failed.Select(f => $"{f.Cluster}\t{f.Name}\t{f.Why}")).Order());
        // T batches of up to SIZE functions, by cluster then unit
        int next = batches.Select(r => r["batch"]).Where(b => b.StartsWith('T')).Select(b => int.Parse(b[1..])).DefaultIfEmpty(0).Max() + 1;
        var made = new List<string>();
        foreach (var chunk in matched.OrderBy(m => m.Cluster).ThenBy(m => m.Row["unit"]).ThenBy(m => m.Row["addr"]).Chunk(size))
        {
            string bid = $"T{next++:d4}";
            WriteBatch(cfg, bid, chunk.Select(m => (m.Row, m.Draft, m.Template, m.Checks)).ToList());
            batches.AddRange(chunk.Select(m => new Dictionary<string, string>
            {
                ["batch"] = bid, ["name"] = m.Row["name"], ["addr"] = m.Row["addr"], ["words"] = m.Row["words"],
                ["unit"] = m.Row["unit"], ["cluster"] = m.Row["exact"], ["near"] = m.Row["near"],
            }));
            made.Add(bid);
            SetSourceResults(cfg, take, chunk.Select(m => m.Row["name"]).Where(undrafted.Contains).ToHashSet(), $"propagated {bid}");
            Console.WriteLine($"{bid}\t{chunk.Length} functions\t{chunk.Select(m => m.Row["unit"]).Distinct().Count()} units\t" +
                              $"{string.Join(",", chunk.Select(m => m.Cluster).Distinct())}");
        }
        Tsv.Write(cfg.BatchesTsv, Planner.Head, batches);
        Console.WriteLine($"{ids.Count} clusters, {tried} members tried, {matched.Count} match, {failed.Count} left " +
                          $"({failedPath}); {timer.Elapsed.TotalSeconds:0.0} s");
        int status = 0;
        if (land)
            foreach (var bid in made)
                if (Lander.Run(cfg, bid, []) != 0)
                {
                    status = 1;
                    break;
                }
        return status;
    }

    /// Names propagate tried and could not template (WORK/propagate/failed.tsv).
    public static HashSet<string> ReadFailed(Config cfg)
    {
        string path = Path.Combine(cfg.Work, "propagate", "failed.tsv");
        return File.Exists(path) ? File.ReadLines(path).Select(l => l.Split('\t')).Where(c => c.Length > 1).Select(c => c[1]).ToHashSet() : [];
    }

    /// Sets the result of NAMES' `todo` rows in the other batches.
    static void SetSourceResults(Config cfg, IEnumerable<string> batches, HashSet<string> names, string result)
    {
        if (names.Count == 0)
            return;
        foreach (var b in batches.Select(cfg.GetBatchDir))
        {
            string path = Path.Combine(b, "results.tsv");
            var rows = Tsv.Read(path);
            var hit = rows.Where(r => r["result"] == "todo" && names.Contains(r["name"])).ToList();
            if (hit.Count == 0)
                continue;
            foreach (var r in hit)
                r["result"] = result;
            Tsv.Write(path, File.ReadLines(path).First().Split('\t'), rows);
        }
    }

    /// Matched drafts by function name: rows recorded `match` in any batch, and tools/batch_templates/NAME.c.
    public static Dictionary<string, string> GetTemplates(Config cfg)
    {
        var templates = new Dictionary<string, string>();
        string dir = cfg.Templates;
        if (Directory.Exists(dir))
            foreach (var f in Directory.GetFiles(dir, "*.c"))
                templates[Path.GetFileNameWithoutExtension(f)] = f;
        foreach (var b in Directory.GetDirectories(Path.Combine(cfg.Work, "batches")))
            foreach (var r in Tsv.Read(Path.Combine(b, "results.tsv")).Where(r => r["result"] == "match"))
                if (File.Exists(Path.Combine(b, r["name"] + ".c")))
                    templates.TryAdd(r["name"], Path.Combine(b, r["name"] + ".c"));
        return templates;
    }

    /// Symbols and numbers of each instruction, in order: "S:name" or "N:value".
    static List<string> ReadTokens(string path)
    {
        var tokens = new List<string>();
        foreach (var line in File.ReadLines(path))
        {
            var m = Insn.Match(line);
            if (!m.Success)
                continue;
            foreach (Match t in Token.Matches(m.Groups[2].Value))
            {
                if (t.Groups[1].Success)
                {
                    tokens.Add("S:" + t.Groups[1].Value);
                    tokens.Add("N:" + (t.Groups[2].Success ? Convert.ToInt64(t.Groups[2].Value, 16) : 0));
                }
                else if (t.Groups[3].Success)
                    tokens.Add("N:" + ParseNumber(t.Groups[3].Value));
                else if (!t.Groups[4].Value.StartsWith("L"))
                    tokens.Add("S:" + t.Groups[4].Value);
            }
        }
        return tokens;
    }

    static long ParseNumber(string s)
    {
        bool neg = s.StartsWith('-');
        s = s.TrimStart('-');
        long v = s.StartsWith("0x") || s.StartsWith("0X") ? Convert.ToInt64(s[2..], 16) : long.Parse(s);
        return neg ? -v : v;
    }

    /// Drafts of MEMBER from TEMPLATE's C, most header-faithful first; none when the asm tokens do not pair up.
    static IEnumerable<string> GetVariants(string tname, string text, List<string> ttok, string mname, List<string> mtok,
                                           Dictionary<string, (string Path, int Line, string Decl)> headers)
    {
        if (ttok.Count != mtok.Count)
            yield break;
        var syms = new Dictionary<string, string> { [tname] = mname };
        var nums = new Dictionary<long, long>();
        for (int i = 0; i < ttok.Count; i++)
        {
            string a = ttok[i], b = mtok[i];
            if (a == b)
                continue;
            if (a[0] != b[0])
                yield break;
            if (a[0] == 'S')
            {
                if (syms.TryGetValue(a[2..], out var had) && had != b[2..])
                    yield break;
                syms[a[2..]] = b[2..];
            }
            else
            {
                long x = long.Parse(a[2..]), y = long.Parse(b[2..]);
                if (nums.TryGetValue(x, out var had) && had != y)
                    yield break;
                nums[x] = y;
            }
        }
        var symbol = new Regex(@"\b(" + string.Join("|", syms.Keys.OrderByDescending(k => k.Length).Select(Regex.Escape)) + @")\b");
        string body = symbol.Replace(text, m => syms[m.Value]);
        body = CNumber.Replace(body, m => SetNumber(m.Value, nums));
        // heads: the member's header prototype, then its parameters with the template's return, then the template's
        var t = CFunc.Parse(body, mname);
        if (t is null)
        {
            yield return body;
            yield break;
        }
        var seen = new HashSet<string>();
        var heads = new List<(string Ret, List<(string Type, string Name)> Params, bool Void)>();
        bool tailCall = Regex.IsMatch(t.Body, @"^\s*\{\s*return\s+\w+\([^;]*\);\s*\}\s*$");
        bool returns = Regex.IsMatch(t.Body, @"\breturn\s+[^;\s]");
        if (headers.TryGetValue(mname, out var h) && CFunc.ParseDecl(h.Decl, mname) is CFunc d)
        {
            bool headerVoid = Regex.IsMatch(d.Return, @"^void$");
            if (returns != headerVoid || headerVoid && tailCall)
                heads.Add((d.Return, d.Params, d.Void));
            heads.Add((t.Return, d.Params, d.Void));
        }
        heads.Add((t.Return, t.Params, t.Void));
        foreach (var (ret, ps, isVoid) in heads)
        {
            // the template's parameter names become the member's, by position
            string b = ret == "void" && tailCall ? Regex.Replace(t.Body, @"\breturn\s+", "") : t.Body;
            var rename = new Dictionary<string, string>();
            for (int i = 0; i < t.Params.Count && i < ps.Count; i++)
                if (t.Params[i].Name != ps[i].Name)
                    rename[t.Params[i].Name] = ps[i].Name;
            if (t.Params.Count > ps.Count && t.Params.Skip(ps.Count).Any(p => Regex.IsMatch(b, $@"\b{Regex.Escape(p.Name)}\b")))
                continue;
            if (rename.Count > 0)
                b = Regex.Replace(b, @"\b(" + string.Join("|", rename.Keys.Select(Regex.Escape)) + @")\b", m => rename[m.Value]);
            // a call forwarding all the template's parameters forwards all the member's (a tail call: `j f`)
            var bodies = new List<string> { b };
            if (ps.Count != t.Params.Count)
            {
                string forward = string.Join(", ", t.Params.Select(p => rename.GetValueOrDefault(p.Name, p.Name)));
                string all = string.Join(", ", ps.Select(p => p.Name));
                if (t.Params.Count > 0)
                    bodies[0] = b.Replace($"({forward})", $"({all})");
                else if (Regex.Matches(b, @"\w\(\)").Count == 1)
                    bodies.Insert(0, Regex.Replace(b, @"(\w)\(\)", $"$1({all})"));
            }
            foreach (var body2 in bodies)
            {
                string draft = t.Before + t.FormatHead(ret, mname, ps, isVoid) + "\n" + body2;
                if (seen.Add(draft))
                    yield return draft;
            }
        }
    }

    /// LITERAL with the member's value when a template constant maps to it: the same value, its negation or a
    /// scaled index (the asm constant over the element size).
    static string SetNumber(string literal, Dictionary<long, long> nums)
    {
        bool hex = literal.StartsWith("0x") || literal.StartsWith("0X");
        long v = hex ? Convert.ToInt64(literal[2..], 16) : long.Parse(literal);
        long? to = null;
        if (nums.TryGetValue(v, out var y))
            to = y;
        else if (nums.TryGetValue(-v, out var z) && z <= 0)
            to = -z;
        else
            foreach (int k in new[] { 2, 4, 8, 16 })
                if (nums.FirstOrDefault(n => n.Key == v * k && n.Value % k == 0) is { Key: not 0 } kv)
                {
                    to = kv.Value / k;
                    break;
                }
        if (to is not long n)
            return literal;
        string sign = n < 0 ? "-" : "";
        n = Math.Abs(n);
        return sign + (hex ? (char.IsUpper(literal[^1]) || literal.Skip(2).Any(char.IsUpper) ? $"0x{n:X}" : $"0x{n:x}") : n.ToString());
    }

    static void WriteBatch(Config cfg, string id, List<(Dictionary<string, string> Row, string Draft, string Template, int Checks)> items)
    {
        string dir = Path.Combine(cfg.Work, "batches", id);
        Directory.CreateDirectory(Path.Combine(dir, "drafts"));
        long now = DateTimeOffset.UtcNow.ToUnixTimeSeconds();
        var history = new StringBuilder();
        foreach (var (r, draft, _, _) in items)
        {
            File.WriteAllText(Path.Combine(dir, r["name"] + ".c"), draft);
            File.WriteAllText(Path.Combine(dir, "drafts", r["name"] + ".template.c"), draft);
        }
        Tsv.Write(Path.Combine(dir, "results.tsv"), Scaffold.ResultsHead, items.Select(i => new Dictionary<string, string>
        {
            ["name"] = i.Row["name"], ["words"] = i.Row["words"], ["unit"] = i.Row["unit"], ["result"] = "match", ["tier"] = "template",
            ["attempts"] = "1", ["checks"] = i.Checks.ToString(), ["minutes"] = "0", ["note"] = $"template {i.Template}",
        }));
        foreach (var (r, _, t, checks) in items)
            history.Append($"{now}\t{r["name"]}\ttemplate\tmatch\t1\t{checks}\ttemplate {t}\n");
        File.WriteAllText(Path.Combine(dir, "history.tsv"), history.ToString());
        File.WriteAllText(Path.Combine(dir, "notes.md"), $"# Batch {id}\n\nTemplate propagation (`batch propagate`): " +
                          $"{items.Count} functions of clusters {string.Join(", ", items.Select(i => i.Row["exact"]).Distinct())}.\n\n## Findings\n\n");
    }
}

/// Result of every batch row by function name.
static class Results
{
    public static Dictionary<string, List<string>> ReadAll(Config cfg)
    {
        var all = new Dictionary<string, List<string>>();
        foreach (var b in Directory.GetDirectories(Path.Combine(cfg.Work, "batches")))
            foreach (var r in Tsv.Read(Path.Combine(b, "results.tsv")))
                (all.TryGetValue(r["name"], out var l) ? l : all[r["name"]] = new()).Add(r["result"]);
        return all;
    }
}

/// One new R batch from the rows of finished batches that do not match, for the next tier.
static class Pooler
{
    public static int Run(Config cfg, string[] args)
    {
        string tier = "";
        int max = 40;
        var ids = new List<string>();
        for (int i = 0; i < args.Length; i++)
            switch (args[i])
            {
                case "--tier": tier = args[++i]; break;
                case "--max": max = int.Parse(args[++i]); break;
                default: ids.Add(args[i]); break;
            }
        if (tier is not ("sonnet" or "opus") || ids.Count == 0)
            throw new ArgumentException("batch pool --tier sonnet|opus ID... [--max N]");
        var batches = Tsv.Read(cfg.BatchesTsv);
        int next = batches.Select(r => r["batch"]).Where(b => b.StartsWith('R')).Select(b => int.Parse(b[1..])).DefaultIfEmpty(0).Max() + 1;
        string id = $"R{next:d4}", dir = Path.Combine(cfg.Work, "batches", id);
        var picked = new List<(string From, Dictionary<string, string> Row)>();
        foreach (var from in ids)
        {
            string src = cfg.GetBatchDir(from);
            var rows = Tsv.Read(Path.Combine(src, "results.tsv"));
            foreach (var r in rows.Where(r => r["result"] != "match" && !r["result"].StartsWith("pooled") && !r["result"].StartsWith("blocked") &&
                                       !r["result"].StartsWith("propagated") && r.GetValueOrDefault("landed", "") == ""))
            {
                if (picked.Count == max)
                    break;
                picked.Add((from, r));
            }
        }
        if (picked.Count == 0)
        {
            Console.WriteLine("no rows to pool");
            return 0;
        }
        Directory.CreateDirectory(Path.Combine(dir, "pc"));
        Directory.CreateDirectory(Path.Combine(dir, "drafts"));
        var notes = new StringBuilder($"# Batch {id}\n\nPooled for {tier} from {string.Join(", ", ids)}: the rows that did not match.\n\n");
        foreach (var (from, r) in picked)
        {
            string src = cfg.GetBatchDir(from), name = r["name"];
            foreach (var ext in new[] { ".c", ".h", ".s" })
                if (File.Exists(Path.Combine(src, "pc", name + ext)))
                    File.Copy(Path.Combine(src, "pc", name + ext), Path.Combine(dir, "pc", name + ext), true);
            if (File.Exists(Path.Combine(src, name + ".c")))
                File.Copy(Path.Combine(src, name + ".c"), Path.Combine(dir, name + ".c"), true);
            foreach (var d in Directory.Exists(Path.Combine(src, "drafts")) ? Directory.GetFiles(Path.Combine(src, "drafts"), name + ".*.c") : [])
                File.Copy(d, Path.Combine(dir, "drafts", Path.GetFileName(d)), true);
            if (File.Exists(Path.Combine(src, "history.tsv")))
                File.AppendAllLines(Path.Combine(dir, "history.tsv"), File.ReadLines(Path.Combine(src, "history.tsv")).Where(l => l.Split('\t')[1] == name));
            notes.Append($"- {name} ({from}): {r["result"]}, {r["tier"]}: {r["note"]}\n");
        }
        // findings of the source batches stay useful
        foreach (var from in ids)
        {
            string text = File.ReadAllText(Path.Combine(cfg.GetBatchDir(from), "notes.md"));
            int at = text.IndexOf("## Findings", StringComparison.Ordinal);
            if (at >= 0 && text[(at + 11)..].Trim() != "")
                notes.Append($"\n## Findings from {from}\n{text[(at + 11)..].Trim()}\n");
        }
        File.WriteAllText(Path.Combine(dir, "notes.md"), notes.Append("\n## Findings\n\n").ToString());
        Tsv.Write(Path.Combine(dir, "results.tsv"), Scaffold.ResultsHead, picked.Select(p => new Dictionary<string, string>(p.Row.Where(kv => Scaffold.ResultsHead.Contains(kv.Key)))));
        var byName = batches.GroupBy(r => r["name"]).ToDictionary(g => g.Key, g => g.Last());
        batches.AddRange(picked.Select(p => new Dictionary<string, string>(byName[p.Row["name"]]) { ["batch"] = id }));
        Tsv.Write(cfg.BatchesTsv, Planner.Head, batches);
        // the source rows point at the new batch, so landing a source batch leaves them out
        foreach (var g in picked.GroupBy(p => p.From))
        {
            string path = Path.Combine(cfg.GetBatchDir(g.Key), "results.tsv");
            var rows = Tsv.Read(path);
            var names = g.Select(p => p.Row["name"]).ToHashSet();
            foreach (var r in rows.Where(r => names.Contains(r["name"])))
                r["result"] = $"pooled {id}";
            string[] head = File.ReadLines(path).First().Split('\t');
            Tsv.Write(path, head, rows);
        }
        Console.WriteLine($"{id}: {picked.Count} functions for {tier} from {string.Join(", ", picked.Select(p => p.From).Distinct())}");
        return 0;
    }
}

/// Instructions of a split asm file as (op, args), registers numeric ($2 = v0, $29 = sp, $31 = ra).
static class AsmLines
{
    static readonly Regex Insn = new(@"^\s*/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/\s+(\S+)\s*(.*)$");
    static readonly Regex Offset = new(@"(-?0x[0-9A-Fa-f]+|-?\d+)\(\$(\d+)\)");
    static readonly Regex Addend = new(@"%lo\(\w+ \+ (0x[0-9A-Fa-f]+|\d+)\)");
    static readonly HashSet<string> NoDest = ["sb", "sh", "sw", "swl", "swr", "swc1", "sv.s", "sv.q", "j", "jr", "jal", "mult", "multu",
                                              "div", "divu", "madd", "maddu", "msub", "msubu", "mthi", "mtlo", "mtc1", "ctc1", "teq",
                                              "tne", "syscall", "sync", "cache", "nop", "break"];

    public static List<(string Op, string[] Args)> Read(string path) =>
        File.ReadLines(path).Select(l => Insn.Match(l)).Where(m => m.Success)
            .Select(m => (m.Groups[1].Value, m.Groups[2].Value.Split(',', StringSplitOptions.TrimEntries | StringSplitOptions.RemoveEmptyEntries))).ToList();

    /// The register an instruction writes, or null.
    public static string? GetDest((string Op, string[] Args) i) =>
        i.Args.Length == 0 || NoDest.Contains(i.Op) || i.Op.StartsWith('b') || !i.Args[0].StartsWith('$') ? null : i.Args[0];

    /// Largest offset the function reaches off a base register other than sp, or as a %lo addend.
    public static long GetMaxOffset(List<(string Op, string[] Args)> insns)
    {
        long max = 0;
        foreach (var (op, args) in insns)
            foreach (var a in args)
            {
                if (Offset.Match(a) is { Success: true } m && m.Groups[2].Value != "29")
                    max = Math.Max(max, ParseNumber(m.Groups[1].Value));
                if (Addend.Match(a) is { Success: true } d)
                    max = Math.Max(max, ParseNumber(d.Groups[1].Value));
            }
        return max;
    }

    /// Offsets the function reaches off base registers other than sp.
    public static HashSet<long> GetOffsets(List<(string Op, string[] Args)> insns) =>
        insns.SelectMany(i => i.Args).Select(a => Offset.Match(a)).Where(m => m.Success && m.Groups[2].Value != "29")
             .Select(m => ParseNumber(m.Groups[1].Value)).ToHashSet();

    public static long ParseNumber(string s) =>
        s.StartsWith("-") ? -ParseNumber(s[1..]) : s.StartsWith("0x") ? Convert.ToInt64(s[2..], 16) : long.Parse(s);
}

/// What `batch init` finds before drafting: data and members no header declares (the row is `blocked header`),
/// and prototype hints from the asm.
static class Precheck
{
    const string HexRays = """
        #define __int64 long long
        #define __int32 int
        #define __int16 short
        #define __int8 char
        #define _QWORD u64
        #define _OWORD u64
        #define _BOOL1 u8
        #define _BOOL2 s16
        #define _BOOL4 s32
        #define _UNKNOWN u8
        #define __cdecl
        #define __noreturn
        #define LOBYTE(x) (*(u8 *)&(x))
        #define HIBYTE(x) (((u8 *)&(x))[sizeof(x) - 1])
        #define LOWORD(x) (*(u16 *)&(x))
        #define HIWORD(x) (((u16 *)&(x))[sizeof(x) / 2 - 1])
        #define LODWORD(x) (*(u32 *)&(x))
        #define HIDWORD(x) (((u32 *)&(x))[1])
        #define SLOWORD(x) (*(s16 *)&(x))
        #define SHIWORD(x) (((s16 *)&(x))[1])
        #define SLODWORD(x) (*(s32 *)&(x))
        #define SHIDWORD(x) (((s32 *)&(x))[1])
        #define BYTE1(x) (((u8 *)&(x))[1])
        #define BYTE2(x) (((u8 *)&(x))[2])
        #define BYTE3(x) (((u8 *)&(x))[3])
        #define SBYTE1(x) (((s8 *)&(x))[1])
        #define __PAIR64__(h, l) (((u64)(h) << 32) | (u32)(l))
        #define __SPAIR64__(h, l) (((s64)(h) << 32) | (u32)(l))

        """;
    static readonly Regex Error = new(@"^[^:\n]+:(\d+): error: (.*)$", RegexOptions.Multiline);
    static readonly Regex NoMember = new(@"^'([^']+)' has no member named '(\w+)'");
    static readonly Regex Undeclared = new(@"^'(\w+)' undeclared");
    static readonly Regex LowOperand = new(@"%lo\((\w+)( \+ \w+)?\)(\(\$\d+\))?");
    static readonly Dictionary<string, string> AccessTypes = new()
    {
        ["lw"] = "s32", ["sw"] = "s32", ["lh"] = "s16", ["sh"] = "s16", ["lhu"] = "u16", ["lb"] = "s8", ["sb"] = "s8",
        ["lbu"] = "u8", ["lwc1"] = "f32", ["swc1"] = "f32",
    };
    public static readonly string[] GapHead = ["name", "decl", "note"];

    public record Result(string Name, string? Blocked, List<string> Hints, List<Dictionary<string, string>> Gaps);

    /// Checks NAME (unit UNIT) in batch DIR against the current headers.
    public static Result Check(Config cfg, string dir, string name, string unit, Dictionary<string, (string Path, int Line, string Decl)> headers)
    {
        var f = AsmReader.Read(Path.Combine(dir, "pc", name + ".s"))!;
        var insns = AsmLines.Read(f.Path);
        var hints = GetHints(name, insns, headers);
        var gaps = new List<Dictionary<string, string>>();
        var blocked = new List<string>();

        foreach (var sym in f.DataRefs.Select(d => d.Split(' ')[0]).Distinct().Where(d => !d.StartsWith("lit_") && !headers.ContainsKey(d)))
        {
            var ops = insns.Where(i => i.Args.Any(a => a.Contains($"%lo({sym}"))).ToList();
            var load = ops.FirstOrDefault(i => AccessTypes.ContainsKey(i.Op) && LowOperand.Match(string.Join(',', i.Args)).Groups[3].Success);
            bool offset = ops.Any(i => i.Args.Any(a => a.Contains($"%lo({sym} +")));
            string decl = load.Op is null ? $"extern u8 {sym}[];" : $"extern {AccessTypes[load.Op]} {sym}{(offset ? "[]" : "")};";
            gaps.Add(new() { ["name"] = sym, ["decl"] = "", ["note"] = $"precheck {name}: in no header; asm {(load.Op ?? "address")} suggests `{decl}`" });
            blocked.Add(sym);
        }

        string text = File.ReadAllText(Path.Combine(dir, "pc", name + ".c"));
        var body = string.Join('\n', text.Split('\n').Where(l => !l.StartsWith("//")));
        if (!body.Contains(name + "(") && Regex.Match(body, @"^\S[^\n(]*?\b(\w+)\(", RegexOptions.Multiline) is { Success: true } def)
            body = body[..def.Groups[1].Index] + name + body[(def.Groups[1].Index + def.Groups[1].Length)..];
        string tmp = Path.Combine(dir, "tmp", "precheck");
        Directory.CreateDirectory(tmp);
        string draft = Path.Combine(tmp, name + ".c"), spliced = Path.Combine(tmp, name + ".unit.c");
        File.WriteAllText(draft, body);
        var (code, _) = Proc.Run(cfg.MatchTool, ["splice", $"{cfg.Game}/{unit}", name, draft, "--out", spliced], cfg.Repo);
        if (code == 0 && File.Exists(spliced))
        {
            var unitText = File.ReadAllText(spliced);
            int at = unitText.IndexOf("#include \"common.h\"\n", StringComparison.Ordinal);
            unitText = at < 0 ? HexRays + unitText : unitText.Insert(at + 20, HexRays);
            File.WriteAllText(spliced, unitText);
            string gcc = Path.Combine(cfg.Repo, "tools/psp-gcc-4.0.4a/bin/psp-gcc");
            var (_, output) = Proc.Run(gcc, ["-fsyntax-only", "-O2", "-G0", "-Iinclude", $"-Iinclude/{cfg.Game}", "-DASM_DIR=\"x\"", spliced], cfg.Repo);
            var lines = unitText.Split('\n');
            var refs = f.Refs.ToHashSet();
            var unknown = new SortedSet<string>();
            foreach (Match e in Error.Matches(output))
            {
                string why = e.Groups[2].Value.Trim();
                int n = int.Parse(e.Groups[1].Value) - 1;
                string src = n >= 0 && n < lines.Length ? lines[n].Trim() : "";
                if (NoMember.Match(why) is { Success: true } nm)
                {
                    string type = nm.Groups[1].Value.Replace("struct ", "").Replace("_tag", "_t");
                    if (gaps.Any(g => g["note"].Contains($"has no member {nm.Groups[2].Value}")))
                        continue;
                    gaps.Add(new() { ["name"] = type, ["decl"] = "", ["note"] = $"precheck {name}: has no member {nm.Groups[2].Value} (`{src}`)" });
                    blocked.Add($"{type}.{nm.Groups[2].Value}");
                }
                else if (Undeclared.Match(why) is { Success: true } u)
                {
                    string sym = u.Groups[1].Value;
                    if (refs.Contains(sym) && !blocked.Contains(sym))
                    {
                        gaps.Add(new() { ["name"] = sym, ["decl"] = "", ["note"] = $"precheck {name}: undeclared (`{src}`)" });
                        blocked.Add(sym);
                    }
                    else if (!Regex.IsMatch(body, $@"^\s+[\w\s*]+\b{sym}\b(\[[^\]]*\])?;", RegexOptions.Multiline))
                        unknown.Add(sym);
                }
            }
            if (unknown.Count > 0)
                hints.Add($"// not declared, renamed since the pseudocode (use the asm's names): {string.Join(", ", unknown.Take(8))}");
        }
        return new Result(name, blocked.Count > 0 ? "no header declares " + string.Join(", ", blocked) : null, hints, gaps);
    }

    /// Prototype hints: `void?`, `tail?`, `seh` (see docs/matching-idioms.md).
    static List<string> GetHints(string name, List<(string Op, string[] Args)> insns, Dictionary<string, (string Path, int Line, string Decl)> headers)
    {
        var hints = new List<string>();
        string decl = headers.TryGetValue(name, out var h) ? h.Decl : "";
        bool returnsValue = decl != "" && !decl.TrimStart().StartsWith("void ") || decl.Contains("void *") && decl.IndexOf("void *") < decl.IndexOf(name);
        var v0Writes = insns.Where(i => AsmLines.GetDest(i) == "$2").ToList();
        if (returnsValue && v0Writes.Count > 0 && v0Writes.All(i => i.Op is "addiu" or "ori" && i.Args.Length == 3 && i.Args[1] == "$0" || i.Op == "lui")
            && insns.Any(i => i.Op is "sb" or "sh" or "sw" && i.Args[0] == "$2"))
            hints.Add("// hint void?: v0 is only an li constant it stores: try a void return (matching-idioms.md: li v0, sb v0)");
        int last = insns.FindLastIndex(i => i.Op == "jal");
        if (last >= 0 && last + 2 < insns.Count && insns.Skip(last + 2).All(i =>
                i.Op == "lw" && i.Args.Length == 2 && i.Args[1].EndsWith("($29)") || i.Op == "addiu" && i.Args[0] == "$29" || i.Op == "jr" && i.Args[0] == "$31"))
            hints.Add($"// hint tail?: jal {insns[last].Args[0]} then only the epilogue (no tail j): the callee's result needs an extension " +
                      "(it returns s8/u8/s16/u16/s64) or a local's address is passed (matching-idioms.md: jal, addiu sp)");
        var written = new HashSet<string>();
        foreach (var i in insns)
        {
            if (i.Args.Length >= 2 && (i.Op is "seh" or "seb" || i.Op == "andi" && i.Args.Length == 3 && i.Args[2] is "0xFF" or "0xFFFF")
                && i.Args[1] is "$4" or "$5" or "$6" or "$7" && !written.Contains(i.Args[1]))
            {
                string type = i.Op switch { "seh" => "s16", "seb" => "s8", _ => i.Args[2] == "0xFF" ? "u8" : "u16" };
                hints.Add($"// hint {i.Op}: a{i.Args[1][1] - '4'} is extended on entry: the parameter is {type} (matching-idioms.md: seh)");
                written.Add(i.Args[1]);
            }
            if (AsmLines.GetDest(i) is string d)
                written.Add(d);
        }
        return hints;
    }

    /// Checks the rows of DIR (all, or those whose result is `blocked header`) and writes the results: blocked rows,
    /// D/header_gaps.tsv rows (collected into WORK), hint lines in pc/NAME.c. Returns (blocked, unblocked).
    public static (int Blocked, int Unblocked) Run(Config cfg, string dir, bool onlyBlocked)
    {
        string resultsPath = Path.Combine(dir, "results.tsv");
        var rows = Tsv.Read(resultsPath);
        var todo = rows.Where(r => onlyBlocked ? r["result"] == "blocked header" : r["result"] == "todo").ToList();
        if (todo.Count == 0)
            return (0, 0);
        var headers = Headers.Read(cfg);
        var results = new System.Collections.Concurrent.ConcurrentDictionary<string, Result>();
        Parallel.ForEach(todo, new ParallelOptions { MaxDegreeOfParallelism = Environment.ProcessorCount },
                         r => results[r["name"]] = Check(cfg, dir, r["name"], r["unit"], headers));
        int blocked = 0, unblocked = 0;
        var gaps = new List<Dictionary<string, string>>();
        foreach (var r in todo)
        {
            var res = results[r["name"]];
            gaps.AddRange(res.Gaps);
            if (res.Blocked is not null)
            {
                if (r["result"] != "blocked header")
                    r["note"] = (r["note"] == "" ? "" : r["note"] + "; ") + res.Blocked;
                r["result"] = "blocked header";
                blocked++;
            }
            else if (onlyBlocked)
            {
                r["result"] = "todo";
                r["note"] = "unblocked: " + r["note"];
                unblocked++;
            }
            if (!onlyBlocked && res.Hints.Count > 0)
            {
                string pc = Path.Combine(dir, "pc", r["name"] + ".c");
                var lines = File.ReadAllLines(pc).ToList();
                lines.InsertRange(Math.Min(2, lines.Count), res.Hints);
                File.WriteAllLines(pc, lines);
            }
        }
        string[] head = File.ReadLines(resultsPath).First().Split('\t');
        Tsv.Write(resultsPath, head, rows);
        if (gaps.Count > 0)
        {
            string gapPath = Path.Combine(dir, "header_gaps.tsv");
            var all = Tsv.Read(gapPath);
            all.AddRange(gaps.Where(g => !all.Any(a => a["name"] == g["name"] && a["note"] == g["note"])));
            Tsv.Write(gapPath, GapHead, all);
            Feedback.Collect(cfg, dir, Console.WriteLine);
        }
        return (blocked, unblocked);
    }
}

/// Struct definitions from include/p2_structs.h for pc/NAME.h: the types the pseudocode and declarations name,
/// cut to the members up to the largest offset the asm reaches, with each member's offset.
static class StructCut
{
    const int MaxLines = 40, MaxTypes = 4;
    record Block(string Name, int Start, int End, string[] Lines);
    static readonly Regex Ident = new(@"\b[A-Za-z_]\w*\b");
    static readonly Regex MemberName = new(@"([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?::\s*\d+\s*)?[,;]");
    static readonly Regex CountComment = new(@"\s*/\*\s*\d+\s*\*/\s*$");

    /// Appends the struct section to pc/NAME.h of each of NAMES in DIR.
    public static void Write(Config cfg, string dir, List<string> names)
    {
        string header = Path.Combine(cfg.Repo, "include", "p2_structs.h");
        var blocks = ReadBlocks(header);
        var wanted = new Dictionary<string, List<Block>>();
        foreach (var name in names)
        {
            string text = File.ReadAllText(Path.Combine(dir, "pc", name + ".c")) + File.ReadAllText(Path.Combine(dir, "pc", name + ".h"));
            wanted[name] = Ident.Matches(text).Select(m => m.Value).Distinct().Where(blocks.ContainsKey).Select(n => blocks[n])
                                .DistinctBy(b => b.Start).Where(b => b.Lines.Length > 1).Take(MaxTypes).ToList();
        }
        var members = wanted.Values.SelectMany(l => l).DistinctBy(b => b.Start).ToDictionary(b => b.Start, GetMembers);
        var offsets = GetOffsets(cfg, wanted.Values.SelectMany(l => l).DistinctBy(b => b.Start)
                                         .SelectMany(b => members[b.Start].Select(m => (b.Name, m.Member))).Distinct().ToList());
        foreach (var name in names.Where(n => wanted[n].Count > 0))
        {
            var insns = AsmLines.Read(Path.Combine(dir, "pc", name + ".s"));
            long max = AsmLines.GetMaxOffset(insns);
            var touched = AsmLines.GetOffsets(insns);
            string pc = File.ReadAllText(Path.Combine(dir, "pc", name + ".c"));
            var sb = new StringBuilder("\n/* structs the function names, from include/p2_structs.h, members to the largest offset the asm reaches */\n");
            foreach (var b in wanted[name])
                sb.Append(Cut(b, members[b.Start], offsets, max, touched, pc));
            File.AppendAllText(Path.Combine(dir, "pc", name + ".h"), sb.ToString());
        }
    }

    static string Cut(Block b, List<(int First, int Last, string Member)> members, Dictionary<(string, string), long> offsets,
                      long max, HashSet<long> touched, string pc)
    {
        int n = b.Lines.Length;
        var lineOffset = new long?[n];
        foreach (var (first, last, member) in members)
            if (offsets.TryGetValue((b.Name, member), out var o))
                for (int i = first; i <= last; i++)
                    lineOffset[i] = o;
        long? prev = 0;
        for (int i = 1; i < n - 1; i++)
            prev = lineOffset[i] ??= prev;
        var keep = Enumerable.Range(0, n).Where(i => i == 0 || i == n - 1 || lineOffset[i] <= max).ToList();
        bool cut = keep.Count < n;
        if (keep.Count > MaxLines)
        {
            var words = Ident.Matches(pc).Select(m => m.Value).ToHashSet();
            keep = keep.Where(i => i == 0 || i == n - 1 || touched.Contains(lineOffset[i] ?? -1) ||
                                   MemberName.Match(b.Lines[i]) is { Success: true } m && words.Contains(m.Groups[1].Value)).ToList();
            if (keep.Count > MaxLines)
                keep = [.. keep.Take(MaxLines - 1), n - 1];
        }
        var sb = new StringBuilder($"/* include/p2_structs.h:{b.Start}-{b.End}{(cut ? $", cut at 0x{max:X}" : "")} */\n");
        for (int k = 0; k < keep.Count; k++)
        {
            int i = keep[k];
            if (k > 0 && i != keep[k - 1] + 1)
                sb.Append("    /* ... */\n");
            string line = b.Lines[i];
            if (i > 0 && i < n - 1 && lineOffset[i] is long o && members.Any(m => m.First == i || m.Last == i))
                line = CountComment.Replace(line, "") + $"  /* 0x{o:X} */";
            sb.Append(line + "\n");
        }
        return sb.ToString();
    }

    /// Typedef and tag name -> definition block.
    static Dictionary<string, Block> ReadBlocks(string path)
    {
        var (lines, numbers) = GetActiveLines(File.ReadAllLines(path));
        var blocks = new Dictionary<string, Block>();
        for (int i = 0; i < lines.Length; i++)
        {
            var m = Regex.Match(lines[i], @"^(typedef\s+)?(struct|union)\s+(\w+)?\s*\{");
            if (!m.Success)
                continue;
            int depth = 0, j = i;
            for (; j < lines.Length; j++)
            {
                depth += lines[j].Count(c => c == '{') - lines[j].Count(c => c == '}');
                if (depth <= 0)
                    break;
            }
            if (j == lines.Length)
                break;
            string? typedef = m.Groups[1].Success && Regex.Match(lines[j], @"\}\s*(\w+)\s*;") is { Success: true } t ? t.Groups[1].Value : null;
            string? tag = m.Groups[3].Success ? m.Groups[3].Value : null;
            var block = new Block(typedef ?? $"{m.Groups[2].Value} {tag}", numbers[i], numbers[j], lines[i..(j + 1)]);
            if (typedef is not null)
                blocks.TryAdd(typedef, block);
            if (tag is not null)
                blocks.TryAdd(tag, block);
            i = j;
        }
        return blocks;
    }

    /// The lines the IS build sees (P2_EP undefined) with their line numbers; preprocessor lines are dropped.
    /// Conditions other than P2_EP keep the first arm.
    static (string[] Lines, int[] Numbers) GetActiveLines(string[] all)
    {
        var lines = new List<string>();
        var numbers = new List<int>();
        var stack = new List<(bool Parent, bool Taken, bool Active)>();
        bool active = true;
        for (int i = 0; i < all.Length; i++)
        {
            var d = Regex.Match(all[i], @"^\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)$");
            if (!d.Success)
            {
                if (active)
                {
                    lines.Add(all[i]);
                    numbers.Add(i + 1);
                }
                continue;
            }
            string kind = d.Groups[1].Value, cond = d.Groups[2].Value;
            if (kind is "if" or "ifdef" or "ifndef")
            {
                bool value = EvalCondition(kind, cond);
                stack.Add((active, value, active && value));
                active = active && value;
            }
            else if (stack.Count > 0)
            {
                var (parent, taken, _) = stack[^1];
                if (kind == "endif")
                {
                    stack.RemoveAt(stack.Count - 1);
                    active = parent;
                    continue;
                }
                bool value = kind == "else" || EvalCondition("if", cond);
                bool now = parent && !taken && value;
                stack[^1] = (parent, taken || value, now);
                active = now;
            }
        }
        return (lines.ToArray(), numbers.ToArray());
    }

    static bool EvalCondition(string kind, string cond)
    {
        string c = Regex.Replace(cond, @"/\*.*?\*/|//.*", "").Trim();
        if (kind == "ifdef")
            return !Regex.IsMatch(c, @"^P2_EP\b");
        if (kind == "ifndef")
            return true;
        if (Regex.IsMatch(c, @"^(defined\s*\(\s*P2_EP\s*\)|defined\s+P2_EP|P2_EP)$"))
            return false;
        return true;
    }

    /// Top-level members of B: (first line, last line, name); a nested struct or union spans its lines.
    static List<(int First, int Last, string Member)> GetMembers(Block b)
    {
        var result = new List<(int, int, string)>();
        int depth = 0, open = -1;
        for (int i = 1; i < b.Lines.Length - 1; i++)
        {
            string line = b.Lines[i];
            int before = depth;
            depth += line.Count(c => c == '{') - line.Count(c => c == '}');
            if (before == 0 && depth > 0)
                open = i;
            else if (before > 0 && depth == 0 && MemberName.Match(line[line.LastIndexOf('}')..]) is { Success: true } nm)
                result.Add((open, i, nm.Groups[1].Value));
            else if (before == 0 && depth == 0 && !line.TrimStart().StartsWith("/*") && MemberName.Match(line) is { Success: true } m)
                result.Add((i, i, m.Groups[1].Value));
        }
        return result;
    }

    /// Offsets of (type, member) compiled with psp-gcc; members that do not compile are left out.
    static Dictionary<(string, string), long> GetOffsets(Config cfg, List<(string Type, string Member)> members)
    {
        var result = new Dictionary<(string, string), long>();
        string dir = Path.Combine(cfg.Work, "tmp");
        Directory.CreateDirectory(dir);
        string c = Path.Combine(dir, $"offsets.{Environment.ProcessId}.c");
        var live = members.ToList();
        string gcc = Path.Combine(cfg.Repo, "tools/psp-gcc-4.0.4a/bin/psp-gcc");
        for (int round = 0; round < 4 && live.Count > 0; round++)
        {
            var sb = new StringBuilder("#include \"common.h\"\n");
            for (int i = 0; i < live.Count; i++)
                sb.Append($"const int o{i} = __builtin_offsetof({live[i].Type}, {live[i].Member});\n");
            File.WriteAllText(c, sb.ToString());
            var (code, output) = Proc.Run(gcc, ["-S", "-o", "-", "-O2", "-G0", "-Iinclude", $"-Iinclude/{cfg.Game}", c], cfg.Repo);
            if (code == 0)
            {
                foreach (Match w in Regex.Matches(output, @"^o(\d+):\s*\n\s*\.word\s+(-?\d+)", RegexOptions.Multiline))
                    result[live[int.Parse(w.Groups[1].Value)]] = long.Parse(w.Groups[2].Value);
                break;
            }
            var bad = Regex.Matches(output, @"offsets\.\d+\.c:(\d+): error").Select(m => int.Parse(m.Groups[1].Value) - 2).ToHashSet();
            if (bad.Count == 0)
                break;
            live = live.Where((_, i) => !bad.Contains(i)).ToList();
        }
        File.Delete(c);
        return result;
    }
}

/// batch next DIR [--tier T]: the next cluster to draft at the run's tier, in one capped block.
static class Next
{
    const int MaxLines = 80;
    static readonly Regex Insn = new(@"^\s*/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/\s+");

    public static int Run(Config cfg, string dirArg, string[] args)
    {
        string dir = cfg.GetBatchDir(dirArg);
        string tier = args.Length == 2 && args[0] == "--tier" ? args[1] : Drafts.ReadTier(dir)?.Tier ?? "";
        var rows = Tsv.Read(Path.Combine(dir, "results.tsv"));
        var clusters = Tsv.Read(cfg.ClustersTsv).ToDictionary(r => r["name"], r => r["exact"]);
        Console.WriteLine($"{Path.GetFileName(dir)} tier {(tier == "" ? "unset" : tier)}: " +
                          string.Join(", ", rows.GroupBy(r => r["result"].Split(' ')[0]).Select(g => $"{g.Key} {g.Count()}")));
        bool IsOpen(Dictionary<string, string> r) =>
            r["result"] == "todo" || r["result"] is "error" or "blocked header" || (r["result"] == "skip" || r["result"].StartsWith("nonmatch"))
                && (tier == "" || !r["tier"].Split(',').Contains(tier));
        var open = rows.Where(r => IsOpen(r) && r.GetValueOrDefault("landed", "") == "").ToList();
        if (open.Count == 0)
        {
            Console.WriteLine("no open rows: write D/handoff.md and stop");
            return 0;
        }
        var group = open.GroupBy(r => clusters.GetValueOrDefault(r["name"], r["name"]))
                        .Select(g => g.OrderBy(r => int.Parse(r["words"])).ToList())
                        .OrderBy(g => g.All(r => r["result"] == "blocked header") ? 1 : 0)
                        .ThenBy(g => g.Any(r => r["result"] == "todo") ? 0 : 1)
                        .ThenBy(g => int.Parse(g[0]["words"])).First();
        var seed = group.FirstOrDefault(r => r["result"] != "blocked header") ?? group[0];
        var outLines = new List<string> { $"cluster {clusters.GetValueOrDefault(seed["name"], "-")}: {group.Count} open rows (name words result tier note)" };
        foreach (var r in group.Take(12))
            outLines.Add($"  {r["name"]} {r["words"]} {r["result"]} {r["tier"]} {r["note"]}".TrimEnd());
        if (group.Count > 12)
            outLines.Add($"  ... {group.Count - 12} more");
        string name = seed["name"], draft = Path.Combine(dir, name + ".c");
        if (File.Exists(draft))
        {
            outLines.Add($"== D/{name}.c (draft)");
            outLines.AddRange(File.ReadAllLines(draft));
        }
        else
        {
            outLines.Add($"== D/pc/{name}.c");
            outLines.AddRange(File.ReadAllLines(Path.Combine(dir, "pc", name + ".c")).Skip(1)
                                  .Where(l => !l.StartsWith("////") && !l.StartsWith("// EP ")));
        }
        outLines.Add($"== D/pc/{name}.h");
        outLines.AddRange(File.ReadAllLines(Path.Combine(dir, "pc", name + ".h")).Skip(1).Where(l => l != ""));
        outLines.Add($"== D/pc/{name}.s");
        var asm = File.ReadAllLines(Path.Combine(dir, "pc", name + ".s")).Where(l => Insn.IsMatch(l) || l.StartsWith(".L") || l.Contains("jlabel"))
                      .Select(l => Insn.Replace(l, "  ")).ToList();
        int room = Math.Max(10, MaxLines - outLines.Count);
        outLines.AddRange(asm.Take(room));
        if (asm.Count > room)
            outLines.Add($"  ... {asm.Count - room} more asm lines: grep -v '^$' D/pc/{name}.s | tail -n {asm.Count - room}");
        foreach (var l in outLines.Take(MaxLines + 12))
            Console.WriteLine(l);
        if (outLines.Count > MaxLines + 12)
            Console.WriteLine($"... cut at {MaxLines + 12} lines; sed -n the files above for the rest");
        return 0;
    }
}
