#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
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

s32 efcThunderCrushInitHit(efcThunderCrushHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcThunderCrushSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcThunderCrushUpdateHit);
INCLUDE_ASM(efcThunderCrushHitMain);
INCLUDE_ASM(efcMeltdownInitModel);
INCLUDE_ASM(efcSkillMeltdown);

s32 efcMeltdownInitSprite(efcMeltdownSprite_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcMeltdownSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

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

s32 efcTidalWaveInitSprite(efcTidalWaveSprite_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcTidalWaveSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

s32 efcTidalWaveInitHit(efcObj_t *a1)
{
    efcSlot_t *v1;
    efcSys_t *v2;

    v1 = efcTidalWaveSlot;
    v2 = efcTidalWaveSys;
    a1->slot = efcTidalWaveSlot;
    ((void (*)(u32, u32))v2->checkRunningNopCB)(v1->group, v1->index);
    return -1;
}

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

s32 efcGigaCycloneInitHit(efcObj_t *a1)
{
    efcSlot_t *v1;
    efcSys_t *v2;

    v1 = efcGigaCycloneSlot;
    v2 = efcGigaCycloneSys;
    a1->slot = efcGigaCycloneSlot;
    ((void (*)(u32, u32))v2->checkRunningNopCB)(v1->group, v1->index);
    return -1;
}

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

s32 efcHellishDesertInitHit(efcHellishDesertHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcHellishDesertSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcHellishDesertInitTarget);
INCLUDE_ASM(efcHellishDesertUpdateTarget);
INCLUDE_ASM(efcHellishDesertHitMain);
INCLUDE_ASM(efcHellishDesertUpdateHit);
