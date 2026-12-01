#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcBloodyHoneymoon.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"

INCLUDE_ASM(efcSkillBloodyHoneymoon);
INCLUDE_ASM(efcBloodyHoneymoonInitSprite);
INCLUDE_ASM(efcBloodyHoneymoonUpdateSprite);
INCLUDE_ASM(efcBloodyHoneymoonInitHit2);

#ifdef NON_MATCHING
/* 8 of 67 words differ: 8 of 67: compiles with rec[g][i]; retail loads efcBloodyHoneymoonSys after slti, addu order t1,a1 vs a1,t1 */
s32 efcBloodyHoneymoonUpdateHit2(efcObj_t *a1)
{
    s16 id = a1->index;
    sprObj_t *obj = &fldCharaSprPool->obj[id];
    efcSys_t *sys;

    if (obj->sprObjCreateState == 0 || obj->sprObjCreateState == 3) {
        sprObjFree(id);
        return -1;
    }
    sys = efcBloodyHoneymoonSys;
    if (a1->hdr.frame < 4) {
        obj->fade += 0x400;
    }
    sys->checkRunningNopB(obj, &sys->rec[a1->slot->group][a1->slot->index].efcRec44S24, 0);
    return 0;
}
#else
INCLUDE_ASM(efcBloodyHoneymoonUpdateHit2);
#endif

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
