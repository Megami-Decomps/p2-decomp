#include "common.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcGry.h"
#include "effect/efcHolySword.h"
#include "effect/efcMarakukaja.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"

static inline void efcMarakukajaPrepare(void)
{
    void *buf = efcMarakukajaSlot->pool;
    efcMarakukajaWork_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcMarakukajaPools = buf;
    work = efcMarakukajaWork;
    entry = work->rec;
    work->hitFunc = efcMarakukajaLoadImage;
    work->flag = 0;
    work->count = 0;
    work->countB = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcMarakukajaSys + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 0;
    } while (++i != 16);
    work->countB = i;
}
static inline s32 efcMarakukajaFrameIsDue(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}
static inline s32 efcMarakukajaCheck(void *buf, s16 frame)
{
    efcMarakukajaWork_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcMarakukajaPools = buf;
    work = efcMarakukajaWork;
    entry = work->rec;
    while (i < work->countB) {
        s32 due = efcMarakukajaFrameIsDue(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcMarakukajaSys;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcMarakukajaSys->slotList[hitSlot].index = i;
                }
            }
            efcMarakukajaWork->count++;
        }
        work = efcMarakukajaWork;
        ++i;
    }
    return work->count < work->countB;
}

s32 efcSkillMarakukaja(efcSys_t *sys)
{
    efcMarakukajaSysCopy = sys;
    efcMarakukajaSlotCopy = sys->slotCur;
    efcMarakukajaSys = sys;
    efcMarakukajaSlot = sys->slotCur;
    if (!efcMarakukajaSlot->frame) {
        sys->alloc(0);
        efcMarakukajaPrepare();
    }
    return efcMarakukajaCheck(efcMarakukajaSlot->pool, efcMarakukajaSlot->frame);
}

INCLUDE_ASM(efcMarakukajaLoadImage);
