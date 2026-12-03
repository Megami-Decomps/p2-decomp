#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlProject.h"
#include "debug/dbgMenu.h"
#include "debug/dbgModelMenu.h"
#include "dungeon/cmbMap.h"
#include "effect/efcField03.h"
#include "effect/efcRagnarok.h"
#include "facility/fclVelvetRoom.h"
#include "lib/libc/libc.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"

INCLUDE_ASM(efcField03InitSprite);
INCLUDE_ASM(efcField03Update);
INCLUDE_ASM(efcField_03);
INCLUDE_ASM(efcFieldCalcBezier);

s32 efcField04InitSprite(efcField04Sprite_t *a1)
{
    efcSlot_t *slot;
    s32 sprObj;

    slot = efcField04Slot;
    a1->slot = slot;
    sprObj = cmbCreateSprObj(&slot->x, &slot->attr, slot->anim, slot->animData);
    a1->sprObj = sprObj;
    fldCharaSprPool->obj[sprObj].slot = 263;
    sprObjSetAnim(a1->sprObj, 0, 0);
    a1->scale = 4096;
    return 0;
}

INCLUDE_ASM(efcField_04);
INCLUDE_ASM(efcField04Update);
INCLUDE_ASM(efcField05InitSprite);
INCLUDE_ASM(efcField_05);
INCLUDE_ASM(efcField05Update);

s32 efcField06InitSprite(efcField06Sprite_t *a1)
{
    efcSlot_t *slot;
    s32 sprObj;

    slot = efcField06Slot;
    a1->slot = slot;
    sprObj = cmbCreateSprObj(&slot->tpageX, &slot->clutX, slot->anim, slot->animData);
    a1->sprObj = sprObj;
    fldCharaSprPool->obj[sprObj].slot = 263;
    sprObjSetAnim(a1->sprObj, 0, 0);
    a1->scale = 4096;
    return 0;
}

INCLUDE_ASM(efcField_06);
INCLUDE_ASM(efcField06EmitParticle);
INCLUDE_ASM(efcField06Update);
INCLUDE_ASM(efcField07InitSprite);
INCLUDE_ASM(efcField_07);
INCLUDE_ASM(efcField07EmitParticle);
INCLUDE_ASM(efcField07Update);

#ifdef NON_MATCHING
/* 4 of 7 words differ: retail: li 4096, sh index, then move v0,zero (return 0) and sw slot last; gcc hoists return 0 and loads the slot first. Tried local and direct forms */
s32 efcField08Init(efcObj_t *obj)
{
    obj->index = 4096;
    obj->slot = efcField08Slot;
    return 0;
}
#else
INCLUDE_ASM(efcField08Init);
#endif

INCLUDE_ASM(efcField08Update);
INCLUDE_ASM(efcField_08);
INCLUDE_ASM(efcField09InitSprite);
INCLUDE_ASM(efcField_09);
INCLUDE_ASM(efcField09EmitParticle);
INCLUDE_ASM(efcField09Update);
INCLUDE_ASM(efcField10InitSprite);
INCLUDE_ASM(efcField_10);
INCLUDE_ASM(efcField10EmitParticle);
INCLUDE_ASM(efcField10Update);
INCLUDE_ASM(efcField11InitSprite);
INCLUDE_ASM(efcField_11);
INCLUDE_ASM(efcField11EmitParticle);
INCLUDE_ASM(efcField11Update);
INCLUDE_ASM(efcField12InitSprite);
INCLUDE_ASM(efcField_12);
INCLUDE_ASM(efcField12EmitParticle);
INCLUDE_ASM(efcField12Update);
INCLUDE_ASM(efcField13InitSprite);
INCLUDE_ASM(efcField_13);
INCLUDE_ASM(efcField13EmitParticle);
INCLUDE_ASM(efcField13Update);
INCLUDE_ASM(efcField14InitSprites);
INCLUDE_ASM(efcField_14);
INCLUDE_ASM(efcField14EmitParticle);
INCLUDE_ASM(efcField14Update);
INCLUDE_ASM(efcField15InitSprite);
INCLUDE_ASM(efcField_15);
INCLUDE_ASM(efcField15EmitParticle);
INCLUDE_ASM(efcField15Update);
INCLUDE_ASM(efcField16InitSprite);
INCLUDE_ASM(efcField_16);
INCLUDE_ASM(efcField16EmitParticle);
INCLUDE_ASM(efcField16Update);
INCLUDE_ASM(efcField17InitSprite);
INCLUDE_ASM(efcField_17);
INCLUDE_ASM(efcField17EmitParticle);
INCLUDE_ASM(efcField17Update);
INCLUDE_ASM(efcField18InitSprite);
INCLUDE_ASM(efcField_18);
INCLUDE_ASM(efcField18EmitParticle);
INCLUDE_ASM(efcField18Update);
INCLUDE_ASM(efcField19InitSprite);
INCLUDE_ASM(efcField_19);
INCLUDE_ASM(efcField19EmitParticle);
INCLUDE_ASM(efcField19Update);
INCLUDE_ASM(efcField20InitSprite);
INCLUDE_ASM(efcField_20);
INCLUDE_ASM(efcField20EmitParticle);
INCLUDE_ASM(efcField20Update);
INCLUDE_ASM(efcField21InitSprite);
INCLUDE_ASM(efcField_21);
INCLUDE_ASM(efcField21EmitParticle);
INCLUDE_ASM(efcField21Update);
INCLUDE_ASM(efcField22InitSprite);
INCLUDE_ASM(efcField_22);
INCLUDE_ASM(efcField22EmitParticle);
INCLUDE_ASM(efcField22Update);
INCLUDE_ASM(efcField23InitSprite);
INCLUDE_ASM(efcField_23);
INCLUDE_ASM(efcField23EmitParticle);
INCLUDE_ASM(efcField23Update);
INCLUDE_ASM(efcField24InitSprite);

