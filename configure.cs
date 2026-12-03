#!/usr/bin/env dotnet
// Set up and configure the Persona 2 PSP decomp (see README.md).
//
//     dotnet configure.cs [-- [is] [ep] [--no-split] [--force-split] [--clean] [--tools-only]]
//
// Creates .venv for splat and m2c, fetches the tools, splits the original binaries with splat (skipped when its
// inputs are unchanged) and writes build.ninja, the linker scripts and objdiff.json. --tools-only stops after the
// tools, before the original binaries are needed. For the maintainers' tools:
//     --split-only   fetch and check the tools and inputs and run the split, but write no build files
//     --info         print the compiler, the games and their unit starts as TSV
#:property InvariantGlobalization=true
#:property Optimize=true
#:property NoWarn=CA1416

using System.Collections.Concurrent;
using System.Diagnostics;
using System.Formats.Tar;
using System.IO.Compression;
using System.Security.Cryptography;
using System.Text;
using System.Text.RegularExpressions;

try
{
    return Configure.Run(args);
}
catch (ExitException e)
{
    Console.Error.WriteLine(e.Message);
    return 1;
}

record Game(string Id, string Serial, string Title, string PrxSha1, bool CUnits);    // CUnits: src/<game>/ holds a C file per unit; without it the units link from the split asm

record Download(string Url, string Sha256, (string Member, string Dest)[] Files);    // Member "" is the plain file

record Config(string Compiler, string? Dotnet);    // Compiler: fetched into tools/ unless $P2_TOOLCHAIN names a local install

record UnitOptions(bool Data, string Cflags);    // Data: the C file holds the unit's data too (INCLUDE_DATA)

record LinkPiece(string Kind, string Name, string Section, long Vram, string Source, string Obj);

record SplatSegment(long Vram, List<object> Subsegments);    // a subsegment is a Dictionary<string, object> or a List<object>

class ExitException(string message) : Exception(message);

static partial class Configure
{
    static readonly string Root = Path.GetDirectoryName((string)AppContext.GetData("EntryPointFilePath")!)!;
    static readonly string Venv = Path.Combine(Root, ".venv");
    static readonly string Tools = Path.Combine(Root, "tools");
    static readonly string ToolsBin = Path.Combine(Tools, "bin");
    static readonly string DotnetSettings = Path.Combine(Tools, "Directory.Build.props");    // build settings of every tools/*.cs

    const string SplitVersion = "6";    // bump when the split post-processing below changes

    static readonly Dictionary<string, Game> Games = new()
    {
        ["is"] = new("is", "NPJH50329", "Persona 2: Innocent Sin", "373b32c034f2efd4f302cc4e19ab2a305924f070", true),
        ["ep"] = new("ep", "ULJM06081", "Persona 2: Eternal Punishment", "8dddf1dd8d56b328523aa18c8288bfbe11d588cd", false),
    };

    static readonly Download[] Downloads =
    [
        new("https://github.com/ninja-build/ninja/releases/download/v1.12.1/ninja-linux.zip",
            "6f98805688d19672bd699fbbfa2c2cf0fc054ac3df1f0e6a47664d963d530255", [("ninja", "bin/ninja")]),
        new("https://github.com/encounter/objdiff/releases/download/v3.8.3/objdiff-cli-linux-x86_64",
            "e823ae932a56c68dcd86b68d12f2268c953e0c027402162c8a6dfa6a00d65008", [("", "bin/objdiff-cli")]),
        // pspdev binutils 2.44 with Allegrex and VFPU support; only the binutils are kept.
        new("https://github.com/pspdev/pspdev/releases/download/v20261001/pspdev-ubuntu-latest-x86_64.tar.gz",
            "a86efe624e770005290919617859e9df24bd8fcd3e364f4587f23ec7364b0acd",
            [.. new[] { "as", "ld", "objcopy", "objdump", "readelf", "nm" }.Select(t => ($"pspdev/bin/psp-{t}", $"bin/psp-{t}"))]),
    ];

    const string CompilerLibexec = "psp-gcc-4.0.4a/libexec/gcc/psp/4.0.4";
    static readonly Download[] CompilerDownloads =
    [
        new("https://github.com/tge-was-taken/psp-gcc-4.0.4a/releases/download/v4.0.4b/psp-gcc-4.0.4a.tar.xz",
            "6603e3240ec2bdc1c613543b63a70c8cd17bb7c4bcce81850b13a3f5cda56520",
            [("psp-gcc-4.0.4a/bin/psp-gcc", "psp-gcc-4.0.4a/bin/psp-gcc"), ($"{CompilerLibexec}/cc1", $"{CompilerLibexec}/cc1")]),
        // Sony binutils 2.14 assembler, run by the driver through AsWrapper
        new("https://github.com/decompme/compilers/releases/download/compilers/psp-gcc-1.3.1.tar.gz",
            "788b6d2c0ed920da6b1e5a350d23dd7ea05820526e23f9b5b967b3b238ea2e2e",
            [("./psp/bin/as", $"{CompilerLibexec}/sony-as")]),
    ];
    // binutils 2.14 does not know the -mno-pdr option the GCC 4.x driver passes
    const string AsWrapper = """
        #!/bin/sh
        for a; do shift; [ "$a" = -mno-pdr ] || set -- "$@" "$a"; done
        exec "$(dirname "$0")/sony-as" "$@"

        """;

    public static int Run(string[] args)
    {
        bool noSplit = false, forceSplit = false, clean = false, splitOnly = false, info = false, toolsOnly = false;
        var ids = new List<string>();
        foreach (var arg in args)
        {
            switch (arg)
            {
                case "--no-split": noSplit = true; break;
                case "--force-split": forceSplit = true; break;
                case "--clean": clean = true; break;
                case "--split-only": splitOnly = true; break;
                case "--info": info = true; break;
                case "--tools-only": toolsOnly = true; break;
                case "-h" or "--help":
                    Console.WriteLine("usage: dotnet configure.cs -- [is] [ep] [--no-split] [--force-split] [--clean] [--split-only] [--info] [--tools-only]");
                    return 0;
                default:
                    if (!Games.ContainsKey(arg))
                        throw new ExitException($"configure: unknown game or option {arg}");
                    ids.Add(arg);
                    break;
            }
        }
        var games = ids.Count > 0 ? ids.Select(g => Games[g]).ToList() : Games.Values.ToList();
        var cfg = ReadConfig();
        if (info)
        {
            WriteInfo(cfg, games);
            return 0;
        }
        if (clean)
            foreach (var d in new[] { "asm", "build" })
                if (Directory.Exists(Path.Combine(Root, d)))
                    Directory.Delete(Path.Combine(Root, d), true);
        FetchTools(Downloads);
        FetchCompiler(cfg);
        PublishDotnetTools(cfg);
        if (toolsOnly)
            return 0;
        CheckInputs(games);
        UseVenv();
        if (!noSplit)
            RunSplits(games, forceSplit);
        if (splitOnly)
            return 0;
        foreach (var game in games.Where(g => g.CUnits))
            WriteCSources(game, ReadUnitOptions(game));
        WriteNinja(cfg, games, ids);
        WriteObjdiff(games);
        if (!File.Exists(cfg.Compiler))
            Console.WriteLine($"note: no compiler at {cfg.Compiler}; asm builds, C does not. See README.md, Compiler.");
        Console.WriteLine($"configured {string.Join(' ', games.Select(g => g.Id))}; run ninja");
        return 0;
    }

