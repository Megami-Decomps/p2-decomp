#include "common.h"
#include "battle/btlPreload.h"
#include "casino/bngBingo.h"
#include "effect/efcAbortiveSlash.h"
#include "effect/efcSealsRaid.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"

static inline void efcAbortiveSlashPrepare(void)
{
    s32 *buf = efcAbortiveSlashSlot->pool;
    efcAbortiveSlashWorkP_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcAbortiveSlashBuf = buf;
    work = efcAbortiveSlashWork;
    entry = work->rec;
    *buf = 1;
    work->hitFunc = efcAbortiveSlashHitMain;
    work->flag = 0;
    work->count = 0;
    work->targetCount = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcAbortiveSlashSys + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 2 * i;
    } while (++i != 16);
    work->targetCount = i;
}
static inline s32 efcAbortiveSlashFrameIsDue(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}

static inline s32 efcAbortiveSlashCheck(s32 *buf, s16 frame)
{
    efcAbortiveSlashWorkP_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcAbortiveSlashBuf = buf;
    work = efcAbortiveSlashWork;
    entry = work->rec;
    while (i < work->targetCount) {
        s32 due = efcAbortiveSlashFrameIsDue(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcAbortiveSlashSys;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcAbortiveSlashSys->slotList[hitSlot].index = i;
                }
            }
            efcAbortiveSlashWork->count++;
        }
        work = efcAbortiveSlashWork;
        ++i;
    }
    *buf = work->count < work->targetCount;
    return *efcAbortiveSlashBuf;
}

s32 efcSkillAbortiveSlash(efcSys_t *sys)
{
    efcAbortiveSlashSysCopy = sys;
    efcAbortiveSlashSlotCopy = sys->slotCur;
    efcAbortiveSlashSys = sys;
    efcAbortiveSlashSlot = sys->slotCur;
    if (!efcAbortiveSlashSlot->frame) {
        sys->alloc(sizeof(*efcAbortiveSlashBuf));
        efcAbortiveSlashPrepare();
    }
    return efcAbortiveSlashCheck(efcAbortiveSlashSlot->pool, efcAbortiveSlashSlot->frame);
}

INCLUDE_ASM(efcAbortiveSlashInitModel);
INCLUDE_ASM(efcAbortiveSlashInitSprite);
INCLUDE_ASM(efcAbortiveSlashHitMain);
INCLUDE_ASM(efcAbortiveSlashUpdateSprite);
INCLUDE_ASM(efcAbortiveSlashUpdateModel);
