#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcFlameCutEX.h"

INCLUDE_ASM(efcFlameCutEXInitModel);

s32 efcFlameCutEXUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcFlameCutEXInitHit);
INCLUDE_ASM(efcSkillFlameCutEX);
INCLUDE_ASM(efcFlameCutEXUpdateHit);
