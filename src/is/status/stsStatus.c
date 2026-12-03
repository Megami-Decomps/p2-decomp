#include "common.h"
#include "lib/libc/libc.h"
#include "section/bss_0001.h"
#include "status/stsStatus.h"

INCLUDE_ASM(stsSetupStatusObjsCore);
INCLUDE_ASM(stsDrawStatusResist);

void stsDrawStatusResistNop(void)
{
}

void stsDrawStatusBasicPreNop(void)
{
}

INCLUDE_ASM(stsDrawStatusBasic);
INCLUDE_ASM(stsDrawStatusCardFullAlpha);
INCLUDE_ASM(stsDrawStatusCardFull);
INCLUDE_ASM(stsDrawStatusCardAlpha);
INCLUDE_ASM(stsDrawStatusCard);

void stsDrawStatusCardNop(void)
{
}

void stsDrawStatusParamsAlphaPreNop(void)
{
}

void stsDrawStatusCardNopB(void)
{
}

void stsDrawStatusCardNopC(void)
{
}

void stsDrawStatusCardNopD(void)
{
}

void stsDrawStatusCardNopE(void)
{
}

void stsDrawStatusCardNopF(void)
{
}

void stsDrawStatusCardNopG(void)
{
}

void stsDrawStatusCardNopH(void)
{
}

INCLUDE_ASM(stsDrawStatusParamsCore);
INCLUDE_ASM(stsDrawStatusParamsAlpha);
INCLUDE_ASM(stsDrawStatusParams);
INCLUDE_ASM(stsDrawStatusPersonalityCore);
INCLUDE_ASM(stsDrawStatusPersonalityAlpha);
INCLUDE_ASM(stsDrawStatusPersonality);
INCLUDE_ASM(stsSetStatusHelp);

void stsSetStatusHelpNop(void)
{
}

void stsBuildSkillListPreNop(void)
{
}

void stsSetStatusHelpNopB(void)
{
}

void stsSetStatusHelpNopC(void)
{
}

void stsSetStatusHelpNopD(void)
{
}

void stsSetStatusHelpNopE(void)
{
}

INCLUDE_ASM(stsBuildSkillList);

void stsBuildSkillListNop(void)
{
}

void stsDrawStatusEquipAlphaPreNop(void)
{
}

void stsBuildSkillListNopB(void)
{
}

void stsBuildSkillListNopC(void)
{
}

INCLUDE_ASM(stsDrawStatusEquipCore);

void stsDrawStatusEquipAlpha(u8 unit, u8 kind, u32 layer, s32 x, s32 y, s32 alphaPercent)
{
    stsDrawStatusEquipCore(unit, kind, layer, x, y, alphaPercent);
}

INCLUDE_ASM(stsDrawStatusEquip);

void stsDrawStatusEquipNop(void)
{
}

datSkill stsGetFirstSkillId(u8 unit)
{
    return stsSkillList[8 * unit];
}

void stsGetFirstSkillIdNop(void)
{
}

INCLUDE_ASM(stsSetSkillRowColor);

s32 stsCheckSkillHelpMoving(void)
{
    return stsSkillHelpState == 0 || stsSkillHelpState == 2;
}

INCLUDE_ASM(stsDrawSkillHelp);
INCLUDE_ASM(stsUpdateSkillCursor);
INCLUDE_ASM(stsResetSkillCursor);

void stsResetSkillCursorNop(void)
{
}

void stsSetSkillHelpOpenPreNop(void)
{
}

void stsResetSkillCursorNopB(void)
{
}

void stsResetSkillCursorNopC(void)
{
}

void stsResetSkillCursorNopD(void)
{
}

void stsResetSkillCursorNopE(void)
{
}

INCLUDE_ASM(stsSetSkillHelpOpen);
INCLUDE_ASM(stsSetupStatusObjs);
INCLUDE_ASM(stsDrawSkillListCore);

u32 stsDrawSkillListAlpha(u32 layer, s32 x, s32 y, u8 unit, s32 alphaPercent)
{
    return stsDrawSkillListCore(layer, x, y, unit, alphaPercent);
}

INCLUDE_ASM(stsDrawSkillList);
INCLUDE_ASM(stsDrawSkillListColorCore);

s32 stsDrawSkillListColorAlpha(u32 layer, s32 x, s32 y, u8 unit, s32 alphaPercent, s32 mode)
{
    return stsDrawSkillListColorCore(layer, x, y, unit, alphaPercent, mode);
}

INCLUDE_ASM(stsDrawSkillListColor);

void stsDrawSkillListColorNop(void)
{
}

void perBuildPartyListPreNop(void)
{
}

void perBuildPartyList(void)
{
    sysGameRec_t *member = sysGameWork.member;
    s32 n;
    s32 i;

    memset(&perPartyList, 0, sizeof(perPartyList));
    for (i = 0, n = 0; i < 6; i++, member++) {
        if (member->flags & 0x10) {
            perPartyList.slot[n++] = i;
            perPartyList.count++;
        }
    }
}

void perBuildPartyListNop(void)
{
}
