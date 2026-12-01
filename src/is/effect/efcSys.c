#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlProject.h"
#include "effect/efcSys.h"
#include "event/evtModelList.h"
#include "field/mapRoom.h"
#include "gte/gteMatrix.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"

INCLUDE_ASM(efcField39InitTrail);
INCLUDE_ASM(efcField39UpdateTrail);
INCLUDE_ASM(efcField_39);
INCLUDE_ASM(efcField40InitSprite);
INCLUDE_ASM(efcField_40);
INCLUDE_ASM(efcField40EmitParticle);
INCLUDE_ASM(efcField40Update);
INCLUDE_ASM(efcField41InitSprite);
INCLUDE_ASM(efcField_41);
INCLUDE_ASM(efcField41EmitParticle);
INCLUDE_ASM(efcField41Update);
INCLUDE_ASM(efcField42InitSprite);
INCLUDE_ASM(efcField_42);
INCLUDE_ASM(efcField42EmitParticle);
INCLUDE_ASM(efcField42Update);
INCLUDE_ASM(efcField43InitSprite);
INCLUDE_ASM(efcField_43);
INCLUDE_ASM(efcField43EmitParticle);
INCLUDE_ASM(efcField43Update);
INCLUDE_ASM(efcField44InitSprite);
INCLUDE_ASM(efcField_44);
INCLUDE_ASM(efcField44EmitParticle);
INCLUDE_ASM(efcField44Update);
INCLUDE_ASM(efcField45InitSprite);
INCLUDE_ASM(efcField_45);
INCLUDE_ASM(efcField45EmitParticle);
INCLUDE_ASM(efcField45Update);
INCLUDE_ASM(efcField46InitSprite);
INCLUDE_ASM(efcField_46);
INCLUDE_ASM(efcField46EmitParticle);
INCLUDE_ASM(efcField46Update);
INCLUDE_ASM(efcField47InitSprite);
INCLUDE_ASM(efcField_47);
INCLUDE_ASM(efcField47EmitParticle);
INCLUDE_ASM(efcField47Update);
INCLUDE_ASM(efcFieldInitWork);
INCLUDE_ASM(efcFieldFindEntryGet);

void efcFieldFindEntrySet(s32 a1, s32 a2)
{
    efcField47Work->objs[0].flagsB |= a2;
}

#ifdef NON_MATCHING
/* 7 of 11 words differ: nonmatch 7 (5 reg): objs[a1].scale store matches; retail returns base+84*a1 in v0 (record pointer), lui scheduled after sll; return type/record layout open (header_gaps, proto_fixes) */
u16 *efcFieldFindEntrySetB(s16 a1, u16 a2)
{
    efcField47Work->objs[a1].scale = a2;
}
#else
INCLUDE_ASM(efcFieldFindEntrySetB);
#endif

INCLUDE_ASM(efcFieldFindEntry);

#ifdef NON_MATCHING
/* 7 of 14 words differ: gap closed (objs[].flagsB); 7 reg-only: index temps v0/v1 swapped; tried |= return, result local, base+index split; try void proto or s32 index */
s32 efcFieldCheckActiveSet(s16 a1)
{
    btlInitEffectTableWork_t *obj;

    obj = efcField47Work->objs;
    obj += a1;
    return obj->flagsB |= 6;
}
#else
INCLUDE_ASM(efcFieldCheckActiveSet);
#endif

#ifdef NON_MATCHING
/* 4 of 20 words differ: pc decoded (objs walk, stride 0x54); 4 reg-only: beq/xor operand order (i,count) swapped; tried i!=count, count!=i, count>i loop cond */
s32 efcFieldCheckActive(void)
{
    s32 count = efcField47Work->objCount;
    btlInitEffectTableWork_t *obj = efcField47Work->objs;
    s32 i;

    for (i = 0; count > i; i++, obj++) {
        if (obj->flagsB) {
            break;
        }
    }
    return count != i;
}
#else
INCLUDE_ASM(efcFieldCheckActive);
#endif

s32 efcFieldDrawPrimsGet(s16 a1)
{
    return efcField47Work->objs[a1].flagsB != 0;
}

s32 efcFieldDrawFuncsGetId0(s32 a1, char a2)
{
    return a1 >> (14 - a2);
}

INCLUDE_ASM(efcField47DrawPrims);
INCLUDE_ASM(efcModelSetMatrix_0);
INCLUDE_ASM(efcInitPoolsProc);
INCLUDE_ASM(efcInitPools);
INCLUDE_ASM(efcInitPoolsSet);
INCLUDE_ASM(efcInitPoolsProcB);
INCLUDE_ASM(efcUpdateSlots);

