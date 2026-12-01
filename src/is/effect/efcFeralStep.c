#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcFeralStep.h"

INCLUDE_ASM(efcSkillFeralStep);
INCLUDE_ASM(efcFeralStepInitHit);
INCLUDE_ASM(efcFeralStepUpdateHit);
INCLUDE_ASM(efcFeralStepHitMain);
INCLUDE_ASM(efcDustCloudInitShard);
INCLUDE_ASM(efcDustCloudUpdateShard);
INCLUDE_ASM(efcSkillDustCloud);
INCLUDE_ASM(efcSkillMirage);

s32 efcMirageInitHit(efcMirageHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcMirageSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcMirageUpdateHit);
INCLUDE_ASM(efcMirageHitMain);
