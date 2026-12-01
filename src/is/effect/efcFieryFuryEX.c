#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcFieryFuryEX.h"

INCLUDE_ASM(efcSkillFieryFuryEX);
INCLUDE_ASM(efcFieryFuryEXInitModel);

s32 efcFieryFuryEXUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcFieryFuryEXInitHit);
INCLUDE_ASM(efcFieryFuryEXHitMain);
INCLUDE_ASM(efcFieryFuryEXUpdateHit);
