#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcFadeEntry.h"
#include "effect/efcOhm.h"

INCLUDE_ASM(efcSkillMeteorCrushRun);
INCLUDE_ASM(efcSkillMeteorCrush);
INCLUDE_ASM(efcMeteorCrushInitModel);

s32 efcMeteorCrushUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcMeteorCrushUpdateShard);
INCLUDE_ASM(efcMeteorCrushInitHit);
INCLUDE_ASM(efcMeteorCrushUpdateHit);
INCLUDE_ASM(efcMeteorCrushInitHit2);
INCLUDE_ASM(efcMeteorCrushHitMain);
INCLUDE_ASM(efcMeteorCrushInitShard);
INCLUDE_ASM(efcMeteorCrushInitHitShard);
INCLUDE_ASM(efcMeteorCrushUpdateHit2);
INCLUDE_ASM(efcGrandCrossInitModel);

s32 efcGrandCrossUpdateModel(efcGrandCrossModel_t *a1)
{
    if (btlCheckEffectSlotUsed(a1->sprObj)) {
        return 0;
    }
    efcSetEffectId(4096);
    return -1;
}

INCLUDE_ASM(efcGrandCrossInitSprite);
INCLUDE_ASM(efcGrandCrossUpdateSprite);
INCLUDE_ASM(efcSkillGrandCross);

s32 efcSkillGrandCrossRetMRun(efcObj_t *obj)
{
    efcSlot_t *v1;
    efcSys_t *v2;

    v1 = efcGrandCrossSlot;
    v2 = efcGrandCrossSys;
    obj->index = 4096;
    obj->slot = v1;
    ((void (*)(s32, s32))v2->checkRunningNopCB)(v1->group, v1->index);
    return 0;
}

s32 efcSkillGrandCrossRetM1(void *elem)
{
    return -1;
}

INCLUDE_ASM(efcGrandCrossHitMain);
INCLUDE_ASM(efcOhmInitModel);

s32 efcOhmUpdateModel(efcOhmModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcOhmInitHit);
INCLUDE_ASM(efcOhmInitSprite);
INCLUDE_ASM(efcOhmUpdateSprite);
INCLUDE_ASM(efcOhmInitTrail);
INCLUDE_ASM(efcOhmUpdateTrail);
INCLUDE_ASM(efcOhmUpdateTrailRetRun);
INCLUDE_ASM(efcOhmUpdateTrailRetUpdate);

s32 efcOhmUpdateTrailRet0(void *elem)
{
    return 0;
}

s32 efcOhmUpdateFade(efcOhmFade_t *a1)
{
    if ((s16)a1->cancelIndex == efcOhmFrames[3])
        efcSetFadeEntry(0, 1, 1, -1, 255, 256);
    if ((s16)a1->cancelIndex == efcOhmFrames[4])
        efcSetFadeEntry(0, 1, 0, -1, 0, 128);
    if ((s16)a1->cancelIndex == efcOhmFrames[5])
        return -1;
    return 0;
}

INCLUDE_ASM(efcSkillOhmSet);
INCLUDE_ASM(efcSkillOhm);
INCLUDE_ASM(efcOhmCalcHitStepProc);
INCLUDE_ASM(efcOhmCalcHitStep);
INCLUDE_ASM(efcOhmUpdateHit);
