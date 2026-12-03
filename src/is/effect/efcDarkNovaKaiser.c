#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcDarkNovaKaiser.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldQuest.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"

INCLUDE_ASM(efcSkillR_165);
INCLUDE_ASM(efcDarkNovaKaiserDrawSprite);
INCLUDE_ASM(efcDarkNovaKaiserInitModel);

s32 efcDarkNovaKaiserUpdateModel(efcObj_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

#ifdef NON_MATCHING
/* 4 real diffs: scheduling of the system pointer and scale store around the flag test */
s32 efcDarkNovaKaiserInitHit(efcDarkNovaKaiserHit_t *hit)
{
    efcSlot_t *slot = efcDarkNovaKaiserSlot;
    efcSys_t *sys;
    s16 index;
    u32 serial;

    hit->slot = slot;
    index = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    hit->objIndex = index;
    sprObjSetAnim(index, 0, 0);
    serial = hit->hdr.serial;
    sys = efcDarkNovaKaiserSys;
    slot = efcDarkNovaKaiserSlot;
    hit->scale = 4096;
    if (serial & 1) {
        sprObj_t *obj = fldCharaSprPool->obj;
        (obj + (s16)hit->objIndex)->flags |= 8;
    }
    sys->checkRunningNopCB(slot->group, slot->index);
    return 0;
}
#else
INCLUDE_ASM(efcDarkNovaKaiserInitHit);
#endif

INCLUDE_ASM(efcDarkNovaKaiserInitFade);
INCLUDE_ASM(efcDarkNovaKaiserUpdateFade);
INCLUDE_ASM(efcDarkNovaKaiserInitTarget);
INCLUDE_ASM(efcDarkNovaKaiserInitBurst);
INCLUDE_ASM(efcDarkNovaKaiserUpdateBurst);
INCLUDE_ASM(efcSkillDarkNovaKaiser);
INCLUDE_ASM(efcDarkNovaKaiserUpdateHit);
INCLUDE_ASM(efcDarkNovaKaiserUpdateTarget);
