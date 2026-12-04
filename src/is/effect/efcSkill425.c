#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSkill425.h"

INCLUDE_ASM(efcR_425InitModel);

s32 efcR_425UpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRUpdateModelProcD);
INCLUDE_ASM(efcSkillRProcD);

s32 efcSkillR_425(efcSys_t *sys)
{
    enum { ELEMENT_SIZE = 0x20 };
    efcRHitPools_t *pools;
    s32 *frames;
    s32 frame;

    efcRSysCopy_425 = sys;
    efcRSlotCopy_425 = sys->slotCur;
    efcRSys_425 = sys;
    efcRSlot_425 = sys->slotCur;
    if (efcRSlot_425->frame == 0) {
        sys->alloc(sizeof(*pools));
        pools = efcRSlot_425->pool;
        efcRPools_425 = pools;
        utlPoolInit(&pools->model, 1, ELEMENT_SIZE,
                    (s32 (*)(void *))efcR_425InitModel, (s32 (*)(void *))efcR_425UpdateModel);
        utlPoolInit(&efcRPools_425->shards, 4, sizeof(efcRInitShard425Work_t),
                    (s32 (*)(void *))efcRInitShard_425, (s32 (*)(void *))efcRUpdateShard_425);
        utlPoolInit(&efcRPools_425->target, 1, ELEMENT_SIZE,
                    (s32 (*)(void *))efcRUpdateModelProcD, (s32 (*)(void *))efcSkillRProcD);
        efcRSys_425->playSe(NULL);
    }

    pools = efcRSlot_425->pool;
    efcRPools_425 = pools;
    frames = efcRTable_425;
    if (efcRSlot_425->frame == frames[0]) {
        utlPoolAlloc(&pools->model);
    }
    if (efcRSlot_425->frame == frames[1]) {
        utlPoolAlloc(&efcRPools_425->target);
    }
    frame = efcRSlot_425->frame;
    if (frame >= frames[0]) {
        if (frame < frames[2]) {
            if (!(frame & 7)) {
                utlPoolAlloc(&efcRPools_425->shards);
            }
        }
    }
    utlPoolUpdate(&efcRPools_425->model);
    utlPoolUpdate(&efcRPools_425->shards);
    utlPoolUpdate(&efcRPools_425->target);
    return utlPoolCount(&efcRPools_425->model) ||
           utlPoolCount(&efcRPools_425->shards) ||
           utlPoolCount(&efcRPools_425->target);
}

INCLUDE_ASM(efcRInitShard_425);
INCLUDE_ASM(efcREmitParticle_425);
INCLUDE_ASM(efcRUpdateShard_425);
