#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcIcyFury.h"

INCLUDE_ASM(efcSkillIcyFury);
INCLUDE_ASM(efcIcyFuryInitModel);

s32 efcIcyFuryUpdateModel(efcObj_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcIcyFuryInitHit);
INCLUDE_ASM(efcIcyFuryHitMain);
INCLUDE_ASM(efcIcyFuryUpdateHit);
