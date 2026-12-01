#include "common.h"
#include "battle/btlCmdMenu.h"
#include "camp/cmpTop.h"
#include "dungeon/cmbMap.h"
#include "event/evtScript.h"
#include "menu/menuCommon.h"
#include "menu/menuWin.h"
#include "menu/mmpAnalyzeMember.h"
#include "section/bss_0001.h"
#include "status/stsStatus.h"
#include "system/sysBoot.h"
#include "system/sysItemCount.h"
#include "system/sysMain.h"

INCLUDE_ASM(mmpAnalyzeStartMoves);

s32 mmpAnalyzeCheckArcanaFocus(void)
{
    return mmpAnalyzeBlock.mmpAnalyzeArcanaFocus;
}

INCLUDE_ASM(mmpAnalyzeSetMode);

s32 mmpAnalyzeUpdateContractMove(s32 unused)
{
    return menuMoveUpdate(unused, &mmpAnalyzeBlock.mmpAnalyzeContractMove);
}

s32 mmpAnalyzeUpdateListMove(s32 unused)
{
    return menuMoveUpdate(unused, &mmpAnalyzeBlock.mmpAnalyzeListMove);
}

s32 mmpAnalyzeSetListMoveStill(void)
{
    return menuMoveStart(&mmpAnalyzeBlock.mmpAnalyzeListMove, 55, 26, 55, 26, 1, 0, 4);
}

void mmpAnalyzeSetDrawOn(s32 on)
{
    mmpAnalyzeDrawOn = on;
}

void mmpAnalyzeSetWin(s32 win)
{
    mmpAnalyzeBlock.mmpAnalyzeWin = win;
}

s32 mmpAnalyzeGetReturnMode(s32 unused)
{
  return mmpAnalyzeBlock.mmpAnalyzeReturnMode;
}

s32 mmpAnalyzeGetArcanaFocus(s32 unused)
{
    return mmpAnalyzeBlock.mmpAnalyzeArcanaFocus;
}

s32 mmpAnalyzeGetMode(void)
{
    return mmpAnalyzeBlock.mmpAnalyzeMode;
}

INCLUDE_ASM(mmpAnalyzeDrawList);
INCLUDE_ASM(mmpAnalyzeDrawContractFrame);
INCLUDE_ASM(mmpAnalyzeDrawDemonFrames);
INCLUDE_ASM(mmpAnalyzeDrawBattleFrames);
INCLUDE_ASM(mmpAnalyzeDrawPersonaFrames);

