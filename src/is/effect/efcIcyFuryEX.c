#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcIcyFuryEX.h"

INCLUDE_ASM(efcSkillIcyFuryEX);
INCLUDE_ASM(efcIcyFuryEXInitModel);

s32 efcIcyFuryEXUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcIcyFuryEXInitHit);
INCLUDE_ASM(efcIcyFuryEXHitMain);
INCLUDE_ASM(efcIcyFuryEXUpdateHit);
