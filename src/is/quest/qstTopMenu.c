#include "common.h"
#include "lib/crt/crt0.h"
#include "menu/menuCommon.h"
#include "quest/qstDraw.h"
#include "quest/qstScreen.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"

INCLUDE_ASM(qstTopMenuRunState);

#ifdef NON_MATCHING
/* 5 of 25 words differ: lui order: target loads qstTopMenuFuncList first, draft loads EndB first (local end, end-first and p-first declarations tried, &arr[0] tried); 5 words off */
s32 qstTopMenuRunWidgets(void)
{
    s32 ret = 0;
    s32 *p = qstTopMenuFuncList;
    s32 *end = (s32 *)qstTopMenuRunWidgetsEndB;
    s32 (*fn)(void);

    do {
        fn = (s32 (*)(void))*p;
        p++;
        if (fn) {
            ret |= fn();
        }
    } while (p != end);
    return ret;
}
#else
INCLUDE_ASM(qstTopMenuRunWidgets);
#endif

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

INCLUDE_ASM(qstTopMenuSubEditId0);

void qstTopMenuSubStateInitNopId1(void)
{
}

INCLUDE_ASM(qstTopMenuSubEditId1);

void qstTopMenuSubStateInitNopId2(void)
{
}

INCLUDE_ASM(qstTopMenuSubEditId2);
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
