#include "common.h"
#include "battle/btlOrder.h"
#include "camp/cmpEquip.h"
#include "casino/bngBingo.h"
#include "effect/efcGaruMagna.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldAutoMap.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"

INCLUDE_ASM(efcSkillMalaqua);

s32 efcMalaquaInitHit(efcMalaquaHit_t *a1)
{
    efcSlot_t *slot;
    s16 sprObj;

    slot = efcMalaquaSlot;
    a1->slot = slot;
    sprObj = sprObjCreate(&slot->tpageX, &slot->clutX, slot->anim, slot->animData);
    a1->sprObj = sprObj;
    sprObjSetAnim(sprObj, 0, 0);
    efcMalaquaSys->checkRunningNopCB(efcMalaquaSlotCopy->group, efcMalaquaSlotCopy->index);
    efcMalaquaSys->playSe(0);
    a1->scale = 4096;
    return 0;
}

INCLUDE_ASM(efcMalaquaHitMain);
INCLUDE_ASM(efcMalaquaUpdateHit);
INCLUDE_ASM(efcGaruInitHit);

s32 efcGaruUpdateHit(efcObj_t *a1)
{
    s16 index;
    sprObj_t *obj;

    index = a1->sprObjB;
    obj = &fldCharaSprPool->obj[index];
    if (obj->sprObjCreateState == 0 || obj->sprObjCreateState == 3) {
        sprObjFree(index);
        return -1;
    }
    efcGaruSys->checkRunningNop(obj, &(efcGaruSys->rec[a1->slot->group] + a1->slot->index)->efcRec44P4, NULL);
    return 0;
}

INCLUDE_ASM(efcGaruInitShard);

s32 efcGaruUpdateShard(efcObj_t *a1)
{
    s16 index;
    sprObj_t *obj;

    index = a1->sprObjB;
    obj = &fldCharaSprPool->obj[index];
    if (obj->sprObjCreateState == 0 || obj->sprObjCreateState == 3) {
        sprObjFree(index);
        return -1;
    }
    efcGaruSys->checkRunningNop(obj, &(efcGaruSys->rec[a1->slot->group] + a1->slot->index)->efcRec44P4, &a1->sprObj);
    return 0;
}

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

#ifdef NON_MATCHING
/* 6 real diffs: X and Z load/add/store chains are scheduled in the opposite order */
s32 efcMagnaUpdateShard(efcMagnaUpdateShardWork_t *a1)
{
    s16 id = a1->sprObj;
    sprObj_t *obj = &fldCharaSprPool->obj[id];
    efcSys_t *sys;
    efcMagnaUpdateShardWorkB_t *ptr;
    s16 *offset;
    u16 z, x, y, scale;

    if (obj->sprObjCreateState != 0 && obj->sprObjCreateState != 3) {
        sys = efcMagnaSys;
        ptr = a1->ptr;
        offset = efcMagnaBurstOffset;
        z = offset[2];
        y = offset[1];
        x = offset[0];
        scale = a1->scale;
        x += a1->valueE;
        y += a1->valueF;
        z += a1->valueG;
        a1->valueD = z;
        a1->buf = x;
        a1->valueC = y;
        obj->scale = scale;
        sys->checkRunningNop(obj, &(sys->rec[ptr->group] + ptr->index)->efcRec44P4, &a1->buf);
        return 0;
    }
    sprObjFree(id);
    return -1;
}
#else
INCLUDE_ASM(efcMagnaUpdateShard);
#endif

INCLUDE_ASM(efcSkillMagna);
INCLUDE_ASM(efcMagnaUpdateHit);
INCLUDE_ASM(efcMagnaraRotateVec);

s32 efcMagnaraInitHit(efcMagnaraHit_t *hit)
{
    efcSlot_t *slot = efcMagnaraSlot;
    s16 sprite;

    hit->slot = slot;
    sprite = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    hit->sprObj = sprite;
    sprObjSetAnim(sprite, 0, 0);
    hit->scale = 4096;
    return 0;
}

INCLUDE_ASM(efcMagnaraInitShard);
INCLUDE_ASM(efcMagnaraUpdateShard);
INCLUDE_ASM(efcSkillMagnara);
INCLUDE_ASM(efcMagnaraUpdateHit);
INCLUDE_ASM(efcMagnadyneRotateVec);

s32 efcMagnadyneInitHit(efcMagnadyneHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcMagnadyneSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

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
  a1->slot = v2;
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
  a1->slot = v2;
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
  a1->slot = v2;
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
