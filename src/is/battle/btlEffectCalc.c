#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlText.h"
#include "lib/crt/crt0.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"

INCLUDE_ASM(btlSetCmdWindowCursorRun);

void btlCmdWindowClose(void)
{
    btlCloseTextWork(btlCmdWindow->obj);
}

INCLUDE_ASM(btlCmdRunChecks);

#ifdef NON_MATCHING
/* 5 of 14 words differ: retest */
void btlResultInitWork(void)
{
    btlResultDrawTimePtrB_t *p = (btlResultDrawTimePtrB_t *)btlResultTimerWork;

    p->valueL = 2;
    btlResultDrawTimePtrB = p;
    p->kind = 1;
    p->valueJ = 0;
    p->valueG = 0;
    p->valueF = 0;
}
#else
INCLUDE_ASM(btlResultInitWork);
#endif

INCLUDE_ASM(btlResultInitWorkProc);
INCLUDE_ASM(btlSetCmdWindowCursorNopDraw);

void btlSetCmdWindowCursorNop(void)
{
}

INCLUDE_ASM(btlSetCmdWindowCursorNopSet);

void btlResultStartTimerSet(s16 a1)
{
    btlResultDrawTimePtrB->value = a1;
}

INCLUDE_ASM(btlResultStartTimer);
INCLUDE_ASM(btlResultStopTimer);
INCLUDE_ASM(btlResultClearTimerFlag);
INCLUDE_ASM(btlResultSetKind);
INCLUDE_ASM(btlResultCheckEndSet);
INCLUDE_ASM(btlResultCheckEnd);
INCLUDE_ASM(btlSetCmdWindowCursorNopBSet);

void btlSetCmdWindowCursorNopB(void)
{
}

void btlSetCmdWindowCursorNopC(void)
{
}

INCLUDE_ASM(btlSetCmdWindowCursorNopCRun);
INCLUDE_ASM(btlResultDrawTimeCalc);
INCLUDE_ASM(btlResultDrawTime);

#ifdef NON_MATCHING
/* 27 of 59 words differ: retest */
void btlInitEffectTable(fclSummonEffectMdlTable_t *table, s32 objCount, s32 dataCount)
{
    btlEffectNodeMatrix_t *node;
    s32 i;

    btlEffectTable = table;
    table->nodeMatrices = (btlEffectNodeMatrix_t *)&table->objs[objCount];
    table->objCount = objCount;
    table->dataCount = dataCount;
    for (i = 0; i < objCount; i++) {
        table->objs[i].flagsB = 0;
    }
    for (i = 0; i < dataCount; i++) {
        node = &table->nodeMatrices[i];
        node->bufIndex = -1;
        node->flags = 0;
        node->value = -1;
    }
    btlInitEffectTablePtrB = 4096;
    table->valueK = 0;
    table->valueL = 0;
    table->valueJ = 0;
    table->scaleF = 4096;
    table->valueI = 0;
    table->scaleE = 4096;
    table->valueH = 0;
    table->baseMatrix = 4096;
    table->flags = 4096;
    table->resultBuf = 0;
    table->valueG = 0;
    table->value = 0;
    table->valueF = 0;
    table->scaleC = 4096;
    table->valueE = 0;
    table->scale = 4096;
    table->matrixWords = 0;
    table->matrix = 4096;
}
#else
INCLUDE_ASM(btlInitEffectTable);
#endif

btlInitEffectTableWork_t *btlGetEffectRec(s16 index)
{
    return &btlEffectTable->objs[index];
}

void btlGetEffectRecSet(s32 a1, s32 a2)
{
    btlEffectTable->objs[0].flagsB |= a2;
}

void btlGetEffectRecSetB(s16 index, s16 a2)
{
    btlEffectTable->objs[index].scale = a2;
}

INCLUDE_ASM(efcDeathsRouletteUpdateWheelCalc);

#ifdef NON_MATCHING
/* 7 of 14 words differ: 7 reg-only: retail lui btlEffectTable in v1 and index math in v0, ours swapped (same swap as comCmd_REACTEND). Tried void (worse), result local, table local */
s32 btlCheckEffectSlotUsedSet(s16 a1)
{
    fclSummonEffectMdlTable_t *table = btlEffectTable;
    btlInitEffectTableWork_t *obj = &table->objs[a1];

    obj->flagsB |= 6;
    return obj->flagsB;
}
#else
INCLUDE_ASM(btlCheckEffectSlotUsedSet);
#endif

s32 btlCheckEffectSlotUsedCalc(void)
{
    btlInitEffectTableWork_t *obj = btlEffectTable->objs;
    s32 i;

    for (i = 0; i < btlEffectTable->objCount; i++, obj++) {
        if (obj->flagsB) {
            break;
        }
    }
    return i != btlEffectTable->objCount;
}

s32 btlCheckEffectSlotUsed(s16 index)
{
    return btlEffectTable->objs[index].flagsB != 0;
}

s32 btlGetProjMode(void)
{
    return btlProjMode;
}

