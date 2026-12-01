#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcWingFlap.h"

INCLUDE_ASM(efcSkillSonicBullet);
INCLUDE_ASM(efcSonicBulletInitModel);

s32 efcSonicBulletUpdateModel(efcSonicBulletModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSonicBulletInitHit);
INCLUDE_ASM(efcSonicBulletInitSprite);
INCLUDE_ASM(efcSonicBulletUpdateSprite);
INCLUDE_ASM(efcSonicBulletHitMain);
INCLUDE_ASM(efcSonicBulletUpdateHit);
INCLUDE_ASM(efcSpinningShotInitAttack);
INCLUDE_ASM(efcSpinningShotUpdateAttack);
INCLUDE_ASM(efcSkillSpinningShot);
INCLUDE_ASM(efcSpinningShotInitShard);
INCLUDE_ASM(efcSpinningShotUpdateShard);
INCLUDE_ASM(efcSpinningShotInitHit);
INCLUDE_ASM(efcSpinningShotHitMain);
INCLUDE_ASM(efcSpinningShotUpdateHit);
INCLUDE_ASM(efcNeedleRushInitShard);
INCLUDE_ASM(efcNeedleRushUpdateShard);
INCLUDE_ASM(efcNeedleRushInitHit);
INCLUDE_ASM(efcSkillNeedleRush);
INCLUDE_ASM(efcNeedleRushUpdateHit);
INCLUDE_ASM(efcVenomNeedleInitShard);
INCLUDE_ASM(efcVenomNeedleUpdateShard);
INCLUDE_ASM(efcVenomNeedleInitHit);
INCLUDE_ASM(efcSkillVenomNeedle);
INCLUDE_ASM(efcVenomNeedleUpdateHit);
INCLUDE_ASM(efcDreamNeedleInitShard);
INCLUDE_ASM(efcDreamNeedleUpdateShard);
INCLUDE_ASM(efcDreamNeedleInitHit);
INCLUDE_ASM(efcSkillDreamNeedle);
INCLUDE_ASM(efcDreamNeedleUpdateHit);
INCLUDE_ASM(efcPressureNeedleInitShard);
INCLUDE_ASM(efcPressureNeedleUpdateShard);
INCLUDE_ASM(efcPressureNeedleInitHit);
INCLUDE_ASM(efcSkillPressureNeedle);
INCLUDE_ASM(efcPressureNeedleUpdateHit);
INCLUDE_ASM(efcAcidInitSprite);
INCLUDE_ASM(efcSkillAcid);
INCLUDE_ASM(efcAcidUpdateSprite);
INCLUDE_ASM(efcWingFlapInitModel);

s32 efcWingFlapUpdateModel(efcWingFlapModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcWingFlapInitShard);
INCLUDE_ASM(efcWingFlapUpdateShard);
INCLUDE_ASM(efcWingFlapInitMove);
INCLUDE_ASM(efcWingFlapUpdateMove);
INCLUDE_ASM(efcSkillWingFlap);
INCLUDE_ASM(efcWingFlapInitHit);

s32 efcWingFlapUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcWingFlapHitMain);