    static Config ReadConfig()
    {
        string compiler = Path.Combine(Tools, "psp-gcc-4.0.4a", "bin", "psp-gcc");
        if (Environment.GetEnvironmentVariable("P2_TOOLCHAIN") is string toolchain)
        {
            if (toolchain == "~" || toolchain.StartsWith("~/"))
                toolchain = Environment.GetFolderPath(Environment.SpecialFolder.UserProfile) + toolchain[1..];
            compiler = Path.Combine(toolchain, "gcc404c-inv", "psp-gcc-4.0.4a", "bin", "psp-gcc");
        }
        string? dotnet = Environment.GetEnvironmentVariable("DOTNET_ROOT") is string dotnetRoot
            ? Path.Combine(dotnetRoot, "dotnet") : FindOnPath("dotnet");
        return new Config(compiler, dotnet);
    }

    static string? FindOnPath(string name)
    {
        foreach (var dir in (Environment.GetEnvironmentVariable("PATH") ?? "").Split(':', StringSplitOptions.RemoveEmptyEntries))
        {
            var path = Path.Combine(dir, name);
            if (File.Exists(path) && (File.GetUnixFileMode(path) & UnixFileMode.UserExecute) != 0)
                return path;
        }
        return null;
    }

    static string GetRelativePath(string path) => Path.GetRelativePath(Root, path);

    static bool IsUnder(string path, string dir) => Path.GetFullPath(path).StartsWith(Path.GetFullPath(dir) + "/");

    /// The compiler, and per game its id, serial, title and include flags, then its units and their text starts.
    static void WriteInfo(Config cfg, List<Game> games)
    {
        var output = new StringBuilder();
        output.Append($"compiler\t{cfg.Compiler}\n");
        foreach (var game in games)
            output.Append($"game\t{game.Id}\t{game.Serial}\t{game.Title}\t{string.Join(' ', GetIncludeFlags(game))}\n");
        foreach (var game in games.Where(g => File.Exists(Path.Combine(Root, "config", g.Id, "splat.yaml"))))
            foreach (var (unit, start) in ReadUnitStarts(game))
                output.Append($"unit\t{game.Id}\t{unit}\t{start:x8}\n");
        Console.Out.Write(output);
    }

    // Setup: tools

    static void FetchTools(Download[] downloads)
    {
        foreach (var dl in downloads)
        {
            if (dl.Files.All(f => File.Exists(Path.Combine(Tools, f.Dest))))
                continue;
            Console.WriteLine($"fetch {dl.Url}");
            byte[] data;
            using (var http = new HttpClient())
                data = http.GetByteArrayAsync(dl.Url).GetAwaiter().GetResult();
            if (Convert.ToHexStringLower(SHA256.HashData(data)) != dl.Sha256)
                throw new ExitException($"{nameof(FetchTools)}: sha256 mismatch for {dl.Url}");
            var members = ReadMembers(dl.Url, data, dl.Files.Select(f => f.Member).ToList());
            foreach (var (member, dest) in dl.Files)
            {
                var path = Path.Combine(Tools, dest);
                Directory.CreateDirectory(Path.GetDirectoryName(path)!);
                File.WriteAllBytes(path, members[member]);
                File.SetUnixFileMode(path, (UnixFileMode)0b111_101_101);
            }
        }
    }

    /// The contents of the given members of a zip or tar (gzip or xz) archive; "" is the data itself.
    static Dictionary<string, byte[]> ReadMembers(string url, byte[] data, List<string> names)
    {
        var found = new Dictionary<string, byte[]>();
        if (names.Remove(""))
            found[""] = data;
        if (names.Count == 0)
            return found;
        if (url.EndsWith(".zip"))
        {
            using var zip = new ZipArchive(new MemoryStream(data));
            foreach (var name in names)
            {
                var entry = zip.GetEntry(name) ?? throw new ExitException($"{nameof(ReadMembers)}: no {name} in {url}");
                using var stream = entry.Open();
                var bytes = new MemoryStream();
                stream.CopyTo(bytes);
                found[name] = bytes.ToArray();
            }
            return found;
        }
        // a link member reads as its target
        var wanted = names.ToDictionary(n => n, n => n);
        for (int pass = 0; pass < 8 && names.Any(n => !found.ContainsKey(n)); pass++)
        {
            var targets = new HashSet<string>(wanted.Values);
            var contents = new Dictionary<string, byte[]>();
            var links = new Dictionary<string, string>();
            using (var tar = new TarReader(OpenTar(url, data)))
                for (TarEntry? entry; (entry = tar.GetNextEntry()) != null;)
                {
                    if (!targets.Contains(entry.Name))
                        continue;
                    if (entry.EntryType is TarEntryType.SymbolicLink)
                        links[entry.Name] = Path.Combine(Path.GetDirectoryName(entry.Name)!, entry.LinkName);
                    else if (entry.EntryType is TarEntryType.HardLink)
                        links[entry.Name] = entry.LinkName;
                    else if (entry.DataStream is Stream stream)
                    {
                        var bytes = new MemoryStream();
                        stream.CopyTo(bytes);
                        contents[entry.Name] = bytes.ToArray();
                    }
                }
            foreach (var (name, target) in wanted.Where(w => !found.ContainsKey(w.Key)).ToList())
            {
                if (contents.TryGetValue(target, out var bytes))
                    found[name] = bytes;
                else if (links.TryGetValue(target, out var link))
                    wanted[name] = link;
                else
                    throw new ExitException($"{nameof(ReadMembers)}: no {name} in {url}");
            }
        }
        return found;
    }

    static Stream OpenTar(string url, byte[] data)
    {
        if (data.Length > 2 && data[0] == 0x1F && data[1] == 0x8B)
            return new GZipStream(new MemoryStream(data), CompressionMode.Decompress);
        if (!url.EndsWith(".xz"))
            return new MemoryStream(data);
        // .NET has no xz decoder
        var xz = Process.Start(new ProcessStartInfo("xz", ["-dc"])
        {
            RedirectStandardInput = true,
            RedirectStandardOutput = true,
        }) ?? throw new ExitException($"{nameof(OpenTar)}: cannot run xz");
        var feed = Task.Run(() =>
        {
            xz.StandardInput.BaseStream.Write(data);
            xz.StandardInput.Close();
        });
        var output = new MemoryStream();
        xz.StandardOutput.BaseStream.CopyTo(output);
        feed.Wait();
        xz.WaitForExit();
        if (xz.ExitCode != 0)
            throw new ExitException($"{nameof(OpenTar)}: xz failed on {url}");
        output.Position = 0;
        return output;
    }

    static void FetchCompiler(Config cfg)
    {
        if (!IsUnder(cfg.Compiler, Tools))
            return;
        FetchTools(CompilerDownloads);
        var wrapper = Path.Combine(Tools, CompilerLibexec, "as");
        WriteIfChanged(wrapper, AsWrapper);
        File.SetUnixFileMode(wrapper, (UnixFileMode)0b111_101_101);
    }

