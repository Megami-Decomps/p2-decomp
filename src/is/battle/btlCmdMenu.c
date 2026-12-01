#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "camp/cmpPersona.h"
#include "camp/cmpTop.h"
#include "debug/dbgMenu.h"
#include "menu/menuCommon.h"
#include "menu/mmpAnalyzeMember.h"
#include "system/sysMain.h"

INCLUDE_ASM(fontDrawStrChars);
INCLUDE_ASM(fontDrawStrDraw);
INCLUDE_ASM(fontDrawStrDrawB);
INCLUDE_ASM(fontDrawStr);
INCLUDE_ASM(fontDrawStrCenter);
INCLUDE_ASM(fontDrawStrRight);
INCLUDE_ASM(fontDrawMesStr);
INCLUDE_ASM(fontDrawEventStr);
INCLUDE_ASM(shopFeeDrawDraw);
INCLUDE_ASM(fontDrawIconStr);
INCLUDE_ASM(fontDrawIconStrCenter);
INCLUDE_ASM(fontDrawStrSpaced);
INCLUDE_ASM(menuStartBarMoveOutIfShown);
INCLUDE_ASM(menuStartBarMoveInIfMoved);
INCLUDE_ASM(sysModeBattleGet);
INCLUDE_ASM(menuStartBarMoveInIfMovedProc);
INCLUDE_ASM(btlCmdMenuTopWaitOpen);
INCLUDE_ASM(btlCmdMenuTopDraw);
INCLUDE_ASM(frmCheckSkillCmdProc);
INCLUDE_ASM(btlCmdMenuOpenNextProc);
INCLUDE_ASM(btlOrderMenuDrawListWait);
INCLUDE_ASM(btlCmdMenuOpenNext);
INCLUDE_ASM(btlCmdMenuMemberDraw);
INCLUDE_ASM(btlCmdMenuAttackTargetWaitOpenWait);
INCLUDE_ASM(btlCmdMenuAttackTargetWaitOpen);
INCLUDE_ASM(btlCmdMenuAttackTargetWaitOpenProc);
INCLUDE_ASM(btlCmdMenuSkillDraw);
INCLUDE_ASM(btlCmdMenuOrderInit);
INCLUDE_ASM(btlCmdMenuOrderDraw);
INCLUDE_ASM(btlResultGetItemTypeIcon);
INCLUDE_ASM(btlGetInfoBarAlias);
INCLUDE_ASM(btlDrawTargetCursorDraw);
INCLUDE_ASM(btlCalcTargetCursorPosWait);
INCLUDE_ASM(btlCalcTargetCursorPosSet);
INCLUDE_ASM(btlCalcTargetCursorPosInitB);
INCLUDE_ASM(btlCalcTargetCursorPos);
INCLUDE_ASM(btlCmdMenuPersonaClearRecsInit);
INCLUDE_ASM(btlCmdMenuPersonaClearRecs);
INCLUDE_ASM(btlDrawBeginBattleMes);
INCLUDE_ASM(btlCmdMenuMemberSlideOutProc);

s32 btlCmdMenuMemberSlideOut(btlCmdMenuMemberSlideOutWork_t *a1)
{
    s32 v3;
    s32 result;

    v3 = btlCmdMenuMemberSlideOutProcB();
    result = menuUpdateBarMoves();
    if (!(v3 | result)) {
        menuWinSetUpdate(a1->state, btlCmdMenuMemberClose);
    }
}

INCLUDE_ASM(btlCmdMenuMemberClose);
INCLUDE_ASM(btlCmdMenuDrawPrompts);
INCLUDE_ASM(btlCmdMenuItemInit);
INCLUDE_ASM(btlCmdMenuPersonaInit);

void btlCmdMenuPersonaUpdate(btlCmdMenuPersona_t *a1)
{
    if (!cmpPersonaUpdateMove()) {
        menuWinSetUpdate(a1->state, btlCmdMenuPersonaClose);
    }
}

INCLUDE_ASM(btlCmdMenuPersonaClose);
INCLUDE_ASM(btlCmdMenuMemberDrawPersona);
INCLUDE_ASM(btlCmdMenuAnalyzeWaitOpen);
INCLUDE_ASM(btlAnalyzeFindNextUnit);
INCLUDE_ASM(btlAnalyzeFindPrevUnit);
INCLUDE_ASM(mmpAnalyzeInitBattleCalc);
INCLUDE_ASM(mmpAnalyzeSetupUnitDemon);
INCLUDE_ASM(btlCmdMenuAnalyzeInfoWaitOpen);
INCLUDE_ASM(btlCmdMenuAnalyzeInfoDraw);
INCLUDE_ASM(comCmdPADJMPSet);
INCLUDE_ASM(btlCmdMenuItemDrawWinSet);
INCLUDE_ASM(btlCmdMenuItemDrawWin);
INCLUDE_ASM(btlCmdMenuPersonaViewInit);

