// Function claims, so two people do not match the same function (configure.cs publishes it as tools/bin/claim).
//
//     claim free [--unit PREFIX] [--min-words N] [--max-words N] [--prs]
//                                       functions in asm or NON_MATCHING that nobody claims: name, unit, words, state
//     claim list [--by WHO] [--unit PREFIX] [--prs]
//                                       the claims: name, unit, by, date, note; stale ones say so in the note
//     claim add WHO FUNC... [--note TEXT]
//                                       claims the functions for WHO (a GitHub user name); refuses a function in C or
//                                       claimed by someone else, unless that claim is stale
//     claim drop FUNC...                removes the claims of the functions
//     claim batches [--work DIR]        sets the batch:ID claims to the agent batch rows in work: todo, skip, or a draft
//                                       a retest of the last 30 days made compile (WORK/batches.tsv; default .agents/match)
//     claim check [--fix]               lists claims of functions that are in C or unknown and bad rows, exit 1 when it
//                                       finds one; --fix removes them
//
// claims.tsv in the repo root, sorted by unit and name: name, unit (is/<unit>), by (a GitHub user, or batch:ID for the
// maintainers' agent batches), date (YYYY-MM-DD, of the claim or the batch's last result), note. A claim older than
// 30 days is stale. --prs adds the claims of open pull requests (through gh): the rows they add to claims.tsv and the
// INCLUDE_ASM lines they remove.

using System.Diagnostics;
using System.Globalization;
using System.Text.Json;
using System.Text.RegularExpressions;

string root = Path.GetFullPath(Path.Combine(AppContext.BaseDirectory, "..", ".."));
string cwd = Directory.GetCurrentDirectory();
Directory.SetCurrentDirectory(root);
try
{
    if (args.Length == 0)
        return Usage();
    var opt = new Options(args[1..], cwd);
    return args[0] switch
    {
        "free" => Commands.ListFree(opt),
        "list" => Commands.List(opt),
        "add" when opt.Positional.Count >= 2 => Commands.Add(opt),
        "drop" when opt.Positional.Count >= 1 => Commands.Drop(opt),
        "batches" => Commands.SetBatches(opt),
        "check" => Commands.Check(opt),
        _ => Usage(),
    };
}
catch (Exception e) when (e is IOException or InvalidDataException or KeyNotFoundException or ArgumentException)
{
    Console.Error.WriteLine($"claim: {e.Message}");
    return 2;
}

static int Usage()
{
    Console.Error.WriteLine("usage: claim free [--unit PREFIX] [--min-words N] [--max-words N] [--prs]\n" +
                            "       claim list [--by WHO] [--unit PREFIX] [--prs]\n" +
                            "       claim add WHO FUNC... [--note TEXT] | claim drop FUNC...\n" +
                            "       claim batches [--work DIR] | claim check [--fix]");
    return 2;
}

class Options
{
    public List<string> Positional = new();
    public string Unit = "", By = "", Note = "", Work = ".agents/match";
    public int MinWords = 0, MaxWords = int.MaxValue;
    public bool Prs, Fix;

    public Options(string[] args, string cwd)
    {
        for (int i = 0; i < args.Length; i++)
        {
            string a = args[i];
            string Next() => i + 1 < args.Length ? args[++i] : throw new ArgumentException($"{a} needs a value");
            switch (a)
            {
                case "--unit": Unit = Next().Trim('/'); break;
                case "--by": By = Next(); break;
                case "--note": Note = Next(); break;
                case "--work": Work = Path.GetFullPath(Next(), cwd); break;
                case "--min-words": MinWords = int.Parse(Next()); break;
                case "--max-words": MaxWords = int.Parse(Next()); break;
                case "--prs": Prs = true; break;
                case "--fix": Fix = true; break;
                default:
                    if (a.StartsWith('-'))
                        throw new ArgumentException($"unknown option {a}");
                    Positional.Add(a);
                    break;
            }
        }
    }
}

record Claim(string Name, string Unit, string By, string Date, string Note)
{
    public const int StaleDays = 30;

    public bool IsBatch => By.StartsWith("batch:");

    public bool IsStale => DateTime.TryParseExact(Date, "yyyy-MM-dd", CultureInfo.InvariantCulture, DateTimeStyles.None, out var d)
                           && (DateTime.UtcNow.Date - d).TotalDays > StaleDays;

    public string ToLine() => $"{Name}\t{Unit}\t{By}\t{Date}\t{Note}";
}

/// A function not in C yet: its unit, size and whether the unit has a NON_MATCHING draft of it.
record Func(string Name, string Unit, int Words, bool Draft);

static class Claims
{
    const string Path_ = "claims.tsv";
    const string Head = "name\tunit\tby\tdate\tnote";

