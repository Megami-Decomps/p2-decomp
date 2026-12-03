#include "common.h"
#include "battle/btlBgTable22.h"
#include "battle/btlOrder.h"
#include "effect/efcBloodyHoneymoon.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldQuest.h"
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

INCLUDE_ASM(efcBloodyHoneymoonHitMain);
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
