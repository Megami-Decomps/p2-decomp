#include "common.h"
#include "effect/efcNirvana.h"

static inline void efcNirvanaPrepare(void)
{
    void *buf = efcNirvanaSlot->pool;
    efcNirvanaWork_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcNirvanaPool = buf;
    work = efcNirvanaWork;
    entry = work->rec;
    work->hitFunc = efcNirvanaHitMain;
    work->flag = 0;
    work->count = 0;
    work->countB = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcNirvanaSys + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 2 * i;
    } while (++i != 16);
    work->countB = i;
}
static inline s32 efcNirvanaFrameIsDue(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}
static inline s32 efcNirvanaCheck(void *buf, s16 frame)
{
    efcNirvanaWork_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcNirvanaPool = buf;
    work = efcNirvanaWork;
    entry = work->rec;
    while (i < work->countB) {
        s32 due = efcNirvanaFrameIsDue(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcNirvanaSys;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcNirvanaSys->slotList[hitSlot].index = i;
                }
            }
            efcNirvanaWork->count++;
        }
        work = efcNirvanaWork;
        ++i;
    }
    return work->count < work->countB;
}

s32 efcSkillNirvana(efcSys_t *sys)
{
    efcNirvanaSysCopy = sys;
    efcNirvanaSlotCopy = sys->slotCur;
    efcNirvanaSys = sys;
    efcNirvanaSlot = sys->slotCur;
    if (!efcNirvanaSlot->frame) {
        sys->alloc(4);
        efcNirvanaPrepare();
    }
    return efcNirvanaCheck(efcNirvanaSlot->pool, efcNirvanaSlot->frame);
}

INCLUDE_ASM(efcNirvanaInitLight);
INCLUDE_ASM(efcNirvanaUpdateLight);
INCLUDE_ASM(efcNirvanaInitHit);
INCLUDE_ASM(efcNirvanaHitMain);
INCLUDE_ASM(efcNirvanaUpdateHit);
