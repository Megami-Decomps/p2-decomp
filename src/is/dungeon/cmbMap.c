#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "contact/comCmd.h"
#include "contact/comSelect.h"
#include "contact/emtEmotion.h"
#include "dungeon/cmbFrontEvent.h"
#include "dungeon/cmbMap.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcGry.h"
#include "effect/efcHolyArk.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcStagnantAir.h"
#include "effect/efcSummonGuards.h"
#include "effect/efcUnderDrill.h"
#include "event/evtModel.h"
#include "event/evtScript.h"
#include "facility/fclPersona.h"
#include "field/fldAutoMap.h"
#include "field/fldChara.h"
#include "field/fldGroup.h"
#include "field/fldMain.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "gte/gteMatrix.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "lib/sceGum/sceGum.h"
#include "lib/sceGum/sceGumScale.h"
#include "menu/menuCommon.h"
#include "menu/menuPartyStatus.h"
#include "menu/mmpAnalyzeMember.h"
#include "quest/qstEditor.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysBoot.h"
#include "system/sysItemCount.h"
#include "system/sysMain.h"
#include "lib/sceGu/sceGuSetCallback2.h"

static inline void cmbCharaSetMoveAnime(cmbChara_t *chara, s32 kind, s32 moveKind)
{
    s32 step = cmbCharaMoveSpeeds[moveKind] >> 12;
    chara->step = step * 2;
    if ((kind & 16) != 0) {
        return;
    }
    chara->anim = fldObjMoveAnimeIds[kind];
    chara->animFlags = 0x80000000;
    if (kind == 3) {
        s32 dir = chara->dir;
        chara->prevDir = dir;
        chara->dir = (dir + 4) & 7;
    }
}

static inline void cmbSetOffsetPosition(SVECTOR *offset, u16 y, u16 x, u16 z)
{
    offset->vx = x;
    offset->vy = y - 256;
    offset->vz = z;
}

static inline s8 cmbHitCellX(s32 center, s32 edge)
{
    s32 pos = (center + edge > 0 ? 255 : 0) + center;
    return (pos + edge) / 256;
}
static inline s8 cmbHitCellZ(s32 center, s32 edge)
{
    s32 pos = (center + edge < 0 ? -255 : 0) + center;
    return -((pos + edge) / 256);
}
static inline s32 cmbHitCellEdge(s32 pos)
{
    return (pos < 0 ? pos + 255 : pos) & ~255;
}
static inline s32 cmbHitMin(s32 a, s32 b)
{
    return a < b ? a : b;
}
static inline s32 cmbHitShapeAt(u16 tile, s32 cellX, s32 cellZ, s32 x, s32 z)
{
    s32 row = cmbHitMin((256 - cellZ * 256 - z) / 128, 1);
    s32 col = cmbHitMin((256 + x - cellX * 256) / 128, 1);
    return cmbHitShapeTable[((tile & 15) * 2 + row) * 2 + col];
}

static inline __attribute__((always_inline)) void cmbSetFloorSlide(u8 dir, s16 *pos)
{
    s32 speed;
    const s16 *step;
    if (fldLoadMapValueE != 0) {
        cmbPlayerSprPos.fldPlayerDir = cmbSlideDirTable[dir];
        cmbPlayerSprPos.cmbPlayerIdleCount = 1;
        cmbPlayerSprPos.cmbPlayerSprFlags = (cmbPlayerSprPos.cmbPlayerSprFlags & 0x7FFFFFF8) | 0x100;
        cmbSlideSpeed = speed = 48;
    } else {
        cmbPlayerSprPos.cmbPlayerIdleCount = 0;
        cmbSlideSpeed = speed = 16;
    }
    step = cmbSlideStepTable[sysGameWork.slideDir];
    cmbMoveActive.step.vz = speed * step[2];
    cmbMoveActive.step.vx = step[0] * speed;
    pos[0] = fldLocation.x;
    cmbMoveActive.step.vy = speed * step[1];
    pos[1] = fldLocation.y;
    cmbSetMapCellBits(pos);
}
static inline __attribute__((always_inline)) void cmbMarkFloorTrap(s16 x, s16 z)
{
    s32 row = 0;
    do {
        s32 col = 0;
        do {
            s32 bit = x + col;
            u8 *column = &fldMapBits[bit / 8];
            column[(z + row) * fldMapBitsStride] |= cmbMapBitMaskRect[bit % 8];
        } while (++col != 2);
    } while (++row != 2);
}
static inline __attribute__((always_inline)) void cmbAdvanceFloorTrap(s32 corner)
{
    fldMapWork_t *work = fldGetMapWork();
    u16 x = cmbFloorHit.cellX[corner];
    u16 z = cmbFloorHit.cellZ[corner];
    fldMapObj_t *obj = &work->cellObjs[(x >> 1) + (z >> 1) * fldLocation.field_5];
    fldMapHdr_t *map = fldGetMapHdr();
    fldSetObjFrame(map->objData, obj, obj->index + 1);
}

static inline __attribute__((always_inline)) void cmbFreeEffectSprites(void)
{
    cmbSpriteRec_t *part;

    if (cmbEffectObj.sprite != -1) {
        sprObjFree(cmbEffectObj.sprite);
        cmbEffectObj.sprite = -1;
    }
    for (part = cmbEffectParts; part != cmbEffectParts + 32; part++) {
        if (part->sprite != -1) {
            sprObjFree(part->sprite);
            part->sprite = -1;
        }
    }
}
static inline u8 cmbScaleCharaTint(u32 factor, u8 color)
{
    s32 scaled = (factor * color) >> 12;
    return scaled < color ? scaled : color;
}
static inline __attribute__((always_inline)) void cmbStepCharaTowardTarget(cmbChara_t *chara)
{
    s32 angle = ratan2(chara->z - chara->targetZ, chara->targetX - chara->x);
    s32 step = chara->step;
    s16 pos = chara->x;
    s32 dx = step * rcos(angle);
    s16 z = chara->z;
    step = chara->step;
    chara->x = pos + (dx >> 12);
    chara->z = z - ((step * rsin(angle)) >> 12);
}

#ifdef NON_MATCHING
static inline s32 cmbFrontFlagSet(u32 flag)
{
    return (sysGameWork.flags[flag >> 5] & (1u << (flag & 31))) != 0;
}
static inline fldMapObj_t *cmbFrontCellObj(s32 corner)
{
    fldMapWork_t *work = fldGetMapWork();
    u16 x = cmbFrontHit.cellX[corner];
    u16 z = cmbFrontHit.cellZ[corner];
    return &work->cellObjs[(x >> 1) + (z >> 1) * fldLocation.field_5];
}
static inline void cmbFrontMarkCell(s16 x, s16 z)
{
    u8 *column = &fldMapBits[(s16)(x / 8)];
    column[z * fldMapBitsStride] |= cmbMapBitMask[(s16)(x % 8)];
}
static inline void cmbFrontMarkExitRect(cmbExit_t *exit)
{
    s32 x = exit->rectX;
    s32 z = exit->rectZ;
    s32 w = exit->exitRectZ;
    s32 h = exit->rect3;
    s32 i, j;

    for (j = 0; j < h; j++) {
        for (i = 0; i < w; i++) {
            s32 xPos = x + i;
            u8 *column = &fldMapBits[xPos / 8];
            column[(z + j) * fldMapBitsStride] |= cmbMapBitMaskRect[xPos % 8];
        }
    }
}
static inline void cmbFrontAnimateDoor(fldMapObj_t *obj, s32 event)
{
    fldMapWork_t *work;
    fldMapObj_t *link;
    s32 map;
    s32 index;
    s32 sound;

    if (fldLocation.sndEventSoundOn != 0) {
        map = fldLocation.map;
        index = obj->index;
        sound = 1;
        if (map == 39 || map == 40 || map == 43) {
            if (index == 0x4F || index == 0x51 || index == 0x52 || index == 0x53 || index == 0x6F) {
                sound = 0;
            }
        } else if (map == 41 || map == 42 || map == 44) {
            if (index == 0x2F || index == 0x30) {
                sound = 0;
            }
        }
        sndPlayEventSe(sound);
    } else {
        sndPlaySe(0x20, cmbGetFrontEventId(event));
    }

    link = obj;
    while ((s16)link->objsIndex != -1) {
        work = fldGetMapWork();
        link = &work->objs[(s16)link->objsIndex];
        link->flags = 1;
    }
    fldWaitFrames(2);
wait:
    fldWaitFrames(1);
    link = obj;
    while ((s16)link->objsIndex != -1) {
        work = fldGetMapWork();
        link = &work->objs[(s16)link->objsIndex];
        if (link->flags >= 0) {
            goto wait;
        }
    }
}
#endif

INCLUDE_ASM(fldDrawEncounterBars);
INCLUDE_ASM(fldInitEncounterShards);
INCLUDE_DATA(fldPlayEncounterTransitionUnread);
INCLUDE_DATA(D_08D00D49);
INCLUDE_DATA(fldPlayEncounterTransitionCountC);
INCLUDE_DATA(D_08D00D50);
INCLUDE_DATA(fldPlayEncounterTransitionUnreadB);
INCLUDE_DATA(fldPlayEncounterTransitionUnreadC);
INCLUDE_DATA(fldEncounterBarsOn);
INCLUDE_DATA(fldPlayEncounterTransitionFlagF);
INCLUDE_DATA(fldPlayEncounterTransitionValueG);
INCLUDE_DATA(fldPlayEncounterTransitionValueH);
INCLUDE_DATA(fldPlayEncounterTransitionValueI);
INCLUDE_DATA(fldEncounterTransitionTime);
INCLUDE_DATA(fldInitEncounterShardsValueB);
INCLUDE_DATA(fldEncounterShards);
INCLUDE_DATA(fldEncounterBars);
INCLUDE_DATA(fldInitEncounterShardsEndB);
INCLUDE_DATA(D_08D01B94);
INCLUDE_DATA(fldDrawEncounterBarsEndB);
INCLUDE_DATA(D_08D01ECC);
INCLUDE_DATA(fldPlayEncounterTransitionValueJ);
INCLUDE_DATA(fldInitEncounterShardsBuf);
INCLUDE_DATA(fldPlayEncounterTransitionCountD);

INCLUDE_ASM(fldPlayEncounterTransition);
INCLUDE_ASM(fldPlayEncounterTransitionArg0Arg0);
INCLUDE_ASM(fldPlayEncounterTransitionArg1Arg0);
INCLUDE_DATA(fldEncounterTransitionSteps);

INCLUDE_ASM(fldDrawEncounterTransition);
INCLUDE_ASM(evtAtexUpdateGet);

void fldDngEfctDraw(fldPrimList_t *params)
{
    GuVertexCV16 quad[4];
    const fldSpotlightNode_t *node;
    const void *end;
    const fldDngEfctPoly_t *rec;
    s32 i;
    s32 opacity;
    u8 alpha;
    u32 tint;

    opacity = (fldDngEfctLevel * 255) / 128;
    alpha = opacity < 256 ? (u8)opacity : 255;
    tint = (u32)alpha << 24;

    node = (const fldSpotlightNode_t *)&fldDngEfctPolys[0].x0;
    /* The biased cursor ends at the address of the following warp entry. */
    end = &cmbWarpEntry;
    do {
        quad[0].x = node->x0;
        quad[0].y = node->y0;
        quad[1].x = node->x1;
        quad[1].y = node->y1;
        quad[2].x = node->x2;
        quad[2].y = node->y2;
        quad[3].x = node->x3;
        quad[3].y = node->y3;
        quad[0].color = 0;
        quad[1].color = tint;
        quad[2].color = tint;
        quad[3].color = tint;
        quad[3].z = 0;
        quad[2].z = 0;
        quad[1].z = 0;
        quad[0].z = 0;
        drawCmdCreatePolyG4(0x93, quad);
    } while (++node != end);

    rec = fldDngEfctDrawBuf;
    for (i = 0; i != 16; i++, rec++) {
        if (rec->id != -1) {
            quad[0].color = tint;
            quad[1].color = 0xFF000000;
            quad[0].x = rec->x0;
            quad[0].y = rec->y0;
            quad[2].color = tint;
            quad[3].color = 0xFF000000;
            if (i == 6)
                quad[0].y = -13;
            quad[1].x = rec->x1;
            quad[1].y = rec->y1;
            quad[2].x = rec->x2;
            quad[2].y = rec->y2;
            if (i == 1)
                quad[2].y = -13;
            quad[3].x = rec->x3;
            quad[3].y = rec->y3;
            quad[3].z = 0;
            quad[2].z = 0;
            quad[1].z = 0;
            quad[0].z = 0;
            drawCmdCreatePolyG4(0x93, quad);
        }
    }
}

INCLUDE_DATA(fldTexAnimLists);

#ifdef NON_MATCHING
/* 130 of 135 words differ: retest */
void fldTexAnimStep(void)
{
    u8 *d;
    u8 *c;
    u8 *b;
    u8 *e;
    char *list;
    fldTexAnim_t *anim;
    u8 *frames;
    s32 id;
    s32 v;
    s16 timing;

    if (fldTexAnimLists[fldLastMapId][0] < 0 || fldLastMapId != fldLocation.map) {
        return;
    }
    d = fldTexAnimStepBufD;
    c = fldTexAnimStepBufC;
    b = fldTexAnimStepBufB;
    e = fldTexAnimStepBufE;
    list = fldTexAnimLists[fldLastMapId];
    for (; d != &fldTexAnimStepBufD[10]; d++, list++, c++, b++, e++) {
        id = *list;
        if (id < 0) {
            return;
        }
        anim = &fldTexAnimTable[id];
        frames = NULL;
        if (anim->mode & 0x20) {
            timing = anim->timing;
            v = (s8)(((timing >> 8) & 0x7F) + *d);
            *d = v;
            if (anim->count < v) {
                *d = v - anim->count;
            }
            if (timing < 0) {
                frames = fldTexAnimStepBuf[(u8)timing];
            } else if ((s8)(*e)++ == (u8)timing) {
                goto next;
            } else {
                continue;
            }
        } else if (anim->mode & 0x40) {
            *c = 0;
            v = (s8)(*d + (u8)anim->timing);
            *d = v;
            if (anim->count < v) {
                *d = v - anim->count;
            }
            continue;
        } else if (anim->timing & 0x8000) {
            frames = fldTexAnimStepBuf[anim->timing & 0x7FFF];
        } else if ((s8)(*e)++ == anim->timing) {
        next:
            *e = 0;
            v = *c + 1;
            *c = (v >= (anim->w + 1) * (anim->h + 1)) ? 0 : v;
            continue;
        } else {
            continue;
        }
        if ((s8)(*e)++ == frames[0]) {
            *e = 0;
            *b = *b + 1;
            if (frames[*b] == 0xFF) {
                *b = 1;
            }
            *c = frames[*b];
        }
    }
}
#else
INCLUDE_ASM(fldTexAnimStep);
#endif

void fldInitProjectionSteps(void)
{
    cmbProjectionStep[0] = rand() % 4 + 4;
    cmbProjectionStep[1] = rand() % 4 + 4;
    cmbProjectionStep[2] = rand() % 4 + 4;
    fldInitProjectionStepsValueB = -(rand() % 8) - 8;
}

INCLUDE_DATA(cmbProjectionPos);
INCLUDE_DATA(fldTexAnimTable);
INCLUDE_DATA(fldTexAnimStepBuf);

void cmbDrawMapUpdate(fldObjCalcMatrixWork_t *p0)
{
    cmbProjectionPos[0] += cmbProjectionStep[0];
    cmbProjectionPos[1] += cmbProjectionStep[1];
    cmbProjectionPos[2] += cmbProjectionStep[2];
    if (cmbProjectionPos[0] >= 4225) {
        cmbProjectionStep[0] = -(rand() % 4) - 4;
        cmbProjectionPos[0] = 4224;
    } else if (cmbProjectionPos[0] < 4096) {
        cmbProjectionStep[0] = rand() % 4 + 4;
        cmbProjectionPos[0] = 4096;
    }
    if (cmbProjectionPos[1] >= 4225) {
        cmbProjectionStep[1] = -(rand() % 4) - 4;
        cmbProjectionPos[1] = 4224;
    } else if (cmbProjectionPos[1] < 4096) {
        cmbProjectionStep[1] = rand() % 4 + 4;
        cmbProjectionPos[1] = 4096;
    }
    if (cmbProjectionPos[2] >= 4225) {
        cmbProjectionStep[2] = -(rand() % 4) - 4;
        cmbProjectionPos[2] = 4224;
    } else if (cmbProjectionPos[2] < 4096) {
        cmbProjectionStep[2] = rand() % 4 + 4;
        cmbProjectionPos[2] = 4096;
    }
    {
        s32 x = cmbProjectionPos[0];
        s32 y = cmbProjectionPos[1];
        s32 z = cmbProjectionPos[2];
        s32 pad = cmbProjectionPos[3];
        p0->scale.vx = x;
        p0->scale.vy = y;
        p0->scale.vz = z;
        p0->scale.pad = pad;
    }
    cmbSelectDrawPromptProc(&p0->rot, &p0->scale, &p0->coord2);
    D_08E93E08[2] += fldInitProjectionStepsValueB;
    D_08E93E08[1] = D_08E93E08[2];
    if (D_08E93E08[2] < 1024) {
        fldInitProjectionStepsValueB = rand() % 8 + 8;
        D_08E93E08[1] = D_08E93E08[2] = 1024;
    }
    if (D_08E93E08[1] >= 2049) {
        fldInitProjectionStepsValueB = -(rand() % 8) - 8;
        D_08E93E08[1] = D_08E93E08[2] = 2048;
    }
}

void cmbSetProjection(void)
{
    ScePspFVector3 scale;

    sceGumMatrixMode(GU_PROJECTION);
    sceGumPushMatrix();
    sceGumLoadIdentity();
    scale.x = cmbProjectionPos[0] * 0.00024414062f;
    scale.y = cmbProjectionPos[1] * 0.00024414062f;
    scale.z = cmbProjectionPos[2] * 0.00024414062f;
    sceGumPerspective(sysGuGetFovDeg() * 3.1415927f / 180.0f, 1.7647059f, 1.0f, 1000000.0f);
    sceGumScale(&scale);
    sceGumStoreMatrix(&sysGuProjMatrix);
    sceGumPopMatrix();
    sceGumMatrixMode(GU_MODEL);
    sceGumLoadIdentity();
}

INCLUDE_ASM(fldFadeSet);
INCLUDE_ASM(fldFadeInsideSet);
INCLUDE_DATA(fldFadeFrames);
INCLUDE_DATA(fldFadeMode);
INCLUDE_DATA(D_08D01FF8);
INCLUDE_DATA(fldLastMapId);
INCLUDE_DATA(fldInitProjectionStepsValueB);
INCLUDE_DATA(cmbProjectionStep);

INCLUDE_ASM(fldFadeOutsideSet);
INCLUDE_ASM(fldFadeInsideWait);

void fldFadeInsideWaitNop(void)
{
}

void fldDngEfctStartPreNop(void)
{
}

INCLUDE_ASM(fldDngEfctStart);

INCLUDE_DATA(fldTexAnimInitBuf);
INCLUDE_DATA(fldTexAnimInitBufB);
INCLUDE_DATA(fldTexAnimStepBufB);
INCLUDE_DATA(fldTexAnimStepBufC);
INCLUDE_DATA(fldTexAnimStepBufD);
INCLUDE_DATA(fldTexAnimStepEndB);
INCLUDE_DATA(fldTexAnimStepBufE);
INCLUDE_DATA(fldDngEfctDrawBuf);
INCLUDE_DATA(fldDngEfctPolys);

#ifdef NON_MATCHING
/* 341 of 348 words differ: nonmatch 341 (shifted layout, 16 reg-only): compiles on current headers, no new header gap beyond fldTexAnim_t.mode u8 (lbu, andi 0x40, seb; header_gaps.tsv). Retail walks 6 parallel pointers (InitBufB, InitBuf, StepBufB..E) and does not peel the first slot; the indexed for(;;i++) form peels it (first id check reused) and uses sll/addu. Next: pointer walk form or while(1) with the counter in a local stored after the body */
void fldTexAnimInit(void)
{
    s32 i;
    s32 first;
    s32 id;
    s32 row;
    s32 col;
    s32 y;
    s32 x;
    s32 page;
    GsIMAGE image;
    fldMapHdr_t *hdr;
    fldTexAnim_t *anim;
    u8 *out;
    u8 *pixels;
    u8 *palette;
    u8 *src;
    u8 *rowSrc;

    first = fldTexAnimLists[fldLocation.map][0];
    fldLastMapId = fldLocation.map;
    if (first < 0) {
        return;
    }
    out = fldGetMapHdr()->texAnimPixels;
    for (i = 0; ; i++) {
        id = fldTexAnimLists[fldLastMapId][i];
        if (id < 0) {
            return;
        }
        fldTexAnimInitBufB[i] = out;
        hdr = fldGetMapHdr();
        anim = &fldTexAnimTable[id];
        fldSetPrimPtrNopWProc((u32 *)((char *)&hdr->texPageOffsets[1] + fldGetMapHdr()->texPageOffsets[anim->mode & 0x1F]), &image);
        fldTexAnimInitBuf[i] = image;
        page = 16 * (image.py / 256) + image.px / 64 - 23;
        if (anim->mode < 0) {
            palette = drawGetPicturePalette(fldGetTexPagePicture(page, image.px, image.py));
            src = &palette[64 * ((u16)anim->srcY - (u16)anim->baseY) + (u16)anim->srcX - (u16)anim->flags];
            for (row = 0; row < anim->h + 1; row++) {
                for (col = 0; col < anim->w + 1; col++) {
                    rowSrc = &src[64 * row * anim->count + col * anim->columnBytes];
                    for (y = 0; y < anim->count; y++) {
                        for (x = 0; x < anim->columnBytes; x++) {
                            *out++ = rowSrc[x];
                        }
                        rowSrc += 64;
                    }
                }
            }
        } else {
            if ((anim->mode & 0x40) != 0) {
                pixels = drawGetPicturePixels(fldGetTexPagePicture(page, (u16)anim->flags, anim->baseY));
                x = 2 * ((u16)anim->srcX - (u16)anim->flags);
                src = &pixels[512 * ((u8)anim->srcY >> 3) + 128 * (x >> 4) + 16 * (anim->srcY & 7) + (x & 0xF)];
            } else {
                pixels = drawGetPicturePixels(fldGetTexPagePicture(page, (u16)anim->flags, anim->baseY));
                x = 2 * ((u16)anim->srcX - (u16)anim->flags);
                y = (u16)anim->srcY - (u16)anim->baseY;
                src = &pixels[512 * (y >> 3) + 128 * (x >> 4) + 16 * (y & 7) + (x & 0xF)];
            }
            for (row = 0; row < anim->h + 1; row++) {
                for (col = 0; col < anim->w + 1; col++) {
                    for (y = 0; y < anim->count; y++) {
                        for (x = 0; x < anim->columnBytes; x++) {
                            s32 u = row * anim->count + y;
                            s32 v = col * anim->columnBytes + x;
                            *out++ = src[512 * (u >> 3) + 128 * (v >> 4) + 16 * (u & 7) + (v & 0xF)];
                        }
                    }
                }
            }
        }
        fldTexAnimStepBufE[i] = 0;
        fldTexAnimStepBufB[i] = 1;
        fldTexAnimStepBufC[i] = 1;
        fldTexAnimStepBufD[i] = 0;
        if (i == 9) {
            return;
        }
    }
}
#else
INCLUDE_ASM(fldTexAnimInit);
#endif

