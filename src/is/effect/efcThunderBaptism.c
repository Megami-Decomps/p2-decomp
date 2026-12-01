#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcThunderBaptism.h"

INCLUDE_ASM(efcSkillThunderBaptism);
INCLUDE_ASM(efcThunderBaptismInitHit);
INCLUDE_ASM(efcThunderBaptismInitLight);
INCLUDE_ASM(efcThunderBaptismUpdateLight);
INCLUDE_ASM(efcThunderBaptismHitMain);
INCLUDE_ASM(efcThunderBaptismUpdateHit);
INCLUDE_ASM(efcAsteroidBombInitModel);

s32 efcAsteroidBombUpdateModel(efcAsteroidBombModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcAsteroidBombInitHit);
INCLUDE_ASM(efcAsteroidBombInitShard);
INCLUDE_ASM(efcAsteroidBombUpdateShard);
INCLUDE_ASM(efcSkillAsteroidBomb);
INCLUDE_ASM(efcAsteroidBombUpdateHit);
