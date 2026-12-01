#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcMegalofire.h"

INCLUDE_ASM(efcBlazingBurstRotateVec);
INCLUDE_ASM(efcBlazingBurstInitSprite);
INCLUDE_ASM(efcBlazingBurstInitShard);
INCLUDE_ASM(efcBlazingBurstUpdateShard);
INCLUDE_ASM(efcSkillBlazingBurst);
INCLUDE_ASM(efcBlazingBurstUpdateSprite);

s32 efcMegalofireUpdateModel(efcMegalofireModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillMegalofire);
INCLUDE_ASM(efcMegalofireInitSprite);
INCLUDE_ASM(efcMegalofireInitTarget);
INCLUDE_ASM(efcMegalofireUpdateTarget);
INCLUDE_ASM(efcMegalofireHitMain);
INCLUDE_ASM(efcMegalofireInitModel);
INCLUDE_ASM(efcMegalofireUpdateSprite);
INCLUDE_ASM(efcMaelstromInitModel);

s32 efcMaelstromUpdateModel(efcMaelstromModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillMaelstrom);
INCLUDE_ASM(efcMaelstromInitHit);
INCLUDE_ASM(efcMaelstromInitTarget);
INCLUDE_ASM(efcMaelstromUpdateTarget);
INCLUDE_ASM(efcMaelstromHitMain);
INCLUDE_ASM(efcMaelstromUpdateHit);
INCLUDE_ASM(efcHeavyRainInitSprite);
INCLUDE_ASM(efcHeavyRainInitLight);
INCLUDE_ASM(efcHeavyRainUpdateLight);
INCLUDE_ASM(efcSkillHeavyRain);
INCLUDE_ASM(efcHeavyRainUpdateSprite);

s32 efcBaneSplashUpdateModel(efcBaneSplashModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillBaneSplash);
INCLUDE_ASM(efcBaneSplashInitSprite);
INCLUDE_ASM(efcBaneSplashInitHit);
INCLUDE_ASM(efcBaneSplashUpdateUnit);
INCLUDE_ASM(efcBaneSplashHitMain);
INCLUDE_ASM(efcBaneSplashInitModel);
INCLUDE_ASM(efcBaneSplashUpdateSprite);
