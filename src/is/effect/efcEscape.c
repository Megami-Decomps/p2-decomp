#include "common.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcEscape.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"

static inline void efcRPrepare_144(void)
{
    void *buf = efcRSlot_144->pool;
    efcSkillRWork_144P_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcRPools_144 = buf;
    work = efcSkillRWork_144;
    entry = work->rec;
    work->hitFunc = efcRHitMain_144;
    work->flag = 0;
    work->count = 0;
    work->targetCount = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcRSys_144 + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 2 * i;
    } while (++i != 16);
    work->targetCount = i;
}
static inline s32 efcRFrameIsDue_144(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}
static inline s32 efcRCheck_144(void *buf, s16 frame)
{
    efcSkillRWork_144P_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcRPools_144 = buf;
    work = efcSkillRWork_144;
    entry = work->rec;
    while (i < work->targetCount) {
        s32 due = efcRFrameIsDue_144(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcRSys_144;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcRSys_144->slotList[hitSlot].index = i;
                }
            }
            efcSkillRWork_144->count++;
        }
        work = efcSkillRWork_144;
        ++i;
    }
    return work->count < work->targetCount;
}

s32 efcSkillR_144(efcSys_t *sys)
{
    efcRSysCopy_144 = sys;
    efcRSlotCopy_144 = sys->slotCur;
    efcRSys_144 = sys;
    efcRSlot_144 = sys->slotCur;
    if (!efcRSlot_144->frame) {
        sys->alloc(4);
        efcRPrepare_144();
    }
    return efcRCheck_144(efcRSlot_144->pool, efcRSlot_144->frame);
}

INCLUDE_ASM(efcRDrawTarget_144);
INCLUDE_ASM(efcRInitModel_144);
INCLUDE_ASM(efcRInitTarget_144);
INCLUDE_ASM(efcRUpdateTarget_144);
INCLUDE_ASM(efcRHitMain_144);
INCLUDE_ASM(efcRUpdateModel_144);
INCLUDE_ASM(efcEscapeInitMove);
INCLUDE_ASM(efcEscapeUpdateMove);
INCLUDE_ASM(efcEscapeInitParticle);
INCLUDE_ASM(efcSkillEscape);
INCLUDE_ASM(efcEscapeUpdateParticle);
INCLUDE_ASM(efcRInitHit_146);
INCLUDE_ASM(efcRUpdateHit_146);
INCLUDE_ASM(efcSkillR_146);
