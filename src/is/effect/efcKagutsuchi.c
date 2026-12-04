#include "common.h"
#include "battle/btlBgTable22.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "contact/emtEmotion.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcGry.h"
#include "effect/efcHolyArk.h"
#include "effect/efcKagutsuchi.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSummonGuards.h"
#include "effect/efcUnderDrill.h"
#include "gte/gteMatrix.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"

INCLUDE_ASM(efcKagutsuchiInitModel);

s32 efcKagutsuchiUpdateModel(efcKagutsuchiModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcKagutsuchiInitSprite2);
INCLUDE_ASM(efcKagutsuchiUpdateSprite2);

#ifdef NON_MATCHING
/* 17 aligned edits: vector-preparation schedule and yaw register allocation */
s32 efcKagutsuchiUpdateShard(efcKagutsuchiShard_t *shard)
{
    s32 color;
    union {
        SVECTOR vector;
        efcCalcDirAnglesWork_t angles;
    } offset;
    SVECTOR rotation;
    union {
        MATRIX matrix;
        struct {
            u32 basis[5];
            s32 translation[3];
        } words;
    } transform;
    SVECTOR *vector = &offset.vector;
    MATRIX *matrix = &transform.matrix;
    s16 spriteIndex = shard->sprObj;
    s32 frame = shard->hdr.frame;
    sprObj_t *sprites = fldCharaSprPool->obj;
    sprObj_t *sprite = sprites + spriteIndex;
    u8 state;
    s32 angle;
    u16 rotX, rotZ;
    s16 height;
    s32 rise;
    s32 frameAngle;
    s32 elevation;
    s32 rotY;
    s32 heightAngle;

    if (frame >= 17 || (state = sprite->sprObjCreateState) == 0 || state == 3) {
        sprObjFree(spriteIndex);
        return -1;
    }

    heightAngle = frame * 64 + 1024;
    height = shard->height;
    vector->vx = shard->flags;
    rise = height * rsin(heightAngle);
    frameAngle = shard->hdr.frame * 256;
    elevation = shard->speed * frameAngle;
    rotY = (s16)shard->rotY;
    vector->vz = elevation >> 12;
    vector->vy = rise >> 12;
    rotZ = shard->rotZ;
    rotX = shard->rotX;
    rotation.vx = rotX;
    rotation.vz = rotZ;
    rotation.vy = rotY;
    angle = (shard->hdr.serial & 1) ? (s16)-frameAngle : (s16)frameAngle;
    rotation.vy += angle;

    transform.words.basis[0] = 4096;
    transform.words.basis[1] = 0;
    transform.words.basis[2] = 4096;
    transform.words.basis[3] = 0;
    transform.words.basis[4] = 4096;
    transform.words.translation[0] = 0;
    transform.words.translation[1] = 0;
    transform.words.translation[2] = 0;
    gteLoadRotMatrix(&rotation, matrix);
    PushMatrix();
    ApplyMatrixSV(matrix, vector, vector);
    PopMatrix();

    efcKagutsuchiData->checkRunningNopC(sprite, &efcKagutsuchiData->recEnd[2].efcRec44P4, vector);
    efcInitWorkPoolNopSet(shard->index, sprite->fade);
    color = lit_InitKagutsuchiUpdateShard_08c0fdd8;
    efcCalcDirAngles(shard->index, &offset.angles, NULL, &color);
    if (shard->hdr.frame == 16) {
        __builtin_memcpy(efcKagutsuchiWork, &offset, sizeof(offset));
        utlPoolAlloc(&efcKagutsuchiPools->sprites);
    }
    return 0;
}
#else
INCLUDE_ASM(efcKagutsuchiUpdateShard);
#endif

