#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcFieryFury.h"

INCLUDE_ASM(efcSkillFieryFury);
INCLUDE_ASM(efcFieryFuryInitModel);

s32 efcFieryFuryUpdateModel(efcObj_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcFieryFuryInitHit);
INCLUDE_ASM(efcFieryFuryHitMain);
INCLUDE_ASM(efcFieryFuryUpdateHit);
