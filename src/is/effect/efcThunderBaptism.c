#include "common.h"
#include "battle/btlCamera.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/frmForm.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcGry.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcThunderBaptism.h"
#include "menu/menuCommon.h"

INCLUDE_ASM(efcSkillThunderBaptism);
INCLUDE_ASM(efcThunderBaptismInitHit);
INCLUDE_ASM(efcThunderBaptismInitLight);
INCLUDE_ASM(efcThunderBaptismUpdateLight);
INCLUDE_ASM(efcThunderBaptismHitMain);
INCLUDE_ASM(efcThunderBaptismUpdateHit);
INCLUDE_ASM(efcAsteroidBombInitModel);

s32 efcAsteroidBombUpdateModel(efcAsteroidBombModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcAsteroidBombInitHit);
INCLUDE_ASM(efcAsteroidBombInitShard);
INCLUDE_ASM(efcAsteroidBombUpdateShard);

s32 efcSkillAsteroidBomb(efcSys_t *sys)
{
    enum { ELEM_SIZE = 32, SHARD_COUNT = 8 };
    efcAsteroidBombPools_t *pools;
    efcSlot_t *slot;

    efcAsteroidBombSys = sys;
    efcAsteroidBombSlotCur = sys->slotCur;
    efcAsteroidBombHitSys = sys;
    efcAsteroidBombSlot = sys->slotCur;
    if (efcAsteroidBombSlot->frame == 0) {
        sys->alloc(sizeof(*pools));
        pools = efcAsteroidBombSlot->pool;
        efcAsteroidBombPool = pools;
        utlPoolInit(&pools->model, 1, ELEM_SIZE,
                    (s32 (*)(void *))efcAsteroidBombInitModel, (s32 (*)(void *))efcAsteroidBombUpdateModel);
        utlPoolAlloc(&efcAsteroidBombPool->model);
        utlPoolInit(&efcAsteroidBombPool->hit, 1, ELEM_SIZE,
                    (s32 (*)(void *))efcAsteroidBombInitHit, (s32 (*)(void *))efcAsteroidBombUpdateHit);
        utlPoolAlloc(&efcAsteroidBombPool->hit);
        utlPoolInit(&efcAsteroidBombPool->shards, SHARD_COUNT, ELEM_SIZE,
                    (s32 (*)(void *))efcAsteroidBombInitShard, (s32 (*)(void *))efcAsteroidBombUpdateShard);
        efcAsteroidBombHitSys->playSe(NULL);
    }
    slot = efcAsteroidBombSlot;
    efcAsteroidBombPool = slot->pool;
    if (slot->frame == 1) {
        s32 i = 0;
        do {
            ++i;
            utlPoolAlloc(&efcAsteroidBombPool->shards);
        } while (i != SHARD_COUNT);
        btlCameraSetShake(0, 2, 0x80, 0x20, 0, 0);
    }
    utlPoolUpdate(&efcAsteroidBombPool->model);
    utlPoolUpdate(&efcAsteroidBombPool->hit);
    utlPoolUpdate(&efcAsteroidBombPool->shards);
    return utlPoolCount(&efcAsteroidBombPool->model) ||
           utlPoolCount(&efcAsteroidBombPool->hit) ||
           utlPoolCount(&efcAsteroidBombPool->shards);
}

INCLUDE_ASM(efcAsteroidBombUpdateHit);
