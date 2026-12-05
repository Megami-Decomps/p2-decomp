#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/frmForm.h"
#include "contact/emtEmotion.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcBreikonzert.h"
#include "effect/efcGry.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSummonGuards.h"
#include "effect/efcUnderDrill.h"
#include "field/fldMain.h"
#include "gte/gteMatrix.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"
#include "title/ttlScreen.h"

INCLUDE_ASM(efcSkillPralaya);
INCLUDE_ASM(efcPralayaInitSprite);
INCLUDE_ASM(efcPralayaInitShard);
INCLUDE_ASM(efcPralayaUpdateShard);
INCLUDE_ASM(efcPralayaHitMain);
INCLUDE_ASM(efcPralayaUpdateSprite);
INCLUDE_ASM(efcTripleDownInitAttack);
INCLUDE_ASM(efcTripleDownUpdateAttack);

#ifdef NON_MATCHING
/* 19 of 30 words differ: x/attr union closed; 19 off: sprObjCreate returns s16 (proto_fixes) so retail has no seh; tail sched (sh scale before offset loads) untestable until then; slot s32 holds efcSlot_t* */
s32 efcTripleDownInitSprite(efcTripleDownSprite_t *a1)
{
    efcSlot_t *slot;
    s32 sprObj;
    s32 offset;

    slot = efcTripleDownSlot;
    a1->slot = slot;
    sprObj = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    a1->sprObj = sprObj;
    sprObjSetAnim(sprObj, 1, 0);
    a1->scale = 4096;
    offset = efcTripleDownSpriteOffset[0];
    a1->valueD = efcTripleDownSpriteOffset[1];
    a1->valueC = offset;
    return 0;
}
#else
INCLUDE_ASM(efcTripleDownInitSprite);
#endif

s32 efcTripleDownUpdateSprite(efcTripleDownSprite_t *a1)
{
    s32 idx;
    sprObj_t *obj;

    idx = a1->sprObj;
    obj = &fldCharaSprPool->obj[idx];
    if (!obj->sprObjCreateState || obj->sprObjCreateState == 3) {
        sprObjFree(idx);
        return -1;
    }
    efcTripleDownSys->checkRunningNopB(
        obj, &efcTripleDownSys->rec[0][0].efcRec44S24, &a1->valueC);
    return 0;
}

INCLUDE_ASM(efcSkillTripleDown);
INCLUDE_ASM(efcTripleDownInitHit);
INCLUDE_ASM(efcTripleDownHitMain);
INCLUDE_ASM(efcTripleDownUpdateHit);
INCLUDE_ASM(efcSharpshootInitAttack);
INCLUDE_ASM(efcSharpshootUpdateAttack);
INCLUDE_ASM(efcSharpshootInitSprite);

s32 efcSharpshootUpdateSprite(efcSharpshootSprite_t *a1)
{
    s32 idx;
    sprObj_t *obj;

    idx = a1->sprObj;
    obj = &fldCharaSprPool->obj[idx];
    if (!obj->sprObjCreateState || obj->sprObjCreateState == 3) {
        sprObjFree(idx);
        return -1;
    }
    efcSharpshootSys->checkRunningNopB(
        obj, &efcSharpshootSys->rec[0][0].efcRec44S24, &a1->valueC);
    return 0;
}

INCLUDE_ASM(efcSharpshootUpdateCameraSet);
INCLUDE_ASM(efcSharpshootUpdateCamera);
INCLUDE_ASM(efcSkillSharpshoot);
INCLUDE_ASM(efcSharpshootInitModel);

s32 efcSharpshootUpdateModel(efcSharpshootModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSharpshootInitHit);
INCLUDE_ASM(efcSharpshootHitMain);
INCLUDE_ASM(efcSharpshootUpdateHit);
INCLUDE_ASM(efcRepeaterInitAttack);
INCLUDE_ASM(efcRepeaterUpdateAttack);
INCLUDE_ASM(efcRepeaterInitModel);

