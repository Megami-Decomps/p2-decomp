#include "common.h"
#include "battle/btlAct.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/frmForm.h"
#include "camp/cmpEquip.h"
#include "camp/cmpPersona.h"
#include "camp/cmpSkill.h"
#include "camp/cmpTop.h"
#include "casino/bjBlackjack.h"
#include "debug/dbgHit.h"
#include "dungeon/cmbMap.h"
#include "field/fldQuest.h"
#include "menu/menuCommon.h"
#include "menu/menuPartyStatus.h"
#include "menu/menuWin.h"
#include "menu/mmpAnalyzeMember.h"
#include "movie/movPlayer.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "status/stsStatus.h"
#include "system/sysMain.h"
#include "system/sysBoot.h"

static inline u32 cmpGetTopOptions(u32 flags16, u32 flags24)
{
    u32 allowed = ((flags24 ^ 0x400) >> 10) & 1;

    if ((flags16 & 0x200) || fldLocation.cmpSystemWin == 1)
        allowed |= 2;
    return allowed;
}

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

void cmpTopWaitOpenBarsDrop(menuWin_t *win)
{
    s32 opening = menuWinUpdateOpen(win);
    s32 pictures;
    s32 bars;

    if (!evtGetPartyMoveState())
        menuSetPartyMoveStatusMode(1);
    pictures = menuMesPicUpdateUpdate();
    bars = menuUpdateBarMoves();
    if ((bars | (opening | pictures)) != 0)
        return;
    menuWinSetUpdate(win->index, cmpTopUpdate);
}

void cmpTopWaitOpenBarsIn(menuWin_t *win)
{
    s32 opening = menuWinUpdateOpen(win);
    s32 pictures;
    s32 bars;

    if (!evtGetPartyMoveState())
        menuSetPartyMoveStatusMode(1);
    pictures = menuMesPicUpdateUpdate();
    bars = menuUpdateBarMoves();
    if ((bars | (opening | pictures)) != 0)
        return;
    menuWinSetUpdate(win->index, cmpTopUpdate);
}

INCLUDE_ASM(cmpTopUpdate);

void cmpTopDraw(menuWin_t *win)
{
    struct {
        cmpTopLabelSet_t text;
        cmpTopLabelSet_t help;
    } labels;
    s32 cursor;
    s32 count;

    if (!win->shown)
        return;

    cursor = win->cursor;
    labels.help.encoded = cmpTopHelpTexts.encoded;
    menuDrawHelpBarPlain(cmpTopHelpLabel, 0, 0, labels.help.items[cursor]);
    drawButtonPrompt(20, 383, 6, 0);
    drawButtonPrompt(20, 431, 6, 1);

    count = win->state;
    labels.text.encoded = cmpTopItemTexts.encoded;
    if (count > 0) {
        s32 i = 0;
        do {
            s32 disabled = win->itemDisabled[i];
            s32 unfocused = i ^ win->cursor;
            s32 style = (unfocused == 0) ? 2 : 1;
            s16 x = win->itemCurrentX[i] >> 16;
            s16 y = win->itemCurrentY[i] >> 16;
            s16 alpha;
            char *name;

            if (disabled)
                style = (unfocused == 0) ? -1 : 0;
            name = labels.text.items[i];
            alpha = win->itemAlphaList[i] >> 16;
            ++i;
            ttlDrawLogoArg0(win, style, 26, x, y, 90, 16, name, 2, 0, alpha);
        } while (i < win->state);
    }
    menuStripDraw();
}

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

void cmpConsumableWaitOpen(menuWin_t *win)
{
    s32 bars;
    s32 party;
    s32 item;

    bars = menuUpdateBarMoves();
    party = menuUpdatePartyStatusSlide(5);
    item = cmpItemMoveUpdate(5);
    if (!(bars | (party | item)))
        menuWinSetUpdate(win->index, cmpConsumableUpdate);
}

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

