#include "common.h"
#include "battle/btlOrder.h"
#include "debug/dbgHit.h"
#include "effect/efcGeisteblitz.h"
#include "shop/shopSell.h"

INCLUDE_ASM(efcSkillR_156);
INCLUDE_ASM(efcRDrawTarget_156);
INCLUDE_ASM(efcRInitModel_156);
INCLUDE_ASM(efcRInitTarget_156);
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
