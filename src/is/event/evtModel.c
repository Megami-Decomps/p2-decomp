#include "common.h"
#include "battle/btlBgTable22.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "casino/bjBlackjack.h"
#include "contact/emtEmotion.h"
#include "effect/efcField01.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "event/evtModel.h"
#include "event/evtModelList.h"
#include "field/fldAutoMap.h"
#include "field/fldMain.h"
#include "field/fldQuest.h"
#include "gte/gteMatrix.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"
#include "system/sysMain.h"
#include "title/ttlScreen.h"

static inline evtModelNode_t *evtFindPoolNode(evtModelNode_t *node, s16 id)
{
    for (; node != NULL; node = node->next) {
        if (node->id == id) {
            return node;
        }
    }
    return NULL;
}
static inline void evtInitPoolMatrix(evtModelNode_t *node, s32 *basis, s32 *translation)
{
    basis[0] = 4096;
    basis[1] = 0;
    basis[2] = 4096;
    node->scale[3] = 0;
    basis[4] = 4096;
    translation[0] = 0;
    translation[1] = 0;
    translation[2] = 0;
}

#ifdef NON_MATCHING
static inline s32 evtDrawModelMin(s32 a, s32 b)
{
    return a < b ? a : b;
}

static inline u32 evtDrawModelColor(u8 r, u8 g, u8 b)
{
    return r | (g << 8) | (b << 16) | 0xFF000000;
}

static inline void evtDrawModelSpawnStrip(evtDrawModelWork_t *work, s16 radius, s16 width, u32 color)
{
    evtDrawModelWorkE_t *strip = work->bufB;
    const evtDrawModelWorkE_t *end = strip + 2;

    do {
        if ((s16)strip->state == -1) {
            work->flags |= 0x20000;
            strip->bufB = width;
            strip->color = color;
            strip->value = radius;
            strip->state = 0;
            strip->buf = 0;
            strip->bufC = 0;
            break;
        }
        strip++;
    } while (strip != end);
}

static inline void evtDrawModelSpawnRing(evtDrawModelWork_t *work, s16 height, u32 color)
{
    evtDrawModelRing_t *ring = work->rings;
    const evtDrawModelRing_t *end = ring + 2;

    do {
        if (ring->age == -1) {
            work->flags |= 0x40000;
            ring->height = height;
            ring->color = color;
            ring->age = 0;
            ring->mode = 0;
            ring->phase = 0;
            break;
        }
        ring++;
    } while (ring != end);
}

static inline void evtDrawModelSpawnLine(evtDrawModelWork_t *work)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        evtDrawModelWorkD_t *line = &work->buf[i];
        if (line->value == -1) {
            MATRIX rot = { { { 4096, 0, 0 }, { 0, 4096, 0 }, { 0, 0, 4096 } }, { 0, 0, 0 } };
            SVECTOR input;
            SVECTOR pos;
            s32 angle;

            work->flags |= 0x10000;
            line->value = 0;
            PushMatrix();
            input.vx = sysRand() % 28 - 6;
            input.vy = sysRand() % 4;
            angle = work->count / 5 * 512;
            input.vz = sysRand() % 28 - 6;
            angle += sysRand() % 512;
            SetRotMatrixY(angle, &rot);
            ApplyMatrixSV(&rot, &input, &pos);
            line->count = ((pos.vy * 11) >> 2) + work->posY;
            line->y = ((pos.vz * 11) >> 2) + work->posZ;
            line->x = ((pos.vx * 11) >> 2) + work->posX;
            PopMatrix();
            break;
        }
    }
}

