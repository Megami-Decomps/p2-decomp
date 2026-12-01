#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcIceBlast.h"

INCLUDE_ASM(efcSkillIceBlast);
INCLUDE_ASM(efcIceBlastInitHit);
INCLUDE_ASM(efcIceBlastHitMain);
INCLUDE_ASM(efcIceBlastUpdateHit);
INCLUDE_ASM(efcIceCrushInitModel);

s32 efcIceCrushUpdateModel(efcIceCrushModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillIceCrush);

s32 efcIceCrushInitHit(efcIceCrushHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcIceCrushSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 1, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcIceCrushUpdateHit);
INCLUDE_ASM(efcIceCrushInitShard);
INCLUDE_ASM(efcIceCrushUpdateShard);
INCLUDE_ASM(efcIceCrushHitMain);
