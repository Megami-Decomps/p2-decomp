#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcWheelOfFortune.h"

INCLUDE_ASM(efcTripleChargeRotateVec);
INCLUDE_ASM(efcTripleChargeInitModel);
INCLUDE_ASM(efcTripleChargeInitShard);
INCLUDE_ASM(efcTripleChargeUpdateShard);
INCLUDE_ASM(efcTripleChargeInitCasterExit);
INCLUDE_ASM(efcTripleChargeUpdateCasterExit);
INCLUDE_ASM(efcTripleChargeInitCasterReturn);
INCLUDE_ASM(efcTripleChargeUpdateCasterReturn);
INCLUDE_ASM(efcTripleChargeInitBurst);
INCLUDE_ASM(efcTripleChargeUpdateBurst);
INCLUDE_ASM(efcSkillTripleCharge);
INCLUDE_ASM(efcTripleChargeUpdateModel);
INCLUDE_ASM(efcDarkGrandCrossInitModel);
INCLUDE_ASM(efcDarkGrandCrossUpdateModel);
INCLUDE_ASM(efcDarkGrandCrossInitSprite);
INCLUDE_ASM(efcDarkGrandCrossUpdateSprite);
INCLUDE_ASM(efcSkillDarkGrandCross);
INCLUDE_ASM(efcSkillDarkGrandCrossRetMRun);

s32 efcSkillDarkGrandCrossRetM1(void *elem)
{
    return -1;
}

INCLUDE_ASM(efcDarkGrandCrossHitMain);
INCLUDE_ASM(efcHellFlowerInitModel);

s32 efcHellFlowerUpdateModel(efcHellFlowerModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillHellFlower);
INCLUDE_ASM(efcHellFlowerInitHit);
INCLUDE_ASM(efcHellFlowerUpdateHit);
INCLUDE_ASM(efcHellFlowerHitMain);
INCLUDE_ASM(efcWheelOfFortuneRotateVec);
INCLUDE_ASM(efcWheelOfFortuneInitModel);

s32 efcWheelOfFortuneUpdateModel(efcWheelOfFortuneModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillWheelOfFortune);
INCLUDE_ASM(efcWheelOfFortuneInitHit);
INCLUDE_ASM(efcWheelOfFortuneInitShard);
INCLUDE_ASM(efcWheelOfFortuneUpdateShard);
INCLUDE_ASM(efcWheelOfFortuneHitMain);
INCLUDE_ASM(efcWheelOfFortuneUpdateHit);
INCLUDE_ASM(efcWheelOfTimeInitModel);
INCLUDE_ASM(efcWheelOfTimeInitFade);
INCLUDE_ASM(efcWheelOfTimeUpdateFade);
INCLUDE_ASM(efcSkillWheelOfTime);
INCLUDE_ASM(efcWheelOfTimeUpdateModel);
INCLUDE_ASM(efcDynamicAgilaoInitCore_368);
INCLUDE_ASM(efcDynamicAgilaoInitBlast_368);

#ifdef NON_MATCHING
/* 2 of 18 words differ: lui of the global scheduled before addiu a0,44; address in a local and pool local tried, no change. obj[1].atomicBufulaBlast371 means the param type is wrong (bigger struct, member at 0x2C) */
s32 efcDynamicAgilaoUpdateBlast_368(efcObj_t *obj)
{
    u8 *blast = obj[1].atomicBufulaBlast371;
    utlPool_t *pool = (utlPool_t *)&obj->index;

    efcDynamicAgilaoBlast_368 = (s32)blast;
    utlPoolUpdate(pool);
    if (utlPoolCount(pool)) {
        return 0;
    }
    return -1;
}
#else
INCLUDE_ASM(efcDynamicAgilaoUpdateBlast_368);
#endif

INCLUDE_ASM(efcSkillDynamicAgilao_368);
INCLUDE_ASM(efcDynamicAgilaoUpdateCore_368);
INCLUDE_ASM(efcDynamicAgilaoInitCore_369);
INCLUDE_ASM(efcDynamicAgilaoInitBlast_369);

#ifdef NON_MATCHING
/* 2 of 18 words differ: nonmatch: 2 words, efcDynamicAgilaoBlast lo offset (link layout) */
s32 efcDynamicAgilaoUpdateBlast_369(efcObj_t *obj)
{
  utlPool_t *p_index;
  s32 v2;
  s32 v3;

  p_index = (utlPool_t *)&obj->index;
  efcDynamicAgilaoBlast_369 = (s32)obj[1].atomicBufulaBlast371;
  utlPoolUpdate((utlPool_t *)&obj->index);
  v2 = utlPoolCount(p_index);
  v3 = -1;
  if ( v2 )
    return 0;
  return v3;
}
#else
INCLUDE_ASM(efcDynamicAgilaoUpdateBlast_369);
#endif

INCLUDE_ASM(efcSkillDynamicAgilao_369);
INCLUDE_ASM(efcDynamicAgilaoUpdateCore_369);
INCLUDE_ASM(efcDynamicAgilaoInitCore_370);
INCLUDE_ASM(efcDynamicAgilaoInitBlast_370);
INCLUDE_ASM(efcDynamicAgilaoUpdateBlast_370);
INCLUDE_ASM(efcSkillDynamicAgilao_370);
INCLUDE_ASM(efcDynamicAgilaoUpdateCore_370);
INCLUDE_ASM(efcAtomicBufulaInitCore_371);
INCLUDE_ASM(efcAtomicBufulaUpdateCore_371);
INCLUDE_ASM(efcAtomicBufulaInitShard_371);
INCLUDE_ASM(efcAtomicBufulaUpdateShard_371);
INCLUDE_ASM(efcAtomicBufulaInitBlast_371);
INCLUDE_ASM(efcAtomicBufulaUpdateBlast_371);
INCLUDE_ASM(efcSkillAtomicBufula_371);