#ifdef NON_MATCHING
/* 17 of 17 words differ: nonmatch: s0/s1 save order */
s32 *btlCmdMenuPersonaViewWaitOpen(btlMenuPersonaViewWaitOpenWork_t *a1)
{
  s32 *result;

  result = (s32 *)mmpMemberUpdateMoves();
  if ( !result )
    menuWinSetUpdate(a1->state, btlCmdMenuPersonaViewUpdate);
  return result;
}
#else
INCLUDE_ASM(btlCmdMenuPersonaViewWaitOpen);
#endif

INCLUDE_ASM(btlCmdMenuPersonaViewUpdate);
INCLUDE_ASM(btlCmdMenuPersonaViewDraw);
INCLUDE_ASM(btlResultDrawNumber);

s16 *btlCmdMenuFusionInit(btlCmdMenuFusionInitWorkB_t *a1)
{
    s16 *result;

    result = btlFusionCondCreate();
    a1->value = 0;
    return result;
}

s32 btlCmdMenuFusionInitProc(btlCmdMenuFusionInitWork_t *a1)
{
    s32 result;

    result = btlFusionCondInitWinProc();
    a1->value = 0;
    return result;
}

INCLUDE_ASM(btlCmdMenuFusionInitProcB);

s16 *btlCmdMenuFusionDrawProc(btlCmdMenuFusionDrawWork_t *a1)
{
    s16 *result;

    result = btlFusionCondReset();
    a1->value = 0;
    return result;
}

void btlCmdMenuFusionDraw(menuWin_t *menuWin)
{
    menuDrawHelpBarPlain(btlCmdMenuFusionHelpLabel, 0, 0, btlCmdMenuFusionDrawTable);
    drawButtonPrompt(0x14, 383, 6, 0);
    drawButtonPrompt(0x14, 431, 6, 1);
    menuDrawRect(0x21, 0, 0, 480, 272, 0x80000000, 0x80000000, 0x80000000, 0x80000000);
    btlFusionCondDraw(menuWin);
}

u8 *j_btlFusionCondResetLayout(void)
{
    return btlFusionCondResetLayout();
}

INCLUDE_ASM(btlCmdMenuFusionDrawHelp);
INCLUDE_ASM(btlCmdMenuOrderHelpDrawProc);
INCLUDE_ASM(btlCmdMenuOrderHelpDraw);
INCLUDE_ASM(btlDrawFusionContinueWinInit);
INCLUDE_ASM(btlDrawFusionContinueWin);
INCLUDE_ASM(btlDrawActionConfirmWinInit);
INCLUDE_ASM(btlDrawActionConfirmWin);
INCLUDE_ASM(btlDrawInfoFrame);
INCLUDE_ASM(btlSkillInfoDraw);
INCLUDE_ASM(btlCmdMenuFormationInit);
INCLUDE_ASM(btlCmdMenuFormationDraw);
INCLUDE_ASM(btlDebugPrintOrder);
INCLUDE_ASM(btlItemMenuDrawList);
INCLUDE_ASM(btlItemMenuDrawCursor);
INCLUDE_ASM(btlInfoBarShow);

void btlInfoBarShowNop(void)
{
}

INCLUDE_ASM(btlInfoBarHide);
INCLUDE_ASM(btlPanelSlideStart);
INCLUDE_ASM(btlPanelSlideReset);
INCLUDE_ASM(btlDrawActionName);
INCLUDE_ASM(btlDrawCmdHeader);
INCLUDE_ASM(btlPartySelWinGrow);
INCLUDE_ASM(btlPartySelWinSync);

void btlPartySelWinSyncNop(void)
{
}

INCLUDE_ASM(btlPartySelWinCheckIdle);
INCLUDE_ASM(btlPartySelSetMode);
INCLUDE_ASM(btlPartySelWinOpen);
INCLUDE_ASM(func_08829F54);
INCLUDE_ASM(btlCopyLabelStr);
INCLUDE_ASM(btlPartyPanelShow);
INCLUDE_ASM(btlPartyPanelHide);
INCLUDE_ASM(btlWaitIconStop);
INCLUDE_ASM(btlFreeAllPictures);
INCLUDE_ASM(func_0882A11C);
INCLUDE_ASM(btlWaitIconStart);
INCLUDE_ASM(btlPartyPanelDraw);
INCLUDE_ASM(btlSetMesStr);
INCLUDE_ASM(btlSetChoiceStr);
INCLUDE_ASM(btlMainWinDeactivate);
INCLUDE_ASM(btlChoiceWinOpen);
INCLUDE_ASM(btlPartyPanelFadeOut);

