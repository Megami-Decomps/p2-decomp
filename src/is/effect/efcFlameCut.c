#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcFlameCut.h"
#include "facility/fclVelvetRoom.h"
#include "shop/shopSell.h"

INCLUDE_ASM(efcFlameCutInitModel);

s32 efcFlameCutUpdateModel(efcFlameCutModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

s32 efcFlameCutInitHit(efcObj_t *a1)
{
    efcSlot_t *slot;
    s16 sprObj;

    slot = efcFlameCutSlot;
    a1->slot = slot;
    ((void (*)(s32, s32))efcFlameCutSys->checkRunningNopCB)(slot->group, slot->index);
    sprObj = sprObjCreate(&a1->slot->x, &a1->slot->attr, a1->slot->anim, a1->slot->animData);
    a1->index = sprObj;
    sprObjSetAnim(sprObj, 0, 0);
    a1->sprObjB = 4096;
    return 0;
}

INCLUDE_ASM(efcSkillFlameCut);
INCLUDE_ASM(efcFlameCutUpdateHit);
