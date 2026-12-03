#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlPreload.h"
#include "effect/efcBloodyHoneymoon.h"
#include "facility/fclVelvetRoom.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"

INCLUDE_ASM(efcSkillBloodyHoneymoon);
INCLUDE_ASM(efcBloodyHoneymoonInitSprite);
INCLUDE_ASM(efcBloodyHoneymoonUpdateSprite);
INCLUDE_ASM(efcBloodyHoneymoonInitHit2);

s32 efcBloodyHoneymoonUpdateHit2(efcObj_t *a1)
{
    s16 id = a1->index;
    sprObj_t *obj = &fldCharaSprPool->obj[id];
    if (obj->sprObjCreateState != 0 && obj->sprObjCreateState != 3) {
        efcSys_t *sys;

        if (a1->hdr.frame < 4) {
            obj->fade += 0x400;
        }
        sys = efcBloodyHoneymoonSys;
        sys->checkRunningNopB(obj, &(sys->rec[a1->slot->group] + a1->slot->index)->efcRec44S24, NULL);
        return 0;
    }
    sprObjFree(id);
    return -1;
}

#ifdef NON_MATCHING
/* 44 of 72 words differ: compiles with header fn ptr types, rec[g][i]; was 44 of 72 */
s32 efcBloodyHoneymoonInitHit(efcBloodyHoneymoonHit_t *a1)
{
    efcSlot_t *v1;
    evtInitAtexListWork_t *animData;
    s16 *anim;
    s16 v5;
    efcSlot_t *v6;
    efcSys_t *v7;
    efcBloodyHoneymoon_t *slotCur;
    s32 v10;
    s16 v11;

    v1 = efcBloodyHoneymoonSlotCur;
    animData = efcBloodyHoneymoonSlotCur->animData;
    anim = (s16 *)efcBloodyHoneymoonSlotCur->anim;
    a1->slotCur = (efcBloodyHoneymoon_t *)efcBloodyHoneymoonSlotCur;
    v5 = sprObjCreate(&v1->x, &v1->attr, anim, animData);
    a1->objIndex = v5;
    sprObjSetAnim(v5, 2, 0);
    v6 = efcBloodyHoneymoonSlotCur;
    v7 = efcBloodyHoneymoonSys;
    fldCharaSprPool->obj[(s16)a1->objIndex].fade = 0;
    a1->scale = 4096;
    v7->checkRunningNopCB(v6->group, v6->index);
    slotCur = a1->slotCur;
    v11 = 0;
    v10 = 128;
    efcBloodyHoneymoonSys->ret0(0, 0, 16, 48, &v10, &efcBloodyHoneymoonSys->rec[slotCur->count][slotCur->targetCount].efcRec44P4, 64);
    return 0;
}
#else
INCLUDE_ASM(efcBloodyHoneymoonInitHit);
#endif

INCLUDE_ASM(efcBloodyHoneymoonHitMain);
INCLUDE_ASM(efcBloodyHoneymoonUpdateHit);
INCLUDE_ASM(efcKillerWindInitSprite);
INCLUDE_ASM(efcKillerWindUpdateHit);
INCLUDE_ASM(efcKillerWindInitShard);
INCLUDE_ASM(efcKillerWindUpdateShard);
INCLUDE_ASM(efcSkillKillerWind);
