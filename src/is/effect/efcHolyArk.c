#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcHolyArk.h"
#include "gte/gteMatrix.h"
#include "section/bss_0001.h"

INCLUDE_ASM(efcSkillBloodyDivorce);
INCLUDE_ASM(efcBloodyDivorceInitSprite);
INCLUDE_ASM(efcBloodyDivorceUpdateSprite);
INCLUDE_ASM(efcBloodyDivorceInitHit2);
INCLUDE_ASM(efcBloodyDivorceUpdateHit2);
INCLUDE_ASM(efcBloodyDivorceInitHit);
INCLUDE_ASM(efcBloodyDivorceHitMain);
INCLUDE_ASM(efcBloodyDivorceUpdateHit);
INCLUDE_ASM(efcYellInitHit);
INCLUDE_ASM(efcSkillYell);
INCLUDE_ASM(efcYellUpdateHit);
INCLUDE_ASM(efcVrilBlitzInitSprite);
INCLUDE_ASM(efcSkillVrilBlitz);
INCLUDE_ASM(efcVrilBlitzInitHit);
INCLUDE_ASM(efcVrilBlitzHitMain);
INCLUDE_ASM(efcVrilBlitzEmitParticle);
INCLUDE_ASM(efcVrilBlitzUpdateHit);
INCLUDE_ASM(efcVrilBlitzUpdateSprite);
INCLUDE_ASM(efcHolyArkInitModel);

s32 efcHolyArkUpdateModel(efcHolyArkModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcHolyArkInitCaster);

#ifdef NON_MATCHING
/* 1 of 50 words differ: retest */
s32 efcHolyArkUpdateCaster(efcHolyArkUpdateCasterWork_t *a1)
{
    sprObj_t *obj = &fldCharaSprPool->obj[a1->sprObj];

    if (obj->sprObjCreateState == 0 || obj->sprObjCreateState == 3) {
        sprObjFree(a1->sprObj);
        return -1;
    }
    if (a1->frame < 9)
        obj->fade = rsin(a1->frame << 7);
    efcHolyArkSys->checkRunningNop(obj, &efcHolyArkSys->rec[0][0].efcRec44P4, a1[1].pad_4);
    return 0;
}
#else
INCLUDE_ASM(efcHolyArkUpdateCaster);
#endif

INCLUDE_ASM(efcHolyArkUpdateShard);
INCLUDE_ASM(efcHolyArkInitSprite);
INCLUDE_ASM(efcSkillHolyArk);
INCLUDE_ASM(efcHolyArkInitHit);
INCLUDE_ASM(efcHolyArkHitMain);
INCLUDE_ASM(efcHolyArkInitShard);
INCLUDE_ASM(efcHolyArkEmitParticle);
INCLUDE_ASM(efcHolyArkUpdateHit);
INCLUDE_ASM(efcHolyArkUpdateSprite);
INCLUDE_ASM(efcHolyGrailInitModel);
INCLUDE_ASM(efcHolyGrailUpdateModel);
INCLUDE_ASM(efcSkillHolyGrail);
