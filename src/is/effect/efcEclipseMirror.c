#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcEclipseMirror.h"

INCLUDE_ASM(efcOmniDimensionDrawTarget);
INCLUDE_ASM(efcOmniDimensionInitSprite);
INCLUDE_ASM(efcOmniDimensionUpdateSprite);
INCLUDE_ASM(efcOmniDimensionInitTarget);
INCLUDE_ASM(efcOmniDimensionUpdateTarget);
INCLUDE_ASM(efcSkillOmniDimension);
INCLUDE_ASM(efcEclipseMirrorInitModel);

s32 efcEclipseMirrorUpdateModel(efcObj_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcEclipseMirrorInitMirror);
INCLUDE_ASM(efcEclipseMirrorUpdateMirror);
INCLUDE_ASM(efcEclipseMirrorUpdateShardSlow);
INCLUDE_ASM(efcEclipseMirrorUpdateShardFast);
INCLUDE_ASM(efcSkillEclipseMirror);
INCLUDE_ASM(efcEclipseMirrorInitHitSprite);
INCLUDE_ASM(efcEclipseMirrorUpdateHitSprite);
INCLUDE_ASM(efcEclipseMirrorHitMain);
INCLUDE_ASM(efcEclipseMirrorInitShardSlow);
INCLUDE_ASM(efcEclipseMirrorInitShardFast);
INCLUDE_ASM(efcTerrorFortuneInitModel);

s32 efcTerrorFortuneUpdateModel(efcObj_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

s32 efcTerrorFortuneInitHit(efcObj_t *obj)
{
  efcSlot_t *v1;
  efcSys_t *v2;

  v1 = efcTerrorFortuneSlot;
  v2 = efcTerrorFortuneSys;
  obj->slot = efcTerrorFortuneSlot;
  ((void (*)(u32, u32))v2->checkRunningNopCB)(v1->group, v1->index);
  return 0;
}

s32 efcTerrorFortuneUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcTerrorFortuneHitMain);
INCLUDE_ASM(efcSkillTerrorFortune);
INCLUDE_ASM(efcDemonicBreathUpdateCloud);
INCLUDE_ASM(efcSkillDemonicBreath);
INCLUDE_ASM(efcDemonicBreathInitHit);

s32 efcDemonicBreathUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcDemonicBreathHitMain);
INCLUDE_ASM(efcDemonicBreathInitCloud);
INCLUDE_ASM(efcFireBreathUpdateCloud);
INCLUDE_ASM(efcSkillFireBreath);
INCLUDE_ASM(efcFireBreathInitHit);

s32 efcFireBreathUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcFireBreathHitMain);
INCLUDE_ASM(efcFireBreathInitCloud);
INCLUDE_ASM(efcIceBreathUpdateCloud);
INCLUDE_ASM(efcSkillIceBreath);
INCLUDE_ASM(efcIceBreathInitHit);

s32 efcIceBreathUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcIceBreathHitMain);
INCLUDE_ASM(efcIceBreathInitCloud);
INCLUDE_ASM(efcPoisonBreathUpdateCloud);
INCLUDE_ASM(efcSkillPoisonBreath);
INCLUDE_ASM(efcPoisonBreathInitHit);

s32 efcPoisonBreathUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcPoisonBreathHitMain);
INCLUDE_ASM(efcPoisonBreathInitCloud);
INCLUDE_ASM(efcMirageBreathUpdateCloud);
INCLUDE_ASM(efcSkillMirageBreath);
INCLUDE_ASM(efcMirageBreathInitHit);

s32 efcMirageBreathUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcMirageBreathHitMain);
INCLUDE_ASM(efcMirageBreathInitCloud);
