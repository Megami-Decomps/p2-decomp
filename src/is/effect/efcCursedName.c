#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcCursedName.h"

INCLUDE_ASM(efcSkillCursedName);
INCLUDE_ASM(efcCursedNameInitModel);

s32 efcCursedNameUpdateModel(efcCursedNameModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcCursedNameInitRing);
INCLUDE_ASM(efcCursedNameUpdateRing);
INCLUDE_ASM(efcCursedNameInitSprite);
INCLUDE_ASM(efcCursedNameUpdateSprite);
INCLUDE_ASM(efcCursedNameHitMain);
