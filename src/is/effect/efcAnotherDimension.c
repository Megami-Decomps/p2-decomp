#include "common.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAnotherDimension.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcHolyArk.h"
#include "field/fldQuest.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"
#include "shop/shopMain.h"

INCLUDE_ASM(efcSkillAnotherDimension);
INCLUDE_ASM(efcAnotherDimensionInitHit);
INCLUDE_ASM(efcAnotherDimensionUpdateHit);

s32 efcAnotherDimensionInitTarget(efcDimensionTarget_t *target)
{
    efcSlot_t *slot;
    efcRec44_t *record;
    s32 unitId;
    s32 mode;
    sprObj_t *sprites;
    frmUnit_t *unit;
    frmSprObj_t *subSprite;
    s32 spriteIndex;

    slot = efcAnotherDimensionSlotCur;
    target->anotherDimensionSlotCur = slot;
    record = efcAnotherDimensionSys->rec[slot->group] + slot->index;
    unitId = record->unit;
    if (unitId == -1) {
        return -1;
    }
    mode = record->mode;
    if (!mode) {
        return -1;
    }
    if (mode == 127) {
        return -1;
    }
    sprites = fldCharaSprPool->obj;
    unit = &frmUnitWork->unit[(u8)unitId];
    subSprite = unit->sprObj[0].subSprObj;
    spriteIndex = unit->sprObj[0].sprObj->index;
    sprites[spriteIndex].flags = (sprites[spriteIndex].flags & ~0x300) | 0x180;
    if (subSprite == (frmSprObj_t *)-1) {
        return 0;
    }
    sprites[subSprite->index].flags = (sprites[subSprite->index].flags & ~0x300) | 0x180;
    return 0;
}

INCLUDE_ASM(efcAnotherDimensionUpdateTarget);
INCLUDE_ASM(efcAnotherDimensionHitMain);
