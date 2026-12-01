#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcSuristi.h"

INCLUDE_ASM(efcSkillSuristi);
INCLUDE_ASM(efcSuristiInitModel);

s32 efcSuristiUpdateModel(efcSuristiModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSuristiUpdateModelProc);
INCLUDE_ASM(efcSuristiHitMainProc);
INCLUDE_ASM(efcSuristiHitMain);
INCLUDE_ASM(efcSuristiInitShard);
INCLUDE_ASM(efcSuristiEmitParticle);
INCLUDE_ASM(efcSuristiUpdateShard);
INCLUDE_ASM(efcBalzacaiaInitSprite);
INCLUDE_ASM(efcBalzacaiaUpdateSprite);
INCLUDE_ASM(efcSkillBalzacaia);
