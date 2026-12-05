#include "common.h"
#include "battle/btlCamera.h"
#include "battle/btlOrder.h"
#include "effect/efcDarkDimension.h"

INCLUDE_ASM(efcDarkDimensionDrawSprite);
INCLUDE_ASM(efcDarkDimensionInitSprite);
INCLUDE_ASM(efcDarkDimensionUpdateSprite);
INCLUDE_ASM(efcDarkDimensionInitTarget);
INCLUDE_ASM(efcDarkDimensionUpdateTarget);

#ifdef NON_MATCHING
/* 42 aligned diffs: pool-pointer register allocation and reload scheduling */
s32 efcSkillDarkDimension(efcSys_t *sys)
{
    efcSlot_t *slot = sys->slotCur;
    efcDarkDimensionPools_t *pools;
    s32 end;
    s32 frame;

    efcDarkDimensionSysCopy = sys;
    efcDarkDimensionSlotCopy = slot;
    efcDarkDimensionSys = sys;
    efcDarkDimensionSlot = slot;
    if (__builtin_expect(slot->frame == 0, 0)) {
        goto setup;
    }
    slot = efcDarkDimensionSlot;
    end = efcDarkDimensionEndFrame;
    frame = slot->frame;
    pools = slot->pool;
    efcDarkDimensionPools = pools;
    if (frame == end) {
        goto allocTarget;
    }

update:
    utlPoolUpdate(&efcDarkDimensionPools->sprite);
    utlPoolUpdate(&efcDarkDimensionPools->target);
    return utlPoolCount(&efcDarkDimensionPools->sprite) || utlPoolCount(&efcDarkDimensionPools->target);

setup:
    {
        u32 position[3];
        efcRec44_t (*records)[16];
        efcRec44_t *record;
        s16 group, index;
        s32 offset;
        utlPool_t *targetPool;
        s32 x;
        s16 xOffset, yOffset, zOffset;

        sys->alloc(sizeof(*pools));
        pools = efcDarkDimensionSlot->pool;
        efcDarkDimensionPools = pools;
        utlPoolInit(&pools->sprite, 1, sizeof(efcArmageddonInitGlowWork_t),
                    (s32 (*)(void *))efcDarkDimensionInitSprite, (s32 (*)(void *))efcDarkDimensionUpdateSprite);
        utlPoolAlloc(&efcDarkDimensionPools->sprite);
        targetPool = &efcDarkDimensionPools->target;
        utlPoolInit(targetPool, 1, sizeof(efcDarkDimensionTarget_t),
                    (s32 (*)(void *))efcDarkDimensionInitTarget, (s32 (*)(void *))efcDarkDimensionUpdateTarget);
        efcDarkDimensionSys->playSe(NULL);
        slot = efcDarkDimensionSlot;
        group = slot->group;
        index = slot->index;
        records = efcDarkDimensionSys->rec;
        offset = (s32)(index * sizeof(**records) + group * sizeof(*records));
        record = (efcRec44_t *)(offset + (s32)records);
        x = record->obj;
        xOffset = efcSkillDarkDimensionTable[0];
        yOffset = efcSkillDarkDimensionTable[1];
        position[0] = x + xOffset;
        zOffset = efcSkillDarkDimensionTable[2];
        position[1] = record->countB + yOffset;
        position[2] = record->serialB + zOffset;
        btlCameraMoveTo(position, 512);
    }
    slot = efcDarkDimensionSlot;
    end = efcDarkDimensionEndFrame;
    pools = slot->pool;
    frame = slot->frame;
    efcDarkDimensionPools = pools;
    if (frame != end) {
        goto update;
    }
allocTarget:
    utlPoolAlloc(&pools->target);
    goto update;
}
#else
INCLUDE_ASM(efcSkillDarkDimension);
#endif
