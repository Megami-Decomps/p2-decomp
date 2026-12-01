#include "common.h"
#include "menu/menuCommon.h"
#include "menu/menuPartyStatus.h"
#include "section/bss_0001.h"
#include "system/sysMain.h"

s32 *menuGetBattlePartyStatus(s32 a1)
{
    return &menuBattlePartyStatus[34 * a1];
}

INCLUDE_ASM(menuResetPartyStatus);

s32 *menuClearPartyStatus(void)
{
    s32 *result;

    result = menuClearPartyStatusValueB;
    do
    {
        *result = 0;
        ++result;
    } while (result != &menuPartyStatusMember);
    return result;
}

INCLUDE_ASM(menuSetPartyStatus);

s32 menuGetBattlePartyStatusRet0(void)
{
    return 0;
}

s32 evtGetPartyMoveStatePreRet0(void)
{
    return 0;
}

s32 menuGetBattlePartyStatusRet0B(void)
{
    return 0;
}

s32 menuGetPartyStatusMember()
{
  return menuPartyStatusMember;
}

void menuSetPartyStatusMember(s32 a1)
{
  menuPartyStatusMember = a1;
}

s32 menuGetPartyStatusParam(void)
{
    return menuPartyStatusParam;
}

void menuSetPartyStatusParam(s32 a1)
{
    menuPartyStatusParam = a1;
}

INCLUDE_ASM(menuSetPartyStatusValue);

s32 menuGetPartyStatusValue(u32 index)
{
  s32 result;
  result = 0;
  if (index < 6)
    return menuClearPartyStatusValueB[index];
  return result;
}

s32 menuGetPartyStatusShown(void)
{
    return menuPartyStatusShown;
}

void menuClearBattlePartyFlag(void)
{
    menuBattlePartyFlag = 0;
}

void menuClearBattlePartyFlagSet(void)
{
    menuBattlePartyFlag = 1;
}

void menuGetBattlePartyStatusSetValue(s32 a1)
{
  menuGetBattlePartyStatusValue = a1;
}

INCLUDE_ASM(menuGetBattlePartyStatusSetValueGet);
INCLUDE_ASM(menuGetBattlePartyStatusSetValueDraw);
INCLUDE_ASM(menuDrawPartyStatusSlot);
INCLUDE_ASM(menuGetPartyMoveStatusCalc);

s32 *menuGetPartyMoveStatus(s32 index)
{
    return &menuResetPartyMoveStatusBufB[34 * index];
}

s32 evtGetPartyMoveState(void)
{
    return evtPartyMoveState;
}

INCLUDE_ASM(evtGetPartyMoveStateDraw);

#ifdef NON_MATCHING
/* 178 of 227 words differ: code shape right, 178 off: stack slots swapped (over sp+16 vs retail 24, color 24 vs 16), alpha/barEnd s3/s2 swapped; local decl order no effect; 225 vs 227 words */
void menuDrawPartyMoveStatusDraw(u32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7)
{
    s32 alpha;
    s32 color;
    s32 barTop;
    s32 barEnd;
    s32 low;
    s32 len;
    s16 end;
    s32 over;
    s32 any;

    any = a2 != 0;
    len = 40 * a2 / a3;
    if (any && len == 0) {
        len = 1;
    }
    over = 0;
    if (a2 > a3) {
        over = 1;
        len = 40 * a3 / a2;
    }
    alpha = a7 << 24;
    if (a6 != 0) {
        color = alpha | 0xFFFFFF;
        barEnd = color;
        low = 0;
        barTop = alpha | 0x51C484;
        if (100 * a2 / a3 < 25) {
            barEnd = alpha | 0x2900F5;
            low = 1;
            barTop = alpha | 0x2900F5;
        }
    } else {
        barEnd = alpha | 0xFFFFFF;
        low = 0;
        color = barEnd;
        barTop = alpha | 0xD19174;
    }
    evtGetPartyMoveStateDraw(a2, a4, a5, a6, low, a1, a7);
    menuDrawRect(a1, a4 + 15, a5, 40, 5, alpha | 0x4F4F4F, alpha | 0x4F4F4F, alpha | 0x4F4F4F, alpha | 0x4F4F4F);
    menuDrawRect(a1, a4 + 55, a5 + 2, 1, 1, alpha | 0x4F4F4F, alpha | 0x4F4F4F, alpha | 0x4F4F4F, alpha | 0x4F4F4F);
    if (any) {
        menuDrawRect(a1, a4 + 15, a5, len, 5, barTop, barTop, barEnd, barEnd);
        end = a4 + len + 15;
        menuDrawRect(a1, end, a5 + 2, 1, 1, barEnd, barEnd, barEnd, barEnd);
        if (over) {
            menuDrawRect(0x1A, end, a5, 40 - len, 5, alpha | 0x7EAD06, alpha | 0x7EAD06, alpha | 0x7EAD06, alpha | 0x7EAD06);
            menuDrawRect(0x1A, a4 + 55, a5 + 2, 1, 1, alpha | 0x7EAD06, alpha | 0x7EAD06, alpha | 0x7EAD06, alpha | 0x7EAD06);
        }
    }
    drawCmdCreateSprite(61, a1, color, 0.0f, 0.0f, 48.0f, 8.0f, a4 + 14, a5);
}
#else
INCLUDE_ASM(menuDrawPartyMoveStatusDraw);
#endif

