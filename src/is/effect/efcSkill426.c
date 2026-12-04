#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/frmForm.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSkill426.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"

static inline void efcRPrepare_426(void)
{
    void *buf = efcRSlot_426->pool;
    efcRWork426_t *work;
    efcR426Work_t *entry;
    const s8 *units;
    s32 i;

    efcRPools_426 = buf;
    work = efcRWork_426;
    entry = work->valueC;
    work->hitFunc = efcRHitMain_426;
    work->flag = 0;
    work->count = 0;
    work->countB = 0;
    for (i = 0; i < 16; i++) {
        entry[i].cancelIndex = -1;
    }
    units = (const s8 *)efcRSys_426 + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->cancelIndex = 2 * i;
    } while (++i != 16);
    work->countB = i;
}
static inline s32 efcRFrameIsDue_426(const efcR426Work_t *entry, const s16 *current)
{
    return entry->cancelIndex == *current;
}
static inline s32 efcRCheck_426(void *buf, s16 frame)
{
    efcRWork426_t *work;
    efcR426Work_t *entry;
    s32 i = 0;

    efcRPools_426 = buf;
    work = efcRWork_426;
    entry = work->valueC;
    while (i < work->countB) {
        s32 due = efcRFrameIsDue_426(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcRSys_426;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcRSys_426->slotList[hitSlot].index = i;
                }
            }
            efcRWork_426->count++;
        }
        work = efcRWork_426;
        ++i;
    }
    return work->count < work->countB;
}

s32 efcSkillR_426(efcSys_t *sys)
{
    efcRSysCopy_426 = sys;
    efcRSlotCopy_426 = sys->slotCur;
    efcRSys_426 = sys;
    efcRSlot_426 = sys->slotCur;
    if (!efcRSlot_426->frame) {
        sys->alloc(0);
        efcRPrepare_426();
    }
    return efcRCheck_426(efcRSlot_426->pool, efcRSlot_426->frame);
}

INCLUDE_ASM(efcRInitModel_426);

s32 efcRUpdateModel_426(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRUpdateModelProcE);
INCLUDE_ASM(efcRHitMainProc);

s32 efcRHitMain_426(efcSys_t *sys)
{
    enum { ELEMENT_SIZE = 0x20 };
    efcRHitPools426_t *pools;
    s32 *frames;
    s32 frame;

    efcRSysCopy_426 = sys;
    efcRSlotCopy_426 = sys->slotCur;
    efcRSys_426 = sys;
    efcRSlot_426 = sys->slotCur;
    if (efcRSlot_426->frame == 0) {
        sys->alloc(sizeof(*pools));
        pools = efcRSlot_426->pool;
        efcRHitPool_426 = pools;
        utlPoolInit(&pools->model, 1, ELEMENT_SIZE,
                    (s32 (*)(void *))efcRInitModel_426, (s32 (*)(void *))efcRUpdateModel_426);
        utlPoolInit(&efcRHitPool_426->shards, 4, sizeof(efcRInitShard426Work_t),
                    (s32 (*)(void *))efcRInitShard_426, (s32 (*)(void *))efcRUpdateShard_426);
        utlPoolInit(&efcRHitPool_426->target, 1, ELEMENT_SIZE,
                    (s32 (*)(void *))efcRUpdateModelProcE, (s32 (*)(void *))efcRHitMainProc);
        efcRSys_426->playSe(NULL);
    }

    pools = efcRSlot_426->pool;
    efcRHitPool_426 = pools;
    frames = efcRHitTable_426;
    if (efcRSlot_426->frame == frames[0]) {
        utlPoolAlloc(&pools->model);
    }
    if (efcRSlot_426->frame == frames[1]) {
        utlPoolAlloc(&efcRHitPool_426->target);
    }
    frame = efcRSlot_426->frame;
    if (frame >= frames[0]) {
        if (frame < frames[2]) {
            if (!(frame & 7)) {
                utlPoolAlloc(&efcRHitPool_426->shards);
            }
        }
    }
    utlPoolUpdate(&efcRHitPool_426->model);
    utlPoolUpdate(&efcRHitPool_426->shards);
    utlPoolUpdate(&efcRHitPool_426->target);
    return utlPoolCount(&efcRHitPool_426->model) ||
           utlPoolCount(&efcRHitPool_426->shards) ||
           utlPoolCount(&efcRHitPool_426->target);
}

INCLUDE_ASM(efcRInitShard_426);
INCLUDE_ASM(efcREmitParticle_426);
INCLUDE_ASM(efcRUpdateShard_426);
