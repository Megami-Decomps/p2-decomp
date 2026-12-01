# Matching idioms (psp-gcc 4.0.4a, -O2 -G0)

C shapes that produced or removed an instruction. Grep by mnemonic
(`grep -i sltu docs/matching-idioms.md`). Add a row when a shape generalises: the mnemonics it changes,
the shape, and a function that shows it.

| mnemonic | shape | example |
|-|-|-|
| seh | An s16 parameter is sign extended (seh) in the function that takes it. A pass-through wrapper whose asm has no seh takes s32. | btlShowMesWaitCb |
| sll, addu | Offset table: `(T *)((char *)tbl + tbl[i])`; adding to a `T *` other than char scales the offset (extra sll). | btlGetBossMes |
| lw off(reg) | `tbl[id + k]`: the constant index folds into the load offset (k = offset / 4, negative allowed). | btlGetMenuMes |
| lui, addiu %lo(lit_Jtbl*) | A switch jump table is C-generated .rodata: only a `data` unit (config/is/unit_options.txt) can match it. | |
| li v0, sb v0 | Hex-Rays `*p = N; return N;` with nothing else in v0: the function is void and v0 is scratch (`return N` adds a second li). A callee declared with a return value moves the scratch to v1; declare it void. | fldCmd_RequestBattle |
| epilogue order, extra lui v0 | A callee whose result the caller ignores and whose asm shows no return: declare callee and caller void; an s32 callee makes gcc move the store after the frame restore. | mmpModeFuncTableDrawId9 |
| bnez, break 7 | Do not call a break: writing `x / v` emits the divide by zero check itself. | fldCmd_CENTER_t1 |
| lh +2 | High half of a u32 flag word: `(s16)(w >> 16)` gives lh off+2. | fldCmdTableSetId141 |
| jal, addiu sp (no tail j) | A wrapper that returns a call's result tail calls (`j`) unless the callee returns a sub-word or s64 type (s16, u8, s64). Retail jal and frame with no extension after it: declare the callee s16 (check its asm for a seh on the returned value). | efcStartFieldEffectProc |
| slt, lhu | A u16 table value compared with a signed constant (`> 0x7FFF`) needs a signed s32 local: u32 gives sltu and a different register order. | rsin |
| li v0,3 sb, lw index after call | fldCmd_* handlers are void (v0 scratch); a call result stored through a temp stops gcc hoisting the `*a1` index load above the call. | fldCmd_GetItemName |
| lbu 6(a1) vs lbu 70(v1) | Take `&pool->obj[i]` into a local once, so the index scale is shared and the member loads use small offsets. | efcTripleDownUpdateSprite |
| beql, li v0 in delay | Two `return K` paths sharing one epilogue, fallthrough returning another value: test the positive condition (`if (x & m) return -1; return 16;`); the negated test gives beql with the constant duplicated. | btlGetSkillErrorMes |
| addu base,off order | `f(&gptr[k * i])` with a global pointer gives `addu a0,off,base`; load the pointer into a local first (`s32 *base = gptr; f(&base[k * i]);`) for `addu a0,base,off`. | btlTextWorkLinkIndex |
| lui [hi X lo +far] | Which LO16 a HI16 pairs with when a relocated insn sits between them (jal, LO16 in the delay slot) is the assembler's choice: C objects go through Sony as 2.14, which takes the first free LO16 of that symbol and addend in the unit; the target asm object goes through binutils, which takes the last. C cannot change it and it does not matter: the PRX writer takes each HI16 target from its LO16 and orders them like Sony as. `match check` compares the paired LO16 target (symbol, low half), not its position, so these match; a different target (another addend) still differs. `prx check-prx` is the judge. | btlResumeBgm, evtMesFadeReset |
| lui/addiu base, lw 4(base) | Several header globals read off one base register are one struct or array in retail; separate externs give one lui per global. Record a header gap. | comSelWinUndo, mapSetViewEye |
| clear loop do while | `do { *p = 0; p += N; } while (p != end)` against the while (1) and break form: 15 words off to 8 off; register order still differs. | btlFusionClearQueue |
| lw off(reg) on `s32 X[N]` header global | Header placeholders `extern s32 X[N];` (N 1 to 85): `return X[0];` gives the word load; bare `X` gives addiu (the address). | btlGetActTurnFlag |
| j, nop (thunk) | `void f(args) { g(args); }` gives `j g; nop` when the asm has no v0 result; with an s32 header prototype this makes a proto_fixes row. | cmbSelectDrawPrompt, drawFreeAllPicturesProcB |
| sb/lbu on s32 global | A global the asm reads or writes as a byte (sb, lbu) cannot match with its s32 header type: proto_fixes row. | fldSetBattleFieldId |
| sw, sw (reversed) | Two or more adjacent independent stores at the end of a block or before a call come out in the reverse of source order: write them in the reverse of the asm (and Hex-Rays) order. | fldSpriteInitWork, func_089640E0 |
| beqzl, sw in delay | `for (p = x->head; p != NULL; p = p->next) {...} x->head = NULL;`: the rotated for gives beqzl with the tail store in the delay slot; Hex-Rays if/else with the store duplicated is the same code. | func_089640E0 |
| addiu p,p,K (pointer IV), lw 0(p) | Hex-Rays `while (n != ++i)` with a pointer stepped by the record size is a plain `for (i = 0; i < n; i++, p++) if (p->x) ...`: walk a record pointer, not `tbl->objs[i]` (gives lw K(base)). Load the count into a local first when retail has `beq count,i`. | btlCheckEffectSlotUsedCalc, efcCheckPoolBusy |
| beqzl, bnel (list search) | Hex-Rays peels the first node of a linked list search (`if (head) { if (head->id == x) return head; for (i = head->next; ...) }`): write one `for (p = head; p != NULL; p = p->next) if (p->id == x) return p; return NULL;`. | fldFindCharaObj, evtAtexFind |
| beq, beq (two value dispatch), move a3,a1 | `if (v == 1) {...; return 0;} if (v == 2) ...; return 0;` schedules differently (19 words off); a `switch` with `break`s and one `return 0` matches. | btlPersonaPicLoadCallback |
| lui/addiu [next symbol] | `p != &arr[N]` (one past the end) is named as the next global in the target asm (emtTaskPool+0x80 = emtTaskSpeed): same address, the check reports it as a symbol difference. | emtClearTaskPool |
| lbu off+lo (LOBYTE) | `(u8)s->s16member` as an index narrows the load to lbu of the low byte; no extra andi. | efcChillDrillUpdateAttack |
| block copy lw x8, sw x8 | A word aligned struct copy (`a = b`) of 0x2C bytes gives the 4 word loop plus tail words; a struct type on both sides matches it (cmbMapWork). | cmbRestoreMapWork |
| sw 0(b), sw 0x1C(p), sw 4..0x18(p) | A 32-byte zero block stored first word, last word, then the rest off base+off is the memset/block-clear order: `memset(&s->m, 0, 32)` reproduces it; retail also reloads the global base after it (alias-set 0 clear, a sub-struct type), which memset on a member does not. | R0005 btlDrawFusionContinueWinInit |
| lw before sw (s32) | s32 fields read for call args stay ahead of an s32 member store only when read into locals before the store; reading them in the call args lets gcc hoist the store above them. | R0005 efcMaelstromInitModel |
| sll 10, sll 6 (group), sll 6, sll 2 (index) | `sys->rec[group * 16 + index]` folds into one product; retail scales each term apart: write `&(sys->rec + group * 16)[index]`. | efcFoamyLoverUpdateShard |
| li, sb (btlSeqAdd* tail) | The byte stores after the bound check come out with the last source store first and the rest in source order: retail `sb index; sb 0; sb 1` is `p->seqCmdTableIndex = K; p->seqValue = V; p->index = a1;`, retail `sb 3; sb 0; sb 1; sb 2` puts the mode store last. Hex-Rays order or the full reverse gives 4 to 8 words off. | R0009 btlSeqAddStartEffectProcB, btlSeqAddSetFusionSpell |
| lw before sw (pointer member) | Retail loads s32 fields (slot->valueB, ptrC) ahead of `obj->slot = slot` while gcc keeps them after: the stored member is a pointer in retail (TBAA: an s32 member store aliases s32 loads, a pointer store does not). Header gap, not a source shape; locals before the store only half fix it. | R0006 efcUnseasonableBloomInitModel, efcFrenzyInitModel |
| blez, slti (no addiu/sltiu range) | `x > 0 && x < 4` in one condition folds to `(unsigned)(x - 1) < 3`; retail separate blez and slti come from nested `if (x > 0) { if (x < 4) ... }`. | R0006 cmpRetireUpdate |
| sll x2 chains, addu (record index) | Retail scales two indices separately (`g*0x440 + i*0x44` as two shift-add chains): write `&(sys->rec + g * 16 + i)->member`; `rec[g * 16 + i]` adds first and scales once, a local `&rec[g * 16]` costs a word. | R0009 efcEarthsAngerUpdateShard |
| sll 10/sll 6 + sll 6/sll 2 (two scaled adds) | `&sys->rec[g * 16 + i]` scales the sum once; retail g*1088 and i*68 computed apart is `sys->rec + g * 16 + i` (two pointer adds). | R0006 efcGaruUpdateHit, efcBufuUpdateShard |
| sb, sb, sb after a join (btlSeq*) | Three stores into one record after an if join come out rotated: source A, B, C gives C, A, B. Write the asm first store last (cmd, value, index for retail index, cmd, value). | R0006 btlSeqAddReviveUnit |
| lh on a u16 member | A u16 member read with lh (sprite index passed to sprObjFree(s16)): assign it to an `s16` local; gcc narrows the load, no cast needed. | R0009 efcBreikonzertUpdateShot |
| sll 10/sll 6 (group), sll 6/sll 2 (index) on `efcRec44_t rec[3][16]` | With the 2D efcSys_t.rec, `&sys->rec[g][i].m` reorders the index loads and registers (12 words); `&(sys->rec[g] + i)->m` (row pointer plus index) gives retail's two separately scaled terms. | R0008 efcThunderInfernoUpdateHit, efcSkillSleepingSpell |
