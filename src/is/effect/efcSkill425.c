#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcSkill425.h"

INCLUDE_ASM(efcR_425InitModel);

s32 efcR_425UpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRUpdateModelProcD);
INCLUDE_ASM(efcSkillRProcD);
INCLUDE_ASM(efcSkillR_425);
INCLUDE_ASM(efcRInitShard_425);
INCLUDE_ASM(efcREmitParticle_425);
INCLUDE_ASM(efcRUpdateShard_425);
