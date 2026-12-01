#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcRecarm.h"
#include "title/ttlScreen.h"

INCLUDE_ASM(efcRecarmInitModel);

s32 efcRecarmUpdateModel(efcRecarmModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRecarmInitTarget);
INCLUDE_ASM(efcRecarmUpdateTarget);
INCLUDE_ASM(efcSkillRecarm);

#ifdef NON_MATCHING
/* 10 of 46 words differ: nonmatch 10: store order: retail stores slot before the &x/&attr args and dz before dy; gcc emits dy first for both source orders */
s32 efcRecarmInitShard(efcRecarmShard_t *a1)
{
    struct efcSlot_tag *v2;
    evtInitAtexListWork_t *animData;
    s16 *anim;
    s16 v5;
    s32 serial;

    v2 = efcRecarmSlot;
    animData = efcRecarmSlot->animData;
    anim = (s16 *)efcRecarmSlot->anim;
    a1->slot = efcRecarmSlot;
    v5 = sprObjCreate(&v2->x, &v2->attr, anim, animData);
    a1->sprObj = v5;
    sprObjSetAnim(v5, 0, 0);
    a1->scale = 4096;
    a1->dz = 16;
    a1->dy = -192;
    a1->dx = 0;
    a1->posX = 0;
    serial = a1->hdr.serial;
    a1->posY = ((serial << 10) + sysRand() % 1024 - 512) & 0xFFF;
    a1->posZ = 0;
    return 0;
}
#else
INCLUDE_ASM(efcRecarmInitShard);
#endif

INCLUDE_ASM(efcRecarmEmitParticle);
INCLUDE_ASM(efcRecarmUpdateShard);