s32 efcRepeaterUpdateModel(efcRepeaterModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRepeaterInitHit);
INCLUDE_ASM(efcSkillRepeater);
INCLUDE_ASM(efcRepeaterUpdateHit);
INCLUDE_ASM(efcBarrageInitAttack);
INCLUDE_ASM(efcBarrageUpdateAttack);
INCLUDE_ASM(efcBarrageUpdateShot);
INCLUDE_ASM(efcBarrageUpdateShard);
INCLUDE_ASM(efcSkillBarrage);
INCLUDE_ASM(efcBarrageInitHit);
INCLUDE_ASM(efcBarrageInitHitShard);
INCLUDE_ASM(efcBarrageUpdateHitShard);
INCLUDE_ASM(efcBarrageHitMain);
INCLUDE_ASM(efcBarrageInitShot);
INCLUDE_ASM(efcBarrageInitShard);
INCLUDE_ASM(efcBarrageUpdateHit);
INCLUDE_ASM(efcMyriadArrowsRotateVec);
INCLUDE_ASM(efcSkillMyriadArrows);
INCLUDE_ASM(efcMyriadArrowsInitHit);
INCLUDE_ASM(efcMyriadArrowsUpdateSprite);

s32 efcMyriadArrowsInitShard(efcMyriadArrowsShard_t *a1)
{
    efcSlot_t *slot;
    s16 index;
    s16 serial;
    s16 rot[8];

    slot = efcMyriadArrowsSlot;
    a1->slotCur = slot;
    index = sprObjCreate(&slot->tpageX, &slot->clutX, slot->anim, slot->animData);
    a1->sprObj = index;
    sprObjSetAnim(index, 2, 0);
    a1->scale = 3072;
    serial = a1->hdr.serial << 10;
    rot[0] = 0;
    rot[1] = (serial + sysRand() % 1024 - 512) & 0xFFF;
    rot[2] = 0;
    efcMyriadArrowsRotateVec(24, 8, rot, &a1->offset);
    return 0;
}

INCLUDE_ASM(efcMyriadArrowsUpdateShard);

#ifdef NON_MATCHING
/* Frame modulo setup scheduled above the range branch (13 words differ, 6 register-only) */
s32 efcMyriadArrowsHitMain(efcSys_t *sys)
{
    efcMyriadArrowsHitPools_t *pools;
    efcSlot_t *slot;
    s16 frame;

    efcMyriadArrowsSysCopy = sys;
    efcMyriadArrowsSlotCopy = sys->slotCur;
    efcMyriadArrowsSys = sys;
    efcMyriadArrowsSlot = sys->slotCur;
    if (efcMyriadArrowsSlot->frame == 0) {
        sys->alloc(sizeof(*pools));
        pools = efcMyriadArrowsSlot->pool;
        efcMyriadArrowsHitPool = pools;
        utlPoolInit(&pools->hit, 4, sizeof(efcMyriadArrowsHit_t),
                    (s32 (*)(void *))efcMyriadArrowsInitHit, (s32 (*)(void *))efcMyriadArrowsUpdateHit);
        utlPoolInit(&efcMyriadArrowsHitPool->sprite, 4, sizeof(efcMyriadArrowsSprite_t),
                    (s32 (*)(void *))efcMyriadArrowsInitSprite, (s32 (*)(void *))efcMyriadArrowsUpdateSprite);
        utlPoolInit(&efcMyriadArrowsHitPool->shard, 8, sizeof(efcMyriadArrowsShard_t),
                    (s32 (*)(void *))efcMyriadArrowsInitShard, (s32 (*)(void *))efcMyriadArrowsUpdateShard);
        efcMyriadArrowsSys->playSe(NULL);
    }

    slot = efcMyriadArrowsSlot;
    pools = slot->pool;
    efcMyriadArrowsHitPool = pools;
    frame = slot->frame;
    if (frame < 12) {
        if ((s16)(frame % 3) == 0) {
            utlPoolAlloc(&pools->hit);
            utlPoolAlloc(&efcMyriadArrowsHitPool->sprite);
            utlPoolAlloc(&efcMyriadArrowsHitPool->shard);
            utlPoolAlloc(&efcMyriadArrowsHitPool->shard);
        }
    }
    utlPoolUpdate(&efcMyriadArrowsHitPool->hit);
    utlPoolUpdate(&efcMyriadArrowsHitPool->sprite);
    utlPoolUpdate(&efcMyriadArrowsHitPool->shard);
    return utlPoolCount(&efcMyriadArrowsHitPool->hit) ||
           utlPoolCount(&efcMyriadArrowsHitPool->sprite) ||
           utlPoolCount(&efcMyriadArrowsHitPool->shard);
}
#else
INCLUDE_ASM(efcMyriadArrowsHitMain);
#endif

