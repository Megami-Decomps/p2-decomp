#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcPossession.h"

INCLUDE_ASM(efcPossessionDrawTarget);
INCLUDE_ASM(efcPossessionInitModel);

s32 efcPossessionUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

#ifdef NON_MATCHING
/* 18 of 29 words differ: x/attr closed; 18 off: seh (s16 sprObjCreate) shifts all, tail v0/v1 swap likely the s32 sprObjSetAnim proto (proto_fixes); slot member typed efcPossessionSpriteSlot_t* (header_gaps) */
s32 efcPossessionInitSprite(efcPossessionSprite_t *a1)
{
    efcSlot_t *slot;
    s32 sprObj;

    slot = efcPossessionSlot;
    a1->slot = slot;
    sprObj = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    a1->scale = sprObj;
    sprObjSetAnim(sprObj, 0, 0);
    a1->sprObj = 4096;
    efcPossessionSys->playSe(0);
    return 0;
}
#else
INCLUDE_ASM(efcPossessionInitSprite);
#endif

INCLUDE_ASM(efcPossessionInitCamera);
INCLUDE_ASM(efcPossessionUpdateCamera);
INCLUDE_ASM(efcPossessionInitFade);
INCLUDE_ASM(efcPossessionUpdateFade);
INCLUDE_ASM(efcSkillPossession);
INCLUDE_ASM(efcPossessionInitHit);
INCLUDE_ASM(efcPossessionUpdateHit);
INCLUDE_ASM(efcPossessionUpdateTarget);
INCLUDE_ASM(efcPossessionHitMain);
INCLUDE_ASM(efcPossessionInitTarget);
INCLUDE_ASM(efcPossessionUpdateSprite);
