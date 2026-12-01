#include "common.h"
#include "camp/cmpTop.h"
#include "menu/menuCommon.h"
#include "menu/mmpAnalyzeMember.h"
#include "section/bss_0001.h"
#include "system/sysMain.h"

INCLUDE_ASM(mmpAnalyzeStartMoves);

s32 mmpAnalyzeCheckArcanaFocus(void)
{
    return mmpAnalyzeArcanaFocus;
}

INCLUDE_ASM(mmpAnalyzeSetMode);

s32 mmpAnalyzeUpdateContractMove(s32 unused)
{
    return menuMoveUpdate(unused, &mmpAnalyzeContractMove);
}

s32 mmpAnalyzeUpdateListMove(s32 unused)
{
    return menuMoveUpdate(unused, &mmpAnalyzeListMove);
}

s32 mmpAnalyzeSetListMoveStill(void)
{
    return menuMoveStart(&mmpAnalyzeListMove, 55, 26, 55, 26, 1, 0, 4);
}

void mmpAnalyzeSetDrawOn(s32 on)
{
    mmpAnalyzeDrawOn = on;
}

void mmpAnalyzeSetWin(s32 win)
{
    mmpAnalyzeWin = win;
}

s32 mmpAnalyzeGetReturnMode(s32 unused)
{
  return mmpAnalyzeReturnMode;
}

s32 mmpAnalyzeGetArcanaFocus(s32 unused)
{
    return mmpAnalyzeArcanaFocus;
}

s32 mmpAnalyzeGetMode(void)
{
    return mmpAnalyzeMode;
}

INCLUDE_ASM(mmpAnalyzeDrawList);
INCLUDE_ASM(mmpAnalyzeDrawContractFrame);
INCLUDE_ASM(mmpAnalyzeDrawDemonFrames);
INCLUDE_ASM(mmpAnalyzeDrawBattleFrames);
INCLUDE_ASM(mmpAnalyzeDrawPersonaFrames);

s32 mmpAnalyzeUpdateModelBoxMove(s32 unused)
{
    return menuMoveUpdate(unused, &mmpAnalyzeModelBoxMove);
}

INCLUDE_ASM(mmpAnalyzeUpdateStatusMoves);
INCLUDE_ASM(mmpAnalyzeDrawArcanaList);
INCLUDE_ASM(mmpAnalyzeDrawEntryList);
INCLUDE_ASM(mmpAnalyzeInitPicture);
INCLUDE_ASM(mmpAnalyzeFreePicture);
INCLUDE_ASM(mmpAnalyzeDrawContractList);
INCLUDE_ASM(mmpAnalyzeInitBattle);
INCLUDE_ASM(mmpAnalyzeBattleMain);
INCLUDE_ASM(mmpAnalyzeDrawBattleHelp);
INCLUDE_ASM(mmpAnalyzeWaitMoves);
INCLUDE_ASM(mmpAnalyzeInit);
INCLUDE_ASM(mmpAnalyzeDraw);
INCLUDE_ASM(mmpAnalyzeMain);
INCLUDE_ASM(mmpMemberReset);
INCLUDE_ASM(mmpMemberStartMoves);
INCLUDE_ASM(mmpMemberSetMode);

s32 mmpMemberUpdatePortraitMove(s32 unused)
{
    return menuMoveUpdate(unused, &mmpMemberPortraitMove);
}

s32 mmpMemberUpdateProfileMove(s32 unused)
{
    return menuMoveUpdate(unused, &mmpMemberProfileMove);
}

s32 mmpMemberUpdateSummaryMove(s32 unused)
{
    return menuMoveUpdate(unused, &mmpMemberSummaryMove);
}

void mmpMemberSetWin(menuWin_t *mmpWork8CEC708)
{
    mmpMemberWin = mmpWork8CEC708;
}

void mmpMemberSetWinNop(void)
{
}

void mmpMemberSetDrawOn(s32 on)
{
    mmpMemberDrawOn = on;
}

s32 mmpMemberGetMode(void)
{
    return mmpMemberMode;
}

s32 mmpMemberGetModeRet0(void)
{
    return 0;
}

INCLUDE_ASM(mmpMemberDrawPortrait);
INCLUDE_ASM(mmpMemberDrawLevel);
INCLUDE_ASM(mmpMemberGetHelpText);
INCLUDE_ASM(mmpMemberRestoreCursor);
INCLUDE_ASM(mmpMemberStartStatusMoves);
INCLUDE_ASM(mmpMemberSetCursor);
INCLUDE_ASM(mmpMemberUpdateMoves);
INCLUDE_ASM(mmpMemberWaitMoves);
INCLUDE_ASM(mmpMemberBattleMain);
INCLUDE_ASM(mmpMemberMain);
INCLUDE_ASM(mmpMemberDrawSummary);
INCLUDE_ASM(mmpMemberDraw);
INCLUDE_ASM(mmpMemberBattleDraw);
INCLUDE_ASM(mmpCondInit);
INCLUDE_ASM(mmpCondMain);
INCLUDE_ASM(mmpCondDraw);
INCLUDE_ASM(mmpFreeMapPictures);

void mmpFreeMapPicturesNop(void)
{
}

void mmpWaitPartyMovePreNop(void)
{
}

void mmpSetPartyMoveMode(s32 a1)
{
    mmpPartyMoveMode = a1;
}