    static List<string> GetDotnetTools() =>
        Directory.GetFiles(Tools, "*.cs").Order(StringComparer.Ordinal).ToList();

    /// tools/bin/<name> for each tools/<name>.cs (a .NET file-based app), published native when missing or
    /// older than its source or the shared settings.
    static void PublishDotnetTools(Config cfg)
    {
        foreach (var source in GetDotnetTools())
        {
            var binary = Path.Combine(ToolsBin, Path.GetFileNameWithoutExtension(source));
            var newest = new[] { File.GetLastWriteTimeUtc(source), File.GetLastWriteTimeUtc(DotnetSettings) }.Max();
            if (File.Exists(binary) && File.GetLastWriteTimeUtc(binary) >= newest)
                continue;
            if (cfg.Dotnet is null)
                throw new ExitException($"{nameof(PublishDotnetTools)}: {GetRelativePath(source)} needs the .NET 11 SDK " +
                                        "(dotnet on PATH or $DOTNET_ROOT)");
            Console.WriteLine($"publish {GetRelativePath(source)}");
            var start = new ProcessStartInfo(cfg.Dotnet, ["publish", source, "-o", ToolsBin, "-v", "q"])
            {
                WorkingDirectory = Root,
                RedirectStandardOutput = true,
            };
            start.Environment["DOTNET_CLI_TELEMETRY_OPTOUT"] = "1";
            start.Environment["DOTNET_NOLOGO"] = "1";
            RunProcess(start, $"{nameof(PublishDotnetTools)}: dotnet publish {GetRelativePath(source)}");
            File.SetLastWriteTimeUtc(binary, DateTime.UtcNow);    // publish copies a cached build with its old mtime
        }
    }

    static void RunProcess(ProcessStartInfo start, string what)
    {
        using var process = Process.Start(start) ?? throw new ExitException($"{what}: cannot start");
        if (start.RedirectStandardOutput)
            process.StandardOutput.ReadToEnd();
        process.WaitForExit();
        if (process.ExitCode != 0)
            throw new ExitException($"{what} failed with exit code {process.ExitCode}");
    }

    /// Check each original PRX and write build/<game>/target.bin, its image relocated to the link address.
    static void CheckInputs(List<Game> games)
    {
        foreach (var game in games)
        {
            var prx = Path.Combine(Root, "orig", game.Id, "EBOOT.elf");
            if (!File.Exists(prx))
                throw new ExitException($"missing {GetRelativePath(prx)}: put the decrypted EBOOT.BIN of {game.Serial} there");
            if (Convert.ToHexStringLower(SHA1.HashData(File.ReadAllBytes(prx))) != game.PrxSha1)
                throw new ExitException($"{GetRelativePath(prx)}: sha1 differs from {game.PrxSha1}");
            var target = Path.Combine(Root, "build", game.Id, "target.bin");
            if (!File.Exists(target))
            {
                Directory.CreateDirectory(Path.GetDirectoryName(target)!);
                RunProcess(new ProcessStartInfo(Path.Combine(ToolsBin, "prx"), ["relocate", prx, target]), "prx relocate");
            }
        }
    }

    // Split

    // rabbitizer prints these VFPU forms in a syntax GNU as rejects; they are written as raw words.
    [GeneratedRegex(@"^(\s*/\* \w+ \w+ (\w{8}) \*/\s+)(vrot\.\w|vpfxd|vsync2)\b(.*)$", RegexOptions.Multiline)]
    private static partial Regex RawWordOp();
    // The same for what Sony as 2.14, which assembles C units, does not know.
    [GeneratedRegex(@"^(\s*/\* \w+ \w+ (\w{8}) \*/\s+)(vuc2ifs)\b(.*)$", RegexOptions.Multiline)]
    private static partial Regex SonyAsRawWordOp();
    // MIPS as aligns .half/.word/.double data to their size, but the original data has unaligned symbols
    // and pieces. ".align 0" turns that off until the next section directive.
    [GeneratedRegex(@"^(\.section \S+, ""[^x""]*"")$", RegexOptions.Multiline)]
    private static partial Regex DataSection();
    // spimdisasm's GCC profile puts ".align 3" before jump tables, but PSP GCC aligns them to 4. Without
    // explicit symbol alignments, an ".align 3" not before a double is a jump table's.
    [GeneratedRegex(@"^\.align 3\n(?=nonmatching (\S+)\n\ndlabel \1\n\s*/\* [^*]*\*/ (?!\.double ))", RegexOptions.Multiline)]
    private static partial Regex JumpTableAlign();

    static string GetSplitDigest(Game game)
    {
        using var digest = IncrementalHash.CreateHash(HashAlgorithmName.SHA1);
        digest.AppendData(Encoding.ASCII.GetBytes(SplitVersion));
        foreach (var name in new[] { "splat.yaml", "symbol_addrs.txt", "reloc_addrs.txt" })
        {
            var path = Path.Combine(Root, "config", game.Id, name);
            if (File.Exists(path))
                digest.AppendData(File.ReadAllBytes(path));
        }
        return Convert.ToHexStringLower(digest.GetHashAndReset());
    }

    /// Run splat on one game with its output in build/<game>/split.log, then fix up the asm.
    static void SplitGame(Game game)
    {
        var python = Path.Combine(Venv, "bin", "python");
        var log = Path.Combine("build", game.Id, "split.log");
        var start = new ProcessStartInfo("/bin/sh", ["-c", "exec \"$0\" -m splat split \"$1\" >\"$2\" 2>&1",
                                                     python, $"config/{game.Id}/splat.yaml", log])
        {
            WorkingDirectory = Root,
        };
        using (var process = Process.Start(start)!)
        {
            process.WaitForExit();
            if (process.ExitCode != 0)
                throw new ExitException($"split {game.Id} failed, see {log}");
        }
        List<string> units = game.CUnits ? ReadUnits(game) : [];
        var unitIndex = new Dictionary<string, int>();
        for (int i = 0; i < units.Count; i++)
            unitIndex[Path.Combine(Root, "asm", game.Id, units[i] + ".s")] = i;
        var unitFuncs = new string?[units.Count];
        var files = Directory.GetFiles(Path.Combine(Root, "asm", game.Id), "*.s", SearchOption.AllDirectories);
        Parallel.ForEach(files, path =>
        {
            var text = JumpTableAlign().Replace(ReadText(path), "");
            text = DataSection().Replace(RawWordOp().Replace(text, WriteRawWord), "$1\n.align 0");
            File.WriteAllText(path, text);
            if (unitIndex.TryGetValue(path, out int i))
                unitFuncs[i] = WriteUnitParts(game, units[i], text);
        });
        if (!game.CUnits)
            return;
        var index = new StringBuilder();
        for (int i = 0; i < units.Count; i++)
            index.Append(unitFuncs[i] ?? throw new ExitException($"{nameof(SplitGame)}: no asm/{game.Id}/{units[i]}.s"))
                 .Append('\n');
        File.WriteAllText(Path.Combine(Root, "build", game.Id, "unit_functions.txt"), index.ToString());
    }

