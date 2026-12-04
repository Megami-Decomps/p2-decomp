#include "common.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcHolySword.h"
#include "effect/efcMediamai.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"

static inline void efcMediamaiPrepare(void)
{
    void *buf = efcMediamaiSlot->pool;
    efcMediamaiWork_t *work;
    efcSkillMediamaiWork_t *entry;
    const s8 *units;
    s32 i;

    efcMediamaiPools = buf;
    work = efcMediamaiWork;
    entry = work->valueC;
    work->hitFunc = efcMediamaiHitMain;
    work->flag = 0;
    work->count = 0;
    work->countB = 0;
    for (i = 0; i < 16; i++) {
        entry[i].cancelIndex = -1;
    }
    units = (const s8 *)efcMediamaiSys + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->cancelIndex = 2 * i;
    } while (++i != 16);
    work->countB = i;
}
static inline s32 efcMediamaiFrameIsDue(const efcSkillMediamaiWork_t *entry, const s16 *current)
{
    return entry->cancelIndex == *current;
}
static inline s32 efcMediamaiCheck(void *buf, s16 frame)
{
    efcMediamaiWork_t *work;
    efcSkillMediamaiWork_t *entry;
    s32 i = 0;

    efcMediamaiPools = buf;
    work = efcMediamaiWork;
    entry = work->valueC;
    while (i < work->countB) {
        s32 due = efcMediamaiFrameIsDue(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcMediamaiSys;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcMediamaiSys->slotList[hitSlot].index = i;
                }
            }
            efcMediamaiWork->count++;
        }
        work = efcMediamaiWork;
        ++i;
    }
    return work->count < work->countB;
}

s32 efcSkillMediamai(efcSys_t *sys)
{
    efcMediamaiSysCopy = sys;
    efcMediamaiSlotCopy = sys->slotCur;
    efcMediamaiSys = sys;
    efcMediamaiSlot = sys->slotCur;
    if (!efcMediamaiSlot->frame) {
        sys->alloc(0);
        efcMediamaiPrepare();
    }
    return efcMediamaiCheck(efcMediamaiSlot->pool, efcMediamaiSlot->frame);
}

INCLUDE_ASM(efcMediamaiDrawTarget);
INCLUDE_ASM(efcMediamaiInitTarget);
INCLUDE_ASM(efcMediamaiHitMain);
INCLUDE_ASM(efcMediamaiUpdateTarget);
