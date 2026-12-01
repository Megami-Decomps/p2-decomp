#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcEarthsAnger.h"

INCLUDE_ASM(efcSkillHurricane);
INCLUDE_ASM(efcHurricaneInitHit);
INCLUDE_ASM(efcHurricaneUpdateHit);
INCLUDE_ASM(efcHurricaneInitShard);
INCLUDE_ASM(efcHurricaneUpdateShard);
INCLUDE_ASM(efcHurricaneHitMain);
INCLUDE_ASM(efcCrossFortuneInitModel);

s32 efcCrossFortuneUpdateModel(efcCrossFortuneModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcCrossFortuneInitHit);

s32 efcCrossFortuneUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcCrossFortuneHitMain);
INCLUDE_ASM(efcSkillCrossFortune);
INCLUDE_ASM(efcRockfallRotateVec);
INCLUDE_ASM(efcRockfallInitHit);
INCLUDE_ASM(efcRockfallInitShard);
INCLUDE_ASM(efcRockfallUpdateShard);
INCLUDE_ASM(efcSkillRockfall);
INCLUDE_ASM(efcRockfallUpdateHit);
INCLUDE_ASM(efcEarthsAngerRotateVec);
INCLUDE_ASM(efcSkillEarthsAnger);
INCLUDE_ASM(efcEarthsAngerInitHit);
INCLUDE_ASM(efcEarthsAngerInitShard);
INCLUDE_ASM(efcEarthsAngerUpdateShard);
INCLUDE_ASM(efcEarthsAngerHitMain);
INCLUDE_ASM(efcEarthsAngerUpdateHit);
