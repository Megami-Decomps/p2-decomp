#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "debug/dbgHit.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcGeisteblitz.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"
#include "shop/shopSell.h"

static inline void efcRPrepare_156(void)
{
    void *buf = efcRSlot_156->pool;
    efcSkillRWork_156P_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcRPools_156 = buf;
    work = efcSkillRWork_156;
    entry = work->rec;
    work->hitFunc = efcRHitMain_156;
    work->flag = 0;
    work->count = 0;
    work->targetCount = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcRSys_156 + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 2 * i;
    } while (++i != 16);
    work->targetCount = i;
}
static inline s32 efcRFrameIsDue_156(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}
static inline s32 efcRCheck_156(void *buf, s16 frame)
{
    efcSkillRWork_156P_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcRPools_156 = buf;
    work = efcSkillRWork_156;
    entry = work->rec;
    while (i < work->targetCount) {
        s32 due = efcRFrameIsDue_156(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcRSys_156;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcRSys_156->slotList[hitSlot].index = i;
                }
            }
            efcSkillRWork_156->count++;
        }
        work = efcSkillRWork_156;
        ++i;
    }
    return work->count < work->targetCount;
}

s32 efcSkillR_156(efcSys_t *sys)
{
    efcRSysCopy_156 = sys;
    efcRSlotCopy_156 = sys->slotCur;
    efcRSys_156 = sys;
    efcRSlot_156 = sys->slotCur;
    if (!efcRSlot_156->frame) {
        sys->alloc(4);
        efcRPrepare_156();
    }
    return efcRCheck_156(efcRSlot_156->pool, efcRSlot_156->frame);
}

INCLUDE_ASM(efcRDrawTarget_156);
INCLUDE_ASM(efcRInitModel_156);
INCLUDE_ASM(efcRInitTarget_156);
INCLUDE_ASM(efcRUpdateTarget_156);
INCLUDE_ASM(efcRHitMain_156);
INCLUDE_ASM(efcRUpdateModel_156);
INCLUDE_ASM(efcGeisteblitzInitSprite);
INCLUDE_ASM(efcSkillGeisteblitz);
INCLUDE_ASM(efcGeisteblitzInitHit);

s32 efcGeisteblitzHitMain(efcSys_t *sys)
{
    efcSlot_t *slot;
    s32 *cursor;
    s32 *end;

    slot = sys->slotCur;
    efcGeisteblitzSysCopy = sys;
    efcGeisteblitzSlotCopy = slot;
    efcGeisteblitzSys = sys;
    efcGeisteblitzSlot = slot;
    if (slot->frame == 0) {
        sys->alloc(88);
        efcGeisteblitzHitPool = efcGeisteblitzSlot->pool;
        utlPoolInit(efcGeisteblitzHitPool, 3, 24, efcGeisteblitzInitHit, efcGeisteblitzUpdateHit);
        efcGeisteblitzSys->playSe(0);
    }
    cursor = efcGeisteblitzHitTable;
    efcGeisteblitzHitPool = efcGeisteblitzSlot->pool;
    end = efcGeisteblitzHitTable + 3;
    do {
        if (efcGeisteblitzSlot->frame == *cursor) {
            utlPoolAlloc(efcGeisteblitzHitPool);
        }
    } while (++cursor != end);
    utlPoolUpdate(efcGeisteblitzHitPool);
    return utlPoolCount(efcGeisteblitzHitPool) != 0;
}

INCLUDE_ASM(efcGeisteblitzEmitParticle);
INCLUDE_ASM(efcGeisteblitzUpdateHit);
INCLUDE_ASM(efcGeisteblitzUpdateSprite);
