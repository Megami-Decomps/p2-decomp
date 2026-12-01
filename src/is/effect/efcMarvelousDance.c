#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcMarvelousDance.h"

INCLUDE_ASM(efcSkillMarvelousDance);
INCLUDE_ASM(efcMarvelousDanceInitModel);

s32 efcMarvelousDanceUpdateModel(efcMarvelousDanceModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcMarvelousDanceInitShard);
INCLUDE_ASM(efcMarvelousDanceUpdateShard);
INCLUDE_ASM(efcMarvelousDanceHitMain);

s32 efcBlowAKissInitHit(efcBlowAKissHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcBlowAKissSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcBlowAKissUpdateHit);
INCLUDE_ASM(efcSkillBlowAKiss);
