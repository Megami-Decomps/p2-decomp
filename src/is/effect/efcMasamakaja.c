#include "common.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcGry.h"
#include "effect/efcHolySword.h"
#include "effect/efcMasamakaja.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"

static inline void efcMasamakajaPrepare(void)
{
    void *buf = efcMasamakajaSlot->pool;
    efcMasamakajaWork_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcMasamakajaPools = buf;
    work = efcMasamakajaWork;
    entry = work->rec;
    work->hitFunc = efcMasamakajaLoadImage;
    work->flag = 0;
    work->count = 0;
    work->countB = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcMasamakajaSys + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 0;
    } while (++i != 16);
    work->countB = i;
}
static inline s32 efcMasamakajaFrameIsDue(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}
static inline s32 efcMasamakajaCheck(void *buf, s16 frame)
{
    efcMasamakajaWork_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcMasamakajaPools = buf;
    work = efcMasamakajaWork;
    entry = work->rec;
    while (i < work->countB) {
        s32 due = efcMasamakajaFrameIsDue(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcMasamakajaSys;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcMasamakajaSys->slotList[hitSlot].index = i;
                }
            }
            efcMasamakajaWork->count++;
        }
        work = efcMasamakajaWork;
        ++i;
    }
    return work->count < work->countB;
}

s32 efcSkillMasamakaja(efcSys_t *sys)
{
    efcMasamakajaSysCopy = sys;
    efcMasamakajaSlotCopy = sys->slotCur;
    efcMasamakajaSys = sys;
    efcMasamakajaSlot = sys->slotCur;
    if (!efcMasamakajaSlot->frame) {
        sys->alloc(0);
        efcMasamakajaPrepare();
    }
    return efcMasamakajaCheck(efcMasamakajaSlot->pool, efcMasamakajaSlot->frame);
}

INCLUDE_ASM(efcMasamakajaLoadImage);
