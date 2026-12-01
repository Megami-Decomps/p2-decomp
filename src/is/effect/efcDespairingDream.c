#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcDespairingDream.h"

INCLUDE_ASM(efcSkillReminiscenceWave);

s32 efcReminiscenceWaveInitHit(efcObj_t *obj)
{
  efcSlot_t *v1;
  efcSys_t *v2;

  v1 = efcReminiscenceWaveSlot;
  v2 = efcReminiscenceWaveSys;
  obj->slot = efcReminiscenceWaveSlot;
  ((void (*)(u32, u32))v2->checkRunningNopCB)(v1->group, v1->index);
  return 0;
}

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

s32 efcDelusionChannelingInitHit(efcObj_t *obj)
{
  efcSlot_t *v1;
  efcSys_t *v2;

  v1 = efcDelusionChannelingSlot;
  v2 = efcDelusionChannelingSys;
  obj->slot = efcDelusionChannelingSlot;
  ((void (*)(u32, u32))v2->checkRunningNopCB)(v1->group, v1->index);
  return 0;
}

s32 efcDelusionChannelingUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcDelusionChannelingHitMain);
INCLUDE_ASM(efcDespairingDreamInitModel);

s32 efcDespairingDreamInitLight(s32 *elem)
{
    elem[2] = efcDespairingDreamSlot;
    return -1;
}

INCLUDE_ASM(efcDespairingDreamUpdateLight);
INCLUDE_ASM(efcSkillDespairingDream);
INCLUDE_ASM(efcDespairingDreamInitSprite);
INCLUDE_ASM(efcDespairingDreamHitMain);
INCLUDE_ASM(efcDespairingDreamEmitParticle);
INCLUDE_ASM(efcDespairingDreamUpdateSprite);
INCLUDE_ASM(efcDespairingDreamUpdateModel);
