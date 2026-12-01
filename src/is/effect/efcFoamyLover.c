#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcFoamyLover.h"
#include "section/bss_0001.h"

INCLUDE_ASM(efcSkillFoamyLover);
INCLUDE_ASM(efcFoamyLoverInitModel);

s32 efcFoamyLoverUpdateModel(efcFoamyLoverModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

s32 efcFoamyLoverUpdateShard(efcFoamyLoverShard_t *a1)
{
    s16 id = a1->sprObj;
    sprObj_t *obj = &fldCharaSprPool->obj[id];
    efcFoamyLoverUpdateShardWorkB_t *ptr;

    if (obj->sprObjCreateState == 0 || obj->sprObjCreateState == 3) {
        sprObjFree(id);
        return -1;
    }
    a1->count += a1->speed;
    ptr = a1->ptr;
    obj->scale = a1->scale;
    efcFoamyLoverSys->checkRunningNop(obj, &(efcFoamyLoverSys->rec + ptr->group * 16)[ptr->index].efcRec44P4, a1->pad_10);
    return 0;
}

INCLUDE_ASM(efcFoamyLoverHitMain);
INCLUDE_ASM(efcFoamyLoverInitShard);
