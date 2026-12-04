#include "common.h"
#include "battle/btlBgTable22.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "contact/emtEmotion.h"
#include "effect/efcBufu.h"
#include "effect/efcEclipseMirror.h"
#include "effect/efcGry.h"
#include "effect/efcHolyArk.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSummonGuards.h"
#include "gte/gteMatrix.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"

INCLUDE_ASM(efcSkillBloodyDivorce);
INCLUDE_ASM(efcBloodyDivorceInitSprite);
INCLUDE_ASM(efcBloodyDivorceUpdateSprite);
INCLUDE_ASM(efcBloodyDivorceInitHit2);
INCLUDE_ASM(efcBloodyDivorceUpdateHit2);
INCLUDE_ASM(efcBloodyDivorceInitHit);

s32 efcBloodyDivorceHitMain(efcSys_t *sys)
{
    enum { ELEM_SIZE = 24 };
    efcBloodyDivorcePools_t *pools;
    s32 *frames;

    efcBloodyDivorceSysCopy = sys;
    efcBloodyDivorceSlotCopy = sys->slotCur;
    efcBloodyDivorceSlot = sys->slotCur;
    efcBloodyDivorceSys = sys;
    if (efcBloodyDivorceSlot->frame == 0) {
        sys->alloc(sizeof(*pools));
        pools = efcBloodyDivorceSlot->pool;
        efcBloodyDivorceHitPool = pools;
        utlPoolInit(&pools->sprite, 1, ELEM_SIZE,
                    (s32 (*)(void *))efcBloodyDivorceInitSprite, (s32 (*)(void *))efcBloodyDivorceUpdateSprite);
        utlPoolAlloc(&efcBloodyDivorceHitPool->sprite);
        utlPoolInit(&efcBloodyDivorceHitPool->hit2, 1, ELEM_SIZE,
                    (s32 (*)(void *))efcBloodyDivorceInitHit2, (s32 (*)(void *))efcBloodyDivorceUpdateHit2);
        utlPoolInit(&efcBloodyDivorceHitPool->hit, 1, ELEM_SIZE,
                    (s32 (*)(void *))efcBloodyDivorceInitHit, (s32 (*)(void *))efcBloodyDivorceUpdateHit);
        efcBloodyDivorceSys->playSe(NULL);
    }

    pools = efcBloodyDivorceSlot->pool;
    efcBloodyDivorceHitPool = pools;
    frames = efcBloodyDivorceHitTable;
    if (efcBloodyDivorceSlot->frame == frames[1]) {
        utlPoolAlloc(&pools->hit2);
        if (efcBloodyDivorceSlot->frame == frames[1]) {
            utlPoolAlloc(&efcBloodyDivorceHitPool->hit);
        }
    }
    utlPoolUpdate(&efcBloodyDivorceHitPool->sprite);
    utlPoolUpdate(&efcBloodyDivorceHitPool->hit2);
    utlPoolUpdate(&efcBloodyDivorceHitPool->hit);
    return utlPoolCount(&efcBloodyDivorceHitPool->sprite) ||
           utlPoolCount(&efcBloodyDivorceHitPool->hit2) ||
           utlPoolCount(&efcBloodyDivorceHitPool->hit);
}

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

s32 efcHolyArkUpdateCaster(efcHolyArkUpdateCasterWork_t *a1)
{
    sprObj_t *obj = &fldCharaSprPool->obj[a1->sprObj];

    if (obj->sprObjCreateState == 0 || obj->sprObjCreateState == 3) {
        sprObjFree(a1->sprObj);
        return -1;
    }
    if (a1->frame < 9)
        obj->fade = rsin(a1->frame << 7);
    efcHolyArkSys->checkRunningNop(obj, &efcHolyArkSys->rec[0][0].efcRec44P4, &a1->offset);
    return 0;
}

#ifdef NON_MATCHING
/* Transform scheduling and branch delay slots (87 positional word diffs; one instruction short) */
s32 efcHolyArkUpdateShard(efcHolyArkShard_t *shard)
{
    s32 color;
    union {
        SVECTOR vec;
        efcCalcDirAnglesWork_t angles;
    } offset;
    SVECTOR rotation;
    union {
        MATRIX matrix;
        struct {
            u32 m[5];
            s32 t[3];
        } words;
    } transform;
    SVECTOR *offsetVec = &offset.vec;
    MATRIX *matrix = &transform.matrix;
    s32 spriteIndex = shard->sprObj;
    s32 frame = shard->hdr.frame;
    sprObj_t *sprites = fldCharaSprPool->obj;
    sprObj_t *sprite = sprites + spriteIndex;
    u8 state;
    s16 angle;
    s16 height;
    s32 heightProduct;
    s32 heightAngle;
    s32 frameAngle;
    s16 rotY;

    if (frame >= 17 || (state = sprite->sprObjCreateState) == 0 || state == 3) {
        sprObjFree(spriteIndex);
        return -1;
    }

    heightAngle = frame * 64 + 1024;
    offsetVec->vx = shard->flags;
    height = shard->height;
    heightProduct = height * rsin(heightAngle);
    frameAngle = shard->hdr.frame * 256;
    offset.vec.vz = ((s32)((u32)frameAngle * shard->speed) >> 12) + 32;
    offset.vec.vy = heightProduct >> 12;
    rotation.vx = shard->rotX;
    rotation.vz = shard->rotZ;
    rotY = shard->rotY;
    rotation.vy = rotY;
    angle = frameAngle;
    if (shard->hdr.serial & 1)
        angle = -angle;
    rotation.vy = angle + rotY;

    transform.words.m[0] = 4096;
    transform.words.m[1] = 0;
    transform.words.m[2] = 4096;
    transform.words.m[3] = 0;
    transform.words.t[0] = 0;
    transform.words.t[1] = 0;
    transform.words.t[2] = 0;
    transform.words.m[4] = 4096;
    gteLoadRotMatrix(&rotation, matrix);
    PushMatrix();
    ApplyMatrixSV(matrix, offsetVec, offsetVec);
    PopMatrix();

    sprite->fade = rsin(shard->hdr.frame * 64);
    efcHolyArkSys->checkRunningNop(sprite, &efcHolyArkSys->rec[0][0].efcRec44P4, offsetVec);
    color = lit_SSym_08c0f310;
    efcInitWorkPoolNopSet(shard->index, sprite->fade);
    efcCalcDirAngles(shard->index, &offset.angles, NULL, &color);
    if (shard->hdr.frame == 16) {
        __builtin_memcpy(efcHolyArkUpdateShardValueB, &offset, sizeof(offset));
        utlPoolAlloc(&D_08D39A14->sprites);
    }
    return 0;
}
#else
INCLUDE_ASM(efcHolyArkUpdateShard);
#endif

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
