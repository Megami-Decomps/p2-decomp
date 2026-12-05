#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/frmForm.h"
#include "casino/bngBingo.h"
#include "contact/emtEmotion.h"
#include "debug/dbgHit.h"
#include "effect/efcEclipseMirror.h"
#include "effect/efcNovaKaiser.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "event/evtModel.h"
#include "field/fldMain.h"
#include "gte/gteMatrix.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"
#include "title/ttlScreen.h"

INCLUDE_ASM(efcSkillHighPressure);
INCLUDE_ASM(efcHighPressureInitModel);

s32 efcHighPressureUpdateModel(efcHighPressureModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcHighPressureInitHitShard);
INCLUDE_ASM(efcHighPressureUpdateHitShard);
INCLUDE_ASM(efcHighPressureUpdateShard);
INCLUDE_ASM(efcHighPressureInitHit);
INCLUDE_ASM(efcHighPressureHitMain);

#ifdef NON_MATCHING
/* The final Z halfword load is scheduled early and uses a different temporary (3 aligned differences). */
s32 efcHighPressureInitShard(efcHighPressureInitShardWork_t *shard)
{
    SVECTOR offset;
    union {
        MATRIX matrix;
        s32 words[8];
    } rot;
    SVECTOR *shardOffset = &shard->offsetVector;
    efcSlot_t *slot = efcHighPressureSlotCur;
    s16 sprite;
    s32 serial;
    s32 jitter;
    s16 angle;

    shard->slotCur = slot;
    sprite = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    shard->valueB = sprite;
    sprObjSetAnim(sprite, 1, 0);
    shard->valueC = sysRand() % 1024 + 0xE00;
    serial = shard->hdr.serial;
    jitter = sysRand();
    PushMatrix();
    angle = (u32)serial << 10;
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = 32;
    rot.words[0] = 4096;
    rot.words[1] = 0;
    rot.words[2] = 4096;
    rot.words[3] = 0;
    rot.words[4] = 4096;
    rot.words[5] = 0;
    rot.words[6] = 0;
    rot.words[7] = 0;
    SetRotMatrixX(0, rot.words);
    ApplyMatrixSV(&rot.matrix, &offset, &offset);

    rot.words[0] = 4096;
    rot.words[1] = 0;
    rot.words[2] = 4096;
    rot.words[3] = 0;
    rot.words[4] = 4096;
    rot.words[5] = 0;
    rot.words[6] = 0;
    rot.words[7] = 0;
    SetRotMatrixY((angle + jitter % 1024 - 512) & 0xFFF, &rot.matrix);
    ApplyMatrixSV(&rot.matrix, &offset, &offset);

    rot.words[0] = 4096;
    rot.words[1] = 0;
    rot.words[2] = 4096;
    rot.words[3] = 0;
    rot.words[4] = 4096;
    rot.words[5] = 0;
    rot.words[6] = 0;
    rot.words[7] = 0;
    SetRotMatrixZ(0, rot.words);
    ApplyMatrixSV(&rot.matrix, &offset, &offset);
    shardOffset->vy = (offset.vy * 3072) >> 12;
    shard->offset = offset.vx;
    shardOffset->vz = offset.vz;
    PopMatrix();
    return 0;
}
#else
INCLUDE_ASM(efcHighPressureInitShard);
#endif

INCLUDE_ASM(efcHighPressureUpdateHit);

