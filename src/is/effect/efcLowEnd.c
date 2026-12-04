#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcLowEnd.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"
#include "shop/shopSell.h"

#ifdef NON_MATCHING
/* loop and allocation delay slots, register allocation (92 words differ, 24 register-only) */
s32 efcSkillAllOne(efcSys_t *sys)
{
    efcSlot_t *slot;
    efcTargetList_t *list;
    efcTargetRec_t *rec;
    efcSys_t *active;
    efcRec44_t *target;
    s16 frame;
    s16 count;
    s32 i;
    s32 offset;
    s32 slotIndex;

    efcAllOneSysCopy = sys;
    efcAllOneSlotCopy = sys->slotCur;
    efcAllOneSys = sys;
    efcAllOneSlot = sys->slotCur;
    if (__builtin_expect(efcAllOneSlot->frame == 0, 0))
        goto initialize;

update:
    slot = efcAllOneSlot;
    efcAllOneWork = slot->pool;
    list = efcAllOneTargetList;
    count = list->count;
    frame = slot->frame;
    rec = list->rec;
    if (count > 0) {
        i = 0;
        offset = 0;
        do {
            s16 hitFrame = rec++->frame;
            if ((s32)frame == hitFrame) {
                active = efcAllOneSys;
                target = (efcRec44_t *)((u8 *)active + offset + __builtin_offsetof(efcSys_t, rec[2]));
                if (target->unit != -1) {
                    if (__builtin_expect(list->mode == 0, 0))
                        goto allocate;
                    if (__builtin_expect(target->mode != 0, 0))
                        goto allocate;
                }
finishedHit:
                ++efcAllOneTargetList->done;
                list = efcAllOneTargetList;
nextHit:
                count = list->count;
            } else {
                list = efcAllOneTargetList;
                count = list->count;
            }
            offset += sizeof(efcRec44_t);
        } while (++i < count);
    }
    return list->done < count;

allocate:
    slotIndex = active->initPoolsProcB(0, list->sub);
    if (slotIndex == -1)
        goto finishedHit;
    efcAllOneSys->slotList[slotIndex].index = i;
    ++efcAllOneTargetList->done;
    list = efcAllOneTargetList;
    goto nextHit;

initialize:
    {
        efcTargetRec_t *entry;

        sys->alloc(4);
        list = efcAllOneTargetList;
        efcAllOneWork = efcAllOneSlot->pool;
        rec = list->rec;
        list->sub = efcAllOneHitMain;
        list->mode = 0;
        list->done = 0;
        list->count = 0;
        i = 0;
        entry = rec;
        do {
            ++i;
            entry++->frame = -1;
        } while (i != 16);
        target = efcAllOneSys->rec[2];
        i = 0;
        do {
            s16 hitFrame = i * 2;
            if (target++->unit == -1)
                break;
            i++;
            rec++->frame = hitFrame;
        } while (i != 16);
        list->count = i;
        goto update;
    }
}
#else
INCLUDE_ASM(efcSkillAllOne);
#endif

INCLUDE_ASM(efcAllOneDrawSprite);
INCLUDE_ASM(efcAllOneInitHit);
INCLUDE_ASM(efcAllOneHitMain);
INCLUDE_ASM(efcAllOneUpdateHit);
INCLUDE_ASM(efcLowEndBreakerInitCaster);
INCLUDE_ASM(efcSkillLowEndBreaker);

s32 efcLowEndBreakerInitHit(efcLowEndBreakerInitHitWork_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcLowEndBreakerSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 1, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcLowEndBreakerUpdateHit);
INCLUDE_ASM(efcLowEndBreakerInitImpact);
INCLUDE_ASM(efcLowEndBreakerUpdateImpact);
INCLUDE_ASM(efcLowEndBreakerHitMain);
INCLUDE_ASM(efcLowEndBreakerUpdateCaster);
INCLUDE_ASM(efcHighEndCrusherInitCaster);
INCLUDE_ASM(efcSkillHighEndCrusher);

s32 efcHighEndCrusherInitHit(efcHighEndCrusherInitHitWork_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcHighEndCrusherSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 1, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcHighEndCrusherUpdateHit);
INCLUDE_ASM(efcHighEndCrusherInitImpact);
INCLUDE_ASM(efcHighEndCrusherUpdateImpact);
INCLUDE_ASM(efcHighEndCrusherHitMain);
INCLUDE_ASM(efcHighEndCrusherUpdateCaster);
INCLUDE_ASM(efcDeathsRouletteDrawSprite);
INCLUDE_ASM(efcDeathsRouletteInitWheel);
INCLUDE_ASM(efcDeathsRouletteUpdateWheel);
INCLUDE_ASM(efcDeathsRouletteInitDeath);
INCLUDE_ASM(efcDeathsRouletteUpdateDeath);
INCLUDE_ASM(efcSkillDeathsRoulette);
