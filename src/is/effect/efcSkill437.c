#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcSkill437.h"

INCLUDE_ASM(efcSkillR_437);
INCLUDE_ASM(efcRInitModel_437);

s32 efcRUpdateModel_437(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRUpdateModelProcG);
INCLUDE_ASM(efcRHitMainProcC);
INCLUDE_ASM(efcRHitMain_437);
INCLUDE_ASM(efcRInitShard_437);
INCLUDE_ASM(efcREmitParticle_437);
INCLUDE_ASM(efcRUpdateShard_437);
INCLUDE_ASM(__divdi3);
