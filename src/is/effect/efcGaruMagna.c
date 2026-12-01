#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcGaruMagna.h"

INCLUDE_ASM(efcSkillMalaqua);
INCLUDE_ASM(efcMalaquaInitHit);
INCLUDE_ASM(efcMalaquaHitMain);
INCLUDE_ASM(efcMalaquaUpdateHit);
INCLUDE_ASM(efcGaruInitHit);
INCLUDE_ASM(efcGaruUpdateHit);
INCLUDE_ASM(efcGaruInitShard);
INCLUDE_ASM(efcGaruUpdateShard);
INCLUDE_ASM(efcSkillGaru);
INCLUDE_ASM(efcMagaruInitHit);
INCLUDE_ASM(efcMagaruUpdateHit);
INCLUDE_ASM(efcMagaruInitShard);
INCLUDE_ASM(efcMagaruUpdateShard);
INCLUDE_ASM(efcMagaruHitMain);
INCLUDE_ASM(efcSkillMagaru);
INCLUDE_ASM(efcMagnaRotateVec);

#ifdef NON_MATCHING
/* 1 of 24 words differ: x/attr closed; 3 off, only the two protos: seh (s16 sprObjCreate) and 4096 v1 (s32 sprObjSetAnim), proto_fixes; expected match after */
s32 efcMagnaInitHit(efcMagnaHit_t *a1)
{
    efcSlot_t *slot;
    s32 sprObj;

    slot = efcMagnaSlot;
    a1->slot = slot;
    sprObj = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    a1->sprObj = sprObj;
    sprObjSetAnim(sprObj, 0, 0);
    a1->scale = 4096;
    return 0;
}
#else
INCLUDE_ASM(efcMagnaInitHit);
#endif

INCLUDE_ASM(efcMagnaInitShard);
INCLUDE_ASM(efcMagnaUpdateShard);
INCLUDE_ASM(efcSkillMagna);
INCLUDE_ASM(efcMagnaUpdateHit);
INCLUDE_ASM(efcMagnaraRotateVec);
INCLUDE_ASM(efcMagnaraInitHit);
INCLUDE_ASM(efcMagnaraInitShard);
INCLUDE_ASM(efcMagnaraUpdateShard);
INCLUDE_ASM(efcSkillMagnara);
INCLUDE_ASM(efcMagnaraUpdateHit);
INCLUDE_ASM(efcMagnadyneRotateVec);
INCLUDE_ASM(efcMagnadyneInitHit);
INCLUDE_ASM(efcMagnadyneInitShard);
INCLUDE_ASM(efcMagnadyneUpdateShard);
INCLUDE_ASM(efcSkillMagnadyne);
INCLUDE_ASM(efcMagnadyneUpdateHit);
INCLUDE_ASM(efcMamagnaRotateVec);
INCLUDE_ASM(efcSkillMamagna);

s32 efcMamagnaInitHit(efcMamagnaHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcMamagnaSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcMamagnaInitShard);
INCLUDE_ASM(efcMamagnaUpdateShard);
INCLUDE_ASM(efcMamagnaHitMain);
INCLUDE_ASM(efcMamagnaUpdateHit);
INCLUDE_ASM(efcMamagnaraRotateVec);

s32 efcMamagnaraInitHit(efcMamagnaraHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcMamagnaraSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcMamagnaraInitShard);
INCLUDE_ASM(efcMamagnaraUpdateShard);
INCLUDE_ASM(efcMamagnaraHitMain);
INCLUDE_ASM(efcSkillMamagnara);
INCLUDE_ASM(efcMamagnaraUpdateHit);
INCLUDE_ASM(efcMamagnadyneRotateVec);

s32 efcMamagnadyneInitHit(efcMamagnadyneHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcMamagnadyneSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcMamagnadyneInitShard);
INCLUDE_ASM(efcMamagnadyneUpdateShard);
INCLUDE_ASM(efcMamagnadyneHitMain);
INCLUDE_ASM(efcSkillMamagnadyne);
INCLUDE_ASM(efcMamagnadyneUpdateHit);
