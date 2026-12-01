#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcHappy7.h"

INCLUDE_ASM(efcSkillPanaceasBlessing);
INCLUDE_ASM(efcPanaceasBlessingDrawTarget);
INCLUDE_ASM(efcPanaceasBlessingInitTarget);
INCLUDE_ASM(efcPanaceasBlessingHitMain);
INCLUDE_ASM(efcPanaceasBlessingUpdateTarget);
INCLUDE_ASM(efcHappy7InitModel);

s32 efcHappy7UpdateModel(efcHappy7Model_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcHappy7InitHit);
INCLUDE_ASM(efcHappy7InitSprite);
INCLUDE_ASM(efcHappy7UpdateSprite);
INCLUDE_ASM(efcHappy7InitTrail);
INCLUDE_ASM(efcHappy7UpdateTrail);
INCLUDE_ASM(efcHappy7InitCamera);
INCLUDE_ASM(efcHappy7UpdateCamera);
INCLUDE_ASM(efcHappy7InitFade);
INCLUDE_ASM(efcHappy7UpdateFade);
INCLUDE_ASM(efcSkillHappy7);
INCLUDE_ASM(efcHappy7UpdateHit);
