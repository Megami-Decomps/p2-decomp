#include "common.h"
#include "battle/btlAttack.h"
#include "battle/btlMenu.h"
#include "battle/btlMenuCmd.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "section/bss_0001.h"

INCLUDE_ASM(btlMenuAttackResetTarget);
INCLUDE_ASM(btlMenuAttackInitTarget);
INCLUDE_ASM(btlMenuAttackTargetEnd);
INCLUDE_ASM(btlMenuAttackUpdateTarget);

#ifdef NON_MATCHING
/* 1 of 34 words differ: code matches; only diff is j to spurious symbol func_0892D1C8 (=btlGetSkillErrorMes+0x20) in the target, remove that symbol */
s32 btlGetSkillErrorMes(datSkill skillId)
{
    s16 id = skillId;

    if ((sysRequestBattleValueB || btlCheckNoEscapeArea() == 1) && id == 78) {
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

INCLUDE_ASM(btlCmdListCheck_Skill);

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
INCLUDE_ASM(func_0892DBD8);
INCLUDE_ASM(func_0892DBE8);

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
