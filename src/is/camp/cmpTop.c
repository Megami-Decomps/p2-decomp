#include "common.h"
#include "camp/cmpEquip.h"
#include "camp/cmpPersona.h"
#include "camp/cmpTop.h"
#include "menu/menuCommon.h"
#include "menu/menuPartyStatus.h"
#include "menu/menuWin.h"
#include "menu/mmpAnalyzeMember.h"
#include "movie/movPlayer.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"

INCLUDE_ASM(cmpReturnTop);
INCLUDE_ASM(cmpStart);
INCLUDE_ASM(menuCheckFirstWinActive);

void menuCheckFirstWinActiveProc(void)
{
    menuGetMoneyShownSet(0);
    menuSetSubPanelOn(0);
}

INCLUDE_ASM(cmpInitSubMenuList);
INCLUDE_ASM(cmpInitSubMenuListArgProc);

void cmpInitSubMenuListArg98(u32 *a1, s32 a2)
{
    cmpInitSubMenuList(a1, a2, 98);
}

INCLUDE_ASM(cmpInitSubMenuListArgProcB);

#ifdef NON_MATCHING
/* 19 of 23 words differ: nonmatch: stack layout 24 vs 16, register order */
s32 *cmpTopWaitOpen(menuWin_t *a1)
{
  s32 updated;
  s32 *result;

  updated = menuWinUpdateOpen(a1);
  result = (s32 *)menuMesPicUpdateUpdate();
  if ( !(updated | (u32)result) )
    menuWinSetUpdate(a1->index, (void (*)(menuWin_t *))cmpTopUpdate);
  return result;
}
#else
INCLUDE_ASM(cmpTopWaitOpen);
#endif

#ifdef NON_MATCHING
/* 20 of 37 words differ: target tail-calls j menuWinSetUpdate and returns v0 (or of results) otherwise: menuWinSetUpdate must return s32 (header void); prototype u32 *a1 kept as header */
s32 *cmpTopWaitOpenBarsDrop(menuWin_t *a1)
{
    s32 updated;
    s32 v3;
    s32 *result;

    updated = menuWinUpdateOpen(a1);
    if (!evtGetPartyMoveState())
        menuSetPartyMoveStatusMode(1);
    v3 = updated | menuMesPicUpdateUpdate();
    result = (s32 *)(menuUpdateBarMoves() | v3);
    if (!result)
        menuWinSetUpdate(a1->index, cmpTopUpdate);
    return result;
}
#else
INCLUDE_ASM(cmpTopWaitOpenBarsDrop);
#endif

#ifdef NON_MATCHING
/* 2 of 37 words differ: drafted void; retail ORs into v0 and keeps it at the non-zero exit, so it probably returns result in that path; also spurious symbol func_0887C4CC in target */
void cmpTopWaitOpenBarsIn(menuWin_t *a1)
{
    s32 busy;

    busy = menuWinUpdateOpen(a1);
    if (!evtGetPartyMoveState()) {
        menuSetPartyMoveStatusMode(1);
    }
    busy |= menuMesPicUpdateUpdate();
    if (!(busy | menuUpdateBarMoves())) {
        menuWinSetUpdate(a1->index, cmpTopUpdate);
    }
}
#else
INCLUDE_ASM(cmpTopWaitOpenBarsIn);
#endif

INCLUDE_ASM(cmpTopUpdate);
INCLUDE_ASM(cmpTopDraw);
INCLUDE_ASM(cmpSkillWaitOpen);

void cmpItemInit(menuWin_t *a1)
{
    cmpInitSubMenuList(a1, 3, 98);
    menuStartSideBarMoveIn();
    if (!sysGameWork.cursorReset) {
        a1->cursor = fldLocation.cmpItemSavedCursor;
    } else {
        a1->cursor = 0;
    }
}

void cmpItemWaitOpen(menuWin_t *a1)
{
    s32 busy;

    busy = menuWinUpdateOpen(a1);
    if (!(busy | menuUpdateBarMoves())) {
        menuWinSetUpdate(a1->index, cmpItemUpdate);
    }
}