s32 btlEffectNodeDrawFuncsGetId0(s32 a1, char a2)
{
    return a1 >> (14 - a2);
}

INCLUDE_ASM(btlEffectNodeDrawFuncsCalcId1);
INCLUDE_ASM(btlEffectNodeDrawFuncsCalcId2);
INCLUDE_ASM(efcModelSetMatrixProc);
INCLUDE_ASM(efcModelSetMatrix);

void btlUpdateEffectsSet(s32 a1, s32 a2)
{
    btlEffectTable->valueB = a1;
    btlEffectTable->valueC = a2;
}

INCLUDE_ASM(efcSetEffectId);

void btlSetEffectTable(fclSummonEffectMdlTable_t *unkTable54)
{
    btlEffectTable = unkTable54;
}

fclSummonEffectMdlTable_t *btlGetEffectTable(s32 a1)
{
    return btlEffectTable;
}

INCLUDE_ASM(btlUpdateEffectsSetB);

void drawSetCmdWork(drawCmdWork_t *a1)
{
    drawCmdWork = a1;
}

void btlGetEffectTableNop(s32 a1)
{
}

void btlGetRecBufEntryPreNop(void)
{
}

INCLUDE_ASM(btlGetRecBufEntryPreNopCalc);

void btlGetEffectTableNopB(void)
{
}

void btlSetProjMode(s32 a1)
{
    btlProjMode = a1;
}

INCLUDE_ASM(btlCalcEffectNodeMatrix);

u32 *btlCalcEffectNodeMatrixArg0(u32 *a1)
{
    return btlCalcEffectNodeMatrix(a1, 0);
}

INCLUDE_ASM(btlCalcEffectNodeMatrixArgInit);
INCLUDE_ASM(btlCalcEffectNodeMatrixArgProc);
INCLUDE_ASM(btlCalcEffectNodeMatrixArgUpdate);
INCLUDE_ASM(btlCalcEffectNodeMatrixArgProcB);
INCLUDE_ASM(btlCalcEffectNodeMatrixArgBuild);

s32 btlCalcEffectNodeMatrixArgProcC(s32 a1, u32 *a2, s16 flags, s16 a4, s32 *a5, s32 a6)
{
    return btlCalcEffectNodeMatrixArgBuild(a1, a2, flags, a4, a5, a6, 0, 1);
}

s32 btlDebugFuncTableProcId1(s32 a1, u32 *a2, s16 flags, s16 a4, s32 *a5, s32 a6)
{
    return btlCalcEffectNodeMatrixArgBuild(a1, a2, flags, a4, a5, a6, 1, 0);
}

s16 btlDebugFuncTableProcId0(s32 a1, u32 *a2, s16 flags, s16 a4, s32 *a5, s32 a6)
{
    return btlCalcEffectNodeMatrixArgBuild(a1, a2, flags, a4, a5, a6, 0, 0);
}

INCLUDE_ASM(btlCalcEffectNodeMatrixArgProcD);
INCLUDE_ASM(btlCalcEffectNodeMatrixArgUpdateB);
INCLUDE_ASM(btlCalcEffectNodeMatricesProc);
INCLUDE_ASM(btlCalcEffectNodeMatrixArgRun);
INCLUDE_ASM(btlCalcEffectNodeMatricesProcB);
INCLUDE_ASM(btlCalcEffectNodeMatrices);
INCLUDE_ASM(btlDrawEffectNodesDraw);
INCLUDE_ASM(btlDrawEffectNodesDrawB);
INCLUDE_ASM(btlDrawEffectNodesDrawC);
INCLUDE_ASM(btlDrawEffectNodes);
INCLUDE_ASM(btlGetRecBufEntryProc);

void btlGetRecBufEntrySet(s32 index, s32 a2)
{
    btlRecBuf[index] = a2;
}

s32 btlGetRecBufEntry(s32 index)
{
    return btlRecBuf[index];
}

INCLUDE_ASM(btlGetRecBufEntryRun);

s32 btlGetRecBufEntryRet1(void)
{
    return 1;
}

INCLUDE_ASM(btlGetRecBufEntryRetGet);

char *btlGetRandBuf(void)
{
    return &btlRandBuf;
}

INCLUDE_ASM(btlGetRandBufGet);
INCLUDE_ASM(btlPickRandBufEntry);

char *btlSetRandBufEntry(s32 index, char a2)
{
    btlRandBuf[index] = a2;
    return btlRandBuf;
}

INCLUDE_ASM(btlSetRandBufEntryProc);
INCLUDE_ASM(btlCheckUnitAilmentIs);
INCLUDE_ASM(btlCheckUnitCharIs);
INCLUDE_ASM(btlCheckUnitStateIs);
INCLUDE_ASM(btlRandPickUnique);
INCLUDE_ASM(btlRandPickUniqueProc);
INCLUDE_ASM(btlRandPickUniqueProcB);
INCLUDE_ASM(btlRandPickUniqueProcC);
INCLUDE_ASM(btlInitEffectPoolProc);
INCLUDE_ASM(btlFusionSetupMembersProc);
