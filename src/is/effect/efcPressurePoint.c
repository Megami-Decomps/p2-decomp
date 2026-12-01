#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcPressurePoint.h"

INCLUDE_ASM(efcPressurePointInitModel);

s32 efcPressurePointUpdateModel(efcPressurePointModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcPressurePointInitHit);
INCLUDE_ASM(efcSkillPressurePoint);
INCLUDE_ASM(efcPressurePointUpdateHit);
