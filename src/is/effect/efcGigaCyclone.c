#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcGigaCyclone.h"

INCLUDE_ASM(efcThunderCrushInitModel);

s32 efcThunderCrushUpdateModel(efcThunderCrushModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillThunderCrush);
INCLUDE_ASM(efcThunderCrushInitHit);
INCLUDE_ASM(efcThunderCrushUpdateHit);
INCLUDE_ASM(efcThunderCrushHitMain);
INCLUDE_ASM(efcMeltdownInitModel);
INCLUDE_ASM(efcSkillMeltdown);
INCLUDE_ASM(efcMeltdownInitSprite);

s32 efcMeltdownInitHit(efcObj_t *a1)
{
  efcSlot_t *v1;
  efcSys_t *v2;

  v1 = efcMeltdownSlot;
  v2 = efcMeltdownSys;
  a1->slot = efcMeltdownSlot;
  ((void (*)(u32, u32))v2->checkRunningNopCB)(v1->group, v1->index);
  return -1;
}

INCLUDE_ASM(efcMeltdownUpdateUnit);
INCLUDE_ASM(efcMeltdownHitMain);
INCLUDE_ASM(efcMeltdownEmitParticle);
INCLUDE_ASM(efcMeltdownUpdateSprite);
INCLUDE_ASM(efcMeltdownUpdateModel);
INCLUDE_ASM(efcTidalWaveInitModel);

s32 efcTidalWaveUpdateModel(efcTidalWaveModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillTidalWave);
INCLUDE_ASM(efcTidalWaveInitSprite);
INCLUDE_ASM(efcTidalWaveInitHit);
INCLUDE_ASM(efcTidalWaveUpdateUnit);
INCLUDE_ASM(efcTidalWaveHitMain);
INCLUDE_ASM(efcTidalWaveEmitParticle);
INCLUDE_ASM(efcTidalWaveUpdateSprite);
INCLUDE_ASM(efcGigaCycloneInitModel);

s32 efcGigaCycloneUpdateModel(efcGigaCycloneModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcGigaCycloneUpdateShard);
INCLUDE_ASM(efcGigaCycloneInitShardRing);
INCLUDE_ASM(efcGigaCycloneUpdateShardRing);
INCLUDE_ASM(efcSkillGigaCyclone);
INCLUDE_ASM(efcGigaCycloneInitHit);
INCLUDE_ASM(efcGigaCycloneUpdateUnit);
INCLUDE_ASM(efcGigaCycloneHitMain);
INCLUDE_ASM(efcGigaCycloneInitShard);
INCLUDE_ASM(efcHellishDesertInitModel);

s32 efcHellishDesertUpdateModel(efcHellishDesertModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillHellishDesert);
INCLUDE_ASM(efcHellishDesertInitHit);
INCLUDE_ASM(efcHellishDesertInitTarget);
INCLUDE_ASM(efcHellishDesertUpdateTarget);
INCLUDE_ASM(efcHellishDesertHitMain);
INCLUDE_ASM(efcHellishDesertUpdateHit);
