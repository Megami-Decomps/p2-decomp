#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcAtomicDestruction.h"

INCLUDE_ASM(efcSkillExtremeMelody);
INCLUDE_ASM(efcExtremeMelodyInitSprite);
INCLUDE_ASM(efcExtremeMelodyUpdateSprite);

s32 efcAtomicDestructionInitSprite(efcDestructionSprite_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcAtomicDestructionSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcAtomicDestructionUpdateSprite);
INCLUDE_ASM(efcAtomicDestructionInitShard);
INCLUDE_ASM(efcAtomicDestructionUpdateShard);
INCLUDE_ASM(efcAtomicDestructionInitTarget);
INCLUDE_ASM(efcAtomicDestructionUpdateTarget);
INCLUDE_ASM(efcSkillAtomicDestruction);
