#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcGnome.h"

INCLUDE_ASM(efcArmageddonInitModel);

s32 efcArmageddonUpdateModel(efcObj_t *obj)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(obj->sprObjB);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcArmageddonInitGlow);
INCLUDE_ASM(efcArmageddonUpdateGlow);
INCLUDE_ASM(efcArmageddonInitRay);
INCLUDE_ASM(efcArmageddonUpdateRay);
INCLUDE_ASM(efcArmageddonInitFade);
INCLUDE_ASM(efcArmageddonUpdateFade);
INCLUDE_ASM(efcSkillArmageddon);
INCLUDE_ASM(efcSalamanderInitModel);

s32 efcSalamanderUpdateModel(efcObj_t *obj)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(obj->sprObjB);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSalamanderInitCaster);
INCLUDE_ASM(efcSalamanderUpdateCaster);
INCLUDE_ASM(efcSkillSalamander);
INCLUDE_ASM(efcSalamanderInitHit);
INCLUDE_ASM(efcSalamanderHitMain);
INCLUDE_ASM(efcSalamanderUpdateHit);
INCLUDE_ASM(efcUndineInitModel);

s32 efcUndineUpdateModel(efcObj_t *obj)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(obj->sprObjB);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcUndineInitCaster);
INCLUDE_ASM(efcUndineUpdateCaster);
INCLUDE_ASM(efcSkillUndine);
INCLUDE_ASM(efcUndineInitHit);
INCLUDE_ASM(efcUndineHitMain);
INCLUDE_ASM(efcUndineUpdateHit);
INCLUDE_ASM(efcSylphInitModel);

s32 efcSylphUpdateModel(efcObj_t *obj)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(obj->sprObjB);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSylphInitCaster);
INCLUDE_ASM(efcSylphUpdateCaster);
INCLUDE_ASM(efcSkillSylph);

s32 efcSylphInitHit(efcSylphHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcSylphSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 1, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcSylphUpdateHit);
INCLUDE_ASM(efcSylphInitBlade);
INCLUDE_ASM(efcSylphUpdateBlade);
INCLUDE_ASM(efcSylphHitMain);
INCLUDE_ASM(efcGnomeRotateVec);
INCLUDE_ASM(efcGnomeInitModel);

s32 efcGnomeUpdateModel(efcObj_t *obj)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(obj->sprObjB);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcGnomeInitCaster);
INCLUDE_ASM(efcGnomeUpdateCaster);
INCLUDE_ASM(efcSkillGnome);
INCLUDE_ASM(efcGnomeInitHit);
INCLUDE_ASM(efcGnomeInitRock);
INCLUDE_ASM(efcGnomeUpdateRock);
INCLUDE_ASM(efcGnomeHitMain);
INCLUDE_ASM(efcGnomeUpdateHit);
INCLUDE_ASM(efcKingFrostRotateVec);
INCLUDE_ASM(efcKingFrostInitModel);

s32 efcKingFrostUpdateModel(efcObj_t *obj)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(obj->sprObjB);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcKingFrostInitCaster);
INCLUDE_ASM(efcKingFrostInitShard);
INCLUDE_ASM(efcKingFrostUpdateShard);
INCLUDE_ASM(efcSkillKingFrost);

s32 efcKingFrostInitHit(efcKingFrostHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcKingFrostSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 1, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcKingFrostUpdateHit);
INCLUDE_ASM(efcKingFrostHitMain);