#ifdef NON_MATCHING
/* Argument setup after datGetName exchanges a move and the layout LO16 add (2 words differ) */
void cmpAnalyzeDemonDraw(menuWin_t *win)
{
    s32 mode;
    char *text;

    if (!win->shown)
        return;

    mode = mmpAnalyzeGetMode();
    switch (mode) {
    default:
        if (mmpAnalyzeGetArcanaFocus())
            menuDrawHelpBarPlain(btlCmdMenuAnalyzeHelpLabel, 0, 0, cmpAnalyzeTable);
        else
            menuDrawHelpBarPlain(btlCmdMenuAnalyzeHelpLabel, 0, 0, cmpAnalyzeDemonMesSelect);
        drawButtonPrompt(20, 335, 6, 9);
        if (mmpAnalyzeCheckArcanaFocus()) {
            drawButtonPrompt(20, 383, 6, 0);
        endPrompt:
            drawButtonPrompt(20, 431, 6, 1);
            menuStripDraw();
        } else {
            drawButtonPrompt(20, 383, 6, 10);
            drawButtonPrompt(20, 431, 6, 1);
            menuStripDraw();
        }
        return;
    case 4:
        menuDrawHelpBarPlain(cmpAnalyzeDemonHelpLabel, 0, 0, cmpAnalyzeDemonSelectHelp);
        drawButtonPrompt(20, 323, 6, 11);
        drawButtonPrompt(20, 383, 6, 10);
        drawButtonPrompt(20, 431, 6, 1);
        menuStripDraw();
        return;
    case 5:
        menuDrawHelpBarPlain(cmpAnalyzeDemonHelpLabel, 0, 0, cmpAnalyzeDemonSelectHelp);
        drawButtonPrompt(20, 323, 6, 11);
        drawButtonPrompt(20, 383, 6, 10);
        drawButtonPrompt(20, 431, 6, 1);
        menuStripDraw();
        return;
    case 6:
        if (mmpAnalyzeGetReturnMode() != 4)
            menuDrawHelpBarPlain(btlCmdMenuAnalyzeHelpLabel, 0, 0, cmpAnalyzeDemonMesDetail);
        else
            menuDrawHelpBarPlain(btlCmdMenuAnalyzeHelpLabel, 0, 0, cmpAnalyzeDemonContractedHelp);
        if (stsGetFirstSkillId(0) == DAT_SKILL_NULL)
            goto endPrompt;
        goto skillPrompt;
    case 7:
        text = datGetName(21, 48);
        menuDrawHelpBarPlain(btlCmdMenuAnalyzeHelpLabel, 0, 0, text);
    skillPrompt:
        drawButtonPrompt(20, 383, 6, 12);
        goto endPrompt;
    }
}
#else
INCLUDE_ASM(cmpAnalyzeDemonDraw);
#endif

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

void cmpTacticsInit(menuWin_t *win)
{
    cmpInitSubMenuList(win, 2, 98);
    menuStartSideBarMoveIn();
    if (!sysGameWork.cursorReset) {
        win->cursor = fldLocation.cmpTacticsSavedCursor;
    } else {
        win->cursor = 0;
    }
}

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

