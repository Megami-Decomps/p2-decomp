#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcThunderInferno.h"
#include "section/bss_0001.h"

INCLUDE_ASM(efcSkillThunderInferno);
INCLUDE_ASM(efcThunderInfernoInitSprite);
INCLUDE_ASM(efcThunderInfernoInitHit);

s32 efcThunderInfernoUpdateHit(efcObj_t *a1)
{
    sprObj_t *obj = &fldCharaSprPool->obj[a1->sprObjB];
    s32 ret;

    if (obj->sprObjCreateState == 0 || obj->sprObjCreateState == 3) {
        sprObjFree(a1->sprObjB);
        ret = -1;
    } else {
        efcThunderInfernoSpriteSys->checkRunningNop(obj, &(efcThunderInfernoSpriteSys->rec[a1->slot->group] + a1->slot->index)->efcRec44P4, 0);
        obj->y -= 72;
        ret = 0;
    }
    return ret;
}

INCLUDE_ASM(efcThunderInfernoHitMain);
INCLUDE_ASM(efcThunderInfernoUpdateSprite);
