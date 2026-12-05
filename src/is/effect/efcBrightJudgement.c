#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcBrightJudgement.h"
#include "effect/efcHolySword.h"
#include "effect/efcNirvana.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"
#include "shop/shopSell.h"

static inline void efcBrightJudgementPrepare(void)
{
    void *buf = efcBrightJudgementSlot->pool;
    efcBrightJudgementWork_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcBrightJudgementPools = buf;
    work = efcBrightJudgementWork;
    entry = work->rec;
    work->hitFunc = efcBrightJudgementHitMain;
    work->flag = 0;
    work->count = 0;
    work->countB = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcBrightJudgementSys + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 2 * i;
    } while (++i != 16);
    work->countB = i;
}
static inline s32 efcBrightJudgementFrameIsDue(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}
static inline s32 efcBrightJudgementCheck(void *buf, s16 frame)
{
    efcBrightJudgementWork_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcBrightJudgementPools = buf;
    work = efcBrightJudgementWork;
    entry = work->rec;
    while (i < work->countB) {
        s32 due = efcBrightJudgementFrameIsDue(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcBrightJudgementSys;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcBrightJudgementSys->slotList[hitSlot].index = i;
                }
            }
            efcBrightJudgementWork->count++;
        }
        work = efcBrightJudgementWork;
        ++i;
    }
    return work->count < work->countB;
}

s32 efcSkillBrightJudgement(efcSys_t *sys)
{
    efcBrightJudgementSysCopy = sys;
    efcBrightJudgementSlotCopy = sys->slotCur;
    efcBrightJudgementSys = sys;
    efcBrightJudgementSlot = sys->slotCur;
    if (!efcBrightJudgementSlot->frame) {
        sys->alloc(0);
        efcBrightJudgementPrepare();
    }
    return efcBrightJudgementCheck(efcBrightJudgementSlot->pool, efcBrightJudgementSlot->frame);
}

INCLUDE_ASM(efcBrightJudgementInitSprite);

s32 efcBrightJudgementInitHit(efcBrightJudgementHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcBrightJudgementSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 1, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcBrightJudgementUpdateHit);
INCLUDE_ASM(efcBrightJudgementHitMain);
INCLUDE_ASM(efcBrightJudgementUpdateSprite);
