#include "common.h"
#include "menu/menuCommon.h"
#include "quest/qstDraw.h"
#include "quest/qstOverview.h"
#include "quest/qstScreen.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysMain.h"

INCLUDE_ASM(qstLoadInit);
INCLUDE_ASM(qstLoadRunState);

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

void qstOverviewMapSelectUpdate(void)
{
    if (sysPadCheckTrigger(0x2000)) {
        work1411E8Ptr->set = qstMapCursor;
        sndPlaySe(0, 0);
        qstFlashValue(&qstCursorPulse);
        qstOverviewState = 5;
        return;
    }
    if (sysPadCheckTrigger(0x4000)) {
        sndPlaySe(0, 1);
        qstOverviewState = 1;
        return;
    }
    if (sysPadCheckRepeat(0x10)) {
        if (--qstMapCursor >= 0) {
        playMove:
            sndPlaySe(0, 2);
            goto repeat;
        }
        if (menuGetCursorRepeat()) {
            qstMapCursor = 0;
        } else {
            goto wrapUp;
        }
        goto repeat;
    }
    if (sysPadCheckRepeat(0x40)) {
        if (++qstMapCursor < 2)
            goto playMove;
        if (__builtin_expect(!menuGetCursorRepeat(), 0)) {
            qstMapCursor = 0;
            sndPlaySe(0, 2);
            goto repeat;
        }
        qstMapCursor = 1;
        goto repeat;
    }
    if (__builtin_expect(sysPadCheckRepeat(0x80), 1)) {
        if (qstMapCursor != 0 && !menuGetCursorRepeat()) {
            qstMapCursor = 0;
            sndPlaySe(0, 2);
        }
        goto repeat;
    }
    goto checkLeft;
wrapUp:
    qstMapCursor = 1;
    sndPlaySe(0, 2);
    goto repeat;
checkLeft:
    if (sysPadCheckRepeat(0x20)) {
        if (qstMapCursor != 1 && !menuGetCursorRepeat()) {
            qstMapCursor = 1;
            sndPlaySe(0, 2);
        }
        goto repeat;
    }
    menuUpdateCursorRepeat();
    return;
repeat:
    menuSetCursorRepeat(1);
}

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
