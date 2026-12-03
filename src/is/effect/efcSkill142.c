#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcSkill142.h"
#include "facility/fclVelvetRoom.h"
#include "shop/shopSell.h"

INCLUDE_ASM(efcSkillR_142);
INCLUDE_ASM(efcRInitModel_142);

s32 efcRUpdateModel_142(void *elem)
{
    efcRUpdateModel142Work_t *a1 = elem;
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRUpdateShard_142);
INCLUDE_ASM(efcRInitHitShard_142);
INCLUDE_ASM(efcRUpdateHitShard_142);

s32 efcRHitMain_142(efcSys_t *sys)
{
    efcSlot_t *slot;
    efcRHitPools142_t *pools;
    s32 frame;

    slot = sys->slotCur;
    efcRSysCopy_142 = sys;
    efcRSlotCopy_142 = slot;
    efcRSys_142 = sys;
    efcRSlot_142 = slot;
    if (slot->frame == 0) {
        sys->alloc(sizeof(efcRHitPools142_t));
        pools = efcRSlot_142->pool;
        efcRHitPool_142 = pools;
        utlPoolInit(&pools->model, 1, sizeof(efcObj_t), efcRInitModel_142, efcRUpdateModel_142);
        utlPoolAlloc(&efcRHitPool_142->model);
        utlPoolInit(&efcRHitPool_142->shard, 8, sizeof(efcRInitShard142Work_t), efcRInitShard_142, efcRUpdateShard_142);
        utlPoolInit(&efcRHitPool_142->hit, 8, sizeof(efcRInitHitShard142Work_t), efcRInitHitShard_142, efcRUpdateHitShard_142);
        efcRSys_142->playSe(NULL);
    }
    frame = efcRSlot_142->frame;
    pools = efcRSlot_142->pool;
    efcRHitPool_142 = pools;
    if (frame >= efcRHitTable_142[1] && frame < efcRHitTable_142[2]) {
        utlPoolAlloc(&pools->shard);
    }
    frame = efcRSlot_142->frame;
    if (frame >= efcRHitTable_142[3] && frame < efcRHitTable_142[4]) {
        utlPoolAlloc(&efcRHitPool_142->hit);
    }
    utlPoolUpdate(&efcRHitPool_142->model);
    utlPoolUpdate(&efcRHitPool_142->shard);
    utlPoolUpdate(&efcRHitPool_142->hit);
    return efcRSlot_142->frame < efcRHitTable_142[4] ||
           utlPoolCount(&efcRHitPool_142->model) != 0 ||
           utlPoolCount(&efcRHitPool_142->shard) != 0 ||
           utlPoolCount(&efcRHitPool_142->hit) != 0;
}

INCLUDE_ASM(efcRInitShard_142);
