#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSuperMegido391.h"
#include "field/fldAutoMap.h"
#include "lib/crt/crt0.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"

static inline void efcSuperMegidoPrepare_391(void)
{
    void *buf = efcSuperMegidoSlot_391->pool;
    efcSuperMegidoWork391_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcSuperMegidoPools_391 = buf;
    work = efcSuperMegidoWork_391;
    entry = work->rec;
    work->hitFunc = efcSuperMegidoHitMain_391;
    work->flag = 0;
    work->count = 0;
    work->countB = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcSuperMegidoSys_391 + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 2 * i;
    } while (++i != 16);
    work->countB = i;
}
static inline s32 efcSuperMegidoFrameIsDue_391(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}
static inline s32 efcSuperMegidoCheck_391(void *buf, s16 frame)
{
    efcSuperMegidoWork391_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcSuperMegidoPools_391 = buf;
    work = efcSuperMegidoWork_391;
    entry = work->rec;
    while (i < work->countB) {
        s32 due = efcSuperMegidoFrameIsDue_391(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcSuperMegidoSys_391;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcSuperMegidoSys_391->slotList[hitSlot].index = i;
                }
            }
            efcSuperMegidoWork_391->count++;
        }
        work = efcSuperMegidoWork_391;
        ++i;
    }
    return work->count < work->countB;
}

s32 efcSkillSuperMegido_391(efcSys_t *sys)
{
    efcSuperMegidoSysCopy_391 = sys;
    efcSuperMegidoSlotCopy_391 = sys->slotCur;
    efcSuperMegidoSys_391 = sys;
    efcSuperMegidoSlot_391 = sys->slotCur;
    if (!efcSuperMegidoSlot_391->frame) {
        sys->alloc(0);
        efcSuperMegidoPrepare_391();
    }
    return efcSuperMegidoCheck_391(efcSuperMegidoSlot_391->pool, efcSuperMegidoSlot_391->frame);
}

INCLUDE_ASM(efcSuperMegidoInitCore_391);

s32 efcSuperMegidoUpdateCore_391(efcSuperMegidoUpdateCore391Work_t *a1)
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
    efcSuperMegidoSys_391->checkRunningNop(
        p, efcSuperMegidoBlast_391, 0);
    return 0;
}

INCLUDE_ASM(efcSuperMegidoInitBlast_391);
INCLUDE_ASM(efcSuperMegidoUpdateBlast_391);
INCLUDE_ASM(efcSuperMegidoHitMain_391);
