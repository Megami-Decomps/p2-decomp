#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcSkill392.h"

INCLUDE_ASM(efcSkillR_392);
INCLUDE_ASM(efcRInitModel_392);

s32 efcRUpdateModel_392(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRHitMain_392);