INCLUDE_ASM(efcKagutsuchiInitSprite);
INCLUDE_ASM(efcSkillKagutsuchi);
INCLUDE_ASM(efcKagutsuchiInitHit);
INCLUDE_ASM(efcKagutsuchiHitMain);
INCLUDE_ASM(efcKagutsuchiInitShard);
INCLUDE_ASM(efcKagutsuchiEmitParticle);
INCLUDE_ASM(efcKagutsuchiUpdateHit);
INCLUDE_ASM(efcKagutsuchiUpdateSprite);
INCLUDE_ASM(efcHachimanInitModel);

s32 efcHachimanUpdateModel(efcHachimanModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcHachimanInitCaster);
INCLUDE_ASM(efcHachimanUpdateCaster);
INCLUDE_ASM(efcHachimanInitShard);

#ifdef NON_MATCHING
/* 21 aligned diffs: frame-width split and call scheduling */
s32 efcHachimanUpdateShard(efcHachimanShard_t *shard)
{
    s32 color;
    union {
        SVECTOR vector;
        efcCalcDirAnglesWork_t angles;
    } offset;
    union {
        MATRIX matrix;
        struct {
            u32 basis[5];
            s32 translation[3];
        } words;
    } transform;
    SVECTOR *vector = &offset.vector;
    MATRIX *matrix = &transform.matrix;
    s16 spriteIndex = shard->objIndex;
    s32 frame = shard->hdr.frame;
    sprObj_t *sprites = fldCharaSprPool->obj;
    sprObj_t *sprite = sprites + spriteIndex;
    u8 state;
    s16 height;
    s32 frameAngle;
    s32 heightAngle;
    s32 rise;
    s32 elevation;
    s32 speed;
    u16 x;

    if (frame >= 9 || (state = sprite->sprObjCreateState) == 0 || state == 3) {
        sprObjFree(spriteIndex);
        efcInitWorkPoolNopProc((s16)shard->index);
        return -1;
    }
    if (frame < 8) {
        sprite->fade += 512;
        frame = shard->hdr.frame;
    }

    x = shard->offsetX;
    height = shard->offsetY;
    heightAngle = ((frame * 1536) >> 3) + 2560;
    vector->vx = x;
    rise = height * (rsin(heightAngle) + 4096);
    frameAngle = shard->hdr.frame * 512;
    speed = (s16)shard->offsetZ;
    elevation = (u32)speed * (u32)frameAngle;
    vector->vz = elevation >> 12;
    vector->vy = (rise >> 12) - 64;

    transform.words.basis[0] = 4096;
    transform.words.basis[1] = 0;
    transform.words.basis[2] = 4096;
    transform.words.basis[3] = 0;
    transform.words.basis[4] = 4096;
    transform.words.translation[0] = 0;
    transform.words.translation[1] = 0;
    transform.words.translation[2] = 0;
    gteLoadRotMatrixZYX(shard->angles, matrix);
    PushMatrix();
    ApplyMatrixSV(matrix, vector, vector);
    PopMatrix();

    efcHachimanSys->checkRunningNopC(sprite, &efcHachimanSys->recEnd[2].efcRec44P4, vector);
    color = lit_InitHachimanUpdateShard_08c0fe1c;
    efcInitWorkPoolNopSet((s16)shard->index, sprite->fade);
    efcCalcDirAngles((s16)shard->index, &offset.angles, NULL, &color);
    return 0;
}
#else
INCLUDE_ASM(efcHachimanUpdateShard);
#endif

INCLUDE_ASM(efcSkillHachiman);
INCLUDE_ASM(efcHachimanInitHitShard);
INCLUDE_ASM(efcHachimanUpdateHitShard);
INCLUDE_ASM(efcHachimanHitMain);
INCLUDE_ASM(efcMegaBlazeInitModel);

s32 efcMegaBlazeUpdateModel(efcMegaBlazeModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillMegaBlaze);
INCLUDE_ASM(efcMegaBlazeInitSprite);
INCLUDE_ASM(efcMegaBlazeHitMain);
INCLUDE_ASM(efcMegaBlazeUpdateSprite);
