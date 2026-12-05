#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlProject.h"
#include "effect/efcCrescentMirror.h"
#include "effect/efcGry.h"
#include "effect/efcHolyArk.h"
#include "effect/efcSummonGuards.h"
#include "gte/gteMatrix.h"
#include "section/bss_0001.h"

INCLUDE_ASM(efcSkillDiamondDust);
INCLUDE_ASM(efcDiamondDustInitHit);

s32 efcDiamondDustUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcDiamondDustHitMain);
INCLUDE_ASM(efcDiamondDustInitShard);
INCLUDE_ASM(efcDiamondDustEmitParticle);
INCLUDE_ASM(efcDiamondDustUpdateShard);
INCLUDE_ASM(efcCrescentMirrorInitModel);

s32 efcCrescentMirrorUpdateModel(efcCrescentMirrorModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcCrescentMirrorInitMirror);
INCLUDE_ASM(efcCrescentMirrorUpdateMirror);

#ifdef NON_MATCHING
/* 10 real diffs: X and Z scale temporaries swap registers */
s32 efcCrescentMirrorUpdateShardSlow(efcMirrorShardSlow_t *a1)
{
    s32 spriteIndex = a1->valueB;
    s32 frame = a1->hdr.frame;
    sprObj_t *sprites = fldCharaSprPool->obj;
    sprObj_t *obj = &sprites[spriteIndex];
    s16 amplitude;
    s32 angle;
    s16 dz;
    s32 dx;
    s16 fade;
    efcSys_t *sys;
    SVECTOR offset;

    if (frame >= 9 || !obj->sprObjCreateState || obj->sprObjCreateState == 3) {
        sprObjFree(spriteIndex);
        return -1;
    }

    amplitude = rsin(((896 * frame) >> 3) + 1024);
    dz = a1->vz;
    dx = a1->vx;
    angle = a1->hdr.frame * 256;
    offset.vx = (dx * amplitude) >> 12;
    offset.vy = ((amplitude * a1->vy) >> 12) - 64;
    offset.vz = (amplitude * dz) >> 12;
    fade = rsin(angle);
    sys = efcCrescentMirrorShardSys;
    obj->fade = fade;
    obj->scale = a1->valueC;
    sys->checkRunningNopB(obj, &sys->rec[0][0].efcRec44S24, &offset);
    return 0;
}
#else
INCLUDE_ASM(efcCrescentMirrorUpdateShardSlow);
#endif

s32 efcCrescentMirrorUpdateShardFast(efcMirrorShardFast_t *a1)
{
    s32 spriteIndex = a1->valueB;
    s32 frame = a1->hdr.frame;
    sprObj_t *sprites = fldCharaSprPool->obj;
    sprObj_t *obj = &sprites[spriteIndex];
    s16 amplitude;
    s32 angle;
    s32 dx, dy, dz;
    s32 x, y, z;
    s16 fade;
    efcSys_t *sys;
    SVECTOR offset;

    if (frame >= 9 || !obj->sprObjCreateState || obj->sprObjCreateState == 3) {
        sprObjFree(spriteIndex);
        return -1;
    }

    amplitude = rsin(frame * 128);
    dy = a1->vy;
    dz = a1->vz;
    dx = a1->vx;
    angle = a1->hdr.frame * 256;
    y = (s32)((u32)amplitude * (u32)dy);
    z = (s32)((u32)amplitude * (u32)dz);
    x = dx * amplitude;
    offset.vy = (y >> 12) - 64;
    offset.vz = z >> 12;
    offset.vx = x >> 12;
    fade = rsin(angle);
    sys = efcCrescentMirrorShardSys;
    obj->fade = fade;
    obj->scale = a1->valueC;
    sys->checkRunningNopB(obj, &sys->rec[0][0].efcRec44S24, &offset);
    return 0;
}

INCLUDE_ASM(efcSkillCrescentMirror);
INCLUDE_ASM(efcCrescentMirrorInitShard);
INCLUDE_ASM(efcCrescentMirrorUpdateShard);
INCLUDE_ASM(efcCrescentMirrorHitMain);
INCLUDE_ASM(efcCrescentMirrorInitShardSlow);
INCLUDE_ASM(efcCrescentMirrorInitShardFast);
