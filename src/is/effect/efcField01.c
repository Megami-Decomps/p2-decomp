#include "common.h"
#include "battle/btlBgTable22.h"
#include "battle/btlEffectsProc.h"
#include "battle/btlOrder.h"
#include "battle/btlProject.h"
#include "debug/dbgHit.h"
#include "dungeon/cmbMap.h"
#include "effect/efcField01.h"
#include "effect/efcRagnarok.h"
#include "facility/fclPersona.h"
#include "facility/fclVelvetRoom.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"
#include "sound/sndControl.h"

#ifdef NON_MATCHING
/* 71 real positional diffs: saved registers, stack setup and phase-loop scheduling (151 vs 150 words). */
s32 efcField01InitSprite(void *elem)
{
    efcField01Sprite_t *sprite = elem;
    efcSlot_t *slot = efcField01Slot;
    efcField01InitSpriteWorkC_t *bufB = sprite->bufB;
    efcField01InitSpriteWorkD_t *bufC = sprite->bufC;
    efcField01InitSpriteWorkC_t *bufD = sprite->bufD;
    s32 index;
    u32 offset = 0;
    efcField01InitSpriteWorkB_t *effect = sprite->buf;
    struct {
        efcField01Origin_t origin;
        void *resources[2];
        s16 tex[6];
    } setup;

    sprite->field_8 = slot;
    index = cmbCreateSprObj(&slot->x, &slot->attr, slot->anim, slot->animData);
    sprite->index = index;
    fldCharaSprPool->obj[index].slot = 0x107;
    slot = sprite->field_8;
    index = cmbCreateSprObj(&slot->x, &slot->attr, slot->anim, slot->animData);
    sprite->sprObj = index;
    fldCharaSprPool->obj[index].slot = 0x107;
    sprObjSetAnim(sprite->index, 0, 0);
    sprObjSetAnim(sprite->sprObj, 1, 0);
    sprite->scale = 4096;

    {
        efcSys_t *sys;
        u16 texX, texY;
        s16 clutX, clutY;
        void *res0, *res1;
        slot = efcField01Slot;
        sys = efcField01Sys;
        texY = slot->tpageY;
        res1 = sys->ptrG[1];
        texX = slot->tpageX;
        clutX = slot->clutX;
        clutY = slot->clutY;
        res0 = sys->ptrG[0];
        setup.resources[1] = res1;
        setup.tex[1] = texY + 0xC0;
        setup.resources[0] = res0;
        setup.tex[0] = texX;
        setup.tex[2] = 32;
        setup.tex[3] = 42;
        setup.tex[4] = clutX;
        setup.tex[5] = clutY;
        setup.origin.xy = lit_InitField01InitSprite_08c0110c.xy;
        setup.origin.z = lit_InitField01InitSprite_08c0110c.z;
        sprite->field_8 = slot;
    }

    /* The three phase arrays advance by the same record stride. */
    do {
        s32 id;
        s16 delta;
        s16 phase;
        u32 sample = offset / sizeof(*bufB);
        efcField01InitSpriteWorkC_t *b, *d;
        efcField01InitSpriteWorkD_t *c;
        slot = efcField01Slot;
        id = btlUpdateEffectsProcD(setup.resources, 32, setup.origin.xyz, setup.tex,
                                   &(efcField01Sys->rec[slot->group] + slot->index)->efcRec44P4,
                                   0x4D00);
        b = &bufB[sample];
        c = &bufC[sample];
        d = &bufD[sample];
        b->valueB = 0;
        c->valueB = (u32)sprite->field_4 << 12;
        d->valueB = 0;
        delta = sprite->bufC[sample].valueB;
        b->valueC = 0;
        phase = 4096 - (delta % 4096);
        b->value = 0;
        effect++->effect = id;
        c->valueC = 0;
        c->value = 0;
        d->valueC = phase;
        d->value = 0;
    } while ((offset += sizeof(*bufB)) != sizeof(sprite->bufB));
    return 0;
}
#else
INCLUDE_ASM(efcField01InitSprite);
#endif

INCLUDE_ASM(efcField01UpdateSprite);

s32 efcField_01(efcSys_t *sys)
{
    efcSlot_t *slot;

    slot = sys->slotCur;
    efcField01SysCopy = sys;
    efcField01SlotCopy = slot;
    efcField01Sys = sys;
    efcField01Slot = slot;
    if (slot->frame == 0) {
        sys->alloc(120);
        utlPoolInit(efcField01Slot->pool, 1, 104, efcField01InitSprite, efcField01UpdateSprite);
        utlPoolAlloc(efcField01Slot->pool);
    }
    utlPoolUpdate(efcField01Slot->pool);
    return utlPoolCount(efcField01Slot->pool);
}

INCLUDE_ASM(efcFieldDraw);
INCLUDE_ASM(efcField_02);
INCLUDE_ASM(efcField02Update);
