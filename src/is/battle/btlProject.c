#include "common.h"
#include "battle/btlProject.h"

INCLUDE_ASM(eflwPlayTimeaBranchEvent);

void eflwPlayTimeaBranchEventClearValueSet(void)
{
    eflwPlayTimeaBranchEventValue = 1;
}

void eflwPlayTimeaBranchEventClearValue(void)
{
    eflwPlayTimeaBranchEventValue = 0;
}

s32 eflwPlayTimeaBranchEventGetValue(void)
{
    return eflwPlayTimeaBranchEventValue;
}

INCLUDE_ASM(efcInitRecPool);

s32 efcCheckPoolBusy(void)
{
    s32 count = efcRecPool->recCount;
    btlCalcEffectNodeMatricesWorkB_t *rec = efcRecPool->rec;
    s32 i;

    for (i = 0; i < count; i++, rec++) {
        if (rec->head != NULL) {
            return 1;
        }
    }
    return 0;
}

void func_089640E0(s32 a1)
{
    btlCalcEffectNodeMatricesWorkB_t *rec = &efcRecPool->rec[a1];
    btlEffectNodeMatricesWorkBHead_t *head;

    for (head = rec->head; head != NULL; head = head->head) {
        if (head->value & 2) {
            head->value = 0;
        }
    }
    rec->allocItemFlags = 0;
    rec->head = NULL;
}

void efcAllocItemSet(s32 index, s16 a2)
{
    efcRecPool->rec[index].scale = a2;
}

INCLUDE_ASM(efcAllocItemSetB);
INCLUDE_ASM(efcAllocItem);

void efcCheckPoolBusyNop(void)
{
}

s32 efcGetActCameraId(void)
{
    return btlActCameraId;
}

INCLUDE_ASM(efcGetActCameraIdSet);
INCLUDE_ASM(efcInitWorkPool);
INCLUDE_ASM(efcInitWorkPoolCalc);
INCLUDE_ASM(efcInitWorkPoolGet);
INCLUDE_ASM(efcInitWorkPoolProc);
INCLUDE_ASM(efcInitWorkPoolNopProc);
INCLUDE_ASM(efcInitWorkPoolNopSet);

void efcInitWorkPoolNop(void)
{
}

INCLUDE_ASM(efcCalcDirAngles);
INCLUDE_ASM(btlSetEffectBufsSet);
INCLUDE_ASM(btlSetEffectBufsProc);
INCLUDE_ASM(btlSetEffectBufsSetB);
INCLUDE_ASM(btlSetEffectBufs);

#ifdef NON_MATCHING
/* 8 of 9 words differ: 8 off (4 reg-only, one extra move v0): btlEffectPool now efcSys_t * (gap closed); s32 heapCur stored into slotCur->pool (utlPool_t *) is an int to pointer conversion, header gap; tried no locals, reversed stores */
s32 efcResetEmittersPreNopSet(s32 size)
{
    efcSys_t *sys;
    efcSlot_t *slot;
    s32 heap;

    sys = btlEffectPool;
    slot = sys->slotCur;
    heap = sys->heapCur - (size & ~3);
    sys->heapCur = heap;
    slot->pool = heap;
    return heap;
}
#else
INCLUDE_ASM(efcResetEmittersPreNopSet);
#endif

void efcResetEmittersPreNop(void)
{
}

void efcInitWorkPoolNopB(void)
{
}

void efcInitWorkPoolNopC(void)
{
}

void efcInitWorkPoolNopD(void)
{
}

s32 efcInitWorkPoolRet0(void)
{
    return 0;
}

INCLUDE_ASM(efcResetEmitters);
INCLUDE_ASM(efcGetSkillIndexSet);
INCLUDE_ASM(efcProphecyInitModelProc);
INCLUDE_ASM(efcGetSkillIndex);
INCLUDE_ASM(btlEffectLoadNext);
INCLUDE_ASM(btlCalcEffectNodeMatricesGet);
INCLUDE_ASM(btlCalcEffectNodeMatricesProcC);
INCLUDE_ASM(btlEffectLoadNextUpdate);
INCLUDE_ASM(btlGetActCameraFlagCalc);
INCLUDE_ASM(btlGetActCameraFlag);
INCLUDE_ASM(btlUpdateEffectsProc);
INCLUDE_ASM(btlEcmPatackTaskProcB);
INCLUDE_ASM(btlProjectActPointRun);
INCLUDE_ASM(btlProjectActPointRunB);
INCLUDE_ASM(btlSeqCmdStartEffectRun);
INCLUDE_ASM(btlSeqCmdStartEffectProc);
INCLUDE_ASM(btlProjectActPointProc);
INCLUDE_ASM(btlProjectActPointProcB);
INCLUDE_ASM(btlProjectActPoint);

s32 j_btlProjectActPoint(btlProjectActPointWork_t *a1, efcField06Particle_t *a2, u32 *a3)
{
    return btlProjectActPoint(a1, a2, a3);
}

s32 j_btlProjectActPointB(btlProjectActPointWork_t *a1, efcField06Particle_t *a2, u32 *a3)
{
    return btlProjectActPoint(a1, a2, a3);
}

s32 j_btlProjectActPointC(btlProjectActPointWork_t *a1, efcField06Particle_t *a2, u32 *a3)
{
    return btlProjectActPoint(a1, a2, a3);
}

s32 j_btlProjectActPointD(btlProjectActPointWork_t *a1, efcField06Particle_t *a2, u32 *a3)
{
    return btlProjectActPoint(a1, a2, a3);
}

INCLUDE_ASM(btlProjectActPointSet);
INCLUDE_ASM(btlProjectActPointDraw);
INCLUDE_ASM(btlEcmPatackTaskProcC);
INCLUDE_ASM(efcClearRecsTimed);
INCLUDE_ASM(btlStartActEffect);
INCLUDE_ASM(btlEffectPoolInit);
INCLUDE_ASM(btlEffectInit);
INCLUDE_ASM(btlEffectInitProc);
INCLUDE_ASM(btlEffectInitDraw);
INCLUDE_ASM(efcRecPoolInitInit);
INCLUDE_ASM(efcRecPoolInit);
INCLUDE_ASM(btlInitEffectPools);
INCLUDE_ASM(btlInitEffectPoolsDraw);
INCLUDE_ASM(btlUpdateEffectsRun);
INCLUDE_ASM(btlUpdateEffects);