    public static List<Claim> Read()
    {
        if (!File.Exists(Path_))
            return [];
        return File.ReadLines(Path_).Skip(1).Where(l => l != "").Select(l => l.Split('\t')).Select(f =>
            f.Length is 4 or 5 ? new Claim(f[0], f[1], f[2], f[3], f.Length == 5 ? f[4] : "") : throw new InvalidDataException($"{Path_}: bad row {string.Join(' ', f)}")).ToList();
    }

    public static void Write(IEnumerable<Claim> claims)
    {
        var rows = claims.OrderBy(c => c.Unit, StringComparer.Ordinal).ThenBy(c => c.Name, StringComparer.Ordinal).Select(c => c.ToLine());
        File.WriteAllText(Path_, string.Concat(new[] { Head }.Concat(rows).Select(l => l + "\n")));
    }

    public static string Today => DateTime.UtcNow.ToString("yyyy-MM-dd", CultureInfo.InvariantCulture);
}

static class Source
{
    static readonly Regex IncludeAsm = new(@"^INCLUDE_ASM\(\s*(\w+)\s*\);", RegexOptions.Multiline);
    static readonly Regex Size = new(@"^nonmatching \w+, 0x([0-9A-Fa-f]+)");

    /// Every function of the C units still built from asm, by name.
    public static Dictionary<string, Func> ReadAsmFuncs()
    {
        var funcs = new Dictionary<string, Func>();
        foreach (var path in Directory.GetFiles("src", "*.c", SearchOption.AllDirectories))
        {
            string unit = Path.ChangeExtension(Path.GetRelativePath("src", path), null).Replace('\\', '/');
            string text = File.ReadAllText(path);
            foreach (Match m in IncludeAsm.Matches(text))
            {
                string name = m.Groups[1].Value;
                bool draft = GetPreviousLine(text, m.Index).Trim() == "#else";
                funcs[name] = new Func(name, unit, GetWords(unit, name), draft);
            }
        }
        return funcs;
    }

    static string GetPreviousLine(string text, int at)
    {
        int end = at > 0 ? text.LastIndexOf('\n', at - 1) : -1;
        if (end < 0)
            return "";
        int start = end > 0 ? text.LastIndexOf('\n', end - 1) + 1 : 0;
        return text[start..end];
    }

    /// True when the unit's split has an asm file for the function (it exists, in C or not).
    public static bool HasAsm(string unit, string name) => File.Exists(GetAsmPath(unit, name));

    static string GetAsmPath(string unit, string name)
    {
        string game = unit.Split('/')[0];
        return $"asm/{game}/nonmatchings/{unit[(game.Length + 1)..]}/{name}.s";
    }

    static int GetWords(string unit, string name)
    {
        string path = GetAsmPath(unit, name);
        if (!File.Exists(path))
            return 0;
        foreach (var line in File.ReadLines(path).Take(5))
            if (Size.Match(line) is { Success: true } m)
                return Convert.ToInt32(m.Groups[1].Value, 16) / 4;
        return 0;
    }
}

/// One batch's results.tsv rows and the time of each function's last record (history.tsv).
class BatchResults
{
    public record Row(string Result, string Note, string Landed);

    public Dictionary<string, Row> Rows = new();
    public Dictionary<string, DateTime> Recorded = new();
    public DateTime Changed;

    public static BatchResults Read(string dir, string batchesTsv)
    {
        var b = new BatchResults();
        string results = Path.Combine(dir, "results.tsv"), history = Path.Combine(dir, "history.tsv");
        b.Changed = File.GetLastWriteTimeUtc(File.Exists(results) ? results : batchesTsv);
        if (File.Exists(results))
        {
            var lines = File.ReadLines(results).Select(l => l.Split('\t')).ToList();
            var head = lines[0].Select((h, i) => (h, i)).ToDictionary(x => x.h, x => x.i);
            string Get(string[] r, string col) => head.TryGetValue(col, out int i) && i < r.Length ? r[i] : "";
            foreach (var r in lines.Skip(1).Where(r => r.Length > 1))
                b.Rows[Get(r, "name")] = new Row(Get(r, "result"), Get(r, "note"), Get(r, "landed"));
        }
        if (File.Exists(history))
            foreach (var h in File.ReadLines(history).Select(l => l.Split('\t')).Where(h => h.Length >= 2))
                if (long.TryParse(h[0], out long t))
                    b.Recorded[h[1]] = DateTimeOffset.FromUnixTimeSeconds(t).UtcDateTime;
        return b;
    }

