#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcSkill424.h"

INCLUDE_ASM(efcR_424InitModel);

s32 efcR_424UpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRUpdateModelProcC);
INCLUDE_ASM(efcSkillRProcC);
INCLUDE_ASM(efcSkillR_424);
INCLUDE_ASM(efcRInitShard_424);
INCLUDE_ASM(efcREmitParticle_424);
INCLUDE_ASM(efcRUpdateShard_424);
