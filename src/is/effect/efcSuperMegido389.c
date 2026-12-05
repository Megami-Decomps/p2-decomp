#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSuperMegido389.h"
#include "field/fldAutoMap.h"
#include "lib/crt/crt0.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"

static inline void efcSuperMegidoPrepare_389(void)
{
    void *buf = efcSuperMegidoSlot_389->pool;
    efcTargetList_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcSuperMegidoPools_389 = buf;
    work = efcSuperMegidoTargetList_389;
    entry = work->rec;
    work->sub = efcSuperMegidoHitMain_389;
    work->mode = 0;
    work->done = 0;
    work->count = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcSuperMegidoSys_389 + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 2 * i;
    } while (++i != 16);
    work->count = i;
}
static inline s32 efcSuperMegidoFrameIsDue_389(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}
static inline s32 efcSuperMegidoCheck_389(void *buf, s16 frame)
{
    efcTargetList_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcSuperMegidoPools_389 = buf;
    work = efcSuperMegidoTargetList_389;
    entry = work->rec;
    while (i < work->count) {
        s32 due = efcSuperMegidoFrameIsDue_389(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcSuperMegidoSys_389;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->mode == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->sub);
                if (hitSlot != -1) {
                    efcSuperMegidoSys_389->slotList[hitSlot].index = i;
                }
            }
            efcSuperMegidoTargetList_389->done++;
        }
        work = efcSuperMegidoTargetList_389;
        ++i;
    }
    return work->done < work->count;
}

s32 efcSkillSuperMegido_389(efcSys_t *sys)
{
    efcSuperMegidoSysCopy_389 = sys;
    efcSuperMegidoSlotCopy_389 = sys->slotCur;
    efcSuperMegidoSys_389 = sys;
    efcSuperMegidoSlot_389 = sys->slotCur;
    if (!efcSuperMegidoSlot_389->frame) {
        sys->alloc(0);
        efcSuperMegidoPrepare_389();
    }
    return efcSuperMegidoCheck_389(efcSuperMegidoSlot_389->pool, efcSuperMegidoSlot_389->frame);
}

INCLUDE_ASM(efcSuperMegidoInitCore_389);

s32 efcSuperMegidoUpdateCore_389(efcSuperMegidoUpdateCore389Work_t *a1)
{
    s32 idx;
    sprObj_t *p;

    idx = a1->sprObj;
    p = &fldCharaSprPool->obj[idx];
    if (!p->sprObjCreateState || p->sprObjCreateState == 3) {
        sprObjFree(idx);
        return -1;
    }
    p->scale = a1->scale;
    efcSuperMegidoSys_389->checkRunningNop(
        p, efcSuperMegidoPos_389, 0);
    return 0;
}

INCLUDE_ASM(efcSuperMegidoInitBlast_389);
INCLUDE_ASM(efcSuperMegidoUpdateBlast_389);
INCLUDE_ASM(efcSuperMegidoHitMain_389);
