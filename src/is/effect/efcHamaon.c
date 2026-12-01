#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcHamaon.h"

INCLUDE_ASM(efcSkillHamaon);
INCLUDE_ASM(efcHamaonInitModel);

s32 efcHamaonUpdateModel(efcHamaonModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcHamaonInitTrail);
INCLUDE_ASM(efcHamaonUpdateTrail);
INCLUDE_ASM(efcHamaonHitMain);
INCLUDE_ASM(efcMudoInitModel);

s32 efcMudoUpdateModel(efcMudoModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcMudoInitTrail);
INCLUDE_ASM(efcMudoUpdateTrail);
INCLUDE_ASM(efcSkillMudo);
