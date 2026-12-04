#include "common.h"
#include "battle/btlCamera.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "facility/fclPersona.h"
#include "shop/shopSell.h"

INCLUDE_ASM(efcSkillExtremeMelody);
INCLUDE_ASM(efcExtremeMelodyInitSprite);
INCLUDE_ASM(efcExtremeMelodyUpdateSprite);

s32 efcAtomicDestructionInitSprite(efcDestructionSprite_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcAtomicDestructionSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcAtomicDestructionUpdateSprite);
INCLUDE_ASM(efcAtomicDestructionInitShard);
INCLUDE_ASM(efcAtomicDestructionUpdateShard);
INCLUDE_ASM(efcAtomicDestructionInitTarget);
INCLUDE_ASM(efcAtomicDestructionUpdateTarget);

s32 efcSkillAtomicDestruction(efcSys_t *sys)
{
    efcAtomicDestructionPools_t *pools;
    efcSlot_t *slot;
    s32 frame;
    s32 *frames;

    efcAtomicDestructionSysCopy = sys;
    efcAtomicDestructionSlotCopy = sys->slotCur;
    efcAtomicDestructionSys = sys;
    efcAtomicDestructionSlot = sys->slotCur;
    if (efcAtomicDestructionSlot->frame == 0) {
        u32 position[3];
        efcRec44_t *source;
        s16 *offset = efcAtomicDestructionOffset;

        sys->alloc(sizeof(*pools));
        pools = efcAtomicDestructionSlot->pool;
        efcAtomicDestructionPools = pools;
        utlPoolInit(&pools->sprite, 1, 24, (s32 (*)(void *))efcAtomicDestructionInitSprite,
                    (s32 (*)(void *))efcAtomicDestructionUpdateSprite);
        utlPoolAlloc(&efcAtomicDestructionPools->sprite);
        utlPoolInit(&efcAtomicDestructionPools->shards, 16, sizeof(efcDestructionShard_t),
                    (s32 (*)(void *))efcAtomicDestructionInitShard,
                    (s32 (*)(void *))efcAtomicDestructionUpdateShard);
        utlPoolInit(&efcAtomicDestructionPools->target, 1, 24,
                    (s32 (*)(void *))efcAtomicDestructionInitTarget,
                    (s32 (*)(void *))efcAtomicDestructionUpdateTarget);
        efcAtomicDestructionSys->playSe(NULL);
        source = &efcAtomicDestructionSys->recEnd[2];
        position[0] = source->obj + offset[0];
        position[1] = source->countB + offset[1];
        position[2] = source->serialB + offset[2];
        btlCameraMoveTo(position, 512);
    }

    frames = efcAtomicDestructionFrames;
    slot = efcAtomicDestructionSlot;
    frame = slot->frame;
    pools = slot->pool;
    efcAtomicDestructionPools = pools;
    if (frame >= frames[1] && frame < frames[2]) {
        if ((frame ^ 1) & 1) {
            utlPoolAlloc(&pools->shards);
        }
    }
    if (efcAtomicDestructionSlot->frame == frames[1]) {
        utlPoolAlloc(&efcAtomicDestructionPools->target);
    }
    utlPoolUpdate(&efcAtomicDestructionPools->sprite);
    utlPoolUpdate(&efcAtomicDestructionPools->shards);
    utlPoolUpdate(&efcAtomicDestructionPools->target);
    return utlPoolCount(&efcAtomicDestructionPools->sprite) ||
           utlPoolCount(&efcAtomicDestructionPools->shards) ||
           utlPoolCount(&efcAtomicDestructionPools->target);
}
