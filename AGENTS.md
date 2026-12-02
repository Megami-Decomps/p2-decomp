# p2-decomp

Matching decompilation of the PSP releases of Persona 2. C is rebuilt with the original compiler
(psp-gcc 4.0.4a, Sony assembler) and checked against the retail PRX byte for byte.

| Id | Game | Serial |
|----|------|--------|
| `is` | Innocent Sin | NPJH50329 |
| `ep` | Eternal Punishment | ULJM06081 |

- The repo has no game code or data. Building needs the decrypted `EBOOT.BIN` of each game at
  `orig/<game>/EBOOT.elf`.
- IS has C units in `src/is/`. EP links from split asm only. Functions not yet decompiled are built
  from asm (`INCLUDE_ASM`), so a green build does not mean the decompilation is done.

## Build and check

```
dotnet configure.cs            # tools, split, build.ninja (needs .NET 11, see docs/building.md)
tools/bin/ninja                # builds both games, fails if either PRX differs
tools/bin/match check is/<dir>/<unit> <func> [--draft f.c] [--side 40]   # one function, no link
tools/bin/match unit is/<dir>/<unit>                                      # every function, TSV
tools/bin/match splice is/<dir>/<unit> <func> f.c [--nonmatching "why"]
tools/bin/match m2c is/<dir>/<unit> <func>...                             # m2c's C, a start without IDA
tools/bin/claim free | list | add WHO <func>... | drop <func>...          # claims.tsv
tools/bin/objdiff-cli diff -p . -u is/<dir>/<unit> <func>
```

- Run `tools/bin/ninja` after every change and keep it green.
- `tools/bin/match <cmd> --help` lists options. Details are in docs/CONTRIBUTING.md.

## Matching rules

- Write functionally correct C using the project types (`s32`, `u8`, ...). Keep the header names; do
  not rename functions or data.
- No fakematches: no raw pointer offsets or pad structs, no dummy statements or dead stores, no casts
  that hide a wrong type, no `asm` to force output.
- Do not cast or bend the code to fit a wrong header. A missing or wrong member, global or
  prototype is a header gap: record it (batch `header_gaps.tsv` or `proto_fixes.tsv`) with the
  evidence from the asm, and leave the header fix to the landing step.
- A near miss stays as correct C inside `#ifdef NON_MATCHING` (`match splice --nonmatching "why"`).
  The build takes the asm for it, so it counts as asm in progress.
- Source files declare nothing the headers already declare: no local prototypes or `extern`.

## Batch matching

`tools/bin/batch` (from tools/batch.cs) plans batches of IS functions, writes each batch's pseudocode,
asm and header cuts, checks and records drafts, and lands them into `src/is`. Run it without arguments
for its usage. Its work data (batches, clusters, header gap, prototype fix and landing records) lives in
a local work dir: `--work DIR`, default `.agents/match`, created when missing, not in git. Known compiler
shapes are in [docs/matching-idioms.md](docs/matching-idioms.md).

Two inputs come from the maintainer's IDA database and are not in git: the pseudocode snapshot
(`.agents/match/snapshot/`, read by `batch clusters` and `batch init`) and the header export
(`.agents/match/repo_export.cs`, run by the IS writer, or by `batch land --export` when the fix records
changed). Without them init writes no pseudocode and `land --export` stops at a header export.

`claims.tsv` lists who works on which function. With the default work dir, `batch` writes its open rows
there as `batch:ID` claims (`claim batches`), and `plan` and `propagate` skip functions others claim.

## Roles

| Role | Doc | Does |
|------|-----|------|
| Drafter | [docs/agents/drafter.md](docs/agents/drafter.md) | Drafts and tunes C for one batch, records results |
| Batcher | [docs/agents/batcher.md](docs/agents/batcher.md) | Plans batches, lands matched drafts into `src/is` |

Claude Code subagents in `.claude/agents/` only point to these docs.

## Docs

- [docs/building.md](docs/building.md): requirements, configure options, checks, the compiler.
- [docs/CONTRIBUTING.md](docs/CONTRIBUTING.md): decompiling a function, the `match` tool, name provenance.
- [docs/progress.md](docs/progress.md): how progress is measured, CI and the progress site.
- [docs/matching-idioms.md](docs/matching-idioms.md): C shapes that change psp-gcc's output, by mnemonic.
