#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcBraveDance.h"

INCLUDE_ASM(efcSkillBraveDance);
INCLUDE_ASM(efcBraveDanceInitModel);

s32 efcBraveDanceUpdateModel(efcBraveDanceModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcBraveDanceHitMain);
