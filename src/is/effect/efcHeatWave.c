#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcHeatWave.h"
#include "section/bss_0001.h"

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

INCLUDE_ASM(efcSkillDoublePierce);
INCLUDE_ASM(efcDoublePierceUpdateHit);
