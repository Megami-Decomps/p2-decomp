#include "common.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcGry.h"
#include "effect/efcHolySword.h"
#include "effect/efcMasukunda.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"

static inline void efcMasukundaPrepare(void)
{
    void *buf = efcMasukundaSlot->pool;
    efcMasukundaWork_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcMasukundaPools = buf;
    work = efcMasukundaWork;
    entry = work->rec;
    work->hitFunc = efcMasukundaLoadImage;
    work->flag = 0;
    work->count = 0;
    work->countB = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcMasukundaSys + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 0;
    } while (++i != 16);
    work->countB = i;
}
static inline s32 efcMasukundaFrameIsDue(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}
static inline s32 efcMasukundaCheck(void *buf, s16 frame)
{
    efcMasukundaWork_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcMasukundaPools = buf;
    work = efcMasukundaWork;
    entry = work->rec;
    while (i < work->countB) {
        s32 due = efcMasukundaFrameIsDue(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcMasukundaSys;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcMasukundaSys->slotList[hitSlot].index = i;
                }
            }
            efcMasukundaWork->count++;
        }
        work = efcMasukundaWork;
        ++i;
    }
    return work->count < work->countB;
}

s32 efcSkillMasukunda(efcSys_t *sys)
{
    efcMasukundaSysCopy = sys;
    efcMasukundaSlotCopy = sys->slotCur;
    efcMasukundaSys = sys;
    efcMasukundaSlot = sys->slotCur;
    if (!efcMasukundaSlot->frame) {
        sys->alloc(0);
        efcMasukundaPrepare();
    }
    return efcMasukundaCheck(efcMasukundaSlot->pool, efcMasukundaSlot->frame);
}

INCLUDE_ASM(efcMasukundaLoadImage);
INCLUDE_ASM(efc28MansionsInitModel);
INCLUDE_ASM(efcSkill28Mansions);
INCLUDE_ASM(efc28MansionsUpdateModel);
