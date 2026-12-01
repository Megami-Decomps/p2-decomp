#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcSummonSpirits.h"

INCLUDE_ASM(efcSkillSummonSpirits);
INCLUDE_ASM(efcSummonSpiritsInitModel);

s32 efcSummonSpiritsUpdateModel(efcSummonSpiritsModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

s32 efcSummonSpiritsInitHit(efcSummonSpiritsHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcSummonSpiritsSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcSummonSpiritsHitMain);
INCLUDE_ASM(efcSummonSpiritsUpdateHit);
