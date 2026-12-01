#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcHolyLight.h"

INCLUDE_ASM(efcHolyLightRotateVec);
INCLUDE_ASM(efcHolyLightInitModel);

s32 efcHolyLightUpdateModel(efcHolyLightModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcHolyLightInitHit);
INCLUDE_ASM(efcHolyLightInitShard);
INCLUDE_ASM(efcHolyLightUpdateShard);
INCLUDE_ASM(efcSkillHolyLight);
INCLUDE_ASM(efcHolyLightUpdateHit);
