#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcIceBladeEX.h"

INCLUDE_ASM(efcIceBladeEXInitModel);

s32 efcIceBladeEXUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcIceBladeEXInitHit);
INCLUDE_ASM(efcSkillIceBladeEX);
INCLUDE_ASM(efcIceBladeEXUpdateHit);
