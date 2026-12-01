#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcSummonSpirits.h"

INCLUDE_ASM(efcSkillSummonSpirits);
INCLUDE_ASM(efcSummonSpiritsInitModel);

s32 efcSummonSpiritsUpdateModel(efcSummonSpiritsModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSummonSpiritsInitHit);
INCLUDE_ASM(efcSummonSpiritsHitMain);
INCLUDE_ASM(efcSummonSpiritsUpdateHit);
