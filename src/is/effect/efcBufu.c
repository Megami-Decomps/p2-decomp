#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcBufu.h"
#include "section/bss_0001.h"

INCLUDE_ASM(efcBufuInitHit);
INCLUDE_ASM(efcBufuUpdateHit);
INCLUDE_ASM(efcBufuInitShard);

s32 efcBufuUpdateShard(efcObj_t *a1)
{
    s16 index;
    sprObj_t *obj;

    index = a1->sprObjB;
    obj = &fldCharaSprPool->obj[index];
    if (obj->sprObjCreateState != 1) {
        sprObjFree(index);
        return -1;
    }
    efcBufuHitSys->checkRunningNop(obj, &(efcBufuHitSys->rec + a1->slot->group * 16 + a1->slot->index)->efcRec44P4, &a1->sprObj);
    return 0;
}

INCLUDE_ASM(efcSkillBufu);
