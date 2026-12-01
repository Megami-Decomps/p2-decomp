#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcEarthsAnger.h"
#include "section/bss_0001.h"

INCLUDE_ASM(efcSkillHurricane);

s32 efcHurricaneInitHit(efcHurricaneHit_t *a1)
{
    efcSlot_t *slot;
    s16 index;

    slot = efcHurricaneSlotCur;
    a1->slot = slot;
    index = sprObjCreate(&slot->tpageX, &slot->clutX, slot->anim, slot->animData);
    a1->sprObj = index;
    sprObjSetAnim(index, 0, 0);
    a1->scale = 4096;
    efcHurricaneHitSys->checkRunningNopCB(efcHurricaneSlotCur->group, efcHurricaneSlotCur->index);
    return 0;
}

INCLUDE_ASM(efcHurricaneUpdateHit);
INCLUDE_ASM(efcHurricaneInitShard);
INCLUDE_ASM(efcHurricaneUpdateShard);
INCLUDE_ASM(efcHurricaneHitMain);
INCLUDE_ASM(efcCrossFortuneInitModel);

s32 efcCrossFortuneUpdateModel(efcCrossFortuneModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcCrossFortuneInitHit);

s32 efcCrossFortuneUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcCrossFortuneHitMain);
INCLUDE_ASM(efcSkillCrossFortune);
INCLUDE_ASM(efcRockfallRotateVec);
INCLUDE_ASM(efcRockfallInitHit);
INCLUDE_ASM(efcRockfallInitShard);

#ifdef NON_MATCHING
/* 37 of 47 words differ: nonmatch 37: retail calls efcRockfallHitSys function pointer at 0xDA4 (lw 3492), draft offsets differ; obj[sprObj] addressed by sll/addu (sprObj_t stride 0x5c) not as draft; check efcSys_t layout */
s32 efcRockfallUpdateShard(efcRockfallShard_t *a1)
{
    s32 sprObj;
    sprObj_t *v3;
    s16 *p_offset;
    s16 scale;
    s16 *slotCur;

    sprObj = a1->sprObj;
    v3 = &fldCharaSprPool->obj[sprObj];
    if (!fldCharaSprPool->obj[sprObj].sprObjCreateState
        || (p_offset = &a1->offset, fldCharaSprPool->obj[sprObj].sprObjCreateState == 3))
    {
        sprObjFree(sprObj);
        return -1;
    }
    else
    {
        scale = a1->scale;
        slotCur = (s16 *)a1->slotCur;
        fldCharaSprPool->obj[sprObj].scale = scale;
        ((void (*)(sprObj_t *, efcRec44P4_t **, s16 *))efcRockfallHitSys->checkRunningNop)(
            v3,
            &efcRockfallHitSys->rec[slotCur[2]][slotCur[3]].efcRec44P4,
            p_offset);
        return 0;
    }
}
#else
INCLUDE_ASM(efcRockfallUpdateShard);
#endif

INCLUDE_ASM(efcSkillRockfall);
INCLUDE_ASM(efcRockfallUpdateHit);
INCLUDE_ASM(efcEarthsAngerRotateVec);
INCLUDE_ASM(efcSkillEarthsAnger);
INCLUDE_ASM(efcEarthsAngerInitHit);
INCLUDE_ASM(efcEarthsAngerInitShard);

s32 efcEarthsAngerUpdateShard(efcEarthsAngerShard_t *a1)
{
    s16 idx;
    sprObj_t *obj;
    efcSlot_t *slot;

    idx = a1->sprObj;
    obj = &fldCharaSprPool->obj[idx];
    if (!obj->sprObjCreateState || obj->sprObjCreateState == 3) {
        sprObjFree(idx);
        return -1;
    }
    obj->scale = a1->scale;
    slot = a1->slotCur;
    efcEarthsAngerHitSys->checkRunningNop(obj, &(efcEarthsAngerHitSys->rec + slot->group * 16 + slot->index)->efcRec44P4, &a1->offset);
    return 0;
}

INCLUDE_ASM(efcEarthsAngerHitMain);
INCLUDE_ASM(efcEarthsAngerUpdateHit);