INCLUDE_ASM(efcMyriadArrowsUpdateHit);
INCLUDE_ASM(efcMyriadArrowsInitSprite);
INCLUDE_ASM(efcBreikonzertRotateVec);
INCLUDE_ASM(efcBreikonzertInitAttack);
INCLUDE_ASM(efcBreikonzertUpdateAttack);

s32 efcBreikonzertUpdateShot(efcBreikonzertShot_t *a1)
{
    s16 idx;
    sprObj_t *obj;

    idx = a1->sprObj;
    obj = &fldCharaSprPool->obj[idx];
    if (!obj->sprObjCreateState || obj->sprObjCreateState == 3) {
        sprObjFree(idx);
        return -1;
    }
    efcBreikonzertSys->checkRunningNop(obj, &efcBreikonzertSys->rec[0][0].efcRec44S24, &a1->vx);
    return 0;
}

INCLUDE_ASM(efcBreikonzertUpdateShard);
INCLUDE_ASM(efcSkillBreikonzert);
INCLUDE_ASM(efcBreikonzertInitHit);
INCLUDE_ASM(efcBreikonzertInitHitShard);
INCLUDE_ASM(efcBreikonzertUpdateHitShard);
INCLUDE_ASM(efcBreikonzertHitMain);

s32 efcBreikonzertInitShot(efcBreikonzertShot_t *shot)
{
    union {
        MATRIX matrix;
        u32 words[8];
    } rotation;
    efcDirectedModelVectorInit_t offset;
    efcSlot_t *slot = efcBreikonzertSlot;
    s16 sprite;
    s16 angle;
    s32 one = 4096;

    shot->slot = slot;
    sprite = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    shot->sprObj = sprite;
    sprObjSetAnim(sprite, 1, 0);
    shot->scale = 4096;
    shot->vx = 0;
    shot->vy = 0;
    shot->vz = -24;
    angle = shot->hdr.serial << 10;
    rotation.words[0] = one;
    rotation.words[1] = 0;
    rotation.words[2] = one;
    rotation.words[3] = 0;
    rotation.words[4] = one;
    rotation.words[5] = 0;
    rotation.words[6] = 0;
    rotation.words[7] = 0;
    SetRotMatrixY((angle + sysRand() % 1024 - 512) & 4095, &rotation.matrix);
    PushMatrix();
    ApplyMatrixSV(&rotation.matrix, &shot->velocity, &shot->velocity);
    PopMatrix();

    offset = efcBreikonzertShotTable[frmUnitWork->unit[(u8)efcBreikonzertSys->rec[0][0].unit].drawFlags];
    rotation.words[0] = one;
    rotation.words[1] = 0;
    rotation.words[2] = one;
    rotation.words[3] = 0;
    rotation.words[4] = one;
    rotation.words[5] = 0;
    rotation.words[6] = 0;
    rotation.words[7] = 0;
    PushMatrix();
    ApplyMatrixSV(&rotation.matrix, &offset.vector, &offset.vector);
    PopMatrix();
    shot->velocity.vx += offset.vector.vx;
    shot->velocity.vy += offset.vector.vy;
    shot->velocity.vz += offset.vector.vz;
    if ((shot->hdr.serial ^ 1) & 1)
        efcBreikonzertSys->playSe(NULL);
    return 0;
}

INCLUDE_ASM(efcBreikonzertInitShard);
INCLUDE_ASM(efcBreikonzertUpdateHit);
