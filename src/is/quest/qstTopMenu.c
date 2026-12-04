#include "common.h"
#include "effect/efcSealsRaid.h"
#include "field/fldQuest.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "quest/qstDraw.h"
#include "quest/qstScreen.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"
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
INCLUDE_ASM(qstTopMenuUpdate);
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
