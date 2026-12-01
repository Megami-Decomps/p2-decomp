#include "common.h"
#include "menu/menuCommon.h"
#include "quest/qstOverview.h"
#include "quest/qstScreen.h"
#include "section/bss_0001.h"

INCLUDE_ASM(qstLoadInit);
INCLUDE_ASM(qstLoadRunState);

#ifdef NON_MATCHING
/* 2 of 25 words differ: loop over qstLoadWidgets[3]; retail ends the loop at &qstOverviewMapMoveStartFlagB (adjacent symbol), only 2 reloc words differ */
s32 qstLoadRunWidgets(void)
{
    s32 v0;
    s32 i;

    v0 = 0;
    for (i = 0; i < 3; i++) {
        if (qstLoadWidgets[i])
            v0 |= qstLoadWidgets[i]();
    }
    return v0;
}
#else
INCLUDE_ASM(qstLoadRunWidgets);
#endif

s32 qstLoadDraw(s32 a1, s32 a2, qstSceneItemWork_t *unkWork2181, s32 a4, s32 a5, s32 a6, qstSceneItemWork_t *unkWork2182, s32 a8)
{
    return menuStripDraw();
}

void menuSetCursorRepeatArg1(void)
{
    menuSetCursorRepeat(1);
}

INCLUDE_ASM(qstLoadStateTableProcId2);

void qstLoadStateTableProcId0(void)
{
    menuStripStart(0);
    qstResetMoves();
}

INCLUDE_ASM(qstScreenClearWork);

void j_qstResetMoves(void)
{
    qstResetMoves();
}

INCLUDE_ASM(qstLoadWaitSave);

void qstLoadStateTableSetId3(void)
{
    qstNextScreen = 4;
}

void qstLoadStateUpdateNopId3(void)
{
}

INCLUDE_ASM(qstOverviewInit);
INCLUDE_ASM(qstOverviewUpdate);
INCLUDE_ASM(qstOverviewRunWidgets);

void qstClearMapCursor(void)
{
    qstMapCursor = 0;
}

void qstClearOverviewState(void)
{
    qstOverviewState = 0;
}

void qstOverviewStateInitNopId0(void)
{
}

INCLUDE_ASM(qstOverviewEditNameUpdate);

void qstOverviewStateInitNopId2(void)
{
}

void qstOverviewStateUpdateNopId2(void)
{
}

void qstOverviewStateInitNopId3(void)
{
}

void qstOverviewStateUpdateNopId3(void)
{
}

INCLUDE_ASM(qstOverviewStartMapMove);
INCLUDE_ASM(qstOverviewMapSelectUpdate);

s32 qstOverviewMapMoveUpdate(void)
{
    return menuMoveUpdate(5, &qstOverviewMapMove);
}

INCLUDE_ASM(qstOverviewMapMoveStart);
INCLUDE_ASM(qstOverviewConfirmUpdate);

s32 qstOverviewConfirmUpdateRet0(void)
{
    return 0;
}

void qstOverviewStateInitNopId7(void)
{
}

INCLUDE_ASM(qstOverviewStateTableProcId7);
INCLUDE_ASM(qstOverviewDraw);
