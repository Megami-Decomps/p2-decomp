#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcSkill407.h"

INCLUDE_ASM(efcR_407InitModel);

s32 efcR_407UpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRUpdateModelProc);
INCLUDE_ASM(efcSkillRProc);
INCLUDE_ASM(efcSkillR_407);
INCLUDE_ASM(efcRInitShard_407);
INCLUDE_ASM(efcREmitParticle_407);
INCLUDE_ASM(efcRUpdateShard_407);