INCLUDE_ASM(cmpItemDraw);
INCLUDE_ASM(cmpConsumableInit);

#ifdef NON_MATCHING
/* 31 of 31 words differ: target tail-calls j menuWinSetUpdate and returns v0 (or of results) otherwise: menuWinSetUpdate must return s32 (header void); prototype u32 *a1 kept as header */
s32 cmpConsumableWaitOpen(menuWin_t *a1)
{
    s32 updated;
    s32 result;
    s32 v4;

    updated = menuUpdateBarMoves();
    v4 = menuUpdatePartyStatusSlide(5);
    result = cmpItemMoveUpdate(5);
    if (!(updated | v4 | result))
        menuWinSetUpdate(a1->index, cmpConsumableUpdate);
    return result;
}
#else
INCLUDE_ASM(cmpConsumableWaitOpen);
#endif

INCLUDE_ASM(cmpConsumableDraw);
INCLUDE_ASM(cmpValuableInit);
INCLUDE_ASM(cmpValuableWaitOpen);
INCLUDE_ASM(cmpValuableDraw);

void cmpCardWaitOpen(menuWin_t *a1)
{
    s32 bars;
    s32 win;
    s32 item;

    bars = menuUpdateBarMoves();
    win = menuWinUpdateOpen(a1);
    item = cmpItemMoveUpdate(5);
    if (!(bars | (cmpCardMoveUpdate(5) | (win | item)))) {
        menuWinSetUpdate(a1->index, cmpCardUpdate);
    }
}

INCLUDE_ASM(cmpCardDraw);

void cmpEquipWaitOpen(menuWin_t *a1)
{
    s32 bars;
    s32 win;
    s32 item;

    bars = menuUpdateBarMoves();
    win = menuWinUpdateOpen(a1);
    item = cmpUpdateEquipTopMove(5);
    if (!(bars | (cmpEquipMoveUpdate(5) | (win | item)))) {
        menuWinSetUpdate(a1->index, cmpEquipUpdate);
    }
}

INCLUDE_ASM(cmpPersonaWaitOpen);

void cmpStatusWaitOpen(menuWin_t *a1)
{
    s32 bars;
    s32 win;
    s32 item;

    bars = menuUpdateBarMoves();
    win = menuWinUpdateOpen(a1);
    item = mmpMemberUpdatePortraitMove(5);
    if (!(bars | (mmpMemberUpdateProfileMove(5) | (win | item)))) {
        menuWinSetUpdate(a1->index, cmpStatusUpdate);
    }
}

INCLUDE_ASM(cmpAnalyzeInit);
INCLUDE_ASM(cmpAnalyzeWaitOpen);
INCLUDE_ASM(cmpAnalyzeDraw);
INCLUDE_ASM(cmpAnalyzeDemonInit);

void cmpAnalyzeDemonWaitOpen(menuWin_t *a1)
{
    s32 bars;
    s32 list;

    bars = menuUpdateBarMoves();
    list = mmpAnalyzeUpdateListMove(5);
    if (!(bars | (list | mmpAnalyzeUpdateModelBoxMove(5)))) {
        menuWinSetUpdate(a1->index, cmpAnalyzeDemonUpdate);
    }
}

INCLUDE_ASM(cmpAnalyzeDemonDraw);
INCLUDE_ASM(cmpAnalyzePersonaInit);

void cmpAnalyzePersonaWaitOpen(menuWin_t *a1)
{
    s32 bars;
    s32 list;

    bars = menuUpdateBarMoves();
    list = mmpAnalyzeUpdateListMove(5);
    if (!(bars | (list | mmpAnalyzeUpdateModelBoxMove(5)))) {
        menuWinSetUpdate(a1->index, cmpAnalyzePersonaUpdate);
    }
}

INCLUDE_ASM(cmpAnalyzePersonaDraw);

#ifdef NON_MATCHING
/* 15 of 24 words differ: retest */
s32 cmpTacticsInit(menuWin_t *a1)
{
  s32 result;

  cmpInitSubMenuList(a1, 2, 98);
  menuStartSideBarMoveIn();
  result = 149291008;
  if ( sysGameWork.cursorReset )
  {
    a1->cursor = 0;
  }
  else
  {
    a1->cursor = fldLocation.cmpTacticsSavedCursor;
    return 149291008;
  }
  return result;
}
#else
INCLUDE_ASM(cmpTacticsInit);
#endif

