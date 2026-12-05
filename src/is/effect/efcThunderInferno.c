#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcThunderInferno.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"

static inline void efcThunderInfernoPrepare(void)
{
    void *buf = efcThunderInfernoSlotCur->pool;
    efcThunderInfernoWork_t *work;
    efcThunderInferno_t *entry;
    const s8 *units;
    s32 i;

    efcThunderInfernoPool = buf;
    work = efcThunderInfernoWork;
    entry = work->valueC;
    work->hitFunc = efcThunderInfernoHitMain;
    work->flag = 0;
    work->count = 0;
    work->countB = 0;
    for (i = 0; i < 16; i++) {
        entry[i].cancelIndex = -1;
    }
    units = (const s8 *)efcThunderInfernoSpriteSys + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->cancelIndex = 2 * i;
    } while (++i != 16);
    work->countB = i;
}
static inline s32 efcThunderInfernoFrameIsDue(const efcThunderInferno_t *entry, const s16 *current)
{
    return entry->cancelIndex == *current;
}
static inline s32 efcThunderInfernoCheck(void *buf, s16 frame)
{
    efcThunderInfernoWork_t *work;
    efcThunderInferno_t *entry;
    s32 i = 0;

    efcThunderInfernoPool = buf;
    work = efcThunderInfernoWork;
    entry = work->valueC;
    while (i < work->countB) {
        s32 due = efcThunderInfernoFrameIsDue(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcThunderInfernoSpriteSys;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcThunderInfernoSpriteSys->slotList[hitSlot].index = i;
                }
            }
            efcThunderInfernoWork->count++;
        }
        work = efcThunderInfernoWork;
        ++i;
    }
    return work->count < work->countB;
}

s32 efcSkillThunderInferno(efcSys_t *sys)
{
    efcThunderInfernoSys = sys;
    efcThunderInfernoMainSlotCur = sys->slotCur;
    efcThunderInfernoSpriteSys = sys;
    efcThunderInfernoSlotCur = sys->slotCur;
    if (!efcThunderInfernoSlotCur->frame) {
        sys->alloc(4);
        efcThunderInfernoPrepare();
    }
    return efcThunderInfernoCheck(efcThunderInfernoSlotCur->pool, efcThunderInfernoSlotCur->frame);
}

INCLUDE_ASM(efcThunderInfernoInitSprite);
INCLUDE_ASM(efcThunderInfernoInitHit);

s32 efcThunderInfernoUpdateHit(efcObj_t *a1)
{
    sprObj_t *obj = &fldCharaSprPool->obj[a1->sprObjB];
    s32 ret;

    if (obj->sprObjCreateState == 0 || obj->sprObjCreateState == 3) {
        sprObjFree(a1->sprObjB);
        ret = -1;
    } else {
        efcThunderInfernoSpriteSys->checkRunningNop(obj, &(efcThunderInfernoSpriteSys->rec[a1->slot->group] + a1->slot->index)->efcRec44P4, 0);
        obj->y -= 72;
        ret = 0;
    }
    return ret;
}

INCLUDE_ASM(efcThunderInfernoHitMain);
INCLUDE_ASM(efcThunderInfernoUpdateSprite);
