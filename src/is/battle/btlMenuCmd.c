#include "common.h"
#include "battle/btlAttack.h"
#include "battle/btlMenu.h"
#include "battle/btlMenuCmd.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/frmForm.h"
#include "lib/crt/crt0.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"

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

#ifdef NON_MATCHING
/* 0 of 34 words differ: code matches; only diff is j to spurious symbol func_0892D1C8 (=btlGetSkillErrorMes+0x20) in the target, remove that symbol */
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
#else
INCLUDE_ASM(btlGetSkillErrorMes);
#endif

#ifdef NON_MATCHING
/* 56 of 58 words differ: retest */
s32 btlCmdListCheck_Skill(void)
{
    s8 index = frmUnitWork->unit[(u8)btlCmdMenuWork.order[btlCmdMenuWork.orderPos]].index;
    btlPartyRec_t *rec = &btlPartyRec[index];
    s32 sp;

    btlGetUnitStatus(index);
    sp = rec->sp - frmGetPersonaSpCost(btlCmdMenuWork.order[btlCmdMenuWork.orderPos]);
    btlSkillSpError = 0;
    if (sp < 0) {
        btlSkillSpError = 4;
    }
    if (rec->cmdMaskTableIndex == 6) {
        btlSkillSpError = 2;
    }
    return btlSkillSpError == 0;
}
#else
INCLUDE_ASM(btlCmdListCheck_Skill);
#endif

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

INCLUDE_ASM(btlCmdListSetCursor);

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
