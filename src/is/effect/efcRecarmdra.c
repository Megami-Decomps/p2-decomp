#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "contact/comCmd.h"
#include "effect/efcDekaja.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "facility/fclVelvetRoom.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"

INCLUDE_ASM(efcRecarmdraDrawTarget);
INCLUDE_ASM(efcRecarmdraInitModel);

s32 efcRecarmdraUpdateModel(efcRecarmdraModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRecarmdraInitTarget);
INCLUDE_ASM(efcRecarmdraUpdateTarget);
INCLUDE_ASM(efcSkillRecarmdra);
INCLUDE_ASM(efcRecarmdraInitModel2);

s32 efcRecarmdraUpdateModel2(efcRecarmdraModel2_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRecarmdraUpdateModelProc);
INCLUDE_ASM(efcRecarmdraHitMainProc);

s32 efcRecarmdraHitMain(efcSys_t *sys)
{
    efcRecarmdraMainPools_t *pools;
    efcSlot_t *slot;
    s32 *frames;
    s32 frame;
    s32 start;
    enum { RECARM_DRA_ELEM_SIZE = 0x20 };

    efcRecarmdraMainSys = sys;
    efcRecarmdraSlotCur = sys->slotCur;
    efcRecarmdraSys = sys;
    efcRecarmdraSlot = sys->slotCur;
    if (efcRecarmdraSlot->frame == 0) {
        sys->alloc(sizeof(*pools));
        pools = efcRecarmdraSlot->pool;
        efcRecarmdraMainPool = pools;
        utlPoolInit(&pools->model, 1, RECARM_DRA_ELEM_SIZE,
                    (s32 (*)(void *))efcRecarmdraInitModel2, (s32 (*)(void *))efcRecarmdraUpdateModel2);
        utlPoolInit(&efcRecarmdraMainPool->shard, 4, RECARM_DRA_ELEM_SIZE,
                    (s32 (*)(void *))efcRecarmdraInitShard, (s32 (*)(void *))efcRecarmdraUpdateShard);
        utlPoolInit(&efcRecarmdraMainPool->hit, 1, RECARM_DRA_ELEM_SIZE,
                    (s32 (*)(void *))efcRecarmdraUpdateModelProc, (s32 (*)(void *))efcRecarmdraHitMainProc);
        efcRecarmdraSys->playSe(NULL);
    }

    slot = efcRecarmdraSlot;
    pools = slot->pool;
    efcRecarmdraMainPool = pools;
    frames = efcRecarmdraHitTable;
    if (slot->frame == frames[0]) {
        utlPoolAlloc(&pools->model);
    }
    if (efcRecarmdraSlot->frame == frames[1]) {
        utlPoolAlloc(&efcRecarmdraMainPool->hit);
    }
    frame = efcRecarmdraSlot->frame;
    start = frames[0];
    if (frame >= start) {
        if (frame < frames[2]) {
            if (!(frame & 7)) {
                utlPoolAlloc(&efcRecarmdraMainPool->shard);
            }
        }
    }
    utlPoolUpdate(&efcRecarmdraMainPool->model);
    utlPoolUpdate(&efcRecarmdraMainPool->shard);
    utlPoolUpdate(&efcRecarmdraMainPool->hit);
    return utlPoolCount(&efcRecarmdraMainPool->model) ||
           utlPoolCount(&efcRecarmdraMainPool->shard) ||
           utlPoolCount(&efcRecarmdraMainPool->hit);
}

INCLUDE_ASM(efcRecarmdraInitShard);
INCLUDE_ASM(efcRecarmdraEmitParticle);
INCLUDE_ASM(efcRecarmdraUpdateShard);
INCLUDE_ASM(efcTrafuriRotateVec);
INCLUDE_ASM(efcTrafuriInitSprite);
INCLUDE_ASM(efcTrafuriUpdateSprite);

s32 efcTrafuriUpdateShardSlow(efcTrafuriShardSlow_t *a1)
{
    s32 index;
    sprObj_t *obj;

    index = a1->sprObj;
    obj = &fldCharaSprPool->obj[index];
    if (obj->sprObjCreateState == 0 || obj->sprObjCreateState == 3) {
        sprObjFree(index);
        return -1;
    }
    efcTrafuriMoveSys->checkRunningNop(obj, &efcTrafuriPool->scaleB, &a1->buf);
    return 0;
}

INCLUDE_ASM(efcTrafuriInitShardFast);
INCLUDE_ASM(efcTrafuriUpdateShardFast);
INCLUDE_ASM(efcTrafuriInitMove);
INCLUDE_ASM(efcTrafuriUpdateMove);
INCLUDE_ASM(efcSkillTrafuri);
INCLUDE_ASM(efcTrafuriInitShardSlow);
