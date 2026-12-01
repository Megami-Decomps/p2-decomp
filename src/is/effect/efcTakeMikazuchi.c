#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcTakeMikazuchi.h"

INCLUDE_ASM(efcKingFrostEmitParticle);
INCLUDE_ASM(efcKingFrostUpdateCaster);
INCLUDE_ASM(efcTakeMikazuchiInitModel);

s32 efcTakeMikazuchiUpdateModel(efcTakeMikazuchiModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcTakeMikazuchiInitCaster);
INCLUDE_ASM(efcTakeMikazuchiUpdateCaster);
INCLUDE_ASM(efcTakeMikazuchiInitShard);
INCLUDE_ASM(efcTakeMikazuchiUpdateShard);
INCLUDE_ASM(efcSkillTakeMikazuchi);

s32 efcTakeMikazuchiInitHit(efcKingFrostHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcTakeMikazuchiSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 1, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcTakeMikazuchiUpdateHit);
INCLUDE_ASM(efcTakeMikazuchiHitMain);