#ifdef NON_MATCHING
/* 8 of 9 words differ: nonmatch 8: retail keeps efcFieldSys in v1 (heapCur and slotCur loaded off it) and returns the result in v0 with the heapCur store last; gcc uses a1 and copies the result. Sonnet: try the result in a local returned after the stores */
s32 efcCheckRunningSet(s32 flags)
{
    efcSlot_t *slotCur;
    s32 result;

    result = efcFieldSys->heapCur - (flags & 0xFFFFFFFC);
    slotCur = efcFieldSys->slotCur;
    efcFieldSys->heapCur = result;
    slotCur->pool = (void *)result;
    return result;
}
#else
INCLUDE_ASM(efcCheckRunningSet);
#endif

INCLUDE_ASM(efcCheckRunning);

void efcCheckRunningNop(void)
{
}

void efcProjectToScreenPreNop(void)
{
}

void efcCheckRunningNopB(void)
{
}

void efcCheckRunningNopC(void)
{
}

s32 efcCheckRunningRet0(void)
{
    return 0;
}

INCLUDE_ASM(efcCheckRunningRetCalc);
INCLUDE_ASM(fldCmdYKEFCSTPSet);
INCLUDE_ASM(efcCheckRunningRetProc);
INCLUDE_ASM(efcProjectToScreen);

void efcProjectToScreenNop(void)
{
}

void efcFieldStartLoadPreNop(void)
{
}

INCLUDE_ASM(efcFieldStartLoadPreNopSet);

void efcProjectToScreenNopB(void)
{
}

INCLUDE_ASM(efcFieldStartLoad);
INCLUDE_ASM(efcFieldLoadFile);
INCLUDE_ASM(efcFieldLoadFileDraw);
INCLUDE_ASM(efcCalcNodeMatrixDraw);
INCLUDE_ASM(efcCalcNodeMatrix);

u32 *efcCalcNodeMatrixArg0(u32 *a1)
{
    return efcCalcNodeMatrix(a1, 0);
}

INCLUDE_ASM(efcCalcNodeMatrixArgInit);
INCLUDE_ASM(efcCalcNodeMatrixArgProc);
INCLUDE_ASM(efcInitFieldSysUpdate);
INCLUDE_ASM(efcInitFieldSysProc);

#ifdef NON_MATCHING
/* 91 of 116 words differ: nonmatch 91: register assignment (target s2=v7 via seh, s1=a1; ours swapped) and store order differ; proto a5 s32 (no seh); draft is the Hex-Rays body against the header with no casts */
s32 efcInitFieldSys(efcSys_t *a1, s32 a2, s16 a3, s32 a4, s32 a5)
{
    s32 v7;
    efcFieldPool_t **p_attr;
    struct efcFieldPool_tag **p_table;
    evtInitAtexListWork_t *animData;
    s32 *p_scaleB;
    efcSlot_t *slot;
    s16 v15;
    efcRec44_t *v16;
    s32 v17;
    efcRec44_t *v18;
    s32 v19;
    efcRec44_t *v20;
    s32 v21;
    s32 result;

    v7 = a3;
    eflwPlayTimeaBranchEventClearValueSet();
    p_attr = &efcFieldPool[640].animData[0].attr;
    p_table = &efcFieldPool[26].table;
    animData = efcFieldPool[60].animData;
    efcFieldSys = a1;
    p_scaleB = &efcFieldPool[94].animData[0].scaleB;
    a1->pool = 1;
    a1->ptrC = p_scaleB;
    a1->ptrE = (s32 *)&efcInitFieldSysBufB;
    a1->ptrF = (s32 *)&efcInitFieldSysBuf;
    a1->alloc = efcCheckRunningSet;
    a1->initPoolsProcB = efcInitPoolsProcB;
    a1->checkRunningNopCB = efcCheckRunningNopC;
    a1->playSe = efcProjectToScreenPreNop;
    slot = a1->slot;
    a1->ptr = p_table;
    a1->animData = animData;
    a1->ptrD = p_attr;
    a1->heapTop = a2;
    a1->checkRunningNopD = efcCheckRunningNop;
    a1->checkRunningNopBB = efcCheckRunningNopB;
    a1->ret0 = efcCheckRunningRet0;
    a1->slotCount = v7;
    a1->slotList = a1->slot;
    a1->heapCur = a2;
    a1->checkRunningNop = efcCheckRunningNop;
    a1->checkRunningNopB = efcCheckRunningNop;
    a1->checkRunningNopC = efcCheckRunningNop;
    if (v7 > 0) {
        v15 = v7;
        do {
            v15--;
            slot->flags = 0;
            ++slot;
        } while (v15);
    }
    v16 = a1->rec[0];
    v17 = 16;
    do {
        --v17;
        v16->unit = 255;
        ++v16;
    } while (v17);
    a1->recEnd[0].unit = -1;
    v18 = a1->rec[1];
    v19 = 16;
    do {
        --v19;
        v18->unit = 255;
        ++v18;
    } while (v19);
    a1->recEnd[1].unit = -1;
    v20 = a1->rec[2];
    v21 = 16;
    do {
        --v21;
        v20->unit = 255;
        ++v20;
    } while (v21);
    result = a4 + (4 << a5);
    a1->recEnd[2].unit = -1;
    a1->ptrG[1] = (void *)result;
    a1->valueC = a5;
    a1->valueE = 0;
    a1->ptrG[0] = (void *)a4;
    a1->valueD = 0;
    return result;
}
#else
INCLUDE_ASM(efcInitFieldSys);
#endif

