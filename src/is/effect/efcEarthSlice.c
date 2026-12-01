#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcEarthSlice.h"

INCLUDE_ASM(efcEarthSliceInitModel);

s32 efcEarthSliceUpdateModel(efcEarthSliceModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcEarthSliceInitHit);
INCLUDE_ASM(efcSkillEarthSlice);
INCLUDE_ASM(efcEarthSliceUpdateHit);
