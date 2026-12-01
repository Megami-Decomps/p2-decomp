#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcRecarm.h"

INCLUDE_ASM(efcRecarmInitModel);

s32 efcRecarmUpdateModel(efcRecarmModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRecarmInitTarget);
INCLUDE_ASM(efcRecarmUpdateTarget);
INCLUDE_ASM(efcSkillRecarm);
INCLUDE_ASM(efcRecarmInitShard);
INCLUDE_ASM(efcRecarmEmitParticle);
INCLUDE_ASM(efcRecarmUpdateShard);
