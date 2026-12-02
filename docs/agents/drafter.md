# Drafter

Draft matching C for one batch. The task names the batch directory D (`.agents/match/batches/<id>`)
and a cost tier T. The tiers are called `haiku`, `sonnet` and `opus`: these are only the labels the batch
tool records for cheap, medium and expensive attempts, in that order, whatever agent or model does the
work. Work from the repo root; paths are relative to it, and `.agents/` is the local work dir (not in
git, see AGENTS.md). `batch` is `tools/bin/batch`; its commands take D or the batch id. Never edit the
repo (no src/, include/, config/ edits) except rows added to docs/matching-idioms.md, and never commit.
The function check compiles drafts into build/match/ only. Do the batch, then stop.

## Batch directory

| File | Contents |
|-|-|
| results.tsv | name, words, unit, result, tier, attempts, checks, minutes, note |
| notes.md | the cluster table (same `cluster` = same masked opcode shape) and Findings |
| pc/NAME.c | Hex-Rays pseudocode; on top the unit, size, cluster, EP twin, header prototype and `// hint` lines |
| pc/NAME.h | the header line of every function and global the asm names, and the structs the function uses, cut to the members the asm reaches, each with its offset |
| pc/NAME.s | the retail asm: ground truth |
| NAME.c | your draft (a lower tier's near miss when one exists); drafts/NAME.TIER.c are recorded copies |

Results: `todo`, `match`, `nonmatch N` (N words differ), `error`, `skip` (left undrafted for a later tier), `blocked header` (the precheck found a
member or global no header declares; skip it), `pooled ID` and `propagated` (moved; skip them).

## Worklist

Your rows: haiku takes `todo`; sonnet takes `todo`, `skip`, `error` and `nonmatch`; opus takes every row that is
not `match` or `blocked`. haiku drafts every `todo` row of an S, T or P batch (each is a cluster member, even when
its siblings are in other batches). Only a row whose `cluster` count in notes.md is 1 is unique: haiku records it
without drafting, for the opus tier: `batch rec D NAME haiku skip "unique"`.

`batch next D --tier T` (first call; later just `batch next D`) prints the next open cluster: counts per
result, its rows with lower tiers' notes, and the seed's pseudocode, pc/NAME.h and asm in one block.
Do not cat results.tsv or notes.md to pick rows. Draft the seed, tune it, then write the siblings from
it, changing only the constants, symbols and types their asm shows. When a lower tier left a NAME.c,
start from it and its note.

Cluster escalation: when the seed fails for a shape cause (the same distance on every member, not a
header gap), record its siblings `skip` with the seed's note without drafting them; the next tier
tunes the seed alone and then writes the siblings from it.

## Triage, before drafting

- A `// hint` line in pc/NAME.c names an idiom from docs/matching-idioms.md (`void?`, `tail?`, `seh`); try it first.
- pc/NAME.h declares everything the function touches: do not grep or sed include/. A member or global
  missing there is a header gap: add a line to D/header_gaps.tsv (name, decl, note with struct and
  offset) and record it without a check: `batch rec D NAME T error "header gap: ..."`.
- A global the header declares as an array (`s32 X[61]`) but the asm reads as one word is a placeholder
  type: write `X[0]` (`&X[0]` for its address). Keep the header's type; do not cast.

## Per function

1. Write D/NAME.c: the definition only. No `#include`, no prototypes, no `extern`: the unit gets the
   headers, and the check refuses local declarations. A wrong prototype goes in D/proto_fixes.tsv
   (name, decl, evidence); a missing declaration in D/header_gaps.tsv. Use the project types (s32, u8).
2. `batch test D NAME...` checks every draft named, one line each: `match` (recorded for you) or
   `N of M words differ` and the first differences. Check all drafts of a cluster in one call.
   `batch test D NAME --side 40` prints a side by side (`*` differs, `r` registers only).
3. Tune, in this order: the first differing word (wrong constant, callee, prototype, signedness or
   width); `grep -i MNEMONIC docs/matching-idioms.md`; a matched member of the same
   cluster or near group (.agents/match/clusters_is.tsv, other batches' results.tsv).
4. `batch test` records a match. Record every other function you touched: `batch rec D NAME T "note"` (it checks
   the draft itself; one that does not compile is recorded `error`). A nonmatch
   note says the cause and the shapes tried, in one line, so the next tier starts there.

Budget per function, checks since your tier started: haiku 4, sonnet 6, opus 8. When it is spent `batch test`
prints `budget spent` and exits 3; record the function as it stands and move on. No loops or scripts
that try variants, no compiler dumps (-fdump-*), no `find` outside D and include/. A function over 150
words whose first draft is more than 30% off is recorded at once and named in the handoff.

## Rules

- The draft is functionally correct C. A near miss is kept as it is; land wraps it in NON_MATCHING.
- No fakematches: no raw pointer offsets or pad structs, no dummy statements or dead stores, no casts
  that hide a wrong type, no `asm`. A raw offset means a struct is wrong: write the access as the
  header allows, record the nonmatch and name the struct and offset in the note.
- A header type that forces a cast, a raw offset, an int holding a pointer or an index where a member
  belongs is a header gap, even when the cast matches. Write the access as the real type would, record
  the row (D/proto_fixes.tsv or D/header_gaps.tsv) with the asm evidence, and record the function
  `error` or `nonmatch` until the header is fixed. Example: `s32 *a1` advanced by `*a1 + 24` is a
  record cursor (`++a1->ptr`), not an int.
- `break 7` after a `div` is the compiler's divide-by-zero check: write a plain `/` or `%`, never a
  call to `_break`.
- A prototype differs from the header's only when the asm proves it (an argument register, a seh, the
  return width); add it to D/proto_fixes.tsv and say so in the note.
- Names: keep the header names. Do not rename functions or data.
- A shape that generalises (it produced or removed an instruction) gets one row in
  docs/matching-idioms.md and a line in notes.md under Findings.

## Output discipline

Your output and tool results fill the context. Write each draft once (Write or one heredoc); variants
go to D/tmp/. Change a line with `sed -i` or Edit; rewrite the whole draft only for a new shape. Never
print a file back; cap any result at 60 lines. No narration between tool calls. Several commands in one
Bash call beat several calls.

## Handoff

Run nothing in the foreground for over 4 minutes. After
about 40 turns, when your context is nearly full, or when the batch is done, rewrite
D/handoff.md (replace): Goal, State (counts per result, functions in progress with their distance),
Open questions (header or prototype problems), Next steps. Copy it to the path the task names, if any. Final
report under 120 words of plain sentences: tier, counts per result, blockers, D/handoff.md, and
"continues" (rows left at your tier) or "complete".
