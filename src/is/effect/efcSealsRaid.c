#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcSealsRaid.h"
#include "section/bss_0001.h"

INCLUDE_ASM(efcSkillSealsRaid);
INCLUDE_ASM(efcSealsRaidInitShard);
INCLUDE_ASM(efcSealsRaidUpdateShard);
INCLUDE_ASM(efcSealsRaidInitHit);
INCLUDE_ASM(efcSealsRaidInitSprite);

s32 efcSealsRaidUpdateSprite(efcSealsRaidSprite_t *a1)
{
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
    efcSealsRaidSys->checkRunningNopB(obj, &(efcSealsRaidSys->rec + slot->group * 16 + slot->index)->efcRec44S24, NULL);
    return 0;
}

INCLUDE_ASM(efcSealsRaidHitMain);
INCLUDE_ASM(efcSealsRaidUpdateHit);
INCLUDE_ASM(efcToweringInfernoInitSprite);
INCLUDE_ASM(efcToweringInfernoUpdateSprite);
INCLUDE_ASM(efcToweringInfernoInitHit);
INCLUDE_ASM(efcSkillToweringInferno);
INCLUDE_ASM(efcToweringInfernoUpdateHit);
