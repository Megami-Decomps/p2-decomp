#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcDashingStrike.h"

INCLUDE_ASM(efcStunClawEXInitModel);

s32 efcStunClawEXUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcStunClawEXInitHit);
INCLUDE_ASM(efcSkillStunClawEX);
INCLUDE_ASM(efcStunClawEXUpdateHit);
INCLUDE_ASM(efcDashingStrikeInitModel);

s32 efcDashingStrikeUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcDashingStrikeInitShard);
INCLUDE_ASM(efcDashingStrikeInitBurst);

#ifdef NON_MATCHING
/* 25 of 27 words differ: retest */
s32 efcDashingStrikeUpdateBurst(char *elem)
{
    utlPool_t *v1;
    utlPool_t *v2;
    s32 n;

    v1 = (utlPool_t *)(elem + 12);
    v2 = (utlPool_t *)(elem + 52);
    efcDashingStrikeBuf = (s32 *)(elem + 836);
    utlPoolUpdate(v1);
    utlPoolUpdate(v2);
    n = utlPoolCount(v1);
    n = n + utlPoolCount(v2);
    return n ? 0 : -1;
}
#else
INCLUDE_ASM(efcDashingStrikeUpdateBurst);
#endif

INCLUDE_ASM(efcDashingStrikeInitHideUnit);
INCLUDE_ASM(efcDashingStrikeUpdateHideUnit);
INCLUDE_ASM(efcSkillDashingStrike);

s32 efcDashingStrikeInitHit(efcObj_t *obj)
{
  efcSlot_t *v1;
  efcSys_t *v2;

  v1 = efcDashingStrikeSlot;
  v2 = efcDashingStrikeSys;
  obj->slot = efcDashingStrikeSlot;
  ((void (*)(u32, u32))v2->checkRunningNopCB)(v1->group, v1->index);
  return 0;
}

s32 efcDashingStrikeUpdateHit(void *elem)
{
    return -1;
}

INCLUDE_ASM(efcDashingStrikeHitMain);
INCLUDE_ASM(efcDashingStrikeUpdateShard);
