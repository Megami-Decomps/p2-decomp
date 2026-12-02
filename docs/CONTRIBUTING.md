# Contributing

Pick an `INCLUDE_ASM` function in `src/is/`, replace it with C that compiles to the same code, check it
with `tools/bin/match`, and run `tools/bin/ninja` to confirm the PRX still matches byte for byte.
See [Building](building.md) for setup.

## Workflow

```
dotnet configure.cs && tools/bin/ninja                         # once; needs orig/is/EBOOT.elf
tools/bin/claim free --max-words 40 | head                     # unclaimed functions, smallest first
tools/bin/claim add YOUR_GITHUB_NAME btlSetHexDigits           # claim it in claims.tsv
tools/bin/match m2c is/battle/btlAct btlSetHexDigits > f.c     # a starting point; edit it into a draft
tools/bin/match check is/battle/btlAct btlSetHexDigits --draft f.c
tools/bin/match splice is/battle/btlAct btlSetHexDigits f.c    # once it matches (or --nonmatching "why")
tools/bin/ninja                                                # must stay green
```

Open a pull request with the claim early (a draft pull request is fine) so others see it, and push the
matched functions to it. [AGENTS.md](../AGENTS.md) has the matching rules (no fakematches, project types, no
local declarations) and [matching-idioms.md](matching-idioms.md) the compiler shapes seen so far.
`tools/ida_import.py` applies the repo's names, types and prototypes to your own IDA 9 database of the
game (usage at its top; `--dry-run` changes nothing).

The headers in `include/` are written by the maintainers' export from their IDA database. When a
prototype, global or struct member is wrong or missing, change the header in your pull request and say
so in its description: the maintainers carry the change into their database, or the next export
overwrites it.

## Claims

`claims.tsv` (repo root) lists who works on which function: name, unit, by (a GitHub user, or `batch:ID`
for the maintainers' agent batches), date, note. `tools/bin/claim` reads and edits it:

```
tools/bin/claim free [--unit is/battle] [--min-words N] [--max-words N] [--prs]
tools/bin/claim list [--by NAME] [--unit is/battle] [--prs]
tools/bin/claim add NAME FUNC... [--note TEXT]
tools/bin/claim drop FUNC...
tools/bin/claim check [--fix]
```

`free` lists the functions still in asm or behind `NON_MATCHING` (`draft`) that nobody claims; it leaves
out `lib/` unless `--unit` names it. A claim older than 30 days is stale: `free` lists its function again
and `add` takes it over. `--prs` also reads open pull requests through `gh`: the rows they add to
`claims.tsv` and the `INCLUDE_ASM` lines they remove. Remove your claims of functions you matched or gave
up (`claim check --fix` drops those now in C). The maintainers' `batch` tool writes its own claims with
`claim batches` and does not plan functions someone else claims.

## C units

Every IS unit builds from `src/is/<unit>.c`. EP has no C units yet and links each unit from its split asm. configure writes a missing file as a stub, with one
`INCLUDE_ASM(func)` per function (asm from `asm/<game>/nonmatchings/<unit>/`, `ASM_DIR` set by
build.ninja), and keeps stubs in step with the split: it rewrites a stub when the unit's functions change
and deletes the stub of a unit that is gone. A file with anything else in it is yours.

```
tools/bin/ninja
tools/bin/objdiff-cli diff -p . -u is/battle/btlPadSe btlPlayPadSeStub
```

To decompile a function, include `common.h` instead of `include_asm.h` and replace its `INCLUDE_ASM`
line with C. `ninja` rebuilds the unit and checks the image, and objdiff diffs the C object against the
unit's asm object.

Data stays in asm: the C object gives the unit's `.text`, `asm/<game>/<unit>.data.s` its data, so C must
refer to literals, strings and switch tables by their data symbols. A unit marked `data` in
`config/<game>/unit_options.txt` takes all its sections from the C object instead: its stub also gets one
`INCLUDE_DATA(item)` per data item; delete the lines of the items the compiler generates (string and
float literals, switch tables). Compiler flags after the unit name (and `data`) replace the default
`-O2 -G0 -mpreferred-stack-boundary=4 -fno-unit-at-a-time`.

`tools/bin/match` checks one function in well under a second, without ninja or a link:

```
tools/bin/match check is/battle/btlPadSe btlPlayPadSeStub              # the unit as it is in src/
tools/bin/match check is/battle/btlAct btlSetHexDigits --draft f.c     # f.c spliced in its INCLUDE_ASM
tools/bin/match check is/battle/btlAct btlSetHexDigits --draft f.c --side 40
tools/bin/match unit is/battle/btlAct                                  # every function, as TSV
tools/bin/match splice is/battle/btlAct btlSetHexDigits f.c [--nonmatching "why"]
tools/bin/match m2c is/battle/btlAct btlSetHexDigits                   # m2c output to start a draft from
```

`check` compiles the unit into `build/match/` and compares the function's words with the unit's asm
object: it prints `match` or `N of M words differ` (with the register-only count) and the first
differences with their relocation symbols, or a side by side view with `--side`. A draft file holds the
definition and the declarations it needs; `splice` puts the definition in place of the function's
`INCLUDE_ASM` (or its NON_MATCHING block or C definition) and the declarations the unit lacks at its top,
and with `--nonmatching` wraps the definition in `#ifdef NON_MATCHING`.

`match m2c UNIT FUNC...` prints [m2c](https://github.com/matt-kempster/m2c)'s C for the functions, typed from
the game's headers, as a starting point. The headers preprocessed into one file are in `build/match/ctx_<game>.c`
(also a context for other tools). m2c does not decode VFPU instructions.

`include/common.h` brings the struct and enum headers and `include/<game>/globals.h` (data globals with a
known type). EP builds with `-DP2_EP`.

`config/<game>/reloc_addrs.txt` makes the split write a symbol exactly where the original PRX has a
relocation.

## Name provenance

`config/<game>/names.tsv` says where each current name came from: one row per unit, function, data
symbol, struct type and struct member, sorted by kind and key. Columns:

| Column | Content |
|--------|---------|
| kind | `unit`, `func`, `data`, `type`, `member` |
| key | address (8 hex digits) for units, functions and data; the type name; `Type+0xOFFSET` for members (members of a union, or a nested struct and its first member, share a key) |
| name | the current name |
| source | how the name was chosen, from the list below |
| evidence | `key=value` pairs joined by `;`; values are symbol names, addresses, numbers or a short string |

| Source | Name from | Evidence keys |
|--------|-----------|---------------|
| sdk | SDK, libc or CRI library code | lib |
| nid | PRX import or export NID | |
| literal | compiler literal; kind and address are in the name | |
| psx | PS1 source path or PS1 command table | psx |
| string | a string the code uses | str |
| twin | the same symbol in the other game | twin (its address there) |
| reader | reading the code | refs (named symbols the reading cites) |
| owner, runtime | an owner decision; a runtime trace | refs |
| rule | the body is byte-identical to a named function | copy, caller |
| table | slot of a named table | table, slot, role |
| stub | empty, constant or jump body | prev, next, target, table, slot |
| caller, neighbour | the only caller or the nearest named function, plus a role word | caller, neighbour, role |
| accessor | the functions that access it, plus a role word | accessor, role, table |
| type | its type | type |
| flow | data flow: copied from, passed as, index of, loop bound | from, member, param, index, bound |
| global, parent | (types) the only instance; the member that holds it | global, member |
| unused, unread | no references (named after the previous symbol); only written | prev, writer |
| layout | struct recovery, no record per name | |
| unit-content | (units) the module and object most functions belong to | module, object |
| unrecorded | no record | |
