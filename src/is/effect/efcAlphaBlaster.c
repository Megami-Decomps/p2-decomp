#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcAlphaBlaster.h"

INCLUDE_ASM(efcSkillAlphaBlaster);
INCLUDE_ASM(efcAlphaBlasterInitHit);
INCLUDE_ASM(efcAlphaBlasterUpdateHit);

#ifdef NON_MATCHING
/* 16 of 48 words differ: 16 (10 reg-only), cast-free: the slot copy for the post-if pool load is scheduled before lh frame into t0 (retail after the SlotCopy store, into v0); same blocker as efcSkillPoisma, efcSalamanderHitMain. Globals-only form drops the copy */
s32 efcAlphaBlasterHitMain(efcSys_t *sys)
{
    efcSlot_t *slot = sys->slotCur;
    efcSlot_t *cur;
    s32 frame;

    efcAlphaBlasterSysCopy = sys;
    efcAlphaBlasterSys = sys;
    frame = slot->frame;
    efcAlphaBlasterSlotCopy = slot;
    efcAlphaBlasterSlot = slot;
    cur = efcAlphaBlasterSlot;
    if (frame == 0) {
        sys->alloc(32);
        efcAlphaBlasterHitPool = efcAlphaBlasterSlot->pool;
        utlPoolInit(efcAlphaBlasterHitPool, 1, 16, efcAlphaBlasterInitHit, efcAlphaBlasterUpdateHit);
        utlPoolAlloc(efcAlphaBlasterHitPool);
        cur = efcAlphaBlasterSlot;
    }
    efcAlphaBlasterHitPool = cur->pool;
    utlPoolUpdate(efcAlphaBlasterHitPool);
    return utlPoolCount(efcAlphaBlasterHitPool) != 0;
}
#else
INCLUDE_ASM(efcAlphaBlasterHitMain);
#endif