INCLUDE_ASM(efcInitFieldSysBuild);

s32 efcStartFieldEffectProc(s32 a1, u32 *a2, s16 a3, s16 a4, s32 *a5, s32 a6)
{
    s32 result;

    result = efcInitFieldSysBuild(a1, a2, a3, a4, a5, a6, 0, 1);
    return result;
}

s32 efcStartFieldEffectProcB(s32 a1, u32 *a2, s16 a3, s16 a4, s32 *a5, s32 a6)
{
    return efcInitFieldSysBuild(a1, a2, a3, a4, a5, a6, 1, 0);
}

s32 efcStartFieldEffectProcC(s32 a1, u32 *a2, s16 flags, s16 a4, s32 *a5, const char *a6)
{
    return efcInitFieldSysBuild(a1, a2, flags, a4, a5, (s32)a6, 0, 0);
}

INCLUDE_ASM(efcStartFieldEffectProcD);
INCLUDE_ASM(efcStartFieldEffect);
INCLUDE_ASM(efcFieldPoolInit);
INCLUDE_ASM(efcFieldPoolInitUpdate);
INCLUDE_ASM(efcFieldUpdateNodesProc);
INCLUDE_ASM(efcFieldPoolInitRun);
INCLUDE_ASM(efcFieldUpdateNodesProcB);
INCLUDE_ASM(efcField47UpdateNodes);
INCLUDE_ASM(efcField47Draw);

#ifdef NON_MATCHING
/* 117 of 142 words differ: nonmatch 117 first draft; prologue/reg alloc differ (flags kept in s5), index->buf is s32 but asm sb byte (header gap?), sys vs efcFieldSys reload shapes untried */
void efcUpdateFieldSys(s32 flags)
{
    efcFieldPool_t *pool = efcFieldPool;
    efcSys_t *sys = efcFieldSys;
    efcFieldPool_t *prev = pool;
    efcFieldPool_t *cur = pool->summonAtexData;
    s32 mat[11];
    s32 count;
    s32 i;
    efcSlot_t *slot;
    char *buf;

    mapLoadTexPagesNopC();
    while (cur != NULL) {
        if (cur->efcSlot->flags == 0 && !efcCheckPoolBusy()) {
            cur->index->buf = 3;
            evtPoolFree(&cur, &pool->next, &pool->table, prev, 16);
        }
        prev = cur;
        cur = cur->summonAtexData;
    }
    if (pool->summonAtexData == NULL) {
        return;
    }
    PushMatrix();
    btlSetProjMode(2);
    slot = sys->slotList;
    if (sys->pool & 2) {
        count = 0;
        for (i = 0; i < efcFieldSys->slotCount; i++, slot++) {
            if (!(slot->flags & 1)) {
                continue;
            }
            efcFieldSys->slotCur = slot;
            if (slot->valueD(efcFieldSys) == 1) {
                count++;
                slot->frame = slot->frame + 1;
                if (slot->frame >= 30001) {
                    slot->frame = 1;
                }
            } else {
                slot->flags = 0;
            }
        }
        ReadRotMatrix(mat);
        efcRecPoolInitInit(flags, (s32)mat);
        btlInitEffectPoolsDraw(flags, (s32)mat);
        if (count == 0) {
            efcFieldSys->heapCur = efcFieldSys->heapTop;
        }
    }
    buf = sysMemZalloc(0x4000);
    efcField47Draw((s32)sys->ptrG[flags], 10, (s32)buf, 2);
    sysMemFree(buf);
    PopMatrix();
}
#else
INCLUDE_ASM(efcUpdateFieldSys);
#endif
