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

#ifdef NON_MATCHING
/* 32 of 47 words differ: nonmatch 32: sprObjCreate args &slot->x (0x18) and &slot->attr (0x1C) are not declared in efcSlot_t (header has tpageX/clutX); same store-order diff as efcRecarmInitShard */
s32 efcSalamanderInitHit(efcSalamanderHit_t *a1)
{
    efcSlot_t *v2;
    evtInitAtexListWork_t *animData;
    s16 *anim;
    s16 v5;
    s16 *slot;

    v2 = efcSalamanderSlot;
    animData = efcSalamanderSlot->animData;
    anim = (s16 *)efcSalamanderSlot->anim;
    a1->slot = v2;
    v5 = sprObjCreate(&v2->x, &v2->attr, anim, animData);
    a1->valueB = v5;
    sprObjSetAnim(v5, 1, 0);
    slot = (s16 *)a1->slot;
    a1->scale = 4096;
    ((void (*)(u32, u32, s32, s32, s64 *, efcRec44P4_t **, s32))efcSalamanderSys->ret0)(
        0, 0, 8, 32, &efcSalamanderLightColor, &efcSalamanderSys->rec[16 * slot[2] + slot[3]].efcRec44P4, 128);
    return 0;
}
#else
INCLUDE_ASM(efcSalamanderInitHit);
#endif

#ifdef NON_MATCHING
/* 25 of 62 words differ: 25 (17 reg-only): structure right (slot copy on fall path, reload in if); s0/s1 hold Sys/Slot swapped and the copy takes a2 (retail v0, sys a2). Pseudocode locals form 30; globals-only form 46 (no copy); slot local for stores 54 */
s32 efcSalamanderHitMain(efcSys_t *sys)
{
    efcSlot_t *slot;
    s32 se;

    efcSalamanderSysCopy = sys;
    efcSalamanderSlotCopy = sys->slotCur;
    slot = sys->slotCur;
    efcSalamanderSlot = sys->slotCur;
    efcSalamanderSys = sys;
    if (slot->frame == 0) {
        efcSalamanderSys->alloc(32);
        efcSalamanderHitPool = efcSalamanderSlot->pool;
        utlPoolInit(efcSalamanderHitPool, 1, 16, efcSalamanderInitHit, efcSalamanderUpdateHit);
        utlPoolAlloc(efcSalamanderHitPool);
        efcSalamanderSys->checkRunningNopCB(efcSalamanderSlot->group, efcSalamanderSlot->index);
        se = 1;
        efcSalamanderSys->playSe(&se);
        slot = efcSalamanderSlot;
    }
    efcSalamanderHitPool = slot->pool;
    utlPoolUpdate(efcSalamanderHitPool);
    return utlPoolCount(efcSalamanderHitPool) != 0;
}
#else
INCLUDE_ASM(efcSalamanderHitMain);
#endif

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
