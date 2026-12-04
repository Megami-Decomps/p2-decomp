#include "common.h"
#include "battle/btlPreload.h"
#include "casino/bngBingo.h"
#include "effect/efcGlamorousDance.h"
#include "effect/efcSealsRaid.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"

static inline void efcGlamorousDancePrepare(void)
{
    s32 *buf = efcGlamorousDanceSlot->pool;
    efcGlamorousDanceWork_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcGlamorousDanceBuf = buf;
    work = efcGlamorousDanceWork;
    entry = work->rec;
    *buf = 1;
    work->hitMain = efcGlamorousDanceHitMain;
    work->flag = 0;
    work->count = 0;
    work->value = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcGlamorousDanceSys + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 2 * i;
    } while (++i != 16);
    work->value = i;
}
static inline s32 efcGlamorousDanceCheck(s32 *buf, s16 frame)
{
    efcGlamorousDanceWork_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcGlamorousDanceBuf = buf;
    work = efcGlamorousDanceWork;
    entry = work->rec;
    while (i < work->value) {
        s16 targetFrame = (entry++)->frame;
        if (targetFrame == frame) {
            efcSys_t *sys = efcGlamorousDanceSys;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitMain);
                if (hitSlot != -1) {
                    efcGlamorousDanceSys->slotList[hitSlot].index = i;
                }
            }
            efcGlamorousDanceWork->count++;
        }
        work = efcGlamorousDanceWork;
        ++i;
    }
    *buf = work->count < work->value;
    return *efcGlamorousDanceBuf;
}

#ifdef NON_MATCHING
/* Frame comparison branch operands reversed (1 word differs). */
s32 efcSkillGlamorousDance(efcSys_t *sys)
{
    efcGlamorousDanceSysCopy = sys;
    efcGlamorousDanceSlotCopy = sys->slotCur;
    efcGlamorousDanceSys = sys;
    efcGlamorousDanceSlot = sys->slotCur;
    if (!efcGlamorousDanceSlot->frame) {
        sys->alloc(sizeof(*efcGlamorousDanceBuf));
        efcGlamorousDancePrepare();
    }
    return efcGlamorousDanceCheck(efcGlamorousDanceSlot->pool, efcGlamorousDanceSlot->frame);
}
#else
INCLUDE_ASM(efcSkillGlamorousDance);
#endif

INCLUDE_ASM(efcGlamorousDanceInitHit);
INCLUDE_ASM(efcGlamorousDanceHitMain);
INCLUDE_ASM(efcGlamorousDanceUpdateHit);