void cmpSystemDraw(menuWin_t *win)
{
    struct {
        cmpSystemLabelPair_t soundText;
        cmpSystemLabelPair_t soundHelp;
        cmpSystemLabelSet_t normalText;
        cmpSystemLabelSet_t normalHelp;
    } labels;
    char **text;
    s32 count;
    s32 cursor;

    if (!win->shown)
        return;

    if (!fldLocation.sndEventSoundOn) {
        cursor = win->cursor;
        labels.normalHelp.encoded = cmpSystemHelpTexts.encoded;
        menuDrawHelpBarPlain(cmpSystemHelpLabel, 0, 0, labels.normalHelp.items[cursor]);
    } else {
        cursor = win->cursor;
        labels.soundHelp.encoded = D_08BFA930.encoded;
        menuDrawHelpBarPlain(cmpSystemHelpLabel, 0, 0, labels.soundHelp.items[cursor]);
    }
    drawButtonPrompt(20, 383, 6, 0);
    drawButtonPrompt(20, 431, 6, 1);

    count = win->state;
    labels.normalText.encoded = cmpSystemTexts2.encoded;
    labels.soundText.encoded = cmpSystemTexts.encoded;
    text = labels.normalText.items;
    if (fldLocation.sndEventSoundOn)
        text = labels.soundText.items;
    if (count > 0) {
        s32 i = 0;
        do {
            s32 disabled = win->itemDisabled[i];
            s32 unfocused = i ^ win->cursor;
            s32 style = (unfocused == 0) ? 2 : 1;
            s16 x = win->itemCurrentX[i] >> 16;
            s16 y = win->itemCurrentY[i] >> 16;
            s16 alpha;
            char *name;

            if (disabled)
                style = (unfocused == 0) ? -1 : 0;
            name = text[i];
            alpha = win->itemAlphaList[i] >> 16;
            ++i;
            ttlDrawLogoArg0(win, style, 26, x, y, 90, 16, name, 2, 0, alpha);
        } while (i < win->state);
    }
    menuStripDraw();
}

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

void cmpItemUpdate(menuWin_t *win)
{
    if (!win->input)
        return;

    if (menuCheckConfirm(win, 1, 1)) {
        s32 index = win->index + 1;
        s32 cursor;

        drawFadeOutBlack(32);
        drawFadeWait();
        menuSetBgOn(1);
        menuSetSubPanelOn(0);
        menuGetMoneyShownSet(0);
        menuSetPartyMoveStatusMode(0);
        menuStartBarMoveIn();
        cursor = win->cursor;
        cmpSubCursor = cursor;
        switch (cursor) {
        case 0:
            menuWinOpen(index, cmpConsumableInit, cmpConsumableWaitOpen, cmpConsumableDraw);
            break;
        case 1:
            menuWinOpen(index, cmpValuableInit, cmpValuableWaitOpen, cmpValuableDraw);
            break;
        case 2:
            menuWinOpen(index, cmpCardInit, cmpCardWaitOpen, cmpCardDraw);
            break;
        }
        menuWinSetActive(win->index, 0, 0);
        menuStripInit(0);
        drawFadeInBlack(32);
        drawFadeWait();
    } else if (menuCheckCancel(win, 0, 1)) {
        menuWin_t *top;
        s32 moving;

        menuStartSideBarMoveOut();
        do {
            moving = drawButtonPromptProc(win, -92);
        } while ((moving | menuUpdateBarMoves()) != 0);
        win->active = 0;
        menuWinSetActive(0, 1, 1);
        top = menuGetWin(0);
        top->list.topFlag = 1;
        if (!sysGameWork.cursorReset) {
            fldLocation.cmpItemSavedCursor = win->cursor;
        } else {
            u32 flags24 = sysGameWork.flags[24];
            u32 flags16 = sysGameWork.flags[16];

            top->cursor = 0;
            if (cmpGetTopOptions(flags16, flags24) & 1)
                top->cursor = 7;
        }
    } else {
        menuWinResetCursorRepeat(win);
    }
}

