#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcWindyFuryEX.h"

INCLUDE_ASM(efcSkillWindyFuryEX);
INCLUDE_ASM(efcWindyFuryEXInitModel);

s32 efcWindyFuryEXUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcWindyFuryEXInitHit);
INCLUDE_ASM(efcWindyFuryEXHitMain);
INCLUDE_ASM(efcWindyFuryEXUpdateHit);
