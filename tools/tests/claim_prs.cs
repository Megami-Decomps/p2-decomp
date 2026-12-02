// Tests `claim list --prs` and `claim free --prs` against gh output fixtures: a fake gh on PATH serves `pr list` and
// `pr diff`. Run from the repo after configure: dotnet tools/tests/claim_prs.cs (exit 0 when every check passes).

using System.Diagnostics;

string root = Path.GetFullPath(Path.Combine(Path.GetDirectoryName(GetSourcePath())!, "..", ".."));
string claim = Path.Combine(root, "tools", "bin", "claim");
if (!File.Exists(claim))
{
    Console.Error.WriteLine($"no {claim}: run dotnet configure.cs");
    return 2;
}
string fix = Directory.CreateTempSubdirectory("claim_prs").FullName;
int failed = 0;
try
{
    // unclaimed asm functions of the current tree: A, B and D for PR 12, C for the stale PR 13
    var free = Run(claim, ["free"], "").Output.Split('\n', StringSplitOptions.RemoveEmptyEntries)
                                       .Select(l => l.Split('\t')).Where(f => f.Length == 4 && f[3] == "asm").Take(4).ToList();
    if (free.Count < 4)
        throw new InvalidOperationException("fewer than 4 free asm functions");
    var (a, b, c, d) = (free[0], free[1], free[2], free[3]);
    string today = DateTime.UtcNow.ToString("yyyy-MM-dd");

    File.WriteAllText(Path.Combine(fix, "gh"), """
        #!/bin/sh
        case "$1 $2" in
        "pr list") [ -f "$FIX/list.json" ] && cat "$FIX/list.json" || { echo "not logged in" >&2; exit 4; } ;;
        "pr diff") [ -f "$FIX/$3.diff" ] && cat "$FIX/$3.diff" || { echo "no diff" >&2; exit 1; } ;;
        *) exit 1 ;;
        esac
        """.Replace("\r", ""));
    if (!OperatingSystem.IsWindows())
        File.SetUnixFileMode(Path.Combine(fix, "gh"), UnixFileMode.UserRead | UnixFileMode.UserWrite | UnixFileMode.UserExecute);
    File.WriteAllText(Path.Combine(fix, "list.json"), $$"""
        [{"number":12,"author":{"login":"alice"},"updatedAt":"{{today}}T10:00:00Z"},
         {"number":13,"author":{"login":"bob"},"updatedAt":"2020-01-01T10:00:00Z"},
         {"number":14,"author":{"login":"carol"},"updatedAt":"{{today}}T10:00:00Z"}]
        """);
    File.WriteAllText(Path.Combine(fix, "12.diff"), $"""
        diff --git a/claims.tsv b/claims.tsv
        --- a/claims.tsv
        +++ b/claims.tsv
        @@ -1,1 +1,2 @@
        +name	unit	by	date	note
         name	unit	by	date	note
        +{string.Join('\t', b[0], b[1], "alice", today, "")}
        +{d[0]}	{d[1]}	alice	{today}
        diff --git a/src/{a[1]}.c b/src/{a[1]}.c
        --- a/src/{a[1]}.c
        +++ b/src/{a[1]}.c
        @@ -1,3 +1,3 @@
        -INCLUDE_ASM({a[0]});
        +void {a[0]}(void) {"{"}{"}"}
        diff --git a/docs/notes.md b/docs/notes.md
        -INCLUDE_ASM({c[0]});
        """.Replace("\r", "") + "\n");
    File.WriteAllText(Path.Combine(fix, "13.diff"), $"""
        diff --git a/src/{c[1]}.c b/src/{c[1]}.c
        -INCLUDE_ASM({c[0]});
        -INCLUDE_ASM(noSuchFunction);
        """.Replace("\r", "") + "\n");

    var list = Run(claim, ["list", "--prs"], fix).Output.Split('\n').Where(l => l.Contains("PR #")).ToHashSet();
    Check("list: PR 12 removes A's INCLUDE_ASM", list.Contains($"{a[0]}\t{a[1]}\talice\t{today}\tPR #12"));
    Check("list: PR 12 adds a claims.tsv row for B", list.Contains($"{b[0]}\t{b[1]}\talice\t{today}\tPR #12"));
    Check("list: and one for D without the empty note column", list.Contains($"{d[0]}\t{d[1]}\talice\t{today}\tPR #12"));
    Check("list: PR 13 is stale", list.Contains($"{c[0]}\t{c[1]}\tbob\t2020-01-01\tstale; PR #13"));
    Check("list: nothing else (header row, docs/, unknown function, PR 14 without a diff)", list.Count == 4);
    var byAlice = Run(claim, ["list", "--prs", "--by", "alice"], fix).Output.Split('\n').Count(l => l.Contains("PR #"));
    Check("list --by alice: 3 rows", byAlice == 3);

    var freeNames = Run(claim, ["free", "--prs"], fix).Output.Split('\n').Select(l => l.Split('\t')[0]).ToHashSet();
    Check("free: A, B and D claimed by PR 12", !freeNames.Contains(a[0]) && !freeNames.Contains(b[0]) && !freeNames.Contains(d[0]));
    Check("free: C free again (stale PR claim)", freeNames.Contains(c[0]));

    File.Delete(Path.Combine(fix, "list.json"));
    var (code, output) = Run(claim, ["free", "--prs"], fix);
    Check("free: gh failure exits 2 with the error", code == 2 && output.Contains("gh pr list failed") && output.Contains("not logged in"));
}
finally
{
    Directory.Delete(fix, true);
}
Console.WriteLine(failed == 0 ? "all checks pass" : $"{failed} checks fail");
return failed == 0 ? 0 : 1;

void Check(string what, bool ok)
{
    Console.WriteLine($"{(ok ? "ok  " : "FAIL")} {what}");
    if (!ok)
        failed++;
}

(int Code, string Output) Run(string file, string[] args, string ghDir)
{
    var start = new ProcessStartInfo(file, args) { RedirectStandardOutput = true, RedirectStandardError = true, WorkingDirectory = root };
    if (ghDir != "")
    {
        start.Environment["PATH"] = ghDir + ":" + Environment.GetEnvironmentVariable("PATH");
        start.Environment["FIX"] = ghDir;
    }
    using var p = Process.Start(start)!;
    var err = p.StandardError.ReadToEndAsync();
    string output = p.StandardOutput.ReadToEnd();
    p.WaitForExit();
    return (p.ExitCode, output + err.Result);
}

static string GetSourcePath([System.Runtime.CompilerServices.CallerFilePath] string path = "") => path;
