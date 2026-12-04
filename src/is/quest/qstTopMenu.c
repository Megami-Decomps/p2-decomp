#include "common.h"
#include "casino/bjBlackjack.h"
#include "debug/dbgHit.h"
#include "effect/efcSealsRaid.h"
#include "field/fldQuest.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "quest/qstDraw.h"
#include "quest/qstOverview.h"
#include "quest/qstScreen.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysMain.h"
#include "title/ttlMessage.h"

INCLUDE_ASM(qstTopMenuRunState);

s32 qstTopMenuRunWidgets(void)
{
    s32 ret = 0;
    qstWidgetFn *p = qstTopMenuFuncList;
    const void *end = qstTopMenuRunWidgetsEndB;
    qstWidgetFn fn;

    do {
        fn = *p++;
        if (fn) {
            ret |= fn();
        }
    } while (end != p);
    return ret;
}

INCLUDE_ASM(qstTopMenuInit);

void j_qstResetMoves_0(void)
{
    qstResetMoves();
}

void qstTopMenuStateTableSetId0(void)
{
    qstNextScreen = 3;
}

void qstTopMenuStateTableProcId1(void)
{
    qstResetMoves();
    qstFreeRoomImages();
}

void qstTopMenuStateTableSetId1(void)
{
    qstNextScreen = 5;
}

void qstTopMenuStateTableProcId5(void)
{
    qstResetMoves();
    qstFreeRoomImages();
}

void qstClearNextScreen(void)
{
    qstNextScreen = 0;
}

INCLUDE_ASM(qstTopMenuSaveUpdate);
INCLUDE_ASM(qstTopMenuSaveInit);

s32 qstTopMenuMoveUpdate(void)
{
    return menuMoveUpdate(5, &qstTopMenuMove);
}

void qstTopMenuStateTableProcId3(void)
{
    menuDialogReset();
    qstResetMoves();
}

INCLUDE_ASM(qstSaveQuestFile);
INCLUDE_ASM(qstTopMenuScreenInit);

#ifdef NON_MATCHING
/* Final repeat branch schedules the RA reload after the cursor-jump block (8 real words differ) */
void qstTopMenuUpdate(void)
{
    s32 busy = 0;
    qstWidgetFn *it = qstTopMenuFuncList;
    const void *end = qstTopMenuRunWidgetsEndB;
    qstWidgetFn fn;
    s32 cursor, textId, oldLabel, jump;
    s32 label = 23;

    do {
        fn = *it++;
        if (fn)
            busy |= fn();
    } while (it != end);
    if (busy)
        return;

    if (sysPadCheckTrigger(0x4000)) {
        s32 answer;

        sndPlaySe(0, 1);
        qstTopMenuFlag[0] = 1;
        menuDialogInitYesNo(0);
        answer = menuDialogRunYesNo(&qstTopMenuMesQuitConfirm, &qstTopMenuMesYesNo, 0);
        if (answer == 1) {
            qstTopMenuState = 5;
            qstEditorMainUnread = answer;
        }
        qstTopMenuFlag[0] = 0;
        return;
    }

    if (sysPadCheckTrigger(0x2000)) {
        s32 disabled = qstButtonDisabled[qstButtonCursor];
        if (!disabled) {
            sndPlaySe(disabled, 0);
            qstFlashHelpBar();
            qstTopMenuState = qstButtonCursor;
        } else {
            sndPlaySe(0, 4);
        }
        return;
    }

    if (sysPadCheckRepeat(0x10)) {
        qstMoveButtonCursor(-1);
updateHelp:
        cursor = qstButtonCursor;
        oldLabel = qstHelpBarLabel;
        textId = (cursor ^ 3) ? cursor + 1 : 88;
        qstHelpTextId = textId;
        qstHelpBarLabelPrev = oldLabel;
        qstHelpLabel = label;
        qstHelpBarLabel = label;
        qstHelpMode = 0;
        return;
    }
    if (sysPadCheckRepeat(0x40)) {
        qstMoveButtonCursor(1);
        goto updateHelp;
    }
    if (sysPadCheckRepeat(0x80)) {
        jump = -1;
        goto jumpCursor;
    }
    if (sysPadCheckRepeat(0x20)) {
        jump = 1;
        goto jumpCursor;
    }
    menuUpdateCursorRepeat();
    return;

jumpCursor:
    qstJumpButtonCursor(jump);
    goto updateHelp;
}
#else
INCLUDE_ASM(qstTopMenuUpdate);
#endif

