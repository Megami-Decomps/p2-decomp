#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcDarkThunder.h"

INCLUDE_ASM(efcSkillDarkThunderInferno);
INCLUDE_ASM(efcDarkThunderInfernoInitSprite);
INCLUDE_ASM(efcDarkThunderInfernoInitHit);
INCLUDE_ASM(efcDarkThunderInfernoUpdateHit);
INCLUDE_ASM(efcDarkThunderInfernoHitMain);
INCLUDE_ASM(efcDarkThunderInfernoUpdateSprite);
INCLUDE_ASM(efcSkillDarkMalaques);
INCLUDE_ASM(efcDarkMalaquesInitHit);
INCLUDE_ASM(efcDarkMalaquesHitMain);
INCLUDE_ASM(efcDarkMalaquesUpdateHit);
INCLUDE_ASM(efcFaerieWindInitSprite);
INCLUDE_ASM(efcFaerieWindInitShard);
INCLUDE_ASM(efcFaerieWindUpdateShard);
INCLUDE_ASM(efcSkillFaerieWind);
INCLUDE_ASM(efcFaerieWindUpdateSprite);
INCLUDE_ASM(efcUnseasonableBloomInitModel);
INCLUDE_ASM(efcSkillUnseasonableBloom);
INCLUDE_ASM(efcUnseasonableBloomInitHit);

s32 efcUnseasonableBloomUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcUnseasonableBloomHitMain);
INCLUDE_ASM(efcUnseasonableBloomUpdateModel);
INCLUDE_ASM(efcFloralProfusionInitModel);
INCLUDE_ASM(efcSkillFloralProfusion);
INCLUDE_ASM(efcFloralProfusionInitHit);

s32 efcFloralProfusionUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcFloralProfusionHitMain);
INCLUDE_ASM(efcFloralProfusionUpdateModel);
INCLUDE_ASM(efcRInitModel_163);
INCLUDE_ASM(efcSkillR_163);
INCLUDE_ASM(efcRInitTrail_163);
INCLUDE_ASM(efcRUpdateTrail_163);
INCLUDE_ASM(efcRInitHit_163);
INCLUDE_ASM(efcRHitMain_163);
INCLUDE_ASM(efcRUpdateHit_163);
INCLUDE_ASM(efcRUpdateModel_163);
INCLUDE_ASM(efcRInitModel_164);

s32 efcRUpdateModel_164(efcRUpdateModel164Work_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillR_164);
INCLUDE_ASM(efcRInitHit_164);

s32 efcRUpdateHit_164(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcRHitMain_164);
INCLUDE_ASM(efcSkillRDraw);
INCLUDE_ASM(efcSkillRCalc);
