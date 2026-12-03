#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcSealsRaid.h"
#include "facility/fclPersona.h"
#include "facility/fclVelvetRoom.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"

INCLUDE_ASM(efcSkillSealsRaid);
INCLUDE_ASM(efcSealsRaidInitShard);
INCLUDE_ASM(efcSealsRaidUpdateShard);
INCLUDE_ASM(efcSealsRaidInitHit);
INCLUDE_ASM(efcSealsRaidInitSprite);

s32 efcSealsRaidUpdateSprite(void *elem)
{
    efcSealsRaidSprite_t *a1 = elem;
    s16 idx;
    sprObj_t *obj;
    efcSlot_t *slot;

    idx = a1->sprObj;
    obj = &fldCharaSprPool->obj[idx];
    if (!obj->sprObjCreateState || obj->sprObjCreateState == 3) {
        sprObjFree(idx);
        return -1;
    }
    obj->scale = a1->scale;
    slot = a1->slot;
    efcSealsRaidSys->checkRunningNopB(obj, &(efcSealsRaidSys->rec[slot->group] + slot->index)->efcRec44S24, NULL);
    return 0;
}

s32 efcSealsRaidHitMain(efcSys_t *sys)
{
    efcRec44_t *records, *target;
    efcSlot_t *slot;

    efcSealsRaidSysCopy = sys;
    efcSealsRaidSlotCopy = sys->slotCur;
    efcSealsRaidSys = sys;
    efcSealsRaidSlot = sys->slotCur;
    if (efcSealsRaidSlot->frame == 0) {
        sys->alloc(sizeof(efcSealsRaidHitPools_t));
        efcSealsRaidPool = efcSealsRaidSlot->pool;
        utlPoolInit(&efcSealsRaidPool->shard, 8, EFC_SEALS_RAID_ELEM_SIZE, efcSealsRaidInitShard, efcSealsRaidUpdateShard);
        utlPoolInit(&efcSealsRaidPool->hit, 1, EFC_SEALS_RAID_ELEM_SIZE, efcSealsRaidInitHit, efcSealsRaidUpdateHit);
        utlPoolInit(&efcSealsRaidPool->sprite, 1, EFC_SEALS_RAID_ELEM_SIZE, efcSealsRaidInitSprite, efcSealsRaidUpdateSprite);
        efcSealsRaidSys->playSe(NULL);
        slot = efcSealsRaidSlot;
        records = efcSealsRaidSys->rec[0];
        target = efcSealsRaidSys->rec[slot->group] + slot->index;
        efcSealsRaidPool->deltaX = target->obj - records->obj;
        efcSealsRaidPool->deltaY = target->countB - records->countB;
        efcSealsRaidPool->deltaZ = target->serialB - records->serialB;
    }
    efcSealsRaidPool = efcSealsRaidSlot->pool;
    if (efcSealsRaidSlot->frame < 8)
        utlPoolAlloc(&efcSealsRaidPool->shard);
    if (efcSealsRaidSlot->frame == 20)
        utlPoolAlloc(&efcSealsRaidPool->hit);
    if (efcSealsRaidSlot->frame == 16)
        utlPoolAlloc(&efcSealsRaidPool->sprite);
    utlPoolUpdate(&efcSealsRaidPool->shard);
    utlPoolUpdate(&efcSealsRaidPool->hit);
    utlPoolUpdate(&efcSealsRaidPool->sprite);
    return utlPoolCount(&efcSealsRaidPool->shard) || utlPoolCount(&efcSealsRaidPool->hit) || utlPoolCount(&efcSealsRaidPool->sprite);
}

INCLUDE_ASM(efcSealsRaidUpdateHit);
INCLUDE_ASM(efcToweringInfernoInitSprite);
INCLUDE_ASM(efcToweringInfernoUpdateSprite);
INCLUDE_ASM(efcToweringInfernoInitHit);
INCLUDE_ASM(efcSkillToweringInferno);
INCLUDE_ASM(efcToweringInfernoUpdateHit);
