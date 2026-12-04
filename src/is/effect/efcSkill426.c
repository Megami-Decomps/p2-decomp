#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSkill142.h"
#include "effect/efcSkill426.h"

INCLUDE_ASM(efcSkillR_426);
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