INCLUDE_ASM(qstTopMenuDraw);
INCLUDE_ASM(qstTopMenuSubInit);
INCLUDE_ASM(qstTopMenuRunSubState);
INCLUDE_ASM(qstTopMenuSubRunWidgets);
INCLUDE_ASM(qstTopMenuSubStateTableProcId4);

void qstTopMenuSubStateInitNopId0(void)
{
}

void qstTopMenuSubEditId0(void)
{
    memset(qstTopMenuRunWidgetsEndB, -1, sizeof(qstTopMenuRunWidgetsEndB));
    memcpy(qstTopMenuRunWidgetsEndB, work1411E8Ptr->sub[0].text, sizeof(qstTopMenuRunWidgetsEndB));
    qstClearHelpBarShown();
    if (ttlMessageRun(4, work1411E8Ptr->sub[0].text, 0, 0, 0)) {
        memcpy(work1411E8Ptr->sub[0].text, qstTopMenuRunWidgetsEndB, sizeof(qstTopMenuRunWidgetsEndB));
    }
    menuStartBarMoveIn();
    qstGetSaveQuestFilePtrSet();
    qstTopMenuIndex = 4;
}

void qstTopMenuSubStateInitNopId1(void)
{
}

#ifdef NON_MATCHING
/* Typed work header keeps one copy side aligned, omitting eight unaligned accesses and shifting 128 positional words */
void qstTopMenuSubEditId1(void)
{
    memset(qstTopMenuRunWidgetsEndB, -1, sizeof(qstTopMenuRunWidgetsEndB));
    memcpy(qstTopMenuRunWidgetsEndB, &work1411E8Ptr->sub[1], sizeof(qstTopMenuRunWidgetsEndB));
    qstClearHelpBarShown();
    if (ttlMessageRun(5, (u8 *)&work1411E8Ptr->sub[1], 0, 0, 0)) {
        memcpy(&work1411E8Ptr->sub[1], qstTopMenuRunWidgetsEndB, sizeof(qstTopMenuRunWidgetsEndB));
    }
    menuStartBarMoveIn();
    qstGetSaveQuestFilePtrSet();
    qstTopMenuIndex = 4;
}
#else
INCLUDE_ASM(qstTopMenuSubEditId1);
#endif

void qstTopMenuSubStateInitNopId2(void)
{
}

void qstTopMenuSubEditId2(void)
{
    memset(qstTopMenuRunWidgetsEndB, -1, sizeof(qstTopMenuRunWidgetsEndB));
    memcpy(qstTopMenuRunWidgetsEndB, work1411E8Ptr->sub[2].text, sizeof(qstTopMenuRunWidgetsEndB));
    qstClearHelpBarShown();
    if (ttlMessageRun(6, work1411E8Ptr->sub[2].text, 0, 0, 0)) {
        memcpy(work1411E8Ptr->sub[2].text, qstTopMenuRunWidgetsEndB, sizeof(qstTopMenuRunWidgetsEndB));
    }
    menuStartBarMoveIn();
    qstGetSaveQuestFilePtrSet();
    qstTopMenuIndex = 4;
}

INCLUDE_ASM(qstTopMenuSubInitEdit);
INCLUDE_ASM(qstTopMenuSubStartConfirm);
INCLUDE_ASM(qstTopMenuMapChange);

void qstTopMenuSubStateInitNopIdProc(void)
{
    menuMoveUpdate(5, &qstTopMenuSubMove);
}

void qstTopMenuSubStateInitNopId5(void)
{
}

void qstTopMenuSubStateTableSetId5(void)
{
    qstNextScreen = 2;
}

void qstTopMenuSubDrawProc(void)
{
    menuMoveUpdate(5, &qstTopMenuSubMove);
}

INCLUDE_ASM(qstTopMenuSubDraw);
INCLUDE_ASM(qstPhaseListUpdateSet);
