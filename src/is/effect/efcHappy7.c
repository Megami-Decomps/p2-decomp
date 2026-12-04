#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcHappy7.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"

static inline void efcPanaceasBlessingPrepare(void)
{
    void *buf = efcPanaceasBlessingSlot->pool;
    efcPanaceasBlessingWork_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcPanaceasBlessingPools = buf;
    work = efcPanaceasBlessingWork;
    entry = work->rec;
    work->hitFunc = efcPanaceasBlessingHitMain;
    work->flag = 0;
    work->count = 0;
    work->countB = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcPanaceasBlessingSys + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 2 * i;
    } while (++i != 16);
    work->countB = i;
}
static inline s32 efcPanaceasBlessingFrameIsDue(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}
static inline s32 efcPanaceasBlessingCheck(void *buf, s16 frame)
{
    efcPanaceasBlessingWork_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcPanaceasBlessingPools = buf;
    work = efcPanaceasBlessingWork;
    entry = work->rec;
    while (i < work->countB) {
        s32 due = efcPanaceasBlessingFrameIsDue(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcPanaceasBlessingSys;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcPanaceasBlessingSys->slotList[hitSlot].index = i;
                }
            }
            efcPanaceasBlessingWork->count++;
        }
        work = efcPanaceasBlessingWork;
        ++i;
    }
    return work->count < work->countB;
}

s32 efcSkillPanaceasBlessing(efcSys_t *sys)
{
    efcPanaceasBlessingSysCopy = sys;
    efcPanaceasBlessingSlotCopy = sys->slotCur;
    efcPanaceasBlessingSys = sys;
    efcPanaceasBlessingSlot = sys->slotCur;
    if (!efcPanaceasBlessingSlot->frame) {
        sys->alloc(0);
        efcPanaceasBlessingPrepare();
    }
    return efcPanaceasBlessingCheck(efcPanaceasBlessingSlot->pool, efcPanaceasBlessingSlot->frame);
}

INCLUDE_ASM(efcPanaceasBlessingDrawTarget);
INCLUDE_ASM(efcPanaceasBlessingInitTarget);
INCLUDE_ASM(efcPanaceasBlessingHitMain);
INCLUDE_ASM(efcPanaceasBlessingUpdateTarget);
INCLUDE_ASM(efcHappy7InitModel);

s32 efcHappy7UpdateModel(efcHappy7Model_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcHappy7InitHit);
INCLUDE_ASM(efcHappy7InitSprite);
INCLUDE_ASM(efcHappy7UpdateSprite);
INCLUDE_ASM(efcHappy7InitTrail);
INCLUDE_ASM(efcHappy7UpdateTrail);
INCLUDE_ASM(efcHappy7InitCamera);
INCLUDE_ASM(efcHappy7UpdateCamera);
INCLUDE_ASM(efcHappy7InitFade);
INCLUDE_ASM(efcHappy7UpdateFade);
INCLUDE_ASM(efcSkillHappy7);
INCLUDE_ASM(efcHappy7UpdateHit);
