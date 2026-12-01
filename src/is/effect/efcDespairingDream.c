#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcDespairingDream.h"

INCLUDE_ASM(efcSkillReminiscenceWave);
INCLUDE_ASM(efcReminiscenceWaveInitHit);

s32 efcReminiscenceWaveUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcReminiscenceWaveHitMain);
INCLUDE_ASM(efcReminiscenceWaveInitModel);
INCLUDE_ASM(efcReminiscenceWaveUpdateModel);
INCLUDE_ASM(efcDelusionChannelingInitModel);

s32 efcDelusionChannelingUpdateModel(efcChannelingModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillDelusionChanneling);
INCLUDE_ASM(efcDelusionChannelingInitHit);

s32 efcDelusionChannelingUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcDelusionChannelingHitMain);
INCLUDE_ASM(efcDespairingDreamInitModel);
INCLUDE_ASM(efcDespairingDreamInitLight);
INCLUDE_ASM(efcDespairingDreamUpdateLight);
INCLUDE_ASM(efcSkillDespairingDream);
INCLUDE_ASM(efcDespairingDreamInitSprite);
INCLUDE_ASM(efcDespairingDreamHitMain);
INCLUDE_ASM(efcDespairingDreamEmitParticle);
INCLUDE_ASM(efcDespairingDreamUpdateSprite);
INCLUDE_ASM(efcDespairingDreamUpdateModel);
