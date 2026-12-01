# Persona 2 PSP decompilation

[![Build Status]][actions]
[![is-code]][progress] [![is-functions]][progress] [![ep-code]][progress] [![ep-functions]][progress]

[Build Status]: https://github.com/Megami-Decomps/p2-decomp/actions/workflows/build.yml/badge.svg
[actions]: https://github.com/Megami-Decomps/p2-decomp/actions/workflows/build.yml
[is-code]: https://img.shields.io/endpoint?url=https%3A%2F%2Fmegami-decomps.github.io%2Fp2-decomp%2Fbadges%2Fis-code.json
[is-functions]: https://img.shields.io/endpoint?url=https%3A%2F%2Fmegami-decomps.github.io%2Fp2-decomp%2Fbadges%2Fis-functions.json
[ep-code]: https://img.shields.io/endpoint?url=https%3A%2F%2Fmegami-decomps.github.io%2Fp2-decomp%2Fbadges%2Fep-code.json
[ep-functions]: https://img.shields.io/endpoint?url=https%3A%2F%2Fmegami-decomps.github.io%2Fp2-decomp%2Fbadges%2Fep-functions.json
[progress]: https://megami-decomps.github.io/p2-decomp/

A work-in-progress matching decompilation of the PSP releases of *Persona 2*. The C is rebuilt with the
original compiler and checked against the retail executable byte for byte.

| Id | Game | Serial |
|----|------|--------|
| `is` | Innocent Sin | NPJH50329 |
| `ep` | Eternal Punishment | ULJM06081 |

> [!IMPORTANT]
> This repository does not contain game code or data and cannot be used to play the game. Building
> needs your own copy: the decrypted `EBOOT.BIN` of each game.

## Status

Every unit of both games builds and links to a byte-identical PRX. Functions not decompiled yet are
built from assembly split from the original, so a matching build does not mean the decompilation is
done. Innocent Sin has C units; Eternal Punishment links from assembly only for now.

## Quickstart

```
# place the decrypted EBOOT.BIN files at orig/is/EBOOT.elf and orig/ep/EBOOT.elf
dotnet configure.cs
tools/bin/ninja
```

`ninja` builds both games and fails if either differs from the original.

## Documentation

- [Building](docs/building.md): requirements, configure options, checks, the compiler.
- [Contributing](docs/CONTRIBUTING.md): decompiling a function, the `match` tool, name provenance.
- [Progress](docs/progress.md): how progress is measured, CI and the progress site.

## Acknowledgements

- [splat](https://github.com/ethteck/splat), [spimdisasm](https://github.com/Decompollaborate/spimdisasm)
  and [objdiff](https://github.com/encounter/objdiff).
- [decomp.me](https://decomp.me) for the psp-gcc and Sony assembler packaging.
