#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcHeavenlyDance.h"

INCLUDE_ASM(efcSkillHeavenlyDance);

#ifdef NON_MATCHING
/* 1 of 27 words differ: x/attr closed; 3 off, only the two protos (s16 sprObjCreate, s32 sprObjSetAnim), proto_fixes; offsets stored X,Y,Z in source */
s32 efcHeavenlyDanceInitHit(efcHeavenlyDanceHit_t *a1)
{
    efcSlot_t *slot;
    s32 sprObj;

    slot = efcHeavenlyDanceSlot;
    a1->slot = slot;
    sprObj = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    a1->sprObj = sprObj;
    sprObjSetAnim(sprObj, 0, 0);
    a1->scale = 4096;
    a1->offsetX = 0;
    a1->offsetY = 0;
    a1->offsetZ = 0;
    return 0;
}
#else
INCLUDE_ASM(efcHeavenlyDanceInitHit);
#endif

INCLUDE_ASM(efcHeavenlyDanceHitMain);
INCLUDE_ASM(efcHeavenlyDanceUpdateHit);