#ifdef NON_MATCHING
/* 30 of 30 words differ: target tail-calls j menuWinSetUpdate and returns v0 (or of results) otherwise: menuWinSetUpdate must return s32 (header void); prototype u32 *a1 kept as header */
s32 cmpTacticsWaitOpen(menuWin_t *a1)
{
    s32 updated;
    s32 result;
    s32 v4;

    updated = menuUpdateBarMoves();
    v4 = menuWinUpdateOpen(a1);
    result = menuUpdateBarMoves();
    if (!(updated | v4 | result))
        menuWinSetUpdate(a1->index, cmpTacticsUpdate);
    return result;
}
#else
INCLUDE_ASM(cmpTacticsWaitOpen);
#endif

INCLUDE_ASM(cmpTacticsDraw);
INCLUDE_ASM(cmpOrderInit);
INCLUDE_ASM(cmpOrderWaitOpen);
INCLUDE_ASM(cmpOrderDraw);

void cmpCondInit(void)
{
    mmpCondInit();
    menuStartBarMoveIn();
}

void cmpCondWaitOpen(btlCmdMenuPersona_t *a1)
{
    if (!menuUpdateBarMoves()) {
        menuWinSetUpdate(a1->state, cmpCondUpdate);
    }
}

INCLUDE_ASM(cmpCondDraw);

void cmpSystemWaitOpen(menuWin_t *win)
{
    s32 bars;
    s32 open;

    bars = menuUpdateBarMoves();
    open = menuWinUpdateOpen(win);
    if (!(bars | (open | menuUpdateBarMoves()))) {
        menuWinSetUpdate(win->index, cmpSystemUpdate);
    }
}

INCLUDE_ASM(cmpSystemUpdate);
INCLUDE_ASM(cmpSystemDraw);
INCLUDE_ASM(cmpConfigInit);

void cmpConfigWaitOpen(btlCmdMenuPersona_t *a1)
{
    if (!menuUpdateBarMoves()) {
        menuWinSetUpdate(a1->state, cmpConfigUpdate);
    }
}

INCLUDE_ASM(cmpConfigDraw);

void cmpConfigDrawNop(void)
{
}

void cmpSaveInitPreNop(void)
{
}

void cmpConfigDrawNopB(void)
{
}

void cmpSaveInit(menuWin_t *menuWin)
{
    saveSetGameDetail(0);
}

void cmpSaveDraw(menuWin_t *menuWin)
{
}

void cmpLoadInit(menuWin_t *menuWin)
{
}

void cmpLoadDraw(menuWin_t *menuWin)
{
}

INCLUDE_ASM(cmpTitleInit);

void cmpTitleDraw(menuWin_t *menuWin)
{
    menuDialogDraw(26);
}

void cmpRetireInit(void)
{
    cmpExitCode = 0;
    menuDialogInitYesNo(0);
    cmpSetDialogDimFull();
}

void cmpRetireDraw(menuWin_t *menuWin)
{
    menuDialogDraw(26);
}

INCLUDE_ASM(cmpStatusDraw);
INCLUDE_ASM(cmpItemUpdate);
INCLUDE_ASM(cmpAnalyzeUpdate);
INCLUDE_ASM(cmpTacticsUpdate);
INCLUDE_ASM(cmpSystemInit);
INCLUDE_ASM(cmpTopInit);
INCLUDE_ASM(cmpTopInitBarsIn);
INCLUDE_ASM(cmpTopInitBarsDrop);
INCLUDE_ASM(cmpSkillInit);
INCLUDE_ASM(cmpCardInit);

s32 cmpEquipInit(menuWin_t *a1)
{
    cmpEquipResetWork();
    cmpEquipInitMoves();
    cmpEquipSetWin(a1);
    cmpSetEquipWinShown(1);
    menuStripInit(0);
    cmpInitSubMenuList(a1, perPartyList.count, 98);
    return cmpEquipInitCursor();
}

