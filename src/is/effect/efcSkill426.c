#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcSkill426.h"

INCLUDE_ASM(efcSkillR_426);
INCLUDE_ASM(efcRInitModel_426);

s32 efcRUpdateModel_426(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRUpdateModelProcE);
INCLUDE_ASM(efcRHitMainProc);
INCLUDE_ASM(efcRHitMain_426);
INCLUDE_ASM(efcRInitShard_426);
INCLUDE_ASM(efcREmitParticle_426);
INCLUDE_ASM(efcRUpdateShard_426);
