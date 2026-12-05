#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSuperMegido390.h"
#include "field/fldAutoMap.h"
#include "lib/crt/crt0.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"

static inline void efcSuperMegidoPrepare_390(void)
{
    void *buf = efcSuperMegidoSlot_390->pool;
    efcTargetList_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcSuperMegidoPools_390 = buf;
    work = efcSuperMegidoTargetList_390;
    entry = work->rec;
    work->sub = efcSuperMegidoHitMain_390;
    work->mode = 0;
    work->done = 0;
    work->count = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcSuperMegidoSys_390 + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 2 * i;
    } while (++i != 16);
    work->count = i;
}
static inline s32 efcSuperMegidoFrameIsDue_390(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}
static inline s32 efcSuperMegidoCheck_390(void *buf, s16 frame)
{
    efcTargetList_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcSuperMegidoPools_390 = buf;
    work = efcSuperMegidoTargetList_390;
    entry = work->rec;
    while (i < work->count) {
        s32 due = efcSuperMegidoFrameIsDue_390(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcSuperMegidoSys_390;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->mode == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->sub);
                if (hitSlot != -1) {
                    efcSuperMegidoSys_390->slotList[hitSlot].index = i;
                }
            }
            efcSuperMegidoTargetList_390->done++;
        }
        work = efcSuperMegidoTargetList_390;
        ++i;
    }
    return work->done < work->count;
}

s32 efcSkillSuperMegido_390(efcSys_t *sys)
{
    efcSuperMegidoSysCopy_390 = sys;
    efcSuperMegidoSlotCopy_390 = sys->slotCur;
    efcSuperMegidoSys_390 = sys;
    efcSuperMegidoSlot_390 = sys->slotCur;
    if (!efcSuperMegidoSlot_390->frame) {
        sys->alloc(0);
        efcSuperMegidoPrepare_390();
    }
    return efcSuperMegidoCheck_390(efcSuperMegidoSlot_390->pool, efcSuperMegidoSlot_390->frame);
}

INCLUDE_ASM(efcSuperMegidoInitCore_390);

s32 efcSuperMegidoUpdateCore_390(efcSuperMegidoUpdateCore390Work_t *a1)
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
    efcSuperMegidoSys_390->checkRunningNop(
        p, efcSuperMegidoPos_390, 0);
    return 0;
}

INCLUDE_ASM(efcSuperMegidoInitBlast_390);
INCLUDE_ASM(efcSuperMegidoUpdateBlast_390);
INCLUDE_ASM(efcSuperMegidoHitMain_390);