    /// One file per function for INCLUDE_ASM and <unit>.data.s with the data sections; returns the unit's
    /// line of build/<game>/unit_functions.txt (the unit and its functions).
    static string WriteUnitParts(Game game, string unit, string text)
    {
        var (prefix, funcs, data) = SplitUnitText(text);
        var asmDir = Path.Combine(Root, GetFuncAsmDir(game, unit));
        Directory.CreateDirectory(asmDir);
        foreach (var (func, asm) in funcs)
            File.WriteAllText(Path.Combine(asmDir, func + ".s"), FormatSonyAsm(asm));
        if (data.Count > 0)
            File.WriteAllText(Path.Combine(Root, "asm", game.Id, unit + ".data.s"), prefix + string.Concat(data));
        return string.Join(' ', funcs.Keys.Prepend(unit));
    }

    static string WriteRawWord(Match m)
    {
        uint word = Convert.ToUInt32(m.Groups[2].Value, 16);
        word = (word >> 24) | ((word >> 8) & 0xFF00) | ((word << 8) & 0xFF0000) | (word << 24);
        return $"{m.Groups[1].Value}.word 0x{word:X8} /* {m.Groups[3].Value}{m.Groups[4].Value.TrimEnd()} */";
    }

    /// The file's text with \r\n and \r read as \n.
    static string ReadText(string path)
    {
        var text = File.ReadAllText(path);
        return text.Contains('\r') ? text.Replace("\r\n", "\n").Replace('\r', '\n') : text;
    }

    static Dictionary<string, (string Digest, DateTime Mtime)> SnapshotFiles(string dir)
    {
        var snapshot = new ConcurrentDictionary<string, (string, DateTime)>();
        if (Directory.Exists(dir))
            Parallel.ForEach(Directory.GetFiles(dir, "*", SearchOption.AllDirectories), path =>
                snapshot[path] = (Convert.ToHexString(SHA1.HashData(File.ReadAllBytes(path))), File.GetLastWriteTimeUtc(path)));
        return new(snapshot);
    }

    /// Keep the old mtime of files the split rewrote with the same content, so ninja skips them. A unit's
    /// .s stands for its per-function files in the build, so it keeps its mtime only if they are unchanged.
    static void RestoreUnchangedTimes(Dictionary<string, (string Digest, DateTime Mtime)> snapshot, List<Game> games)
    {
        var current = new Dictionary<string, string>();
        foreach (var game in games)
            foreach (var (path, (digest, _)) in SnapshotFiles(Path.Combine(Root, "asm", game.Id)))
                current[path] = digest;
        var changed = current.Where(p => !snapshot.TryGetValue(p.Key, out var old) || old.Digest != p.Value)
                             .Select(p => p.Key).ToHashSet();
        foreach (var path in changed.ToList())
            if (path.Split('/').Contains("nonmatchings"))
                changed.Add(ReplaceFirst(Path.GetDirectoryName(path)!, "/nonmatchings/", "/") + ".s");
        foreach (var (path, (_, mtime)) in snapshot)
            if (current.ContainsKey(path) && !changed.Contains(path))
                File.SetLastWriteTimeUtc(path, mtime);
    }

    static string ReplaceFirst(string text, string old, string replacement)
    {
        int at = text.IndexOf(old, StringComparison.Ordinal);
        return at < 0 ? text : text[..at] + replacement + text[(at + old.Length)..];
    }

    /// Creates .venv, and installs requirements.txt when it differs from the copy the last install left there.
    static void UseVenv()
    {
        var python = Path.Combine(Venv, "bin", "python");
        string requirements = Path.Combine(Root, "requirements.txt"), installed = Path.Combine(Venv, "requirements.txt");
        if (File.Exists(python) && File.Exists(installed) && File.ReadAllText(installed) == File.ReadAllText(requirements))
            return;
        if (!File.Exists(python))
            RunProcess(new ProcessStartInfo("python3", ["-m", "venv", Venv]), "python3 -m venv");
        RunProcess(new ProcessStartInfo(python, ["-m", "pip", "install", "-q", "-r", requirements]), "pip install");
        File.Copy(requirements, installed, true);
    }

    static void RunSplits(List<Game> games, bool force)
    {
        var todo = games.Where(g =>
        {
            var stamp = Path.Combine(Root, "build", g.Id, "split.stamp");
            return force || !File.Exists(stamp) || File.ReadAllText(stamp) != GetSplitDigest(g);
        }).ToList();
        if (todo.Count == 0)
            return;
        var snapshot = new Dictionary<string, (string Digest, DateTime Mtime)>();
        foreach (var game in todo)
        {
            var asm = Path.Combine(Root, "asm", game.Id);
            foreach (var (path, entry) in SnapshotFiles(asm))
                snapshot[path] = entry;
            if (Directory.Exists(asm))
                Directory.Delete(asm, true);
        }
        Console.WriteLine($"split {string.Join(' ', todo.Select(g => g.Id))}");
        var tasks = todo.Select(g => Task.Run(() => SplitGame(g))).ToList();
        foreach (var (game, task) in todo.Zip(tasks))
        {
            try
            {
                task.Wait();
            }
            catch (AggregateException e) when (e.InnerException is not ExitException)
            {
                throw new ExitException($"split {game.Id} failed: {e.InnerException}");
            }
            catch (AggregateException e)
            {
                throw e.InnerException!;
            }
        }
        RestoreUnchangedTimes(snapshot, todo);
        foreach (var game in todo)
            File.WriteAllText(Path.Combine(Root, "build", game.Id, "split.stamp"), GetSplitDigest(game));
    }

    // C units and headers

    const string Cflags = "-O2 -G0 -mpreferred-stack-boundary=4 -fno-unit-at-a-time -fgcse-after-reload";
    static readonly UnitOptions NoOptions = new(false, Cflags);
    // Sony as 2.14 knows only numbered GPRs.
    static readonly string[] GprNames =
        "zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra".Split(' ');
    [GeneratedRegex(@"\$(zero|at|v0|v1|a0|a1|a2|a3|t0|t1|t2|t3|t4|t5|t6|t7|s0|s1|s2|s3|s4|s5|s6|s7|t8|t9|k0|k1|gp|sp|fp|ra)\b")]
    private static partial Regex Gpr();
    // The split's ".align 3" before doubles fall on aligned addresses, but Sony as pads a section's size
    // to its alignment, which would grow the piece.
    [GeneratedRegex(@"^\.align 3\n", RegexOptions.Multiline)]
    private static partial Regex DoubleAlign();
    [GeneratedRegex(@"^(#include ""include_asm.h""|INCLUDE_(ASM|DATA)\(\w+\);)?$")]
    private static partial Regex StubLine();
    [GeneratedRegex(@"^(?=\.section )", RegexOptions.Multiline)]
    private static partial Regex SectionStart();
    [GeneratedRegex(@"^(?=nonmatching )", RegexOptions.Multiline)]
    private static partial Regex NonmatchingStart();
    [GeneratedRegex(@"[\w.]+")]
    private static partial Regex Word();

    static string GetFuncAsmDir(Game game, string name) => $"asm/{game.Id}/nonmatchings/{name}";

