# Persona 2 PSP decompilation

[![Build Status]][actions]
![IS code](badges/is-code.svg) ![IS functions](badges/is-functions.svg)
![EP code](badges/ep-code.svg) ![EP functions](badges/ep-functions.svg)

[Build Status]: https://github.com/Megami-Decomps/p2-decomp/actions/workflows/build.yml/badge.svg
[actions]: https://github.com/Megami-Decomps/p2-decomp/actions/workflows/build.yml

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

The badges at the top count game functions only. Each shows the matched share, then the share with non-matching drafts (decompiled, not yet matching). The firmware and middleware libraries are separate:

### Libraries

![IS firmware code](badges/is-firmware-code.svg) ![IS firmware functions](badges/is-firmware-functions.svg)
![EP firmware code](badges/ep-firmware-code.svg) ![EP firmware functions](badges/ep-firmware-functions.svg)
![IS middleware code](badges/is-middleware-code.svg) ![IS middleware functions](badges/is-middleware-functions.svg)
![EP middleware code](badges/ep-middleware-code.svg) ![EP middleware functions](badges/ep-middleware-functions.svg)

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