s32 mmpAnalyzeUpdateModelBoxMove(s32 unused)
{
    return menuMoveUpdate(unused, &mmpAnalyzeBlock.mmpAnalyzeModelBoxMove);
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

#ifdef NON_MATCHING
/* 274 of 242 words differ: retest */
void mmpAnalyzeDraw(void)
{
    if (mmpAnalyzeDrawOn == 0) {
        return;
    }
    switch (mmpAnalyzeBlock.mmpAnalyzeMode) {
    case 0:
        mmpAnalyzeDrawList(0);
        mmpAnalyzeDrawArcanaList();
        mmpAnalyzeDrawEntryList(0);
        break;
    case 1:
        mmpAnalyzeDrawList(1);
        mmpAnalyzeDrawArcanaList();
        mmpAnalyzeDrawEntryList(1);
        if (mmpAnalyzeBlock.mmpAnalyzePicture != 0 && mmpAnalyzeBlock.mmpAnalyzePictureDirty == 0 && (mmpAnalyzeBlock.mmpAnalyzeMode == 0 || mmpAnalyzeBlock.mmpAnalyzeListKind != 0)) {
            menuDrawTexture(0x1B, mmpAnalyzeBlock.mmpAnalyzePicture, (s16)(mmpAnalyzeBlock.mmpAnalyzePictureMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzePictureMove.y >> 16), -1);
        }
        break;
    case 2:
        mmpAnalyzeDrawPersonaFrames();
        stsDrawStatusCardFull(0x17, (s16)(mmpAnalyzeBlock.mmpAnalyzeCardMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzeCardMove.y >> 16), 0, 1);
        stsDrawStatusParams(0, 0x17, (s16)(mmpAnalyzeBlock.mmpAnalyzeParamMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzeParamMove.y >> 16));
        stsDrawStatusPersonality(0x17, mmpAnalyzeBlock.mmpAnalyzePersonalityMove.x >> 16, mmpAnalyzeBlock.mmpAnalyzePersonalityMove.y >> 16, 0, 1);
        if (mmpAnalyzeBlock.mmpAnalyzePicture != 0 && mmpAnalyzeBlock.mmpAnalyzePictureDirty == 0 && (mmpAnalyzeBlock.mmpAnalyzeMode == 0 || mmpAnalyzeBlock.mmpAnalyzeListKind != 0)) {
            menuDrawTexture(0x1B, mmpAnalyzeBlock.mmpAnalyzePicture, (s16)(mmpAnalyzeBlock.mmpAnalyzePictureMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzePictureMove.y >> 16), -1);
        }
        if (mmpAnalyzeArrowsOn != 0) {
            menuDrawSideArrow(0x1B, 0, 356, 24, 0, mmpAnalyzeBlock.mmpAnalyzeArrowLeftNudge);
            menuDrawSideArrow(0x1B, 1, 454, 24, 0, mmpAnalyzeBlock.mmpAnalyzeArrowRightNudge);
            mmpAnalyzeBlock.mmpAnalyzeArrowRightNudge = 0;
            mmpAnalyzeBlock.mmpAnalyzeArrowLeftNudge = 0;
        }
        break;
    case 3:
        mmpAnalyzeDrawPersonaFrames();
        stsDrawSkillHelp(9, 54, 119, -1, 0);
        stsDrawStatusCardFull(0x17, (s16)(mmpAnalyzeBlock.mmpAnalyzeCardMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzeCardMove.y >> 16), 0, 1);
        stsDrawStatusParams(0, 0x17, (s16)(mmpAnalyzeBlock.mmpAnalyzeParamMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzeParamMove.y >> 16));
        stsDrawStatusPersonality(0x17, mmpAnalyzeBlock.mmpAnalyzePersonalityMove.x >> 16, mmpAnalyzeBlock.mmpAnalyzePersonalityMove.y >> 16, 0, 1);
        if (mmpAnalyzeBlock.mmpAnalyzePicture != 0 && mmpAnalyzeBlock.mmpAnalyzePictureDirty == 0 && (mmpAnalyzeBlock.mmpAnalyzeMode == 0 || mmpAnalyzeBlock.mmpAnalyzeListKind != 0)) {
            menuDrawTexture(0x1B, mmpAnalyzeBlock.mmpAnalyzePicture, (s16)(mmpAnalyzeBlock.mmpAnalyzePictureMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzePictureMove.y >> 16), -1);
        }
        break;
    case 4:
        mmpAnalyzeDrawContractFrame();
        mmpAnalyzeDrawContractList();
        break;
    case 5:
        mmpAnalyzeDrawContractFrame();
        menuDialogDraw(0x11);
        mmpAnalyzeDrawContractList();
        break;
    case 6:
        mmpAnalyzeDrawDemonFrames();
        stsDrawStatusCardFull(0x17, (s16)(mmpAnalyzeBlock.mmpAnalyzeCardMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzeCardMove.y >> 16), 0, 0);
        stsDrawStatusParams(0, 0x17, (s16)(mmpAnalyzeBlock.mmpAnalyzeParamMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzeParamMove.y >> 16));
        stsDrawStatusPersonality(0x17, mmpAnalyzeBlock.mmpAnalyzePersonalityMove.x >> 16, mmpAnalyzeBlock.mmpAnalyzePersonalityMove.y >> 16, 0, 0);
        if (mmpAnalyzeArrowsOn != 0) {
            menuDrawSideArrow(0x1B, 0, 356, 24, 0, mmpAnalyzeBlock.mmpAnalyzeArrowLeftNudge);
            menuDrawSideArrow(0x1B, 1, 454, 24, 0, mmpAnalyzeBlock.mmpAnalyzeArrowRightNudge);
            mmpAnalyzeBlock.mmpAnalyzeArrowRightNudge = 0;
            mmpAnalyzeBlock.mmpAnalyzeArrowLeftNudge = 0;
        }
        break;
    case 7:
        mmpAnalyzeDrawDemonFrames();
        stsDrawStatusCardFull(0x17, (s16)(mmpAnalyzeBlock.mmpAnalyzeCardMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzeCardMove.y >> 16), 0, 0);
        stsDrawStatusParams(0, 0x17, (s16)(mmpAnalyzeBlock.mmpAnalyzeParamMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzeParamMove.y >> 16));
        stsDrawStatusPersonality(0x17, mmpAnalyzeBlock.mmpAnalyzePersonalityMove.x >> 16, mmpAnalyzeBlock.mmpAnalyzePersonalityMove.y >> 16, 0, 0);
        stsDrawSkillHelp(9, 54, 119, -1, 0);
        break;
    case 8:
        mmpAnalyzeDrawBattleFrames();
        stsDrawStatusCardFull(0x17, (s16)(mmpAnalyzeBlock.mmpAnalyzeCardMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzeCardMove.y >> 16), 0, 0);
        stsDrawStatusParams(0, 0x17, (s16)(mmpAnalyzeBlock.mmpAnalyzeParamMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzeParamMove.y >> 16));
        stsDrawStatusPersonality(0x17, mmpAnalyzeBlock.mmpAnalyzePersonalityMove.x >> 16, mmpAnalyzeBlock.mmpAnalyzePersonalityMove.y >> 16, 0, 0);
        break;
    case 9:
        mmpAnalyzeDrawBattleFrames();
        stsDrawStatusCardFull(0x17, (s16)(mmpAnalyzeBlock.mmpAnalyzeCardMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzeCardMove.y >> 16), 0, 0);
        stsDrawStatusParams(0, 0x17, (s16)(mmpAnalyzeBlock.mmpAnalyzeParamMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzeParamMove.y >> 16));
        stsDrawStatusPersonality(0x17, mmpAnalyzeBlock.mmpAnalyzePersonalityMove.x >> 16, mmpAnalyzeBlock.mmpAnalyzePersonalityMove.y >> 16, 0, 0);
        stsDrawSkillHelp(9, 54, 119, -1, 0);
        break;
    }
}
#else
INCLUDE_ASM(mmpAnalyzeDraw);
#endif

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

#ifdef NON_MATCHING
/* 590 of 594 words differ: retest */
void mmpMemberDraw(void)
{
    sysGameRec_t *rec;
    char *name;
    u8 buf[256];
    s32 x;
    s32 y;
    s32 alpha;
    s32 cardKind;
    u32 color;
    s32 arrow;

    if (!mmpMemberDrawOn) {
        return;
    }
    switch (mmpMemberMode) {
    case 2:
    case 3:
    case 1:
        if (mmpMemberMode == 1) {
            mmpMemberDrawPortrait();
        }
        if (mmpMemberWin->state >= 2) {
            arrow = mmpMemberArrowTimer + 1;
            mmpMemberArrowTimer = arrow;
            if (arrow >= 61) {
                mmpMemberArrowTimer = 0;
                arrow = 0;
            }
            menuDrawSideArrow(0x24, 0, 356, 24, arrow, mmpMemberArrowLeft);
            menuDrawSideArrow(0x24, 1, 454, 24, mmpMemberArrowTimer, mmpMemberArrowRight);
            mmpMemberArrowRight = 0;
            mmpMemberArrowLeft = 0;
        }
        if (mmpMemberMode == 1) {
            mmpMemberDrawSummary();
        } else {
            menuDrawTexture(0x24, mmpMemberPicture, (s16)(mmpMemberPictureMove.x >> 16),
                            (s16)(mmpMemberPictureMove.y >> 16),
                            ((255 * (s16)(mmpMemberPictureMove.alpha >> 16) / 100) << 24) | 0xFFFFFF);
        }
        x = (s16)(mmpMemberCardMove.x >> 16);
        y = (s16)(mmpMemberCardMove.y >> 16);
        alpha = (s16)(mmpMemberCardMove.alpha >> 16);
        j_menuDrawCardFrame(0x27, x, y, 0, alpha);
        cardKind = 1;
        if (mmpMemberMode == 1) {
            cardKind = 2;
        }
        stsDrawStatusCardFullAlpha(0x22, x, y, 0, cardKind, 255 * alpha / 100);
        x = (s16)(mmpMemberParamMove.x >> 16);
        y = (s16)(mmpMemberParamMove.y >> 16);
        alpha = (s16)(mmpMemberParamMove.alpha >> 16);
        j_menuDrawParamFrame(0x27, x, y, 0, alpha);
        stsDrawStatusParamsAlpha(0, 0x27, x, y, alpha);
        if (mmpMemberMode != 1) {
            alpha = (s16)(mmpMemberPersonalityMove.alpha >> 16);
            x = (s16)(mmpMemberPersonalityMove.x >> 16);
            y = (s16)(mmpMemberPersonalityMove.y >> 16);
            j_menuDrawPersonalityFrame(0x27, x, y, 0, alpha);
            stsDrawStatusPersonalityAlpha(0x26, x, y, 0, 1, alpha);
            x = (s16)(mmpMemberSkillListMove.x >> 16);
            y = (s16)(mmpMemberSkillListMove.y >> 16);
            j_menuDrawSkillListFrame(0x1B, x, y, 0, alpha);
            stsDrawSkillListAlpha(0x17, x, y, 0, alpha);
        }
        if (mmpMemberMode == 3) {
            stsDrawSkillHelp(0x15, 54, 119, -1, 0);
        }
        break;
    default:
        if (mmpMemberMoveInDraw) {
            menuMoveUpdate(5, &mmpMemberPortraitMove);
        }
        mmpMemberDrawPortrait();
        alpha = (s16)(mmpMemberProfileMove.alpha >> 16);
        y = (s16)(mmpMemberProfileMove.y >> 16);
        x = (s16)(mmpMemberProfileMove.x >> 16);
        rec = &sysGameWork.member[perPartyList.slot[mmpMemberWin->cursor]];
        drawCmdCreateSprite(122, 0x27, ((229 * alpha / 100) << 24) | 0xFFFFFF, 0.0f, 0.0f, 376.0f, 119.0f,
                            (float)x, (float)y);
        name = datGetName(18, ((sysGameWork.flags[11] >> 10) & 1) + 2 * rec->id);
        color = ((255 * alpha / 100) << 24) | 0xFFFFFF;
        fontDrawStr(name, x + 21, y + 40, 14, 19, 0x26, color, -1, 255);
        if (rec->id == 1) {
            menuWinResetCursorRepeatProcB(buf);
            name = (char *)buf;
        } else {
            name = mmpCharNameTable[rec->id - 1];
        }
        fontDrawStrRight(name, x + 266, y, 14, 14, 0x26, color, -1, 255);
        drawCmdCreateSprite(117, 0x26, color, 0.0f, 0.0f, 64.0f, 16.0f, (float)(x + 6), (float)y);
        drawCmdCreateSprite(118, 0x26, color, 0.0f, 0.0f, 32.0f, 16.0f, (float)(x + 9), (float)(y + 18));
        fontDrawStrRight(mmpCharProfileTable[2 * rec->id - 2], x + 98, y + 18, 14, 14, 0x26, color, -1, 255);
        drawCmdCreateSprite(118, 0x26, color, 32.0f, 0.0f, 48.0f, 16.0f, (float)(x + 102), (float)(y + 18));
        fontDrawStrRight(mmpCharProfileTable[2 * rec->id - 1], x + 202, y + 18, 14, 14, 0x26, color, -1, 255);
        break;
    }
}
#else
INCLUDE_ASM(mmpMemberDraw);
#endif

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

s32 mmpRunBranchEvent(void)
{
    s32 result;

    eflwRunBranchEvent();
    drawFadeOutBlack(16);
    do {
        sysWaitFrame(0);
        fileBnpUpdateLoad();
    } while (fileGetBnpBusy());
    do {
        sysWaitFrame(0);
        result = drawFadeGetState();
    } while (result);
    return result;
}

#ifdef NON_MATCHING
/* 45 of 68 words differ: stores at the start schedule in a different order than retail (115a, 1156, money, delta, 1155, 1157, 1158); loops and ins ops match; tried Hex-Rays, reverse and split orders */
void mmpInitInventory(s32 keepOpts)
{
    s32 i;

    sysGameWork.delta = 0;
    sysGameWork.money = 5000;
    fldLocation.field_1158 = 0;
    fldLocation.field_1157 = 0;
    fldLocation.field_1155 = -1;
    fldLocation.field_1156 = -1;
    fldLocation.field_115a = -1;
    for (i = 0; i < 0x384; i++) {
        sysGameWork.itemCount[i] = 0;
    }
    sysAddItemCount(1, 3);
    for (i = 0; i < 140; i++) {
        sysGameWork.cardCount[i] = 0;
    }
    if (!keepOpts) {
        sysGameWork.inventoryFlags = sysGameWork.inventoryFlags & 0xFFFFFFF9 | 6;
    }
    sysGameWork.inventoryInitInventoryValue = 13;
    sysGameWork.inventoryFlags = sysGameWork.inventoryFlags & 0x80000187 | 0x82000;
    sysGameWork.inventoryValue = 8;
    fldLocation.cmpSystemWin = NULL;
}
#else
INCLUDE_ASM(mmpInitInventory);
#endif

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
