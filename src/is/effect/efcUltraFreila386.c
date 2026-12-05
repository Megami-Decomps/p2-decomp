#include "common.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcUltraFreila386.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"

static inline void efcUltraFreilaPrepare_386(void)
{
    void *buf = efcUltraFreilaSlot_386->pool;
    efcTargetList_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcUltraFreilaPools_386 = buf;
    work = efcUltraFreilaTargetList_386;
    entry = work->rec;
    work->sub = efcUltraFreilaHitMain_386;
    work->mode = 0;
    work->done = 0;
    work->count = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcUltraFreilaSys_386 + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 2 * i;
    } while (++i != 16);
    work->count = i;
}
static inline s32 efcUltraFreilaFrameIsDue_386(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}
static inline s32 efcUltraFreilaCheck_386(void *buf, s16 frame)
{
    efcTargetList_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcUltraFreilaPools_386 = buf;
    work = efcUltraFreilaTargetList_386;
    entry = work->rec;
    while (i < work->count) {
        s32 due = efcUltraFreilaFrameIsDue_386(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcUltraFreilaSys_386;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->mode == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->sub);
                if (hitSlot != -1) {
                    efcUltraFreilaSys_386->slotList[hitSlot].index = i;
                }
            }
            efcUltraFreilaTargetList_386->done++;
        }
        work = efcUltraFreilaTargetList_386;
        ++i;
    }
    return work->done < work->count;
}

s32 efcSkillUltraFreila_386(efcSys_t *sys)
{
    efcUltraFreilaSysCopy_386 = sys;
    efcUltraFreilaSlotCopy_386 = sys->slotCur;
    efcUltraFreilaSys_386 = sys;
    efcUltraFreilaSlot_386 = sys->slotCur;
    if (!efcUltraFreilaSlot_386->frame) {
        sys->alloc(0);
        efcUltraFreilaPrepare_386();
    }
    return efcUltraFreilaCheck_386(efcUltraFreilaSlot_386->pool, efcUltraFreilaSlot_386->frame);
}

INCLUDE_ASM(efcUltraFreilaInitCore_386);
INCLUDE_ASM(efcUltraFreilaInitBlast_386);
INCLUDE_ASM(efcUltraFreilaUpdateBlast_386);
INCLUDE_ASM(efcUltraFreilaHitMain_386);
INCLUDE_ASM(efcUltraFreilaUpdateCore_386);
