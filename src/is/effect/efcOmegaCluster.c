#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcOmegaCluster.h"

INCLUDE_ASM(efcSkillOmegaCluster);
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