    static List<string> GetIncludeFlags(Game game) =>
        game.Id == "ep" ? ["-Iinclude", $"-Iinclude/{game.Id}", "-DP2_EP"] : ["-Iinclude", $"-Iinclude/{game.Id}"];

    /// text cut before each match of a zero-width pattern.
    static List<string> SplitBefore(Regex pattern, string text)
    {
        var parts = new List<string>();
        int last = 0;
        foreach (Match m in pattern.Matches(text))
        {
            parts.Add(text[last..m.Index]);
            last = m.Index;
        }
        parts.Add(text[last..]);
        return parts;
    }

    /// (prefix, {function: asm}, [data section asm]) of a unit's .s; prefix is the text before the first section.
    static (string Prefix, OrderedDictionary<string, string> Funcs, List<string> Data) SplitUnitText(string text)
    {
        var parts = SplitBefore(SectionStart(), text);
        var funcs = new OrderedDictionary<string, string>();
        var data = new List<string>();
        foreach (var part in parts.Skip(1))
        {
            if (!part.StartsWith(".section .text", StringComparison.Ordinal))
            {
                data.Add(part);
                continue;
            }
            var body = part[(part.IndexOf('\n') + 1)..];
            var blocks = SplitBefore(NonmatchingStart(), body);
            for (int i = 1; i < blocks.Count; i++)
                funcs[GetBlockName(blocks[i])] = i == 1 ? blocks[0] + blocks[1] : blocks[i];
        }
        return (parts[0], funcs, data);
    }

    static string GetBlockName(string block) =>
        block.Split((char[]?)null, 3, StringSplitOptions.RemoveEmptyEntries)[1].TrimEnd(',');

    static string FormatSonyAsm(string asm) =>
        SonyAsRawWordOp().Replace(Gpr().Replace(asm, m => "$" + Array.IndexOf(GprNames, m.Groups[1].Value)), WriteRawWord);

    /// [(item, asm)] of a unit's data sections; each item's asm switches to its section and back, so the
    /// C file can include it at any point.
    static List<(string Item, string Asm)> SplitDataItems(List<string> data)
    {
        var items = new List<(string, string)>();
        foreach (var part in data)
        {
            int eol = part.IndexOf('\n');
            string section = part[..eol], body = part[(eol + 1)..];
            foreach (var block in SplitBefore(NonmatchingStart(), body).Skip(1))
                items.Add((GetBlockName(block), $"{section}\n.align 0\n{DoubleAlign().Replace(block, "").TrimEnd()}\n.previous\n"));
        }
        return items;
    }

    /// Index of the function each data item is included before: the first function that uses it, kept
    /// in address order per section (GCC writes each section in source order).
    static Dictionary<string, int> GetItemSlots(OrderedDictionary<string, string> funcs, List<(string Item, string Asm)> items)
    {
        var firstUse = new Dictionary<string, int>();
        int i = 0;
        foreach (var text in funcs.Values)
        {
            foreach (Match m in Word().Matches(text))
                firstUse.TryAdd(m.Value, i);
            i++;
        }
        var slots = new Dictionary<string, int>();
        var last = new Dictionary<string, int>();
        foreach (var (item, asm) in items)
        {
            var section = asm[..asm.IndexOf('\n')];
            slots[item] = last[section] = Math.Max(firstUse.GetValueOrDefault(item), last.GetValueOrDefault(section));
        }
        return slots;
    }

    static string FormatCStub(IEnumerable<string> funcs, List<(string Item, string Asm)>? items = null,
                              Dictionary<string, int>? slots = null)
    {
        var lines = new StringBuilder("#include \"include_asm.h\"\n\n");
        int i = 0;
        foreach (var func in funcs)
        {
            foreach (var (item, _) in items ?? [])
                if (slots![item] == i)
                    lines.Append($"INCLUDE_DATA({item});\n");
            lines.Append($"INCLUDE_ASM({func});\n");
            i++;
        }
        return lines.ToString();
    }

    static List<string> SplitLines(string text)
    {
        var lines = text.Split('\n').ToList();
        if (lines[^1] == "")
            lines.RemoveAt(lines.Count - 1);
        return lines;
    }

    static bool IsCStub(string text) => SplitLines(text).All(line => StubLine().IsMatch(line));

    /// A data unit's per-item asm for INCLUDE_DATA; returns its stub.
    static string WriteDataItems(Game game, string unit)
    {
        var (_, funcs, data) = SplitUnitText(ReadText(Path.Combine(Root, "asm", game.Id, unit + ".s")));
        var items = SplitDataItems(data);
        foreach (var (item, asm) in items)
            WriteIfChanged(Path.Combine(Root, GetFuncAsmDir(game, unit), item + ".s"), asm);
        return FormatCStub(funcs.Keys, items, GetItemSlots(funcs, items));
    }

    /// src/<game>/<unit>.c for every unit. configure writes a missing file and keeps a stub (only
    /// INCLUDE_ASM and INCLUDE_DATA lines) in step with the split; a stub of a unit gone is deleted.
    /// Stubs include include_asm.h, not common.h: the type headers take 40 ms of a 46 ms compile.
    static void WriteCSources(Game game, Dictionary<string, UnitOptions> options)
    {
        var src = Path.Combine(Root, "src", game.Id);
        var units = new Dictionary<string, string[]>();
        foreach (var line in SplitLines(ReadText(Path.Combine(Root, "build", game.Id, "unit_functions.txt"))))
        {
            var words = line.Split(' ', StringSplitOptions.RemoveEmptyEntries);
            units[words[0]] = words[1..];
        }
        foreach (var (unit, funcs) in units)
        {
            var path = Path.Combine(src, unit + ".c");
            string? text = File.Exists(path) ? ReadText(path) : null;
            bool data = options.GetValueOrDefault(unit, NoOptions).Data;
            if (text is null || IsCStub(text))
            {
                var stub = data ? WriteDataItems(game, unit) : FormatCStub(funcs);
                if (text != stub)
                {
                    Directory.CreateDirectory(Path.GetDirectoryName(path)!);
                    File.WriteAllText(path, stub);
                }
            }
            else if (data)
                WriteDataItems(game, unit);
        }
        var kept = new List<string>();
        foreach (var path in Directory.Exists(src) ? Directory.GetFiles(src, "*.c", SearchOption.AllDirectories) : [])
        {
            if (units.ContainsKey(Path.GetRelativePath(src, path)[..^2]))
                continue;
            if (!IsCStub(ReadText(path)))
            {
                kept.Add(GetRelativePath(path));
                continue;
            }
            DeleteFile(src, path);
        }
        if (kept.Count > 0)
            throw new ExitException($"{nameof(WriteCSources)}: no unit for {string.Join(' ', kept)}; move the code to a unit");
    }

    /// Delete path and the directories under root it leaves empty.
    static void DeleteFile(string root, string path)
    {
        File.Delete(path);
        for (var dir = Path.GetDirectoryName(path)!; dir != root && IsUnder(dir, root); dir = Path.GetDirectoryName(dir)!)
        {
            if (Directory.EnumerateFileSystemEntries(dir).Any())
                break;
            Directory.Delete(dir);
        }
    }

    // Build files

