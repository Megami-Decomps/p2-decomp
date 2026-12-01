#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcHieroglyphein.h"

INCLUDE_ASM(efcSkillHieroglyphein);

s32 efcHieroglypheinInitHit(efcHieroglypheinHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcHieroglypheinSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcHieroglypheinHitMain);
INCLUDE_ASM(efcHieroglypheinUpdateHit);
