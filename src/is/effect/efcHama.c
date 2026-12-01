#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcHama.h"

INCLUDE_ASM(efcSkillSonicWave);
INCLUDE_ASM(efcHamaInitModel);

s32 efcHamaUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcHamaInitTrail);
INCLUDE_ASM(efcHamaUpdateTrail);
INCLUDE_ASM(efcSkillHama);
