# Building

## Requirements

- Linux x86-64 or WSL2, with 32-bit i386 support (`libc6-i386`) for the Sony assembler.
- .NET 11 SDK (`dotnet` on `PATH` or in `$DOTNET_ROOT`).
- Python 3 for splat and m2c (configure creates `.venv` itself).
- The decrypted `EBOOT.BIN` of each game at `orig/<game>/EBOOT.elf`. `configure.cs` checks its SHA-1.

## Configure

```
dotnet configure.cs
```

configure is a .NET 11 file-based app (`dotnet` on `PATH` or in `$DOTNET_ROOT`); its arguments go after
`--`, as in `dotnet configure.cs -- is --force-split`. It creates `.venv` with splat and m2c (`requirements.txt`,
the only Python in the repo; installed again when it changes), downloads ninja, objdiff-cli and the pspdev binutils into `tools/bin`, publishes
each `tools/<name>.cs` as the native `tools/bin/<name>`, writes `build/<game>/target.bin` (the original relocated to 0x08804000,
`tools/bin/prx relocate`), splits both games with splat into `asm/` and writes `build.ninja` and
`objdiff.json`. Pass `is` or `ep` to configure one game. The split runs again only when `config/<game>/` or the split code changes;
`--force-split` runs it anyway, `--clean` deletes `asm/` and `build/` first. For the maintainers'
tools, `--split-only` runs the split without writing build files and `--info` prints the compiler, the
games and their unit starts as TSV. `--tools-only` stops after the tools, before the originals are needed.

Repo tools are .NET file-based apps (single `.cs` files, native AOT); their shared build settings are in
`tools/Directory.Build.props`. configure publishes one again when its source or those settings change.
`tools/prx.cs` is the ELF and PRX tool: `relocate`, `write`, `check` and `check-prx` for the build;
`sections`, `segments`, `symbols`, `relocs` and `spec` print an ELF's tables, and `order-text` prints the
`.text` relocation order Sony as gives.

`config/` and `include/` are sources: `config/<game>/splat.yaml` holds the unit and data cuts and unit
names, `symbol_addrs.txt` the symbol names, `reloc_addrs.txt` and `prx.txt` what the split and the PRX
writer take from the original. The maintainers regenerate them from their analysis with their own tools.

## Build and check

```
tools/bin/ninja
```

This assembles every unit, links `build/<game>/<game>.elf` with every piece at its original address,
and runs `tools/bin/prx check <game>`, which compares the result with the original PRX:

| Check | Meaning |
|-------|---------|
| layout | section names, addresses and sizes, entry point |
| image | the PRX loaded and relocated at 0x08804000, word by word |
| relocations | original relocations the build reproduces (not required to pass) |

On a mismatch it lists the sections that moved and the first differing words with the nearest symbol.

It then writes `build/<game>/EBOOT.elf`, a PRX made from the linked ELF (`tools/bin/prx write`, with the
section list, `.comment` and `.rel.text` moves from `config/<game>/prx.txt`), and compares it with
`orig/<game>/EBOOT.elf` byte for byte (`tools/bin/prx check-prx <game>`; on a mismatch it reports the
file regions and relocation tables that differ).
Relocation tables are written in the original order: `.text` per object as Sony as 2.14 orders HI16/LO16
pairs (`OrderTextRelocs` in `tools/prx.cs`), then moved to the original order where that differs
(the original as was newer, and some units hold several objects), and the import stub table by library
name. A link that leaves the image unchanged stops before these steps. `tools/bin/ninja prx` (or `is-prx`, `ep-prx`) builds only this step.

## Diff

objdiff reads `objdiff.json`, which sets `mips.instrCategory` to `r4000allegrex` so VFPU instructions
decode. One function from the command line:

```
tools/bin/objdiff-cli diff -p . -u is/lib/sceVfpu/sceVfpu_08b9518c sceVfpuMatrix4Copy
tools/bin/objdiff-cli report generate -p . -o build/report.json
```

## Compiler

C files need [psp-gcc 4.0.4a](https://github.com/tge-was-taken/psp-gcc-4.0.4a) (source and build recipe
there) at release v4.0.4b, which sets the Allegrex multiply cost to Sony's `COSTS_N_INSNS (5)`, with the Sony 2.14
assembler from decomp.me's psp-gcc-1.3.1 (32-bit; install `libc6-i386`).
`configure.cs` downloads both into `tools/psp-gcc-4.0.4a/`. Set `$P2_TOOLCHAIN` to use a local build instead
(`$P2_TOOLCHAIN/gcc404c-inv/psp-gcc-4.0.4a`).
The asm build does not need the compiler.

## CI

`.github/workflows/build.yml` runs on every push and pull request. It sets up .NET 11 and Python, restores
the downloaded tools (keyed on `configure.cs`) and the NuGet packages, and runs
`dotnet configure.cs -- --tools-only`, which publishes every `tools/<name>.cs`, so a tool that does not
compile fails the run. It then runs the tool tests in `tools/tests/` (`dotnet tools/tests/<name>.cs`,
exit 0 on a pass).

The originals are never committed. With the `ORIG_REPO` and `ORIG_DEPLOY_KEY` secrets set, the job checks
out that private repository, copies its `orig/is/EBOOT.elf` and `orig/ep/EBOOT.elf`, runs configure,
`tools/bin/claim check` (its findings are warnings, never a failure) and `tools/bin/ninja` (both games: `prx check` and `prx check-prx`), then `tools/bin/progress report`, uploaded
as the `progress` artifact. Without the secrets those steps are skipped with a notice. Pushes to `main`
also publish the progress site: see [Progress](progress.md).