static inline void evtDrawModelLines(evtDrawModelWork_t *work, POLY_G4 *poly)
{
    s32 i;
    u32 depth;

    for (i = 0; i < 16; i++) {
        evtDrawModelWorkD_t *line = &work->buf[i];
        if (line->value != -1) {
            poly->r0 = evtDrawModelValueB[0] * work->scale >> 12;
            poly->g0 = evtDrawModelValueB[1] * work->scale >> 12;
            poly->b0 = evtDrawModelValueB[2] * work->scale >> 12;
            poly->r1 = evtDrawModelValueB[4] * work->scale >> 12;
            poly->g1 = evtDrawModelValueB[5] * work->scale >> 12;
            poly->b1 = evtDrawModelValueB[6] * work->scale >> 12;
            poly->code |= 2;
            line->count -= ((line->value >> 1) * 11) >> 2;
            gteRtpsMapClip(line->x, line->count, line->y);
            if (!gteFlag) {
                s16 x = line->x;
                s16 y = line->count;
                s32 offset = (((rsin(line->value * 102) * 52) >> 12) * 0x2C00) >> 12;
                s16 z;
                if (y >= y - offset) {
                    y = line->count;
                    y -= (((rsin(line->value * 102) * 52) >> 12) * 0x2C00) >> 12;
                } else {
                    y = line->count;
                }
                z = line->y;
                gte_stsxy(&poly->x0);
                poly->x1 = poly->x0;
                gteRtpsMapClip(x, y, z);
                if (!gteFlag) {
                    gte_stsxy(&poly->x1);
                    gte_stsz(&depth);
                    evtModelLineColors[0].x = poly->x0;
                    evtModelLineColors[0].z = 0;
                    evtModelLineColors[0].y = poly->y0;
                    evtModelLineColors[1].x = poly->x1;
                    evtModelLineColors[0].color = evtDrawModelColor(poly->r0, poly->g0, poly->b0);
                    evtModelLineColors[1].color = evtDrawModelColor(poly->r1, poly->g1, poly->b1);
                    evtModelLineColors[1].y = poly->y1;
                    evtModelLineColors[1].z = 0;
                    drawCmdSetSemiTrans(1, drawCmdCreateLineG2(depth + 0x100, evtModelLineColors));
                }
            }
            if (line->value < 56)
                line->value += evtModelWork->newWork8CA30B4PC;
            else
                line->value = -1;
        }
    }
}

typedef union evtDrawModelXY_tag {
    s16 xy[2];
    u32 word;
} evtDrawModelXY_t;

static inline __attribute__((always_inline)) void evtDrawModelQuad(evtDrawModelWork_t *work, POLY_G4 *poly, u32 depth,
                                     const evtDrawModelXY_t *top, const evtDrawModelXY_t *nextTop,
                                     const evtDrawModelXY_t *bottom, const evtDrawModelXY_t *nextBottom,
                                     s32 r, s32 g, s32 b, s32 copyScreen)
{
    drawCmd_t *cmd;
    GuVertexCV16 *v;

    poly->r0 = r * work->scale >> 12;
    poly->g0 = g * work->scale >> 12;
    poly->b0 = b * work->scale >> 12;
    poly->r1 = r * work->scale >> 12;
    poly->g1 = g * work->scale >> 12;
    poly->r2 = 0;
    poly->g2 = 0;
    poly->b1 = b * work->scale >> 12;
    poly->r3 = 0;
    poly->b2 = (u16)work->scale >> 8;
    poly->g3 = 0;
    poly->b3 = (u16)work->scale >> 8;
    poly->code |= 2;
    poly->x0 = top->xy[0];
    poly->y0 = top->xy[1];
    poly->x1 = nextTop->xy[0];
    poly->y1 = nextTop->xy[1];
    poly->x2 = bottom->xy[0];
    poly->y2 = bottom->xy[1];
    poly->x3 = nextBottom->xy[0];
    poly->y3 = nextBottom->xy[1];

    cmd = drawCmdAlloc(depth);
    cmd->layer = depth;
    cmd->type = -128;
    drawCmdGetVertex(cmd, 0)->color = evtDrawModelColor(poly->r0, poly->g0, poly->b0);
    drawCmdGetVertex(cmd, 1)->color = evtDrawModelColor(poly->r1, poly->g1, poly->b1);
    drawCmdGetVertex(cmd, 2)->color = evtDrawModelColor(poly->r2, poly->g2, poly->b2);
    drawCmdGetVertex(cmd, 3)->color = evtDrawModelColor(poly->r3, poly->g3, poly->b3);
    if (copyScreen) {
        v = drawCmdGetVertex(cmd, 0);
        v->x = top->xy[0];
        v->y = top->xy[1];
        v = drawCmdGetVertex(cmd, 1);
        v->x = nextTop->xy[0];
        v->y = nextTop->xy[1];
        v = drawCmdGetVertex(cmd, 2);
        v->x = bottom->xy[0];
        v->y = bottom->xy[1];
        v = drawCmdGetVertex(cmd, 3);
        v->x = nextBottom->xy[0];
        v->y = nextBottom->xy[1];
    } else {
        v = drawCmdGetVertex(cmd, 0);
        v->x = poly->x0;
        v->y = poly->y0;
        v = drawCmdGetVertex(cmd, 1);
        v->x = poly->x1;
        v->y = poly->y1;
        v = drawCmdGetVertex(cmd, 2);
        v->x = poly->x2;
        v->y = poly->y2;
        v = drawCmdGetVertex(cmd, 3);
        v->x = poly->x3;
        v->y = poly->y3;
    }
    drawCmdSetSemiTrans(1, cmd);
}

