#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcMephistopheles.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSkill142.h"
#include "effect/efcSummonSpirits.h"
#include "facility/fclVelvetRoom.h"

INCLUDE_ASM(efcSkillMephistopheles);
INCLUDE_ASM(efcMephistophelesInitModel);

s32 efcMephistophelesUpdateModel(efcMephistophelesModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcMephistophelesInitSprite);
INCLUDE_ASM(efcMephistophelesUpdateSprite);
INCLUDE_ASM(efcMephistophelesInitShard);
INCLUDE_ASM(efcMephistophelesUpdateShard);

s32 efcMephistophelesHitMain(efcSys_t *sys)
{
    efcMephistophelesPools_t *pools;
    s32 *frames;
    s32 frame;
    s32 spriteFrame;

    efcMephistophelesSysCopy = sys;
    efcMephistophelesSlotCopy = sys->slotCur;
    efcMephistophelesSys = sys;
    efcMephistophelesSlot = sys->slotCur;
    if (efcMephistophelesSlot->frame == 0) {
        sys->alloc(sizeof(*pools));
        pools = efcMephistophelesSlot->pool;
        efcMephistophelesHitPool = pools;
        utlPoolInit(&pools->model, 1, sizeof(efcObj_t),
                    (s32 (*)(void *))efcMephistophelesInitModel, (s32 (*)(void *))efcMephistophelesUpdateModel);
        utlPoolInit(&efcMephistophelesHitPool->sprite, 1, sizeof(efcMephistophelesSprite_t),
                    (s32 (*)(void *))efcMephistophelesInitSprite, (s32 (*)(void *))efcMephistophelesUpdateSprite);
        utlPoolAlloc(&efcMephistophelesHitPool->sprite);
        utlPoolInit(&efcMephistophelesHitPool->shard, 6, sizeof(efcMephistophelesShard_t),
                    (s32 (*)(void *))efcMephistophelesInitShard, (s32 (*)(void *))efcMephistophelesUpdateShard);
        efcMephistophelesSys->playSe(NULL);
    }

    pools = efcMephistophelesSlot->pool;
    efcMephistophelesHitPool = pools;
    frames = efcMephistophelesHitTable;
    if (efcMephistophelesSlot->frame == frames[0]) {
        utlPoolAlloc(&pools->model);
    }
    if (efcMephistophelesSlot->frame == frames[1]) {
        utlPoolAlloc(&efcMephistophelesHitPool->sprite);
    }
    frame = efcMephistophelesSlot->frame;
    spriteFrame = frames[1];
    if (frame >= spriteFrame) {
        if (frame < frames[2]) {
            if (!((frame - spriteFrame) & 3)) {
                utlPoolAlloc(&efcMephistophelesHitPool->shard);
            }
        }
    }
    utlPoolUpdate(&efcMephistophelesHitPool->model);
    utlPoolUpdate(&efcMephistophelesHitPool->sprite);
    utlPoolUpdate(&efcMephistophelesHitPool->shard);
    return utlPoolCount(&efcMephistophelesHitPool->model) ||
           utlPoolCount(&efcMephistophelesHitPool->sprite) ||
           utlPoolCount(&efcMephistophelesHitPool->shard);
}
