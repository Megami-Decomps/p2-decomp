#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcGodHand.h"

INCLUDE_ASM(efcSkillGodHand);
INCLUDE_ASM(efcGodHandInitModel);

s32 efcGodHandUpdateModel(efcGodHandModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcGodHandInitShard);
INCLUDE_ASM(efcGodHandUpdateShard);
INCLUDE_ASM(efcGodHandInitHit);
INCLUDE_ASM(efcGodHandUpdateHit);
INCLUDE_ASM(efcGodHandInitHit2);
INCLUDE_ASM(efcGodHandUpdateHit2);
INCLUDE_ASM(efcGodHandHitMain);
