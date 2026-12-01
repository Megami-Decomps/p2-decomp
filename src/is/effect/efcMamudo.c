#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcMamudo.h"

INCLUDE_ASM(efcSkillMamudo);
INCLUDE_ASM(efcMamudoInitModel);

s32 efcMamudoUpdateModel(efcMamudoModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcMamudoInitTrail);
INCLUDE_ASM(efcMamudoUpdateTrail);
INCLUDE_ASM(efcMamudoHitMain);
