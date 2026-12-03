#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcHeartfeltPrayer.h"
#include "facility/fclVelvetRoom.h"
#include "shop/shopSell.h"

INCLUDE_ASM(efcSkillHeartfeltPrayer);

#ifdef NON_MATCHING
/* 35 of 54 words differ: 35, same shape as efcHamaInitModel: loads to locals then a1->slot store; retail keeps a1 in s0 for the sw and loads valueB straight into a0 late, ours stores via a0 and moves valueB; tail sh order 18,14,16 differs. Inline args (store first) keeps sw early even with a pointer slot type */
s32 efcHeartfeltPrayerInitModel(efcHeartfeltPrayerModel_t *a1)
{
    efcSlot_t *slot = efcHeartfeltPrayerSlot;
    btlEffectNodeMatrixArgB_t *valueB = slot->valueB;
    s32 *ptrC = slot->ptrC;
    s32 tpage = ((slot->tpageY & 0x100) >> 4) | ((slot->tpageX >> 6) & 0xF) | ((slot->tpageY & 0x200) << 2);
    s16 clut = (slot->clutY << 6) | ((slot->clutX >> 4) & 0x3F);
    efcRec44P4_t **rec = &(efcHeartfeltPrayerSys->rec[slot->group] + slot->index)->efcRec44P4;
    s16 id;

    a1->slot = (s32)slot;
    id = btlDebugFuncTableProcId0(valueB, (u32 *)ptrC, tpage | 0xC0, clut, rec, 0);
    a1->value = id;
    btlCheckEffectSlotUsedSet(id);
    a1->valueD = 1024;
    a1->scale = 4096;
    a1->valueC = 512;
    return 0;
}
#else
INCLUDE_ASM(efcHeartfeltPrayerInitModel);
#endif

s32 efcHeartfeltPrayerHitMain(efcSys_t *sys)
{
    efcHeartfeltPrayerSysCopy = sys;
    efcHeartfeltPrayerSlotCopy = sys->slotCur;
    efcHeartfeltPrayerSlot = sys->slotCur;
    efcHeartfeltPrayerSys = sys;
    if (efcHeartfeltPrayerSlot->frame == 0) {
        efcHeartfeltPrayerSys->alloc(36);
        efcHeartfeltPrayerHitPool = efcHeartfeltPrayerSlot->pool;
        utlPoolInit(efcHeartfeltPrayerHitPool, 1, 20, efcHeartfeltPrayerInitModel, efcHeartfeltPrayerUpdateModel);
        utlPoolAlloc(efcHeartfeltPrayerHitPool);
        efcHeartfeltPrayerSys->playSe(0);
    }
    efcHeartfeltPrayerHitPool = efcHeartfeltPrayerSlot->pool;
    utlPoolUpdate(efcHeartfeltPrayerHitPool);
    return utlPoolCount(efcHeartfeltPrayerHitPool);
}

INCLUDE_ASM(efcHeartfeltPrayerUpdateModel);
