#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcBash.h"

INCLUDE_ASM(efcBashInitModel);

s32 efcBashUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcBashInitHit);
INCLUDE_ASM(efcBashInitMove);
INCLUDE_ASM(efcBashUpdateMove);
INCLUDE_ASM(efcSkillBash);
INCLUDE_ASM(efcBashUpdateHit);
