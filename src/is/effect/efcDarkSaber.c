#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcDarkSaber.h"

INCLUDE_ASM(efcDarkSaberInitModel);

s32 efcDarkSaberUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcDarkSaberInitHit);
INCLUDE_ASM(efcSkillDarkSaber);
INCLUDE_ASM(efcDarkSaberUpdateHit);
