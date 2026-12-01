#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcDashingStrike.h"

INCLUDE_ASM(efcStunClawEXInitModel);

s32 efcStunClawEXUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcStunClawEXInitHit);
INCLUDE_ASM(efcSkillStunClawEX);
INCLUDE_ASM(efcStunClawEXUpdateHit);
INCLUDE_ASM(efcDashingStrikeInitModel);

s32 efcDashingStrikeUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcDashingStrikeInitShard);
INCLUDE_ASM(efcDashingStrikeInitBurst);
INCLUDE_ASM(efcDashingStrikeUpdateBurst);
INCLUDE_ASM(efcDashingStrikeInitHideUnit);
INCLUDE_ASM(efcDashingStrikeUpdateHideUnit);
INCLUDE_ASM(efcSkillDashingStrike);
INCLUDE_ASM(efcDashingStrikeInitHit);

s32 efcDashingStrikeUpdateHit(void *elem)
{
    return -1;
}

INCLUDE_ASM(efcDashingStrikeHitMain);
INCLUDE_ASM(efcDashingStrikeUpdateShard);
