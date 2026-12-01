#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcBreikonzert.h"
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
    ((void (*)(sprObj_t *, efcRec44S24_t *, s32 *))efcTripleDownSys->checkRunningNopB)(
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
    ((void (*)(sprObj_t *, efcRec44S24_t *, s32 *))efcSharpshootSys->checkRunningNopB)(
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

#ifdef NON_MATCHING
/* 6 of 46 words differ: 6 off: only the slot store vs anim/animData load order at the top; header gap slotCur void * should be efcSlot_t * (locals before the store: same 6). s16 serial = hdr.serial << 10 gives the seh */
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
#else
INCLUDE_ASM(efcMyriadArrowsInitShard);
#endif

INCLUDE_ASM(efcMyriadArrowsUpdateShard);
INCLUDE_ASM(efcMyriadArrowsHitMain);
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
INCLUDE_ASM(efcBreikonzertInitShot);
INCLUDE_ASM(efcBreikonzertInitShard);
INCLUDE_ASM(efcBreikonzertUpdateHit);