#ifdef NON_MATCHING
/* Register allocation, packet-store scheduling and bounds-loop instruction order (223 words differ; 251 vs. 250 words). */
void efcNovaKaiserDrawSprite(efcNovaKaiserSprite_t *sprite)
{
    efcNovaKaiserDrawSpriteWorkC_t *work = sprite->ptr;
    efcNovaKaiserClip_t *clip = sprite->rect;
    s32 partCount = work->partCount;
    efcNovaKaiserSpriteParts_t *part = work->parts;
    s32 minX, minY;
    s32 width, height;
    efcNovaKaiserDrawSpriteWorkD_t *out;
    efcNovaKaiserSpriteParts_t *dst;
    efcNovaKaiserDrawSpriteWorkC_t backup;
    s16 offset[2];
    s16 x, y;
    s32 spriteX, scrollX;
    u16 texX, texY;
    s32 i;
    void **cursor;

    if (__builtin_expect(partCount > 0, 0)) {
        goto calculateBounds;
    }
    minX = 0x7FFF;
    minY = 0x7FFF;
    width = 1;
    height = 1;

draw:
    spriteX = work->x;
    work->pivotX = spriteX - minX;
    scrollX = work->pivotX - spriteX;
    work->pivotY = work->y - minY;
    texX = efcNovaKaiserRectX.x;
    work->width = width;
    work->height = height;
    offset[0] = scrollX + texX;
    texY = efcNovaKaiserRectX.y;
    offset[1] = (work->pivotY - work->y) + texY;
    cursor = &sprite->buf;
    out = *cursor;
    y = work->y - work->pivotY;
    x = work->x - work->pivotX;
    out->tpage = ((texY & 0x100) >> 4) | ((texX >> 6) & 0xF) | ((texY & 0x200) << 2) | 0x140;
    out->x0 = x;
    out->y0 = y;
    out->y1 = y;
    out->x2 = x;
    out->x1 = x + work->width;
    out->y2 = y + work->height;
    out->color |= 0x2E000000;
    out->x3 = x + work->width;
    out->u0 = 0;
    out->y3 = y + work->height;
    out->v0 = 0;
    out->v1 = 0;
    out->u1 = work->width;
    out->u2 = 0;
    out->v2 = work->height;
    out->u3 = work->width;
    out->v3 = work->height;

    backup = *work;
    work->prio -= 2;
    sprObjSetAnimPreNopDraw(sprite->ptrB, work, work->value, work->scale,
                            sprite->ptrC, &sprite->ptrD->buf, sprite->ptrE, work->parts);
    *work = backup;
    *cursor = out->clipArea;
    SetDrawArea(out->clipArea, &clip->area);
    SetDrawOffset(out->clipOffset, clip->offset);
    partCount = work->partCount;
    *cursor = &out->tileTag;
    /* The part loop at this point has no body in the PSP build. */
    if (partCount > 0) {
        i = 0;
        do {
            ++i;
        } while (i != partCount);
    }
    out->tileColor = 0;
    SetTile(&out->tileTag);
    out->tileX = work->x - work->pivotX;
    *cursor = out->drawArea;
    out->tileY = work->y - work->pivotY;
    out->tileW = efcNovaKaiserRectX.width;
    out->tileH = efcNovaKaiserRectX.height;
    SetDrawArea(out->drawArea, &efcNovaKaiserRectX);
    SetDrawOffset(out->drawOffsetPacket, offset);

    dst = out->parts;
    *cursor = dst;
    part = work->parts;
    if (work->partCount > 0) {
        i = 0;
        do {
            *dst = *part;
            dst->poly.clut = 0x7E40;
            ++part;
            ++dst;
        } while (++i < work->partCount);
    }
    *cursor = dst;
    return;

calculateBounds:
    {
        s32 maxX = -0x8000;
        s32 maxY = -0x8000;
        minX = 0x7FFF;
        minY = 0x7FFF;
        i = 0;
        do {
            efcNovaKaiserPartVertex_t *vertex = part->vertices;
            s32 j = 0;
            do {
                s32 vx = vertex->x;
                s32 vy = vertex->y;
                minX = minX < vx ? minX : vx;
                minY = minY < vy ? minY : vy;
                maxX = maxX > vx ? maxX : vx;
                maxY = maxY > vy ? maxY : vy;
                ++vertex;
            } while (++j != 4);
            ++part;
        } while (partCount != ++i);
        width = (s16)(maxX - minX);
        height = (s16)(maxY - minY);
        goto draw;
    }
}
#else
INCLUDE_ASM(efcNovaKaiserDrawSprite);
#endif

INCLUDE_ASM(efcNovaKaiserInitModel);

s32 efcNovaKaiserUpdateModel(efcNovaKaiserModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

s32 efcNovaKaiserInitHit(efcNovaKaiserHit_t *hit)
{
    efcSlot_t *slot = efcNovaKaiserSlot;
    s16 objIndex;
    s32 serial;
    efcSys_t *sys;

    hit->slot = slot;
    objIndex = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    hit->objIndex = objIndex;
    sprObjSetAnim(objIndex, 0, 0);
    serial = hit->hdr.serial & 1;
    hit->scale = 4096;
    if (serial) {
        s16 index = hit->objIndex;
        sprObj_t *obj = fldCharaSprPool->obj;

        obj[index].flags |= 8;
    }
    sys = efcNovaKaiserSys;
    slot = efcNovaKaiserSlot;
    sys->checkRunningNopCB(slot->group, slot->index);
    return 0;
}

s32 efcNovaKaiserInitFade(efcNovaKaiserFade_t *a1)
{
    a1->slotCur = (s32)efcNovaKaiserSlot;
    return 0;
}

INCLUDE_ASM(efcNovaKaiserUpdateFade);
INCLUDE_ASM(efcNovaKaiserInitTarget);
INCLUDE_ASM(efcNovaKaiserInitBurst);
INCLUDE_ASM(efcNovaKaiserUpdateBurst);
INCLUDE_ASM(efcSkillNovaKaiser);
INCLUDE_ASM(efcNovaKaiserUpdateHit);
INCLUDE_ASM(efcNovaKaiserUpdateTarget);
