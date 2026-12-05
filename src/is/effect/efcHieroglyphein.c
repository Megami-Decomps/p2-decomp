#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAlphaBlaster.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcHieroglyphein.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"
#include "shop/shopSell.h"

static inline void efcHieroglypheinPrepare(void)
{
    void *buf = efcHieroglypheinSlot->pool;
    efcHieroglyphein_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcHieroglypheinPools = buf;
    work = efcHieroglypheinWork;
    entry = work->rec;
    work->hitFunc = efcHieroglypheinHitMain;
    work->flag = 0;
    work->count = 0;
    work->targetCount = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcHieroglypheinSys + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 2 * i;
    } while (++i != 16);
    work->targetCount = i;
}
static inline s32 efcHieroglypheinFrameIsDue(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}
static inline s32 efcHieroglypheinCheck(void *buf, s16 frame)
{
    efcHieroglyphein_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcHieroglypheinPools = buf;
    work = efcHieroglypheinWork;
    entry = work->rec;
    while (i < work->targetCount) {
        s32 due = efcHieroglypheinFrameIsDue(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcHieroglypheinSys;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcHieroglypheinSys->slotList[hitSlot].index = i;
                }
            }
            efcHieroglypheinWork->count++;
        }
        work = efcHieroglypheinWork;
        ++i;
    }
    return work->count < work->targetCount;
}

s32 efcSkillHieroglyphein(efcSys_t *sys)
{
    efcHieroglypheinSysCopy = sys;
    efcHieroglypheinSlotCopy = sys->slotCur;
    efcHieroglypheinSys = sys;
    efcHieroglypheinSlot = sys->slotCur;
    if (!efcHieroglypheinSlot->frame) {
        sys->alloc(0);
        efcHieroglypheinPrepare();
    }
    return efcHieroglypheinCheck(efcHieroglypheinSlot->pool, efcHieroglypheinSlot->frame);
}

s32 efcHieroglypheinInitHit(efcHieroglypheinHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcHieroglypheinSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcHieroglypheinHitMain);
INCLUDE_ASM(efcHieroglypheinUpdateHit);
