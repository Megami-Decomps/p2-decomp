#include "common.h"
#include "battle/btlBg.h"
#include "battle/btlMain.h"

INCLUDE_ASM(btlSetResultScale);

s32 btlGetResultScale(void)
{
    return btlResultScale;
}

void j_btlUpdateResultFrame(s32 a1)
{
    btlUpdateResultFrame();
}

void btlSetResultActive(s32 a1)
{
    btlResultActive = a1;
}

s32 btlGetResultActive(void)
{
    return btlResultActive;
}

INCLUDE_ASM(btlResultShowBanner);
INCLUDE_ASM(btlResultShowBannerDraw);
INCLUDE_ASM(btlCheckPersonaNotOwnedProc);
INCLUDE_ASM(btlCheckPersonaNotOwned);
INCLUDE_ASM(btlRollItemDrop);
INCLUDE_ASM(btlAddTotalExpRecord);
INCLUDE_ASM(btlCalcLevelUp);
INCLUDE_ASM(btlResultCalcLevelUpGains);
INCLUDE_ASM(btlSkipWinLearnSkillProc);
INCLUDE_ASM(btlResultExpWinResetCount);
INCLUDE_ASM(btlSkipWin_LearnSkill);
INCLUDE_ASM(btlSkipWin_RankUp);
INCLUDE_ASM(btlSkipWin_StatUp);
INCLUDE_ASM(btlSetResult);
INCLUDE_ASM(btlResultStartExp);
INCLUDE_ASM(btlSkipWin_Mutate);
INCLUDE_ASM(btlResultRunBanner);
INCLUDE_ASM(btlResultWinQuote);
INCLUDE_ASM(btlGiveExp);
INCLUDE_ASM(btlResultGiveExp);
INCLUDE_ASM(btlResultUpdateExp);
INCLUDE_ASM(btlResultMain);
INCLUDE_ASM(btlBgInitWorkCalc);
INCLUDE_ASM(btlBgInitWork);
INCLUDE_ASM(btlLoadBgEntrySet);
INCLUDE_ASM(btlLoadBgEntrySetB);

s32 btlLoadBgEntryGet(s32 a1)
{
    return btlBgFileAddrs[a1];
}

INCLUDE_ASM(btlLoadBgEntry);
INCLUDE_ASM(btlBgFreeEffectGet);
INCLUDE_ASM(btlBgFreeEffectInit);
INCLUDE_ASM(btlBgFreeEffectProc);
INCLUDE_ASM(btlBgFreeEffectGetB);
INCLUDE_ASM(btlBgFreeEffect);
INCLUDE_ASM(btlBgFreeEffectProcB);
INCLUDE_ASM(btlBgUpdatePalette);
INCLUDE_ASM(btlResultMainNopProc);

void btlResultMainNop(void)
{
}

void btlBgInitNopId1(void)
{
}

INCLUDE_ASM(btlBgInitNopIdCalc);
INCLUDE_ASM(btlBgInitNopIdGet);
INCLUDE_ASM(btlBgInitNopIdSet);
INCLUDE_ASM(btlBgInitNopIdSetB);
INCLUDE_ASM(btlBgInitNopIdGetB);
INCLUDE_ASM(btlBgDrawWaveWait);
INCLUDE_ASM(btlBgDrawWave);
INCLUDE_ASM(drawCmdDrawClutTex);
INCLUDE_ASM(drawCmdDrawClutTexBlend);
INCLUDE_ASM(btlBgLoadEntry);
INCLUDE_ASM(btlBgLoadEntrySet);
INCLUDE_ASM(btlBgLoadEntryUpdate);
INCLUDE_ASM(btlBgInitDefaultProc);
INCLUDE_ASM(btlBgInitDefault);
INCLUDE_ASM(btlBgInitEffect);
INCLUDE_ASM(btlDrawBgProc);
INCLUDE_ASM(btlDrawBg);
INCLUDE_ASM(btlLoadBg);

void btlBgDrawNopId0(void)
{
}

void btlBgDrawNopId1(void)
{
}

void btlBgDrawNopId2(void)
{
}

void drawCmdDrawClutTexBlendNop(void)
{
}

void btlBgDrawNopId3(void)
{
}

void btlBgDrawNopId4(void)
{
}

INCLUDE_ASM(btlBgTableDrawId5);
