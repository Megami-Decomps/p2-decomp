#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcThunderousFury.h"

INCLUDE_ASM(efcSkillThunderousFury);
INCLUDE_ASM(efcThunderousFuryInitModel);

s32 efcThunderousFuryUpdateModel(efcObj_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcThunderousFuryInitHit);
INCLUDE_ASM(efcThunderousFuryHitMain);
INCLUDE_ASM(efcThunderousFuryUpdateHit);
