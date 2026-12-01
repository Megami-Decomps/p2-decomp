#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcLandspark.h"

INCLUDE_ASM(efcLoiseauDeFeuInitSprite2);
INCLUDE_ASM(efcLoiseauDeFeuUpdateSprite2);
INCLUDE_ASM(efcLoiseauDeFeuInitSprite);
INCLUDE_ASM(efcLoiseauDeFeuInitSpriteRun);
INCLUDE_ASM(efcLoiseauDeFeuUpdateSpriteProc);
INCLUDE_ASM(efcLoiseauDeFeuUpdateSprite);
INCLUDE_ASM(efcSkillLoiseauDeFeu);

s32 efcLoiseauDeFeuInitHit(efcObj_t *obj)
{
  efcSlot_t *v1;
  efcSys_t *v2;

  v1 = efcLoiseauDeFeuSlot;
  v2 = efcLoiseauDeFeuSys;
  obj->slot = efcLoiseauDeFeuSlot;
  ((void (*)(u32, u32))v2->checkRunningNopCB)(v1->group, v1->index);
  return 0;
}

s32 efcLoiseauDeFeuUpdateHit(void *elem)
{
    return -1;
}

INCLUDE_ASM(efcLoiseauDeFeuHitMain);
INCLUDE_ASM(efcHydroBoostInitModel);

s32 efcHydroBoostUpdateModel(efcHydroBoostModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcHydroBoostInitSprite);
INCLUDE_ASM(efcSkillHydroBoost);
INCLUDE_ASM(efcHydroBoostUpdateSprite);
INCLUDE_ASM(efcKamaitachiInitModel);

s32 efcKamaitachiUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillKamaitachi);
INCLUDE_ASM(efcStoneRiseRotateVec);
INCLUDE_ASM(efcStoneRiseUpdateShard);
INCLUDE_ASM(efcStoneRiseInitShake);
INCLUDE_ASM(efcStoneRiseUpdateShake);
INCLUDE_ASM(efcSkillStoneRise);
INCLUDE_ASM(efcStoneRiseInitShard);
INCLUDE_ASM(efcStoneRiseInitHit);
INCLUDE_ASM(efcStoneRiseUpdateHit);
INCLUDE_ASM(efcLandsparkInitModel);

s32 efcLandsparkUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcLandsparkInitRock);
INCLUDE_ASM(efcLandsparkUpdateRock);
INCLUDE_ASM(efcLandsparkInitShard);
INCLUDE_ASM(efcLandsparkInitShake);
INCLUDE_ASM(efcLandsparkUpdateShake);
INCLUDE_ASM(efcSkillLandspark);

s32 efcLandsparkInitHit(efcObj_t *obj)
{
    efcSlot_t *v1;
    efcSys_t *v2;

    v1 = efcLandsparkSlot;
    v2 = efcLandsparkSys;
    obj->index = 4096;
    obj->slot = v1;
    ((void (*)(s32, s32))v2->checkRunningNopCB)(v1->group, v1->index);
    return 0;
}

s32 efcLandsparkUpdateHit(void)
{
    return -1;
}

INCLUDE_ASM(efcLandsparkHitMain);
INCLUDE_ASM(efcLandsparkUpdateShard);
