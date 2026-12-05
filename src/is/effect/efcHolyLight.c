#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/frmForm.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcGry.h"
#include "effect/efcHolyLight.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "menu/menuCommon.h"

INCLUDE_ASM(efcHolyLightRotateVec);
INCLUDE_ASM(efcHolyLightInitModel);

s32 efcHolyLightUpdateModel(efcHolyLightModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcHolyLightInitHit);
INCLUDE_ASM(efcHolyLightInitShard);
INCLUDE_ASM(efcHolyLightUpdateShard);

s32 efcSkillHolyLight(efcSys_t *sys)
{
    efcHolyLightPools_t *pool;
    efcSlot_t *slot;
    s32 frame;

    slot = sys->slotCur;
    efcHolyLightSys = sys;
    efcHolyLightSlotCurB = slot;
    efcHolyLightHitSys = sys;
    efcHolyLightSlotCur = slot;
    if (slot->frame == 0) {
        sys->alloc(sizeof(*pool));
        pool = efcHolyLightSlotCur->pool;
        efcHolyLightPool = pool;
        utlPoolInit(&pool->model, 1, 24,
                    (s32 (*)(void *))efcHolyLightInitModel,
                    (s32 (*)(void *))efcHolyLightUpdateModel);
        utlPoolAlloc(&efcHolyLightPool->model);
        utlPoolInit(&efcHolyLightPool->hit, 1, sizeof(efcHolyLightInitHitWork_t),
                    (s32 (*)(void *))efcHolyLightInitHit,
                    (s32 (*)(void *))efcHolyLightUpdateHit);
        utlPoolInit(&efcHolyLightPool->shards, 8, sizeof(efcHolyLightInitShardWork_t),
                    (s32 (*)(void *))efcHolyLightInitShard,
                    (s32 (*)(void *))efcHolyLightUpdateShard);
        efcHolyLightHitSys->playSe(NULL);
    }
    slot = efcHolyLightSlotCur;
    pool = slot->pool;
    efcHolyLightPool = pool;
    if (efcHolyLightSlotCur->frame == 16) {
        utlPoolAlloc(&pool->hit);
    }
    frame = efcHolyLightSlotCur->frame;
    if (frame < 16) {
        if ((frame ^ 1) & 1) {
            utlPoolAlloc(&efcHolyLightPool->shards);
        }
    }
    utlPoolUpdate(&efcHolyLightPool->model);
    utlPoolUpdate(&efcHolyLightPool->hit);
    utlPoolUpdate(&efcHolyLightPool->shards);
    return utlPoolCount(&efcHolyLightPool->model) ||
           utlPoolCount(&efcHolyLightPool->hit) ||
           utlPoolCount(&efcHolyLightPool->shards);
}

INCLUDE_ASM(efcHolyLightUpdateHit);
