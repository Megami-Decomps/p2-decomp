#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/frmForm.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcGnome.h"
#include "effect/efcGry.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "field/fldMain.h"
#include "menu/menuCommon.h"
#include "title/ttlScreen.h"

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

s32 efcSalamanderInitHit(efcSalamanderHit_t *hit)
{
    efcSlot_t *slot = efcSalamanderSlot;
    efcSys_t *sys;
    s16 sprite;

    hit->slot = slot;
    sprite = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    hit->valueB = sprite;
    sprObjSetAnim(sprite, 1, 0);
    slot = hit->slot;
    hit->scale = 4096;
    sys = efcSalamanderSys;
    sys->ret0(0, 0, 8, 32, efcSalamanderLightColor,
        &(sys->rec[slot->group] + slot->index)->efcRec44P4, 128);
    return 0;
}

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
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 1, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcSylphUpdateHit);
INCLUDE_ASM(efcSylphInitBlade);
INCLUDE_ASM(efcSylphUpdateBlade);

s32 efcSylphHitMain(efcSys_t *sys)
{
    efcSylphHitPools_t *pools;
    s32 frame;
    s32 *frames;

    efcSylphSysCopy = sys;
    efcSylphSlotCopy = sys->slotCur;
    efcSylphSys = sys;
    efcSylphSlot = sys->slotCur;
    if (efcSylphSlot->frame == 0) {
        s32 se;

        sys->alloc(sizeof(*pools));
        pools = efcSylphSlot->pool;
        efcSylphHitPools = pools;
        utlPoolInit(&pools->hit, 1, 24,
                    (s32 (*)(void *))efcSylphInitHit, (s32 (*)(void *))efcSylphUpdateHit);
        utlPoolInit(&efcSylphHitPools->blade, 16, sizeof(efcSylphBlade_t),
                    (s32 (*)(void *))efcSylphInitBlade, (s32 (*)(void *))efcSylphUpdateBlade);
        efcSylphSys->checkRunningNopCB(efcSylphSlot->group, efcSylphSlot->index);
        se = 1;
        efcSylphSys->playSe(&se);
    }
    pools = efcSylphSlot->pool;
    efcSylphHitPools = pools;
    if (efcSylphSlot->frame == efcSylphHitFrames[0])
        utlPoolAlloc(&pools->hit);
    frames = efcSylphHitFrames;
    frame = efcSylphSlot->frame;
    if (frame >= frames[1] && frame < frames[2]) {
        s32 remaining = 3;

        if ((frame ^ 1) & 1) {
            do {
                --remaining;
                utlPoolAlloc(&efcSylphHitPools->blade);
            } while (remaining != 0);
        }
    }
    utlPoolUpdate(&efcSylphHitPools->hit);
    utlPoolUpdate(&efcSylphHitPools->blade);
    return utlPoolCount(&efcSylphHitPools->hit) || utlPoolCount(&efcSylphHitPools->blade);
}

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

#ifdef NON_MATCHING
/* 3 aligned diffs: extra slot reload before the rock frame range and a different slot register */
s32 efcGnomeHitMain(efcSys_t *sys)
{
    enum { ELEM_SIZE = 24 };
    efcGnomeHitPools_t *pools;
    efcSlot_t *slot;
    s32 *frames;
    s32 frame;

    efcGnomeSysCopy = sys;
    efcGnomeSlotCopy = sys->slotCur;
    slot = sys->slotCur;
    efcGnomeSys = sys;
    efcGnomeSlot = sys->slotCur;
    if (slot->frame == 0) {
        s32 se;

        sys->alloc(sizeof(*pools));
        pools = efcGnomeSlot->pool;
        efcGnomeHitPools = pools;
        utlPoolInit(&pools->hit, 1, ELEM_SIZE,
                    (s32 (*)(void *))efcGnomeInitHit, (s32 (*)(void *))efcGnomeUpdateHit);
        utlPoolInit(&efcGnomeHitPools->rock, 16, sizeof(efcGnomeRock_t),
                    (s32 (*)(void *))efcGnomeInitRock, (s32 (*)(void *))efcGnomeUpdateRock);
        se = 1;
        efcGnomeSys->playSe(&se);
        slot = efcGnomeSlot;
    }
    pools = slot->pool;
    efcGnomeHitPools = pools;
    frames = efcGnomeHitFrames;
    if (slot->frame == frames[1])
        utlPoolAlloc(&pools->hit);
    frame = efcGnomeSlot->frame;
    if (frame >= frames[0] && frame < frames[2]) {
        s32 remaining = 3;

        if ((frame ^ 1) & 1) {
            do {
                --remaining;
                utlPoolAlloc(&efcGnomeHitPools->rock);
            } while (remaining != 0);
        }
    }
    utlPoolUpdate(&efcGnomeHitPools->hit);
    utlPoolUpdate(&efcGnomeHitPools->rock);
    return utlPoolCount(&efcGnomeHitPools->hit) || utlPoolCount(&efcGnomeHitPools->rock);
}
#else
INCLUDE_ASM(efcGnomeHitMain);
#endif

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

s32 efcKingFrostInitShard(efcKingFrostShard_t *a1)
{
    efcSlot_t *slot = efcKingFrostSlot;
    s16 rot[3];
    s16 id;

    a1->slot = slot;
    id = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    a1->sprObj = id;
    sprObjSetAnim(id, 2, 0);
    a1->scale = sysRand() % 2048 + 6144;
    rot[0] = 0;
    rot[1] = ((s16)(a1->hdr.serial << 10) + sysRand() % 1024 - 512) & 0xFFF;
    rot[2] = 0;
    efcKingFrostRotateVec(48, 16, rot, &a1->offset);
    return 0;
}

INCLUDE_ASM(efcKingFrostUpdateShard);
INCLUDE_ASM(efcSkillKingFrost);

s32 efcKingFrostInitHit(efcKingFrostHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcKingFrostSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 1, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcKingFrostUpdateHit);

#ifdef NON_MATCHING
/* 27 of 56 words differ: 27, as efcHeartfeltPrayerHitMain: cur variable form gives the move v0,v1 shape; ours hoists lui SlotCopy to the top (v1), pushing slot/frame/sys/cur to a1/a2/a3/t0; store order reversed and SysCopy-before-load tried, no change */
s32 efcKingFrostHitMain(efcSys_t *sys)
{
    efcSlot_t *slot = sys->slotCur;
    s16 frame;
    efcSlot_t *cur;

    efcKingFrostSysCopy = sys;
    frame = slot->frame;
    efcKingFrostSlotCopy = slot;
    cur = slot;
    efcKingFrostSlot = slot;
    efcKingFrostSys = sys;
    if (frame == 0) {
        sys->alloc(32);
        efcKingFrostHitPool = efcKingFrostSlot->pool;
        utlPoolInit(efcKingFrostHitPool, 1, 16, efcKingFrostInitHit, efcKingFrostUpdateHit);
        utlPoolAlloc(efcKingFrostHitPool);
        efcKingFrostSys->checkRunningNopCB(efcKingFrostSlot->group, efcKingFrostSlot->index);
        cur = efcKingFrostSlot;
    }
    efcKingFrostHitPool = cur->pool;
    utlPoolUpdate(efcKingFrostHitPool);
    return utlPoolCount(efcKingFrostHitPool) != 0;
}
#else
INCLUDE_ASM(efcKingFrostHitMain);
#endif
