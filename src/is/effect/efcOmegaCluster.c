#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcOmegaCluster.h"
#include "effect/efcSealsRaid.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"
#include "shop/shopSell.h"

static inline void efcOmegaClusterPrepare(void)
{
    void *buf = efcOmegaClusterSlot->pool;
    efcOmegaClusterWork_t *work;
    efcOmegaCluster_t *entry;
    const s8 *units;
    s32 i;

    efcOmegaClusterPools = buf;
    work = efcOmegaClusterWork;
    entry = work->valueC;
    work->hitFunc = efcOmegaClusterHitMain;
    work->flag = 0;
    work->count = 0;
    work->countB = 0;
    for (i = 0; i < 16; i++) {
        entry[i].cancelIndex = -1;
    }
    units = (const s8 *)efcOmegaClusterSys + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->cancelIndex = 2 * i;
    } while (++i != 16);
    work->countB = i;
}
static inline s32 efcOmegaClusterFrameIsDue(const efcOmegaCluster_t *entry, const s16 *current)
{
    return entry->cancelIndex == *current;
}
static inline s32 efcOmegaClusterCheck(void *buf, s16 frame)
{
    efcOmegaClusterWork_t *work;
    efcOmegaCluster_t *entry;
    s32 i = 0;

    efcOmegaClusterPools = buf;
    work = efcOmegaClusterWork;
    entry = work->valueC;
    while (i < work->countB) {
        s32 due = efcOmegaClusterFrameIsDue(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcOmegaClusterSys;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcOmegaClusterSys->slotList[hitSlot].index = i;
                }
            }
            efcOmegaClusterWork->count++;
        }
        work = efcOmegaClusterWork;
        ++i;
    }
    return work->count < work->countB;
}

s32 efcSkillOmegaCluster(efcSys_t *sys)
{
    efcOmegaClusterSysCopy = sys;
    efcOmegaClusterSlotCopy = sys->slotCur;
    efcOmegaClusterSys = sys;
    efcOmegaClusterSlot = sys->slotCur;
    if (!efcOmegaClusterSlot->frame) {
        sys->alloc(0);
        efcOmegaClusterPrepare();
    }
    return efcOmegaClusterCheck(efcOmegaClusterSlot->pool, efcOmegaClusterSlot->frame);
}

INCLUDE_ASM(efcOmegaClusterInitHit);
INCLUDE_ASM(efcOmegaClusterUpdateHit);

#ifdef NON_MATCHING
/* 16 of 48 words differ: 16 off (10 reg): Hex-Rays v3 join local (cur = slot; cur = efcOmegaClusterSlot in the if) and SysCopy, Sys, SlotCopy, Slot store order fix size and lui order; cur lands in t0 not v0 and the SlotCopy/Sys stores swap */
s32 efcOmegaClusterHitMain(efcSys_t *sys)
{
    efcSlot_t *slot;
    efcSlot_t *cur;
    s32 frame;

    slot = sys->slotCur;
    efcOmegaClusterSysCopy = sys;
    frame = slot->frame;
    efcOmegaClusterSys = sys;
    efcOmegaClusterSlotCopy = slot;
    efcOmegaClusterSlot = slot;
    cur = slot;
    if (frame == 0) {
        sys->alloc(32);
        efcOmegaClusterHitPool = efcOmegaClusterSlot->pool;
        utlPoolInit(efcOmegaClusterHitPool, 1, 16, efcOmegaClusterInitHit, efcOmegaClusterUpdateHit);
        utlPoolAlloc(efcOmegaClusterHitPool);
        cur = efcOmegaClusterSlot;
    }
    efcOmegaClusterHitPool = cur->pool;
    utlPoolUpdate(efcOmegaClusterHitPool);
    return utlPoolCount(efcOmegaClusterHitPool) != 0;
}
#else
INCLUDE_ASM(efcOmegaClusterHitMain);
#endif

INCLUDE_ASM(efcPoisonGasInitParticle);
INCLUDE_ASM(efcSkillPoisonGas);
INCLUDE_ASM(efcPoisonGasUpdateParticle);
