#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcWindSlash.h"
#include "system/sysBoot.h"

INCLUDE_ASM(efcWindSlashInitModel);

s32 efcWindSlashUpdateModel(efcWindSlashModel_t *a1)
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
/* 22 of 31 words differ: callee loads: target loads the slot global first and keeps a1 in s0 with no saved slot; draft keeps slot in s1 across the call (24 words off, 8 register-only); reloading the global per use is worse (32) */
s32 efcWindSlashInitHit(efcObj_t *a1)
{
    efcSlot_t *slot;
    s16 v5;

    slot = efcWindSlashSlot;
    a1->slot = slot;
    efcWindSlashSys->checkRunningNopCB(slot->group, slot->index);
    v5 = sprObjCreate(&slot->x, &slot->attr, (s16 *)slot->anim, slot->animData);
    a1->index = v5;
    sprObjSetAnim(v5, 0, 0);
    a1->sprObjB = 4096;
    return 0;
}
#else
INCLUDE_ASM(efcWindSlashInitHit);
#endif

INCLUDE_ASM(efcSkillWindSlash);
INCLUDE_ASM(efcWindSlashUpdateHit);
