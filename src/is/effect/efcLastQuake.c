#include "common.h"
#include "battle/btlCamera.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcLastQuake.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "facility/fclPersona.h"
#include "lib/crt/crt0.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"

INCLUDE_ASM(efcSkillMaxiTempest);
INCLUDE_ASM(efcMaxiTempestInitSprite);
INCLUDE_ASM(efcMaxiTempestHitMain);
INCLUDE_ASM(efcMaxiTempestUpdateSprite);
INCLUDE_ASM(efcDragonFlightInitSprite);
INCLUDE_ASM(efcSkillDragonFlight);
INCLUDE_ASM(efcDragonFlightUpdateSprite);
INCLUDE_ASM(efcNightmareStormRotateVec);

s32 efcNightmareStormInitModel(efcObj_t *obj)
{
    efcSlot_t *slot;
    s16 index;
    s32 tpage;
    s16 clut;

    slot = efcNightmareStormSlot;
    tpage = ((slot->tpageY & 0x100) >> 4) | ((slot->tpageX & 0x3FF) >> 6) | ((slot->tpageY & 0x200) << 2) | 0xC0;
    clut = (slot->clutY << 6) | ((slot->clutX >> 4) & 0x3F);
    obj->slot = slot;
    index = btlDebugFuncTableProcId0(slot->valueB, (u32 *)slot->ptrC, tpage, clut, &efcNightmareStormCenter, 0);
    obj->sprObjB = index;
    btlCheckEffectSlotUsedSet(index);
    return 0;
}

s32 efcNightmareStormUpdateModel(efcObj_t *obj)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(obj->sprObjB);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcNightmareStormUpdateRing);
INCLUDE_ASM(efcNightmareStormInitBurst);
INCLUDE_ASM(efcNightmareStormUpdateBurst);
INCLUDE_ASM(efcSkillNightmareStorm);
INCLUDE_ASM(efcNightmareStormInitLift);
INCLUDE_ASM(efcNightmareStormUpdateLift);
INCLUDE_ASM(efcNightmareStormHitMain);
INCLUDE_ASM(efcNightmareStormInitRing);
INCLUDE_ASM(efcLastQuakeRotateVec);
INCLUDE_ASM(efcLastQuakeDrawSprite);
INCLUDE_ASM(efcLastQuakeInitModel);

s32 efcLastQuakeUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcLastQuakeUpdateRock);
INCLUDE_ASM(efcLastQuakeInitShake);
INCLUDE_ASM(efcLastQuakeUpdateShake);
INCLUDE_ASM(efcSkillLastQuake);
INCLUDE_ASM(efcLastQuakeUpdateDebris);

s32 efcLastQuakeInitHit(efcObj_t *obj)
{
    efcSlot_t *v1;
    efcSys_t *v2;

    v1 = efcLastQuakeSlot;
    v2 = efcLastQuakeSys;
    obj->slot = efcLastQuakeSlot;
    v2->checkRunningNopCB(v1->group, v1->index);
    return -1;
}

INCLUDE_ASM(efcLastQuakeHitMain);
INCLUDE_ASM(efcLastQuakeInitRock);
INCLUDE_ASM(efcLastQuakeInitDebris);
INCLUDE_ASM(efcLastQuakeUpdateHit);
INCLUDE_ASM(efcBoulderSmashRotateVec);
INCLUDE_ASM(efcBoulderSmashInitRock);
INCLUDE_ASM(efcBoulderSmashInitShard);
INCLUDE_ASM(efcBoulderSmashUpdateShard);

