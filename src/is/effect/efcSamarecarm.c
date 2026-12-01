#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcSamarecarm.h"
#include "title/ttlScreen.h"

INCLUDE_ASM(efcSamarecarmInitModel);

s32 efcSamarecarmUpdateModel(efcSamarecarmModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSamarecarmInitTarget);
INCLUDE_ASM(efcSamarecarmUpdateTarget);
INCLUDE_ASM(efcSkillSamarecarm);

s32 efcSamarecarmInitShard(efcSamarecarmShard_t *a1)
{
    efcSlot_t *slot;
    s16 sprObj;
    s16 base;

    slot = efcSamarecarmSlot;
    a1->slot = slot;
    sprObj = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    a1->sprObj = sprObj;
    sprObjSetAnim(sprObj, 0, 0);
    a1->scale = 4096;
    a1->dy = -192;
    a1->dz = 16;
    a1->dx = 0;
    a1->posX = 0;
    base = a1->hdr.serial << 10;
    a1->posY = (base + sysRand() % 1024 - 512) & 0xFFF;
    a1->posZ = 0;
    return 0;
}

INCLUDE_ASM(efcSamarecarmEmitParticle);
INCLUDE_ASM(efcSamarecarmUpdateShard);
