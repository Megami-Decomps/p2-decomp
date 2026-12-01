#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcPoisonClawEX.h"

INCLUDE_ASM(efcPoisonClawEXInitModel);

s32 efcPoisonClawEXUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcPoisonClawEXInitHit);
INCLUDE_ASM(efcSkillPoisonClawEX);
INCLUDE_ASM(efcPoisonClawEXUpdateHit);