s32 cmpPersonaInit(menuWin_t *a1)
{
    cmpPersonaInitWork();
    cmpPersonaInitMoves();
    cmpPersonaSetMenuWin(a1);
    cmpSetPersonaWinShown(1);
    menuStripInit(0);
    cmpInitSubMenuList(a1, perPartyList.count, 98);
    cmpPersonaInitCursor();
}

s32 cmpStatusInit(menuWin_t *a1)
{
    mmpMemberReset();
    mmpMemberStartMoves();
    mmpMemberSetWin(a1);
    mmpMemberSetDrawOn(1);
    menuStripInit(0);
    cmpInitSubMenuList(a1, perPartyList.count, 98);
    return mmpMemberRestoreCursor();
}

INCLUDE_ASM(cmpReturnToSubMenu);

void cmpRetireUpdate(menuWin_t *win)
{
    s32 ret;

    ret = menuDialogRunYesNo(&cmpRetireConfirmText, &cmpYesNoText, 0);
    if (ret == 1) {
        drawFadeOutBlack(16);
        drawFadeWait();
        menuResetWork();
        cmpExitCode = 2;
    } else if (ret > 0) {
        if (ret < 4) {
            win->active = 0;
            menuClearBarMoves();
            cmpReturnToSubMenu();
        }
    }
}

INCLUDE_ASM(cmpTitleUpdate);
INCLUDE_ASM(cmpLoadUpdate);
INCLUDE_ASM(cmpSaveUpdate);
INCLUDE_ASM(cmpConfigUpdate);
INCLUDE_ASM(cmpCondUpdate);
INCLUDE_ASM(cmpOrderUpdate);

#ifdef NON_MATCHING
/* 20 of 25 words differ: target keeps mmpAnalyzeMain result in v0 (no move v1); early-return and result-var shapes tried */
s32 cmpAnalyzePersonaUpdate(menuWin_t *win)
{
    s32 result;

    result = win->input;
    if (result) {
        result = mmpAnalyzeMain();
        if (result == 1) {
            drawFadeOutBlack(32);
            drawFadeWait();
            win->active = 0;
            mmpAnalyzeFreePicture();
            return cmpReturnToSubMenu();
        }
    }
    return result;
}
#else
INCLUDE_ASM(cmpAnalyzePersonaUpdate);
#endif

#ifdef NON_MATCHING
/* 20 of 25 words differ: nonmatch: 20 words, extra frame word, lw register order */
s32 cmpAnalyzeDemonUpdate(menuWin_t *win)
{
  s32 result;

  result = win->input;
  if ( result )
  {
    result = mmpAnalyzeMain();
    if ( result == 1 )
    {
      drawFadeOutBlack(32);
      drawFadeWait();
      win->active = 0;
      mmpAnalyzeFreePicture();
      return cmpReturnToSubMenu();
    }
  }
  return result;
}
#else
INCLUDE_ASM(cmpAnalyzeDemonUpdate);
#endif

INCLUDE_ASM(cmpCardUpdate);
INCLUDE_ASM(cmpValuableUpdate);
INCLUDE_ASM(cmpConsumableUpdate);
INCLUDE_ASM(cmpReturnToTop);
INCLUDE_ASM(cmpStatusUpdate);

s32 cmpPersonaUpdate(menuWin_t *win)
{
  s32 result;
  result = cmpPersonaUpdateList();
  if (result == 1)
  {
    drawFadeOutBlack(32);
    drawFadeWait();
    win->active = 0;
    return cmpReturnToTop();
  }
  return result;
}

s32 cmpEquipUpdate(menuWin_t *win)
{
  s32 result;
  result = cmpEquipUpdateList();
  if (result == 1)
  {
    drawFadeOutBlack(32);
    drawFadeWait();
    win->active = 0;
    return cmpReturnToTop();
  }
  return result;
}

INCLUDE_ASM(cmpSkillUpdate);
INCLUDE_ASM(cmpSkillDraw);
INCLUDE_ASM(cmpEquipDraw);
INCLUDE_ASM(cmpPersonaDraw);
