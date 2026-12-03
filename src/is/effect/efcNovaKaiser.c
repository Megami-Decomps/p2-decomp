#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcNovaKaiser.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldQuest.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"

INCLUDE_ASM(efcSkillHighPressure);
INCLUDE_ASM(efcHighPressureInitModel);

s32 efcHighPressureUpdateModel(efcHighPressureModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcHighPressureInitHitShard);
INCLUDE_ASM(efcHighPressureUpdateHitShard);
INCLUDE_ASM(efcHighPressureUpdateShard);
INCLUDE_ASM(efcHighPressureInitHit);
INCLUDE_ASM(efcHighPressureHitMain);
INCLUDE_ASM(efcHighPressureInitShard);
INCLUDE_ASM(efcHighPressureUpdateHit);
INCLUDE_ASM(efcNovaKaiserDrawSprite);
INCLUDE_ASM(efcNovaKaiserInitModel);

s32 efcNovaKaiserUpdateModel(efcNovaKaiserModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

s32 efcNovaKaiserInitHit(efcNovaKaiserHit_t *hit)
{
    efcSlot_t *slot = efcNovaKaiserSlot;
    s16 objIndex;
    s32 serial;
    efcSys_t *sys;

    hit->slot = slot;
    objIndex = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    hit->objIndex = objIndex;
    sprObjSetAnim(objIndex, 0, 0);
    serial = hit->hdr.serial & 1;
    hit->scale = 4096;
    if (serial) {
        s16 index = hit->objIndex;
        sprObj_t *obj = fldCharaSprPool->obj;

        obj[index].flags |= 8;
    }
    sys = efcNovaKaiserSys;
    slot = efcNovaKaiserSlot;
    sys->checkRunningNopCB(slot->group, slot->index);
    return 0;
}

s32 efcNovaKaiserInitFade(efcNovaKaiserFade_t *a1)
{
    a1->slotCur = (s32)efcNovaKaiserSlot;
    return 0;
}

INCLUDE_ASM(efcNovaKaiserUpdateFade);
INCLUDE_ASM(efcNovaKaiserInitTarget);
INCLUDE_ASM(efcNovaKaiserInitBurst);
INCLUDE_ASM(efcNovaKaiserUpdateBurst);
INCLUDE_ASM(efcSkillNovaKaiser);
INCLUDE_ASM(efcNovaKaiserUpdateHit);
INCLUDE_ASM(efcNovaKaiserUpdateTarget);
