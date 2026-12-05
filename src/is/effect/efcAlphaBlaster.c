#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAlphaBlaster.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"
#include "shop/shopSell.h"

static inline void efcAlphaBlasterPrepare(void)
{
    void *buf = efcAlphaBlasterSlot->pool;
    efcAlphaBlaster_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcAlphaBlasterPools = buf;
    work = efcAlphaBlasterWork;
    entry = work->rec;
    work->hitFunc = efcAlphaBlasterHitMain;
    work->flag = 0;
    work->count = 0;
    work->targetCount = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcAlphaBlasterSys + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 2 * i;
    } while (++i != 16);
    work->targetCount = i;
}
static inline s32 efcAlphaBlasterFrameIsDue(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}
static inline s32 efcAlphaBlasterCheck(void *buf, s16 frame)
{
    efcAlphaBlaster_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcAlphaBlasterPools = buf;
    work = efcAlphaBlasterWork;
    entry = work->rec;
    while (i < work->targetCount) {
        s32 due = efcAlphaBlasterFrameIsDue(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcAlphaBlasterSys;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcAlphaBlasterSys->slotList[hitSlot].index = i;
                }
            }
            efcAlphaBlasterWork->count++;
        }
        work = efcAlphaBlasterWork;
        ++i;
    }
    return work->count < work->targetCount;
}

s32 efcSkillAlphaBlaster(efcSys_t *sys)
{
    efcAlphaBlasterSysCopy = sys;
    efcAlphaBlasterSlotCopy = sys->slotCur;
    efcAlphaBlasterSys = sys;
    efcAlphaBlasterSlot = sys->slotCur;
    if (!efcAlphaBlasterSlot->frame) {
        sys->alloc(0);
        efcAlphaBlasterPrepare();
    }
    return efcAlphaBlasterCheck(efcAlphaBlasterSlot->pool, efcAlphaBlasterSlot->frame);
}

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
