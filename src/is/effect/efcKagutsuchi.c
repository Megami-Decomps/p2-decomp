#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcKagutsuchi.h"

INCLUDE_ASM(efcKagutsuchiInitModel);

s32 efcKagutsuchiUpdateModel(efcKagutsuchiModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcKagutsuchiInitSprite2);
INCLUDE_ASM(efcKagutsuchiUpdateSprite2);
INCLUDE_ASM(efcKagutsuchiUpdateShard);
INCLUDE_ASM(efcKagutsuchiInitSprite);
INCLUDE_ASM(efcSkillKagutsuchi);
INCLUDE_ASM(efcKagutsuchiInitHit);
INCLUDE_ASM(efcKagutsuchiHitMain);
INCLUDE_ASM(efcKagutsuchiInitShard);
INCLUDE_ASM(efcKagutsuchiEmitParticle);
INCLUDE_ASM(efcKagutsuchiUpdateHit);
INCLUDE_ASM(efcKagutsuchiUpdateSprite);
INCLUDE_ASM(efcHachimanInitModel);

s32 efcHachimanUpdateModel(efcHachimanModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcHachimanInitCaster);
INCLUDE_ASM(efcHachimanUpdateCaster);
INCLUDE_ASM(efcHachimanInitShard);
INCLUDE_ASM(efcHachimanUpdateShard);
INCLUDE_ASM(efcSkillHachiman);
INCLUDE_ASM(efcHachimanInitHitShard);
INCLUDE_ASM(efcHachimanUpdateHitShard);
INCLUDE_ASM(efcHachimanHitMain);
INCLUDE_ASM(efcMegaBlazeInitModel);

s32 efcMegaBlazeUpdateModel(efcMegaBlazeModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillMegaBlaze);
INCLUDE_ASM(efcMegaBlazeInitSprite);
INCLUDE_ASM(efcMegaBlazeHitMain);
INCLUDE_ASM(efcMegaBlazeUpdateSprite);
