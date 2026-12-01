#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcFoamyLover.h"

INCLUDE_ASM(efcSkillFoamyLover);
INCLUDE_ASM(efcFoamyLoverInitModel);

s32 efcFoamyLoverUpdateModel(efcFoamyLoverModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcFoamyLoverUpdateShard);
INCLUDE_ASM(efcFoamyLoverHitMain);
INCLUDE_ASM(efcFoamyLoverInitShard);
