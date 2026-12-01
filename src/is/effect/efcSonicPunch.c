#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcSonicPunch.h"

INCLUDE_ASM(efcSonicPunchInitModel);

s32 efcSonicPunchUpdateModel(efcSonicPunchModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSonicPunchInitHit);
INCLUDE_ASM(efcSkillSonicPunch);
INCLUDE_ASM(efcSonicPunchUpdateHit);
