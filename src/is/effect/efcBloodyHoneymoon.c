#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "effect/efcBloodyHoneymoon.h"
#include "effect/efcBufu.h"
#include "effect/efcEclipseMirror.h"
#include "effect/efcGry.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSummonGuards.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"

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

s32 efcBloodyHoneymoonInitHit(efcBloodyHoneymoonHit_t *a1)
{
    efcSlot_t *slot = efcBloodyHoneymoonSlotCur;
    efcSys_t *sys;
    s16 objIndex;

    a1->slotCur = slot;
    objIndex = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    a1->objIndex = objIndex;
    sprObjSetAnim(objIndex, 2, 0);
    slot = efcBloodyHoneymoonSlotCur;
    sys = efcBloodyHoneymoonSys;
    fldCharaSprPool->obj[(s16)a1->objIndex].fade = 0;
    a1->scale = 4096;
    sys->checkRunningNopCB(slot->group, slot->index);
    {
        struct __attribute__((packed)) HitParams {
            s32 value;
            s16 flags;
        };
        static const struct __attribute__((aligned(4))) {
            struct HitParams params;
        } defaults = { { 128, 0 } };
        struct HitParams params __attribute__((aligned(4))) = defaults.params;
        slot = a1->slotCur;
        sys = efcBloodyHoneymoonSys;
        sys->ret0(0, 0, 16, 48, &params,
            &(sys->rec[slot->group] + slot->index)->efcRec44P4, 64);
    }
    return 0;
}

INCLUDE_DATA(efcBloodyHoneymoonHitTable);
INCLUDE_DATA(efcBloodyHoneymoonPool);
INCLUDE_DATA(efcBloodyHoneymoonRunning);
INCLUDE_DATA(efcBloodyHoneymoonSlotCur);
INCLUDE_DATA(efcBloodyHoneymoonSys);
INCLUDE_DATA(efcBloodyHoneymoonMainSlotCur);
INCLUDE_DATA(efcBloodyHoneymoonMainSys);

s32 efcBloodyHoneymoonHitMain(efcSys_t *sys)
{
    efcBloodyHoneymoonPools_t *pools;
    efcSlot_t *slot = sys->slotCur;
    s32 *frames;

    efcBloodyHoneymoonMainSys = sys;
    efcBloodyHoneymoonMainSlotCur = slot;
    efcBloodyHoneymoonSys = sys;
    efcBloodyHoneymoonSlotCur = slot;
    if (slot->frame == 0) {
        sys->alloc(sizeof(*pools));
        pools = efcBloodyHoneymoonSlotCur->pool;
        efcBloodyHoneymoonPool = pools;
        utlPoolInit(&pools->sprite, 1, 24,
                    (s32 (*)(void *))efcBloodyHoneymoonInitSprite, (s32 (*)(void *))efcBloodyHoneymoonUpdateSprite);
        utlPoolAlloc(&efcBloodyHoneymoonPool->sprite);
        utlPoolInit(&efcBloodyHoneymoonPool->hit2, 1, 24,
                    (s32 (*)(void *))efcBloodyHoneymoonInitHit2, (s32 (*)(void *))efcBloodyHoneymoonUpdateHit2);
        utlPoolInit(&efcBloodyHoneymoonPool->hit, 1, 24,
                    (s32 (*)(void *))efcBloodyHoneymoonInitHit, (s32 (*)(void *))efcBloodyHoneymoonUpdateHit);
        efcBloodyHoneymoonSys->playSe(NULL);
    }

    slot = efcBloodyHoneymoonSlotCur;
    pools = slot->pool;
    efcBloodyHoneymoonPool = pools;
    frames = efcBloodyHoneymoonHitTable;
    if (slot->frame == frames[1]) {
        utlPoolAlloc(&pools->hit2);
        if (efcBloodyHoneymoonSlotCur->frame == frames[1]) {
            utlPoolAlloc(&efcBloodyHoneymoonPool->hit);
        }
    }
    utlPoolUpdate(&efcBloodyHoneymoonPool->sprite);
    utlPoolUpdate(&efcBloodyHoneymoonPool->hit2);
    utlPoolUpdate(&efcBloodyHoneymoonPool->hit);
    return utlPoolCount(&efcBloodyHoneymoonPool->sprite) ||
           utlPoolCount(&efcBloodyHoneymoonPool->hit2) ||
           utlPoolCount(&efcBloodyHoneymoonPool->hit);
}

INCLUDE_DATA(efcBloodyHoneymoonTable);

INCLUDE_ASM(efcBloodyHoneymoonUpdateHit);
INCLUDE_ASM(efcKillerWindInitSprite);
INCLUDE_ASM(efcKillerWindUpdateHit);
INCLUDE_ASM(efcKillerWindInitShard);
INCLUDE_ASM(efcKillerWindUpdateShard);
INCLUDE_DATA(efcKillerWindPool);
INCLUDE_DATA(efcKillerWindSlotCur);
INCLUDE_DATA(efcKillerWindSpriteSys);
INCLUDE_DATA(efcKillerWindSlotCurB);
INCLUDE_DATA(efcKillerWindSys);

INCLUDE_ASM(efcSkillKillerWind);