static inline __attribute__((always_inline)) void evtDrawModelStrips(evtDrawModelWork_t *work, POLY_G4 *poly)
{
    s32 i, j, side;
    SVECTOR points[2][32];
    evtDrawModelXY_t screen[2][32];
    s32 glow = 0;
    s32 waveScale = 0;
    VECTOR scale = { 4096, 4096, 4096, 0 };

    for (i = 0; i < 2; i++) {
        evtDrawModelWorkE_t *strip = &work->bufB[i];
        s16 age = strip->state;
        s32 r, g, b;
        u32 depth;
        s32 wave;
        SVECTOR local = { 0, 0, 0, 0 };

        if (age == -1)
            continue;
        PushMatrix();
        switch (strip->buf) {
        case 0:
            switch ((s16)strip->bufC) {
            case 0:
                glow = evtDrawModelMin(age * 1024, 4096);
                scale.vx = scale.vy = scale.vz = glow;
                if (age < 8)
                    wave = rsin(evtDrawModelMin(age * 256, 1024)) * 0xD00 >> 12;
                else
                    wave = ((rsin(age < 33 ? age * 32 + 1024 : 2048) * 0x600) >> 12) + 0x700;
                waveScale = wave * 0xC00 >> 12;
                if ((s16)strip->state >= 40)
                    strip->bufC++;
                break;
            case 1:
                sndFadeOutNopFSet(&scale, 4096, 4096, 4096);
                glow = 4096;
                waveScale = 0x540;
                break;
            case 2:
                glow = age < 5 ? 4096 - age * 1024 : 0;
                sndFadeOutNopFSet(&scale, 4096, 4096, 4096);
                waveScale = 0x540;
                break;
            }
            break;
        case 1:
            glow = rsin(age < 17 ? age * 128 : 2048) >> 1;
            age = strip->state;
            scale.vx = scale.vy = scale.vz = evtDrawModelMin(age * 1024, 4096);
            if (age < 8)
                wave = rsin(evtDrawModelMin(age * 256, 1024)) * 0x1100 >> 12;
            else
                wave = ((rsin(age < 33 ? age * 32 + 1024 : 2048) * 0x600) >> 12) + 0xB00;
            waveScale = wave * 0xC00 >> 12;
            break;
        }
        strip->bufF = work->posX;
        strip->bufG = work->posY;
        strip->bufH = work->posZ;
        for (side = 0; side < 2; side++) {
            for (j = 0; j < 32; j++) {
                MATRIX rot = { { { 4096, 0, 0 }, { 0, 4096, 0 }, { 0, 0, 4096 } }, { 0, 0, 0 } };
                s32 width = (s16)strip->bufB;
                s32 radius = (s16)strip->value;
                SVECTOR *pos = &points[side][j];

                local.vz = radius + (width + radius + ((width * rsin(j * 1024 + (s16)strip->state * 87)) >> 12)) * side;
                if (side == 1) {
                    s32 wave = rsin((s16)strip->state * 51 + j * 580);
                    local.vz = ((u32)(local.vz * (waveScale + ((wave + 4096) >> 3))) >> 12) & 0x7F;
                }
                SetRotMatrixY(j * 128, &rot);
                ScaleMatrix(&rot, &scale);
                ApplyMatrixSV(&rot, &local, pos);
                pos->vz = ((pos->vz * 11) >> 2) + strip->bufH;
                pos->vx = ((pos->vx * 11) >> 2) + strip->bufF;
                pos->vy = ((pos->vy * 11) >> 2) + strip->bufG;
            }
        }
        PopMatrix();
        for (side = 0; side < 2; side++) {
            for (j = 0; j < 32; j++) {
                SVECTOR *pos = &points[side][j];
                gteRtpsMapClip(pos->vx, pos->vy, pos->vz);
                gte_stsxy(screen[side][j].xy);
            }
        }
        gteRtpsMapClip(strip->bufF, strip->bufG, strip->bufH);
        gte_stsz(&depth);
        r = (u8)(glow * strip->bufD >> 12);
        g = (u8)(glow * strip->valueB >> 12);
        b = (u8)(glow * strip->bufE >> 12);
        j = 0;
        do {
            s32 current = j % 32;
            s32 next = ++j % 32;
            evtDrawModelQuad(work, poly, depth + 0x104, &screen[0][current], &screen[0][next],
                             &screen[1][current], &screen[1][next], r, g, b, 1);
        } while (j != 32);
        strip->state += evtModelWork->newWork8CA30B4PC;
        if ((s16)strip->state >= 0x7000)
            strip->state = 0x1000;
        if (strip->buf == 0) {
            if ((u32)(s16)strip->bufC > 1 && (s16)strip->state >= 4)
                strip->state = -1;
        } else if (strip->buf == 1 && (s16)strip->state >= 16) {
            strip->state = -1;
        }
        evtModelWork->newWork8CA30B4P4 = poly;
    }
}