    /// The claim date of an active row, null for a row nobody works on. A row not in results.tsv is planned, not drafted.
    public string? GetActiveDate(string name, Row? row)
    {
        static string Day(DateTime t) => t.ToString("yyyy-MM-dd", CultureInfo.InvariantCulture);
        if (row is null || row.Result is "todo" or "skip")
            return Day(Changed);
        if (row.Result.StartsWith("nonmatch") && row.Note == "retest" && row.Landed == "" &&
            Recorded.TryGetValue(name, out var t) && (DateTime.UtcNow - t).TotalDays <= Claim.StaleDays)
            return Day(t);
        return null;
    }
}

static class PullRequests
{
    static readonly Regex FileHead = new(@"^diff --git a/(\S+) b/(\S+)");
    static readonly Regex RemovedAsm = new(@"^-INCLUDE_ASM\(\s*(\w+)\s*\);");

    /// The claims of open pull requests: rows added to claims.tsv, and functions whose INCLUDE_ASM line they remove.
    public static List<Claim> Read(Dictionary<string, Func> funcs)
    {
        var (code, json) = Run("gh", ["pr", "list", "--state", "open", "--limit", "200", "--json", "number,author,updatedAt"]);
        if (code != 0)
            throw new IOException($"gh pr list failed (is gh installed and logged in?)\n{json}");
        var claims = new List<Claim>();
        foreach (var pr in JsonDocument.Parse(json).RootElement.EnumerateArray())
        {
            int number = pr.GetProperty("number").GetInt32();
            string author = pr.GetProperty("author").GetProperty("login").GetString() ?? "";
            string date = pr.GetProperty("updatedAt").GetString()?[..10] ?? "";
            var (diffCode, diff) = Run("gh", ["pr", "diff", number.ToString(CultureInfo.InvariantCulture)]);
            if (diffCode != 0)
                continue;
            string file = "";
            foreach (var line in diff.Split('\n'))
            {
                if (FileHead.Match(line) is { Success: true } h)
                    file = h.Groups[2].Value;
                else if (file == "claims.tsv" && line.StartsWith('+') && !line.StartsWith("+++") && line[1..].Split('\t') is { Length: 4 or 5 } f && f[0] != "name")
                    claims.Add(new Claim(f[0], f[1], f[2], f[3], $"PR #{number}"));
                else if (file.StartsWith("src/") && RemovedAsm.Match(line) is { Success: true } m && funcs.TryGetValue(m.Groups[1].Value, out var fn))
                    claims.Add(new Claim(fn.Name, fn.Unit, author, date, $"PR #{number}"));
            }
        }
        return claims.DistinctBy(c => (c.Name, c.By)).ToList();
    }

    static (int Code, string Output) Run(string file, string[] args)
    {
        var start = new ProcessStartInfo(file, args) { RedirectStandardOutput = true, RedirectStandardError = true };
        using var p = Process.Start(start) ?? throw new IOException($"cannot start {file}");
        var err = p.StandardError.ReadToEndAsync();
        string output = p.StandardOutput.ReadToEnd();
        p.WaitForExit();
        return (p.ExitCode, p.ExitCode == 0 ? output : output + err.Result);
    }
}

static class Commands
{
    static List<Claim> ReadAll(Options opt, Dictionary<string, Func> funcs) =>
        opt.Prs ? Claims.Read().Concat(PullRequests.Read(funcs)).ToList() : Claims.Read();

    static bool IsInUnit(string unit, string prefix) => prefix == "" || unit == prefix || unit.StartsWith(prefix + "/");

    public static int ListFree(Options opt)
    {
        var funcs = Source.ReadAsmFuncs();
        var claimed = ReadAll(opt, funcs).Where(c => !c.IsStale).Select(c => c.Name).ToHashSet();
        // SDK and library code (lib/) only when --unit asks for it
        var free = funcs.Values.Where(f => !claimed.Contains(f.Name) && IsInUnit(f.Unit, opt.Unit) &&
                                           (opt.Unit != "" || !f.Unit.Split('/')[1].Equals("lib")) &&
                                           f.Words >= opt.MinWords && f.Words <= opt.MaxWords)
                               .OrderBy(f => f.Words).ThenBy(f => f.Unit, StringComparer.Ordinal).ThenBy(f => f.Name, StringComparer.Ordinal);
        foreach (var f in free)
            Console.WriteLine($"{f.Name}\t{f.Unit}\t{f.Words}\t{(f.Draft ? "draft" : "asm")}");
        return 0;
    }

    public static int List(Options opt)
    {
        var funcs = opt.Prs ? Source.ReadAsmFuncs() : [];
        foreach (var c in ReadAll(opt, funcs).Where(c => IsInUnit(c.Unit, opt.Unit) && (opt.By == "" || c.By == opt.By)))
        {
            var shown = c.IsStale ? c with { Note = c.Note == "" ? "stale" : $"stale; {c.Note}" } : c;
            Console.WriteLine(shown.ToLine());
        }
        return 0;
    }

