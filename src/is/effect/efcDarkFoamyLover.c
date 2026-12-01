#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcDarkFoamyLover.h"

INCLUDE_ASM(efcSkillDarkFoamyLover);
INCLUDE_ASM(efcDarkFoamyLoverInitModel);

s32 efcDarkFoamyLoverUpdateModel(efcObj_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObjB);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcDarkFoamyLoverUpdateShard);
INCLUDE_ASM(efcDarkFoamyLoverHitMain);
INCLUDE_ASM(efcDarkFoamyLoverInitShard);