INCLUDE_ASM(mmpWaitPartyMove);
INCLUDE_ASM(mmpSaveSpotResult);
INCLUDE_ASM(mmpLoadMapPicEntry);
INCLUDE_ASM(mmpDrawMapTitle);
INCLUDE_ASM(mmpModeFuncTableProcId12);

void mmpModeFuncTableDrawId9()
{
    sysFlushPendingFrames();
    drawFadeInBlack(16);
    mmpModeState = 19;
}

INCLUDE_ASM(mmpModeDistrictWinOpen);

void mmpFadeSet(s32 a1)
{
}

void mmpFadeInside(s32 a1, s32 a2, s32 a3)
{
}

s32 mmpFadeWait(void)
{
    return 1;
}

INCLUDE_ASM(mmpRunBranchEvent);
INCLUDE_ASM(mmpInitInventory);
INCLUDE_ASM(mmpRestoreLocation);
INCLUDE_ASM(mmpLoadDungeon);
INCLUDE_ASM(mmpInitSpotsProc);

s32 mmpDistrictWinUpdate(menuWin_t *win)
{
    s32 result;
    s32 updated;

    updated = menuWinUpdateOpen(win);
    result = menuUpdateBarMoves();
    if (!(updated | result)) {
        menuWinSetUpdate(win->index, mmpDistrictWinDecide);
        win->input = 1;
        return 1;
    }
    return result;
}

INCLUDE_ASM(mmpGetLocationLabel);
INCLUDE_ASM(mmpDrawDistrictMenu);
INCLUDE_ASM(mmpInitSpots);
INCLUDE_ASM(mmpInitSpotScriptWork);
INCLUDE_ASM(mmpLoadDistrictEntry);
INCLUDE_ASM(mmpStartLoadDistrict);
INCLUDE_ASM(mmpFreeLoadWork);
INCLUDE_ASM(mmpModePartyMove);
INCLUDE_ASM(mmpDistrictMenuInit);
INCLUDE_ASM(mmpDistrictWinDecide);
INCLUDE_ASM(mmpDrawFacilitySelect);
INCLUDE_ASM(mmpModeInit);
INCLUDE_ASM(mmpModeLoadDistrict);
INCLUDE_ASM(mmpInitWork);
INCLUDE_ASM(mmpEnterDebug);

void mmpEnter(void)
{
    mmpInitWork(0);
}

INCLUDE_ASM(mmpModeWinInitProcB);
INCLUDE_ASM(mmpGetSpotIconUvSet);
INCLUDE_ASM(mmpGetSpotIconUv);
INCLUDE_ASM(mmpModeStartCampProc);

void mmpModeStartCamp()
{
    mmpSaveSpotResult();
    cmpStart();
    mmpModeState = 14;
}

INCLUDE_ASM(mmpModeWinWait);

void mmpModeFuncTableProcId5()
{
    cmpStart();
    mmpSaveSpotResult();
    mmpModeState = 15;
}

INCLUDE_ASM(mmpModeDistrictMenu);
INCLUDE_ASM(mmpModeDistrictFadeIn);
INCLUDE_ASM(mmpModeFuncTableDrawId16);

void mmpModeFuncTableDrawId7()
{
    sysFlushPendingFrames();
    drawFadeInBlack(16);
    mmpModeState = 17;
}

INCLUDE_ASM(mmpModeWaitFade);
INCLUDE_ASM(mmpStartSpotScript);
INCLUDE_ASM(mmpRunSpotScript);
INCLUDE_ASM(mmpModeWinInitProcC);
INCLUDE_ASM(mmpModeWinInit);
INCLUDE_ASM(mmpDrawWin);
INCLUDE_ASM(mmpModeFuncTableRunId13);
INCLUDE_ASM(mmpGetSpotIdCalc);
INCLUDE_ASM(mmpGetSpotId);
INCLUDE_ASM(mmpUpdateSpotCursorSet);
INCLUDE_ASM(mmpUpdateSpotCursor);
INCLUDE_ASM(mmpGetSelectedSpot);
INCLUDE_ASM(mmpMoveCursorSpot);

#ifdef NON_MATCHING
/* 15 of 18 words differ: 15 of 18: asm also branches on sum < 0 (bltz) and stores the clamp value there; pc only has the > max test */
s32 sysAddMoney(s32 a1)
{
  s32 v1;
  s32 v2;
  v1 = sysGameWork.money + a1;
  v2 = sysGameWork.money + a1 <= 999999999;
  if (!v2)
  {
    sysGameWork.money = 999999999;
    return 1;
  }
  sysGameWork.money = v1;
  return 1;
}
#else
INCLUDE_ASM(sysAddMoney);
#endif

#ifdef NON_MATCHING
/* 1 of 18 words differ: nonmatch: 1 word, compare and branch order */
s32 sysAddCoin(s32 n)
{
  s32 v1;
  s32 v3;

  v1 = sysGameWork.delta + n;
  v3 = 1;
  if ( (s32)(sysGameWork.delta + n) > 9999999 )
  {
    sysGameWork.delta = 9999999;
    return v3;
  }
  v3 = -1;
  if ( v1 < 0 )
    return v3;
  sysGameWork.delta = v1;
  return 0;
}
#else
INCLUDE_ASM(sysAddCoin);
#endif