    public static int Add(Options opt)
    {
        string who = opt.Positional[0];
        if (who.StartsWith("batch:") || who.Contains('\t'))
            throw new ArgumentException($"bad claimant {who}");
        var funcs = Source.ReadAsmFuncs();
        var claims = Claims.Read();
        int failed = 0;
        foreach (var name in opt.Positional.Skip(1))
        {
            var held = claims.FirstOrDefault(c => c.Name == name);
            string? why = !funcs.TryGetValue(name, out var f) ? "not a function in asm (in C, or unknown)" :
                          held is not null && held.By != who && !held.IsStale ? $"claimed by {held.By} on {held.Date}" : null;
            if (why is not null)
            {
                Console.Error.WriteLine($"{name}: {why}");
                failed++;
                continue;
            }
            claims.RemoveAll(c => c.Name == name);
            claims.Add(new Claim(name, f!.Unit, who, Claims.Today, opt.Note));
        }
        Claims.Write(claims);
        return failed == 0 ? 0 : 1;
    }

    public static int Drop(Options opt)
    {
        var claims = Claims.Read();
        int removed = claims.RemoveAll(c => opt.Positional.Contains(c.Name));
        Claims.Write(claims);
        Console.WriteLine($"{removed} claims removed");
        return 0;
    }

    /// The batch rows an agent is working on: todo or skip, or a draft a retest of the last 30 days made compile. A row
    /// pooled or propagated into a later batch is left to that batch; header-gap errors and NON_MATCHING drafts are free.
    public static int SetBatches(Options opt)
    {
        string batchesTsv = Path.Combine(opt.Work, "batches.tsv");
        if (!File.Exists(batchesTsv))
            throw new FileNotFoundException($"no {batchesTsv}");
        var funcs = Source.ReadAsmFuncs();
        string game = "is";    // batch matching plans IS functions only
        var latest = new Dictionary<string, Claim?>();
        var batches = new Dictionary<string, BatchResults>();
        foreach (var f in File.ReadLines(batchesTsv).Skip(1).Select(l => l.Split('\t')).Where(f => f.Length >= 5))
        {
            string id = f[0], name = f[1];
            if (!batches.TryGetValue(id, out var batch))
                batches[id] = batch = BatchResults.Read(Path.Combine(opt.Work, "batches", id), batchesTsv);
            var row = batch.Rows.GetValueOrDefault(name);
            if (row is not null && (row.Result.StartsWith("pooled") || row.Result.StartsWith("propagated")))
                continue;
            if (!funcs.ContainsKey(name))
                continue;
            string? date = batch.GetActiveDate(name, row);
            latest[name] = date is null ? null : new Claim(name, $"{game}/{f[4]}", $"batch:{id}", date, "");
        }
        var claims = Claims.Read();
        var others = claims.Where(c => !c.IsBatch).ToList();
        var taken = others.Where(c => !c.IsStale).Select(c => c.Name).ToHashSet();
        var active = latest.Values.OfType<Claim>().ToList();
        var mine = active.Where(c => !taken.Contains(c.Name)).ToList();
        Claims.Write(others.Concat(mine));
        Console.WriteLine($"{mine.Count} batch claims ({claims.Count(c => c.IsBatch)} before); {active.Count - mine.Count} left to other claims, " +
                          $"{latest.Count - active.Count} released (not active)");
        return 0;
    }

    /// --fix drops the claims of functions in C or unknown and a function's later claims, and corrects units.
    public static int Check(Options opt)
    {
        var funcs = Source.ReadAsmFuncs();
        var claims = Claims.Read();
        var kept = new List<Claim>();
        var seen = new HashSet<string>();
        int bad = 0;
        foreach (var c in claims)
        {
            funcs.TryGetValue(c.Name, out var f);
            string? why = f is null ? (Source.HasAsm(c.Unit, c.Name) ? "in C" : "unknown function")
                        : !seen.Add(c.Name) ? "claimed twice"
                        : f.Unit != c.Unit ? $"unit is {f.Unit}"
                        : !DateTime.TryParseExact(c.Date, "yyyy-MM-dd", CultureInfo.InvariantCulture, DateTimeStyles.None, out _) ? "bad date"
                        : c.By == "" || c.By.Contains(' ') ? "bad claimant" : null;
            if (why is not null)
            {
                Console.WriteLine($"{c.Name}\t{c.Unit}\t{c.By}\t{why}");
                bad++;
            }
            if (why is null || why.StartsWith("unit is") || why is "bad date" or "bad claimant")
                kept.Add(f is not null ? c with { Unit = f.Unit } : c);
        }
        if (opt.Fix)
            Claims.Write(kept);
        return bad == 0 ? 0 : 1;
    }
}
