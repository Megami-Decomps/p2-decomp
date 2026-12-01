#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcStraightSlash.h"

INCLUDE_ASM(efcStraightSlashInitModel);

s32 efcStraightSlashUpdateModel(efcStraightSlashModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcStraightSlashInitHit);
INCLUDE_ASM(efcSkillStraightSlash);
INCLUDE_ASM(efcStraightSlashUpdateHit);