#ifdef NON_MATCHING
/* shared return and pool-count block layout shifts subsequent instructions (94 positional words differ) */
s32 efcSkillBoulderSmash(efcSys_t *sys)
{
    efcBoulderSmashPools_t *pools;
    efcSlot_t *slot;
    s32 *frames;
    s32 frame;
    s32 first;
    s32 i;

    efcBoulderSmashSysCopy = sys;
    efcBoulderSmashSlotCopy = sys->slotCur;
    efcBoulderSmashSys = sys;
    slot = efcBoulderSmashSlot = sys->slotCur;
    if (slot->frame == 0) {
        u32 position[3];
        efcRec44_t *source;
        s16 *offset = efcBoulderSmashCameraOfs;

        sys->alloc(sizeof(*pools));
        pools = efcBoulderSmashSlot->pool;
        efcBoulderSmashPools = pools;
        utlPoolInit(&pools->rock, 1, sizeof(efcObj_t),
                    (s32 (*)(void *))efcBoulderSmashInitRock,
                    (s32 (*)(void *))efcBoulderSmashUpdateRock);
        utlPoolInit(&efcBoulderSmashPools->shards, 16, sizeof(efcBoulderSmashInitShardWork_t),
                    (s32 (*)(void *))efcBoulderSmashInitShard,
                    (s32 (*)(void *))efcBoulderSmashUpdateShard);
        source = &efcBoulderSmashSys->recEnd[2];
        position[0] = source->obj + offset[0];
        position[1] = source->countB + offset[1];
        position[2] = source->serialB + offset[2];
        btlCameraMoveTo(position, 512);
    }

    frames = efcBoulderSmashFrames;
    pools = efcBoulderSmashSlot->pool;
    efcBoulderSmashPools = pools;
    if (efcBoulderSmashSlot->frame == frames[1])
        utlPoolAlloc(&pools->rock);
    frame = efcBoulderSmashSlot->frame;
    first = frames[0];
    if (frame >= first) {
        if (frame < frames[2]) {
            if (((frame - first) ^ 1) & 1) {
                i = 3;
                do {
                    --i;
                    utlPoolAlloc(&efcBoulderSmashPools->shards);
                } while (i != 0);
                utlPoolUpdate(&efcBoulderSmashPools->rock);
                utlPoolUpdate(&efcBoulderSmashPools->shards);
                if (__builtin_expect(utlPoolCount(&efcBoulderSmashPools->rock) == 0, 0))
                    goto countShards;
                return 1;
            }
        }
    }
    utlPoolUpdate(&efcBoulderSmashPools->rock);
    utlPoolUpdate(&efcBoulderSmashPools->shards);
    if (utlPoolCount(&efcBoulderSmashPools->rock))
        return 1;
countShards:
    if (utlPoolCount(&efcBoulderSmashPools->shards))
        return 1;
    return 0;
}
#else
INCLUDE_ASM(efcSkillBoulderSmash);
#endif

INCLUDE_ASM(efcBoulderSmashUpdateRock);
INCLUDE_ASM(efcCraggyFangRotateVec);
INCLUDE_ASM(efcCraggyFangInitRock);

s32 efcCraggyFangUpdateShard(efcObj_t *obj)
{
    s32 idx;
    sprObj_t *p;

    idx = obj->sprObjB;
    p = &fldCharaSprPool->obj[idx];
    if (!p->sprObjCreateState || p->sprObjCreateState == 3) {
        sprObjFree(idx);
        return -1;
    }
    p->scale = obj->index;
    efcCraggyFangSys->checkRunningNop(
        p, efcCraggyFangRec, &obj->sprObj);
    return 0;
}

INCLUDE_ASM(efcCraggyFangUpdateFang);
INCLUDE_ASM(efcSkillCraggyFang);
INCLUDE_ASM(efcCraggyFangInitHitRock);
INCLUDE_ASM(efcCraggyFangInitHitShard);
INCLUDE_ASM(efcCraggyFangUpdateHitShard);
INCLUDE_ASM(efcCraggyFangHitMain);
INCLUDE_ASM(efcCraggyFangInitShard);
INCLUDE_ASM(efcCraggyFangInitFang);
INCLUDE_ASM(efcCraggyFangEmitBurst);
INCLUDE_ASM(efcCraggyFangUpdateHitRock);
INCLUDE_ASM(efcCraggyFangUpdateRock);
