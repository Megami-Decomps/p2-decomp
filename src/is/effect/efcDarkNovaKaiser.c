#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPreload.h"
#include "camp/cmpEquip.h"
#include "casino/bngBingo.h"
#include "effect/efcDarkNovaKaiser.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldAutoMap.h"
#include "field/fldQuest.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"

INCLUDE_ASM(efcSkillR_165);

#ifdef NON_MATCHING
/* Bounding scan conversions and draw packet register scheduling differ (173 positional words differ; 251 vs 250 words). */
void efcDarkNovaKaiserDrawSprite(efcDarkNovaKaiserSprite_t *sprite)
{
    efcDarkNovaKaiserDrawSpriteWorkC_t *work = sprite->ptr;
    efcDarkNovaKaiserClip_t *clip = sprite->rect;
    efcDarkNovaKaiserDrawSpriteWorkD_t *packet;
    efcDarkNovaKaiserTilePacket_t *tile;
    void **buffer;
    const efcDarkNovaKaiserSpriteParts_t *part = work->parts;
    efcDarkNovaKaiserSpriteParts_t *out;
    s16 targetOffset[2];
    efcDarkNovaKaiserDrawSpriteWorkC_t saved;
    s16 count = work->partCount;
    s32 maxX, maxY;
    s32 minX = 32767;
    s32 minY = 32767;
    s16 width, height;
    s16 x, y;
    s32 vramX, vramY;
    s32 i;

    if (__builtin_expect(count > 0, 0)) {
        goto measure;
    }
    width = 1;
    height = 1;

buildPacket:
    work->pivotX = work->x - minX;
    work->pivotY = work->y - minY;
    vramX = efcDarkNovaKaiserWork.x;
    work->width = width;
    work->height = height;
    buffer = &sprite->buf;
    targetOffset[0] = (work->pivotX - work->x) + vramX;
    vramY = efcDarkNovaKaiserWork.y;
    targetOffset[1] = (work->pivotY - work->y) + vramY;

    packet = *buffer;
    x = work->x - work->pivotX;
    y = work->y - work->pivotY;
    packet->x0 = x;
    packet->y0 = y;
    packet->tpage = ((vramY & 0x100) >> 4) | ((vramX >> 6) & 15) | ((vramY & 0x200) << 2) | 0x140;
    packet->y1 = y;
    packet->x2 = x;
    packet->x1 = x + work->width;
    packet->y2 = y + work->height;
    packet->color |= 0x2E000000;
    packet->x3 = x + work->width;
    packet->u0 = 0;
    packet->y3 = y + work->height;
    packet->v0 = 0;
    packet->v1 = 0;
    packet->u1 = work->width;
    packet->u2 = 0;
    packet->v2 = work->height;
    packet->u3 = work->width;
    packet->v3 = work->height;

    saved = *work;
    work->prio -= 2;
    sprObjSetAnimPreNopDraw(sprite->novaKaiserDrawSpriteValueBB, work, work->darkNovaValue, work->scale,
                           sprite->novaKaiserDrawSpriteValueCB, &sprite->ptrB->buf, sprite->ptrC, work->parts);
    *work = saved;

    tile = &packet->tile;
    *buffer = packet->clipArea;
    SetDrawArea(packet->clipArea, &clip->area);
    SetDrawOffset(packet->clipOffset, clip->offset);
    count = work->partCount;
    *buffer = tile;
    for (i = 0; i < count; i++) {
    }
    tile->color = 0;
    SetTile(tile);
    tile->x = work->x - work->pivotX;
    *buffer = tile->area;
    tile->y = work->y - work->pivotY;
    tile->w = efcDarkNovaKaiserWork.w;
    tile->h = efcDarkNovaKaiserWork.h;
    SetDrawArea(tile->area, &efcDarkNovaKaiserWork);
    SetDrawOffset(tile->offset, targetOffset);

    out = tile->parts;
    *buffer = out;
    part = work->parts;
    for (i = 0; i < work->partCount; i++) {
        *out = *part++;
        out->quad.clut = 0x7E40;
        out++;
    }
    *buffer = out;
    return;

measure:
    i = 0;
    maxX = -32768;
    maxY = -32768;
    do {
        const efcDarkNovaKaiserVertex_t *vertex = part->vertex;
        s32 j = 0;

        do {
            s32 vx = vertex->x;
            s32 vy = vertex->y;

            maxX = maxX > vx ? maxX : vx;
            maxY = maxY > vy ? maxY : vy;
            minX = minX < vx ? minX : vx;
            minY = minY < vy ? minY : vy;
            vertex++;
        } while (++j != 4);
        part++;
    } while (count != ++i);
    height = maxY - minY;
    width = maxX - minX;
    goto buildPacket;
}
#else
INCLUDE_ASM(efcDarkNovaKaiserDrawSprite);
#endif

INCLUDE_ASM(efcDarkNovaKaiserInitModel);

s32 efcDarkNovaKaiserUpdateModel(efcObj_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

#ifdef NON_MATCHING
/* 4 real diffs: scheduling of the system pointer and scale store around the flag test */
s32 efcDarkNovaKaiserInitHit(efcDarkNovaKaiserHit_t *hit)
{
    efcSlot_t *slot = efcDarkNovaKaiserSlot;
    efcSys_t *sys;
    s16 index;
    u32 serial;

    hit->slot = slot;
    index = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    hit->objIndex = index;
    sprObjSetAnim(index, 0, 0);
    serial = hit->hdr.serial;
    sys = efcDarkNovaKaiserSys;
    slot = efcDarkNovaKaiserSlot;
    hit->scale = 4096;
    if (serial & 1) {
        sprObj_t *obj = fldCharaSprPool->obj;
        (obj + (s16)hit->objIndex)->flags |= 8;
    }
    sys->checkRunningNopCB(slot->group, slot->index);
    return 0;
}
#else
INCLUDE_ASM(efcDarkNovaKaiserInitHit);
#endif

INCLUDE_ASM(efcDarkNovaKaiserInitFade);
INCLUDE_ASM(efcDarkNovaKaiserUpdateFade);
INCLUDE_ASM(efcDarkNovaKaiserInitTarget);
INCLUDE_ASM(efcDarkNovaKaiserInitBurst);
INCLUDE_ASM(efcDarkNovaKaiserUpdateBurst);
INCLUDE_ASM(efcSkillDarkNovaKaiser);
INCLUDE_ASM(efcDarkNovaKaiserUpdateHit);
INCLUDE_ASM(efcDarkNovaKaiserUpdateTarget);
