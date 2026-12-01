#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcDormina.h"

INCLUDE_ASM(efcDorminaInitSprite);
INCLUDE_ASM(efcDorminaUpdateSprite);
INCLUDE_ASM(efcSkillDormina);
INCLUDE_ASM(efcPulinpaInitShard);
INCLUDE_ASM(efcPulinpaUpdateShard);
INCLUDE_ASM(efcSkillPulinpa);
INCLUDE_ASM(efcMarinKarinUpdateShard);
INCLUDE_ASM(efcSkillMarinKarin);
INCLUDE_ASM(efcMarinKarinInitShard);

s32 efcPoismaInitSprite(efcPoismaSprite_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcSlotBG;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcPoismaUpdateSprite);
INCLUDE_ASM(efcSkillPoisma);
