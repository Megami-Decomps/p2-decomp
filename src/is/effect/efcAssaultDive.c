#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcAssaultDive.h"

INCLUDE_ASM(efcAssaultDiveInitMove);
INCLUDE_ASM(efcAssaultDiveUpdateMove);
INCLUDE_ASM(efcSkillAssaultDive);
INCLUDE_ASM(efcAssaultDiveInitModel);

s32 efcAssaultDiveUpdateModel(efcAssaultDiveModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcAssaultDiveInitHit);
INCLUDE_ASM(efcAssaultDiveHitMain);
INCLUDE_ASM(efcAssaultDiveUpdateHit);
INCLUDE_ASM(efcFeralBiteInitHit);
INCLUDE_ASM(efcSkillFeralBite);
INCLUDE_ASM(efcFeralBiteUpdateHit);
INCLUDE_ASM(efcVenomBiteInitHit);
INCLUDE_ASM(efcSkillVenomBite);
INCLUDE_ASM(efcVenomBiteUpdateHit);
INCLUDE_ASM(efcStunBiteInitHit);
INCLUDE_ASM(efcSkillStunBite);
INCLUDE_ASM(efcStunBiteUpdateHit);
