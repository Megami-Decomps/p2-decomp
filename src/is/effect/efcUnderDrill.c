#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcUnderDrill.h"
#include "system/sysBoot.h"

INCLUDE_ASM(efcSkillDarkFieryFury);
INCLUDE_ASM(efcDarkFieryFuryInitModel);

s32 efcDarkFieryFuryUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcDarkFieryFuryInitHit);
INCLUDE_ASM(efcDarkFieryFuryHitMain);
INCLUDE_ASM(efcDarkFieryFuryUpdateHit);
INCLUDE_ASM(efcUnderDrillRotateVec);
INCLUDE_ASM(efcUnderDrillUpdateShard);
INCLUDE_ASM(efcSkillUnderDrill);
INCLUDE_ASM(efcUnderDrillUpdateHitShard);
INCLUDE_ASM(efcUnderDrillInitHit);
INCLUDE_ASM(efcUnderDrillHitMain);
INCLUDE_ASM(efcUnderDrillInitHitShard);
INCLUDE_ASM(efcUnderDrillEmitParticle);
INCLUDE_ASM(efcUnderDrillUpdateHit);
INCLUDE_ASM(efcUnderDrillInitShard);
INCLUDE_ASM(efcMG34InitFade);
INCLUDE_ASM(efcMG34UpdateFade);
INCLUDE_ASM(efcMG34InitSprite);
INCLUDE_ASM(efcMG34UpdateSprite);
INCLUDE_ASM(efcMG34InitHit);
INCLUDE_ASM(efcSkillMG34);
INCLUDE_ASM(efcMG34UpdateHit);

#ifdef NON_MATCHING
/* 18 of 37 words differ: x/attr closed; 18 off from the seh only (s16 sprObjCreate, proto_fixes); code before it matches; tail likely also needs s32 sprObjSetAnim */
s32 efcLonginusCopyInitHit(efcObj_t *a1)
{
    efcSlot_t *slot;
    s32 sprObj;

    slot = efcLonginusCopySlot;
    a1->slot = slot;
    ((void (*)(s32, s32))efcLonginusCopySys->checkRunningNopCB)(slot->group, slot->index);
    sprObj = sprObjCreate(&a1->slot->x, &a1->slot->attr, a1->slot->anim, a1->slot->animData);
    a1->sprObjB = sprObj;
    sprObjSetAnim(sprObj, 0, 0);
    a1->index = 4096;
    ((void (*)(u32))efcLonginusCopySys->playSe)(0);
    return 0;
}
#else
INCLUDE_ASM(efcLonginusCopyInitHit);
#endif

INCLUDE_ASM(efcSkillLonginusCopy);
INCLUDE_ASM(efcLonginusCopyUpdateHit);