    // Input sections that the original link merged into another output section.
    static readonly Dictionary<string, string> OutputSections = new() { [".rodata.cst4"] = ".rodata", [".rodata.str1.4"] = ".rodata" };
    static readonly Dictionary<string, string> DefaultSection = new()
    {
        ["asm"] = ".text", ["asmtu"] = ".text", ["data"] = ".data", ["rodata"] = ".rodata", ["bss"] = ".bss",
    };

    /// config/<game>/unit_options.txt: <unit> [data] [compiler flags] per line.
    static Dictionary<string, UnitOptions> ReadUnitOptions(Game game)
    {
        var path = Path.Combine(Root, "config", game.Id, "unit_options.txt");
        var options = new Dictionary<string, UnitOptions>();
        foreach (var line in File.Exists(path) ? SplitLines(ReadText(path)) : [])
        {
            var words = line.Split('#')[0].Split((char[]?)null, StringSplitOptions.RemoveEmptyEntries);
            if (words.Length == 0)
                continue;
            bool data = words.Length > 1 && words[1] == "data";
            var flags = string.Join(' ', words.Skip(data ? 2 : 1));
            options[words[0]] = new UnitOptions(data, flags == "" ? Cflags : flags);
        }
        return options;
    }

    static readonly Dictionary<string, (string Text, SplatSegment Segment)> SplatCache = new();

    /// The first segment of config/<game>/splat.yaml, which the maintainers' export writes in a fixed form.
    static SplatSegment ReadSplatSegment(Game game)
    {
        var text = File.ReadAllText(Path.Combine(Root, "config", game.Id, "splat.yaml"));
        if (SplatCache.TryGetValue(game.Id, out var cached) && cached.Text == text)
            return cached.Segment;
        var segment = ParseSplatSegment(text, $"config/{game.Id}/splat.yaml");
        SplatCache[game.Id] = (text, segment);
        return segment;
    }

    static SplatSegment ParseSplatSegment(string text, string name)
    {
        var lines = text.Replace("\r\n", "\n").Split('\n');
        int i = Array.IndexOf(lines, "segments:");
        if (i < 0 || i + 1 >= lines.Length || !lines[i + 1].StartsWith("  - "))
            throw new ExitException($"{nameof(ParseSplatSegment)}: {name}: no segments");
        var fields = new Dictionary<string, object>();
        var subsegments = new List<object>();
        AddField(fields, lines[++i][4..]);
        for (i++; i < lines.Length; i++)
        {
            var line = lines[i];
            if (line.TrimStart().StartsWith('#') || line.Trim() == "")
                continue;
            if (!line.StartsWith("    "))
                break;
            if (line.StartsWith("    subsegments:"))
                continue;
            if (!line.StartsWith("      - "))
            {
                AddField(fields, line[4..]);
                continue;
            }
            var item = line[8..].Trim();
            if (item.StartsWith('{') && item.EndsWith('}'))
            {
                var sub = new Dictionary<string, object>();
                foreach (var field in item[1..^1].Split(','))
                    AddField(sub, field.Trim());
                subsegments.Add(sub);
            }
            else if (item.StartsWith('[') && item.EndsWith(']'))
            {
                subsegments.Add(item[1..^1].Split(',').Select(v => ParseScalar(v.Trim())).ToList());
            }
            else
                throw new ExitException($"{nameof(ParseSplatSegment)}: {name}:{i + 1}: cannot read {line}");
        }
        if (fields.GetValueOrDefault("vram") is not long vram)
            throw new ExitException($"{nameof(ParseSplatSegment)}: {name}: no vram in the first segment");
        return new SplatSegment(vram, subsegments);
    }

    static void AddField(Dictionary<string, object> fields, string text)
    {
        int colon = text.IndexOf(':');
        if (colon < 0)
            throw new ExitException($"{nameof(AddField)}: no key in {text}");
        fields[text[..colon].Trim()] = ParseScalar(text[(colon + 1)..].Trim());
    }

    static object ParseScalar(string text)
    {
        if (text.StartsWith("0x") && long.TryParse(text.AsSpan(2), System.Globalization.NumberStyles.HexNumber, null, out long hex))
            return hex;
        if (long.TryParse(text, out long number))
            return number;
        return text.Length >= 2 && text[0] == '"' && text[^1] == '"' ? text[1..^1] : text;
    }

    /// {unit: text start} in address order.
    static List<(string Unit, long Start)> ReadUnitStarts(Game game)
    {
        var seg = ReadSplatSegment(game);
        return seg.Subsegments.OfType<Dictionary<string, object>>().Where(s => (string)s["type"] == "asmtu")
                  .Select(s => ((string)s["name"], seg.Vram + (long)s["start"])).ToList();
    }

    static List<string> ReadUnits(Game game) => ReadUnitStarts(game).Select(u => u.Unit).ToList();

    /// Subsegments of config/<game>/splat.yaml with their source file, object and input section.
    ///
    /// A unit's text links from its C object, its data from <unit>.data.s, or from the C object for a data unit.
    /// Without C units, a unit links from its split asm.
    static List<LinkPiece> ReadLinkPieces(Game game, Dictionary<string, UnitOptions> options)
    {
        var seg = ReadSplatSegment(game);
        var pieces = new List<LinkPiece>();
        foreach (var item in seg.Subsegments)
        {
            var sub = item as Dictionary<string, object> ?? new[] { "start", "type", "name" }
                .Zip((List<object>)item).ToDictionary(p => p.First, p => p.Second);
            string kind = (string)sub["type"], name = (string)sub["name"];
            if (kind == "pad" || name.StartsWith("gap/"))
                continue;
            var bas = kind.TrimStart('.');
            string source;
            if (!game.CUnits && (kind == "asmtu" || kind.StartsWith('.')))
                source = $"asm/{game.Id}/{name}.s";
            else if (kind == "asmtu" || kind.StartsWith('.') && options.GetValueOrDefault(name, NoOptions).Data)
                source = $"src/{game.Id}/{name}.c";
            else if (kind.StartsWith('.'))
                source = $"asm/{game.Id}/{name}.data.s";
            else if (kind == "asm")
                source = $"asm/{game.Id}/{name}.s";
            else
                source = $"asm/{game.Id}/data/{name}.{bas}.s";
            long vram = sub.TryGetValue("vram", out var v) ? (long)v : seg.Vram + (long)sub["start"];
            var section = sub.TryGetValue("linker_section", out var s) ? (string)s : DefaultSection[bas];
            pieces.Add(new LinkPiece(kind, name, section, vram, source, "build/" + Path.ChangeExtension(source, ".o")));
        }
        return pieces;
    }

    /// Output sections at the original addresses, each piece at its original offset.
    ///
    /// Placing every piece keeps guessed data boundaries from moving later data through alignment
    /// padding, and a piece that grows fails the link instead of shifting everything after it.
    static string FormatLinkerScript(List<LinkPiece> pieces, string entry)
    {
        var output = new List<string> { $"ENTRY({entry})", "SECTIONS", "{" };
        string? current = null;
        long start = 0;
        foreach (var p in pieces.OrderBy(p => p.Vram))
        {
            var section = OutputSections.GetValueOrDefault(p.Section, p.Section);
            if (section != current)
            {
                if (current != null)
                    output.Add("    }");
                current = section;
                start = p.Vram;
                var noload = p.Kind.TrimStart('.') == "bss" ? " (NOLOAD)" : "";
                output.Add($"    {section} 0x{p.Vram:X8}{noload} :");
                output.Add("    {");
            }
            output.Add($"        . = 0x{p.Vram - start:X}; {p.Obj}({p.Section})");
        }
        output.AddRange(["    }", "    /DISCARD/ : { *(*) }", "}", ""]);
        return string.Join('\n', output);
    }

