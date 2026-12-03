#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcFlameCut.h"
#include "system/sysBoot.h"

INCLUDE_ASM(efcFlameCutInitModel);

s32 efcFlameCutUpdateModel(efcFlameCutModel_t *a1)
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
/* 13 of 31 words differ: x/attr closed; 13 off: seh after sprObjCreate (needs s16 return, proto_fixes) and v0/v1 for 4096 (needs s32 sprObjSetAnim, proto_fixes); cb cast to void(s32,s32) as in efcFrenzy fixed the jalr regs */
s32 efcFlameCutInitHit(efcObj_t *a1)
{
    efcSlot_t *slot;
    s32 sprObj;

    slot = efcFlameCutSlot;
    a1->slot = slot;
    ((void (*)(s32, s32))efcFlameCutSys->checkRunningNopCB)(slot->group, slot->index);
    sprObj = sprObjCreate(&a1->slot->x, &a1->slot->attr, a1->slot->anim, a1->slot->animData);
    a1->index = sprObj;
    sprObjSetAnim(sprObj, 0, 0);
    a1->sprObjB = 4096;
    return 0;
}
#else
INCLUDE_ASM(efcFlameCutInitHit);
#endif

INCLUDE_ASM(efcSkillFlameCut);
INCLUDE_ASM(efcFlameCutUpdateHit);
