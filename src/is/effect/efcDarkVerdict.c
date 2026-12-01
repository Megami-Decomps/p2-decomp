#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcDarkVerdict.h"

INCLUDE_ASM(efcSkillDarkVerdict);
INCLUDE_ASM(efcDarkVerdictInitSprite);

s32 efcDarkVerdictInitHit(efcDarkVerdictHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcDarkVerdictSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 1, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcDarkVerdictUpdateHit);
INCLUDE_ASM(efcDarkVerdictHitMain);
INCLUDE_ASM(efcDarkVerdictUpdateSprite);
