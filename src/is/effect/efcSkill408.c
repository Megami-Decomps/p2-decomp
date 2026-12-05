#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "contact/comCmd.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSkill408.h"
#include "shop/shopSell.h"

INCLUDE_ASM(efcR_408InitModel);

s32 efcR_408UpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRUpdateModelProcB);
INCLUDE_ASM(efcSkillRProcB);

s32 efcSkillR_408(efcSys_t *sys)
{
    efcRPools408_t *pools;
    efcSlot_t *slot;
    s32 *frames;
    s32 frame;
    s32 start;
    enum { R408_ELEM_SIZE = 0x20 };

    efcRSysCopy_408 = sys;
    efcRSlotCopy_408 = sys->slotCur;
    efcRSys_408 = sys;
    efcRSlot_408 = sys->slotCur;
    if (efcRSlot_408->frame == 0) {
        sys->alloc(sizeof(*pools));
        pools = efcRSlot_408->pool;
        efcRPools_408 = pools;
        utlPoolInit(&pools->model, 1, R408_ELEM_SIZE,
                    (s32 (*)(void *))efcR_408InitModel, (s32 (*)(void *))efcR_408UpdateModel);
        utlPoolInit(&efcRPools_408->shard, 4, R408_ELEM_SIZE,
                    (s32 (*)(void *))efcRInitShard_408, (s32 (*)(void *))efcRUpdateShard_408);
        utlPoolInit(&efcRPools_408->hit, 1, R408_ELEM_SIZE,
                    (s32 (*)(void *))efcRUpdateModelProcB, (s32 (*)(void *))efcSkillRProcB);
        efcRSys_408->playSe(NULL);
    }

    slot = efcRSlot_408;
    pools = slot->pool;
    efcRPools_408 = pools;
    frames = efcRTable_408;
    if (slot->frame == frames[0]) {
        utlPoolAlloc(&pools->model);
    }
    if (efcRSlot_408->frame == frames[1]) {
        utlPoolAlloc(&efcRPools_408->hit);
    }
    frame = efcRSlot_408->frame;
    start = frames[0];
    if (frame >= start) {
        if (frame < frames[2]) {
            if (!(frame & 7)) {
                utlPoolAlloc(&efcRPools_408->shard);
            }
        }
    }
    utlPoolUpdate(&efcRPools_408->model);
    utlPoolUpdate(&efcRPools_408->shard);
    utlPoolUpdate(&efcRPools_408->hit);
    return utlPoolCount(&efcRPools_408->model) ||
           utlPoolCount(&efcRPools_408->shard) ||
           utlPoolCount(&efcRPools_408->hit);
}

INCLUDE_ASM(efcRInitShard_408);
INCLUDE_ASM(efcREmitParticle_408);
INCLUDE_ASM(efcRUpdateShard_408);
INCLUDE_ASM(efcR_409InitModel);

s32 efcR_409UpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRUpdateFadeSet);
INCLUDE_ASM(efcR409UpdateFade);
INCLUDE_ASM(efcSkillR_409);
INCLUDE_ASM(efcRInitHit_409);
INCLUDE_ASM(efcRUpdateHit_409);
INCLUDE_ASM(efcRHitMain_409);
INCLUDE_ASM(efcItemMedicineDrawTarget);
INCLUDE_ASM(efcItemMedicineInitTarget);
INCLUDE_ASM(efcItemMedicine);
INCLUDE_ASM(efcItemMedicineUpdateTarget);
INCLUDE_ASM(efcItemFourDEraserDrawTarget);
INCLUDE_ASM(efcItemFourDEraserInitTarget);
INCLUDE_ASM(efcItemFourDEraser);
INCLUDE_ASM(efcItemFourDEraserUpdateTarget);
