#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcGiganticFist.h"

INCLUDE_ASM(efcGiganticFistInitModel);

s32 efcGiganticFistUpdateModel(efcGiganticFistModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcGiganticFistInitHit);
INCLUDE_ASM(efcSkillGiganticFist);
INCLUDE_ASM(efcGiganticFistUpdateHit);