s32 *menuGetFacilityPartyStatus(s32 index)
{
    return &menuFacilityPartyStatusBuf[34 * index];
}

INCLUDE_ASM(mmpDrawFacilitySelectCalc);
INCLUDE_ASM(menuInitOrderPartyPanels);
INCLUDE_ASM(menuPartyPanelsStartMoveOut);
INCLUDE_ASM(menuPartyPanelsStartMoveIn);
INCLUDE_ASM(menuPartyPanelsStartEnter);
INCLUDE_ASM(sysModeBattleInit);

#ifdef NON_MATCHING
/* 14 of 10 words differ: nonmatch: loop store placement differs from while(1) form, unresolved */
void btlCmdMenuOpenTopProc(void)
{
    s32 *v0;

    v0 = menuBattlePartyStatus;
    menuPartyStatusProcShown = 0;
    while (1)
    {
        v0 += 34;
        if (v0 == &cmpSkillMemberId)
            break;
        v0[19] = 0;
    }
}
#else
INCLUDE_ASM(btlCmdMenuOpenTopProc);
#endif

INCLUDE_ASM(menuSetPartyStatusShownProc);
INCLUDE_ASM(menuSetPartyStatusShown);
INCLUDE_ASM(menuSetPartyStatusShownSet);
INCLUDE_ASM(menuSetPartyStatusShownSetB);
INCLUDE_ASM(menuSetPartyStatusShownSetC);
INCLUDE_ASM(menuSetPartyStatusShownProcB);
INCLUDE_ASM(menuSetPartyStatusShownSetD);
INCLUDE_ASM(menuUpdatePartyStatusSlideProc);
INCLUDE_ASM(menuUpdatePartyStatusSlide);
INCLUDE_ASM(menuSetPartyMoveStatusMode);
INCLUDE_ASM(menuResetPartyMoveStatus);
INCLUDE_ASM(menuResetPartyMoveStatusUpdate);
INCLUDE_ASM(menuUpdateFacilityPartyStatus);
INCLUDE_ASM(menuUpdatePartyStatusMove);
INCLUDE_ASM(menuGetPartyStatusPos);
INCLUDE_ASM(menuDrawFacilityPartyStatus);
INCLUDE_ASM(menuResetBattlePartyStatus);
INCLUDE_ASM(menuResetBattlePartyStatusProc);
INCLUDE_ASM(evtSelectWaitPartyMovesProc);
INCLUDE_ASM(evtSelectWaitPartyMoves);
INCLUDE_ASM(menuSetPartyStatusShownWait);
INCLUDE_ASM(menuInitBattlePartyStatus);
INCLUDE_ASM(menuResetFacilityPartyStatus);
INCLUDE_ASM(menuSetFacilityPartyStatusMode);
INCLUDE_ASM(menuDrawPartyMoveStatus);
INCLUDE_ASM(menuDrawStatusNumber);
INCLUDE_ASM(menuDrawBattlePartyStatus);
INCLUDE_ASM(menuDrawGauge);
INCLUDE_ASM(menuDrawPartyHpSp);
INCLUDE_ASM(cmpSkillClearMove);
INCLUDE_ASM(cmpSkillInitMemberCursor);

void cmpSkillClearDrawFlag(void)
{
    cmpSkillDrawFlag = 0;
}

s32 cmpSkillGetDrawFlag(s32 a1)
{
    return cmpSkillDrawFlag;
}

INCLUDE_ASM(cmpSkillStartMoveIn);
INCLUDE_ASM(cmpSetSkillWinShownProc);

void cmpSetSkillWinShown(s32 a1)
{
    cmpSkillWinShown = a1;
}

