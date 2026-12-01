#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcEarthSliceEX.h"

INCLUDE_ASM(efcEarthSliceEXInitModel);

s32 efcEarthSliceEXUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcEarthSliceEXInitHit);
INCLUDE_ASM(efcSkillEarthSliceEX);
INCLUDE_ASM(efcEarthSliceEXUpdateHit);
