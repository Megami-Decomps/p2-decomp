#include "common.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcGry.h"
#include "effect/efcHolySword.h"
#include "effect/efcMamakakaja.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"

static inline void efcMamakakajaPrepare(void)
{
    void *buf = efcMamakakajaSlot->pool;
    efcMamakakajaWork_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcMamakakajaPools = buf;
    work = efcMamakakajaWork;
    entry = work->rec;
    work->hitFunc = efcMamakakajaLoadImage;
    work->flag = 0;
    work->count = 0;
    work->countB = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcMamakakajaSys + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 0;
    } while (++i != 16);
    work->countB = i;
}
static inline s32 efcMamakakajaFrameIsDue(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}
static inline s32 efcMamakakajaCheck(void *buf, s16 frame)
{
    efcMamakakajaWork_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcMamakakajaPools = buf;
    work = efcMamakakajaWork;
    entry = work->rec;
    while (i < work->countB) {
        s32 due = efcMamakakajaFrameIsDue(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcMamakakajaSys;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcMamakakajaSys->slotList[hitSlot].index = i;
                }
            }
            efcMamakakajaWork->count++;
        }
        work = efcMamakakajaWork;
        ++i;
    }
    return work->count < work->countB;
}

s32 efcSkillMamakakaja(efcSys_t *sys)
{
    efcMamakakajaSysCopy = sys;
    efcMamakakajaSlotCopy = sys->slotCur;
    efcMamakakajaSys = sys;
    efcMamakakajaSlot = sys->slotCur;
    if (!efcMamakakajaSlot->frame) {
        sys->alloc(0);
        efcMamakakajaPrepare();
    }
    return efcMamakakajaCheck(efcMamakakajaSlot->pool, efcMamakakajaSlot->frame);
}

INCLUDE_ASM(efcMamakakajaLoadImage);
