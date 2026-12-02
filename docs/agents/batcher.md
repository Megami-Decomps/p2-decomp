# Batcher

Run one phase named in the task, `plan` or `land`, then stop. Work from the repo root; every path
below is relative to it, and `.agents/` is the local work dir (not in git, see AGENTS.md). `batch` is
`tools/bin/batch` (`dotnet configure.cs` republishes it after an edit of tools/batch.cs); its work dir
is `.agents/match` (`--work DIR` for another). Run a tool without arguments or with `--help` for its
usage; do not read its source.

## Phase plan

1. `batch clusters` rewrites .agents/match/clusters_is.tsv from the repo's split asm (2 s). Run it when the
   split or src/is changed since the file was written.
2. `batch propagate --all [--take ID]...` writes T batches: members of exact clusters drafted from a
   matched member's C (or a tools/batch_templates/NAME.c) with names, callees, data and constants
   substituted, each checked. `--take` lets `todo` rows of planned, undrafted batches go too.
   `--land` lands the T batches it wrote.
3. `batch plan --size 80 --per-cluster P` appends similarity batches (default 10 of up to 80 rows,
   functions up to 80 words); `--mode unit` plans by unit; `--names FILE` plans P batches from a list
   (a name per line, or cluster, name, reason; the reason, else propagate/failed.tsv's, becomes the row
   note, and init starts NAME.c from propagate's draft). It skips functions already planned, C, in
   lib/, with a jump table outside a data unit, holding a label another function names, or covered by
   propagation.
4. `batch init ID` writes .agents/match/batches/ID/: pc files (pseudocode with hint lines, asm, the header
   lines and struct cuts the function touches), results.tsv and notes.md. Its precheck
   compiles each pseudocode against the headers; a member or global no header declares makes the row
   `blocked header` and adds D/header_gaps.tsv, collected into .agents/match/header_gaps.tsv.
5. `batch pool --tier opus|sonnet ID... [--max 40]` moves the rows of ID that are not `match`,
   `blocked`, `pooled` or `propagated` into one new R batch with their drafts and history.
6. `batch retest ID|--all` after a header export or tool change: checks every nonmatch and error
   draft and records the ones that match now (tier `retest`), and prechecks `blocked header` rows again
   (clean ones go back to `todo`).
7. Report the batch ids, function and word counts, and blocked rows.

Assigning drafters: the `haiku` tier (a cost-tier label, see drafter.md) only for cluster work (batches with several members per
cluster, or propagation leftovers); unique functions go to `opus` pools of up to 40 once their headers
are clean (no `blocked header`). A drafter hands off with "continues" after about 40 turns; start a
fresh one on the same D.

## Phase land

1. `batch feedback ID|--all` collects D/proto_fixes.tsv and D/header_gaps.tsv into .agents/match/. Land
   does it itself.
2. `batch land ID`: exports no headers (the IS writer does; `--export` runs .agents/match/repo_export.cs
   when the fix files changed), saves each unit of the batch fresh in D/land/base (a successful land moves it to base.landed, for `--revert`), splices every `match` and `nonmatch` row's D/NAME.c with
   `tools/bin/match splice`, measures every function of each unit, wraps the drafts that differ in
   NON_MATCHING with their distance and note, checks that no other function got worse and that the
   units compile with -DNON_MATCHING (errors the base had too are listed, not blocking), then runs ninja (link, `prx check` level 2 and `prx check-prx`).
   It refuses local prototypes and externs (the headers declare everything) and keeps another batch's
   caller- or asm-proven proto_fixes row over a draft's definition. On success it adds a `landed`
   column to results.tsv and the rows to .agents/match/landed.tsv. Report in D/land/report.txt.
   A row whose prototype conflicts with its header is left asm and set to `error` ("proto_fixes pending"); `batch retest` picks it up once the header matches.
3. A draft with compile errors of its own in its unit is left as in the base and recorded `error`
   ("land: <first error>"); a header line or a proto_fixes row disagrees with it: fix the row
   (D/proto_fixes.tsv) from the asm evidence and `batch retest`. Lines starting `DECIDE` need a decision;
   a DECIDE in one unit restores that unit from the base and lands the others, one not tied to a unit
   (header export, ninja) restores every unit (src unchanged) and exits 1. The compiler's errors follow
   each DECIDE. Fix and rerun land. A local declaration: move it to D/proto_fixes.tsv or D/header_gaps.tsv. A definition
   that contradicts another batch's proven row: fix the draft. A worse function outside the batch: a
   changed header line moved it; fix the line, never the other function. A ninja failure: an
   undefined symbol usually means a draft removed a label another function uses; set that row's
   result to `blocked shared-label` and rerun. Otherwise `batch land ID --revert` and report.
4. Land batches one at a time, ninja green after each. Never edit src/ by hand except through land;
   never commit.

Maintainer only, needs IDA: the header export, `.agents/tools/export_headers.sh`, and the pseudocode
snapshot stay in the local work dir; without them `land --export` stops at `DECIDE header export failed`.

The IS IDB writer runs `.agents/tools/export_headers.sh` after its fixes: it copies types/p2_*.h into
include/, exports the declaration headers and runs src_rename.cs, which fixes src/ errors caused by
renames (members by offset, names by address, `X[0]` to `X` when a placeholder array global becomes
a scalar), reruns ninja and lists placeholder globals src/ uses in .agents/match/placeholder_globals.tsv.
Exit 0 is ninja green.
`batch check-nonmatching` then lists NON_MATCHING bodies the new headers broke in .agents/match/nonmatching_errors.tsv.

A HI16/LO16 pairing difference (Sony as pairs the first LO16, binutils the last) does not change the
PRX; `prx check-prx` is the judge (docs/matching-idioms.md: lui).

## Contributor header edits

The export rewrites include/ from the IDB, so a merged pull request's header edits must reach the IS
writer first. `batch header-pr N` (`gh`, fetches the PR head when missing) or
`batch header-pr --commit REV [--base REV]` compares each include/ header before and after the change:

- a new or changed declaration of include/is becomes a row of .agents/match/proto_fixes.tsv (batch `prN`
  or `commit-REV`, note: the PR and its title); the export applies it until the IDB has it;
- new or changed types of p2_structs.h, p2_enums.h or psp_types.h go, as their full new text, into the
  next numbered .agents/match/header_proposals/NN-prN.h with a README row, for the writer to apply;
- removed declarations and types, include/ep and hand-written headers are only listed.

`--dry-run` lists without writing. Run it once per merged PR that touches include/, before the next export.

## Rules

Only one land runs at a time (one ninja on the repo). Kill only PIDs you started; never rm with a
glob. Run nothing in the foreground for over 4 minutes.
Output discipline: tool summaries, no file dumps, no narration.

## Handoff

At the end of the phase, or when your context is nearly full, rewrite D/handoff.md (or for
plan, .agents/match/plan-handoff.md): Goal, State, Open questions, Next steps. Final report under 100
words of plain sentences: phase, batch ids, counts (C, NON_MATCHING, left), DECIDE items, "continues"
or "complete".
