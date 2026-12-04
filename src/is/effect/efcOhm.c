#include "common.h"
#include "battle/btlCamera.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcFadeEntry.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "facility/fclPersona.h"
#include "facility/fclVelvetRoom.h"
#include "shop/shopSell.h"

INCLUDE_ASM(efcSkillMeteorCrushRun);

#ifdef NON_MATCHING
/* Final stop branch reloads the pool pointer before its running flag store instead of forwarding it afterward (2 words differ). */
s32 efcSkillMeteorCrush(efcSys_t *sys)
{
    efcMeteorCrushPool_t *pool;

    efcMeteorCrushSysCopy = sys;
    efcMeteorCrushSlotCopy = sys->slotCur;
    efcMeteorCrushSys = sys;
    efcMeteorCrushSlot = sys->slotCur;
    if (efcMeteorCrushSlot->frame == 0) {
        u32 position[3];
        efcRec44_t *source;

        sys->alloc(sizeof(efcMeteorCrushPool_t));
        pool = efcMeteorCrushSlot->pool;
        pool->work.running = pool->work.spawning = 1;
        efcMeteorCrushPools = pool;
        utlPoolInit(&pool->pool, 32, sizeof(efcMeteorCrushShard_t),
                    (s32 (*)(void *))efcMeteorCrushInitShard, (s32 (*)(void *))efcSkillMeteorCrushRun);
        efcMeteorCrushSys->playSe(NULL);
        source = &efcMeteorCrushSys->recEnd[2];
        position[0] = source->obj + efcMeteorCrushTable[0];
        position[1] = source->countB + efcMeteorCrushTable[1];
        position[2] = source->serialB + efcMeteorCrushTable[2];
        btlCameraMoveTo(position, 512);
    }

    if (efcMeteorCrushPools->work.spawning)
        utlPoolAlloc(&efcMeteorCrushPools->pool);
    utlPoolUpdate(&efcMeteorCrushPools->pool);
    pool = efcMeteorCrushPools;
    if (pool->work.spawning) {
        s32 frame = efcMeteorCrushSlot->frame;
        s32 elapsed, index;
        if (__builtin_expect(frame < efcMeteorCrushStartFrame, 0))
            goto done;
        elapsed = frame - efcMeteorCrushStartFrame;
        if (__builtin_expect((elapsed & 7) != 0, 0))
            goto done;
        index = elapsed / 8;
        if (__builtin_expect(efcMeteorCrushSys->rec[2][index].unit != -1, 1)) {
            s32 slot = efcMeteorCrushSys->initPoolsProcB(0, efcMeteorCrushHitMain);
            efcMeteorCrushSys->slotList[slot].index = index;
        } else {
            pool->work.spawning = 0;
        }
        pool = efcMeteorCrushPools;
        if (pool->work.spawning)
            goto done;
    }
    if (utlPoolCount(&pool->pool) == 0)
        goto stop;
done:
    return efcMeteorCrushPools->work.running;

stop:
    efcMeteorCrushSys->checkRunningNopBB(0);
    pool = efcMeteorCrushPools;
    pool->work.running = 0;
    goto done;
}
#else
INCLUDE_ASM(efcSkillMeteorCrush);
#endif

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
    v2->checkRunningNopCB(v1->group, v1->index);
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
