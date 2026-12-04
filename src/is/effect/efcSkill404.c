#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSkill404.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"

static inline void efcRPrepare_404(void)
{
    void *buf = efcRSlot_404->pool;
    efcRWork404_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcRPools_404 = buf;
    work = efcRWork_404;
    entry = work->rec;
    work->hitFunc = efcRHitMain_404;
    work->flag = 0;
    work->count = 0;
    work->countB = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcRSys_404 + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 2 * i;
    } while (++i != 16);
    work->countB = i;
}
static inline s32 efcRFrameIsDue_404(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}
static inline s32 efcRCheck_404(void *buf, s16 frame)
{
    efcRWork404_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcRPools_404 = buf;
    work = efcRWork_404;
    entry = work->rec;
    while (i < work->countB) {
        s32 due = efcRFrameIsDue_404(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcRSys_404;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcRSys_404->slotList[hitSlot].index = i;
                }
            }
            efcRWork_404->count++;
        }
        work = efcRWork_404;
        ++i;
    }
    return work->count < work->countB;
}

s32 efcSkillR_404(efcSys_t *sys)
{
    efcRSysCopy_404 = sys;
    efcRSlotCopy_404 = sys->slotCur;
    efcRSys_404 = sys;
    efcRSlot_404 = sys->slotCur;
    if (!efcRSlot_404->frame) {
        sys->alloc(0);
        efcRPrepare_404();
    }
    return efcRCheck_404(efcRSlot_404->pool, efcRSlot_404->frame);
}

INCLUDE_ASM(efcRInitModel_404);

s32 efcRUpdateModel_404(efcRInitModel404Work_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRHitMain_404);
INCLUDE_ASM(efcRDrawTarget_405);
INCLUDE_ASM(efcRInitTarget_405);
INCLUDE_ASM(efcSkillR_405);
INCLUDE_ASM(efcRUpdateTarget_405);