#ifdef NON_MATCHING
/* 201 of 317 words differ: nonmatch 201 words (34 reg-only): compiles on current headers. Gaps: fldTexAnimStepBufD u8 (lbu+seb), fldTexAnim_t.mode u8 (lbu, andi 0x60/0x40, seb), flags/baseY u16 (lhu): see header_gaps.tsv, no proposal. u16 srcX/srcY locals gave lhu (332 to 201 words). Rest: retail spills 3 pointer IVs to sp+0..8; index form matches that */
void fldTexAnimApply(void)
{
    s32 i;
    s32 r;
    s32 c;
    s32 id;
    s32 page;
    s32 cols;
    s32 rows;
    s32 unit;
    s32 dx;
    s32 dy;
    s32 x;
    s32 y;
    u8 *pixels;
    u8 *palette;
    u8 *src;
    u16 srcX;
    u16 srcY;
    fldTexAnim_t *anim;

    if (fldTexAnimLists[fldLastMapId][0] < 0 || fldLastMapId != fldLocation.map) {
        return;
    }
    for (i = 0; i < 10; i++) {
        id = fldTexAnimLists[fldLastMapId][i];
        if (id < 0) {
            return;
        }
        anim = &fldTexAnimTable[id];
        srcY = anim->srcY;
        srcX = anim->srcX;
        page = 16 * (srcY >> 8) + (srcX >> 6) - 23;
        if ((anim->mode & 0x60) != 0) {
            unit = fldTexAnimStepBufD[i];
            if (anim->count != unit) {
                x = (s16)srcX;
                y = (s16)srcY;
                rows = anim->count - unit;
                cols = anim->columnBytes;
                pixels = drawGetPicturePixels(fldGetTexPagePicture(page, x, y));
                if (pixels == NULL) {
                    continue;
                }
                src = fldTexAnimInitBufB[i] + fldTexAnimStepBufD[i] * cols;
                dx = (s16)(x - anim->flags);
                dy = (s16)(y - anim->baseY);
                for (r = 0; r < rows; r++) {
                    for (c = 0; c < cols; c++) {
                        pixels[512 * ((dy + r) >> 3) + 128 * ((dx + c) >> 4) + 16 * ((dy + r) & 7) + ((dx + c) & 0xF)] = *src++;
                    }
                }
                unit = fldTexAnimStepBufD[i];
            }
            if (unit != 0) {
                x = (s16)anim->srcX;
                y = (s16)(anim->srcY + anim->count - unit);
                cols = anim->columnBytes;
                pixels = drawGetPicturePixels(fldGetTexPagePicture(page, x, y));
                src = fldTexAnimInitBufB[i];
                dx = (s16)(x - anim->flags);
                dy = (s16)(y - anim->baseY);
                for (r = 0; r < unit; r++) {
                    for (c = 0; c < cols; c++) {
                        pixels[512 * ((dy + r) >> 3) + 128 * ((dx + c) >> 4) + 16 * ((dy + r) & 7) + ((dx + c) & 0xF)] = *src++;
                    }
                }
            }
        } else if (fldTexAnimStepBufE[i] == 0) {
            x = (s16)srcX;
            y = (s16)srcY;
            cols = anim->columnBytes;
            rows = anim->count;
            if (anim->mode < 0) {
                palette = drawGetPicturePalette(fldGetTexPagePicture(16 * (fldTexAnimInitBuf[i].py / 256) + fldTexAnimInitBuf[i].px / 64 - 23, fldTexAnimInitBuf[i].px, fldTexAnimInitBuf[i].py));
                src = fldTexAnimInitBufB[i] + fldTexAnimStepBufC[i] * cols;
                for (r = 0; r < rows; r++) {
                    for (c = 0; c < cols; c++) {
                        palette[c] = *src++;
                    }
                    palette += 64;
                }
            } else if ((anim->mode & 0x40) == 0) {
                pixels = drawGetPicturePixels(fldGetTexPagePicture(page, x, y));
                src = fldTexAnimInitBufB[i] + fldTexAnimStepBufC[i] * (cols * rows);
                dx = 2 * (x - (u16)anim->flags);
                dy = y - (u16)anim->baseY;
                for (r = 0; r < rows; r++) {
                    for (c = 0; c < cols; c++) {
                        pixels[512 * ((dy + r) >> 3) + 128 * ((dx + c) >> 4) + 16 * ((dy + r) & 7) + ((dx + c) & 0xF)] = *src++;
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM(fldTexAnimApply);
#endif

#ifdef NON_MATCHING
/* 48 of 56 words differ: retest */
void fldUpdateWarpFade(fldPrimList_t *a1)
{
    s32 active;
    s32 v;

    if (fldFadeActive.inside.active == 1) {
        fldFadeActive.inside.active = 0;
    }
    if (fldFadeActive.outside.active == 1) {
        if (fldFadeMode[0] == 1) {
            drawFadeInBlackFrames(fldFadeFrames);
            drawFadeWait();
            fldFadeActive.outside.active = 0;
        } else {
            if (fldFadeMode[0] == 0) {
                drawFadeOutBlackFrames(fldFadeFrames);
                drawFadeWait();
            }
            fldFadeActive.outside.active = 0;
        }
    }
    active = fldFadeActive.active;
    if (active == 1) {
        active = 0;
    }
    fldFadeActive.active = active;
    if (fldFadeActive.inside.active == 0) {
        v = fldFadeActive.active;
        if (fldFadeActive.outside.active == 0) {
            if (fldFadeActive.inside.mode == 1) {
                v = 0;
            }
            if (fldFadeActive.outside.mode == 1) {
                v = 0;
            }
            fldFadeActive.active = v;
        }
    }
}
#else
INCLUDE_ASM(fldUpdateWarpFade);
#endif

INCLUDE_DATA(fldDngEfctTable);

INCLUDE_ASM(fldDngEfctInit);

#ifdef NON_MATCHING
/* 10 of 11 words differ: ValueB[1] likely separate global dword_8E9A14C (hdr placeholder); lui/addiu base differs */
void cmbResetRoom(void)
{
    cmbResetRoomValueB[1] = 4;
    cmbRoomIndex = 255;
    cmbTextWork = NULL;
    cmbResetRoomValueB[0] = 4;
}
#else
INCLUDE_ASM(cmbResetRoom);
#endif

void cmbResetRoomNop(void)
{
}

void cmbPlayWarpFadePreNop(void)
{
}

INCLUDE_ASM(cmbPlayWarpFade);

void cmbPlayWarpFadeNop(void)
{
}

void cmbWarpSelectUpdatePreNop(menuWin_t *menuWin)
{
}

INCLUDE_ASM(cmbWarpSelectUpdate);

void cmbSelectDrawPrompt(void)
{
    evtSelectDrawPrompt();
}

INCLUDE_ASM(cmbDrawMapSet);

void cmbSelectDrawPromptProc(SVECTOR *rot, VECTOR *scale, GsCOORDINATE2 *coord)
{
    MATRIX m;

    m.t[0] = coord->coord.t[0];
    m.t[1] = coord->coord.t[1];
    m.t[2] = coord->coord.t[2];
    gteLoadRotMatrix(rot, &m);
    if (scale)
        ScaleMatrix(&m, scale);
    coord->coord = m;
    coord->flg = 0;
}

void cmbRegenPartySp(void)
{
    sysGameRec_t *m;

    for (m = sysGameWork.member; m != &sysGameWork.member[6]; m++) {
        if ((m->flags & 0x11) == 0x11 && m->sp < m->spMax) {
            m->sp++;
        }
    }
}

INCLUDE_ASM(cmbDamageParty);
INCLUDE_ASM(cmbDrainPartySp);
INCLUDE_ASM(cmbInflictPoison);

void cmbUpdatePoison(void)
{
    sysGameRec_t *p;
    s32 poisoned = 0;
    s32 hp;

    for (p = sysGameWork.member; p != &sysGameWork.member[6]; p++) {
        if ((p->flags & 0x11) != 0x11) {
            continue;
        }
        if (p->cmdMaskTableIndex != 7) {
            continue;
        }
        hp = p->hp - p->hpMax / 16;
        poisoned = 1;
        if (hp <= 0) {
            p->hp = 1;
        } else {
            p->hp = hp;
        }
    }
    if (poisoned) {
        cmbStartPoisonSpr();
        sndPlaySe(0, 264);
    }
}

INCLUDE_DATA(cmbRunMemberScriptBuf);

INCLUDE_ASM(cmbRunMemberScript);

#ifdef NON_MATCHING
/* 4 aligned diffs: swapped count and script ID base materialization in prologue */
void cmbUpdateMemberTimers(s32 delta)
{
    sysGameWork_t *game = &sysGameWork;
    const s32 *flag = cmbUpdateMemberTimersBufB;
    const s32 *id = cmbRunMemberScriptBuf;
    const s32 *limit = cmbUpdateMemberTimersBuf;
    u32 *count = game->count;
    s32 i;
    s32 j;
    s32 time;

    i = 0;
    do {
        s32 bit = *flag;
        s32 wordOffset = (bit / 32) * (s32)sizeof(game->flags[0]);
        const u32 *word = (const u32 *)((s32)game + wordOffset
                                       + (s32)__builtin_offsetof(sysGameWork_t, flags));
        if (!(*word & (1 << (bit & 31)))) {
            goto advance;
        }
        for (j = 0; j != 6; j++) {
            if (sysGameWork.member[j].id == *id) {
                break;
            }
        }
        if (j == 6 || (sysGameWork.member[j].flags & 0x11) != 0x11) {
            goto advance;
        }
        time = *count + delta;
        *count = time;
        if (time >= *limit) {
            cmbRunMemberScript(i);
            *count = 0;
            game->flags[*flag / 32] &= ~(1U << (*flag & 31));
        }
advance:
        ++i;
        ++flag;
        ++count;
        ++limit;
        ++id;
    } while (i != 6);
}
#else
INCLUDE_ASM(cmbUpdateMemberTimers);
#endif

void cmbRefreshAilmentSpr(void)
{
    sysGameRec_t *member;
    s32 found = 0;

    for (member = sysGameWork.member; member != &sysGameWork.member[6]; member++) {
        if ((member->flags & 0x11) == 0x11 && member->cmdMaskTableIndex == 3) {
            found = 1;
        }
    }
    if (found) {
        if (__builtin_expect(cmbAilmentSprAnim.active == 0, 0)) {
            goto start;
        }
        return;
    }
    if (__builtin_expect(cmbAilmentSprAnim.active != 0, 1)) {
        cmbFreeAilmentSpr();
    }
    return;
start:
    cmbStartAilmentSpr();
}

INCLUDE_DATA(fldEndEncTable);
INCLUDE_DATA(fldEndEncAvoidTable);
INCLUDE_DATA(cmbWarpDestTable);
INCLUDE_DATA(cmbWarpDestPrompt_ElevatorCurrentlyB4FChooseFloor);
INCLUDE_DATA(cmbWarpDestLabel_GoToB4F);
INCLUDE_DATA(cmbWarpDestPrompt_ElevatorCurrentlyB1FChooseFloorId19);
INCLUDE_DATA(cmbWarpDestLabel_GoToB1FId19);
INCLUDE_DATA(cmbWarpDestPrompt_ElevatorCurrently5FChooseFloor);
INCLUDE_DATA(cmbWarpDestLabel_GoTo5F);
INCLUDE_DATA(cmbWarpDestPrompt_ElevatorCurrently4FChooseFloorId17);
INCLUDE_DATA(cmbWarpDestLabel_GoTo4FId17);
INCLUDE_DATA(cmbWarpDestPrompt_ElevatorCurrently3FChooseFloor);
INCLUDE_DATA(cmbWarpDestLabel_GoTo3F);
INCLUDE_DATA(cmbWarpDestPrompt_ElevatorCurrently2FChooseFloorId15);
INCLUDE_DATA(cmbWarpDestLabel_GoTo2FId15);
INCLUDE_DATA(cmbWarpDestPrompt_ElevatorCurrently1FChooseFloorId14);
INCLUDE_DATA(cmbWarpDestLabel_GoTo1FId14);
INCLUDE_DATA(cmbWarpDestPrompt_ElevatorCurrentlyB8FChooseFloor);
INCLUDE_DATA(cmbWarpDestLabel_GoToB8F);
INCLUDE_DATA(cmbWarpDestPrompt_ElevatorCurrentlyB5FChooseFloor);
INCLUDE_DATA(cmbWarpDestLabel_GoToB5F);
INCLUDE_DATA(cmbWarpDestPrompt_ElevatorCurrently4FChooseFloorId11);
INCLUDE_DATA(cmbWarpDestLabel_GoTo4FId11);
INCLUDE_DATA(cmbWarpDestPrompt_ElevatorCurrentlyB1FChooseFloorId10);
INCLUDE_DATA(cmbWarpDestLabel_GoToB1FId10);
INCLUDE_DATA(cmbWarpDestPrompt_ElevatorCurrently4FChooseFloorId9);
INCLUDE_DATA(cmbWarpDestLabel_GoTo4FId9);
INCLUDE_DATA(cmbWarpDestPrompt_ElevatorCurrently2FChooseFloorId8);
INCLUDE_DATA(cmbWarpDestLabel_GoTo2FId8);
INCLUDE_DATA(cmbWarpDestPrompt_ElevatorCurrently1FChooseFloorId7);
INCLUDE_DATA(cmbWarpDestLabel_GoTo1FId7);
INCLUDE_DATA(cmbWarpDestPrompt_ElevatorCurrentlyB1FChooseFloorId6);
INCLUDE_DATA(cmbWarpDestLabel_GoToB1FId6);
INCLUDE_DATA(cmbWarpDestLabel_3FId5);
INCLUDE_DATA(cmbWarpDestLabel_3FId4);
INCLUDE_DATA(cmbWarpDestLabel_3FId3);
INCLUDE_DATA(cmbWarpDestLabel_3FId2);
INCLUDE_DATA(cmbWarpDestLabel_2F);
INCLUDE_DATA(cmbWarpDestLabel_1F);
INCLUDE_DATA(cmbWarpSelectTable);
INCLUDE_DATA(cmbWarpSelectRecs);
INCLUDE_DATA(cmbWarpText_StopRiding);
INCLUDE_DATA(cmbDamagePartyTable);
INCLUDE_DATA(cmbDrainPartySpTable);
INCLUDE_DATA(cmbScriptTable);
INCLUDE_DATA(cmbUpdateMemberTimersBuf);
INCLUDE_DATA(cmbUpdateMemberTimersBufB);

INCLUDE_ASM(fldEndEncAvoid);
INCLUDE_ASM(fldEndEncRate);
INCLUDE_DATA(cmbGetMemberTimerLeftBufC);
INCLUDE_DATA(cmbGetMemberTimerLeftBufD);

INCLUDE_ASM(cmbGetMemberTimerLeft);
INCLUDE_DATA(cmbRunWarpSelectUnread);
INCLUDE_DATA(fldEndEncCurTable);
INCLUDE_DATA(cmbWarpEntry);
INCLUDE_DATA(cmbWarpWork);
INCLUDE_DATA(cmbRunWarpSelectUnreadB);
INCLUDE_DATA(cmbRunWarpSelectUnreadC);
INCLUDE_DATA(cmbWarpRow);
INCLUDE_DATA(cmbWarpCol);
INCLUDE_DATA(cmbWarpSelectCursor);
INCLUDE_DATA(cmbWarpCursor);
INCLUDE_DATA(cmbRunWarpSelectValueF);
INCLUDE_DATA(cmbWarpSelectId);
INCLUDE_DATA(cmbRoomIndex);

INCLUDE_ASM(cmbRunWarpSelect);

#ifdef NON_MATCHING
/* 27 of 65 words differ: retest */
void fldObjCalcMatrix(fldObjCalcMatrixWork_t *a1, GsCOORDINATE2 *a2, VECTOR *a3, SVECTOR *a4)
{
    MATRIX m;
    s32 x;
    s32 y;
    s32 z;

    fldSetPrimPtrRetDProc(a2, &a1->coord2);
    x = a3->vx;
    y = a3->vy;
    z = a3->vz;
    a1->scale.vz = 4096;
    a1->trans.vx = x;
    a1->trans.vy = y;
    a1->trans.vz = z;
    a1->coord2.coord.t[0] = x;
    a1->coord2.coord.t[1] = y;
    a1->coord2.coord.t[2] = z;
    a1->scale.vx = 4096;
    a1->scale.vy = 4096;
    a1->rot.vy = a4->vy;
    a1->rot.vx = a4->vx;
    a1->rot.vz = a4->vz;
    m.t[0] = x;
    m.t[1] = y;
    m.t[2] = z;
    gteLoadRotMatrix(&a1->rot, &m);
    if (&a1->scale != NULL) {
        ScaleMatrix(&m, &a1->scale);
    }
    a1->coord2.coord = m;
    a1->coord2.flg = 0;
}
#else
INCLUDE_ASM(fldObjCalcMatrix);
#endif

INCLUDE_DATA(cmbRoomNameFlag);
INCLUDE_DATA(cmbSetRoomNameValueC);
INCLUDE_DATA(cmbSetRoomNameValueD);
INCLUDE_DATA(cmbTextWork);

INCLUDE_ASM(cmbSetRoomName);

void fldInitMes(fldPrimList_t *a1)
{
    evtMesInit(fldGetMapWork()->mem, 0x15000, 0x130, 496);
    evtMesWinInit(a1[0].buf, a1[1].buf, 2);
}

INCLUDE_DATA(cmbScriptSpecial);

void cmbInitScript(void *ctx, u8 *script)
{
    cmbScriptCtx = ctx;
    cmbScriptFirstRun = 1;
    cmbScriptId = -1;
    cmbScriptRegMask = 0;
    cmbScriptState = 0;
    cmbSlideResume[0] = 0;
    cmbRunMemberScriptFlagB[0] = 0;
    cmbScriptSpecial = 0;
    cmbMesArgSaved = 0;
}

INCLUDE_ASM(cmbSaveMesArg);

INCLUDE_DATA(cmbScriptFileTable);

#ifdef NON_MATCHING
/* 125 of 129 words differ: target tests mode==0 before id==cmbScriptId and keeps state stores in a different order; switch of mode/id branch shapes not matched (1 check) */
void cmbLoadScript(void *buf, s32 id, u8 mode, s32 startMode)
{
    u32 *pack;
    void *data;
    s32 unused;
    u32 size;

    if (id == 0xFFFFFFF) {
        id = 14;
    }
    cmbPlayerBusy[0] = 1;
    cmbScriptMode = startMode;
    fldLocation.cmbScriptBuf = buf;
    cmbScriptRegMask = 0;
    cmbScriptSpecial = 0;
    if (!cmbMesArgSaved && cmbLoadScriptProc(id, buf)) {
        cmbScriptState = 3;
        return;
    }
    if (id == 74) {
        sysRequestClear();
        cmbScriptSpecial = 1;
    }
    if (mode == 0) {
        if (id == cmbScriptId) {
            cmbScriptState = 3;
            return;
        }
        cmbScriptId = id;
        cmbScriptState = 1;
        if (id == 74) {
            cmbScriptState = 3;
            size = 12208;
            fileLoadByIdWait(0x2712, &pack, &unused, 0, 12208);
            packGetEntry(pack, 0, &data, &size);
            memcpy(fldLocation.cmbScriptBuf, data, size);
            fileFreeBuf(pack);
            return;
        }
        fileBnpStartLoadAlloc(5001, &cmbScriptFileTable[id], 1, cmbLoadScriptCb);
        return;
    }
    if (mode == 1 && id != cmbScriptId) {
        cmbScriptId = id;
        cmbScriptState = 2;
        if (id == 74) {
            cmbScriptState = 0;
            size = 12208;
            fileLoadByIdWait(0x2712, &pack, &unused, 0, 12208);
            packGetEntry(pack, 0, &data, &size);
            memcpy(fldLocation.cmbScriptBuf, data, size);
            fileFreeBuf(pack);
            return;
        }
        fileBnpStartLoadAlloc(5001, &cmbScriptFileTable[id], 1, cmbLoadScriptCb);
    }
}
#else
INCLUDE_ASM(cmbLoadScript);
#endif

INCLUDE_ASM(cmbSetScript);

s32 cmbWaitFade(void)
{
    s32 i;
    s32 result;

    i = 60;
    while (i != 0) {
        sysWaitFrame(0);
        i--;
        if (!fldGetDebugWarpFlag()) {
            break;
        }
    }
    menuPlaceNameSetMode(4);
    i = 0;
    result = 0;
    while (i != 60) {
        i++;
        sysWaitFrame(0);
        result = fldGetDebugWarpFlag();
        if (!result) {
            break;
        }
    }
    return result;
}

INCLUDE_ASM(cmbWaitScript);

void cmbUpdateMes(s32 arg)
{
    evtMesUpdateTexts();
    evtMesWinUpdate(0);
}

void cmbUpdateScript(s32 a1)
{
    if (!cmbScriptState)
        return;

    switch (cmbScriptState) {
    case 4:
        if (cmbBankLoadActive[0])
            cmbUpdateBankLoad();
        scrRunThreads();
        evtPicUpdateLoad();
        evtPicDraw(a1);
        evtSelectUpdate();
        if (cmbScriptSpecial) {
            sysRunRequest();
            fldRequestShopProc();
        }
        if (cmbScriptProcStatus[0] != 3)
            return;
        cmbScriptSpecial = 0;
        cmbScriptState = 0;
        cmbFreePlayerChara();
        fldPlayerTurnStep = 85;
        if (cmbMesArgSaved) {
            cmbMesArgSaved = 0;
            fldLocation.evtMesArg = cmbMesArgSave;
        }
        switch (cmbScriptMode) {
        case 2:
            cmbRunObjChain(&cmbSavedObj);
            fldSetupFloorFlagB = 1;
            break;
        case 1:
            fldSetupFloorFlagB = 1;
            break;
        }
        if (fldLoadMapValueE && !cmbRunMemberScriptFlagB[0]) {
            cmbSlideResume[0] = 1;
            cmbSlideDirSaved = scrWork->bank.vars[0];
        }
        return;

    case 2:
        fileBnpUpdateLoad();
        if (fileGetBnpBusy())
            return;
        cmbScriptState = 0;
        return;

    case 1:
        fileBnpUpdateLoad();
        if (fileGetBnpBusy())
            return;
        cmbScriptState = 3;
        return;

    case 3:
        if (fldPlayerTurnReq[0])
            return;
        cmbMoveActive.active = 0;
        cmbTurnActive.active = 0;
        cmbBankLoadActive[0] = 0;
        fldFadeActive.inside.active = 0;
        fldFadeActive.outside.active = 0;
        cmbUpdateScriptUnread = 0;
        fldFadeActive.active = 0;
        cmbFreeAilmentSpr();
        cmbStartScript(fldLocation.cmbScriptBuf, cmbScriptMode);
        return;
    }
}

INCLUDE_ASM(cmbStartScriptProc);

INCLUDE_DATA(lit_SSTART_08c16abc);
INCLUDE_DATA(lit_SNOMONEY_08c16ac4);
INCLUDE_DATA(lit_SDECIDEROHA_08c16acc);
INCLUDE_DATA(lit_SDECIDE_08c16ad8);

#ifdef NON_MATCHING
/* 45 of 106 words differ: retest */
s32 cmbStartScript(btlEcmWorkScrBuf_t *a1, s32 a2)
{
    s32 i;

    if (cmbScriptState == 4) {
        while (1) {
        }
    }
    while (cmbScriptState == 2) {
        cmbUpdateScript(0);
        VSync(0);
        if (cmbScriptState != 2) {
            break;
        }
        cmbUpdateScript(0);
        VSync(0);
    }
    cmbScriptMode = a2;
    evtInitScriptWork(fldGetMapHdr()->startScriptBuf, cmbScriptCtx->state, 4, a1, 2, cmbScriptFirstRun, 960, 0, 0, 506, 2, 1);
    if (cmbScriptFirstRun == 1) {
        cmbScriptFirstRun = 0;
    }
    if (cmbScriptRegMask != 0) {
        for (i = 0; i < 10; i++) {
            if ((1 << i) & cmbScriptRegMask) {
                scrSetWorkReg(i, cmbScriptRegs[i]);
            }
        }
        cmbScriptRegMask = 0;
    }
    scrStartProcByName("START", cmbScriptProcStatus);
    cmbScriptState = 4;
    return cmbWaitFade();
}
#else
INCLUDE_ASM(cmbStartScript);
#endif

INCLUDE_ASM(cmbTurnCamera);
INCLUDE_ASM(cmbMoveCenter);
INCLUDE_ASM(cmbFocusChara);
INCLUDE_ASM(cmbRequestMmap);
INCLUDE_ASM(cmbSetView);
INCLUDE_ASM(cmbSetFree);

void cmbClearFree(void)
{
}

INCLUDE_ASM(cmbPlaySe);

void cmbPlayEventSound(s32 id)
{
    sndPlayEventSound(id);
}

void cmbFadeSound(s32 a1, s32 a2, s32 a3)
{
}

void cmbFadeOutSound(s32 a1, s32 a2)
{
}

INCLUDE_ASM(cmbStopSound);

void cmbStopSoundResult3(s32 a1, u8 *a2)
{
    *a2 = 3;
}

INCLUDE_ASM(cmbStartFree);

void cmbStopFree(void)
{
    cmbPlayerBusy[0] = 1;
    cmbPlayerSprPos.cmbPlayerIdleCount = 0;
}

void cmbRequestEvent(void)
{
    cmbEventReq = 1;
}

INCLUDE_DATA(cmbZoom);
INCLUDE_DATA(cmbZoomStatus);
INCLUDE_DATA(cmbZoomFrames);
INCLUDE_DATA(cmbMesArgSave);
INCLUDE_DATA(cmbMesArgSaved);
INCLUDE_DATA(D_08D0247C);
INCLUDE_DATA(cmbScriptId);
INCLUDE_DATA(cmbScriptFirstRun);
INCLUDE_DATA(cmbScriptCtx);
INCLUDE_DATA(cmbScriptProcStatus);

INCLUDE_ASM(cmbStartZoom);

void cmbClearZoom(void)
{
    cmbZoom = 0;
    cmbZoomFrames = 0;
    cmbZoomStatus = 0;
}

void cmbUpdateZoom(void)
{
    ScePspFVector3 scale;
    s32 zoom;
    f32 amount;

    if (cmbZoomStatus == NULL)
        return;
    sceGumMatrixMode(GU_PROJECTION);
    sceGumPushMatrix();
    sceGumLoadIdentity();
    zoom = -(u32)cmbZoom;
    zoom += 4096;
    amount = (f32)zoom * 0.00024414062f;
    scale.x = amount;
    scale.y = amount;
    scale.z = amount;
    sceGumPerspective(sysGuGetFovDeg() * 3.1415927f / 180.0f, 1.7647059f, 1.0f, 1000000.0f);
    sceGumScale(&scale);
    sceGumStoreMatrix(&sysGuProjMatrix);
    sceGumPopMatrix();
    sceGumMatrixMode(GU_MODEL);
    sceGumLoadIdentity();
    if (--cmbZoomFrames <= 0) {
        *cmbZoomStatus = 3;
        cmbZoomStatus = NULL;
    }
}

s32 cmbGetZoom(void)
{
    s32 result;

    result = 0;
    if (cmbZoomStatus)
        return cmbZoom;
    return result;
}

INCLUDE_ASM(cmbRequestBattle);

s32 cmbLoadScriptCb(fileBnpLoad_t *req, fileBnpMsg_t *msg)
{
    s32 index = req->index - 1;
    void *buf;
    void *entry;

    if (msg->kind == 1) {
        msg->data = fldLocation.cmbScriptBuf;
        buf = fldLocation.cmbScriptBuf;
        entry = fileBnpGetEntry(index);
        memcpy(buf, entry, fileBnpGetEntrySize(index));
        fileBnpFreeEntry(index);
        return 0;
    }
    fileBnpFreeEntry(index);
    return 0;
}

s32 cmbGetScriptSpecial(void)
{
    return cmbScriptSpecial;
}

INCLUDE_ASM(cmbSetMapBit);

void cmbSetMapBitNop(s32 a1, s32 a2)
{
}

INCLUDE_ASM(cmbSetMapBitRect);

void cmbSetMapCellBits(s16 *pos)
{
    fldGetFloorInfoWork_t *work;
    s32 x;
    s32 y;
    s32 cx;
    s32 cy;
    u16 *cells;
    u16 *row;

    x = pos[0] / 2;
    y = pos[1] / 2;
    work = cmbGetMapWork();
    cx = x * 2;
    cy = y * 2;
    cells = work->cellAttrs;
    if (cells[cx + cy * work->width] != 0x8000) {
        (fldMapBits + cx / 8)[cy * fldMapBitsStride] |= cmbMapBitMaskCell[cx % 8];
    }
    row = &cells[cx];
    if (row[cy * work->width + 1] != 0x8000) {
        (fldMapBits + (cx + 1) / 8)[cy * fldMapBitsStride] |= cmbMapBitMaskCell[(cx + 1) % 8];
    }
    if (row[(cy + 1) * work->width] != 0x8000) {
        (fldMapBits + cx / 8)[(cy + 1) * fldMapBitsStride] |= cmbMapBitMaskCell[cx % 8];
    }
    if (row[(cy + 1) * work->width + 1] != 0x8000) {
        (fldMapBits + (cx + 1) / 8)[(cy + 1) * fldMapBitsStride] |= cmbMapBitMaskCell[(cx + 1) % 8];
    }
}

s32 cmbGetExitReturn(void)
{
    return cmbExitReturn;
}

void cmbSetExitReturn(s32 value)
{
    cmbExitReturn = value;
}

INCLUDE_DATA(cmbExitEvent);

s32 cmbGetExitEvent(void)
{
    return cmbExitEvent;
}

INCLUDE_DATA(cmbExitTarget);

void cmbClearExitEvent(void)
{
    cmbExitEvent = 0;
    cmbExitTarget = 0;
}

s32 cmbGetExitTarget(void)
{
    return cmbExitTarget;
}

INCLUDE_ASM(cmbRunObjChain);
INCLUDE_ASM(cmbStopObjChain);
INCLUDE_ASM(cmbPlayAmbientSe);

#ifdef NON_MATCHING
/* Register allocation and branch scheduling around tile scans and overlap caps (1018 words differ) */
s32 cmbCheckMapHit(cmbCheckMapHitWork_t *hit, fldPlayerMove_t *move, s32 direct)
{
    struct {
        SVECTOR delta;
        u16 oldTile[4];
    } __attribute__((aligned(4))) scratch;
    const u16 *cells = fldGetMapWork()->cells;
    s8 oldLeft, oldRight, oldTop, oldBottom;
    s8 left, right, top, bottom;
    s32 active;
    s32 eventHit = 0;
    s32 blocked = 0;
    s16 x, z;
    s16 xMin, xMax, zMax, zMin;
    s32 i;
    u16 *tile;
    u16 overlap;

    if (direct) {
        scratch.delta.vx = move->pos;
        scratch.delta.vy = move->count;
        scratch.delta.vz = move->z;
    } else {
        gte_ldv0(&move->vector);
        gte_rt();
        gte_stsv(&scratch.delta);
    }
    hit->pos3 = scratch.delta;

    if (fldLocation.sndEventSoundOn) {
        goto previousTiles;
    }
    active = 1;

nextTiles:
    x = fldInitPlayerValueB.camOffset[0] + (u16)scratch.delta.vx;
    z = fldInitPlayerValueB.camOffset[2] + (u16)scratch.delta.vz;
    left = cmbHitCellX(x, -95);
    xMin = x - 96;
    xMax = x + 96;
    zMax = z + 96;
    zMin = z - 96;
    hit->corners[0].vx = xMin;
    hit->corners[1].vx = xMax;
    hit->corners[0].vz = zMax;
    hit->corners[2].vz = zMin;
    hit->pos.vx = x;
    hit->pos.vz = z;
    hit->corners[2].vx = xMin;
    hit->corners[3].vx = xMax;
    hit->corners[1].vz = zMax;
    hit->corners[3].vz = zMin;
    hit->corners[3].vy = 0;
    hit->corners[2].vy = 0;
    hit->corners[1].vy = 0;
    hit->corners[0].vy = 0;

    if (left < 0 || left >= fldLocation.cellWidth) {
        return 0xFFFF;
    }
    right = cmbHitCellX(x, 96);
    if (right < 0 || right >= fldLocation.cellWidth) {
        return 0xFFFF;
    }
    top = cmbHitCellZ(z, 96);
    if (top < 0 || top >= fldLocation.cellHeight) {
        return 0xFFFF;
    }
    bottom = cmbHitCellZ(z, -95);
    if (bottom < 0 || bottom >= fldLocation.cellHeight) {
        return 0xFFFF;
    }
    hit->cellX[0] = left;
    hit->cellZ[2] = bottom;
    hit->cellX[2] = left;
    hit->cellZ[3] = bottom;
    hit->cellX[1] = right;
    hit->cellZ[0] = top;
    hit->cellX[3] = right;
    hit->cellZ[1] = top;
    hit->w[0] = cells[left + top * fldLocation.cellWidth];
    hit->w[1] = cells[right + top * fldLocation.cellWidth];
    hit->w[2] = cells[left + bottom * fldLocation.cellWidth];
    hit->w[3] = cells[right + bottom * fldLocation.cellWidth];

    if (fldLocation.sndEventSoundOn) {
        if (direct && !active) {
            hit->cellX[0] = oldLeft;
            hit->cellX[2] = oldLeft;
            hit->cellX[1] = oldRight;
            hit->cellZ[0] = oldTop;
            hit->cellZ[2] = oldBottom;
            hit->cellX[3] = oldRight;
            hit->cellZ[1] = oldTop;
            hit->cellZ[3] = oldBottom;
            hit->w[0] = cells[oldLeft + oldTop * fldLocation.cellWidth];
            hit->w[1] = cells[oldRight + oldTop * fldLocation.cellWidth];
            hit->w[2] = cells[oldLeft + oldBottom * fldLocation.cellWidth];
            hit->w[3] = cells[oldRight + oldBottom * fldLocation.cellWidth];
            active = 1;
        }
    }

    for (tile = hit->w, i = 0; i != 4; i++, tile++) {
        u16 cell = *tile;
        if ((cell & 0x6000) == 0x2000 && (cell & 0x1C00) == 0xC00) {
            const fldMapEventsHdr_t *event = &FLD_EVENTS_FROM_LINK(fldMapEvents->hdr)[cell & 0x3FF];
            u16 flag = event->flag;
            if (!(sysGameWork.flags[flag >> 5] & (1U << (flag & 31)))) {
                if (fldLocation.sndEventSoundOn && !direct) {
                    if (qstGetPictureHitType((u16)event->bank)) {
                        active = 0;
                        *tile = 0;
                        continue;
                    }
                }
                if (!active) {
                    *tile = 0;
                } else {
                    eventHit |= 0x4000;
                    *tile |= 0x8000;
                }
            }
        }
    }

    x = hit->corners[0].vx;
    overlap = cmbHitCellEdge(x) - x + 256;
    if (overlap > 192) {
        goto capWidth0;
    }
    hit->h[0] = overlap;
    z = hit->corners[0].vz;
    overlap = 256 - (cmbHitCellEdge(z) - z);
    if (overlap > 192) {
        goto capHeight0;
    }
storeHeight0:
    hit->areaA[0] = overlap;
    x = hit->corners[1].vx;
    overlap = x - cmbHitCellEdge(x);
    if (overlap > 192) {
        goto capWidth1;
    }
storeWidth1:
    hit->h[1] = overlap;
    z = hit->corners[1].vz;
    overlap = 256 - (cmbHitCellEdge(z) - z);
    if (overlap > 192) {
        goto capHeight1;
    }
storeHeight1:
    hit->areaA[1] = overlap;
    x = hit->corners[2].vx;
    overlap = cmbHitCellEdge(x) - x + 256;
    if (overlap > 192) {
        goto capWidth2;
    }
storeWidth2:
    hit->h[2] = overlap;
    z = hit->corners[2].vz;
    overlap = cmbHitCellEdge(z) - z;
    if (overlap > 192) {
        goto capHeight2;
    }
storeHeight2:
    hit->areaA[2] = overlap;
    x = hit->corners[3].vx;
    overlap = x - cmbHitCellEdge(x);
    if (overlap > 192) {
        goto capWidth3;
    }
storeWidth3:
    hit->h[3] = overlap;
    z = hit->corners[3].vz;
    overlap = cmbHitCellEdge(z) - z;
    if (overlap > 192) {
        goto capHeight3;
    }
storeHeight3:
    hit->areaA[3] = overlap;

testMovement:
    if (scratch.delta.vx != 0) {
        s32 row = -((hit->pos.vz < 0 ? hit->pos.vz - 255 : hit->pos.vz) / 256);
        s32 col;
        s16 edgeX;
        u16 cell;

        if (scratch.delta.vx < 0) {
            cell = cells[left + row * fldLocation.cellWidth];
            if ((cell & 0x6000) != 0x6000) {
                goto testZMovement;
            }
            col = left;
            edgeX = cmbHitWork.pos.vx - 96;
        } else {
            cell = cells[right + row * fldLocation.cellWidth];
            if ((cell & 0x6000) != 0x6000) {
                goto testZMovement;
            }
            col = right;
            edgeX = cmbHitWork.pos.vx + 96;
        }
        if (cmbHitShapeAt(cell, col, row, edgeX, cmbHitWork.pos.vz)) {
            blocked = 0x8000;
        }
    }

testZMovement:
    if (scratch.delta.vz != 0) {
        s32 col = (hit->pos.vx > 0 ? hit->pos.vx + 255 : hit->pos.vx) / 256;
        if (scratch.delta.vz < 0) {
            u16 cell = cells[col + bottom * fldLocation.cellWidth];
            if ((cell & 0x6000) == 0x6000 &&
                cmbHitShapeAt(cell, col, bottom, cmbHitWork.pos.vx, (s16)(cmbHitWork.pos.vz - 96))) {
                blocked |= 0x8000;
            }
        } else {
            u16 cell = cells[col + top * fldLocation.cellWidth];
            if ((cell & 0x6000) == 0x6000 &&
                cmbHitShapeAt(cell, col, top, cmbHitWork.pos.vx, (s16)(cmbHitWork.pos.vz + 96))) {
                blocked |= 0x8000;
            }
        }
    }

    for (i = 0, tile = hit->w; i != 4; i++, tile++) {
        u16 cell = *tile;
        if ((cell & 0x6000) == 0x6000) {
            const SVECTOR *corner = &hit->corners[i];
            if (!cmbHitShapeAt(cell, hit->cellX[i], hit->cellZ[i], corner->vx, corner->vz)) {
                *tile = cell & 0x7FFF;
            }
        }
    }
    return ((hit->w[0] | hit->w[1] | hit->w[2] | hit->w[3]) & 0x8000) | blocked | eventHit;

capWidth0:
    hit->h[0] = 192;
    z = hit->corners[0].vz;
    overlap = 256 - (cmbHitCellEdge(z) - z);
    if (overlap <= 192) {
        goto storeHeight0;
    }
    goto capHeight0;

capHeight0:
    hit->areaA[0] = 192;
    x = hit->corners[1].vx;
    overlap = x - cmbHitCellEdge(x);
    if (overlap <= 192) {
        goto storeWidth1;
    }
    goto capWidth1;

capWidth1:
    hit->h[1] = 192;
    z = hit->corners[1].vz;
    overlap = 256 - (cmbHitCellEdge(z) - z);
    if (overlap <= 192) {
        goto storeHeight1;
    }
    goto capHeight1;

capHeight1:
    hit->areaA[1] = 192;
    x = hit->corners[2].vx;
    overlap = cmbHitCellEdge(x) - x + 256;
    if (overlap <= 192) {
        goto storeWidth2;
    }
    goto capWidth2;

capWidth2:
    hit->h[2] = 192;
    z = hit->corners[2].vz;
    overlap = cmbHitCellEdge(z) - z;
    if (overlap <= 192) {
        goto storeHeight2;
    }
    goto capHeight2;

capHeight2:
    hit->areaA[2] = 192;
    x = hit->corners[3].vx;
    overlap = x - cmbHitCellEdge(x);
    if (overlap <= 192) {
        goto storeWidth3;
    }
    goto capWidth3;

capWidth3:
    hit->h[3] = 192;
    z = hit->corners[3].vz;
    overlap = cmbHitCellEdge(z) - z;
    if (overlap <= 192) {
        goto storeHeight3;
    }
    goto capHeight3;

capHeight3:
    hit->areaA[3] = 192;
    goto testMovement;

previousTiles:
    {
        u16 *oldTile = scratch.oldTile;
        u16 *p;

        x = fldInitPlayerValueB.camOffset[0];
        z = fldInitPlayerValueB.camOffset[2];
        oldLeft = cmbHitCellX(x, -95);
        hit->pos.vx = x;
        hit->pos.vz = z;
        if (oldLeft < 0 || oldLeft >= fldLocation.cellWidth) {
            oldLeft = -1;
        }
        oldRight = cmbHitCellX(x, 96);
        if (oldRight < 0 || oldRight >= fldLocation.cellWidth) {
            oldRight = -1;
        }
        oldTop = cmbHitCellZ(z, 96);
        if (oldTop < 0 || oldTop >= fldLocation.cellHeight) {
            oldTop = -1;
        }
        oldBottom = cmbHitCellZ(z, -95);
        if (oldBottom < 0 || oldBottom >= fldLocation.cellHeight) {
            oldBottom = -1;
        }

        oldTile[0] = 0;
        oldTile[1] = 0;
        oldTile[2] = 0;
        oldTile[3] = 0;
        if (oldLeft >= 0 && oldTop >= 0) {
            oldTile[0] = cells[oldLeft + oldTop * fldLocation.cellWidth];
        }
        if (oldTop >= 0 && oldRight >= 0) {
            oldTile[1] = cells[oldRight + oldTop * fldLocation.cellWidth];
        }
        if (oldLeft >= 0 && oldBottom >= 0) {
            oldTile[2] = cells[oldLeft + oldBottom * fldLocation.cellWidth];
        }
        if (oldRight >= 0 && oldBottom >= 0) {
            oldTile[3] = cells[oldRight + oldBottom * fldLocation.cellWidth];
        }

        p = oldTile;
        active = 1;
        if (direct) {
            do {
                u16 cell = *p++;
                if ((cell & 0x6000) == 0x2000 && (cell & 0x1C00) == 0xC00) {
                    const fldMapEventsHdr_t *event = &FLD_EVENTS_FROM_LINK(fldMapEvents->hdr)[cell & 0x3FF];
                    u16 flag = event->flag;
                    if (!(sysGameWork.flags[flag >> 5] & (1U << (flag & 31)))) {
                        active = 0;
                    }
                }
            } while (p != oldTile + 4);
        } else {
            do {
                u16 cell = *p++;
                if ((cell & 0x6000) == 0x2000 && (cell & 0x1C00) == 0xC00) {
                    s32 index = cell & 0x3FF;
                    s32 type = qstGetPictureHitType((u16)FLD_EVENTS_FROM_LINK(fldMapEvents->hdr)[index].bank);
                    u16 flag = FLD_EVENTS_FROM_LINK(fldMapEvents->hdr)[index].flag;
                    if (!(sysGameWork.flags[flag >> 5] & (1U << (flag & 31))) && type == 0) {
                        active = 0;
                    }
                }
            } while (p != oldTile + 4);
        }
    }
    goto nextTiles;
}
#else
INCLUDE_ASM(cmbCheckMapHit);
#endif

#ifdef NON_MATCHING
/* 338 of 350 words differ: retest */
void cmbMovePlayerHit(void)
{
    cmbCheckMapHitWork_t saved;
    fldPlayerMove_t move;
    s32 mat[8];
    s16 err;
    s16 r;
    s16 mul;
    s32 code;
    s32 k;

    fldInitPlayerValueB.dirRot.vx = 0;
    fldInitPlayerValueB.dirRot.vy = fldInitPlayerValueB.rot[1];
    fldInitPlayerValueB.dirRot.vz = 0;
    cmbHitWork.hitFlag = 0;
    memset(&mat[5], 0, 12);
    fldRotateByPlayerDir(mat);
    SetRotMatrix(mat);
    SetTransMatrix(mat);
    move = fldInitPlayerValueB.move;
    err = cmbCheckMapHit(&cmbHitWork, &move, 0);
    if (err >= 0) {
        return;
    }
    saved = cmbHitWork;
    if (fldInitPlayerValueB.move.pos == 0) {
        move.pos = fldInitPlayerValueB.move.z;
        r = cmbCheckMapHit(&cmbHitWork, &move, 0);
        if (r >= 0) {
            fldInitPlayerValueB.move.pos = move.pos;
            return;
        }
        err |= r;
        move.pos = -fldInitPlayerValueB.move.z;
        r = cmbCheckMapHit(&cmbHitWork, &move, 0);
        if (r >= 0) {
            fldInitPlayerValueB.move.pos = move.pos;
            return;
        }
        err |= r;
    } else if (fldInitPlayerValueB.move.z != 0) {
        move.pos = 0;
        r = cmbCheckMapHit(&cmbHitWork, &move, 0);
        if (r >= 0) {
            fldInitPlayerValueB.move.pos = 0;
            return;
        }
        err = (u16)(err | r);
        move.pos = fldInitPlayerValueB.move.pos;
        move.z = 0;
        r = cmbCheckMapHit(&cmbHitWork, &move, 0);
        err |= r;
        if (r >= 0) {
            fldInitPlayerValueB.move.z = 0;
            return;
        }
    } else {
        move.z = fldInitPlayerValueB.move.pos;
        r = cmbCheckMapHit(&cmbHitWork, &move, 0);
        if (r >= 0) {
            fldInitPlayerValueB.move.z = move.z;
            return;
        }
        err |= r;
        move.z = -fldInitPlayerValueB.move.pos;
        r = cmbCheckMapHit(&cmbHitWork, &move, 0);
        if (r >= 0) {
            fldInitPlayerValueB.move.z = move.z;
            return;
        }
        err |= r;
    }
    if (!(err & 0x4000)) {
        if (fldInitPlayerValueB.move.pos != 0) {
            if (fldInitPlayerValueB.move.z != 0) {
                if ((s16)fldInitPlayerValueB.move.z <= 0) {
                    code = 3;
                    if ((s16)fldInitPlayerValueB.move.pos < 1) {
                        code = 5;
                    }
                } else {
                    code = 1;
                    if ((s16)fldInitPlayerValueB.move.pos < 1) {
                        code = 7;
                    }
                }
            } else {
                code = 2;
                if ((s16)fldInitPlayerValueB.move.pos < 1) {
                    code = 6;
                }
            }
        } else {
            code = 0;
            if ((s16)fldInitPlayerValueB.move.z < 1) {
                code = 4;
            }
        }
        for (k = 0; k < 2; k++) {
            move = cmbPlayerHitTable[code].try[k].move;
            if (cmbCheckMapHit(&cmbHitWork, &move, 0) >= 0) {
                mul = fldPlayerMoveParamTable[fldPlayerMoveMode];
                move.z = mul * cmbPlayerHitTable[code].try[k].mulZ;
                move.pos = mul * cmbPlayerHitTable[code].try[k].mulPos;
                move.count = 0;
                if (cmbCheckMapHit(&cmbHitWork, &move, 0) >= 0) {
                    fldInitPlayerValueB.move = move;
                    cmbHitWork.hitFlag = 1;
                    return;
                }
            }
        }
    }
    cmbHitWork = saved;
    fldInitPlayerValueB.move.z = 0;
    fldInitPlayerValueB.move.pos = 0;
}
#else
INCLUDE_ASM(cmbMovePlayerHit);
#endif
INCLUDE_ASM(cmbRunExit);
INCLUDE_ASM(cmbRunExitEntry);

INCLUDE_DATA(lit_JtblCheckWallExit_08c00b18);
INCLUDE_DATA(lit_JtblCheckWallExit_08c00b38);

#ifdef NON_MATCHING
/* 331 of 344 words differ: nonmatch 331 (15 reg-only): compiles on current headers but fldPlayerMove writes use a separate base: header gap proposal 31 (fldInitPlayerValueB members); cmbHitWork.w/h/areaA hold flags/area words (proposal 21 renames). Retail tests corner[3] with blez (<= 0), keeps dir as s8 plus an s32 index, and the kind 0x800 branch calls cmbGetMapWork twice; layout of the first dir decision differs (retail beqz vz with li s0,2 in the delay slot, ours bnez) */
void cmbCheckWallExit(fldPlayerMove_t *a1)
{
    s8 dir;
    s32 idx;
    s32 i;
    s32 any;
    s32 best;
    s32 bestArea;
    s32 area;
    s32 j;
    u16 flags;
    s32 kind;
    s32 px;
    s32 py;
    u8 *corner;
    fldGetFloorInfoWork_t *map;

    if (cmbHitWork.pos3.vx) {
        dir = 2;
        if (cmbHitWork.pos3.vz) {
            dir = 1;
            if (cmbHitWork.pos3.vz <= 0) {
                dir = 3;
                if (cmbHitWork.pos3.vx <= 0) {
                    dir = 5;
                }
            } else if (cmbHitWork.pos3.vx <= 0) {
                dir = 7;
            }
        } else if (cmbHitWork.pos3.vx <= 0) {
            dir = 6;
        }
    } else {
        dir = 0;
        if (cmbHitWork.pos3.vz <= 0) {
            dir = 4;
        }
    }
    idx = dir;
    corner = cmbDirHitCorners[idx];
    if (corner[3] <= 0) {
        return;
    }
    any = 0;
    for (i = 0; i != corner[3]; i++) {
        any |= cmbHitWork.w[corner[i]];
    }
    if (!any) {
        return;
    }
    best = 0;
    bestArea = 0;
    for (j = 0; j != corner[3]; j++) {
        area = cmbHitWork.h[corner[j]] * cmbHitWork.areaA[corner[j]];
        if (bestArea >= area) {
            continue;
        }
        if ((cmbHitWork.w[corner[j]] & 0x6000) != 0x6000) {
            if ((cmbHitWork.w[corner[j]] & 0x7FFF) == 0) {
                continue;
            }
            bestArea = area;
            best = corner[j];
        }
    }
    flags = cmbHitWork.w[best];
    kind = flags & 0x1C00;
    if ((flags & 0x6000) != 0x2000) {
        return;
    }
    if (kind == 0x400) {
        map = cmbGetMapWork();
        py = fldLocation.y;
        px = fldLocation.x;
        switch (dir) {
        case 0:
            py = (s16)(fldLocation.y - 1);
            break;
        case 1:
            px = (s16)(fldLocation.x + 1);
            py = (s16)(fldLocation.y - 1);
            break;
        case 2:
            px = (s16)(fldLocation.x + 1);
            break;
        case 3:
            px = (s16)(fldLocation.x + 1);
            py = (s16)(fldLocation.y + 1);
            break;
        case 4:
            py = (s16)(fldLocation.y + 1);
            break;
        case 5:
            px = (s16)(fldLocation.x - 1);
            py = (s16)(fldLocation.y + 1);
            break;
        case 6:
            px = (s16)(fldLocation.x - 1);
            break;
        case 7:
            px = (s16)(fldLocation.x - 1);
            py = (s16)(fldLocation.y - 1);
            break;
        }
        if (px < 0) {
            px = 0;
        }
        if (py < 0) {
            py = 0;
        }
        if (px >= map->width) {
            px = (s16)(px - 1);
        }
        if (py >= map->height) {
            py = (s16)(py - 1);
        }
        if (map->cellAttrs[px + map->width * py] != 0x8000) {
            fldMapBits[(s16)(px / 8) + fldMapBitsStride * py] |= cmbMapBitMask[px % 8];
        }
        cmbExitByWall[0] = 1;
        cmbRunExitEntry(&FLD_EXITS_FROM_LINK(fldMapEvents->cmbExit)[flags & 0x3FF], 2);
        fldInitPlayerValueB.move.z = 0;
        fldInitPlayerValueB.move.pos = 0;
        fldInitPlayerValueB.move.count = 0;
    }
    if (kind == 0x800) {
        cmbGetMapWork();
        map = cmbGetMapWork();
        py = fldLocation.y;
        px = fldLocation.x;
        switch (dir) {
        case 0:
            py = (s16)(fldLocation.y - 1);
            break;
        case 1:
            px = (s16)(fldLocation.x + 1);
            py = (s16)(fldLocation.y - 1);
            break;
        case 2:
            px = (s16)(fldLocation.x + 1);
            break;
        case 3:
            px = (s16)(fldLocation.x + 1);
            py = (s16)(fldLocation.y + 1);
            break;
        case 4:
            py = (s16)(fldLocation.y + 1);
            break;
        case 5:
            px = (s16)(fldLocation.x - 1);
            py = (s16)(fldLocation.y + 1);
            break;
        case 6:
            px = (s16)(fldLocation.x - 1);
            break;
        case 7:
            px = (s16)(fldLocation.x - 1);
            py = (s16)(fldLocation.y - 1);
            break;
        }
        if (px < 0) {
            px = 0;
        }
        if (py < 0) {
            py = 0;
        }
        if (px >= map->width) {
            px = (s16)(px - 1);
        }
        if (py >= map->height) {
            py = (s16)(py - 1);
        }
        if (map->cellAttrs[px + map->width * py] != 0x8000) {
            fldMapBits[(s16)(px / 8) + fldMapBitsStride * py] |= cmbMapBitMask[px % 8];
        }
        cmbExitByWall[0] = 1;
        cmbRunExitEntry(&FLD_EXITS_FROM_LINK(fldMapEvents->cmbExit)[flags & 0x3FF], 0);
        fldInitPlayerValueB.move.z = 0;
        fldInitPlayerValueB.move.pos = 0;
        fldInitPlayerValueB.move.count = 0;
    }
}
#else
INCLUDE_ASM(cmbCheckWallExit);
#endif

INCLUDE_DATA(lit_InitCheckFloorEvent_08c00b58);
INCLUDE_DATA(cmbSlideSpeed);
INCLUDE_DATA(cmbExitReturn);
INCLUDE_DATA(cmbFrontTile);

#ifdef NON_MATCHING
/* slide tail merging, stack/register scheduling and local initializer relocation (1032 words differ; 1048/1103 words) */
void cmbCheckFloorEvent(void)
{
    u8 turnStatus;
    s16 slidePos[2];
    fldPlayerMove_t move = { 0, 0, 0, { 0, 0 } };
    cmbExit_t exit;
    s32 corner = 0;
    s32 best = 0;
    s32 i;
    u16 tile = 0;
    u16 kind;

    if (fldLocation.mapFloor == 0x316 && !(sysGameWork.flags[2] & 0x100000))
        return;

    cmbCheckMapHit(&cmbFloorHit, &move, 1);
    for (i = 0; i != 4; i++) {
        s32 area = cmbFloorHit.h[i] * (u32)cmbFloorHit.areaA[i];
        if (best < area || (cmbFloorHit.w[i] & 0x6000) == 0x6000) {
            best = area;
            corner = i;
        }
    }
    if (best != 0)
        tile = cmbFloorHit.w[corner];

    if (cmbSlideResume[0] != 0) {
        if ((tile & 0x7C00) != 0x3400) {
            u8 dir = cmbSlideDirSaved + 1;
            sysGameWork.slideDir = dir;
            sysGameWork.setupFloorState = 1;
            cmbSetFloorSlide(dir, slidePos);
        } else {
            cmbSlideResume[0] = 0;
            sysGameWork.slideDir = tile;
            sysGameWork.setupFloorState = 0;
            sysGameWork.slideTile = tile;
            cmbSetFloorSlide(tile, slidePos);
            sysGameWork.setupFloorState = 1;
        }
    } else {
        u8 state;
        s32 crossed;
        if (sysGameWork.setupFloorState == 1) {
            if (cmbFloorHit.w[0] != sysGameWork.slideTile && cmbFloorHit.w[1] != sysGameWork.slideTile &&
                cmbFloorHit.w[2] != sysGameWork.slideTile && cmbFloorHit.w[3] != sysGameWork.slideTile) {
                sysGameWork.setupFloorState = 2;
            } else {
                sysGameWork.slideDir = sysGameWork.slideTile;
                cmbSetFloorSlide(sysGameWork.slideTile, slidePos);
            }
        }
        state = sysGameWork.setupFloorState;
        crossed = state == 2;
        if (state == 0 || crossed) {
            if ((tile & 0x7C00) != 0x3400) {
                sysGameWork.setupFloorState = 0;
            } else if (!crossed) {
                sysGameWork.slideDir = tile;
                sysGameWork.slideTile = tile;
                cmbSetFloorSlide(tile, slidePos);
                sysGameWork.setupFloorState = 1;
            } else {
                sysGameWork.slideDir = sysGameWork.slideTile;
                cmbSetFloorSlide(sysGameWork.slideTile, slidePos);
                sysGameWork.slideTile = tile;
                sysGameWork.setupFloorState = 1;
            }
        }
    }

    if (cmbTileSeEnable != 0) {
        if ((tile & 0x7800) == 0x4000) {
            u32 sound = (tile >> 9) & 3;
            if (sound != sysGameWork.ambientSe) {
                if (fldLocation.map != 12 && sndCheckSe(0x20, 14) == 0)
                    sndPlaySe(0x20, 14);
                sysGameWork.ambientSe = sound;
            }
        } else if ((cmbFloorHit.w[0] & 0x7800) != 0x4000 && (cmbFloorHit.w[1] & 0x7800) != 0x4000 &&
                   (cmbFloorHit.w[2] & 0x7800) != 0x4000 && (cmbFloorHit.w[3] & 0x7800) != 0x4000 &&
                   sysGameWork.ambientSe != (u32)-1) {
            if (fldLocation.map != 12)
                sndFadeSe(0x20, 14, 0, 30);
            sysGameWork.ambientSe = -1;
        }
    }

    kind = tile & 0x7C00;
    if (kind == 0x3800) {
        s16 x, z;
        cmbStartFallEffect();
        while (cmbEffectKind != 0)
            fldWaitFrames(2);
        fldWaitFrames(30);
        x = cmbFloorHit.cellX[corner];
        z = cmbFloorHit.cellZ[corner];
        fldMapBits[(s16)(x / 8) + z * fldMapBitsStride] |= cmbMapBitMask[(s16)(x % 8)];
        cmbExitByWall[0] = 0;
        cmbRunExitEntry(&FLD_EXITS_FROM_LINK(fldMapEvents->cmbExit)[tile & 0x3FF], 2);
    } else if ((tile & 0x6FFF) == 5) {
        u16 x = cmbFloorHit.cellX[corner];
        u16 z = cmbFloorHit.cellZ[corner];
        if (!(cmbFloorHit.w[corner] & 0x1000) || fldCheckMapBit((s8)x, (s8)z) == 0) {
            s32 step;
            s32 heading;
            cmbMarkFloorTrap(x & 0xFFFE, z & 0xFFFE);
            cmbAdvanceFloorTrap(corner);
            fldInitPlayerValueB.camOffset[2] = 128 - (cmbFloorHit.cellZ[corner] << 8);
            fldInitPlayerValueB.camOffset[0] = (cmbFloorHit.cellX[corner] << 8) - 128;
            cmbPlayerBusy[0] = 1;
            while (fldPlayerTurnReq[0] != 0)
                cmbUpdatePlayerFrame();
            cmbTurnActive.active = 2;
            cmbPlayerBusy[0] = 1;
            step = (rand() & 1) ? -1 : 1;
            heading = fldLocation.dir + step * 8;
            cmbTurnActive.initialRotation = fldInitPlayerValueB.rotation;
            cmbTurnActive.status = &turnStatus;
            cmbTurnActive.frames = 60;
            cmbTurnActive.heading = heading * 512;
            cmbTurnActive.step = step;
            fldLocation.field_20 = -128;
            cmbStartSpinEffect();
            while (cmbTurnActive.active != 0)
                cmbUpdatePlayerFrame();
            cmbUpdatePlayerFrame();
            cmbTurnActive.active = 0;
            cmbPlayerBusy[0] = 0;
            exit.entry = 0;
            exit.entryFlag = 0xFFFF;
            exit.kind = 0;
            exit.map = fldLocation.map;
            if (fldLocation.map == 0x2A || fldLocation.map == 0x2C) {
                const cmbFloorDest_t *table = fldLocation.map == 0x2A ? cmbFallDestTable : cmbFloorEventTable;
                const cmbFloorDest_t *dest = table;
                while (dest->mapFloor != -1) {
                    if (dest->floor == fldLocation.floor && dest->x == fldLocation.x && dest->z == fldLocation.y) {
                        table = dest;
                        break;
                    }
                    dest++;
                }
                fldLocation.floor = table->destFloor;
                fldLocation.x = table->destX;
                fldLocation.y = table->destZ;
                exit.floor = (u8)table->destFloor;
                exit.x = (s8)table->destX;
                exit.z = (s8)table->destZ;
            } else {
                exit.floor = fldLocation.floor + 1;
                exit.x = fldLocation.x;
                exit.z = fldLocation.y;
            }
            exit.dir = cmbPlayerSprPos.fldPlayerDir;
            exit.mode = 0;
            cmbRunExit(&exit, 2);
        }
    } else if (!(tile & 0x6000)) {
        s32 index = tile & 0xFFF;
        if ((u32)(index - 1) < 4 || index == 6) {
            u16 x = cmbFloorHit.cellX[corner];
            u16 z = cmbFloorHit.cellZ[corner];
            if (sysGameWork.hitTileX != x >> 1 || sysGameWork.hitTileY != z >> 1 ||
                sysGameWork.slideDirTableCount != cmbFloorHit.w[corner]) {
                u16 attr = cmbFloorHit.w[corner];
                s32 trap = cmbFloorTrapKinds[(attr & 0xFFF) - 1];
                s16 evenX = x & 0xFFFE;
                s16 evenZ = z & 0xFFFE;
                if (!(attr & 0x1000) || fldCheckMapBit((s8)x, (s8)z) == 0) {
                    if (attr & 0x1000)
                        cmbAdvanceFloorTrap(corner);
                    cmbMarkFloorTrap(evenX, evenZ);
                    cmbStartTrapEffect(trap);
                    while (cmbEffectKind != 0)
                        fldWaitFrames(2);
                    if (trap == 5)
                        cmbInflictPoison();
                    else if ((u32)(trap - 1) < 2)
                        cmbDamageParty(trap - 1);
                    else
                        cmbDrainPartySp(trap - 3);
                }
                sysGameWork.slideDirTableCount = cmbFloorHit.w[corner];
                sysGameWork.hitTileX = cmbFloorHit.cellX[corner] >> 1;
                sysGameWork.hitTileY = cmbFloorHit.cellZ[corner] >> 1;
            }
        } else {
            sysGameWork.slideDirTableCount = cmbFloorHit.w[corner];
        }
    } else if (kind == 0x2000 && sysGameWork.slideDirTableCount != tile) {
        s32 index = tile & 0x3FF;
        u16 flag = FLD_SWITCHES_FROM_LINK(fldMapEvents->valueD)[index].flag;
        if (sysGameWork.flags[flag >> 5] & (1u << (flag & 31))) {
            u16 script;
            if (sysGameWork.setupFloorState != 0 && fldLoadMapValueE != 0) {
                sysGameWork.setupFloorState = 0;
                cmbPlayerBusy[0] = 1;
                while (fldPlayerTurnReq[0] != 0)
                    cmbUpdatePlayerFrame();
                cmbPlayerBusy[0] = 0;
                if (fldLocation.dir != 0) {
                    cmbPlayerBusy[0] = 1;
                    cmbTurnCamera(0, 30, &turnStatus);
                    while (cmbTurnActive.active != 0)
                        cmbUpdatePlayerFrame();
                    cmbUpdatePlayerFrame();
                    cmbTurnActive.active = 0;
                    cmbPlayerBusy[0] = 0;
                }
            }
            script = FLD_SWITCHES_FROM_LINK(fldMapEvents->valueD)[index].script;
            cmbLoadScript(fldGetMapHdr()->scriptBuf, script, 0, 0);
            sysGameWork.slideDirTableCount = tile;
        }
    }

    if (sysGameWork.slideDirTableCount == 0 ||
        (sysGameWork.slideDirTableCount != cmbFloorHit.w[0] && sysGameWork.slideDirTableCount != cmbFloorHit.w[1] &&
         sysGameWork.slideDirTableCount != cmbFloorHit.w[2] && sysGameWork.slideDirTableCount != cmbFloorHit.w[3])) {
        sysGameWork.slideDirTableCount = tile;
    }
}
#else
INCLUDE_ASM(cmbCheckFloorEvent);
#endif

INCLUDE_DATA(cmbItemTakenScript);
INCLUDE_DATA(cmbDirHitCorners);
INCLUDE_DATA(cmbHitShapeTable);
INCLUDE_DATA(cmbRandomItemTable);
INCLUDE_DATA(D_08C9B04E);
INCLUDE_DATA(cmbItemFullScripts_2);
INCLUDE_DATA(cmbItemFullScripts_1);
INCLUDE_DATA(cmbItemFullScripts_0);
INCLUDE_DATA(cmbGetItemScripts_2);
INCLUDE_DATA(cmbGetItemScripts_1);
INCLUDE_DATA(cmbGetItemScripts_0);
INCLUDE_DATA(cmbMoneyFullScript);
INCLUDE_DATA(cmbGetMoneyScript);
INCLUDE_DATA(cmbNothingScript);
INCLUDE_DATA(cmbChestTable);
INCLUDE_DATA(D_08C9C0BA);
INCLUDE_DATA(cmbFloorEventTable);
INCLUDE_DATA(cmbFallDestTable);
INCLUDE_DATA(cmbPlayerHitTable);
INCLUDE_DATA(cmbMapBitMask);
INCLUDE_DATA(cmbMapBitMaskRect);
INCLUDE_DATA(D_08C9D501);
INCLUDE_DATA(cmbMapBitMaskCell);
INCLUDE_DATA(cmbFloorTrapKinds);
INCLUDE_DATA(cmbSlideDirTable);
INCLUDE_DATA(cmbSlideStepTable);
INCLUDE_DATA(cmbGetItemScripts);
INCLUDE_DATA(cmbItemFullScripts);
INCLUDE_DATA(cmbDirOffsets);
INCLUDE_DATA(fldMapTextureBnpTable);
INCLUDE_DATA(cmbMapFileTable_45);
INCLUDE_DATA(cmbMapFileTable_44);
INCLUDE_DATA(cmbMapFileTable_43);
INCLUDE_DATA(cmbMapFileTable_42);
INCLUDE_DATA(cmbMapFileTable_41);
INCLUDE_DATA(cmbMapFileTable_40);
INCLUDE_DATA(cmbMapFileTable_39);
INCLUDE_DATA(cmbMapFileTable_38);
INCLUDE_DATA(cmbMapFileTable_37);
INCLUDE_DATA(cmbMapFileTable_36);
INCLUDE_DATA(cmbMapFileTable_35);
INCLUDE_DATA(cmbMapFileTable_34);
INCLUDE_DATA(cmbMapFileTable_33);
INCLUDE_DATA(cmbMapFileTable_32);
INCLUDE_DATA(cmbMapFileTable_31);
INCLUDE_DATA(cmbMapFileTable_30);
INCLUDE_DATA(cmbMapFileTable_29);
INCLUDE_DATA(cmbMapFileTable_28);
INCLUDE_DATA(cmbMapFileTable_27);
INCLUDE_DATA(cmbMapFileTable_26);
INCLUDE_DATA(cmbMapFileTable_25);
INCLUDE_DATA(cmbMapFileTable_24);
INCLUDE_DATA(cmbMapFileTable_23);
INCLUDE_DATA(cmbMapFileTable_22);
INCLUDE_DATA(cmbMapFileTable_21);
INCLUDE_DATA(cmbMapFileTable_20);
INCLUDE_DATA(cmbMapFileTable_19);
INCLUDE_DATA(cmbMapFileTable_18);
INCLUDE_DATA(cmbMapFileTable_17);
INCLUDE_DATA(cmbMapFileTable_16);
INCLUDE_DATA(cmbMapFileTable_15);
INCLUDE_DATA(cmbMapFileTable_14);
INCLUDE_DATA(cmbMapFileTable_13);
INCLUDE_DATA(cmbMapFileTable_12);
INCLUDE_DATA(cmbMapFileTable_11);
INCLUDE_DATA(cmbMapFileTable_10);
INCLUDE_DATA(cmbMapFileTable_9);
INCLUDE_DATA(cmbMapFileTable_8);
INCLUDE_DATA(cmbMapFileTable_7);
INCLUDE_DATA(cmbMapFileTable_6);
INCLUDE_DATA(cmbMapFileTable_5);
INCLUDE_DATA(cmbMapFileTable_4);
INCLUDE_DATA(cmbMapFileTable_3);
INCLUDE_DATA(cmbMapFileTable_2);
INCLUDE_DATA(cmbMapFileTable_1);
INCLUDE_DATA(cmbMapFileTable_0);
INCLUDE_DATA(lit_JtblCheckFrontEvent_08c00b60);

#ifdef NON_MATCHING
/* branch layout, tail merging, register allocation and chest jump table in a non-data unit (1396 words differ; size 1449 vs 1501) */
u32 cmbCheckFrontEvent(s32 checkOnly)
{
    fldPlayerMove_t move;
    MATRIX mat;
    u8 *corners;
    u8 *corner;
    const s8 *offset;
    s32 count, i;
    s32 unionFlags = 0;
    s32 best = 0;
    s32 bestArea = 0;
    s32 area;
    u16 tile;
    s32 type;
    s32 kind;
    s32 index;
    u32 flag;
    s32 script;
    cmbExit_t *exit;
    fldMapObj_t *obj;
    fldMapEventsHdr_t *event;
    fldSwitchEvent_t *switchEvent;

    fldInitPlayerValueB.dirRot.vx = 0;
    fldInitPlayerValueB.dirRot.vy = fldInitPlayerValueB.rot[1];
    fldInitPlayerValueB.dirRot.vz = 0;
    mat.t[2] = 0;
    mat.t[1] = 0;
    mat.t[0] = 0;
    fldRotateByPlayerDir(&mat);
    SetRotMatrix(&mat);
    SetTransMatrix(&mat);
    offset = cmbDirOffsets[cmbPlayerSprPos.fldPlayerDir];
    move.count = 0;
    move.pos = offset[0] * 96;
    move.z = offset[1] * 96;
    cmbCheckMapHit(&cmbFrontHit, &move, 1);

    corners = cmbDirHitCorners[cmbPlayerSprPos.fldPlayerDir];
    count = corners[3];
    if (count <= 0) {
        goto clearLastTile;
    }
    corner = corners;
    for (i = 0; i < count; i++, corner++) {
        unionFlags |= cmbFrontHit.w[*corner];
    }
    if (unionFlags == 0) {
        goto clearLastTile;
    }
    corner = corners;
    for (i = 0; i < count; i++, corner++) {
        s32 index = *corner;
        area = cmbFrontHit.h[index] * cmbFrontHit.areaA[index];
        if (area <= bestArea) {
            continue;
        }
        if (cmbFrontHit.w[index] != 0) {
            if ((cmbFrontHit.w[index] & 0x6000) != 0x6000) {
                bestArea = area;
                best = index;
            }
        }
    }
    tile = cmbFrontHit.w[best];
    cmbFrontTile[0] = tile;
    type = tile & 0x6000;
    if (tile == 0x8000 || type == 0x6000) {
        goto clearLastTile;
    }

    /* The prompt probe still starts status-4 quest events, but only once per tile. */
    if (checkOnly) {
        if (type == 0x2000) {
            kind = tile & 0x1C00;
            index = tile & 0x3FF;
            if (kind != 0xC00) {
                cmbLastProcTile = 0;
            }
            switch (kind) {
            case 0:
                if ((s16)tile < 0 && cmbFrontFlagSet(FLD_SWITCHES_FROM_LINK(fldMapEvents->valueD)[index].flag)) {
                    return tile;
                }
                break;
            case 0x400:
                if (FLD_EXITS_FROM_LINK(fldMapEvents->cmbExit)[index].kind == 3) {
                    return tile;
                }
                break;
            case 0xC00:
                if (fldLocation.sndEventSoundOn != 0) {
                    if (cmbGetEventStatus(index) == 4) {
                        if (cmbLastProcTile != tile) {
                            btlEcmWorkScrBuf_t *pack = fldGetQuestPack();
                            mapRequestReload();
                            script = (u16)FLD_EVENTS_FROM_LINK(fldMapEvents->hdr)[index].script;
                            cmbStartScriptProc(pack, script, 0);
                            cmbLastProcTile = tile;
                        }
                        return 0;
                    }
                    cmbLastProcTile = 0;
                }
                flag = (u16)FLD_EVENTS_FROM_LINK(fldMapEvents->hdr)[index].flag;
                if (!cmbFrontFlagSet(flag)) {
                    return tile;
                }
                break;
            case 0x1000:
                if (!(sysGameWork.chestOpened[index >> 3] & cmbFlagBitMask[index & 7])) {
                    return tile;
                }
                break;
            }
            return 0;
        }
        if (type == 0x4000) {
            cmbLastProcTile = 0;
            if ((tile & 0x1800) == 0x800) {
                return tile;
            }
            return 0;
        }
        goto clearLastTile;
    }

    if (type == 0x2000) {
        kind = tile & 0x1C00;
        index = tile & 0x3FF;
        switch (kind) {
        case 0:
            if ((s16)tile < 0) {
                switchEvent = &FLD_SWITCHES_FROM_LINK(fldMapEvents->valueD)[index];
                if (cmbFrontFlagSet(switchEvent->flag)) {
                    script = switchEvent->script;
                    goto loadScript;
                }
            }
            return 0;
        case 0x400: {
            s16 warpMap;
            exit = &FLD_EXITS_FROM_LINK(fldMapEvents->cmbExit)[index];
            if (exit->kind != 3) {
                return 0;
            }
            cmbFrontMarkExitRect(exit);
            fldGetMapWork();
            flag = exit->entryFlag;
            script = exit->entry & 0x0FFFFFFF;
            if (flag != 0xFFFF && !cmbFrontFlagSet(flag) && ((u32)exit->entry >> 30) == 0) {
                goto loadScript;
            }
            obj = cmbFrontCellObj(best);
            cmbFrontAnimateDoor(obj, (s16)exit->floor);
            warpMap = exit->map;
            cmbRunWarpSelect(warpMap, obj);
            return 0;
        }
        case 0xC00:
            if (fldLocation.sndEventSoundOn == 0) {
                event = &FLD_EVENTS_FROM_LINK(fldMapEvents->hdr)[index];
                if (!cmbFrontFlagSet((u16)event->flag)) {
                    script = (u16)event->script;
                    cmbFrontMarkCell(cmbFrontHit.cellX[best], cmbFrontHit.cellZ[best]);
                    cmbLoadScript(fldGetMapHdr()->scriptBuf, script, 0, 0);
                }
                return 0;
            }

            if (qstCheckNoPicture(FLD_EVENTS_FROM_LINK(fldMapEvents->hdr)[index].bank)) {
                u16 id = FLD_EVENTS_FROM_LINK(fldMapEvents->hdr)[index].id;
                s16 entries = 0;
                s16 total = 0;
                s16 roll, weight;
                s16 item = 1;
                s32 category;
                const cmbRandomItem_t *entry = cmbRandomItemTable;

                if (fldCheckItemTaken(fldLocation.floor, id)) {
                    goto itemTaken;
                }
                while (entry->item != -1) {
                    total += cmbRandomItemTable[entries].weight;
                    entries++;
                    entry++;
                }
                roll = rand() % total;
                if (entries > 0) {
                    weight = cmbRandomItemTable[0].weight;
                    if (roll < weight) {
                        item = cmbRandomItemTable[0].item;
                    } else {
                        s16 j;
                        for (j = 1; j != entries; j++) {
                            s32 nextWeight = cmbRandomItemTable[j].weight + weight;
                            if (roll < nextWeight) {
                                item = cmbRandomItemTable[j].item;
                                break;
                            }
                            weight = nextWeight;
                        }
                    }
                }
                cmbScriptRegs[0] = item & 0xFFF;
                cmbScriptRegs[1] = 1;
                category = item & 0xF000;
                if (category != 0x1000 && sysCheckItemCountAdd(item, 1) == -1) {
                    cmbSetScript(cmbItemFullScripts[category >> 12], 0, 3);
                    cmbWaitScript();
                    return 0;
                }
                cmbSetScript(cmbGetItemScripts[category >> 12], 0, 3);
                cmbWaitScript();
                sysAddItemCount(item, 1);
                fldSetItemTaken(fldLocation.floor, id);
            } else if (cmbGetEventStatus(index) != 4) {
                btlEcmWorkScrBuf_t *pack = fldGetQuestPack();
                mapRequestReload();
                script = (u16)FLD_EVENTS_FROM_LINK(fldMapEvents->hdr)[index].script;
                cmbStartScriptProc(pack, script, 0);
            }
            return 0;
        case 0x1000: {
            cmbChest_t *chest;
            s32 byte = index >> 3;
            s32 bit = index & 7;
            u16 flags;
            u8 amount;
            void *fullScript;
            u32 fullMask;
            fldMapHdr_t *hdr;

            if (sysGameWork.chestOpened[byte] & cmbFlagBitMask[bit]) {
                goto itemTaken;
            }
            cmbFrontMarkCell(cmbFrontHit.cellX[best], cmbFrontHit.cellZ[best]);
            obj = cmbFrontCellObj(best);
            sndPlaySe(0, 0x107);
            hdr = fldGetMapHdr();
            fldSetObjFrame(hdr->objData, obj, obj->index + 1);
            chest = &cmbChestTable[index];
            switch (chest->kind) {
            case 0:
                cmbSetScript(cmbNothingScript, 0, 0);
                break;
            case 1:
                flags = chest->flags;
                amount = chest->count;
                cmbScriptRegs[0] = flags & 0xFFF;
                cmbScriptRegs[1] = amount;
                if ((flags & 0xF000) != 0x1000 && sysCheckItemCountAdd(flags, amount) == -1) {
                    fullScript = cmbItemFullScripts[(u16)chest->flags >> 12];
                    fullMask = 3;
                    goto chestFull;
                }
                cmbSetScript(cmbGetItemScripts[(u16)chest->flags >> 12], 0, 3);
                cmbWaitScript();
                sysAddItemCount(chest->flags, chest->count);
                break;
            case 2:
                flags = chest->flags;
                cmbScriptRegs[0] = flags;
                if (sysGameWork.money + flags > 999999999) {
                    fullScript = cmbMoneyFullScript;
                    fullMask = 1;
                    goto chestFull;
                }
                cmbSetScript(cmbGetMoneyScript, 0, 1);
                cmbWaitScript();
                sysAddMoney((u16)chest->flags);
                break;
            case 3:
                cmbStartTrapEffect(1);
                while (cmbEffectKind != 0) {
                    fldWaitFrames(2);
                }
                cmbDamageParty(0);
                break;
            case 4:
                cmbStartTrapEffect(3);
                while (cmbEffectKind != 0) {
                    fldWaitFrames(2);
                }
                cmbDrainPartySp(0);
                break;
            case 5:
                cmbStartTrapEffect(5);
                while (cmbEffectKind != 0) {
                    fldWaitFrames(2);
                }
                cmbInflictPoison();
                break;
            case 6:
                cmbBattleReq[0] = 1;
                fldLocation.sysBattleArea = chest->flags;
                break;
            default:
                return 0;
            }
            sysGameWork.chestOpened[byte] |= cmbFlagBitMask[bit];
            return 0;

        chestFull:
            cmbSetScript(fullScript, 0, fullMask);
            cmbWaitScript();
            hdr = fldGetMapHdr();
            fldSetObjFrame(hdr->objData, obj, obj->index - 1);
            return 0;
        }
        }
        return 0;
    }

    if (type == 0x4000) {
        s32 exitType = tile & 0x1800;
        s32 entry;
        s16 x, z;

        /* A quest map can restrict doors by the room the player is leaving. */
        if (fldLocation.sndEventSoundOn != 0) {
            u16 room = fldGetCellRoom(fldLocation.floor, fldLocation.x, fldLocation.y) - 1;
            if (room != 0xFFFF) {
                room += mapGetBgGridSizeGet(fldLocation.map, fldLocation.floor);
                if (mapGetRoomInfo(room)[10] == 0) {
                    fldGetQuestDataWork_t *quest = fldGetQuestData();
                    fldQuestObjRec_t *roomObj;
                    s32 objects;
                    s32 mode;
                    if ((s16)quest->value >= 0 && room == quest->value) {
                        goto runDoor;
                    }
                    roomObj = quest->objects;
                    objects = quest->objectCount;
                    for (i = 0; i < objects; i++, roomObj++) {
                        if (room == roomObj->valueE && (s16)room >= 0) {
                            goto runDoor;
                        }
                    }
                    mode = quest->mode;
                    if (mode != 2 && mode != 3 && mode != 1) {
                        goto blockedDoor;
                    }
                    if ((s16)quest->valueE < 0 || room != quest->valueE) {
                    blockedDoor:
                        cmbSaveMesArg();
                        cmbLoadScript(fldGetMapHdr()->scriptBuf, 14, 0, 0);
                        return 0;
                    }
                }
            }
        }

    runDoor:
        if (exitType != 0x800) {
            return 0;
        }
        exit = &FLD_EXITS_FROM_LINK(fldMapEvents->cmbExit)[tile & 0x1FF];
        obj = cmbFrontCellObj(best);
        entry = exit->entry;
        flag = exit->entryFlag;
        script = entry & 0x0FFFFFFF;
        if (flag != 0xFFFF && !cmbFrontFlagSet(flag)) {
            switch ((u32)entry >> 30) {
            case 2:
                cmbFrontAnimateDoor(obj, (tile >> 9) & 3);
                cmbRunExit(exit, 1);
                if (cmbExitPending == -1) {
                    fldLocation.id = script;
                    return 0;
                }
                /* fall through */
            case 0:
                cmbLoadScript(fldGetMapHdr()->scriptBuf, script, 0, 0);
                return 0;
            case 1:
                bcopy(exit, &cmbSavedExit, sizeof(cmbSavedExit));
                bcopy(obj, &cmbSavedObj, sizeof(cmbSavedObj));
                cmbLoadScript(fldGetMapHdr()->scriptBuf, script, 0, 2);
                return 0;
            }
        } else {
            cmbFrontAnimateDoor(obj, (tile >> 9) & 3);
            if (exit->entry & 0x20000000) {
                switch (fldLocation.map) {
                case 23:
                case 27:
                case 28:
                    fldLocation.field_10c0 = exit->map;
                    fldLocation.field_10b4 = 13;
                    fldLocation.field_10bc = 1;
                    fldLocation.field_10b8 = 0;
                    break;
                case 24:
                    fldLocation.field_10c0 = exit->map;
                    fldLocation.field_10b4 = 3;
                    fldLocation.field_10bc = 1;
                    fldLocation.field_10b8 = 0;
                    break;
                }
                if (exit->exitRectZ != 0 && exit->rect3 != 0) {
                    cmbFrontMarkExitRect(exit);
                }
                fldLocation.sysModeRequest = 11;
                fldLocation.sysModeTransId = -1;
                cmbExitPending = -1;
                cmbExitPendingFlag[0] = 0;
                return 0;
            }
        }
        z = cmbFrontHit.cellZ[best];
        x = cmbFrontHit.cellX[best];
        if (mapGetTileAttr(x, z) == 0x30) {
            cmbFrontMarkCell(x, z);
        }
        cmbRunExit(exit, 1);
    }
    return 0;

clearLastTile:
    cmbLastProcTile = 0;
    return 0;

loadScript:
    cmbLoadScript(fldGetMapHdr()->scriptBuf, script, 0, 0);
    return 0;

itemTaken:
    cmbSetScript(cmbItemTakenScript, 0, 0);
    return 0;
}
#else
INCLUDE_ASM(cmbCheckFrontEvent);
#endif

s32 cmbGetMapFileFlag(void)
{
    return cmbMapFileFlag;
}

INCLUDE_DATA(cmbMapFileTable);

void cmbLoadMapFiles(void)
{
    cmbMapFile_t *file;

    if (fldLocation.map == 20 || fldLocation.map == 31) {
        cmbMapAltFiles = 1;
    } else {
        cmbMapAltFiles = 0;
    }
    sysFlushStart();
    sndLoadFieldBank(fldLocation.map);
    file = &cmbMapFileTable[fldLocation.map];
    cmbMapFileFlag = file->flag;
    if (cmbMapFileFlag == 0) {
        fileBnpStartLoad(file->pack, file->entries, cmbLoadMapDataCb);
    } else {
        fileBnpStartLoad(file->pack, file->entries, cmbLoadMapEntry);
    }
}

void cmbLoadMapFilesNop(void)
{
}

s32 cmbLoadMapFilesRet0(void)
{
    return 0;
}

INCLUDE_ASM(cmbLoadFloorFiles);

s32 cmbLoadMapDataCb(fileBnpLoad_t *req, fileBnpMsg_t *msg)
{
    static void *const sectionTable[9] = {
        &&section0, &&section1, &&section2, &&release, &&section4,
        &&section5, &&section6, &&section4, &&section5,
    };
    s32 index = req->index - 1;
    s16 id;
    u8 slot;
    void *dst;
    void *entry;

    switch (msg->kind) {
    case 2:
        fileBnpFreeEntry(index);
        return 0;
    case 3:
        fileBnpFreeEntry(index);
        return 0;
    case 1:
        break;
    default:
        fileBnpFreeEntry(index);
        return 0;
    }
    id = msg->id;
    slot = id;
    if (cmbMapAltFiles == 1) {
        if ((u32)(slot - 3) < 3) {
            fileBnpFreeEntry(index);
            return 1;
        }
    } else if ((u32)(slot - 6) < 3) {
        fileBnpFreeEntry(index);
        return 1;
    }
    fldLocation.field_28[slot] = (id >> 8) & 0xFF;
    if (slot >= 9) {
        fileBnpFreeEntry(index);
        return 0;
    }
    goto *sectionTable[slot];

section4:
    dst = fldGetMapHdr()->data107A78;
copy:
    if (dst != NULL) {
        entry = fileBnpGetEntry(index);
        memcpy(dst, entry, fileBnpGetEntrySize(index));
    }
release:
    fileBnpFreeEntry(index);
    return 0;

section5:
    dst = fldGetMapHdr()->data108A78;
    goto copy;
section2:
    dst = fldGetMapHdr()->texPageOffsets;
    goto copy;
section1:
    dst = fldGetMapHdr()->objData;
    goto copy;
section0:
    dst = fldGetMapHdr();
    goto copy;
section6:
    dst = fldGetMapHdr()->dataE3658;
    goto copy;
}

INCLUDE_DATA(cmbEffectTex);
INCLUDE_DATA(cmbMapFileFlag);
INCLUDE_DATA(cmbMapAltFiles);

s32 cmbGetEffectTex(void)
{
    return cmbEffectTex;
}

void cmbClearEffectTex(void)
{
    cmbEffectTex = 0;
}

void cmbFreeEffectTex(void)
{
    if (cmbEffectTex) {
        drawFreePicture(cmbEffectTex);
        cmbEffectTex = 0;
    }
}

s32 cmbLoadMapTexCb(fileBnpLoad_t *req, fileBnpMsg_t *msg)
{
    static void *const sectionTable[10] = {
        &&texture, &&texture, &&texture, &&texture, &&section4,
        &&section5, &&extraTexture, &&section4, &&section5, &&effectTexture,
    };
    s32 raw = req->index;
    s32 index = raw - 1;
    s32 slot;
    void *dst;
    void *entry;

    if (cmbMapAltFiles != 0)
        goto alternate;
    if (__builtin_expect((u32)(raw - 7) < 3, 0))
        goto skip;

dispatch:
    if ((u32)index < 10)
        goto *sectionTable[index];
release:
    fileBnpFreeEntry(index);
    return 0;

alternate:
    if (__builtin_expect((u32)index >= 6, 0))
        goto dispatch;
skip:
    fileBnpFreeEntry(index);
    return 1;

section4:
    dst = fldGetMapHdr()->data107A78;
copy:
    if (dst != NULL) {
        entry = fileBnpGetEntry(index);
        memcpy(dst, entry, fileBnpGetEntrySize(index));
    }
    goto release;

section5:
    dst = fldGetMapHdr()->data108A78;
    goto copy;

effectTexture:
    slot = drawFindFreePictureSlot();
    entry = fileBnpGetEntry(9);
    drawLoadPicture(slot, entry, fileBnpGetEntrySize(9));
    cmbEffectTex = slot;
    goto release;

texture:
    slot = drawFindFreePictureSlot();
    entry = fileBnpGetEntry(index);
    drawLoadPicture(slot, entry, fileBnpGetEntrySize(index));
    fldSetTexture(index + 5, slot);
    goto release;

extraTexture:
    slot = drawFindFreePictureSlot();
    entry = fileBnpGetEntry(6);
    drawLoadPicture(slot, entry, fileBnpGetEntrySize(6));
    fldSetTexture(5, slot);
    goto release;
}

s32 cmbLoadMapTexCbRet0(void)
{
    return 0;
}

s32 cmbLoadMapEntry(fileBnpLoad_t *req, fileBnpMsg_t *msg)
{
    s32 index = req->index - 1;
    s32 id;
    void *dst = NULL;

    switch (msg->kind) {
    case 2:
        fileBnpFreeEntry(index);
        return 0;
    case 3:
        fileBnpFreeEntry(index);
        return 0;
    case 1:
    {
        id = (u8)msg->id;
        fldLocation.field_28[id] = (msg->id >> 8) & 0xFF;
        switch (id) {
        case 0:
            dst = fldGetMapHdr();
            break;
        case 1:
            dst = fldGetMapHdr()->objData;
            fldClearTexPages();
            break;
        case 2:
            fldFloorData = fileBnpGetEntry(index);
            return 0;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
            fldSetTexPage(fileBnpGetEntry(index), id - 3, 0, 256);
            fldLocation.field_28[2] = id - 2;
            return 0;
        }
        if (dst != NULL) {
            void *entry = fileBnpGetEntry(index);
            memcpy(dst, entry, fileBnpGetEntrySize(index));
        }
    }
    }
    fileBnpFreeEntry(index);
    return 0;
}

INCLUDE_ASM(cmbLoadFloorDataCb);
INCLUDE_ASM(sndStopEventSounds);
INCLUDE_ASM(cmbTurnCurrentChara);
INCLUDE_ASM(cmbGetPlayerScreenPos);
INCLUDE_ASM(cmbGetPlayerCell);
INCLUDE_ASM(cmbGetPlayerPos);

void cmbDrawSprites(s32 arg)
{
    sprPoolUpdateObjs();
    cmbDrawSprObjs();
    fldPrimPtr = btlClearEncounterProc(fldPrimPtr, arg);
}

void cmbCreateAilmentSpr(void)
{
    cmbPlayerSpr_t *player = &cmbPlayerSprPos;
    cmbSprAnim_t *anim = &cmbAilmentSprAnim;
    sprPool_t *pool;
    sprObj_t *sprites, *ailment, *colored;
    s32 index;
    s16 markIndex, scale, ailmentIndex;
    s32 flags, markFlags;

    index = cmbCreateSprObj(&cmbPlayerSprPos.spritePosWord, &cmbPlayerSprPos.spriteAttrWord,
                            player->animTable, player->animData);
    pool = fldCharaSprPool;
    sprites = pool->obj;
    anim->sprIndex = index;
    scale = sprites[player->sprIndex].scale;
    sprites[index].scale = scale;

    ailment = sprites + anim->sprIndex;
    markIndex = player->sprIndex;
    anim->base = scale;
    pool->obj[anim->sprIndex].x = player->screenX;
    pool->obj[anim->sprIndex].y = player->screenY;
    sprites[anim->sprIndex].scale = sprites[player->sprIndex].scale;
    markFlags = sprites[markIndex].flags;
    flags = ailment->flags;
    colored = sprites + anim->sprIndex;
    pool->obj[anim->sprIndex].sprFlag = 1;
    flags |= markFlags & 8;
    fldCharaSprPool->obj[anim->sprIndex].tintR = 0;
    ailment->flags = flags;
    fldCharaSprPool->obj[anim->sprIndex].tintG = 0;
    flags = colored->flags;
    flags |= 0x80;
    flags &= ~0x300;
    fldCharaSprPool->obj[anim->sprIndex].tintB = 0;
    colored->flags = flags;

    ailmentIndex = anim->sprIndex;
    sprObjSetAnim(ailmentIndex, player->animId, player->depth - 1);
    fldCharaSprPool->obj[ailmentIndex].animEnabled = 1;
}

INCLUDE_ASM(cmbUpdateBankLoad);
INCLUDE_ASM(cmbCellToPos);
INCLUDE_ASM(cmbGetCharaPos);

s32 cmbGetEventStatus(s32 index)
{
    return cmbEventStatus[index];
}

INCLUDE_ASM(cmbSetCharaEventScript);

INCLUDE_DATA(cmbBankTex);
INCLUDE_DATA(cmbEventStatus);

s32 cmbLoadBankCb(fileBnpLoad_t *req, fileBnpMsg_t *msg)
{
    s32 index = req->index - 1;
    u8 *dst;
    void *entry;
    s32 slot;
    s32 page;
    s32 tex;
    fldMapWork_t *work;
    s32 offset;

    switch (index) {
    case 1:
        entry = fileBnpGetEntry(1);
        tex = cmbBankTex;
        drawSetPictureClut(tex, sysConvertRgb555To8888(entry, 16, 16), 16, 16);
        break;
    case 2:
        work = fldGetMapWork();
        offset = fldLocation.cmbBankLoadIndex[0] * sizeof(work->bankEx[0]);
        dst = (u8 *)work + offset + __builtin_offsetof(fldMapWork_t, bankEx);
        entry = fileBnpGetEntry(2);
        memcpy(dst, entry, fileBnpGetEntrySize(2));
        break;
    case 0:
        page = (fldLocation.cmbBankLoadIndex[2] >> 8) * 16 + (fldLocation.cmbBankLoadIndex[1] >> 6);
        slot = drawFindFreePictureSlot();
        entry = fileBnpGetEntry(0);
        drawLoadPicture(slot, entry, fileBnpGetEntrySize(0));
        fldSetTexture(page, slot);
        cmbBankTex = slot;
        break;
    case 3:
        work = fldGetMapWork();
        offset = fldLocation.cmbBankLoadIndex[0] * sizeof(work->banks[0]);
        dst = (u8 *)work + offset + __builtin_offsetof(fldMapWork_t, banks);
        entry = fileBnpGetEntry(3);
        memcpy(dst, entry, fileBnpGetEntrySize(3));
        break;
    }
    fileBnpFreeEntry(index);
    return 0;
}

INCLUDE_DATA(lit_JtblLoadBankExCb_08c00c48);

INCLUDE_ASM(cmbLoadBankExCb);
INCLUDE_ASM(cmbStartSpinEffect);
INCLUDE_ASM(cmbStartAilmentSpr);

void cmbFreeAilmentSpr(void)
{
    if (cmbAilmentSprAnim.active) {
        cmbAilmentSprAnim.active = 0;
        sprObjFree(cmbAilmentSprAnim.sprIndex);
    }
}

INCLUDE_ASM(cmbCreateMapEffect);
INCLUDE_DATA(lit_F64_08c12bc4);
INCLUDE_DATA(lit_F128_08c12bc8);

INCLUDE_ASM(cmbDrawCharas);
INCLUDE_DATA(cmbEffectParts);
INCLUDE_DATA(cmbEffectObj);
INCLUDE_DATA(lit_InitStartFallEffect_08c12bcc);

INCLUDE_ASM(cmbStartFallEffect);
INCLUDE_DATA(lit_InitStartTrapEffect_08c12bd0);
INCLUDE_DATA(lit_InitStartTrapEffect_08c12bd4);

INCLUDE_ASM(cmbStartTrapEffect);

void cmbCreatePoisonSpr(void)
{
    cmbPlayerSpr_t *player = &cmbPlayerSprPos;
    cmbSprAnim_t *anim = &cmbPoisonSprAnim;
    sprPool_t *pool;
    sprObj_t *sprites, *poison, *colored;
    s32 index;
    s16 markIndex, scale, poisonIndex;
    s32 flags, markFlags;

    index = cmbCreateSprObj(&cmbPlayerSprPos.spritePosWord, &cmbPlayerSprPos.spriteAttrWord,
                            player->animTable, player->animData);
    pool = fldCharaSprPool;
    sprites = pool->obj;
    anim->sprIndex = index;
    scale = sprites[player->sprIndex].scale;
    sprites[index].scale = scale;

    poison = sprites + anim->sprIndex;
    markIndex = player->sprIndex;
    anim->base = scale;
    pool->obj[anim->sprIndex].x = player->screenX;
    pool->obj[anim->sprIndex].y = player->screenY;
    sprites[anim->sprIndex].scale = sprites[player->sprIndex].scale;
    markFlags = sprites[markIndex].flags;
    flags = poison->flags;
    colored = sprites + anim->sprIndex;
    pool->obj[anim->sprIndex].sprFlag = 1;
    flags |= markFlags & 8;
    fldCharaSprPool->obj[anim->sprIndex].tintR = 128;
    poison->flags = flags;
    fldCharaSprPool->obj[anim->sprIndex].tintG = 0;
    flags = colored->flags;
    flags |= 0x80;
    flags &= ~0x300;
    fldCharaSprPool->obj[anim->sprIndex].tintB = 128;
    colored->flags = flags;

    poisonIndex = anim->sprIndex;
    sprObjSetAnim(poisonIndex, player->animId, player->depth - 1);
    fldCharaSprPool->obj[poisonIndex].animEnabled = 1;
}

void cmbStartPoisonSpr(void)
{
    cmbSprAnim_t *anim;

    cmbCreatePoisonSpr();
    anim = &cmbPoisonSprAnim;
    anim->offset = 0;
    anim->state = 1;
    anim->active = 1;
}

#ifdef NON_MATCHING
/* 105 of 124 words differ: pos/attr are halves of cmbPlayerSpr_t at 0x18/0x1c passed as s32* /u32* (callee reads word via lwl/lwr); regalloc and schedule differ; not tuned */
void cmbSetPlayerAnim(s32 index)
{
    u8 *def = &cmbPlayerAnimDefs[4 * index];
    s32 v = def[2] << 6;
    s32 slot;

    cmbPlayerSprPos.animId = def[0];
    cmbPlayerSprPos.animFlag = 0;
    cmbPlayerSprPos.cmbPlayerSprPosArg = v % 704 + 320;
    cmbPlayerSprPos.cmbPlayerSprAttr = 16712000;
    sprObjFree(cmbPlayerSprPos.sprIndex);
    slot = cmbCreateSprObj(&cmbPlayerSprPos.spritePosWord, &cmbPlayerSprPos.spriteAttrWord, cmbPlayerSprPos.animTable, cmbPlayerSprPos.animData);
    cmbPlayerSprPos.sprIndex = slot;
    fldCharaSprPool->obj[slot].x = cmbPlayerSprPos.screenX;
    fldCharaSprPool->obj[cmbPlayerSprPos.sprIndex].y = cmbPlayerSprPos.screenY;
    fldCharaSprPool->obj[cmbPlayerSprPos.sprIndex].scale = 4096;
    fldCharaSprPool->obj[slot].flags |= def[1] << 3;
    sprObjSetAnim(cmbPlayerSprPos.sprIndex, cmbPlayerSprPos.animId, cmbPlayerSprPos.depth);
    fldCharaSprPool->obj[cmbPlayerSprPos.sprIndex].pad_18[0] = 1;
    if (cmbPoisonSprAnim.active) {
        sprObjFree(cmbPoisonSprAnim.sprIndex);
        cmbCreatePoisonSpr();
    }
    if (cmbAilmentSprAnim.active) {
        sprObjFree(cmbAilmentSprAnim.sprIndex);
        cmbCreateAilmentSpr();
    }
}
#else
INCLUDE_ASM(cmbSetPlayerAnim);
#endif

INCLUDE_DATA(cmbViewDir);
INCLUDE_DATA(cmbViewDirPrev);
INCLUDE_DATA(cmbPlayerCharaIndex);
INCLUDE_DATA(cmbMapCharaSlots);
INCLUDE_DATA(cmbBanks);

INCLUDE_ASM(cmbClearCharas);
INCLUDE_ASM(cmbInitPlayerSpr);

void cmbFreeMapCharas(void)
{
    cmbMapCharaSlot_t *slot;
    cmbChara_t *chara;
    u16 rec;

    for (slot = cmbMapCharaSlots; slot != &cmbMapCharaSlots[64]; slot++) {
        rec = slot->rec;
        if (rec != 0x3FFF) {
            if (rec & 0x8000) {
                slot->rec = rec & 0x7FFF;
            } else {
                chara = &cmbCharas[rec];
                if (chara->sprite != -1) {
                    sprObjFree(chara->sprite);
                    chara->sprite = -1;
                    fldObjShadowReset(chara->shadow);
                }
                slot->rec = 0x3FFF;
                slot->id = -1;
                slot->bank = -1;
                slot->anim = -1;
            }
        }
    }
}

void cmbResetPlayerSpr(void)
{
    struct {
        s16 screen[2];
        SVECTOR offset;
    } projected;
    cmbPlayerSpr_t *player = &cmbPlayerSprPos;
    u32 flags;
    s16 screenX;
    u16 screenY;
    s32 depth;

    if (fldLoadMapValueE == 0) {
        cmbSetPlayerAnim(cmbPlayerAnimTable[player->cmbPlayerSprDir]);
        flags = player->cmbPlayerSprFlags;
        player->cmbPlayerSprFlags &= 0x7FFFFCFFU;
        player->field_48 = flags;
        gte_ldv0(&player->worldPos);
        gteRtpsGum();
        gte_stsxy(projected.screen);
        cmbSetOffsetPosition(&projected.offset, player->y, cmbPlayerSprPos.x, player->z);
        gte_ldv0(&projected.offset);
        gteRtpsGum();
        gte_stsz(&cmbPlayerSprPos.cmbPlayerSprScreen);
        gte_stszotz(&cmbPlayerSprPos.otz);

        screenX = projected.screen[0];
        screenY = projected.screen[1];
        player->screenX = screenX;
        fldCharaSprPool->obj[player->sprIndex].x = screenX;
        player->screenY = screenY;
        fldCharaSprPool->obj[player->sprIndex].y = (u16)projected.screen[1];
        depth = player->otz + player->otzBias;
        player->depth = depth;
        if (player->field_4e != -1) {
            fldObjShadowSetPos(player->field_4e, &player->worldPos);
            fldObjShadowSetParam(player->field_4e, &cmbPlayerSprPos.depth, 0);
        }

        if (cmbPoisonSprAnim.active) {
            fldCharaSprPool->obj[cmbPoisonSprAnim.sprIndex].x = player->screenX;
            fldCharaSprPool->obj[cmbPoisonSprAnim.sprIndex].y = player->screenY;
        }
        if (cmbAilmentSprAnim.active) {
            fldCharaSprPool->obj[cmbAilmentSprAnim.sprIndex].x = player->screenX;
            fldCharaSprPool->obj[cmbAilmentSprAnim.sprIndex].y = player->screenY;
        }
    }
}

void cmbDrawPlayerMark(void)
{
    SVECTOR a;
    SVECTOR b;
    s32 otz;
    f32 y;
    f32 x;
    s32 layer;
    s32 bias;
    u32 alpha;

    if (cmbPlayerMarkOn) {
        a.vx = cmbPlayerSprPos.x;
        a.vy = cmbPlayerSprPos.y - 528;
        a.vz = cmbPlayerSprPos.z;
        gte_ldv0(&a);
        gteRtpsGum();
        b.vx = a.vx;
        b.vy = a.vy - 256;
        b.vz = a.vz;
        gte_ldv0(&b);
        gteRtpsGum();
        gte_stszotz(&otz);
        x = cmbPlayerSprPos.screenX - 12;
        bias = cmbPlayerSprPos.otzBias;
        y = cmbPlayerSprPos.screenY - 80;
        bias += otz;
        otz = bias;
        layer = otz / 4;
        alpha = 255 - 4 * (sysTaskFrameCount & 0x3F);
        drawCmdCreateSprite(195, layer + 255, -1, 0.0f, 0.0f, 24.0f, 24.0f, x, y);
        drawCmdCreateSprite(196, layer + 254, (alpha << 24) | 0xFFFFFF, 0.0f, 0.0f, 24.0f, 24.0f, x, y);
    }
    cmbPlayerMarkOn = 0;
}

#ifdef NON_MATCHING
/* 463 of 486 words differ: retest */
void cmbUpdatePlayerSpr(s32 arg)
{
    cmbPlayerSpr_t *spr = &cmbPlayerSprPos;
    sprObj_t *obj;
    SVECTOR screen;
    SVECTOR above;
    s32 state;
    s32 flags;
    s32 dir;
    u8 c;
    u32 t;

    if (spr->field_54 != 0 && fldLocation.sndEventSoundOn == 0) {
        return;
    }
    if (cmbMoveActive[0] == 0 && (spr->cmbPlayerSprFlags & 0x8000) == 0) {
        spr->x = fldInitPlayerValueB.camOffset[0];
        spr->y = fldInitPlayerValueB.camOffset[1];
        spr->z = fldInitPlayerValueB.camOffset[2];
    }
    gte_ldv0((SVECTOR *)spr);
    gteRtpsGum();
    gte_stsxy(&screen.vx);
    above.vx = spr->x;
    above.vy = spr->y - 256;
    above.vz = spr->z;
    gte_ldv0(&above);
    gteRtpsGum();
    gte_stsz(&spr->cmbPlayerSprScreen);
    fldCharaSprPool->obj[spr->sprIndex].scale = 0x1000;
    gte_stszotz(&spr->otz);
    spr->screenX = screen.vx;
    fldCharaSprPool->obj[spr->sprIndex].x = screen.vx;
    spr->screenY = screen.vy;
    fldCharaSprPool->obj[spr->sprIndex].y = screen.vy;
    spr->depth = spr->otz + spr->otzBias;
    fldCharaSprPool->obj[spr->sprIndex].prio = spr->depth;
    if (spr->field_4e != -1) {
        fldObjShadowSetPos(spr->field_4e, (SVECTOR *)spr);
        fldObjShadowSetParam(spr->field_4e, &spr->depth, arg);
    }

    state = 0;
    if (cmbPlayerBusy[0] == 0 && fldLoadMapValueE == 0) {
        if (spr->cmbPlayerIdleCount < 119) {
            spr->cmbPlayerIdleCount++;
        } else if (spr->cmbPlayerIdleCount == 119) {
            state = 3;
            spr->cmbPlayerIdleCount = 120;
        } else {
            state = 3;
            spr->cmbPlayerIdleCount = 121;
            if (fldCharaSprPool->obj[spr->sprIndex].sprObjCreateState == 3) {
                state = 0;
                spr->cmbPlayerIdleCount = 0;
            }
        }
    }

    flags = spr->cmbPlayerSprFlags;
    if (flags >= 0) {
        dir = (spr->fldPlayerDir - (((fldInitPlayerValueB.rot[1] + 256) >> 9) & 7)) & 7;
        if ((flags & 0x4100) != (spr->field_48 & 0x4100) || spr->cmbPlayerSprDir != dir
            || spr->cmbPlayerIdleCount == 120 || spr->cmbPlayerIdleCount == 0) {
            spr->field_40 = spr->fldPlayerDir;
            if (spr->cmbPlayerSprDir != dir && state == 3) {
                spr->cmbPlayerIdleCount = 0;
                state = 0;
            }
            spr->cmbPlayerSprDir = dir;
            if (fldLoadMapValueE != 0) {
                cmbSetPlayerAnim(cmbPlayerAnimTable[dir + 40]);
            } else if ((spr->cmbPlayerSprFlags & 0x4000) != 0) {
                cmbSetPlayerAnim(cmbPlayerAnimTable[dir + 32]);
            } else {
                cmbSetPlayerAnim(cmbPlayerAnimTable[state * 8 + dir]);
            }
        }
    } else {
        spr->cmbPlayerSprFlags = flags & 0x7FFFFFFF;
        spr->cmbPlayerIdleCount = 0;
        if ((flags & 0x4307) != (spr->field_48 & 0x4307)) {
            if (fldLoadMapValueE != 0) {
                cmbSetPlayerAnim(cmbPlayerAnimTable[spr->cmbPlayerSprDir + 40]);
            } else if ((flags & 0x4000) != 0) {
                cmbSetPlayerAnim(cmbPlayerAnimTable[spr->cmbPlayerSprDir + 32]);
            } else {
                cmbSetPlayerAnim(cmbPlayerAnimTable[spr->runState * 8 + 8 + spr->cmbPlayerSprDir]);
            }
        }
    }

    spr->field_48 = spr->cmbPlayerSprFlags;
    flags = spr->cmbPlayerSprFlags;
    obj = &fldCharaSprPool->obj[spr->sprIndex];
    if ((flags & 0x100) != 0 && (flags & 0x200) == 0) {
        obj->counter = obj->counter - 1 > 0 ? obj->counter - 1 : 0;
    }
    if ((spr->cmbPlayerSprFlags & 0x1000) != 0) {
        fldCharaSprPool->obj[spr->sprIndex].flags &= ~2;
    }
    if ((spr->cmbPlayerSprFlags & 0x2000) != 0 && spr->field_4e != -1) {
        fldObjShadowReset(spr->field_4e);
        spr->field_4e = -1;
    }
    if ((spr->cmbPlayerSprFlags & 0x400) != 0) {
        obj = &fldCharaSprPool->obj[spr->sprIndex];
        obj->flags = (obj->flags | 0x80) & ~0x300;
        obj->sprFlag = 1;
    }
    if ((spr->cmbPlayerSprFlags & 0x800) != 0) {
        c = spr->field_28 != 0 ? spr->field_28 - 8 : 0;
        spr->field_28 = c;
        fldCharaSprPool->obj[spr->sprIndex].tintR = c;
        c = spr->field_29 != 0 ? spr->field_29 - 8 : 0;
        spr->field_29 = c;
        fldCharaSprPool->obj[spr->sprIndex].tintG = c;
        c = spr->field_2a != 0 ? spr->field_2a - 8 : 0;
        spr->field_2a = c;
        fldCharaSprPool->obj[spr->sprIndex].tintB = c;
    }
    if (fldLocation.field_20 != 0) {
        t = (u32)spr->field_28 * fldLoadMapFlagD >> 12;
        fldCharaSprPool->obj[spr->sprIndex].tintR = t < spr->field_28 ? t : spr->field_28;
        t = (u32)spr->field_29 * fldLoadMapFlagD >> 12;
        fldCharaSprPool->obj[spr->sprIndex].tintG = t < spr->field_29 ? t : spr->field_29;
        t = (u32)spr->field_2a * fldLoadMapFlagD >> 12;
        fldCharaSprPool->obj[spr->sprIndex].tintB = t < spr->field_2a ? t : spr->field_2a;
    }
    fldCharaSprPool->obj[spr->sprIndex].tintR = 0x80;
    fldCharaSprPool->obj[spr->sprIndex].tintG = 0x80;
    fldCharaSprPool->obj[spr->sprIndex].tintB = 0x80;
}
#else
INCLUDE_ASM(cmbUpdatePlayerSpr);
#endif

INCLUDE_DATA(lit_JtblUpdateSprites_08c00c5c);
INCLUDE_DATA(lit_JtblUpdateSprites_08c00c84);

#ifdef NON_MATCHING
/* 507 aligned diffs: character projection, animation and tint scheduling */
void cmbUpdateSprites(s32 arg)
{
    ScePspFMatrix4 savedProjection __attribute__((aligned(16))) = sysGuProjMatrix;
    cmbSpriteRec_t *part;
    cmbChara_t *chara;
    s32 i;

    if (fldLocation.map == 12 || fldLocation.map == 40 || fldLocation.map == 42 ||
        fldLocation.map == 43 || fldLocation.map == 44)
        cmbSetProjection();

    /* Advance the current dungeon effect before projecting the player. */
    switch (cmbEffectKind) {
    case 1:
    case 3:
    case 4:
    case 5:
        if (cmbEffectObj.flags & 1) {
            s32 step = cmbEffectObj.step;
            if (step == 0) {
                sprObj_t *sprite = &fldCharaSprPool->obj[cmbEffectObj.sprite];
                if (sprite->scale > 4096)
                    sprite->scale -= 256;
            } else {
                sprObj_t *sprite = &fldCharaSprPool->obj[cmbEffectObj.sprite];
                cmbEffectObj.step = step - 1;
                sprite->scale += 256;
            }
        }
        if (fldCharaSprPool->obj[cmbEffectObj.sprite].frameFunc != 0) {
            cmbPlayerSprPos.cmbPlayerSprFlags &= ~0x4100;
            cmbFreeEffectSprites();
            cmbEffectKind = 0;
            *D_08E93E10 = 3;
        }
        break;
    case 2:
        if (cmbEffectParts[4].sprite != -1 && fldCharaSprPool->obj[cmbEffectParts[4].sprite].frameFunc != 0) {
            cmbPlayerSprPos.cmbPlayerSprFlags &= ~0x4100;
            cmbFreeEffectSprites();
            cmbEffectKind = 0;
        }
        for (part = cmbEffectParts; part != cmbEffectParts + 5; part++) {
            if (part->timer == 0) {
                s16 index = part->sprite;
                sprObjSetAnim(index, 1, cmbPlayerSprPos.depth - 1);
                fldCharaSprPool->obj[index].animEnabled = 1;
                part->timer = -1;
            } else if (part->timer > 0) {
                part->timer--;
            } else if (part->flags & 1) {
                s32 step = part->step;
                if (step != 0) {
                    sprObj_t *sprite = &fldCharaSprPool->obj[part->sprite];
                    part->step = step - 1;
                    sprite->scale += 256;
                } else {
                    sprObj_t *sprite = &fldCharaSprPool->obj[part->sprite];
                    if (sprite->scale > 4096)
                        sprite->scale -= 256;
                }
            }
        }
        break;
    case 8:
        if (cmbPlayerSprPos.field_28 == 0)
            cmbPlayerSprPos.cmbPlayerSprFlags |= 0x1000;
        if (fldCharaSprPool->obj[cmbEffectObj.sprite].frameFunc != 0) {
            cmbEffectKind = 0;
            cmbFreeEffectSprites();
        } else {
            for (part = cmbEffectParts; part != cmbEffectParts + 16; part++) {
                if (part->timer == -1) {
                    s16 y;
                    fldCharaSprPool->obj[part->sprite].x = part->objZ;
                    y = part->objCount - part->step;
                    part->objCount = y;
                    fldCharaSprPool->obj[part->sprite].y = y;
                } else {
                    if (part->timer == 0) {
                        s16 index = part->sprite;
                        sprObjSetAnim(index, 8, cmbPlayerSprPos.depth - 1);
                        fldCharaSprPool->obj[index].animEnabled = 1;
                    }
                    part->timer--;
                }
            }
        }
        break;
    case 9:
        cmbPlayerSprPos.y += 50;
        break;
    }
    cmbUpdatePlayerSpr(arg);

    /* Pulse the two status effects at the player's screen position. */
    if (cmbPoisonSprAnim.active) {
        if (cmbPoisonSprAnim.state == 1) {
            cmbPoisonSprAnim.offset += 64;
            if (cmbPoisonSprAnim.offset >= 512)
                cmbPoisonSprAnim.state = 2;
        } else if (cmbPoisonSprAnim.state == 2) {
            cmbPoisonSprAnim.offset -= 64;
            if (cmbPoisonSprAnim.offset == 0) {
                cmbPoisonSprAnim.active = 0;
                sprObjFree(cmbPoisonSprAnim.sprIndex);
            }
        }
        if (cmbPoisonSprAnim.active) {
            fldCharaSprPool->obj[cmbPoisonSprAnim.sprIndex].scale = cmbPoisonSprAnim.base + cmbPoisonSprAnim.offset;
            if (cmbEffectKind != 8 && !cmbPlayerSprPos.field_54 && !(cmbPlayerSprPos.cmbPlayerSprFlags & 0x1000)) {
                fldCharaSprPool->obj[cmbPoisonSprAnim.sprIndex].x = cmbPlayerSprPos.screenX;
                fldCharaSprPool->obj[cmbPoisonSprAnim.sprIndex].y = cmbPlayerSprPos.screenY;
            } else {
                fldCharaSprPool->obj[cmbPoisonSprAnim.sprIndex].x = 512;
                fldCharaSprPool->obj[cmbPoisonSprAnim.sprIndex].y = cmbPlayerSprPos.screenY;
            }
            fldCharaSprPool->obj[cmbPoisonSprAnim.sprIndex].prio = cmbPlayerSprPos.depth - 1;
        }
    }
    if (cmbAilmentSprAnim.active) {
        if (cmbAilmentSprAnim.state == 1) {
            cmbAilmentSprAnim.offset += 4;
            if (cmbAilmentSprAnim.offset >= 128)
                cmbAilmentSprAnim.state = 2;
        } else if (cmbAilmentSprAnim.state == 2) {
            cmbAilmentSprAnim.offset -= 4;
            if (cmbAilmentSprAnim.offset == 0)
                cmbAilmentSprAnim.state = 1;
        }
        fldCharaSprPool->obj[cmbAilmentSprAnim.sprIndex].tintR = cmbAilmentSprAnim.offset;
        fldCharaSprPool->obj[cmbAilmentSprAnim.sprIndex].tintG = 128;
        fldCharaSprPool->obj[cmbAilmentSprAnim.sprIndex].tintB = cmbAilmentSprAnim.offset;
        if (cmbEffectKind != 8 && !cmbPlayerSprPos.field_54 && !(cmbPlayerSprPos.cmbPlayerSprFlags & 0x1000)) {
            fldCharaSprPool->obj[cmbAilmentSprAnim.sprIndex].x = cmbPlayerSprPos.screenX;
            fldCharaSprPool->obj[cmbAilmentSprAnim.sprIndex].y = cmbPlayerSprPos.screenY;
        } else {
            fldCharaSprPool->obj[cmbAilmentSprAnim.sprIndex].x = 512;
            fldCharaSprPool->obj[cmbAilmentSprAnim.sprIndex].y = cmbPlayerSprPos.screenY;
        }
        fldCharaSprPool->obj[cmbAilmentSprAnim.sprIndex].prio = cmbPlayerSprPos.depth - 1;
    }

    /* Move and project each character before updating its animation. */
    chara = cmbCharas;
    for (i = 0; i < 32; i++, chara++) {
        SVECTOR raised;
        s16 screen[2];
        s32 priority;
        s32 viewDir, spriteDir, prevViewDir;
        u8 blue;
        u32 tintFactor;

        if (chara->sprite == -1)
            continue;

        if (chara->state == 11 || chara->state == 12) {
            s32 dz = chara->targetZ - chara->z;
            s32 dx = chara->targetX - chara->x;
            s32 distance;
            dz = dz > -dz ? dz : -dz;
            dx = dx > -dx ? dx : -dx;
            distance = SquareRoot0(dz * dz + dx * dx);
            if (chara->step >= distance) {
                s32 speed = chara->speed;
                chara->x = chara->targetX;
                chara->z = chara->targetZ;
                switch (speed & 0xF) {
                case 0:
                    chara->prevDir = chara->dir;
                    chara->dir = ((fldLocation.dir + 4) & 7) + ((((speed >> 4) * 2) + 1) & 7);
                    chara->animFlags = 0x80000000;
                    chara->state = 1;
                    chara->anim = 0;
                    break;
                case 1:
                    fldCharaSprPool->obj[chara->sprite].flags &= ~2;
                    chara->state = 10;
                    break;
                case 2:
                    chara->animFlags = 0x80000000;
                    chara->state = 7;
                    chara->anim = 0;
                    break;
                }
            } else if (chara->state == 12) {
                if (chara->count != 0) {
                    if (--chara->count == 0)
                        chara->animFlags |= 0x80000000;
                } else {
                    cmbStepCharaTowardTarget(chara);
                    if (fldCharaSprPool->obj[chara->sprite].sprObjCreateState == 0)
                        chara->count = 16;
                }
            } else {
                cmbStepCharaTowardTarget(chara);
            }
        }

        gte_ldv0(&cmbCharas[i].pos);
        gteRtpsGum();
        gte_stsxy(screen);
        raised.vx = cmbCharas[i].x;
        raised.vy = cmbCharas[i].y - 256;
        raised.vz = cmbCharas[i].z;
        gte_ldv0(&raised);
        gteRtpsGum();
        gte_stsz(&cmbCharas[i].screenZ);
        fldCharaSprPool->obj[chara->sprite].scale = 4096;
        gte_stszotz(&cmbCharas[i].otz);
        chara->screenX = screen[0];
        fldCharaSprPool->obj[chara->sprite].x = screen[0];
        chara->screenY = screen[1];
        fldCharaSprPool->obj[chara->sprite].y = screen[1];
        priority = chara->otz + chara->otzBias;
        fldCharaSprPool->obj[chara->sprite].prio = priority;
        chara->depth = priority;
        if (fldLocation.sndEventSoundOn && chara->bankId == 442)
            cmbUpdateSpritesSet(chara->shadow, 2);
        fldObjShadowSetPos(chara->shadow, &cmbCharas[i].pos);
        fldObjShadowSetParam(chara->shadow, &cmbCharas[i].depth, arg);

        viewDir = ((fldInitPlayerValueB.rot[1] + 256) / 512) & 7;
        spriteDir = (chara->dir - viewDir) & 7;
        prevViewDir = cmbViewDirPrev;
        cmbViewDir = viewDir;
        cmbViewDirPrev = viewDir;
        if (chara->flags != spriteDir) {
            s32 flags = chara->animFlags;
            chara->flags = spriteDir;
            chara->animFlags = flags | 0x80000000;
            if (prevViewDir != viewDir)
                chara->animFlags = flags | 0xC0000000;
        }
        if (__builtin_expect(chara->animFlags < 0, 0)) {
            const u8 *direction = &cmbCharaDirAnims[chara->flags & ~1];
            s16 oldIndex = chara->sprite;
            s32 index;
            u8 oldFrame;
            chara->sprAnim = chara->anim * 2 + direction[0];
            oldFrame = fldCharaSprPool->obj[oldIndex].frame;
            if (oldIndex != -1)
                sprObjFree(oldIndex);
            index = cmbCreateSprObj(&cmbCharas[i].spritePos, &cmbCharas[i].spriteAttr, chara->animB, chara->animData);
            chara->sprite = index;
            fldCharaSprPool->obj[index].x = chara->screenX;
            fldCharaSprPool->obj[chara->sprite].y = chara->screenY;
            fldCharaSprPool->obj[chara->sprite].scale = 4096;
            fldCharaSprPool->obj[index].flags |= direction[1] * 8;
            index = chara->sprite;
            sprObjSetAnim(index, chara->sprAnim, 0);
            fldCharaSprPool->obj[index].animEnabled = 1;
            if (chara->animFlags & 0x40000000)
                fldCharaSprPool->obj[chara->sprite].frame = oldFrame;
            chara->animFlags &= 0x3FFFFFFF;
        }

        switch (chara->state) {
        case 2:
            if (--chara->count == 0)
                chara->state = 1;
            break;
        case 3:
            if (fldCharaSprPool->obj[chara->sprite].sprObjCreateState != 1) {
                if (--chara->count == 0)
                    chara->state = 1;
                else
                    chara->animFlags |= 0x80000000;
            }
            break;
        case 4:
            if (chara->count == -1) {
                if (fldCharaSprPool->obj[chara->sprite].sprObjCreateState == 0)
                    chara->state = 1;
            } else if (chara->count != 0) {
                if (fldCharaSprPool->obj[chara->sprite].sprObjCreateState == 0 && --chara->count == 0) {
                    chara->state = 1;
                    chara->animFlags |= 0x80000000;
                }
            }
            break;
        case 5:
            blue = chara->tintB + 4;
            chara->tintR = blue;
            chara->tintG = blue;
            chara->tintB = blue;
            if (blue == 128) {
                chara->state = 2;
                chara->count = 2;
            }
            tintFactor = fldLoadMapFlagD;
            fldCharaSprPool->obj[chara->sprite].tintR = cmbScaleCharaTint(tintFactor, chara->tintR);
            fldCharaSprPool->obj[chara->sprite].tintG = cmbScaleCharaTint(tintFactor, chara->tintG);
            goto finishFadeTint;
        case 6:
            blue = chara->tintB + 4;
            chara->tintR = blue;
            chara->tintG = blue;
            chara->tintB = blue;
            if (blue == 128) {
                chara->state = 2;
                chara->count = 2;
                fldCharaSprPool->obj[chara->sprite].flags &= ~0x80;
                blue = chara->tintB;
            }
            goto fadeTint;
        case 7:
        case 8:
            blue = chara->tintB - 4;
            chara->tintR = blue;
            chara->tintB = blue;
            chara->tintG = blue;
            if (blue == 0) {
                chara->state = 9;
                chara->count = 2;
                fldCharaSprPool->obj[chara->sprite].flags &= ~2;
                blue = chara->tintB;
            }
        fadeTint:
            tintFactor = fldLoadMapFlagD;
            fldCharaSprPool->obj[chara->sprite].tintR = cmbScaleCharaTint(tintFactor, chara->tintR);
            fldCharaSprPool->obj[chara->sprite].tintG = cmbScaleCharaTint(tintFactor, chara->tintG);
        finishFadeTint:
            fldCharaSprPool->obj[chara->sprite].tintB = cmbScaleCharaTint(tintFactor, blue);
            fldCharaSprPool->obj[chara->sprite].tintR = 128;
            fldCharaSprPool->obj[chara->sprite].tintG = 128;
            fldCharaSprPool->obj[chara->sprite].tintB = 128;
            break;
        case 9:
            if (--chara->count == 0)
                chara->state = 10;
            break;
        }
        if (fldLocation.field_20) {
            u32 tintFactor = fldLoadMapFlagD;
            u8 blue = chara->tintB;
            fldCharaSprPool->obj[chara->sprite].tintR = cmbScaleCharaTint(tintFactor, chara->tintR);
            fldCharaSprPool->obj[chara->sprite].tintG = cmbScaleCharaTint(tintFactor, chara->tintG);
            fldCharaSprPool->obj[chara->sprite].tintB = cmbScaleCharaTint(tintFactor, blue);
            fldCharaSprPool->obj[chara->sprite].tintR = 128;
            fldCharaSprPool->obj[chara->sprite].tintG = 128;
            fldCharaSprPool->obj[chara->sprite].tintB = 128;
        }
    }

    if (cmbPlayerSprPos.field_54 == 1) {
        fldUpdateTurnAngle(&cmbCharas[cmbPlayerCharaIndex]);
        cmbCharas[cmbPlayerCharaIndex].prevDir = cmbCharas[cmbPlayerCharaIndex].dir;
    }
    sysGuProjMatrix = savedProjection;
}
#else
INCLUDE_ASM(cmbUpdateSprites);
#endif

INCLUDE_DATA(cmbBankFiles);
INCLUDE_DATA(cmbMapBanksBuf);
INCLUDE_DATA(cmbCharas);
INCLUDE_DATA(D_08D02E19);
INCLUDE_DATA(D_08D02E64);
INCLUDE_DATA(D_08D02E6A);
INCLUDE_DATA(D_08D02E88);
INCLUDE_DATA(D_08D02E8C);
INCLUDE_DATA(D_08D038C7);
INCLUDE_DATA(cmbPlayerSprArg);

#ifdef NON_MATCHING
/* 180 of 182 words differ: restructured loops; target clears cmbBanks by pointer up to &cmbCharas and walks cmbMapBanksBuf(u8[62]) as u16 = &cmbBanks[1]; goto-style control flow */
void cmbLoadMapBanks(void)
{
    s32 count;
    s32 row;
    s32 col;
    s32 i;
    s32 bank;
    u16 cell;
    s32 loadX;
    s32 loadY;
    s32 id;
    s32 num;

    for (i = 0; i < 31; i++) {
        cmbBanks[i] = -1;
    }
    count = 1;
    for (row = 0; row < fldLocation.cellHeight; row++) {
        for (col = 0; col < fldLocation.cellWidth; col++) {
            cell = fldGetMapWork()->cells[col + row * fldLocation.cellWidth];
            if ((cell & 0x6000) != 0x2000) {
                continue;
            }
            if ((cell & 0x1C00) != 0xC00) {
                continue;
            }
            bank = (u16)FLD_EVENTS_FROM_LINK(fldMapEvents->hdr)[cell & 0x3FF].bank;
            if (count > 0 && bank != (u16)cmbBanks[0]) {
                i = 0;
                if ((u16)cmbBanks[0] != 0xFFFF) {
                    for (i = 1; i != count; i++) {
                        if (bank == (u16)cmbBanks[i]) {
                            break;
                        }
                        if ((u16)cmbBanks[i] == 0xFFFF) {
                            break;
                        }
                    }
                    if (i == count || bank == (u16)cmbBanks[i]) {
                        continue;
                    }
                }
                count++;
                cmbBanks[i] = bank;
            }
        }
    }
    num = count - 1;
    if (count == 1 || num <= 0) {
        return;
    }
    loadX = 640;
    for (i = 0; i != num; i++) {
        id = (u16)cmbBanks[i];
        fldLocation.cmbBankLoadIndex[4] = i + 248;
        fldLocation.cmbBankLoadIndex[0] = i;
        fldLocation.cmbBankLoadIndex[1] = loadX;
        fldLocation.cmbBankLoadIndex[2] = 0;
        fldLocation.cmbBankLoadIndex[3] = 640;
        cmbBankLoadId = id;
        if (fldLocation.sndEventSoundOn != 0 && (id >= 311 || id == 1 || id == 36 || id == 58 || id == 28 || id == 39 || id == 40 || id == 108)) {
            fileBnpStartLoad(7000, sysFileTable[id], (s32 (*)(u32, u32))cmbLoadBankExCb);
        } else {
            fileBnpStartLoad(7001, (s16 *)&cmbBankFiles[id], (s32 (*)(u32, u32))cmbLoadBankCb);
        }
        fileBnpLoadWait();
        loadX += 64;
    }
}
#else
INCLUDE_ASM(cmbLoadMapBanks);
#endif

INCLUDE_ASM(cmbLoadBank);
INCLUDE_DATA(cmbCharaFuncTable);
INCLUDE_DATA(cmbMapEffectTable);
INCLUDE_DATA(cmbEffectSprAttr);
INCLUDE_DATA(cmbEffectSprPos);
INCLUDE_DATA(cmbEffectSprData);
INCLUDE_DATA(cmbEffectSprAnim);
INCLUDE_DATA(cmbCharaDirAnims);
INCLUDE_DATA(cmbPlayerAnimTable);
INCLUDE_DATA(cmbPlayerAnimDefs);
INCLUDE_DATA(cmbTrapSeTable);
INCLUDE_DATA(cmbTrapTimeTable);
INCLUDE_DATA(cmbTrapParamTable);
INCLUDE_DATA(cmbTrapOffsetYTable);
INCLUDE_DATA(cmbTrapAnimTable);

INCLUDE_ASM(cmbSetChara);
INCLUDE_ASM(cmbGetChara);

#ifdef NON_MATCHING
/* order and register assignment of the initial work address (3 words differ) */
void cmbMoveChara(s32 id, s32 x, s32 z, s32 speed, s32 kind)
{
    s32 moveKind = kind & 15;
    s32 i = cmbGetChara(id, 0);
    cmbChara_t *chara;
    s32 offset;
    s32 angle;

    if (moveKind != 2) {
        cmbCharas[i].state = 11;
    } else {
        cmbCharas[i].state = 12;
        cmbCharas[i].count = 0;
    }
    offset = i * (s32)sizeof(*chara);
    chara = (cmbChara_t *)((u8 *)cmbCharas + offset);
    chara->prevDir = chara->dir;
    angle = ratan2(z - chara->z, chara->x - x);
    chara->dir = ((angle + 4096) / 512 + 2) & 7;
    chara->targetX = x;
    chara->targetZ = z;
    if (speed < 4) {
        chara->speed = speed * 16;
    } else if (speed == 4) {
        chara->speed = 1;
    } else if (speed == 5) {
        chara->speed = 2;
    }
    cmbCharaSetMoveAnime((cmbChara_t *)(i * sizeof(*chara) + (u32)cmbCharas), kind, moveKind);
}
#else
INCLUDE_ASM(cmbMoveChara);
#endif

INCLUDE_ASM(cmbSetCharaPal);

void cmbDeleteChara(s32 id, s32 mode)
{
    s32 rec = cmbGetChara(id, 0);
    cmbChara_t *chara;
    cmbMapCharaSlot_t *slot;
    s32 i;

    switch (mode) {
    case 0:
        cmbCharas[rec].state = 0;
        for (i = 0; i != 64; i++) {
            if (cmbMapCharaSlots[i].rec == rec) {
                break;
            }
        }
        if (i == 64) {
            i = -1;
        }
        if (i >= 0) {
            slot = &cmbMapCharaSlots[i];
            chara = &cmbCharas[slot->rec];
            if (chara->sprite != -1) {
                sprObjFree(chara->sprite);
                chara->sprite = -1;
                fldObjShadowReset(chara->shadow);
            }
            slot->rec = 0x3FFF;
            slot->id = -1;
            slot->bank = -1;
            slot->anim = -1;
        } else {
            chara = &cmbCharas[rec];
            if (chara->sprite != -1) {
                sprObjFree(chara->sprite);
                chara->sprite = -1;
                fldObjShadowReset(chara->shadow);
            }
        }
        break;
    case 1:
        cmbCharas[rec].state = 7;
        break;
    case 2:
        {
            s16 index;
            sprObj_t *sprites;

            chara = &cmbCharas[rec];
            index = chara->sprite;
            sprites = fldCharaSprPool->obj;
            chara->state = 8;
            sprites[index].flags |= 0x80;
            sprites[index].flags &= ~0x300;
        }
        break;
    }
}

INCLUDE_ASM(cmbPurgeBank);
INCLUDE_ASM(cmbSetCharaBank);
INCLUDE_ASM(cmbWaitChara);
INCLUDE_ASM(cmbStopCharaAnime);
INCLUDE_ASM(cmbSetCharaPanime);
INCLUDE_ASM(cmbTurnChara);
INCLUDE_DATA(D_08C00CAC);
INCLUDE_DATA(D_08C00CB4);

INCLUDE_ASM(cmbSetCharaFace);
INCLUDE_ASM(cmbSetCharaAnime);
INCLUDE_ASM(cmbTurnCharaToChara);
INCLUDE_ASM(cmbTurnCharaToPlayer);
INCLUDE_ASM(cmbFreePlayerChara);
INCLUDE_ASM(cmbCreateChara);

#ifdef NON_MATCHING
/* 173 of 133 words differ: correct C per pseudocode; retail addresses sndEventSoundOn off the fldLocation base (one lui), ours separate global: 173 vs 133 words, likely header gap (sndEventSoundOn member of fldLocation_t) */
void cmbSetMapChara(u8 index, s8 x, s8 z)
{
    cmbMapCharaSlot_t *slot = &cmbMapCharaSlots[index];
    s32 anim = slot->anim;
    s32 rec;
    cmbChara_t *chara;
    s32 bank;

    if (fldLocation.sndEventSoundOn) {
        rec = slot->rec;
        chara = &cmbCharas[rec];
        if (!chara->flag) {
            cmbSetChara(rec, slot->id, (x << 8) - 128, 128 - (z << 8), (u16)FLD_EVENTS_FROM_LINK(fldMapEvents->hdr)[index].dir, slot->bank, HIWORD(FLD_EVENTS_FROM_LINK(fldMapEvents->hdr)[index].bank), anim);
            slot = &cmbMapCharaSlots[index];
            slot->timer = 90;
            if (!fldLocation.sndEventSoundOn) {
                return;
            }
            goto check;
        }
        cmbSetChara(rec, slot->id, (x << 8) - 128, 128 - (z << 8), chara->dir, slot->bank, HIWORD(FLD_EVENTS_FROM_LINK(fldMapEvents->hdr)[index].bank), anim);
    } else {
        cmbSetChara(slot->rec, slot->id, (x << 8) - 128, 128 - (z << 8), (u16)FLD_EVENTS_FROM_LINK(fldMapEvents->hdr)[index].dir, slot->bank, HIWORD(FLD_EVENTS_FROM_LINK(fldMapEvents->hdr)[index].bank), anim);
    }
    slot = &cmbMapCharaSlots[index];
    slot->timer = 90;
    if (!fldLocation.sndEventSoundOn) {
        return;
    }
check:
    if (cmbCheckCharaIdRangeB(slot->bank) || slot->bank == 36) {
        bank = slot->bank;
        if (bank == 442 || bank == 417 || bank == 423 || bank == 429 || bank == 432 || bank == 435 || bank == 445 || bank == 444) {
            cmbMapCharaSlots[index].timer = 11;
        } else {
            slot->timer = 1;
        }
    }
}
#else
INCLUDE_ASM(cmbSetMapChara);
#endif

#ifdef NON_MATCHING
/* 246 of 247 words differ: 246 off (frame 48 vs 32, flag test not hoisted in retail: hdr flag read inside each branch); sprObj +0x2C u16==512 compared as frameFunc==2 (header gap); D_08D02E64 is cmbCharas[i].sprite scan */
void cmbUpdateMapChara(u8 index, s8 x, s8 z)
{
    cmbMapCharaSlot_t *slot;
    cmbChara_t *chara;
    fldMapEventsHdr_t *hdr;
    sprObj_t *spr;
    u32 flag;
    s32 rec;
    s32 i;

    slot = &cmbMapCharaSlots[index];
    rec = slot->rec;
    hdr = &FLD_EVENTS_FROM_LINK(fldMapEvents->hdr)[index];
    flag = (u16)hdr->flag;
    if (rec == 0x3FFF) {
        if (flag == 0xFFFF || (sysGameWork.flags[flag >> 5] & (1 << flag)) == 0) {
            for (i = 0; i < 32; i++) {
                if (cmbCharas[i].sprite == -1) {
                    break;
                }
            }
            slot->id = hdr->id;
            cmbCharas[i].anim = (u8)hdr->kind;
            slot->bank = hdr->bank;
            slot->anim = (u8)hdr->kind;
            if (fldLocation.sndEventSoundOn) {
                slot->anim = dbgEditorInitWorkProc(hdr->bank, 1);
            }
            slot->rec = i;
            cmbSetMapChara(index, x, z);
            slot->rec |= 0x8000;
        }
    } else if (flag == 0xFFFF || (sysGameWork.flags[flag >> 5] & (1 << flag)) == 0) {
        if (!cmbScriptState) {
            chara = &cmbCharas[rec];
            if (slot->anim != chara->anim) {
                chara->anim = slot->anim;
                fldObjShadowReset(chara->shadow);
                cmbSetMapChara(index, x, z);
            }
        }
        chara = &cmbCharas[slot->rec];
        if (slot->anim != chara->anim) {
            goto done;
        }
        spr = &fldCharaSprPool->obj[chara->sprite];
        if (spr->frameFunc == 1 || spr->frameFunc == 3) {
            spr->flags |= 4;
            if (slot->timer) {
                slot->timer--;
            } else {
                fldObjShadowReset(cmbCharas[slot->rec].shadow);
                cmbSetMapChara(index, x, z);
            }
        } else if (spr->frameFunc == 2) {
            spr->frameFunc = 0;
            spr->flags = (spr->flags & ~0x14) | 0x10;
        }
done:
        slot->rec |= 0x8000;
    } else {
        chara = &cmbCharas[rec];
        if (chara->sprite != -1) {
            sprObjFree(chara->sprite);
            chara->sprite = -1;
            fldObjShadowReset(chara->shadow);
        }
        slot->anim = -1;
        slot->rec = 0x3FFF;
        slot->bank = -1;
        slot->id = -1;
    }
}
#else
INCLUDE_ASM(cmbUpdateMapChara);
#endif

#ifdef NON_MATCHING
/* 457 of 414 words differ: redraft vs union header: 457/414 off (13 reg), size 471 vs 414; flags2 char gives seb vs andi 0xff (proto_fixes row added); switch+ternary uv inset, per-prim vertex writes */
void cmbAddPrim(char flags, s32 a2, cmbAddPrimWork_t *a3, u8 flags2)
{
    drawCmd_t *cmd;
    GuVertexCV16 *vtx0;
    GuVertexCV16 *vtx1;
    GuVertexCV16 *vtx2;
    GuVertexCV16 *vtx3;
    s32 layer;
    s32 type;
    s32 tpage;
    u32 color;
    u8 u0, u1, u2, u3, uMax;
    u8 v0, v1, v2, v3, vMax;
    u8 r, g, b, high;

    layer = a2 + 256;
    switch (flags & 0xFD) {
    case 36:
        color = cmbPrimColor;
        tpage = (u16)(a3->ft3.tpage & cmbPrimUvMask[0]) - 23;
        cmd = drawCmdAlloc(layer);
        cmd->layer = layer;
        cmd->color = color;
        cmd->vertex_count = 3;
        u0 = a3->ft3.u0;
        u1 = a3->ft3.u1;
        u2 = a3->ft3.u2;
        uMax = u0 > u1 ? u0 : u1;
        uMax = u2 > uMax ? u2 : uMax;
        v0 = a3->ft3.v0;
        v1 = a3->ft3.v1;
        v2 = a3->ft3.v2;
        vMax = v0 > v1 ? v0 : v1;
        vMax = v2 > vMax ? v2 : vMax;
        cmd->tv[0].u = u0 == uMax ? uMax - cmbPrimUvInset : u0 + cmbPrimUvInset;
        cmd->tv[1].u = u1 == uMax ? uMax - cmbPrimUvInset : u1 + cmbPrimUvInset;
        cmd->tv[2].u = u2 == uMax ? u2 - cmbPrimUvInset : u2 + cmbPrimUvInset;
        cmd->tv[0].v = v0 == vMax ? vMax - cmbPrimUvInset : v0 + cmbPrimUvInset;
        cmd->tv[1].v = v1 == vMax ? vMax - cmbPrimUvInset : v1 + cmbPrimUvInset;
        cmd->tv[2].v = v2 == vMax ? v2 - cmbPrimUvInset : v2 + cmbPrimUvInset;
        type = fldApplyTexPageFT3(cmd, tpage);
        cmd->type = type;
        cmd->tv[0].x = a3->ft3.x0;
        cmd->tv[0].z = 0;
        cmd->tv[0].y = a3->ft3.y0;
        cmd->tv[1].x = a3->ft3.x1;
        cmd->tv[1].z = 0;
        cmd->tv[1].y = a3->ft3.y1;
        cmd->tv[2].x = a3->ft3.x2;
        cmd->tv[2].z = 0;
        cmd->tv[2].y = a3->ft3.y2;
        if (flags2 & 2) {
            r = a3->ft3.r0;
            g = a3->ft3.g0;
            b = a3->ft3.b0;
            high = cmd->color >> 24;
            if (!(r | g | b)) {
                high = 0;
            }
            cmd->color = r | (g << 8) | (b << 16) | (high << 24);
            gteSetPrimBlend((a3->ft3.tpage >> 5) & 3, cmd, 0);
        }
        break;
    case 32:
        cmd = drawCmdAlloc(layer);
        cmd->layer = layer;
        cmd->type = -128;
        vtx0 = drawCmdGetVertex(cmd, 0);
        vtx1 = drawCmdGetVertex(cmd, 1);
        drawCmdGetVertex(cmd, 2)->color = 0x80000000;
        vtx1->color = 0x80000000;
        vtx0->color = 0x80000000;
        drawCmdGetVertex(cmd, 0)->x = a3->f3.x2;
        drawCmdGetVertex(cmd, 0)->y = a3->f3.y2;
        drawCmdGetVertex(cmd, 1)->x = a3->f3.x0;
        drawCmdGetVertex(cmd, 1)->y = a3->f3.y0;
        drawCmdGetVertex(cmd, 2)->x = a3->f3.x1;
        drawCmdGetVertex(cmd, 2)->y = a3->f3.y1;
        cmd->vertex_count = 3;
        break;
    case 40:
        cmd = drawCmdAlloc(layer);
        cmd->layer = layer;
        cmd->type = -128;
        vtx0 = drawCmdGetVertex(cmd, 0);
        vtx1 = drawCmdGetVertex(cmd, 1);
        vtx2 = drawCmdGetVertex(cmd, 2);
        drawCmdGetVertex(cmd, 3)->color = 0x80000000;
        vtx2->color = 0x80000000;
        vtx1->color = 0x80000000;
        vtx0->color = 0x80000000;
        drawCmdGetVertex(cmd, 0)->x = a3->f4.x2;
        drawCmdGetVertex(cmd, 0)->y = a3->f4.y2;
        drawCmdGetVertex(cmd, 1)->x = a3->f4.x0;
        drawCmdGetVertex(cmd, 1)->y = a3->f4.y0;
        drawCmdGetVertex(cmd, 2)->x = a3->f4.x3;
        drawCmdGetVertex(cmd, 2)->y = a3->f4.y3;
        drawCmdGetVertex(cmd, 3)->x = a3->f4.x1;
        drawCmdGetVertex(cmd, 3)->y = a3->f4.y1;
        break;
    case 44:
        color = cmbPrimColor;
        tpage = (u16)(a3->ft4.tpage & cmbPrimUvMask[0]) - 23;
        cmd = drawCmdAlloc(layer);
        cmd->layer = layer;
        cmd->color = color;
        u0 = a3->ft4.u0;
        u1 = a3->ft4.u1;
        u2 = a3->ft4.u2;
        u3 = a3->ft4.u3;
        uMax = u0 > u1 ? u0 : u1;
        uMax = u2 > uMax ? u2 : uMax;
        uMax = u3 > uMax ? u3 : uMax;
        v0 = a3->ft4.v0;
        v1 = a3->ft4.v1;
        v2 = a3->ft4.v2;
        v3 = a3->ft4.v3;
        vMax = v0 > v1 ? v0 : v1;
        vMax = v2 > vMax ? v2 : vMax;
        vMax = v3 > vMax ? v3 : vMax;
        cmd->tv[0].u = u0 == uMax ? uMax - cmbPrimUvInset : u0 + cmbPrimUvInset;
        cmd->tv[1].u = u1 == uMax ? uMax - cmbPrimUvInset : u1 + cmbPrimUvInset;
        cmd->tv[2].u = u2 == uMax ? uMax - cmbPrimUvInset : u2 + cmbPrimUvInset;
        cmd->tv[3].u = u3 == uMax ? u3 - cmbPrimUvInset : u3 + cmbPrimUvInset;
        cmd->tv[0].v = v0 == vMax ? vMax - cmbPrimUvInset : v0 + cmbPrimUvInset;
        cmd->tv[1].v = v1 == vMax ? vMax - cmbPrimUvInset : v1 + cmbPrimUvInset;
        cmd->tv[2].v = v2 == vMax ? vMax - cmbPrimUvInset : v2 + cmbPrimUvInset;
        cmd->tv[3].v = v3 == vMax ? v3 - cmbPrimUvInset : v3 + cmbPrimUvInset;
        type = fldApplyTexPageFT4(cmd, tpage);
        cmd->type = type;
        cmd->tv[0].x = a3->ft4.x0;
        cmd->tv[0].z = 0;
        cmd->tv[0].y = a3->ft4.y0;
        cmd->tv[1].x = a3->ft4.x1;
        cmd->tv[1].z = 0;
        cmd->tv[1].y = a3->ft4.y1;
        cmd->tv[2].x = a3->ft4.x2;
        cmd->tv[2].z = 0;
        cmd->tv[2].y = a3->ft4.y2;
        cmd->tv[3].x = a3->ft4.x3;
        cmd->tv[3].z = 0;
        cmd->tv[3].y = a3->ft4.y3;
        if (flags2 & 2) {
            r = a3->ft4.r0;
            g = a3->ft4.g0;
            b = a3->ft4.b0;
            high = cmd->color >> 24;
            if (!(r | g | b)) {
                high = 0;
            }
            cmd->color = r | (g << 8) | (b << 16) | (high << 24);
            gteSetPrimBlend((a3->ft4.tpage >> 5) & 3, cmd, 0);
        }
        break;
    }
}
#else
INCLUDE_ASM(cmbAddPrim);
#endif

#ifdef NON_MATCHING
/* 226 of 231 words differ: proto fix returns cmbAddPrimWork_t *. 226 of 231 off (first draft, >30%%): retail keeps frames, frames+2, frames+4 as three bases (s2/s4/s3), ours folds +2/+4 into lhu offsets; stack slots of v0..v3 differ; frame 0x80 vs 0x70 */
cmbAddPrimWork_t *cmbDrawObjPolyFT4(cmbDrawObjPolyFT4Work_t *a1, SVECTOR *a2, SVECTOR *a3, cmbAddPrimWork_t *a4, s32 a5, s32 a6, void *a7, fldMapObj_t *a8)
{
    CVECTOR *c;
    s16 *frames;
    SVECTOR v0;
    SVECTOR v1;
    SVECTOR v2;
    SVECTOR v3;
    s32 sz[4];
    s32 opz;
    s32 otz;
    s32 kind;
    s32 i;
    s32 a;
    s32 b;
    u16 i0;
    u16 i1;
    u16 i2;
    u16 i3;

    c = &a4->prim.rgb;
    a4->prim.code = 44;
    a4->f3.b0 = 0x80;
    a4->f3.r0 = 0x80;
    a4->f3.g0 = 0x80;
    gte_ldrgb(c);
    frames = a8->frames;
    for (i = 0; i < a5; i++, a1++) {
        i0 = a1->vert0 * 3;
        v0.vx = frames[i0];
        v0.vy = frames[i0 + 1];
        v0.vz = frames[i0 + 2];
        i1 = a1->vert1 * 3;
        v1.vx = frames[i1];
        v1.vy = frames[i1 + 1];
        v1.vz = frames[i1 + 2];
        i2 = a1->vert2 * 3;
        v2.vx = frames[i2];
        v2.vy = frames[i2 + 1];
        v2.vz = frames[i2 + 2];
        i3 = a1->vert3 * 3;
        v3.vx = frames[i3];
        v3.vy = frames[i3 + 1];
        v3.vz = frames[i3 + 2];
        gte_ldv3(&v0, &v1, &v2);
        gteRtptGum();
        if (gteFlag < 0) {
            continue;
        }
        gteOpz[0] = gteSxy1[0] * gteSxy2[1] + gteSxy0[0] * gteSxy1[1] + gteSxy2[0] * gteSxy0[1]
                  - gteSxy0[0] * gteSxy2[1] - gteSxy1[0] * gteSxy0[1] - gteSxy1[1] * gteSxy2[0];
        a4->prim.uv2 = a1->uv2;
        gte_stopz(&opz);
        if (!(a1->flags & 2) && opz <= 0) {
            continue;
        }
        gte_stsxy3_ft4(&a4->ft4);
        gte_ldv0(&v3);
        gteRtpsGumQuad();
        if (gteFlag < 0) {
            continue;
        }
        gte_stsxy(&a4->ft4.x3);
        a4->prim.uv0 = a1->uv0;
        a4->prim.uv1 = a1->uv1;
        a4->prim.uv2 = a1->uv2;
        a4->prim.uv3 = a1->uv3;
        kind = (a8->primKind - 1) << 3;
        if (a8->primKind == 0) {
            kind = a1->flags & 0x18;
        }
        switch (kind) {
        case 8:
            gte_avsz4();
            gte_stotz(&otz);
            break;
        case 16:
            gte_stsz4c(sz);
            a = sz[3] < sz[2] ? sz[3] : sz[2];
            b = sz[1] < sz[0] ? sz[1] : sz[0];
            otz = (a < b ? a : b) / 4;
            break;
        case 0:
            gte_stsz4c(sz);
            a = sz[3] > sz[2] ? sz[3] : sz[2];
            b = sz[1] > sz[0] ? sz[1] : sz[0];
            otz = (a > b ? a : b) / 4;
            break;
        }
        gte_ldv0(&a3[a1->normal]);
        cmbAddPrim(44, otz, a4, a1->flags2);
        gte_strgb(c);
    }
    return a4;
}
#else
INCLUDE_ASM(cmbDrawObjPolyFT4);
#endif
INCLUDE_ASM(cmbDrawObjPolyFT3);
INCLUDE_ASM(cmbDrawRotPolyF4);
INCLUDE_ASM(cmbDrawRotPolyF3);
INCLUDE_ASM(cmbDrawRotPolyFT4);
INCLUDE_ASM(cmbDrawRotPolyFT3);
INCLUDE_ASM(cmbDrawPolyF4);
INCLUDE_ASM(cmbDrawPolyF3);

#ifdef NON_MATCHING
/* 78 of 254 words differ: error: header gap, proposal 30 (btlScratchBufB_t v[4]/transX..Z/sz[4] as cmbPoly, cmbAddPrimWork_t.prim): draft renamed to proposal 30 names (transX/Y/Z), not checkable on current headers; polygon functions all blocked on proposal 30 */
cmbAddPrimWork_t *cmbDrawMovePolyFT4(cmbDrawMovePolyFT4Work_t *a1, s16 (*a2)[4], SVECTOR *a3, cmbAddPrimWork_t *a4, s32 a5, s32 a6, s32 a7, cmbDrawMovePolyFT4WorkB_t *a8)
{
    btlScratchBufB_t *buf;
    CVECTOR *c;
    SVECTOR *v1;
    SVECTOR *v2;
    SVECTOR *v3;
    s16 *v;
    s32 *tx;
    s32 *ty;
    s32 *tz;
    s32 *sz;
    s32 otz;
    s32 opz;
    s32 kind;
    s32 i;
    s32 a;
    s32 b;

    buf = &btlGetScratchBuf(0)->cmbPoly;
    c = &a4->prim.rgb;
    a4->prim.code = 44;
    a4->prim.rgb.b = 0x80;
    a4->prim.rgb.r = 0x80;
    a4->prim.rgb.g = 0x80;
    tx = &buf->transX;
    ty = &buf->transY;
    v1 = &buf->v[1];
    v2 = &buf->v[2];
    v3 = &buf->v[3];
    gte_ldrgb(c);
    tz = &buf->transZ;
    sz = buf->sz;
    *tx = a8->value;
    *ty = a8->valueB;
    *tz = a8->valueC;
    for (i = 0; i < a5; i++, a1++) {
        v = a2[a1->vert0];
        buf->v[0].vx = *tx + v[0];
        buf->v[0].vy = *ty + v[1];
        buf->v[0].vz = *tz + v[2];
        v = a2[a1->vert1];
        v1->vx = *tx + v[0];
        v1->vy = *ty + v[1];
        v1->vz = *tz + v[2];
        v = a2[a1->vert2];
        v2->vx = *tx + v[0];
        v2->vy = *ty + v[1];
        v2->vz = *tz + v[2];
        v = a2[a1->vert3];
        v3->vx = *tx + v[0];
        v3->vy = *ty + v[1];
        v3->vz = *tz + v[2];
        gte_ldv3(&buf->v[0], v1, v2);
        gteRtptGum();
        a4->prim.uv0 = a1->uv0;
        a4->prim.uv1 = a1->uv1;
        if (gteFlag < 0)
            continue;
        gteOpz[0] = gteSxy1[0] * gteSxy2[1] + gteSxy0[0] * gteSxy1[1] + gteSxy2[0] * gteSxy0[1]
                  - gteSxy0[0] * gteSxy2[1] - gteSxy1[0] * gteSxy0[1] - gteSxy1[1] * gteSxy2[0];
        a4->prim.uv2 = a1->uv2;
        gte_stopz(&opz);
        if (opz <= 0)
            continue;
        gte_stsxy3_ft4(&a4->ft4);
        gte_ldv0(v3);
        gteRtpsGumQuad();
        a4->prim.uv3 = a1->uv3;
        if (gteFlag < 0)
            continue;
        gte_stsxy(&a4->ft4.x3);
        kind = (a8->valueD - 1) << 3;
        if (a8->valueD == 0)
            kind = a1->flags & 0x18;
        switch (kind) {
        case 8:
            gte_avsz4();
            gte_stotz(&otz);
            break;
        case 16:
            gte_stsz4c(sz);
            a = sz[3] < sz[2] ? sz[3] : sz[2];
            b = sz[1] < sz[0] ? sz[1] : sz[0];
            otz = (a < b ? a : b) / 4;
            break;
        case 0:
            gte_stsz4c(sz);
            a = sz[3] > sz[2] ? sz[3] : sz[2];
            b = sz[1] > sz[0] ? sz[1] : sz[0];
            otz = (a > b ? a : b) / 4;
            break;
        }
        gte_ldv0(&a3[a1->normal]);
        cmbAddPrim(44, otz, a4, a1->flags2);
        gte_strgb(c);
    }
    return a4;
}
#else
INCLUDE_ASM(cmbDrawMovePolyFT4);
#endif

INCLUDE_ASM(cmbDrawMovePolyFT3);
INCLUDE_ASM(cmbDrawMovePolyF4);
INCLUDE_ASM(cmbDrawMovePolyF3);

#ifdef NON_MATCHING
/* 55 of 71 words differ: retest */
u16 *cmbTransformObjVertex(SVECTOR *a1, u16 a2, fldMapObj_t *a3)
{
    SVECTOR v;
    s16 rotY;
    u16 *out;

    v.vx = a1[a2].vx;
    v.vy = a1[a2].vy;
    v.vz = a1[a2].vz;
    rotY = a3->rot.vy;
    out = a3->frames;
    if (rotY != 0) {
        gte_SetRotMatrix(&a3->matrix);
        gte_SetTransMatrix(&a3->matrix);
        gte_ldv0(&v);
        gte_rt();
        gte_stsv(&v);
    } else {
        v.vx = a3->matrix.t[0] + v.vx;
        v.vy = a3->matrix.t[1] + v.vy;
        v.vz = a3->matrix.t[2] + v.vz;
    }
    out += a2 * 3;
    out[0] = v.vx;
    out[1] = v.vy;
    out[2] = v.vz;
    return out;
}
#else
INCLUDE_ASM(cmbTransformObjVertex);
#endif

#ifdef NON_MATCHING
/* 43 of 49 words differ: 43 words; retail entry is bgtz with s-reg saves s0-s4, not a blez skip; loop shape differs */
void cmbTransformPolyFT4(u16 *prims, SVECTOR *verts, s32 count, fldMapObj_t *obj)
{
    u16 *v7 = prims;
    s32 v8;
    u16 i;
    u16 v10;

    if (count > 0) {
        v8 = 0;
        for (i = prims[11];; i = v7[11]) {
            cmbTransformObjVertex(verts, i, obj);
            cmbTransformObjVertex(verts, v7[12], obj);
            cmbTransformObjVertex(verts, v7[13], obj);
            v10 = v7[14];
            ++v8;
            v7 += 16;
            cmbTransformObjVertex(verts, v10, obj);
            if (count == v8)
                break;
        }
    }
}
#else
INCLUDE_ASM(cmbTransformPolyFT4);
#endif

void cmbTransformPolyFT3(u16 *prims, SVECTOR *verts, s32 count, fldMapObj_t *obj)
{
    s32 i;

    for (i = 0; i < count; i++, prims += 12) {
        cmbTransformObjVertex(verts, prims[9], obj);
        cmbTransformObjVertex(verts, prims[10], obj);
        cmbTransformObjVertex(verts, prims[11], obj);
    }
}

#ifdef NON_MATCHING
/* 43 of 49 words differ: 45 words, target 49: retail saves s3-s5 (count kept in s5) and loads prims[5] before the count test (lhu at +0x30); the do-while form made it 48 off */
void cmbTransformPolyF4(u16 *prims, SVECTOR *verts, s32 count, fldMapObj_t *obj)
{
    u16 *v7;
    s32 v8;
    u16 i;
    u16 v10;

    v7 = prims;
    if (count > 0) {
        v8 = 0;
        for (i = prims[5]; ; i = v7[5]) {
            cmbTransformObjVertex(verts, i, obj);
            cmbTransformObjVertex(verts, v7[6], obj);
            cmbTransformObjVertex(verts, v7[7], obj);
            v10 = v7[8];
            ++v8;
            v7 += 10;
            cmbTransformObjVertex(verts, v10, obj);
            if (count == v8)
                break;
        }
    }
}
#else
INCLUDE_ASM(cmbTransformPolyF4);
#endif

void cmbTransformPolyF3(u16 *prims, SVECTOR *verts, s32 count, fldMapObj_t *obj)
{
    s32 i;

    for (i = 0; i < count; i++, prims += 8) {
        cmbTransformObjVertex(verts, prims[5], obj);
        cmbTransformObjVertex(verts, prims[6], obj);
        cmbTransformObjVertex(verts, prims[7], obj);
    }
}

INCLUDE_ASM(cmbDrawMatPolyFT4);
INCLUDE_ASM(cmbDrawMatPolyFT3);
INCLUDE_ASM(cmbReloadMap);
INCLUDE_ASM(cmbCreateSprObj);
INCLUDE_ASM(cmbDrawSprObj);
INCLUDE_ASM(cmbDrawSprObjFrame);
INCLUDE_ASM(cmbDrawSprObjFrameDraw);
INCLUDE_DATA(cmbSprDrawMatrix);

INCLUDE_ASM(cmbDrawSprObjs);
