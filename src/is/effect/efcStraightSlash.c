#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcStraightSlash.h"
#include "section/bss_0001.h"

INCLUDE_ASM(efcStraightSlashInitModel);

s32 efcStraightSlashUpdateModel(efcStraightSlashModel_t *a1)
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
/* 2 of 56 words differ: retest */
s32 efcStraightSlashInitHit(efcStraightSlashHit_t *a1)
{
    efcSlot_t *slot;
    efcRec44_t *rec;
    s16 id;
    s32 ret;

    a1->slot = efcStraightSlashSlot;
    efcStraightSlashSys->checkRunningNopCB(efcStraightSlashSlot->group, efcStraightSlashSlot->index);
    slot = a1->slot;
    rec = &efcStraightSlashSys->rec[slot->group][0] + slot->index;
    ret = -1;
    if (rec->unit != 0xFF && rec->mode != 0 && rec->mode != 127) {
        id = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
        a1->scale = id;
        sprObjSetAnim(id, 0, 0);
        ret = 0;
        a1->sprObj = 4096;
    }
    return ret;
}
#else
INCLUDE_ASM(efcStraightSlashInitHit);
#endif

INCLUDE_ASM(efcSkillStraightSlash);
INCLUDE_ASM(efcStraightSlashUpdateHit);