void btlWinUpdateNop(menuWin_t *win)
{
}

INCLUDE_ASM(btlWaitIconDraw);
INCLUDE_ASM(func_0882A570);
INCLUDE_ASM(btlFreeRecPicture);
INCLUDE_ASM(btlPerMoveTask);

void btlPerMoveStart()
{
    sysCallbackRemove(btlPerMoveTask);
    sysCallbackAdd(btlPerMoveTask, 0);
}

INCLUDE_ASM(btlPerMoveStop);
INCLUDE_ASM(btlInitCmdMarks);
INCLUDE_ASM(func_0882A808);
INCLUDE_ASM(btlUpdateCmdMarkAnim);
INCLUDE_ASM(btlDrawSpriteEntry);
INCLUDE_ASM(btlFlagRecsKind34);
INCLUDE_ASM(btlAnalyzeSelectPrevUnit);
INCLUDE_ASM(btlEffectSkipUpdate);
INCLUDE_ASM(btlEffectSkipApply);
INCLUDE_ASM(btlDrawEffectSkipIcon);
INCLUDE_ASM(btlEffectSkipStart);
INCLUDE_ASM(btlMesFadeStart);

s32 btlMesFadeGetState(void)
{
    return btlMesFadeState;
}

INCLUDE_ASM(btlMesFadeCheckBusy);
INCLUDE_ASM(btlMesFadeReset);
INCLUDE_ASM(btlMesFadeDraw);
INCLUDE_ASM(btlCmdMenuHidePanels);
INCLUDE_ASM(btlCmdMenuHidePanelsProc);
INCLUDE_ASM(btlCmdMenuHidePanelsDraw);
INCLUDE_ASM(btlAddFrameCallbacksRun);
INCLUDE_ASM(btlAddFrameCallbacks);
INCLUDE_ASM(btlRemoveFrameCallbacks);
INCLUDE_ASM(sysModeBattleGetB);
INCLUDE_ASM(sysModeBattleGetC);
INCLUDE_ASM(btlDrawWaitIcon);

void btlDrawWaitIconRun()
{
    sysCallbackRemove((void (*)())btlDrawWaitIcon);
    sysCallbackAdd((void (*)())btlDrawWaitIcon, 0);
}

INCLUDE_ASM(btlRemoveWaitIcon);
INCLUDE_ASM(btlSetCmdVoice);
INCLUDE_ASM(btlClearTargetInfoRects);
INCLUDE_ASM(comCmdREACTRECProc);
INCLUDE_ASM(btlClearTargetInfoRect);
INCLUDE_ASM(func_0882B248);
INCLUDE_ASM(btlCmdMenuFusionConfirmUpdate);
INCLUDE_ASM(btlCmdMenuFusionUpdate);
INCLUDE_ASM(btlDrawTargetCursor);

void btlCmdMenuItemTargetDraw(menuWin_t *menuWin)
{
    menuDrawHelpBarPlain(cmpConsumableTable, 0, 0, btlCmdMenuMesSelectTarget);
    drawButtonPrompt(0x14, 383, 6, 0);
    drawButtonPrompt(0x14, 431, 6, 1);
    btlDrawTargetCursor();
    btlDrawActionName();
}

INCLUDE_ASM(btlDrawTargetInfo);
INCLUDE_ASM(btlChoiceWinDraw);

void btlPartySelWinDrawHelp(menuWin_t *menuWin)
{
    menuDrawHelpBarPlain(btlChoiceWinHelpLabel, 0, 0, btlPartySelWinTargetHelp);
    drawButtonPrompt(0x14, 383, 6, 0);
    drawButtonPrompt(0x14, 431, 6, 1);
    btlDrawTargetCursor();
    btlDrawTargetInfo();
}

INCLUDE_ASM(btlPartySelWinDraw);
INCLUDE_ASM(btlCmdMenuAnalyzeDraw);

void btlCmdMenuSkillTargetDraw(menuWin_t *menuWin)
{
    menuDrawHelpBarPlain(btlCmdMenuSkillHelpLabel, 0, 0, btlCmdMenuMesSelectTarget);
    drawButtonPrompt(0x14, 383, 6, 0);
    drawButtonPrompt(0x14, 431, 6, 1);
    btlDrawTargetCursor();
    btlDrawActionName();
    btlDrawTargetInfo();
}

