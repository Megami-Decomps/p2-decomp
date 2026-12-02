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

A profile is a list of runtime addresses in `config/<game>/profile_NAME.txt` (`profile_field.txt`: the IS
functions the boot, new game and field traces executed; regenerate with `profile_field.cs` in the work dir). The report adds, per
profile, the totals of the game functions the addresses fall in, and `excluded`, the addresses in a library or in no unit (library addresses are also counted below).
The library functions (units under `lib/`) are counted apart, by kind from `config/<game>/lib_kinds.txt`
(`DIR KIND` per `lib/` directory; `firmware` for Sony SDK and runtime libraries, `middleware` for third party
such as CRI): `firmware` and `middleware` have the same totals for them and `firmwareAsm` and `middlewareAsm`
list those still in asm, beside `asm` for the game functions. A `lib/` directory without a kind is an error.

`build/progress.json` has per game, per unit and per function: `functions`, `c_functions`, `bytes`,
`c_bytes`, `drafts`, and each function's `state` (`c`, `asm` or `draft`), plus `image_match` and
`prx_match` per game.

## Site

`progress site DIR` writes:

| File | Contents |
|------|----------|
| `index.html` | totals per game, history chart, unit tables (filter, click a header to sort) |
| `report.json` | the report the page was made from, with the commit and date |
| `history.json` | one entry per published commit, oldest first: the totals per game |
| `badges/<game>-code.json`, `badges/<game>-functions.json` | shields.io endpoint badges |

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
from `build/progress.json` (`--report FILE` reads another report). They are flat shields-style SVGs
with the same percentages, rounding and color as the site's endpoint JSON. The repository keeps them
in `badges/` and README.md shows them by relative path, so GitHub renders them from the repository:
the badges do not depend on the progress site or on GitHub Pages.

On a push to `main` with the originals available, the build job runs `progress badge badges` after
`progress report`. If `badges/` changed, it commits them as `github-actions[bot]` and pushes with
`[skip ci]` in the subject. A rejected push (branch protection, for example) only warns: the badges
stay stale until someone pushes them.