static inline __attribute__((always_inline)) void evtDrawModelRings(evtDrawModelWork_t *work, POLY_G4 *poly, const MATRIX *identity)
{
    s32 i, j, side;
    s32 glow = 0;
    s32 scaleX = 4096, scaleY = 4096, scaleZ = 4096;
    SVECTOR points[2][16];
    evtDrawModelXY_t screen[2][16];
    u32 depth[2][16];

    for (i = 0; i < 2; i++) {
        evtDrawModelRing_t *ring = &work->rings[i];
        s16 age = ring->age;
        s32 r, g, b;
        SVECTOR local = { 0, 0, 20, 0 };

        if (age == -1)
            continue;
        PushMatrix();
        switch (ring->mode) {
        case 0:
            switch (ring->phase) {
            case 0:
                glow = evtDrawModelMin(age * 1024, 4096);
                if (age < 8)
                    scaleY = rsin(evtDrawModelMin(age * 256, 1024)) * 2;
                else
                    scaleY = ((rsin(age < 33 ? age * 32 + 1024 : 2048) * 0x1700) >> 12) + 0x900;
                scaleX = scaleZ = evtDrawModelMin(ring->age * 1024, 4096);
                if (ring->age >= 40) {
                    ring->age = 0;
                    ring->phase++;
                }
                break;
            case 1:
                glow = scaleX = scaleZ = 4096;
                scaleY = 0x900;
                break;
            case 2:
                glow = age < 5 ? 4096 - age * 1024 : 0;
                scaleX = scaleZ = 4096;
                scaleY = 0x900;
                break;
            }
            break;
        case 1:
            glow = rsin(age < 17 ? age * 128 : 2048) >> 1;
            age = ring->age;
            if (age < 8)
                scaleY = rsin(evtDrawModelMin(age * 256, 1024)) * 2;
            else
                scaleY = ((rsin(age < 33 ? age * 32 + 1024 : 2048) * 0x1A00) >> 12) + 0x600;
            scaleX = scaleZ = evtDrawModelMin(ring->age * 1024, 4096);
            break;
        }
        ring->pos.vx = work->posX;
        ring->pos.vy = work->posY;
        ring->pos.vz = work->posZ;
        for (side = 0; side < 2; side++) {
            for (j = 0; j < 16; j++) {
                s32 angle = j * 256 & 0xFFF;
                MATRIX rot = *identity;
                SVECTOR *pos = &points[side][j];

                local.vy = -side * ring->height;
                rot.m[0][0] = rcosRaw(angle);
                rot.m[0][2] = rsinRaw(angle);
                rot.m[2][0] = -rsinRaw(angle);
                rot.m[2][2] = scaleZ * rcosRaw(angle) >> 12;
                rot.m[0][0] = rot.m[0][0] * scaleX >> 12;
                rot.m[1][1] = rot.m[1][1] * scaleY >> 12;
                ApplyMatrixSV(&rot, &local, pos);
                pos->vx = ((pos->vx * 11) >> 2) + ring->pos.vx;
                pos->vy = ((pos->vy * 11) >> 2) + ring->pos.vy;
                pos->vz = ((pos->vz * 11) >> 2) + ring->pos.vz;
            }
        }
        PopMatrix();
        for (side = 0; side < 2; side++) {
            for (j = 0; j < 16; j++) {
                SVECTOR *pos = &points[side][j];
                gteRtpsMapClip(pos->vx, pos->vy, pos->vz);
                gte_stsxy(screen[side][j].xy);
                gte_stsz(&depth[side][j]);
            }
        }
        r = (u8)(glow * ring->r >> 12);
        g = (u8)(glow * ring->g >> 12);
        b = (u8)(glow * ring->b >> 12);
        j = 0;
        do {
            s32 current = j % 16;
            s32 next = ++j % 16;
            evtDrawModelQuad(work, poly, depth[0][j - 1] + 0x100, &screen[0][current], &screen[0][next],
                             &screen[1][current], &screen[1][next], r, g, b, 0);
        } while (j != 16);
        ring->age += evtModelWork->newWork8CA30B4PC;
        if (ring->age >= 0x7000)
            ring->age = 0x1000;
        if (ring->mode == 0) {
            if ((u32)ring->phase > 1 && ring->age >= 4)
                ring->age = -1;
        } else if (ring->mode == 1 && ring->age >= 16) {
            ring->age = -1;
        }
    }
}

