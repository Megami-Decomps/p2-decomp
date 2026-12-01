#include "common.h"
#include "quest/qstScreen.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"

INCLUDE_ASM(qstTopMenuRunState);
INCLUDE_ASM(qstTopMenuRunWidgets);
INCLUDE_ASM(qstTopMenuInit);

void j_qstResetMoves_0(void)
{
    qstResetMoves();
}

void qstTopMenuStateTableSetId0(void)
{
    qstNextScreen = 3;
}

INCLUDE_ASM(qstTopMenuStateTableProcId1);

void qstTopMenuStateTableSetId1(void)
{
    qstNextScreen = 5;
}

INCLUDE_ASM(qstTopMenuStateTableProcId5);

void qstClearNextScreen(void)
{
    qstNextScreen = 0;
}

INCLUDE_ASM(qstTopMenuSaveUpdate);
INCLUDE_ASM(qstTopMenuSaveInit);
INCLUDE_ASM(qstTopMenuMoveUpdate);
INCLUDE_ASM(qstTopMenuStateTableProcId3);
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
INCLUDE_ASM(qstTopMenuSubStateInitNopIdProc);

void qstTopMenuSubStateInitNopId5(void)
{
}

void qstTopMenuSubStateTableSetId5(void)
{
    qstNextScreen = 2;
}

INCLUDE_ASM(qstTopMenuSubDrawProc);
INCLUDE_ASM(qstTopMenuSubDraw);
INCLUDE_ASM(qstPhaseListUpdateSet);
