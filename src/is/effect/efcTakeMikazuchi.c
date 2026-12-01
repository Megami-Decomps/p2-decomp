#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcTakeMikazuchi.h"

INCLUDE_ASM(efcKingFrostEmitParticle);
INCLUDE_ASM(efcKingFrostUpdateCaster);
INCLUDE_ASM(efcTakeMikazuchiInitModel);

s32 efcTakeMikazuchiUpdateModel(efcTakeMikazuchiModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcTakeMikazuchiInitCaster);
INCLUDE_ASM(efcTakeMikazuchiUpdateCaster);
INCLUDE_ASM(efcTakeMikazuchiInitShard);
INCLUDE_ASM(efcTakeMikazuchiUpdateShard);
INCLUDE_ASM(efcSkillTakeMikazuchi);
INCLUDE_ASM(efcTakeMikazuchiInitHit);
INCLUDE_ASM(efcTakeMikazuchiUpdateHit);
INCLUDE_ASM(efcTakeMikazuchiHitMain);
