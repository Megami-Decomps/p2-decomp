#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "contact/comCmd.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSummonSpirits.h"
#include "effect/efcSuristi.h"
#include "facility/fclVelvetRoom.h"
#include "shop/shopSell.h"

INCLUDE_ASM(efcSkillSuristi);
INCLUDE_ASM(efcSuristiInitModel);

s32 efcSuristiUpdateModel(efcSuristiModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSuristiUpdateModelProc);
INCLUDE_ASM(efcSuristiHitMainProc);

s32 efcSuristiHitMain(efcSys_t *sys)
{
    efcSuristiHitPools_t *pools;
    efcSlot_t *slot;
    s32 *frames;
    s32 frame;
    s32 start;
    enum { SURISTI_ELEM_SIZE = 0x20 };

    efcSuristiSysCopy = sys;
    efcSuristiSlotCopy = sys->slotCur;
    efcSuristiSys = sys;
    efcSuristiSlot = sys->slotCur;
    if (efcSuristiSlot->frame == 0) {
        sys->alloc(sizeof(*pools));
        pools = efcSuristiSlot->pool;
        efcSuristiHitPool = pools;
        utlPoolInit(&pools->model, 1, SURISTI_ELEM_SIZE,
                    (s32 (*)(void *))efcSuristiInitModel, (s32 (*)(void *))efcSuristiUpdateModel);
        utlPoolInit(&efcSuristiHitPool->shard, 4, SURISTI_ELEM_SIZE,
                    (s32 (*)(void *))efcSuristiInitShard, (s32 (*)(void *))efcSuristiUpdateShard);
        utlPoolInit(&efcSuristiHitPool->hit, 1, SURISTI_ELEM_SIZE,
                    (s32 (*)(void *))efcSuristiUpdateModelProc, (s32 (*)(void *))efcSuristiHitMainProc);
        efcSuristiSys->playSe(NULL);
    }

    slot = efcSuristiSlot;
    pools = slot->pool;
    efcSuristiHitPool = pools;
    frames = efcSuristiHitTable;
    if (slot->frame == frames[0]) {
        utlPoolAlloc(&pools->model);
    }
    if (efcSuristiSlot->frame == frames[1]) {
        utlPoolAlloc(&efcSuristiHitPool->hit);
    }
    frame = efcSuristiSlot->frame;
    start = frames[0];
    if (frame >= start) {
        if (frame < frames[2]) {
            if (!(frame & 7)) {
                utlPoolAlloc(&efcSuristiHitPool->shard);
            }
        }
    }
    utlPoolUpdate(&efcSuristiHitPool->model);
    utlPoolUpdate(&efcSuristiHitPool->shard);
    utlPoolUpdate(&efcSuristiHitPool->hit);
    return utlPoolCount(&efcSuristiHitPool->model) ||
           utlPoolCount(&efcSuristiHitPool->shard) ||
           utlPoolCount(&efcSuristiHitPool->hit);
}

INCLUDE_ASM(efcSuristiInitShard);
INCLUDE_ASM(efcSuristiEmitParticle);
INCLUDE_ASM(efcSuristiUpdateShard);
INCLUDE_ASM(efcBalzacaiaInitSprite);
INCLUDE_ASM(efcBalzacaiaUpdateSprite);
INCLUDE_ASM(efcSkillBalzacaia);
