#include "common.h"
#include "battle/btlAttack.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlMenu.h"
#include "battle/btlMenuCmd.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/frmForm.h"
#include "casino/bngBingo.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcOhm.h"
#include "facility/fclPersona.h"
#include "lib/crt/crt0.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"

#ifdef NON_MATCHING
/* 6 of 5 words differ: nonmatch: retail computes &X[0] into v0 and stores +4 before the X[0] store in the jr delay slot; both orders here keep the sw 0 before the return (extra move). Sonnet: try return in the delay slot via a plain store after the return value is fixed */
s32 *btlMenuAttackResetTarget(void)
{
    s32 *p = &btlMenuAttackTargetValue[0];

    p[1] = 0;
    btlMenuAttackTargetValue[0] = 0;
    return p;
}
#else
INCLUDE_ASM(btlMenuAttackResetTarget);
#endif

INCLUDE_ASM(btlMenuAttackInitTarget);
INCLUDE_ASM(btlMenuAttackTargetEnd);
INCLUDE_ASM(btlMenuAttackUpdateTarget);

s32 btlGetSkillErrorMes(datSkill skillId)
{
    s16 id = skillId;

    if ((fldLocation.encGroupUnits[1] || btlCheckNoEscapeArea() == 1) && id == 78) {
        return 16;
    }
    if (btlValueWork[id].flags & 0x10) {
        return -1;
    }
    return 16;
}

s32 btlCmdListCheck_Skill(void)
{
    s8 index = frmUnitWork->unit[(u8)btlCmdMenuWork.order[btlCmdMenuWork.orderPos]].index;
    sysGameRec_t *rec = &btlPartyRec[index].gameRec;
    s32 sp, cost;

    btlGetUnitStatus(index);
    cost = frmGetPersonaSpCost(btlCmdMenuWork.order[btlCmdMenuWork.orderPos]);
    sp = rec->sp - cost;
    btlSkillSpError = 0;
    if (sp < 0) {
        btlSkillSpError = 4;
    }
    if (rec->cmdMaskTableIndex == 6) {
        btlSkillSpError = 2;
    }
    return btlSkillSpError == 0;
}

void btlCmdListCheck_SkillNop(void)
{
}

void btlMenuSetTargetPreNop(void)
{
}

void btlCmdListCheck_SkillNopB(void)
{
}

void btlMenuSetTarget(s32 *target, datSkill skillId)
{
    btlMenuTargetDest = target;
    btlMenuTargetSkill = skillId;
}

INCLUDE_ASM(btlMenuUpdateTarget);
INCLUDE_ASM(btlMenuSkillTargetEnd);
INCLUDE_ASM(btlMenuSkillInitTarget);
INCLUDE_ASM(btlMenuSkillCheckUsable);
INCLUDE_ASM(btlCheckSkillSp);

void btlMenuSetDefend(void)
{
  frmUnitWork->unit[(u8)btlCmdMenuWork.order[btlCmdMenuWork.orderPos]].cmd = 3;
  btlSetCmdDecided();
}

INCLUDE_ASM(btlMemberListInit);

void btlMemberListSetScroll(s32 pos, s32 y, s32 h)
{
}

INCLUDE_ASM(btlMemberListSetEndLabels);
INCLUDE_ASM(btlMemberListSetOrderMode);
INCLUDE_ASM(btlMemberListSetValue);
INCLUDE_ASM(btlMemberListClearValue);

void btlMemberListClearHighlight(void)
{
  s32 i;
  btlMemberListClearHighlightWork_t *rows;
  i = 0;
  rows = btlMemberListWork->rows;
  do
  {
    ++i;
    rows->flags &= ~0x40;
    ++rows;
  }
  while (i != 15);
}

INCLUDE_ASM(btlMemberListHide);

s32 btlCmdListCheck_Always(void)
{
    return 1;
}

#ifdef NON_MATCHING
/* 66 aligned diffs: loop scheduling, branch layout and saved-register allocation */
void btlCmdListSetCursor(s32 inactive, s32 pos)
{
    btlMemberListClearHighlightWork_t *row;
    s16 y = 3;
    btlMemberListWork_t *work = btlMemberListWork;

    work->flags4 |= 0x24;
    work = btlMemberListWork;
    if (!inactive) {
        y = 14 * pos + 3;
    }
    work->cmdCursorY = y;
    work = btlMemberListWork;
    work->cmdVisible = !inactive;
    if (inactive) {
        work->flagsC |= 0x100;
    } else {
        work->flagsC &= ~0x100;
    }
    row = btlMemberListWork->cmdRows;
    if (__builtin_expect(inactive != 0, 1)) {
        btlCmdListCheckFn *check = btlCmdListCheckTable;
        s32 i = 0;
        s32 end = 6;
        u16 rowY = 3;
        s32 ok = 1;
        s32 shade;

        do {
            s32 flags = (s8)row->flags;
            s32 mask = 0x44;
            flags &= ~0x40;
            row->flags = flags;
            if (pos != i) {
                mask = 4;
            }
            row->flags = (flags | mask) | 0x10;
            row->value = rowY;
            if ((*check)() != ok) {
                shade = 0x50;
                i++;
                row->r = shade;
                check++;
                row->b = shade;
                row->g = shade;
                row++;
                continue;
            }
            shade = -0x80;
            i++;
            row->r = shade;
            check++;
            row->b = shade;
            row->g = shade;
            ++row;
        } while (i != end);
        work = btlMemberListWork;
        goto finish;
    } else {
        btlCmdListCheckFn *check = btlCmdListCheckTable;
        u32 i = 0;
        u16 rowY = 3;
        s32 ok = 1;
        u32 end = 6;
        do {
            s32 flags = (s8)row->flags;
            s8 shade = -0x80;
            row->value = rowY;
            ++i;
            row->flags = (flags & ~0x40) | 0x54;
            if ((*check++)() != ok) {
                shade = 0x50;
            }
            row->g = shade;
            row->r = shade;
            rowY += 14;
            row->b = shade;
            ++row;
        } while (i != end);
    }
    work = btlMemberListWork;
finish:
    work->cmdFlags |= 4;
}
#else
INCLUDE_ASM(btlCmdListSetCursor);
#endif

btlMemberListWork_t *btlCmdListSetCursorPos(s32 a1)
{
    btlMemberListWork->flags4 |= 4;
    btlMemberListWork->cmdCursorY = 14 * a1 + 3;
    return btlMemberListWork;
}

void btlCmdListClearHighlight(void)
{
    btlMemberListClearHighlightWork_t *row = btlMemberListWork->cmdRows;
    s32 i;

    for (i = 0; i < 6; i++, row++) {
        row->flags &= ~0x40;
    }
}

INCLUDE_ASM(btlCmdListHide);
INCLUDE_ASM(btlMemberListSetRows);
INCLUDE_ASM(btlCmdListInitRows);
INCLUDE_ASM(btlMemberListSetCursor);
