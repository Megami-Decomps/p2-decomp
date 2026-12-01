#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcNuclearMissile.h"

INCLUDE_ASM(efcSkillNuclearMissile);

s32 efcNuclearMissileInitHit(efcNuclearMissileHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcNuclearMissileSlotCur;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcNuclearMissileInitSprite);
INCLUDE_ASM(efcNuclearMissileUpdateSprite);
INCLUDE_ASM(efcNuclearMissileHitMain);
INCLUDE_ASM(efcNuclearMissileUpdateHit);
