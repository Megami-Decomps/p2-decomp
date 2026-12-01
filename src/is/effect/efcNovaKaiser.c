#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcNovaKaiser.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"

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

#ifdef NON_MATCHING
/* 32 of 49 words differ: 32 words; retail addresses v1[3] from slot base with addiu 24 and loads 12(slot); ours recomputes base via [1] (addiu 28); effect sys checkRunningNopCB */
s32 efcNovaKaiserInitHit(efcNovaKaiserHit_t *a1)
{
    efcNovaKaiserModelSlot_t *v1 = efcNovaKaiserSlot;
    void *v3 = *(void **)&efcNovaKaiserSlot[1].count;
    s16 *pool = (s16 *)efcNovaKaiserSlot[1].pool;
    s16 v5;
    efcSys_t *v6;
    s32 v7;
    efcNovaKaiserModelSlot_t *v8;

    a1->slot = (s32)efcNovaKaiserSlot;
    v5 = sprObjCreate(&v1[3].pool, (u32 *)&v1[3].count, pool, v3);
    a1->objIndex = v5;
    sprObjSetAnim(v5, 0, 0);
    v6 = efcNovaKaiserSys;
    v7 = a1->hdr.serial & 1;
    v8 = efcNovaKaiserSlot;
    a1->scale = 4096;
    if (v7)
        fldCharaSprPool->obj[(s16)a1->objIndex].flags |= 8;
    v6->checkRunningNopCB(v8->count, v8->targetCount);
    return 0;
}
#else
INCLUDE_ASM(efcNovaKaiserInitHit);
#endif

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