#ifdef NON_MATCHING
/* 39 of 223 words differ: float literals only: lit_F* symbols vs .rodata.cst4 (39 words, all lwc1/lui of the pool); code otherwise identical */
void cmpSkillDrawWin(void)
{
    s32 x;
    s32 y;

    if (cmpSkillWinShown == 0) {
        return;
    }
    x = (s16)(cmpSkillMove.x >> 16);
    y = (s16)(cmpSkillMove.y >> 16);
    drawCmdCreateSprite(124, 0x1B, 0xE6FFFFFF, 0.0f, 0.0f, 201.0f, 18.0f, x, y);
    drawCmdCreateSprite(118, 0x18, -1, 0.0f, 16.0f, 48.0f, 16.0f, x + 1, y + 1);
    drawCmdCreateSprite(124, 0x1B, 0xE6FFFFFF, 0.0f, 19.0f, 85.0f, 18.0f, x + 202, y);
    drawCmdCreateSprite(118, 0x18, -1, 176.0f, 0.0f, 40.0f, 16.0f, x + 208, y + 1);
    drawCmdCreateSprite(124, 0x1B, 0xE6FFFFFF, 177.0f, 38.0f, 82.0f, 18.0f, x + 288, y);
    drawCmdCreateSprite(118, 0x18, -1, 0.0f, 48.0f, 32.0f, 16.0f, x + 298, y + 1);
    menuDrawFilledFrame(0x1B, x, y + 22, 369, 17, 0xFF1E1AB9, 0xE63C38D7);
    drawCmdCreateSprite(118, 0x18, -1, 56.0f, 32.0f, 40.0f, 16.0f, x + 164, y + 23);
    menuDrawRect(0x1B, x, y + 41, 369, 76, 0xE6000000, 0xE6000000, 0xE6000000, 0xE6000000);
    menuDrawRect(0x1A, x + 367, y + 41, 2, 76, 0xFF322DE9, 0xFF322DE9, 0xFF322DE9, 0xFF322DE9);
    menuDrawFrame(0x19, x + 366, y + 41, 3, 76, 0xFF1E1AB9);
    menuDrawFrame(0x19, x, y + 41, 369, 76, 0xFF1E1AB9);
    menuDrawFilledFrame(0x1B, x, y + 119, 369, 37, 0xE607084F, 0xE63C38D7);
}
#else
INCLUDE_ASM(cmpSkillDrawWin);
#endif

s32 cmpSkillMoveUpdate(s32 unused)
{
    return menuMoveUpdate(unused, &cmpSkillMove);
}

INCLUDE_ASM(cmpSkillUpdateModeList);
INCLUDE_ASM(cmpSkillDrawPanel);
INCLUDE_ASM(cmpConfigResetWork);
INCLUDE_ASM(cmpConfigApplyBgm);

void cmpConfigApplyBgmNop(void)
{
}

void cmpConfigDrawDialogPreNop(void)
{
}

void cmpSetConfigWinShown(s32 a1)
{
    cmpConfigWinShown = a1;
}

void cmpSetConfigWin(u32 *a1)
{
    cmpConfigWin = a1;
}

s32 cmpGetConfigWork()
{
  return cmpConfigWork[0];
}

s32 cmpConfigApplyBgmRet1(void)
{
    return 1;
}

void cmpConfigDrawDialog(void)
{
    menuDialogDraw(19);
}

INCLUDE_ASM(cmpConfigUpdateInput);
INCLUDE_ASM(cmpConfigDrawOptionBox);
INCLUDE_ASM(cmpConfigDrawOptionBar);
INCLUDE_ASM(cmpConfigDrawOptions);
INCLUDE_ASM(cmpItemInitMoves);

void cmpSetItemWinShownProc(void)
{
    menuMoveStart(&cmpItemMove, 55, 26, 55, 26, 1, 0, 4);
}

void cmpSetItemWinShown(s32 a1)
{
    cmpItemWinShown = a1;
}

void cmpSetItemTab(u32 a1)
{
    if (a1 >= 3)
        a1 = 0;
    cmpItemTabWork[0] = a1;
}

s32 cmpItemMoveUpdate(s32 unused)
{
    return menuMoveUpdate(unused, &cmpItemMove);
}

s32 cmpCardMoveUpdate(s32 unused)
{
    return menuMoveUpdate(unused, &cmpCardMove);
}

void cmpCardFreePicture(void)
{
    drawFreePicture(cmpCardPictureId);
}

void cmpSetCardPictureDirty(void)
{
    cmpCardPictureDirty = 1;
}

INCLUDE_ASM(cmpCardLoadPicture);
INCLUDE_ASM(cmpCardLoadPictureId);

void cmpCardLoadPictureIdNop(s32 a1)
{
}

INCLUDE_ASM(cmpItemDrawRow);
INCLUDE_ASM(cmpItemDrawList);

s32 cmpItemDrawListRet1(s32 a1, s32 a2)
{
    return 1;
}

INCLUDE_ASM(cmpItemListUpdateCursor);
INCLUDE_ASM(cmpItemDrawCursor);
INCLUDE_ASM(cmpCardUpdatePreviewProc);
INCLUDE_ASM(cmpCardUpdatePreviewInit);
INCLUDE_ASM(cmpCardUpdatePreview);
INCLUDE_ASM(cmpDrawItemWinProc);
INCLUDE_ASM(cmpDrawItemWin);
INCLUDE_ASM(cmpValuableUpdateList);
INCLUDE_ASM(cmpValuableDrawList);
INCLUDE_ASM(cmpItemInitWin);
