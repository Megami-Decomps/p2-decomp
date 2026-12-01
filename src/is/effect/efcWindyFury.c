#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcWindyFury.h"

INCLUDE_ASM(efcSkillWindyFury);
INCLUDE_ASM(efcWindyFuryInitModel);

s32 efcWindyFuryUpdateModel(efcObj_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcWindyFuryInitHit);
INCLUDE_ASM(efcWindyFuryHitMain);
INCLUDE_ASM(efcWindyFuryUpdateHit);
