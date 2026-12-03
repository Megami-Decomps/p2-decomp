#include "common.h"
#include "camp/cmpConsumable.h"
#include "camp/cmpSkill.h"
#include "lib/libc/libc.h"
#include "system/sysMain.h"

INCLUDE_ASM(comGetItemCatPrefixCalc);
INCLUDE_ASM(menuGetTextColor);

#ifdef NON_MATCHING
/* 21 of 52 words differ: float literal relocs (lit_F16/lit_F80 vs .rodata.cst4) plus branch sense (retail falls through to flags>=9 with -128/16 defaults) and f14 load placement; tried if/else, defaults-then-override, shared size var */
s32 menuDrawStatusIcon(u8 flags, u32 a2, s32 a3, s32 a4)
{
    s32 color = 0;
    s32 col;
    s32 row;
    f32 u;
    f32 v;
    f32 size;

    if (flags) {
        color = menuTextColorTable[flags & 0xF];
        col = -128;
        row = 16;
        if (flags < 9) {
            col = 0;
            row = 0;
        }
        col = col + flags * 16 - 16;
        if (flags == 29) {
            size = 16.0f;
            u = 80.0f;
            v = size;
        } else {
            size = 16.0f;
            u = col;
            v = row;
        }
        drawCmdCreateSprite(58, a2, -1, u, v, size, size, a3, a4);
    }
    return color;
}
#else
INCLUDE_ASM(menuDrawStatusIcon);
#endif

INCLUDE_ASM(menuDrawStatusIconDraw);
INCLUDE_ASM(mmpMemberDrawPortraitDraw);
INCLUDE_ASM(btlDrawActionNameDraw);
INCLUDE_ASM(menuDrawSkillName);
INCLUDE_ASM(fontDrawIconCharDraw);
INCLUDE_ASM(evtMesSetSkillIconText);
INCLUDE_ASM(fontDrawIconSprite);
INCLUDE_ASM(drawSkillIcon);
INCLUDE_ASM(stsDrawSkillName);

void cmpSkillClearCast(void)
{
    cmpSkillUserId[0] = 0;
    cmpSkillUserId[1] = 0;
    cmpSkillUserId[2] = 0;
}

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
