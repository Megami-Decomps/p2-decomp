#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSkill407.h"

INCLUDE_ASM(efcR_407InitModel);

s32 efcR_407UpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRUpdateModelProc);
INCLUDE_ASM(efcSkillRProc);

s32 efcSkillR_407(efcSys_t *sys)
{
    enum { ELEMENT_SIZE = 0x20 };
    efcRHitPools_t *pools;
    s32 *frames;
    s32 frame;

    efcRSysCopy_407 = sys;
    efcRSlotCopy_407 = sys->slotCur;
    efcRSys_407 = sys;
    efcRSlot_407 = sys->slotCur;
    if (efcRSlot_407->frame == 0) {
        sys->alloc(sizeof(*pools));
        pools = efcRSlot_407->pool;
        efcRPools_407 = pools;
        utlPoolInit(&pools->model, 1, ELEMENT_SIZE,
                    (s32 (*)(void *))efcR_407InitModel, (s32 (*)(void *))efcR_407UpdateModel);
        utlPoolInit(&efcRPools_407->shards, 4, sizeof(efcRInitShard407Work_t),
                    (s32 (*)(void *))efcRInitShard_407, (s32 (*)(void *))efcRUpdateShard_407);
        utlPoolInit(&efcRPools_407->target, 1, ELEMENT_SIZE,
                    (s32 (*)(void *))efcRUpdateModelProc, (s32 (*)(void *))efcSkillRProc);
        efcRSys_407->playSe(NULL);
    }

    pools = efcRSlot_407->pool;
    efcRPools_407 = pools;
    frames = efcRTable_407;
    if (efcRSlot_407->frame == frames[0]) {
        utlPoolAlloc(&pools->model);
    }
    if (efcRSlot_407->frame == frames[1]) {
        utlPoolAlloc(&efcRPools_407->target);
    }
    frame = efcRSlot_407->frame;
    if (frame >= frames[0]) {
        if (frame < frames[2]) {
            if (!(frame & 7)) {
                utlPoolAlloc(&efcRPools_407->shards);
            }
        }
    }
    utlPoolUpdate(&efcRPools_407->model);
    utlPoolUpdate(&efcRPools_407->shards);
    utlPoolUpdate(&efcRPools_407->target);
    return utlPoolCount(&efcRPools_407->model) ||
           utlPoolCount(&efcRPools_407->shards) ||
           utlPoolCount(&efcRPools_407->target);
}

INCLUDE_ASM(efcRInitShard_407);
INCLUDE_ASM(efcREmitParticle_407);
INCLUDE_ASM(efcRUpdateShard_407);
