#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcSooperMegido.h"

INCLUDE_ASM(efcSkillSooperMegido);
INCLUDE_ASM(efcSooperMegidoInitHit);
INCLUDE_ASM(efcSooperMegidoUpdateHit);
INCLUDE_ASM(efcSooperMegidoHitMain);
INCLUDE_ASM(efcRInitSprite_401);
INCLUDE_ASM(efcRUpdateSprite_401);
INCLUDE_ASM(efcSkillR_401);
INCLUDE_ASM(efcR_402InitModel);

s32 efcR_402UpdateModel(efcR402Model_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillR_402);
INCLUDE_ASM(efcR_403InitModel);

s32 efcR_403UpdateModel(efcR403Model_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillR_403);