void cmpAnalyzeUpdate(menuWin_t *win)
{
    if (!win->input)
        return;

    if (menuCheckConfirm(win, 1, 1)) {
        s32 index = win->index + 1;
        s32 cursor;

        drawFadeOutBlack(32);
        drawFadeWait();
        menuSetBgOn(1);
        menuSetSubPanelOn(0);
        menuGetMoneyShownSet(0);
        menuSetPartyMoveStatusMode(0);
        menuStartBarMoveIn();
        cursor = win->cursor;
        cmpSubCursor = cursor;
        switch (cursor) {
        case 0:
            menuWinOpen(index, cmpAnalyzeDemonInit, cmpAnalyzeDemonWaitOpen, cmpAnalyzeDemonDraw);
            break;
        case 1:
            menuWinOpen(index, cmpAnalyzePersonaInit, cmpAnalyzePersonaWaitOpen, cmpAnalyzePersonaDraw);
            break;
        }
        menuWinSetActive(win->index, 0, 0);
        drawFadeInBlack(32);
        drawFadeWait();
    } else if (menuCheckCancel(win, 0, 1)) {
        menuWin_t *top;
        s32 moving;

        menuStartSideBarMoveOut();
        do {
            moving = drawButtonPromptProc(win, -92);
        } while ((moving | menuUpdateBarMoves()) != 0);
        win->active = 0;
        menuWinSetActive(0, 1, 1);
        top = menuGetWin(0);
        top->list.topFlag = 1;
        if (!sysGameWork.cursorReset) {
            fldLocation.cmpAnalyzeSavedCursor = win->cursor;
        } else {
            u32 flags24 = sysGameWork.flags[24];
            u32 flags16 = sysGameWork.flags[16];

            top->cursor = 0;
            if (cmpGetTopOptions(flags16, flags24) & 1)
                top->cursor = 7;
        }
    } else {
        menuWinResetCursorRepeat(win);
    }
}

void cmpTacticsUpdate(menuWin_t *win)
{
    if (!win->input)
        return;

    if (menuCheckConfirm(win, 1, 1)) {
        s32 index = win->index + 1;
        s32 cursor;

        drawFadeOutBlack(32);
        drawFadeWait();
        menuSetBgOn(1);
        menuSetSubPanelOn(0);
        menuGetMoneyShownSet(0);
        menuSetPartyMoveStatusMode(0);
        menuStartBarMoveIn();
        cursor = win->cursor;
        cmpSubCursor = cursor;
        if (cursor == 1)
            menuWinOpen(index, cmpCondInit, cmpCondWaitOpen, cmpCondDraw);
        else
            menuWinOpen(index, cmpOrderInit, cmpOrderWaitOpen, cmpOrderDraw);
        menuWinSetActive(win->index, 0, 0);
        drawFadeInBlack(32);
        drawFadeWait();
    } else if (menuCheckCancel(win, 0, 1)) {
        menuWin_t *top;
        s32 moving;

        menuStartSideBarMoveOut();
        do {
            moving = drawButtonPromptProc(win, -92);
        } while ((moving | menuUpdateBarMoves()) != 0);
        win->active = 0;
        menuWinSetActive(0, 1, 1);
        top = menuGetWin(0);
        top->list.topFlag = 1;
        if (!sysGameWork.cursorReset) {
            fldLocation.cmpTacticsSavedCursor = win->cursor;
        } else {
            u32 flags24 = sysGameWork.flags[24];
            u32 flags16 = sysGameWork.flags[16];

            top->cursor = 0;
            if (cmpGetTopOptions(flags16, flags24) & 1)
                top->cursor = 7;
        }
    } else {
        menuWinResetCursorRepeat(win);
    }
}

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

void cmpAnalyzePersonaUpdate(menuWin_t *win)
{
    if (win->input && mmpAnalyzeMain() == 1) {
        drawFadeOutBlack(32);
        drawFadeWait();
        win->active = 0;
        mmpAnalyzeFreePicture();
        cmpReturnToSubMenu();
    }
}

void cmpAnalyzeDemonUpdate(menuWin_t *win)
{
    if (win->input && mmpAnalyzeMain() == 1) {
        drawFadeOutBlack(32);
        drawFadeWait();
        win->active = 0;
        mmpAnalyzeFreePicture();
        cmpReturnToSubMenu();
    }
}

INCLUDE_ASM(cmpCardUpdate);

