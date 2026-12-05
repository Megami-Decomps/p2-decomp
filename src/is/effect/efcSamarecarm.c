#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcDekaja.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSamarecarm.h"
#include "effect/efcSealsRaid.h"
#include "facility/fclVelvetRoom.h"
#include "shop/shopSell.h"
#include "title/ttlScreen.h"

INCLUDE_ASM(efcSamarecarmInitModel);

s32 efcSamarecarmUpdateModel(efcSamarecarmModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSamarecarmInitTarget);
INCLUDE_ASM(efcSamarecarmUpdateTarget);

s32 efcSkillSamarecarm(efcSys_t *sys)
{
    enum { ELEMENT_SIZE = 0x20 };
    efcRHitPools_t *pools;
    s32 *frames;
    s32 frame;

    efcSamarecarmSysB = sys;
    efcSamarecarmSlotCur = sys->slotCur;
    efcSamarecarmSys = sys;
    efcSamarecarmSlot = sys->slotCur;
    if (efcSamarecarmSlot->frame == 0) {
        sys->alloc(sizeof(*pools));
        pools = efcSamarecarmSlot->pool;
        efcSamarecarmPool = pools;
        utlPoolInit(&pools->model, 1, ELEMENT_SIZE,
                    (s32 (*)(void *))efcSamarecarmInitModel, (s32 (*)(void *))efcSamarecarmUpdateModel);
        utlPoolInit(&efcSamarecarmPool->shards, 4, sizeof(efcSamarecarmShard_t),
                    (s32 (*)(void *))efcSamarecarmInitShard, (s32 (*)(void *))efcSamarecarmUpdateShard);
        utlPoolInit(&efcSamarecarmPool->target, 1, ELEMENT_SIZE,
                    (s32 (*)(void *))efcSamarecarmInitTarget, (s32 (*)(void *))efcSamarecarmUpdateTarget);
        efcSamarecarmSys->playSe(NULL);
    }

    pools = efcSamarecarmSlot->pool;
    efcSamarecarmPool = pools;
    frames = efcSkillSamarecarmTable;
    if (efcSamarecarmSlot->frame == frames[0]) {
        utlPoolAlloc(&pools->model);
    }
    if (efcSamarecarmSlot->frame == frames[1]) {
        utlPoolAlloc(&efcSamarecarmPool->target);
    }
    frame = efcSamarecarmSlot->frame;
    if (frame >= frames[0]) {
        if (frame < frames[2]) {
            if (!(frame & 7)) {
                utlPoolAlloc(&efcSamarecarmPool->shards);
            }
        }
    }
    utlPoolUpdate(&efcSamarecarmPool->model);
    utlPoolUpdate(&efcSamarecarmPool->shards);
    utlPoolUpdate(&efcSamarecarmPool->target);
    return utlPoolCount(&efcSamarecarmPool->model) ||
           utlPoolCount(&efcSamarecarmPool->shards) ||
           utlPoolCount(&efcSamarecarmPool->target);
}

s32 efcSamarecarmInitShard(efcSamarecarmShard_t *a1)
{
    efcSlot_t *slot;
    s16 sprObj;
    s16 base;

    slot = efcSamarecarmSlot;
    a1->slot = slot;
    sprObj = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    a1->sprObj = sprObj;
    sprObjSetAnim(sprObj, 0, 0);
    a1->scale = 4096;
    a1->dy = -192;
    a1->dz = 16;
    a1->dx = 0;
    a1->posX = 0;
    base = a1->hdr.serial << 10;
    a1->posY = (base + sysRand() % 1024 - 512) & 0xFFF;
    a1->posZ = 0;
    return 0;
}

INCLUDE_ASM(efcSamarecarmEmitParticle);
INCLUDE_ASM(efcSamarecarmUpdateShard);
