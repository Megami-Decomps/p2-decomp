#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcCursedName.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcStagnantAir.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"

static inline void efcCursedNamePrepare(void)
{
    void *buf = efcCursedNameSlot->pool;
    efcCursedNameWork_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcCursedNamePools = buf;
    work = efcCursedNameWork;
    entry = work->rec;
    work->hitFunc = efcCursedNameHitMain;
    work->flag = 0;
    work->count = 0;
    work->countB = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcCursedNameSys + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 2 * i;
    } while (++i != 16);
    work->countB = i;
}
static inline s32 efcCursedNameFrameIsDue(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}
static inline s32 efcCursedNameCheck(void *buf, s16 frame)
{
    efcCursedNameWork_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcCursedNamePools = buf;
    work = efcCursedNameWork;
    entry = work->rec;
    while (i < work->countB) {
        s32 due = efcCursedNameFrameIsDue(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcCursedNameSys;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcCursedNameSys->slotList[hitSlot].index = i;
                }
            }
            efcCursedNameWork->count++;
        }
        work = efcCursedNameWork;
        ++i;
    }
    return work->count < work->countB;
}

s32 efcSkillCursedName(efcSys_t *sys)
{
    efcCursedNameSysCopy = sys;
    efcCursedNameSlotCopy = sys->slotCur;
    efcCursedNameSys = sys;
    efcCursedNameSlot = sys->slotCur;
    if (!efcCursedNameSlot->frame) {
        sys->alloc(4);
        efcCursedNamePrepare();
    }
    return efcCursedNameCheck(efcCursedNameSlot->pool, efcCursedNameSlot->frame);
}

INCLUDE_ASM(efcCursedNameInitModel);

s32 efcCursedNameUpdateModel(efcCursedNameModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcCursedNameInitRing);
INCLUDE_ASM(efcCursedNameUpdateRing);
INCLUDE_ASM(efcCursedNameInitSprite);
INCLUDE_ASM(efcCursedNameUpdateSprite);
INCLUDE_ASM(efcCursedNameHitMain);
