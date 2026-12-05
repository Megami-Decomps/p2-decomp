#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcDarkThunder.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"
#include "shop/shopSell.h"

static inline void efcDarkThunderInfernoPrepare(void)
{
    void *buf = efcDarkThunderInfernoSlot->pool;
    efcDarkThunderInferno_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcDarkThunderInfernoPools = buf;
    work = efcDarkThunderInfernoWork;
    entry = work->rec;
    work->hitFunc = efcDarkThunderInfernoHitMain;
    work->flag = 0;
    work->count = 0;
    work->targetCount = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcDarkThunderInfernoSys + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 2 * i;
    } while (++i != 16);
    work->targetCount = i;
}
static inline s32 efcDarkThunderInfernoFrameIsDue(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}
static inline s32 efcDarkThunderInfernoCheck(void *buf, s16 frame)
{
    efcDarkThunderInferno_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcDarkThunderInfernoPools = buf;
    work = efcDarkThunderInfernoWork;
    entry = work->rec;
    while (i < work->targetCount) {
        s32 due = efcDarkThunderInfernoFrameIsDue(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcDarkThunderInfernoSys;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcDarkThunderInfernoSys->slotList[hitSlot].index = i;
                }
            }
            efcDarkThunderInfernoWork->count++;
        }
        work = efcDarkThunderInfernoWork;
        ++i;
    }
    return work->count < work->targetCount;
}

s32 efcSkillDarkThunderInferno(efcSys_t *sys)
{
    efcDarkThunderInfernoSysCopy = sys;
    efcDarkThunderInfernoSlotCopy = sys->slotCur;
    efcDarkThunderInfernoSys = sys;
    efcDarkThunderInfernoSlot = sys->slotCur;
    if (!efcDarkThunderInfernoSlot->frame) {
        sys->alloc(4);
        efcDarkThunderInfernoPrepare();
    }
    return efcDarkThunderInfernoCheck(efcDarkThunderInfernoSlot->pool, efcDarkThunderInfernoSlot->frame);
}

INCLUDE_ASM(efcDarkThunderInfernoInitSprite);

s32 efcDarkThunderInfernoInitHit(efcDarkThunderInfernoHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcDarkThunderInfernoSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 1, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcDarkThunderInfernoUpdateHit);
INCLUDE_ASM(efcDarkThunderInfernoHitMain);
INCLUDE_ASM(efcDarkThunderInfernoUpdateSprite);
INCLUDE_ASM(efcSkillDarkMalaques);
INCLUDE_ASM(efcDarkMalaquesInitHit);
INCLUDE_ASM(efcDarkMalaquesHitMain);
INCLUDE_ASM(efcDarkMalaquesUpdateHit);
INCLUDE_ASM(efcFaerieWindInitSprite);
INCLUDE_ASM(efcFaerieWindInitShard);
INCLUDE_ASM(efcFaerieWindUpdateShard);
INCLUDE_ASM(efcSkillFaerieWind);
INCLUDE_ASM(efcFaerieWindUpdateSprite);

s32 efcUnseasonableBloomInitModel(efcBloomModel_t *a1)
{
    efcSlot_t *slot = efcUnseasonableBloomSlot;
    efcSys_t *sys = efcUnseasonableBloomSys;
    s32 tpage = ((slot->tpageY & 0x100) >> 4) | ((slot->tpageX >> 6) & 0xF) | ((slot->tpageY & 0x200) << 2);
    s16 clut = (slot->clutY << 6) | ((slot->clutX >> 4) & 0x3F);
    s16 index;

    a1->slot = slot;
    index = btlDebugFuncTableProcId0(slot->valueB, slot->ptrC, tpage | 0xC0, clut, &sys->rec[0][0].efcRec44S24.p4, 0);
    a1->scale = index;
    btlCheckEffectSlotUsedSet(index);
    a1->sprObj = 4096;
    return 0;
}

INCLUDE_ASM(efcSkillUnseasonableBloom);

s32 efcUnseasonableBloomInitHit(efcObj_t *obj)
{
  efcSlot_t *v1;
  efcSys_t *v2;

  v1 = efcUnseasonableBloomSlot;
  v2 = efcUnseasonableBloomSys;
  obj->slot = efcUnseasonableBloomSlot;
  v2->checkRunningNopCB(v1->group, v1->index);
  return 0;
}

s32 efcUnseasonableBloomUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcUnseasonableBloomHitMain);
INCLUDE_ASM(efcUnseasonableBloomUpdateModel);
INCLUDE_ASM(efcFloralProfusionInitModel);
INCLUDE_ASM(efcSkillFloralProfusion);

s32 efcFloralProfusionInitHit(efcFloralProfusionHit_t *a1)
{
  efcSlot_t *v1;
  efcSys_t *v2;

  v1 = efcFloralProfusionSlot;
  v2 = efcFloralProfusionSys;
  a1->slot = efcFloralProfusionSlot;
  v2->checkRunningNopCB(v1->group, v1->index);
  return 0;
}

s32 efcFloralProfusionUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcFloralProfusionHitMain);
INCLUDE_ASM(efcFloralProfusionUpdateModel);
INCLUDE_ASM(efcRInitModel_163);
INCLUDE_ASM(efcSkillR_163);
INCLUDE_ASM(efcRInitTrail_163);
INCLUDE_ASM(efcRUpdateTrail_163);
INCLUDE_ASM(efcRInitHit_163);
INCLUDE_ASM(efcRHitMain_163);
INCLUDE_ASM(efcRUpdateHit_163);
INCLUDE_ASM(efcRUpdateModel_163);
INCLUDE_ASM(efcRInitModel_164);

s32 efcRUpdateModel_164(efcRUpdateModel164Work_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillR_164);

s32 efcRInitHit_164(efcObj_t *obj)
{
  efcSlot_t *v1;
  efcSys_t *v2;

  v1 = efcRSlot_164;
  v2 = efcRSys_164;
  obj->slot = efcRSlot_164;
  v2->checkRunningNopCB(v1->group, v1->index);
  return 0;
}

s32 efcRUpdateHit_164(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcRHitMain_164);
INCLUDE_ASM(efcSkillRDraw);
INCLUDE_ASM(efcSkillRCalc);
