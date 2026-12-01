#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcLowEnd.h"

INCLUDE_ASM(efcSkillAllOne);
INCLUDE_ASM(efcAllOneDrawSprite);
INCLUDE_ASM(efcAllOneInitHit);
INCLUDE_ASM(efcAllOneHitMain);
INCLUDE_ASM(efcAllOneUpdateHit);
INCLUDE_ASM(efcLowEndBreakerInitCaster);
INCLUDE_ASM(efcSkillLowEndBreaker);

s32 efcLowEndBreakerInitHit(efcLowEndBreakerInitHitWork_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcLowEndBreakerSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 1, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcLowEndBreakerUpdateHit);
INCLUDE_ASM(efcLowEndBreakerInitImpact);
INCLUDE_ASM(efcLowEndBreakerUpdateImpact);
INCLUDE_ASM(efcLowEndBreakerHitMain);
INCLUDE_ASM(efcLowEndBreakerUpdateCaster);
INCLUDE_ASM(efcHighEndCrusherInitCaster);
INCLUDE_ASM(efcSkillHighEndCrusher);

s32 efcHighEndCrusherInitHit(efcHighEndCrusherInitHitWork_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcHighEndCrusherSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 1, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcHighEndCrusherUpdateHit);
INCLUDE_ASM(efcHighEndCrusherInitImpact);
INCLUDE_ASM(efcHighEndCrusherUpdateImpact);
INCLUDE_ASM(efcHighEndCrusherHitMain);
INCLUDE_ASM(efcHighEndCrusherUpdateCaster);
INCLUDE_ASM(efcDeathsRouletteDrawSprite);
INCLUDE_ASM(efcDeathsRouletteInitWheel);
INCLUDE_ASM(efcDeathsRouletteUpdateWheel);
INCLUDE_ASM(efcDeathsRouletteInitDeath);
INCLUDE_ASM(efcDeathsRouletteUpdateDeath);
INCLUDE_ASM(efcSkillDeathsRoulette);
