#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcHeatWave.h"
#include "system/sysBoot.h"

INCLUDE_ASM(efcSkillHeatWave);
INCLUDE_ASM(efcHeatWaveInitModel);

s32 efcHeatWaveUpdateModel(efcHeatWaveModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcHeatWaveInitHit);
INCLUDE_ASM(efcHeatWaveHitMain);
INCLUDE_ASM(efcHeatWaveUpdateHit);
INCLUDE_ASM(efcDeathboundInitModel);

s32 efcDeathboundUpdateModel(efcDeathboundModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillDeathbound);
INCLUDE_ASM(efcDeathboundInitHit);
INCLUDE_ASM(efcDeathboundHitMain);
INCLUDE_ASM(efcDeathboundUpdateHit);
INCLUDE_ASM(efcDoublePierceInitAttack);
INCLUDE_ASM(efcDoublePierceUpdateAttack);

#ifdef NON_MATCHING
/* 2 of 60 words differ: retest */
s32 efcDoublePierceInitHit(efcDoublePierceHit_t *a1)
{
    efcSlot_t *slot;
    efcRec44_t *rec;
    s16 id;

    a1->slot = efcDoublePierceSlot;
    efcDoublePierceSys->checkRunningNopCB(efcDoublePierceSlot->group, efcDoublePierceSlot->index);
    slot = a1->slot;
    rec = &efcDoublePierceSys->rec[slot->group][0] + slot->index;
    if (rec->unit != 0xFF && rec->mode != 0 && rec->mode != 127) {
        id = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
        a1->sprObj = id;
        sprObjSetAnim(id, 0, 0);
        a1->scale = 4096;
        efcDoublePierceSys->playSe(0);
        return 0;
    }
    return -1;
}
#else
INCLUDE_ASM(efcDoublePierceInitHit);
#endif

#ifdef NON_MATCHING
/* 47 of 70 words differ: 47 of 70, size 74 vs 70: ours keeps extra saves and the pool pointer in s0 across the calls. Retail stores SysCopy, Sys, then SlotCopy, Slot; ours reorders. Try the pool pointer without a local v3 (reload slot after the alloc branch). */
s32 efcSkillDoublePierce(efcSys_t *a1)
{
    efcSlot_t *slotCur;
    s32 frame;
    efcSlot_t *v3;
    s32 v4;
    s32 v6;

    slotCur = a1->slotCur;
    efcDoublePierceSysCopy = a1;
    efcDoublePierceSys = a1;
    frame = slotCur->frame;
    efcDoublePierceSlotCopy = slotCur;
    v3 = slotCur;
    efcDoublePierceSlot = slotCur;
    if (!frame) {
        ((void (*)(s32))a1->alloc)(176);
        efcDoublePiercePool = (utlPool_t *)efcDoublePierceSlot->pool;
        utlPoolInit(efcDoublePiercePool, 1, 16, (s32 (*)(void *))efcDoublePierceInitAttack, (s32 (*)(void *))efcDoublePierceUpdateAttack);
        utlPoolAlloc(efcDoublePiercePool);
        utlPoolInit((utlPool_t *)((char *)efcDoublePiercePool + 32), 8, 16, (s32 (*)(void *))efcDoublePierceInitHit, (s32 (*)(void *))efcDoublePierceUpdateHit);
        v3 = efcDoublePierceSlot;
    }
    efcDoublePiercePool = (utlPool_t *)v3->pool;
    utlPoolUpdate(efcDoublePiercePool);
    utlPoolUpdate((utlPool_t *)((char *)efcDoublePiercePool + 32));
    if (utlPoolCount(efcDoublePiercePool)) {
        return 1;
    }
    v6 = utlPoolCount((utlPool_t *)((char *)efcDoublePiercePool + 32));
    v4 = 0;
    if (v6) {
        return 1;
    }
    return v4;
}
#else
INCLUDE_ASM(efcSkillDoublePierce);
#endif

INCLUDE_ASM(efcDoublePierceUpdateHit);
