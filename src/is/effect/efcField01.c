#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcField01.h"
#include "shop/shopSell.h"

INCLUDE_ASM(efcField01InitSprite);
INCLUDE_ASM(efcField01UpdateSprite);

s32 efcField_01(efcSys_t *sys)
{
    efcSlot_t *slot;

    slot = sys->slotCur;
    efcField01SysCopy = sys;
    efcField01SlotCopy = slot;
    efcField01Sys = sys;
    efcField01Slot = slot;
    if (slot->frame == 0) {
        sys->alloc(120);
        utlPoolInit(efcField01Slot->pool, 1, 104, efcField01InitSprite, efcField01UpdateSprite);
        utlPoolAlloc(efcField01Slot->pool);
    }
    utlPoolUpdate(efcField01Slot->pool);
    return utlPoolCount(efcField01Slot->pool);
}

INCLUDE_ASM(efcFieldDraw);
INCLUDE_ASM(efcField_02);
INCLUDE_ASM(efcField02Update);
