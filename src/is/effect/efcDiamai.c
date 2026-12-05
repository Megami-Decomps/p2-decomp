#include "common.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcDiamai.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"

static inline void efcDiamaiPrepare(void)
{
    void *buf = efcDiamaiSlot->pool;
    efcDiamaiWork_t *work;
    efcSkillDiamaiWork_t *entry;
    const s8 *units;
    s32 i;

    efcDiamaiPools = buf;
    work = efcDiamaiWork;
    entry = work->valueC;
    work->hitFunc = efcDiamaiHitMain;
    work->flag = 0;
    work->count = 0;
    work->countB = 0;
    for (i = 0; i < 16; i++) {
        entry[i].cancelIndex = -1;
    }
    units = (const s8 *)efcDiamaiSys + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->cancelIndex = 2 * i;
    } while (++i != 16);
    work->countB = i;
}
static inline s32 efcDiamaiFrameIsDue(const efcSkillDiamaiWork_t *entry, const s16 *current)
{
    return entry->cancelIndex == *current;
}
static inline s32 efcDiamaiCheck(void *buf, s16 frame)
{
    efcDiamaiWork_t *work;
    efcSkillDiamaiWork_t *entry;
    s32 i = 0;

    efcDiamaiPools = buf;
    work = efcDiamaiWork;
    entry = work->valueC;
    while (i < work->countB) {
        s32 due = efcDiamaiFrameIsDue(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcDiamaiSys;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcDiamaiSys->slotList[hitSlot].index = i;
                }
            }
            efcDiamaiWork->count++;
        }
        work = efcDiamaiWork;
        ++i;
    }
    return work->count < work->countB;
}

s32 efcSkillDiamai(efcSys_t *sys)
{
    efcDiamaiSysCopy = sys;
    efcDiamaiSlotCopy = sys->slotCur;
    efcDiamaiSys = sys;
    efcDiamaiSlot = sys->slotCur;
    if (!efcDiamaiSlot->frame) {
        sys->alloc(0);
        efcDiamaiPrepare();
    }
    return efcDiamaiCheck(efcDiamaiSlot->pool, efcDiamaiSlot->frame);
}

INCLUDE_ASM(efcDiamaiDrawTarget);
INCLUDE_ASM(efcDiamaiInitTarget);
INCLUDE_ASM(efcDiamaiHitMain);
INCLUDE_ASM(efcDiamaiUpdateTarget);
