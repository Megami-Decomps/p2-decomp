#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcMudoon.h"

INCLUDE_ASM(efcSkillMudoon);
INCLUDE_ASM(efcMudoonInitModel);

s32 efcMudoonUpdateModel(efcMudoonModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcMudoonInitTrail);
INCLUDE_ASM(efcMudoonUpdateTrail);
INCLUDE_ASM(efcMudoonHitMain);
