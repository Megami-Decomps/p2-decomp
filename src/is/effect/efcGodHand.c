#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcGodHand.h"

INCLUDE_ASM(efcSkillGodHand);
INCLUDE_ASM(efcGodHandInitModel);

s32 efcGodHandUpdateModel(efcGodHandModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcGodHandInitShard);
INCLUDE_ASM(efcGodHandUpdateShard);

s32 efcGodHandInitHit(efcGodHandHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcGodHandSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 1, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcGodHandUpdateHit);
INCLUDE_ASM(efcGodHandInitHit2);
INCLUDE_ASM(efcGodHandUpdateHit2);
INCLUDE_ASM(efcGodHandHitMain);
