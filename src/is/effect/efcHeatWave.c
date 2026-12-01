#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcHeatWave.h"

INCLUDE_ASM(efcSkillHeatWave);
INCLUDE_ASM(efcHeatWaveInitModel);

s32 efcHeatWaveUpdateModel(efcHeatWaveModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcHeatWaveInitHit);
INCLUDE_ASM(efcHeatWaveHitMain);
INCLUDE_ASM(efcHeatWaveUpdateHit);
INCLUDE_ASM(efcDeathboundInitModel);

s32 efcDeathboundUpdateModel(efcDeathboundModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillDeathbound);
INCLUDE_ASM(efcDeathboundInitHit);
INCLUDE_ASM(efcDeathboundHitMain);
INCLUDE_ASM(efcDeathboundUpdateHit);
INCLUDE_ASM(efcDoublePierceInitAttack);
INCLUDE_ASM(efcDoublePierceUpdateAttack);
INCLUDE_ASM(efcDoublePierceInitHit);
INCLUDE_ASM(efcSkillDoublePierce);
INCLUDE_ASM(efcDoublePierceUpdateHit);
