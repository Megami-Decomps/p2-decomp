#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcMarvelousDance.h"

INCLUDE_ASM(efcSkillMarvelousDance);
INCLUDE_ASM(efcMarvelousDanceInitModel);

s32 efcMarvelousDanceUpdateModel(efcMarvelousDanceModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcMarvelousDanceInitShard);
INCLUDE_ASM(efcMarvelousDanceUpdateShard);
INCLUDE_ASM(efcMarvelousDanceHitMain);
INCLUDE_ASM(efcBlowAKissInitHit);
INCLUDE_ASM(efcBlowAKissUpdateHit);
INCLUDE_ASM(efcSkillBlowAKiss);