void cmpValuableUpdate(menuWin_t *win)
{
    menuWinList_t *list = &win->list;

    if (__builtin_expect(list->flags != 0, 0))
        return;

    if (__builtin_expect(list->previewPercent != 0, 1)) {
        list->pressAnim = 0;
        if (sysPadCheckTrigger(0xF000))
            goto dismissPreview;
        return;

    dismissPreview:
        sndPlaySe(0, 1);
        cmpValuableUpdateList(win);
        return;
    }
    if (sysPadCheckTrigger(0x2000)) {
        if (cmpDrawItemWinProc()) {
            sndPlaySe(0, 0);
            menuRunFlashSync(&win->list.pressFlash);
            cmpValuableUpdateList(win);
        }
        return;
    }
    if (menuCheckCancel(win, 0, 1))
        goto cancel;
    if (__builtin_expect(sysPadCheckRepeat(0x10) != 0, 1)) {
        if (__builtin_expect(cmpItemDrawListRet1(win, -1) != 0, 0))
            goto up;
        list->cursorRepeat = 0;
        return;

    cancel:
        drawFadeOutBlack(32);
        drawFadeWait();
        win->active = 0;
        cmpReturnToSubMenu();
        return;

    up:
        cmpItemListUpdateCursor(win, -1);
        list->cursorRepeat = 0;
        return;
    }
    if (sysPadCheckRepeat(0x40)) {
        if (cmpItemDrawListRet1(win, 1))
            cmpItemListUpdateCursor(win, 1);
        list->cursorRepeat = 0;
        return;
    }
    if (sysPadCheckRepeatDir(0x80)) {
        if (cmpItemDrawListRet1(win, -9))
            cmpItemListUpdateCursor(win, -9);
        return;
    }
    if (sysPadCheckRepeatDir(0x20)) {
        if (cmpItemDrawListRet1(win, 9))
            cmpItemListUpdateCursor(win, 9);
        return;
    }
    if (!sysPadCheckHeld(0x10) && !sysPadCheckHeld(0x40)) {
        menuUpdateCursorRepeat();
        list->cursorRepeat = 1;
    }
}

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

#ifdef NON_MATCHING
/* 13 words differ: s5/s6 assignments swapped for window pointer and party slot cursor */
void cmpSkillDraw(menuWin_t *win)
{
    const u8 *party = perPartyList.slot;
    s32 mode = cmpGetSkillMode();

    switch (mode) {
    default:
    drawSkillHelp:
        menuDrawHelpBarPlain(btlCmdMenuSkillHelpLabel, 0, 0, cmpSkillSelectHelpText);
        drawButtonPrompt(20, 383, 6, 0);
        drawButtonPrompt(20, 431, 6, 1);
        if (win->state > 0) {
            goto drawRows;
        }
        cmpSkillDrawPanel();
        menuStripDraw();
        return;
    case 0:
        menuDrawHelpBarPlain(btlCmdMenuSkillHelpLabel, 0, 0, cmpSkillUserHelpText);
        break;
    case 2:
        if (!cmpSkillGetDrawFlag()) {
            goto drawSkillHelp;
        }
        menuDrawHelpBarPlain(btlCmdMenuSkillHelpLabel, 0, 0, cmpTargetHelpText);
        break;
    }
    drawButtonPrompt(20, 383, 6, 0);
    drawButtonPrompt(20, 431, 6, 1);
    if (win->state <= 0) {
        goto finish;
    }
drawRows: {
        s32 i = 0;
        sysGameRec_t *members = sysGameWork.member;
        do {
            s32 style = i == win->cursor ? 2 : 1;
            s16 x = win->itemCurrentX[i] >> 16;
            s16 y = win->itemCurrentY[i] >> 16;
            char *name;
            u8 memberIndex;

            if (win->itemDisabled[i]) {
                style = i == win->cursor ? -1 : 0;
            }
            memberIndex = *party;
            name = menuGetCharName(members[memberIndex].id);
            ttlDrawLogoArg0(win, style, 26, x, y, 90, 16, name, 2, 0, win->itemAlphaList[i] >> 16);
            ++party;
        } while (++i < win->state);
    }
finish:
    cmpSkillDrawPanel();
    menuStripDraw();
}
#else
INCLUDE_ASM(cmpSkillDraw);
#endif

INCLUDE_ASM(cmpEquipDraw);
INCLUDE_ASM(cmpPersonaDraw);
