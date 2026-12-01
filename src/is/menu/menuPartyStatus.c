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
INCLUDE_ASM(menuDrawPartyMoveStatusDraw);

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

INCLUDE_ASM(cmpSkillDrawWin);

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
  return cmpConfigWork;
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
