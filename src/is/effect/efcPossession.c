#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/frmForm.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcHolyArk.h"
#include "effect/efcPossession.h"
#include "effect/efcSummonGuards.h"
#include "field/fldAutoMap.h"
#include "field/fldQuest.h"
#include "lib/sceGu/sceGuDrawBuffer2.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"

INCLUDE_ASM(efcPossessionDrawTarget);
INCLUDE_ASM(efcPossessionInitModel);

s32 efcPossessionUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

s32 efcPossessionInitSprite(efcPossessionSprite_t *a1)
{
    efcSlot_t *slot;
    s16 sprObj;

    slot = efcPossessionSlot;
    a1->slot = slot;
    sprObj = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    a1->scale = sprObj;
    sprObjSetAnim(sprObj, 0, 0);
    a1->sprObj = 4096;
    efcPossessionSys->playSe(0);
    return 0;
}

INCLUDE_ASM(efcPossessionInitCamera);
INCLUDE_ASM(efcPossessionUpdateCamera);
INCLUDE_ASM(efcPossessionInitFade);
INCLUDE_ASM(efcPossessionUpdateFade);
INCLUDE_ASM(efcSkillPossession);
INCLUDE_ASM(efcPossessionInitHit);
INCLUDE_ASM(efcPossessionUpdateHit);
INCLUDE_ASM(efcPossessionUpdateTarget);
INCLUDE_ASM(efcPossessionHitMain);

#ifdef NON_MATCHING
/* Facing-unit byte uses retail shared HI16 without its own LO16; separate symbol adds one instruction and changes scheduling (103 positional word diffs) */
s32 efcPossessionInitTarget(efcObj_t *obj)
{
    s32 se;
    frmCmdArgs_t args;
    efcRec44_t *record;
    frmUnit_t *units;
    frmUnit_t *unit;
    frmSprObj_t *sub;
    sprObj_t *sprites;
    sprObj_t *sprite;
    u16 index;
    u8 facingUnit;
    s8 func;
    s8 shadow;
    s32 missing = -1;

    obj->slot = efcPossessionSlot;
    record = efcPossessionSys->rec[0];
    if (record->unit == missing)
        return -1;

    fldCharaSprPool->drawPossessionTarget = efcPossessionDrawTarget;
    efcPossessionTargetState.word = 4;
    DrawSync(efcPossessionWork, 896, 0, 128, 128);
    units = frmUnitWork->unit;
    /* Retail gets this byte using the rounded high address of the target state. */
    facingUnit = D_08D40004[0];
    unit = &units[(u8)record->unit];
    unit->scale = 0;
    args.unit = record->unit;
    args.mode = 0;
    args.skillTargetSide = units[facingUnit].drawFlags;
    frmSetUnitDir(&args);

    index = unit->sprObj[0].sprObj->index;
    sprites = fldCharaSprPool->obj;
    func = efcPossessionTargetState.bytes[0];
    sprite = sprites + (s16)index;
    fldCharaSprPool->obj[(s8)index].funcIndex = func;
    sub = unit->sprObj[0].subSprObj;
    sprite->flags = (sprite->flags & ~0x300) | 0x180;
    if (sub != (frmSprObj_t *)missing) {
        index = sub->index;
        sprites = fldCharaSprPool->obj;
        sprite = sprites + (s16)index;
        sprite->flags = (sprite->flags & ~0x300) | 0x180;
        fldCharaSprPool->obj[(s8)index].funcIndex = func;
    }
    frmFreeUnitEffectSprs(unit->unit);
    shadow = unit->shadow;
    if (shadow != missing) {
        fldObjShadowReset(shadow);
        unit->shadow = missing;
    }
    se = 1;
    efcPossessionSys->playSe(&se);
    return 0;
}
#else
INCLUDE_ASM(efcPossessionInitTarget);
#endif

INCLUDE_ASM(efcPossessionUpdateSprite);
