#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/frmForm.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcGodHand.h"
#include "effect/efcGry.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "menu/menuCommon.h"

INCLUDE_ASM(efcSkillGodHand);
INCLUDE_ASM(efcGodHandInitModel);

s32 efcGodHandUpdateModel(efcGodHandModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcGodHandInitShard);
INCLUDE_ASM(efcGodHandUpdateShard);

s32 efcGodHandInitHit(efcGodHandHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcGodHandSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 1, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcGodHandUpdateHit);
INCLUDE_ASM(efcGodHandInitHit2);
INCLUDE_ASM(efcGodHandUpdateHit2);

s32 efcGodHandHitMain(efcSys_t *sys)
{
    enum { ELEMENT_SIZE = 24, SHARD_COUNT = 8 };
    efcGodHandPools_t *pools;

    efcGodHandSysCopy = sys;
    efcGodHandSlotCopy = sys->slotCur;
    efcGodHandSys = sys;
    efcGodHandSlot = sys->slotCur;
    if (efcGodHandSlot->frame == 0) {
        sys->alloc(sizeof(*pools));
        pools = efcGodHandSlot->pool;
        efcGodHandHitPool = pools;
        utlPoolInit(&pools->model.pool, 1, ELEMENT_SIZE,
                    (s32 (*)(void *))efcGodHandInitModel, (s32 (*)(void *))efcGodHandUpdateModel);
        utlPoolAlloc(&efcGodHandHitPool->model.pool);
        utlPoolInit(&efcGodHandHitPool->shards, SHARD_COUNT, ELEMENT_SIZE,
                    (s32 (*)(void *))efcGodHandInitShard, (s32 (*)(void *))efcGodHandUpdateShard);
        utlPoolInit(&efcGodHandHitPool->hit.pool, 1, ELEMENT_SIZE,
                    (s32 (*)(void *))efcGodHandInitHit, (s32 (*)(void *))efcGodHandUpdateHit);
        utlPoolAlloc(&efcGodHandHitPool->hit.pool);
        utlPoolInit(&efcGodHandHitPool->hit2.pool, 1, ELEMENT_SIZE,
                    (s32 (*)(void *))efcGodHandInitHit2, (s32 (*)(void *))efcGodHandUpdateHit2);
        utlPoolAlloc(&efcGodHandHitPool->hit2.pool);
        efcGodHandSys->playSe(NULL);
    }
    efcGodHandHitPool = efcGodHandSlot->pool;
    if (efcGodHandSlot->frame == 1) {
        s32 remaining = SHARD_COUNT;
        do {
            --remaining;
            utlPoolAlloc(&efcGodHandHitPool->shards);
        } while (remaining != 0);
    }
    utlPoolUpdate(&efcGodHandHitPool->model.pool);
    utlPoolUpdate(&efcGodHandHitPool->shards);
    utlPoolUpdate(&efcGodHandHitPool->hit.pool);
    utlPoolUpdate(&efcGodHandHitPool->hit2.pool);
    return utlPoolCount(&efcGodHandHitPool->model.pool) ||
           utlPoolCount(&efcGodHandHitPool->shards) ||
           utlPoolCount(&efcGodHandHitPool->hit.pool) ||
           utlPoolCount(&efcGodHandHitPool->hit2.pool);
}
