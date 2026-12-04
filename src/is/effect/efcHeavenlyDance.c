#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPreload.h"
#include "casino/bngBingo.h"
#include "effect/efcHeavenlyDance.h"
#include "effect/efcSealsRaid.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"
#include "shop/shopSell.h"

static inline void efcHeavenlyDancePrepare(void)
{
    s32 *buf = efcHeavenlyDanceSlot->pool;
    efcHeavenlyDanceWork_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcHeavenlyDanceBuf = buf;
    work = efcHeavenlyDanceWork;
    entry = work->rec;
    *buf = 1;
    work->hitMain = efcHeavenlyDanceHitMain;
    work->flag = 0;
    work->count = 0;
    work->value = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcHeavenlyDanceSys + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 2 * i;
    } while (++i != 16);
    work->value = i;
}
static inline s32 efcHeavenlyDanceFrameIsDue(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}

static inline s32 efcHeavenlyDanceCheck(s32 *buf, s16 frame)
{
    efcHeavenlyDanceWork_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcHeavenlyDanceBuf = buf;
    work = efcHeavenlyDanceWork;
    entry = work->rec;
    while (i < work->value) {
        s32 due = efcHeavenlyDanceFrameIsDue(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcHeavenlyDanceSys;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitMain);
                if (hitSlot != -1) {
                    efcHeavenlyDanceSys->slotList[hitSlot].index = i;
                }
            }
            efcHeavenlyDanceWork->count++;
        }
        work = efcHeavenlyDanceWork;
        ++i;
    }
    *buf = work->count < work->value;
    return *efcHeavenlyDanceBuf;
}

s32 efcSkillHeavenlyDance(efcSys_t *sys)
{
    efcHeavenlyDanceSysCopy = sys;
    efcHeavenlyDanceSlotCopy = sys->slotCur;
    efcHeavenlyDanceSys = sys;
    efcHeavenlyDanceSlot = sys->slotCur;
    if (!efcHeavenlyDanceSlot->frame) {
        sys->alloc(sizeof(*efcHeavenlyDanceBuf));
        efcHeavenlyDancePrepare();
    }
    return efcHeavenlyDanceCheck(efcHeavenlyDanceSlot->pool, efcHeavenlyDanceSlot->frame);
}

#ifdef NON_MATCHING
/* 1 of 27 words differ: x/attr closed; 3 off, only the two protos (s16 sprObjCreate, s32 sprObjSetAnim), proto_fixes; offsets stored X,Y,Z in source */
s32 efcHeavenlyDanceInitHit(efcHeavenlyDanceHit_t *a1)
{
    efcSlot_t *slot;
    s32 sprObj;

    slot = efcHeavenlyDanceSlot;
    a1->slot = slot;
    sprObj = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    a1->sprObj = sprObj;
    sprObjSetAnim(sprObj, 0, 0);
    a1->scale = 4096;
    a1->offsetX = 0;
    a1->offsetY = 0;
    a1->offsetZ = 0;
    return 0;
}
#else
INCLUDE_ASM(efcHeavenlyDanceInitHit);
#endif

INCLUDE_ASM(efcHeavenlyDanceHitMain);
INCLUDE_ASM(efcHeavenlyDanceUpdateHit);
