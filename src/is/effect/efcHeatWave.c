#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcHeatWave.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldAutoMap.h"
#include "shop/shopSell.h"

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

s32 efcDoublePierceInitHit(void *elem)
{
    efcDoublePierceHit_t *a1 = elem;
    efcSlot_t *slot;
    efcRec44_t *rec;
    s16 id;

    a1->slot = efcDoublePierceSlot;
    efcDoublePierceSys->checkRunningNopCB(efcDoublePierceSlot->group, efcDoublePierceSlot->index);
    slot = a1->slot;
    rec = &efcDoublePierceSys->rec[slot->group][0] + slot->index;
    if (rec->unit != -1 && rec->mode != 0 && rec->mode != 127) {
        id = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
        a1->sprObj = id;
        sprObjSetAnim(id, 0, 0);
        a1->scale = 4096;
        efcDoublePierceSys->playSe(0);
        return 0;
    }
    return -1;
}

s32 efcSkillDoublePierce(efcSys_t *sys)
{
    efcDoublePierceSysCopy = sys;
    efcDoublePierceSlotCopy = sys->slotCur;
    efcDoublePierceSys = sys;
    efcDoublePierceSlot = sys->slotCur;
    if (efcDoublePierceSlot->frame == 0) {
        sys->alloc(sizeof(*efcDoublePiercePool));
        efcDoublePiercePool = (efcDoublePiercePools_t *)efcDoublePierceSlot->pool;
        utlPoolInit(&efcDoublePiercePool->attack, 1, 16, efcDoublePierceInitAttack, efcDoublePierceUpdateAttack);
        utlPoolAlloc(&efcDoublePiercePool->attack);
        utlPoolInit(&efcDoublePiercePool->hit, 8, sizeof(efcDoublePierceHit_t), efcDoublePierceInitHit, efcDoublePierceUpdateHit);
    }
    efcDoublePiercePool = (efcDoublePiercePools_t *)efcDoublePierceSlot->pool;
    utlPoolUpdate(&efcDoublePiercePool->attack);
    utlPoolUpdate(&efcDoublePiercePool->hit);
    return utlPoolCount(&efcDoublePiercePool->attack) || utlPoolCount(&efcDoublePiercePool->hit);
}

INCLUDE_ASM(efcDoublePierceUpdateHit);
