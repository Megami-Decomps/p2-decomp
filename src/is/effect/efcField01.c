#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcField01.h"

INCLUDE_ASM(efcField01InitSprite);
INCLUDE_ASM(efcField01UpdateSprite);

#ifdef NON_MATCHING
/* 31 of 41 words differ: 31 off: retail copies slot to v0 before the branch and reloads efcField01Slot only at the end of the frame==0 branch (join load removed on the fallthrough, needs load-after-store); ours reloads at the join and schedules the lui/stores differently. Tried frame local, reversed stores, condition via the global, a join variable (34 off) */
s32 efcField_01(efcSys_t *sys)
{
    efcSlot_t *slot;

    slot = sys->slotCur;
    efcField01SysCopy = sys;
    efcField01Sys = sys;
    efcField01SlotCopy = slot;
    efcField01Slot = slot;
    if (slot->frame == 0) {
        sys->alloc(120);
        utlPoolInit(efcField01Slot->pool, 1, 104, efcField01InitSprite, efcField01UpdateSprite);
        utlPoolAlloc(efcField01Slot->pool);
    }
    utlPoolUpdate(efcField01Slot->pool);
    return utlPoolCount(efcField01Slot->pool);
}
#else
INCLUDE_ASM(efcField_01);
#endif

INCLUDE_ASM(efcFieldDraw);
INCLUDE_ASM(efcField_02);
INCLUDE_ASM(efcField02Update);
