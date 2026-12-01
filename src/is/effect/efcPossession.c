#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcPossession.h"

INCLUDE_ASM(efcPossessionDrawTarget);
INCLUDE_ASM(efcPossessionInitModel);

s32 efcPossessionUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcPossessionInitSprite);
INCLUDE_ASM(efcPossessionInitCamera);
INCLUDE_ASM(efcPossessionUpdateCamera);
INCLUDE_ASM(efcPossessionInitFade);
INCLUDE_ASM(efcPossessionUpdateFade);
INCLUDE_ASM(efcSkillPossession);
INCLUDE_ASM(efcPossessionInitHit);
INCLUDE_ASM(efcPossessionUpdateHit);
INCLUDE_ASM(efcPossessionUpdateTarget);
INCLUDE_ASM(efcPossessionHitMain);
INCLUDE_ASM(efcPossessionInitTarget);
INCLUDE_ASM(efcPossessionUpdateSprite);