    /// Keep the mtime of an unchanged file so ninja does not relink.
    static void WriteIfChanged(string path, string text)
    {
        if (!File.Exists(path) || ReadText(path) != text)
            File.WriteAllText(path, text);
    }

    /// Name of the original entry point; the PRX's e_entry is an offset from the image start.
    static string GetEntryName(Game game)
    {
        var header = new byte[28];
        using (var prx = File.OpenRead(Path.Combine(Root, "orig", game.Id, "EBOOT.elf")))
            prx.ReadExactly(header);
        long entry = ReadSplatSegment(game).Vram + BitConverter.ToUInt32(header, 24);
        var symbols = File.ReadAllText(Path.Combine(Root, "config", game.Id, "symbol_addrs.txt"));
        var m = Regex.Match(symbols, $@"^(\w+) = 0x{entry:X8};", RegexOptions.Multiline);
        return m.Success ? m.Groups[1].Value
            : throw new ExitException($"{nameof(GetEntryName)}: no symbol at 0x{entry:X8} in config/{game.Id}/symbol_addrs.txt");
    }

    static void WriteNinja(Config cfg, List<Game> games, List<string> ids)
    {
        var tools = GetRelativePath(ToolsBin);
        var n = new NinjaWriter(120);
        n.Variable("ninja_required_version", "1.10");
        // "--" keeps dotnet on its fast path, which skips the build when configure.cs is unchanged
        var command = string.Join(' ', new[] { cfg.Dotnet ?? "dotnet", "configure.cs", "--" }.Concat(ids));
        n.Rule("configure", command, generator: true, description: "configure");
        n.Rule("as", $"{tools}/psp-as -EL -march=allegrex -Ibuild/include --MD $out.d -o $out $in",
               depfile: "$out.d", deps: "gcc", description: "as $in");
        var compiler = IsUnder(cfg.Compiler, Root) ? GetRelativePath(cfg.Compiler) : cfg.Compiler;
        // -mulsw: Sony as rejects lwl/lwr/swl/swr for Allegrex without it. -W: it warns on every branch to a
        // global label, which the split writes for jump table targets.
        n.Rule("cc", $"{compiler} -c $cflags -Wa,-mulsw,-W $includes -MMD -MF $out.d -o $out $in",
               depfile: "$out.d", deps: "gcc", description: "cc $in");
        // an unchanged image keeps its mtime (restat), so the PRX and the checks do not rerun
        n.Rule("ld", $"{tools}/psp-ld -EL --emit-relocs -T $script $undefined -Map $map.new -o $out.new" +
               " && if cmp -s $out.new $out && cmp -s $map.new $map; then rm $out.new $map.new;" +
               " else mv $out.new $out && mv $map.new $map; fi", restat: true, description: "ld $out");
        n.Rule("check", $"{tools}/prx check $game", description: "check $game");
        n.Rule("prx", $"{tools}/prx write $in $out", description: "prx $out");
        n.Rule("check_prx", $"{tools}/prx check-prx $game", description: "check prx $game");
        var configureInputs = new List<string> { "configure.cs", "requirements.txt", GetRelativePath(DotnetSettings) };
        configureInputs.AddRange(GetDotnetTools().Select(GetRelativePath));
        var checks = new List<string>();
        var prxChecks = new List<string>();
        var defaults = new List<string>();
        foreach (var game in games)
        {
            var build = $"build/{game.Id}";
            var options = ReadUnitOptions(game);
            var pieces = ReadLinkPieces(game, options);
            var script = $"{build}/{game.Id}.ld";
            WriteIfChanged(Path.Combine(Root, script), FormatLinkerScript(pieces, GetEntryName(game)));
            foreach (var f in new[] { "splat.yaml", "symbol_addrs.txt", "reloc_addrs.txt", "unit_options.txt", "prx.txt" })
                if (File.Exists(Path.Combine(Root, "config", game.Id, f)))
                    configureInputs.Add($"config/{game.Id}/{f}");
            var objs = pieces.Select(p => (p.Obj, p.Source)).Distinct()
                             .OrderBy(o => o.Obj, StringComparer.Ordinal).ThenBy(o => o.Source, StringComparer.Ordinal).ToList();
            foreach (var (obj, source) in objs)
                if (source.EndsWith(".s"))
                    n.Build([obj], "as", [source]);
            foreach (var unit in game.CUnits ? ReadUnits(game) : new List<string>())
            {
                var asm = $"asm/{game.Id}/{unit}.s";
                // the objdiff target; the C object includes per-function files split from the same asm
                defaults.Add("build/" + Path.ChangeExtension(asm, ".o"));
                n.Build([defaults[^1]], "as", [asm]);
                var includes = GetIncludeFlags(game).Append($"'-DASM_DIR=\"{GetFuncAsmDir(game, unit)}\"'");
                // the compiler's depfile does not list the asm files that INCLUDE_ASM and INCLUDE_DATA pull in;
                // the split rewrites them with the unit's .s
                n.Build([$"build/src/{game.Id}/{unit}.o"], "cc", [$"src/{game.Id}/{unit}.c"], implicitInputs: [asm],
                        variables: [("cflags", options.GetValueOrDefault(unit, NoOptions).Cflags), ("includes", string.Join(' ', includes))]);
            }
            string[] undefined = [$"{build}/undefined_syms_auto.txt", $"{build}/undefined_funcs_auto.txt"];
            var elf = $"{build}/{game.Id}.elf";
            n.Build([elf], "ld", objs.Select(o => o.Obj).ToList(), implicitInputs: [script, .. undefined],
                    implicitOutputs: [$"{build}/{game.Id}.map"],
                    variables: [("script", script), ("map", $"{build}/{game.Id}.map"),
                                ("undefined", string.Join(' ', undefined.Select(u => $"-T {u}")))]);
            checks.Add($"{build}/check.txt");
            n.Build([checks[^1]], "check", [elf, $"{build}/target.bin"], implicitInputs: [$"{tools}/prx"],
                    variables: [("game", game.Id)]);
            var prx = $"{build}/EBOOT.elf";
            n.Build([prx], "prx", [elf, $"{build}/{game.Id}.map", $"config/{game.Id}/prx.txt"], implicitInputs: [$"{tools}/prx"]);
            prxChecks.Add($"{build}/prx_check.txt");
            n.Build([prxChecks[^1]], "check_prx", [prx], implicitInputs: [$"{tools}/prx"], variables: [("game", game.Id)]);
            n.Build([$"{game.Id}-prx"], "phony", [prxChecks[^1]]);
            n.Build([game.Id], "phony", [checks[^1], prxChecks[^1]]);
        }
        n.Build(["prx"], "phony", prxChecks);
        n.Build(["build.ninja"], "configure", [], implicitInputs: configureInputs);
        n.Default([.. checks, .. prxChecks, .. defaults]);
        File.WriteAllText(Path.Combine(Root, "build.ninja"), n.Text);
    }

