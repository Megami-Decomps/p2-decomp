#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcMahama.h"

INCLUDE_ASM(efcSkillMahama);
INCLUDE_ASM(efcMahamaInitModel);

s32 efcMahamaUpdateModel(efcMahamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcMahamaInitTrail);
INCLUDE_ASM(efcMahamaUpdateTrail);
INCLUDE_ASM(efcMahamaHitMain);