#ifdef NON_MATCHING
/* 61 words off (34 register-only); saved registers and fixed-point division/multiply scheduling */
s32 efcField24UpdateSprite(efcObj_t *obj)
{
    efcSlot_t *slot = obj->slot;
    efcFieldList_t *pool = efcFieldPool;
    s16 spriteIndex = obj->sprObjB;
    s16 index = slot->index;
    efcFieldXform_t *current = &pool->xformStorage[index];
    efcFieldXform_t saved;
    sprPool_t *sprPool = fldCharaSprPool;
    sprObj_t *sprite = &sprPool->obj[spriteIndex];
    efcFieldXform_t *target = current + sizeof(pool->xforms) / sizeof(*current);
    s32 frame;
    s32 dx, dy, dz;
    u8 state;

    memcpy(&saved, current, sizeof(saved));
    if (sprite->frame >= (u16)sprite->sprAnimEntry->frameCount - 1) {
        state = pool->states[index];
        if (state == 0) {
            sprObjFree(spriteIndex);
            return -1;
        }
        if (state == 1) {
            sprite->sprAnimEntryIndex = 0xFF;
            sprObjSetAnim(obj->sprObjB, 0, 0);
            obj->hdr.frame = state;
        }
    }
    frame = obj->hdr.frame;
    frame = frame < 30 ? frame : 30;
    dz = (s32)((u32)frame * ((s32)(((u32)target->z - current->z) << 8) / 30)) >> 8;
    dx = (s32)((u32)frame * ((s32)(((u32)target->x - current->x) << 8) / 30)) >> 8;
    dy = (s32)((u32)frame * ((s32)(((u32)target->y - current->y) << 8) / 30)) >> 8;
    current->z += dz;
    current->x += dx;
    current->y += dy;
    efcField24Sys->checkRunningNop(sprite, current, NULL);
    *current = saved;
    return 0;
}
#else
INCLUDE_ASM(efcField24UpdateSprite);
#endif

INCLUDE_ASM(efcField_24);
INCLUDE_ASM(efcField25InitSprite);
INCLUDE_ASM(efcField_25);
INCLUDE_ASM(efcField25EmitParticle);
INCLUDE_ASM(efcField25Update);
INCLUDE_ASM(efcField26InitSprite);
INCLUDE_ASM(efcField_26);
INCLUDE_ASM(efcField26EmitParticle);
INCLUDE_ASM(efcField26UpdateSprite);
INCLUDE_ASM(efcField27InitSprite);
INCLUDE_ASM(efcField_27);
INCLUDE_ASM(efcField27EmitParticle);
INCLUDE_ASM(efcField27UpdateSprite);
INCLUDE_ASM(efcField28InitSprite);
INCLUDE_ASM(efcField_28);
INCLUDE_ASM(efcField28EmitParticle);
INCLUDE_ASM(efcField28UpdateSprite);
INCLUDE_ASM(efcField29InitSprite);
INCLUDE_ASM(efcField_29);
INCLUDE_ASM(efcField29EmitParticle);
INCLUDE_ASM(efcField29UpdateSprite);
INCLUDE_ASM(efcField30InitSprite);
INCLUDE_ASM(efcField_30);
INCLUDE_ASM(efcField30EmitParticle);
INCLUDE_ASM(efcField30UpdateSprite);
INCLUDE_ASM(efcField31InitSprite);
INCLUDE_ASM(efcField_31);
INCLUDE_ASM(efcField31EmitParticle);
INCLUDE_ASM(efcField31Update);
INCLUDE_ASM(efcField32InitSprite);
INCLUDE_ASM(efcField_32);
INCLUDE_ASM(efcField32EmitParticle);
INCLUDE_ASM(efcField32Update);
INCLUDE_ASM(efcField33InitSprite);
INCLUDE_ASM(efcField_33);
INCLUDE_ASM(efcField33EmitParticle);
INCLUDE_ASM(efcField33Update);
INCLUDE_ASM(efcField34InitSprite);
INCLUDE_ASM(efcField_34);
INCLUDE_ASM(efcField34EmitParticle);
INCLUDE_ASM(efcField34UpdateSprite);
INCLUDE_ASM(efcField35InitSprite);
INCLUDE_ASM(efcField_35);
INCLUDE_ASM(efcField35EmitParticle);
INCLUDE_ASM(efcField35UpdateSprite);
INCLUDE_ASM(efcField36InitSprite);
INCLUDE_ASM(efcField_36);
INCLUDE_ASM(efcField36EmitParticle);
INCLUDE_ASM(efcField36Update);
INCLUDE_ASM(efcField37InitSprite);
INCLUDE_ASM(efcField_37);
INCLUDE_ASM(efcField37EmitParticle);
INCLUDE_ASM(efcField37Update);
INCLUDE_ASM(efcField38InitSprite);
INCLUDE_ASM(efcField38UpdateSprite);
INCLUDE_ASM(efcField_38);
