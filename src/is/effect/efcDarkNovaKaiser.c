#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcDarkNovaKaiser.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"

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
/* 32 of 49 words differ: 32 of 49 off, all register choice: gcc keeps the loaded slot in a1 and retail in v0 (a1 = slot+28 is computed after the load); single-load local, direct checkRunningNopCB call tried */
s32 efcDarkNovaKaiserInitHit(efcDarkNovaKaiserHit_t *a1)
{
    efcSlot_t *v1;
    evtInitAtexListWork_t *animData;
    s16 *anim;
    s16 v5;
    efcSys_t *v6;
    s32 v7;
    efcSlot_t *v8;

    v1 = efcDarkNovaKaiserSlot;
    animData = v1->animData;
    anim = (s16 *)v1->anim;
    a1->slot = (s32)v1;
    v5 = sprObjCreate(&v1->x, &v1->attr, anim, animData);
    a1->objIndex = v5;
    sprObjSetAnim(v5, 0, 0);
    v6 = efcDarkNovaKaiserSys;
    v7 = a1->hdr.serial & 1;
    v8 = efcDarkNovaKaiserSlot;
    a1->scale = 4096;
    if (v7)
        fldCharaSprPool->obj[(s16)a1->objIndex].flags |= 8;
    v6->checkRunningNopCB(v8->group, v8->index);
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
