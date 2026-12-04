#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "debug/dbgHit.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcGeisteblitz.h"
#include "effect/efcGry.h"
#include "effect/efcHolyArk.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "facility/fclPersona.h"
#include "field/fldAutoMap.h"
#include "field/fldQuest.h"
#include "menu/menuCommon.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"

static inline void efcRPrepare_156(void)
{
    void *buf = efcRSlot_156->pool;
    efcSkillRWork_156P_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcRPools_156 = buf;
    work = efcSkillRWork_156;
    entry = work->rec;
    work->hitFunc = efcRHitMain_156;
    work->flag = 0;
    work->count = 0;
    work->targetCount = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcRSys_156 + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 2 * i;
    } while (++i != 16);
    work->targetCount = i;
}
static inline s32 efcRFrameIsDue_156(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}
static inline s32 efcRCheck_156(void *buf, s16 frame)
{
    efcSkillRWork_156P_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcRPools_156 = buf;
    work = efcSkillRWork_156;
    entry = work->rec;
    while (i < work->targetCount) {
        s32 due = efcRFrameIsDue_156(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcRSys_156;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcRSys_156->slotList[hitSlot].index = i;
                }
            }
            efcSkillRWork_156->count++;
        }
        work = efcSkillRWork_156;
        ++i;
    }
    return work->count < work->targetCount;
}

s32 efcSkillR_156(efcSys_t *sys)
{
    efcRSysCopy_156 = sys;
    efcRSlotCopy_156 = sys->slotCur;
    efcRSys_156 = sys;
    efcRSlot_156 = sys->slotCur;
    if (!efcRSlot_156->frame) {
        sys->alloc(4);
        efcRPrepare_156();
    }
    return efcRCheck_156(efcRSlot_156->pool, efcRSlot_156->frame);
}

INCLUDE_ASM(efcRDrawTarget_156);
INCLUDE_ASM(efcRInitModel_156);

s32 efcRInitTarget_156(efcObj_t *obj)
{
    efcSlot_t *slot;
    efcRec44_t (*records)[16];
    efcRec44_t *record;
    frmUnit_t *unit;
    frmSprObj_t *sprite;
    frmSprObj_t *sub;
    sprObj_t *sprites;
    sprObj_t *entry;
    s8 mode;
    s32 i = 0;

    u16 *rect = efcRTargetWork_156;

    slot = efcRSlot_156;
    fldCharaSprPool->drawRTarget156 = efcRDrawTarget_156;
    obj->slot = slot;
    efcRTargetState_156.word = 4;
    DrawSync(rect, 896, 0, 128, 128);
    slot = obj->slot;
    records = efcRSys_156->rec;
    record = (efcRec44_t *)((u8 *)records + (slot->index * sizeof(**records) + slot->group * sizeof(*records)));
    unit = &frmUnitWork->unit[(u8)record->unit];
    mode = efcRTargetState_156.bytes[0];
    sprite = unit->sprObj[0].sprObj;
    do {
        ++i;
        sprite->drawMode = mode;
        sprite->scale = 0;
        sprite->scaleStep = 256;
        if (i == 2)
            break;
        if (i == 1) {
            sprite = unit->sprObj[0].subSprObj;
            if (sprite == (frmSprObj_t *)-1)
                break;
        }
    } while (1);

    slot = obj->slot;
    sprites = fldCharaSprPool->obj;
    record = (efcRec44_t *)((u8 *)records + (slot->index * sizeof(**records) + slot->group * sizeof(*records)));
    unit = &frmUnitWork->unit[(u8)record->unit];
    sprite = unit->sprObj[0].sprObj;
    sub = unit->sprObj[0].subSprObj;
    entry = sprites + sprite->index;
    sprite->flags |= 2;
    entry->flags = (entry->flags & ~0x300) | 0x180;
    if (sub != (frmSprObj_t *)-1) {
        s16 index = sub->index;
        sub->flags |= 2;
        entry = sprites + index;
        entry->flags = (entry->flags & ~0x300) | 0x180;
    }
    return 0;
}

INCLUDE_ASM(efcRUpdateTarget_156);
INCLUDE_ASM(efcRHitMain_156);
INCLUDE_ASM(efcRUpdateModel_156);
INCLUDE_ASM(efcGeisteblitzInitSprite);
INCLUDE_ASM(efcSkillGeisteblitz);
INCLUDE_ASM(efcGeisteblitzInitHit);

s32 efcGeisteblitzHitMain(efcSys_t *sys)
{
    efcSlot_t *slot;
    s32 *cursor;
    s32 *end;

    slot = sys->slotCur;
    efcGeisteblitzSysCopy = sys;
    efcGeisteblitzSlotCopy = slot;
    efcGeisteblitzSys = sys;
    efcGeisteblitzSlot = slot;
    if (slot->frame == 0) {
        sys->alloc(88);
        efcGeisteblitzHitPool = efcGeisteblitzSlot->pool;
        utlPoolInit(efcGeisteblitzHitPool, 3, 24, efcGeisteblitzInitHit, efcGeisteblitzUpdateHit);
        efcGeisteblitzSys->playSe(0);
    }
    cursor = efcGeisteblitzHitTable;
    efcGeisteblitzHitPool = efcGeisteblitzSlot->pool;
    end = efcGeisteblitzHitTable + 3;
    do {
        if (efcGeisteblitzSlot->frame == *cursor) {
            utlPoolAlloc(efcGeisteblitzHitPool);
        }
    } while (++cursor != end);
    utlPoolUpdate(efcGeisteblitzHitPool);
    return utlPoolCount(efcGeisteblitzHitPool) != 0;
}

INCLUDE_ASM(efcGeisteblitzEmitParticle);
INCLUDE_ASM(efcGeisteblitzUpdateHit);
INCLUDE_ASM(efcGeisteblitzUpdateSprite);
