#include "common.h"
#include "camp/cmpConsumable.h"
#include "camp/cmpSkill.h"
#include "lib/libc/libc.h"

INCLUDE_ASM(comGetItemCatPrefixCalc);
INCLUDE_ASM(menuGetTextColor);
INCLUDE_ASM(menuDrawStatusIcon);
INCLUDE_ASM(menuDrawStatusIconDraw);
INCLUDE_ASM(mmpMemberDrawPortraitDraw);
INCLUDE_ASM(btlDrawActionNameDraw);
INCLUDE_ASM(menuDrawSkillName);
INCLUDE_ASM(fontDrawIconCharDraw);
INCLUDE_ASM(evtMesSetSkillIconText);
INCLUDE_ASM(func_0885A2B4);
INCLUDE_ASM(drawSkillIcon);
INCLUDE_ASM(stsDrawSkillName);
INCLUDE_ASM(cmpSkillClearCast);

void cmpSkillClearCastNop(void)
{
}

INCLUDE_ASM(cmpFindPartyMemberSlot);
INCLUDE_ASM(cmpSkillGetMemberId);
INCLUDE_ASM(cmpCheckSkillUsable);

void cmpCheckSkillUsableNop(void)
{
}

INCLUDE_ASM(cmpSkillRunMode);
INCLUDE_ASM(cmpSkillUpdateReturn);

s32 cmpGetSkillMode(void)
{
    return cmpSkillMode[0];
}

void cmpSkillGetCounts(u32 *a1, u32 *a2)
{
    *a1 = cmpSkillCount;
    *a2 = cmpSkillDrawListValueB;
}

INCLUDE_ASM(cmpSkillClearCastFlag);

s32 cmpSkillCheckCastMode(void)
{
    return cmpSkillUpdateCastFlagD == 1;
}

INCLUDE_ASM(cmpSkillInitCursor);
INCLUDE_ASM(cmpSkillDrawList);
INCLUDE_ASM(cmpPlayFlashWipe);
INCLUDE_ASM(cmpSkillSetupParty);
INCLUDE_ASM(cmpSkillUpdateList);
INCLUDE_ASM(cmpSkillUpdateCast);
INCLUDE_ASM(cmpSkillUpdateTarget);

void cmpConsumableClearBuf(void)
{
    memset(cmpConsumableBuf, -1, 0x200);
}
