#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcEscape.h"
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

s32 efcRInitTarget_144(efcObj_t *obj)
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

    u16 *rect = efcRTargetWork_144;

    slot = efcRSlot_144;
    fldCharaSprPool->drawRTarget144 = efcRDrawTarget_144;
    obj->slot = slot;
    efcRTargetState_144.word = 4;
    DrawSync(rect, 896, 0, 128, 128);
    slot = obj->slot;
    records = efcRSys_144->rec;
    record = (efcRec44_t *)((u8 *)records + (slot->index * sizeof(**records) + slot->group * sizeof(*records)));
    unit = &frmUnitWork->unit[(u8)record->unit];
    mode = efcRTargetState_144.bytes[0];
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
