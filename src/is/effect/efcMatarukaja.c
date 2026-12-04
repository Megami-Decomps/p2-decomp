#include "common.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcGry.h"
#include "effect/efcHolySword.h"
#include "effect/efcMatarukaja.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"

static inline void efcMatarukajaPrepare(void)
{
    void *buf = efcMatarukajaSlot->pool;
    efcMatarukajaWork_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcMatarukajaPools = buf;
    work = efcMatarukajaWork;
    entry = work->rec;
    work->hitFunc = efcMatarukajaLoadImage;
    work->flag = 0;
    work->count = 0;
    work->countB = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcMatarukajaSys + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 0;
    } while (++i != 16);
    work->countB = i;
}
static inline s32 efcMatarukajaFrameIsDue(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}
static inline s32 efcMatarukajaCheck(void *buf, s16 frame)
{
    efcMatarukajaWork_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcMatarukajaPools = buf;
    work = efcMatarukajaWork;
    entry = work->rec;
    while (i < work->countB) {
        s32 due = efcMatarukajaFrameIsDue(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcMatarukajaSys;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcMatarukajaSys->slotList[hitSlot].index = i;
                }
            }
            efcMatarukajaWork->count++;
        }
        work = efcMatarukajaWork;
        ++i;
    }
    return work->count < work->countB;
}

s32 efcSkillMatarukaja(efcSys_t *sys)
{
    efcMatarukajaSysCopy = sys;
    efcMatarukajaSlotCopy = sys->slotCur;
    efcMatarukajaSys = sys;
    efcMatarukajaSlot = sys->slotCur;
    if (!efcMatarukajaSlot->frame) {
        sys->alloc(0);
        efcMatarukajaPrepare();
    }
    return efcMatarukajaCheck(efcMatarukajaSlot->pool, efcMatarukajaSlot->frame);
}

INCLUDE_ASM(efcMatarukajaLoadImage);
