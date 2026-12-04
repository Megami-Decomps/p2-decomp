#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "contact/comCmd.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSkill437.h"
#include "shop/shopSell.h"

INCLUDE_ASM(efcSkillR_437);
INCLUDE_ASM(efcRInitModel_437);

s32 efcRUpdateModel_437(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRUpdateModelProcG);
INCLUDE_ASM(efcRHitMainProcC);

s32 efcRHitMain_437(efcSys_t *sys)
{
    efcRHitPools437_t *pools;
    efcSlot_t *slot;
    s32 *frames;
    s32 frame;
    s32 start;
    enum { R437_ELEM_SIZE = 0x20 };

    efcRSysCopy_437 = sys;
    efcRSlotCopy_437 = sys->slotCur;
    efcRSys_437 = sys;
    efcRSlot_437 = sys->slotCur;
    if (efcRSlot_437->frame == 0) {
        sys->alloc(sizeof(*pools));
        pools = efcRSlot_437->pool;
        efcRHitPool_437 = pools;
        utlPoolInit(&pools->model, 1, R437_ELEM_SIZE,
                    (s32 (*)(void *))efcRInitModel_437, (s32 (*)(void *))efcRUpdateModel_437);
        utlPoolInit(&efcRHitPool_437->shard, 4, R437_ELEM_SIZE,
                    (s32 (*)(void *))efcRInitShard_437, (s32 (*)(void *))efcRUpdateShard_437);
        utlPoolInit(&efcRHitPool_437->hit, 1, R437_ELEM_SIZE,
                    (s32 (*)(void *))efcRUpdateModelProcG, (s32 (*)(void *))efcRHitMainProcC);
        efcRSys_437->playSe(NULL);
    }

    slot = efcRSlot_437;
    pools = slot->pool;
    efcRHitPool_437 = pools;
    frames = efcRHitTable_437;
    if (slot->frame == frames[0]) {
        utlPoolAlloc(&pools->model);
    }
    if (efcRSlot_437->frame == frames[1]) {
        utlPoolAlloc(&efcRHitPool_437->hit);
    }
    frame = efcRSlot_437->frame;
    start = frames[0];
    if (frame >= start) {
        if (frame < frames[2]) {
            if (!(frame & 7)) {
                utlPoolAlloc(&efcRHitPool_437->shard);
            }
        }
    }
    utlPoolUpdate(&efcRHitPool_437->model);
    utlPoolUpdate(&efcRHitPool_437->shard);
    utlPoolUpdate(&efcRHitPool_437->hit);
    return utlPoolCount(&efcRHitPool_437->model) ||
           utlPoolCount(&efcRHitPool_437->shard) ||
           utlPoolCount(&efcRHitPool_437->hit);
}

INCLUDE_ASM(efcRInitShard_437);
INCLUDE_ASM(efcREmitParticle_437);
INCLUDE_ASM(efcRUpdateShard_437);
INCLUDE_ASM(__divdi3);
