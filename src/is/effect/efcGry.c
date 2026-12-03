#include "common.h"
#include "battle/btlOrder.h"
#include "camp/cmpEquip.h"
#include "effect/efcGry.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldQuest.h"
#include "lib/libc/libc.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"

INCLUDE_ASM(efcSkillZan);
INCLUDE_ASM(efcSkillGry);

s32 efcGryInitSprite(efcGrySprite_t *a1)
{
    efcSlot_t *slot = efcGrySpriteSlotCur;
    s16 id;
    s32 x;

    a1->slotCur = slot;
    id = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    a1->sprObj = id;
    sprObjSetAnim(id, 0, 0);
    a1->scale = 4096;
    x = rand();
    a1->offsetY = 0;
    a1->offsetX = x % 24 - 12;
    a1->offsetZ = rand() % 24 + 12;
    return 0;
}

INCLUDE_ASM(efcGryUpdateSprite);
INCLUDE_ASM(efcGryHitMain);
INCLUDE_ASM(efcSkillGryva);
INCLUDE_ASM(efcGryvaInitSprite);

s32 efcGryvaUpdateSprite(efcGryvaSprite_t *sprite)
{
    s16 index = sprite->sprObj;
    sprObj_t *obj = &fldCharaSprPool->obj[index];
    efcSlot_t *slot;
    efcSys_t *sys;

    if (!obj->sprObjCreateState || obj->sprObjCreateState == 3) {
        sprObjFree(index);
        return -1;
    }

    slot = sprite->slotCur;
    sys = efcGryvaSpriteSys;
    obj->flags |= 0x80000000;
    sys->checkRunningNop(obj, &(sys->rec[slot->group] + slot->index)->efcRec44P4, &sprite->offsetX);
    return 0;
}

INCLUDE_ASM(efcGryvaHitMain);
INCLUDE_ASM(efcSkillGrydyne);
INCLUDE_ASM(efcGrydyneInitSprite);
INCLUDE_ASM(efcGrydyneUpdateSprite);
INCLUDE_ASM(efcGrydyneHitMain);
