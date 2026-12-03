#include "common.h"
#include "battle/btlProject.h"
#include "system/sysBoot.h"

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

#ifdef NON_MATCHING
/* 44 of 45 words differ: nonmatch: same shape as efcInitWorkPool: target keeps &a1[1] in a0 and iterates a copy; casts needed for rec/item element sizes */
void efcInitRecPool(efcRecPool_t *a1, s32 index, s32 a3, s32 (*a4)(u8 **a1, s32 index))
{
    efcRecPool_t *v5;
    s32 v6;
    efcRecPoolItem_t *v7;
    s32 *v8;
    s32 v9;
    u8 *v10;

    if (!a4) {
        a4 = efcGetActCameraIdSet;
    }
    efcRecPool = a1;
    v5 = a1 + 1;
    a1->recCount = index;
    a1->count = a3;
    a1->valueB = 0;
    a1->rec = (btlCalcEffectNodeMatricesWorkB_t *)&a1[1];
    a1->index = 0;
    if (index > 0) {
        for (v6 = 0; v6 != index; ++v6) {
            v5->bufIndex = 0;
            v5[1].bufIndex = 0;
            v5 = (efcRecPool_t *)((char *)v5 + 124);
        }
    }
    v7 = (efcRecPoolItem_t *)((char *)&a1[1] + 124 * index);
    a1->item = v7;
    v8 = (s32 *)v7;
    if (a3 > 0) {
        for (v9 = 0; v9 != a3; ++v9) {
            v8[1] = 0;
            v8[0] = 0;
            v8 += 20;
        }
    }
    v10 = (u8 *)&v7[a3];
    a1->alloc = a4;
    a1->bufSize = (u32)(80 * a3) >> 1;
    a1->bufBase = v10;
    a1->bufIndex = 0;
    a1->bufCur = v10;
}
#else
INCLUDE_ASM(efcInitRecPool);
#endif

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

void efcRecPoolClearRec(s32 a1)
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

#ifdef NON_MATCHING
/* 26 of 47 words differ: nonmatch: loops count up with a separate pointer (target v5 = copy of a0 = &pool[1], counter t0); tried for(<), if(>0)+for(!=), typed element pointers (worse); structs fit only via casts (header: effects/recs element sizes 0x70/0x1c, pool+1 is 0x2c) */
void efcInitWorkPool(efcWorkPool_t *btlWork8CFB84C, s32 a2, s32 a3, s32 (*a4)(s32 *a1, s32 a2))
{
    efcWorkPool_t *v5;
    s32 i;
    efcInitWorkPoolWorkC_t *v7;
    efcInitWorkPoolWorkC_t *v8;
    s32 j;
    s32 v10;

    if (!a4) {
        a4 = btlSetEffectBufsSet;
    }
    efcWorkPool = btlWork8CFB84C;
    v5 = btlWork8CFB84C + 1;
    btlWork8CFB84C->effectCount = a2;
    btlWork8CFB84C->count = 0;
    btlWork8CFB84C->effects = (efcInitWorkPoolWorkB_t *)v5;
    if (a2 > 0) {
        for (i = 0; i != a2; ++i) {
            v5->bufIndex = 0;
            v5 = (efcWorkPool_t *)((char *)v5 + 112);
        }
    }
    v7 = (efcInitWorkPoolWorkC_t *)((char *)&btlWork8CFB84C[1] + 112 * a2);
    btlWork8CFB84C->recCount = a3;
    v8 = v7;
    btlWork8CFB84C->valueG = 0;
    btlWork8CFB84C->recs = v7;
    if (a3 > 0) {
        for (j = 0; j != a3; ++j) {
            v8->flags = 0;
            v8 = (efcInitWorkPoolWorkC_t *)((char *)v8 + 28);
        }
    }
    v10 = (s32)v7 + 28 * a3;
    btlWork8CFB84C->alloc = a4;
    btlWork8CFB84C->bufSize = (u32)(832 * a3) >> 1;
    btlWork8CFB84C->bufBase = v10;
    btlWork8CFB84C->bufIndex = 0;
    btlWork8CFB84C->bufCur = v10;
}
#else
INCLUDE_ASM(efcInitWorkPool);
#endif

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
