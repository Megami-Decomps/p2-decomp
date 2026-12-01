#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcNornsBlink.h"

INCLUDE_ASM(efcSkillOneOnOne);
INCLUDE_ASM(efcOneOnOneInitModel);

s32 efcOneOnOneUpdateModel(efcOneOnOneModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcOneOnOneHitMain);
INCLUDE_ASM(efcNornsBlinkInitModel);
INCLUDE_ASM(efcNornsBlinkInitSprite);
INCLUDE_ASM(efcNornsBlinkUpdateSprite);
INCLUDE_ASM(efcSkillNornsBlink);
INCLUDE_ASM(efcNornsBlinkEmitParticle);
INCLUDE_ASM(efcNornsBlinkUpdateModel);
