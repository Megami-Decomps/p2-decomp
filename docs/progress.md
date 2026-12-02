# Progress

`tools/bin/progress` measures the build, after `tools/bin/ninja`:

```
tools/bin/progress report                       # build/progress.json and a TSV of the totals
tools/bin/progress site build/site [--history FILE]
```

It takes the units from `objdiff.json` and each unit's functions from its asm object (the function
symbols of `.text`; bytes are their sizes). A function counts as C when the unit's C object defines it
without the `NAME.NON_MATCHING` marker an `INCLUDE_ASM` brings. A draft is a function the source keeps
behind `#ifdef NON_MATCHING`; the build takes its asm, so it counts as asm. C counts only for a game
whose last build passed `prx check` (`build/<game>/check.txt`), which proves the linked image equals the
original; `site` refuses a game without it.

Two measures, for functions and for bytes:

- Matched: functions compiled from C, as above. This is the main number.
- Decompiled: matched plus the non-matching drafts (`drafts`, `draft_bytes`). A draft is correct C that
  does not yet match, so decompiled is always at least matched.

The main metric counts game functions only: units under `lib/` are not in a game's totals. The library
functions are counted apart, by kind from `config/<game>/lib_kinds.txt` (`DIR KIND` per `lib/` directory;
`firmware` for Sony SDK and runtime libraries, `middleware` for third party such as CRI). A `lib/`
directory without a kind is an error. `progress report` prints the game line and then one line per kind
with the same columns.

A profile is a list of runtime addresses in `config/<game>/profile_NAME.txt` (`profile_field.txt`: the IS
functions the boot, new game and field traces executed; regenerate with `profile_field.cs` in the work dir). The report adds, per
profile, the totals of the game functions the addresses fall in, and `excluded`, the addresses in a library or in no unit (library addresses are also counted below).
A profile's `firmware` and `middleware` objects have the same totals for the library functions the addresses
fall in, and `firmwareAsm` and `middlewareAsm` list those still in asm, beside `asm` for the game functions.

`build/progress.json` has per game: `functions`, `c_functions`, `bytes`, `c_bytes`, `drafts` and `draft_bytes` for the
game functions only, the same fields in `firmware` and `middleware` objects for the libraries, plus
`image_match` and `prx_match`. Per unit it has the same totals, its `category`, and per function its
`state` (`c`, `asm` or `draft`).

## Site

`progress site DIR` writes:

| File | Contents |
|------|----------|
| `index.html` | matched and decompiled totals with firmware and middleware lines, history chart (bold: matched, faint: decompiled), unit tables (filter, click a header to sort) |
| `report.json` | the report the page was made from, with the commit and date |
| `history.json` | one entry per published commit, oldest first: the game totals (entries before `draft_bytes` existed have no decompiled point) |
| `badges/<game>-code.json`, `badges/<game>-functions.json` | shields.io endpoint badges for the game |
| `badges/<game>-firmware-*.json`, `badges/<game>-middleware-*.json` | the same for the library kinds |

`--history FILE` is the `history.json` of the previous site; this commit's entry is added to it,
replacing one for the same commit. `--commit` and `--date` default to `HEAD` and its commit date,
`--repo` to the repository of a GitHub Actions run (for the commit link).

On a push to `main` with the originals available, CI fetches `history.json` from the published site
(a 404 starts a new history, any other failure stops the publish), runs `progress site build/site`
and deploys it to GitHub Pages from a separate job that alone holds the Pages token. Pushes to `main`
publish one at a time so each extends the last history.
The deploy job runs only when the repository variable `PAGES_ENABLED` is `true`: Pages on a private
repository needs a paid plan.

## Badges

`progress badge DIR [--report FILE]` writes `DIR/<game>-code.svg` and `DIR/<game>-functions.svg`
from `build/progress.json` (`--report FILE` reads another report), the game totals, plus
`<game>-firmware-code.svg`, `<game>-firmware-functions.svg`, `<game>-middleware-code.svg` and
`<game>-middleware-functions.svg` for the library kinds. They are flat shields-style SVGs with the
same percentages, rounding and color as the site's endpoint JSON. Each badge shows both measures,
for example `is code | 2.54% (8.69% with drafts)`: matched first, then decompiled. The repository keeps them in
`badges/` and README.md shows them by relative path, so GitHub renders them from the repository:
the badges do not depend on the progress site or on GitHub Pages.

On a push to `main` with the originals available, the build job runs `progress badge badges` after
`progress report`. If `badges/` changed, it commits them as `github-actions[bot]` and pushes with
`[skip ci]` in the subject. A rejected push (branch protection, for example) only warns: the badges
stay stale until someone pushes them.
