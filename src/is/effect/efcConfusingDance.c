#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcConfusingDance.h"

INCLUDE_ASM(efcSkillConfusingDance);
INCLUDE_ASM(efcConfusingDanceInitModel);

s32 efcConfusingDanceUpdateModel(efcConfusingDanceModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcConfusingDanceInitShard);
INCLUDE_ASM(efcConfusingDanceUpdateShard);
INCLUDE_ASM(efcConfusingDanceHitMain);
