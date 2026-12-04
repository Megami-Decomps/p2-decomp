#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/frmForm.h"
#include "contact/comCmd.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcHolySword.h"
#include "effect/efcItemSoma.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"
#include "shop/shopSell.h"

static inline void efcRPrepare_427(void)
{
    void *buf = efcRSlot_427->pool;
    efcRWork427_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcRPools_427 = buf;
    work = efcRWork_427;
    entry = work->rec;
    work->hitFunc = efcRHitMain_427;
    work->flag = 0;
    work->count = 0;
    work->countB = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcRSys_427 + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 2 * i;
    } while (++i != 16);
    work->countB = i;
}
static inline s32 efcRFrameIsDue_427(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}
static inline s32 efcRCheck_427(void *buf, s16 frame)
{
    efcRWork427_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcRPools_427 = buf;
    work = efcRWork_427;
    entry = work->rec;
    while (i < work->countB) {
        s32 due = efcRFrameIsDue_427(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcRSys_427;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcRSys_427->slotList[hitSlot].index = i;
                }
            }
            efcRWork_427->count++;
        }
        work = efcRWork_427;
        ++i;
    }
    return work->count < work->countB;
}

s32 efcSkillR_427(efcSys_t *sys)
{
    efcRSysCopy_427 = sys;
    efcRSlotCopy_427 = sys->slotCur;
    efcRSys_427 = sys;
    efcRSlot_427 = sys->slotCur;
    if (!efcRSlot_427->frame) {
        sys->alloc(0);
        efcRPrepare_427();
    }
    return efcRCheck_427(efcRSlot_427->pool, efcRSlot_427->frame);
}

INCLUDE_ASM(efcRInitModel_427);

s32 efcRUpdateModel_427(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRUpdateModelProcF);
INCLUDE_ASM(efcRHitMainProcB);

s32 efcRHitMain_427(efcSys_t *sys)
{
    efcRHitPools427_t *pools;
    efcSlot_t *slot;
    s32 *frames;
    s32 frame;
    s32 start;
    enum { R427_ELEM_SIZE = 0x20 };

    efcRSysCopy_427 = sys;
    efcRSlotCopy_427 = sys->slotCur;
    efcRSys_427 = sys;
    efcRSlot_427 = sys->slotCur;
    if (efcRSlot_427->frame == 0) {
        sys->alloc(sizeof(*pools));
        pools = efcRSlot_427->pool;
        efcRHitPool_427 = pools;
        utlPoolInit(&pools->model, 1, R427_ELEM_SIZE,
                    (s32 (*)(void *))efcRInitModel_427, (s32 (*)(void *))efcRUpdateModel_427);
        utlPoolInit(&efcRHitPool_427->shard, 4, R427_ELEM_SIZE,
                    (s32 (*)(void *))efcRInitShard_427, (s32 (*)(void *))efcRUpdateShard_427);
        utlPoolInit(&efcRHitPool_427->hit, 1, R427_ELEM_SIZE,
                    (s32 (*)(void *))efcRUpdateModelProcF, (s32 (*)(void *))efcRHitMainProcB);
        efcRSys_427->playSe(NULL);
    }

    slot = efcRSlot_427;
    pools = slot->pool;
    efcRHitPool_427 = pools;
    frames = efcRHitTable_427;
    if (slot->frame == frames[0]) {
        utlPoolAlloc(&pools->model);
    }
    if (efcRSlot_427->frame == frames[1]) {
        utlPoolAlloc(&efcRHitPool_427->hit);
    }
    frame = efcRSlot_427->frame;
    start = frames[0];
    if (frame >= start) {
        if (frame < frames[2]) {
            if (!(frame & 7)) {
                utlPoolAlloc(&efcRHitPool_427->shard);
            }
        }
    }
    utlPoolUpdate(&efcRHitPool_427->model);
    utlPoolUpdate(&efcRHitPool_427->shard);
    utlPoolUpdate(&efcRHitPool_427->hit);
    return utlPoolCount(&efcRHitPool_427->model) ||
           utlPoolCount(&efcRHitPool_427->shard) ||
           utlPoolCount(&efcRHitPool_427->hit);
}

INCLUDE_ASM(efcRInitShard_427);
INCLUDE_ASM(efcREmitParticle_427);
INCLUDE_ASM(efcRUpdateShard_427);

s32 efcRInitSprite_428(efcRInitSprite428Work_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcRSlot_428;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcRUpdateSprite_428);
INCLUDE_ASM(efcSkillR_428);

s32 efcItemTranquilizerInitSprite(efcTranquilizerSprite_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcItemTranquilizerSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcItemTranquilizerUpdateSprite);
INCLUDE_ASM(efcItemTranquilizer);

s32 efcItemEnergyDrinkInitSprite(efcEnergyDrinkSprite_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcItemEnergyDrinkSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcItemEnergyDrinkUpdateSprite);
INCLUDE_ASM(efcItemEnergyDrink);

s32 efcItemOhnusaInitSprite(efcOhnusaSprite_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcItemOhnusaSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcItemOhnusaUpdateSprite);
INCLUDE_ASM(efcItemOhnusa);
INCLUDE_ASM(efcItemMiracleSodaDrawTarget);
INCLUDE_ASM(efcItemMiracleSodaInitTarget);
INCLUDE_ASM(efcItemMiracleSoda);
INCLUDE_ASM(efcItemMiracleSodaUpdateTarget);
INCLUDE_ASM(efcItemSoma);
INCLUDE_ASM(efcItemSomaDrawTarget);
INCLUDE_ASM(efcItemSomaInitTarget);
INCLUDE_ASM(efcItemSomaHitMain);
INCLUDE_ASM(efcItemSomaUpdateTarget);
INCLUDE_ASM(efcItemMuscleDrinkInitModel);
INCLUDE_ASM(efcItemMuscleDrink);
INCLUDE_ASM(efcItemMuscleDrinkUpdateModel);
INCLUDE_ASM(efcItemBacchusDrinkInitModel);
INCLUDE_ASM(efcItemBacchusDrink);
INCLUDE_ASM(efcItemBacchusDrinkUpdateModel);
INCLUDE_ASM(efcItemSpiritRibInitModel);
INCLUDE_ASM(efcItemSpiritRib);
INCLUDE_ASM(efcItemSpiritRibUpdateModel);
