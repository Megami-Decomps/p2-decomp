#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcSkill142.h"

INCLUDE_ASM(efcSkillR_142);
INCLUDE_ASM(efcRInitModel_142);

s32 efcRUpdateModel_142(efcRUpdateModel142Work_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRUpdateShard_142);
INCLUDE_ASM(efcRInitHitShard_142);
INCLUDE_ASM(efcRUpdateHitShard_142);
INCLUDE_ASM(efcRHitMain_142);
INCLUDE_ASM(efcRInitShard_142);