#endif

INCLUDE_ASM(fldGetMemberRecUpdate);
INCLUDE_ASM(fldCheckActRoll);
INCLUDE_ASM(fldRollPerNum);

void fldResetSpotlightIndex(void)
{
    fldSpotlightIndex = -1;
}

void fldDrawSpotlight(void)
{
    GuVertexCV16 quad[4];
    const fldSpotlightNode_t *node;
    const fldSpotlight_t *rec;
    s32 i;
    s32 opacity;
    u8 alpha;
    u32 tint;

    if (fldSpotlightIndex == -1)
        return;

    opacity = (fldSpotlightAlpha * 255) / 128;
    alpha = opacity < 256 ? (u8)opacity : 255;
    tint = (u32)alpha << 24;

    node = fldSpotlightNodes;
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
    } while (++node != fldSpotlightNodesEnd);

    rec = fldSpotlightRecs;
    for (i = 0; i != 16; i++, rec++) {
        if (rec->value != (u32)-1) {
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

INCLUDE_ASM(fldSpotlightSet);
INCLUDE_ASM(evtDrawModelProc);
INCLUDE_ASM(evtDrawModelProcB);
INCLUDE_ASM(evtDrawModelSet);

evtModelNode_t *evtDrawModelCalc(s16 id)
{
    evtModelNode_t *i;

    for (i = evtModelPool->head; i; i = i->next) {
        if (i->id == id)
            return i;
    }
    return NULL;
}

INCLUDE_ASM(fldFindModelAnim);

#ifdef NON_MATCHING
/* Inlined geometry loops, matrix initialization, and register scheduling (1725 words differ; 1642 vs 1731 words). */
s32 evtDrawModel(evtDrawModelWork_t *work)
{
    POLY_G4 *poly = evtModelWork->newWork8CA30B4P4;
    btlScratchBuf_t *scratch = btlGetScratchBuf(0);
    MATRIX *identity = &scratch->evtDrawModel.matrix;
    u32 depth;

    *identity = (MATRIX){ { { 4096, 0, 0 }, { 0, 4096, 0 }, { 0, 0, 4096 } }, { 0, 0, 0 } };
    SetDrawTPage(scratch, 0, 1, 0x20);
    PushMatrix();
    gteRtpsMapClip(0.0f, 0.0f, 0.0f);
    gte_stsz(&depth);
    switch (work->flag) {
    case 0:
        if (!(work->count & 3))
            evtDrawModelSpawnLine(work);
        if (work->count == 0) {
            if (!(work->flags & 0x20000)) {
                if (!(work->flags & 0x40000)) {
                    evtDrawModelSpawnStrip(work, 0x14, 0x20, 0xCF1F1F);
                    evtDrawModelSpawnStrip(work, 0x12, 0x10, 0xFFCFCF);
                    evtDrawModelSpawnRing(work, 0x48, 0x1F1F1F);
                    evtDrawModelSpawnRing(work, 0x20, 0xFFCFCF);
                }
            }
        }
        break;
    case 1:
        work->scale -= 256;
        if (work->scale <= 0) {
            work->flags = 0;
            return 0;
        }
        break;
    }
    evtDrawModelLines(work, poly);
    evtModelWork->newWork8CA30B4P4 = poly;
    evtDrawModelStrips(work, poly);
    poly = evtModelWork->newWork8CA30B4P4;
    evtDrawModelRings(work, poly, identity);
    evtModelWork->newWork8CA30B4P4 = poly;
    work->count += evtModelWork->newWork8CA30B4PC;
    PopMatrix();
    return 1;
}
#else
INCLUDE_ASM(evtDrawModel);
#endif

INCLUDE_ASM(evtDrawModelObj);
INCLUDE_ASM(evtModelPoolInit);
INCLUDE_ASM(evtModelPoolInitProc);

void evtModelPoolInitInit(s16 id, s16 x, s16 y, s16 z)
{
    evtModelPool_t *pool = evtModelPool;
    evtModelNode_t **tail = &pool->tail;
    evtModelNode_t *node;
    evtModelWork_t *work;
    evtDrawModelWork_t *rec;
    MATRIX *matrix;
    s32 i, count;
    u32 index;

    if (evtFindPoolNode(pool->head, id) != NULL) {
        return;
    }
    (*tail)->next = evtPoolAlloc(1, &pool->free, sizeof(evtModelNode_t));
    node = (*tail)->next;
    work = evtModelWork;
    rec = work->poolRecs;
    *tail = node;
    node->next = NULL;
    node = *tail;
    matrix = &node->matrix;
    evtInitPoolMatrix(node, node->scale, matrix->t);
    node->x = x;
    node->y = y;
    node->z = z;
    node->id = id;
    count = work->count;
    if (count > 0) {
        for (index = 0; (s32)index < count; index++, rec++) {
            if (!(rec->flags & 1)) {
                break;
            }
        }
    } else {
        index = 0;
    }
    rec->flags |= 1;
    rec->scale = 4096;
    rec->count = 0;
    rec->flag = 0;
    rec->nodeMatrix = matrix;
    rec->matrix = *matrix;
    i = 0;
    do {
        rec->buf[i].value = -1;
    } while (++i != 16);
    i = 0;
    do {
        rec->bufB[i].state = -1;
    } while (++i != 2);
    i = 0;
    do {
        rec->rings[i].age = -1;
    } while (++i != 2);
    node->recIndex = index;
    node->flags = 1;
}

INCLUDE_ASM(evtDrawModels);
