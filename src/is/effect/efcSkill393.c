#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcSkill393.h"

INCLUDE_ASM(efcSkillR_393);
INCLUDE_ASM(efcRInitModel_393);

s32 efcRUpdateModel_393(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRHitMain_393);
