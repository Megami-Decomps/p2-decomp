#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcSwiftStrike.h"

INCLUDE_ASM(efcStunClawInitModel);

s32 efcStunClawUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcStunClawInitHit);
INCLUDE_ASM(efcSkillStunClaw);
INCLUDE_ASM(efcStunClawUpdateHit);
INCLUDE_ASM(efcSwiftStrikeInitModel);

s32 efcSwiftStrikeUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSwiftStrikeInitDust);
INCLUDE_ASM(efcSwiftStrikeInitBurst);
INCLUDE_ASM(efcSwiftStrikeUpdateBurst);
INCLUDE_ASM(efcSwiftStrikeInitHideUnit);
INCLUDE_ASM(efcSwiftStrikeUpdateHideUnit);
INCLUDE_ASM(efcSkillSwiftStrike);
INCLUDE_ASM(efcSwiftStrikeInitHit);

s32 efcSwiftStrikeUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcSwiftStrikeHitMain);
INCLUDE_ASM(efcSwiftStrikeUpdateDust);
