#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcThunderousFuryEX.h"

INCLUDE_ASM(efcSkillThunderousFuryEX);
INCLUDE_ASM(efcThunderousFuryEXInitModel);

s32 efcThunderousFuryEXUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcThunderousFuryEXInitHit);
INCLUDE_ASM(efcThunderousFuryEXHitMain);
INCLUDE_ASM(efcThunderousFuryEXUpdateHit);