    /// objdiff.json: one unit per TU and data piece; the target is the split asm, the base the C object.
    static void WriteObjdiff(List<Game> games)
    {
        var units = new List<object>();
        foreach (var game in games)
        {
            HashSet<string> cUnits = game.CUnits ? ReadUnits(game).ToHashSet() : [];
            var byName = new OrderedDictionary<string, LinkPiece>();
            foreach (var p in ReadLinkPieces(game, new()))
                byName.TryAdd(p.Name, p);
            foreach (var (name, p) in byName)
            {
                var target = cUnits.Contains(name) ? $"build/asm/{game.Id}/{name}.o" : p.Obj;
                var unit = new OrderedDictionary<string, object>
                {
                    ["name"] = $"{game.Id}/{name}",
                    ["target_path"] = target,
                    ["metadata"] = new OrderedDictionary<string, object>
                    {
                        ["progress_categories"] = new List<object> { game.Id, name.StartsWith("lib/") ? "lib" : "game" },
                    },
                };
                if (cUnits.Contains(name))
                    unit["base_path"] = $"build/src/{game.Id}/{name}.o";
                units.Add(unit);
            }
        }
        var config = new OrderedDictionary<string, object>
        {
            ["min_version"] = "3.0.0",
            ["custom_make"] = "ninja",
            ["build_target"] = false,
            ["build_base"] = true,
            ["watch_patterns"] = new List<object> { "*.c", "*.h", "*.s", "*.inc" },
            ["options"] = new OrderedDictionary<string, object> { ["mips.instrCategory"] = "r4000allegrex" },
            ["progress_categories"] = new List<object>
            {
                new OrderedDictionary<string, object> { ["id"] = "is", ["name"] = "Innocent Sin" },
                new OrderedDictionary<string, object> { ["id"] = "ep", ["name"] = "Eternal Punishment" },
                new OrderedDictionary<string, object> { ["id"] = "game", ["name"] = "Game" },
                new OrderedDictionary<string, object> { ["id"] = "lib", ["name"] = "Libraries" },
            },
            ["units"] = units,
        };
        var output = new StringBuilder();
        WriteJson(output, config, "");
        output.Append('\n');
        File.WriteAllText(Path.Combine(Root, "objdiff.json"), output.ToString());
    }

    /// JSON indented by two spaces, non-ASCII characters escaped.
    static void WriteJson(StringBuilder output, object value, string indent)
    {
        var inner = indent + "  ";
        switch (value)
        {
            case string s:
                output.Append('"');
                foreach (char c in s)
                    output.Append(c switch
                    {
                        '"' => "\\\"", '\\' => "\\\\", '\n' => "\\n", '\r' => "\\r", '\t' => "\\t", '\b' => "\\b", '\f' => "\\f",
                        < ' ' or > '\x7f' => $"\\u{(int)c:x4}",
                        _ => c.ToString(),
                    });
                output.Append('"');
                break;
            case bool b:
                output.Append(b ? "true" : "false");
                break;
            case OrderedDictionary<string, object> map:
                if (map.Count == 0)
                {
                    output.Append("{}");
                    break;
                }
                output.Append("{\n");
                int i = 0;
                foreach (var (key, item) in map)
                {
                    output.Append(inner);
                    WriteJson(output, key, inner);
                    output.Append(": ");
                    WriteJson(output, item, inner);
                    output.Append(++i < map.Count ? ",\n" : "\n");
                }
                output.Append(indent).Append('}');
                break;
            case List<object> list:
                if (list.Count == 0)
                {
                    output.Append("[]");
                    break;
                }
                output.Append("[\n");
                for (int k = 0; k < list.Count; k++)
                {
                    output.Append(inner);
                    WriteJson(output, list[k], inner);
                    output.Append(k + 1 < list.Count ? ",\n" : "\n");
                }
                output.Append(indent).Append(']');
                break;
            default:
                throw new ArgumentException($"{nameof(WriteJson)}: cannot write {value.GetType()}");
        }
    }
}

/// build.ninja text, wrapped at width columns with $ continuations.
class NinjaWriter(int width)
{
    readonly StringBuilder output = new();

    public string Text => output.ToString();

    static string EscapePath(string word) => word.Replace("$ ", "$$ ").Replace(" ", "$ ").Replace(":", "$:");

    public void Variable(string key, string value, int indent = 0) => WriteLine($"{key} = {value}", indent);

    public void Rule(string name, string command, string? description = null, string? depfile = null,
                     bool generator = false, bool restat = false, string? deps = null)
    {
        WriteLine($"rule {name}");
        Variable("command", command, 1);
        if (!string.IsNullOrEmpty(description))
            Variable("description", description, 1);
        if (!string.IsNullOrEmpty(depfile))
            Variable("depfile", depfile, 1);
        if (generator)
            Variable("generator", "1", 1);
        if (restat)
            Variable("restat", "1", 1);
        if (!string.IsNullOrEmpty(deps))
            Variable("deps", deps, 1);
    }

    public void Build(List<string> outputs, string rule, List<string> inputs, List<string>? implicitInputs = null,
                      List<string>? implicitOutputs = null, List<(string Key, string Value)>? variables = null)
    {
        var outs = outputs.Select(EscapePath).ToList();
        var ins = inputs.Select(EscapePath).ToList();
        if (implicitInputs is { Count: > 0 })
            ins = [.. ins, "|", .. implicitInputs.Select(EscapePath)];
        if (implicitOutputs is { Count: > 0 })
            outs = [.. outs, "|", .. implicitOutputs.Select(EscapePath)];
        WriteLine($"build {string.Join(' ', outs)}: {string.Join(' ', ins.Prepend(rule))}");
        foreach (var (key, value) in variables ?? [])
            Variable(key, value, 1);
    }

    public void Default(List<string> paths) => WriteLine($"default {string.Join(' ', paths)}");

    static int CountDollarsBefore(string s, int i)
    {
        int count = 0;
        for (int j = i - 1; j > 0 && s[j] == '$'; j--)
            count++;
        return count;
    }

    /// text word-wrapped at width characters.
    void WriteLine(string text, int indent = 0)
    {
        var leading = new string(' ', 2 * indent);
        while (leading.Length + text.Length > width)
        {
            int available = width - leading.Length - 2;
            int space = available;
            do
                space = space > 0 ? text.LastIndexOf(' ', Math.Min(space, text.Length) - 1) : -1;
            while (space >= 0 && CountDollarsBefore(text, space) % 2 != 0);
            if (space < 0)
            {
                space = available - 1;
                do
                    space = space + 1 < text.Length ? text.IndexOf(' ', space + 1) : -1;
                while (space >= 0 && CountDollarsBefore(text, space) % 2 != 0);
            }
            if (space < 0)
                break;
            output.Append(leading).Append(text, 0, space).Append(" $\n");
            text = text[(space + 1)..];
            leading = new string(' ', 2 * (indent + 2));
        }
        output.Append(leading).Append(text).Append('\n');
    }
}
