#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcSkill142.h"
#include "facility/fclVelvetRoom.h"
#include "shop/shopSell.h"

s32 efcSkillR_142(efcSys_t *sys)
{
    efcSlot_t *slot;
    u32 *pool;

    efcRSysCopy_142 = sys;
    efcRSlotCopy_142 = sys->slotCur;
    efcRSys_142 = sys;
    efcRSlot_142 = sys->slotCur;
    if (efcRSlot_142->frame == 0) {
        sys->alloc(sizeof(*pool));
        pool = efcRSlot_142->pool;
        *pool = 1;
        efcRBuf_142 = pool;
    }
    slot = efcRSlot_142;
    pool = slot->pool;
    efcRBuf_142 = pool;
    if (*pool != 0) {
        s16 frame = slot->frame;
        s32 index = frame / 2;
        s32 displacement = index * sizeof(efcRec44_t);
        if ((frame ^ 1) & 1) {
            efcSys_t *current = efcRSys_142;
            s32 hit;
            efcRec44_t *first = current->rec[0];
            if (((efcRec44_t *)((u8 *)first + displacement))->unit != -1) {
                hit = current->initPoolsProcB(0, efcRHitMain_142);
                efcRSys_142->slotList[hit].group = 0;
                efcRSys_142->slotList[hit].index = index;
            }
            current = efcRSys_142;
            efcRec44_t *second = current->rec[2];
            if (((efcRec44_t *)((u8 *)second + displacement))->unit != -1) {
                hit = current->initPoolsProcB(0, efcRHitMain_142);
                efcRSys_142->slotList[hit].group = 2;
                efcRSys_142->slotList[hit].index = index;
            }
            *efcRBuf_142 = 0;
        }
    }
    return *efcRBuf_142;
}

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