void btlCmdMenuAttackTargetDraw(void)
{
    menuDrawHelpBarPlain(btlCmdMenuAttackTargetTable, 0, 0, btlCmdMenuMesSelectTarget);
    drawButtonPrompt(20, 383, 6, 0);
    drawButtonPrompt(20, 431, 6, 1);
    btlDrawTargetCursor();
    btlDrawActionName();
    btlDrawTargetInfo();
}

INCLUDE_ASM(btlCmdMenuFusionTargetDraw);
INCLUDE_ASM(btlFusionUpdateListProc);
INCLUDE_ASM(btlInfoBarDraw);
INCLUDE_ASM(comPartyChoiceWinInit);
INCLUDE_ASM(btlPartySelWinInit);
INCLUDE_ASM(btlCmdMenuOpenTop);
INCLUDE_ASM(btlFusionListOpenWin);
INCLUDE_ASM(menuStartBarMoveInIfHidden);
INCLUDE_ASM(btlCmdMenuMemberInit);
INCLUDE_ASM(comHideMenuBars);
INCLUDE_ASM(btlShowWaitIcon);
INCLUDE_ASM(btlCmdMenuAnalyzeInfoInit);
INCLUDE_ASM(btlContactDraw);
INCLUDE_ASM(btlAnalyzeSelectNextUnit);
INCLUDE_ASM(btlInfoBarShowEscape);
INCLUDE_ASM(btlItemMenuOpen);
INCLUDE_ASM(btlCmdMenuSkillUpdate);
INCLUDE_ASM(btlCmdMenuItemDrawProc);
INCLUDE_ASM(btlCmdMenuItemDraw);
INCLUDE_ASM(btlCmdMenuSetCursorUnitWait);
INCLUDE_ASM(btlCmdMenuSetCursorUnit);
INCLUDE_ASM(btlCmdMenuSetCursorUnitRun);
INCLUDE_ASM(btlCmdMenuAnalyzeInfoUpdate);
INCLUDE_ASM(btlCmdMenuHide);
INCLUDE_ASM(btlCmdMenuTopInit);
INCLUDE_ASM(btlCmdMenuMemberWaitOpen);
INCLUDE_ASM(btlCmdMenuInitFusionList);
INCLUDE_ASM(btlFusionListOpen);
INCLUDE_ASM(btlCmdMenuAttackTargetInit);
INCLUDE_ASM(btlCmdMenuSkillInit);
INCLUDE_ASM(btlItemMenuUpdate);
INCLUDE_ASM(btlCmdMenuInitUnitList);
INCLUDE_ASM(btlCmdMenuAnalyzeInit);
INCLUDE_ASM(btlCmdMenuNextMember);
INCLUDE_ASM(btlCmdMenuOrderUpdate);
INCLUDE_ASM(btlFusionMenuUpdate);
INCLUDE_ASM(btlContactEndProc);
INCLUDE_ASM(btlContactEndLoad);
INCLUDE_ASM(btlContactEnd);
INCLUDE_ASM(btlFusionListUpdate);
INCLUDE_ASM(btlCmdMenuMemberUpdate);
INCLUDE_ASM(btlCmdMenuTopUpdateInput);
INCLUDE_ASM(btlCmdMenuFormationUpdate);
INCLUDE_ASM(btlCmdMenuTopUpdate);
INCLUDE_ASM(btlEffectSkipStop);
INCLUDE_ASM(comPselWinCloseWait);
INCLUDE_ASM(comPselWinCloseWaitProc);
INCLUDE_ASM(comOpenPartyChoiceWinWait);
INCLUDE_ASM(comOpenPartyChoiceWinProc);
INCLUDE_ASM(comOpenPartyChoiceWin);
INCLUDE_ASM(comOpenPartyChoiceWinRun);
INCLUDE_ASM(btlContactStartProc);
INCLUDE_ASM(btlContactStart);
INCLUDE_ASM(btlPartySelWinUpdateProc);
INCLUDE_ASM(btlPartySelWinUpdate);
INCLUDE_ASM(btlPartySelWinUpdateRun);
INCLUDE_ASM(comEselWinDecideConfigRun);
INCLUDE_ASM(btlCmdMenuAnalyzeUpdate);
INCLUDE_ASM(btlFusionListWinUpdate);
INCLUDE_ASM(btlCmdMenuSkillTargetUpdate);
INCLUDE_ASM(btlCmdMenuAttackTargetUpdate);
INCLUDE_ASM(btlFusionListUpdateScroll);
INCLUDE_ASM(btlCmdMenuSkillWaitOpen);
INCLUDE_ASM(btlItemTargetUpdate);
INCLUDE_ASM(btlCmdMenuMemberSlideUpdate);
