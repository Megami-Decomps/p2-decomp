#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "contact/comCmd.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSkill424.h"
#include "shop/shopSell.h"

INCLUDE_ASM(efcR_424InitModel);

s32 efcR_424UpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRUpdateModelProcC);
INCLUDE_ASM(efcSkillRProcC);

s32 efcSkillR_424(efcSys_t *sys)
{
    efcRPools424_t *pools;
    efcSlot_t *slot;
    s32 *frames;
    s32 frame;
    s32 start;
    enum { R424_ELEM_SIZE = 0x20 };

    efcRSysCopy_424 = sys;
    efcRSlotCopy_424 = sys->slotCur;
    efcRSys_424 = sys;
    efcRSlot_424 = sys->slotCur;
    if (efcRSlot_424->frame == 0) {
        sys->alloc(sizeof(*pools));
        pools = efcRSlot_424->pool;
        efcRPools_424 = pools;
        utlPoolInit(&pools->model, 1, R424_ELEM_SIZE,
                    (s32 (*)(void *))efcR_424InitModel, (s32 (*)(void *))efcR_424UpdateModel);
        utlPoolInit(&efcRPools_424->shard, 4, R424_ELEM_SIZE,
                    (s32 (*)(void *))efcRInitShard_424, (s32 (*)(void *))efcRUpdateShard_424);
        utlPoolInit(&efcRPools_424->hit, 1, R424_ELEM_SIZE,
                    (s32 (*)(void *))efcRUpdateModelProcC, (s32 (*)(void *))efcSkillRProcC);
        efcRSys_424->playSe(NULL);
    }

    slot = efcRSlot_424;
    pools = slot->pool;
    efcRPools_424 = pools;
    frames = efcRTable_424;
    if (slot->frame == frames[0]) {
        utlPoolAlloc(&pools->model);
    }
    if (efcRSlot_424->frame == frames[1]) {
        utlPoolAlloc(&efcRPools_424->hit);
    }
    frame = efcRSlot_424->frame;
    start = frames[0];
    if (frame >= start) {
        if (frame < frames[2]) {
            if (!(frame & 7)) {
                utlPoolAlloc(&efcRPools_424->shard);
            }
        }
    }
    utlPoolUpdate(&efcRPools_424->model);
    utlPoolUpdate(&efcRPools_424->shard);
    utlPoolUpdate(&efcRPools_424->hit);
    return utlPoolCount(&efcRPools_424->model) ||
           utlPoolCount(&efcRPools_424->shard) ||
           utlPoolCount(&efcRPools_424->hit);
}

INCLUDE_ASM(efcRInitShard_424);
INCLUDE_ASM(efcREmitParticle_424);
INCLUDE_ASM(efcRUpdateShard_424);
