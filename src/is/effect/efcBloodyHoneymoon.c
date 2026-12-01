#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcBloodyHoneymoon.h"
#include "section/bss_0001.h"

INCLUDE_ASM(efcSkillBloodyHoneymoon);
INCLUDE_ASM(efcBloodyHoneymoonInitSprite);
INCLUDE_ASM(efcBloodyHoneymoonUpdateSprite);
INCLUDE_ASM(efcBloodyHoneymoonInitHit2);

#ifdef NON_MATCHING
/* 7 of 67 words differ: 7 words: 1 is j to alabel func_08A9B970 (splitter); rest the Sys load scheduled after move a0 (retail before slti, regs v0/v1 swapped). Tried frame local, call duplicated per branch (54), sys at top (18) */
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
    sys->checkRunningNopB(obj, &(sys->rec + a1->slot->group * 16)[a1->slot->index].efcRec44S24, 0);
    return 0;
}
#else
INCLUDE_ASM(efcBloodyHoneymoonUpdateHit2);
#endif

INCLUDE_ASM(efcBloodyHoneymoonInitHit);
INCLUDE_ASM(efcBloodyHoneymoonHitMain);
INCLUDE_ASM(efcBloodyHoneymoonUpdateHit);
INCLUDE_ASM(efcKillerWindInitSprite);
INCLUDE_ASM(efcKillerWindUpdateHit);
INCLUDE_ASM(efcKillerWindInitShard);
INCLUDE_ASM(efcKillerWindUpdateShard);
INCLUDE_ASM(efcSkillKillerWind);
