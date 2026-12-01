#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcSamarecarm.h"

INCLUDE_ASM(efcSamarecarmInitModel);

s32 efcSamarecarmUpdateModel(efcSamarecarmModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSamarecarmInitTarget);
INCLUDE_ASM(efcSamarecarmUpdateTarget);
INCLUDE_ASM(efcSkillSamarecarm);
INCLUDE_ASM(efcSamarecarmInitShard);
INCLUDE_ASM(efcSamarecarmEmitParticle);
INCLUDE_ASM(efcSamarecarmUpdateShard);
