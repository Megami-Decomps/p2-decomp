#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcStagnantAir.h"

INCLUDE_ASM(efcSkillStagnantAir);
INCLUDE_ASM(efcStagnantAirInitShard);
INCLUDE_ASM(efcStagnantAirUpdateShard);
INCLUDE_ASM(efcStagnantAirHitMain);
INCLUDE_ASM(efcMedusasEyeInitModel);

s32 efcMedusasEyeUpdateModel(efcMedusasEyeModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcMedusasEyeInitSprite);
INCLUDE_ASM(efcMedusasEyeUpdateSprite);
INCLUDE_ASM(efcMedusasEyeUpdateSpriteRetMSet);

s32 efcMedusasEyeUpdateSpriteRetM1(void *elem)
{
    return -1;
}

INCLUDE_ASM(efcSkillMedusasEye);
