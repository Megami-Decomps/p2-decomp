#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcDarkYoung.h"

INCLUDE_ASM(efcSkillHulaOfMisfortune);
INCLUDE_ASM(efcHulaOfMisfortuneInitHit);
INCLUDE_ASM(efcHulaOfMisfortuneHitMain);
INCLUDE_ASM(efcHulaOfMisfortuneUpdateHit);
INCLUDE_ASM(efcProphecyInitModel);
INCLUDE_ASM(efcProphecyUpdateModel);
INCLUDE_ASM(efcSkillProphecy);
INCLUDE_ASM(efcProphecyInitHit);
INCLUDE_ASM(efcProphecyHitMain);
INCLUDE_ASM(efcProphecyUpdateHit);
INCLUDE_ASM(efcRInitModel_149);
INCLUDE_ASM(efcRInitSprite_149);
INCLUDE_ASM(efcRUpdateSprite_149);
INCLUDE_ASM(efcSkillR_149);
INCLUDE_ASM(efcRUpdateModel_149);
INCLUDE_ASM(efcRInitModel_150);
INCLUDE_ASM(efcRInitSprite_150);
INCLUDE_ASM(efcRUpdateSprite_150);
INCLUDE_ASM(efcSkillR_150);
INCLUDE_ASM(efcRUpdateModel_150);
INCLUDE_ASM(efcDarkYoungLegendInitModel);

s32 efcDarkYoungLegendUpdateModel(efcYoungLegendModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcDarkYoungLegendInitSprite);
INCLUDE_ASM(efcDarkYoungLegendUpdateSprite);
INCLUDE_ASM(efcDarkYoungLegendInitFade);
INCLUDE_ASM(efcDarkYoungLegendUpdateFade);
INCLUDE_ASM(efcDarkYoungLegendInitSprite2);
INCLUDE_ASM(efcSkillDarkYoungLegend);
INCLUDE_ASM(efcDarkYoungLegendInitHit);
INCLUDE_ASM(efcDarkYoungLegendHitMain);
INCLUDE_ASM(efcDarkYoungLegendEmitParticle);
INCLUDE_ASM(efcDarkYoungLegendUpdateHit);
INCLUDE_ASM(efcDarkYoungLegendUpdateSprite2);
INCLUDE_ASM(efcDarkMamagnaRotateVec);
INCLUDE_ASM(efcSkillDarkMamagna);
INCLUDE_ASM(efcDarkMamagnaInitHit);
INCLUDE_ASM(efcDarkMamagnaInitShard);
INCLUDE_ASM(efcDarkMamagnaUpdateShard);
INCLUDE_ASM(efcDarkMamagnaHitMain);
INCLUDE_ASM(efcDarkMamagnaUpdateHit);
