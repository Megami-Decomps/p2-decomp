#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcUnderDrill.h"

INCLUDE_ASM(efcSkillDarkFieryFury);
INCLUDE_ASM(efcDarkFieryFuryInitModel);

s32 efcDarkFieryFuryUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcDarkFieryFuryInitHit);
INCLUDE_ASM(efcDarkFieryFuryHitMain);
INCLUDE_ASM(efcDarkFieryFuryUpdateHit);
INCLUDE_ASM(efcUnderDrillRotateVec);
INCLUDE_ASM(efcUnderDrillUpdateShard);
INCLUDE_ASM(efcSkillUnderDrill);
INCLUDE_ASM(efcUnderDrillUpdateHitShard);
INCLUDE_ASM(efcUnderDrillInitHit);
INCLUDE_ASM(efcUnderDrillHitMain);
INCLUDE_ASM(efcUnderDrillInitHitShard);
INCLUDE_ASM(efcUnderDrillEmitParticle);
INCLUDE_ASM(efcUnderDrillUpdateHit);
INCLUDE_ASM(efcUnderDrillInitShard);
INCLUDE_ASM(efcMG34InitFade);
INCLUDE_ASM(efcMG34UpdateFade);
INCLUDE_ASM(efcMG34InitSprite);
INCLUDE_ASM(efcMG34UpdateSprite);
INCLUDE_ASM(efcMG34InitHit);
INCLUDE_ASM(efcSkillMG34);
INCLUDE_ASM(efcMG34UpdateHit);
INCLUDE_ASM(efcLonginusCopyInitHit);
INCLUDE_ASM(efcSkillLonginusCopy);
INCLUDE_ASM(efcLonginusCopyUpdateHit);
