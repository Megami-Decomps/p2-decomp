#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcBladeOfFury.h"

INCLUDE_ASM(efcSkillBladeOfFury);
INCLUDE_ASM(efcBladeOfFuryInitModel);

s32 efcBladeOfFuryUpdateModel(efcBladeOfFuryModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcBladeOfFuryInitHit);
INCLUDE_ASM(efcBladeOfFuryHitMain);
INCLUDE_ASM(efcBladeOfFuryUpdateHit);
