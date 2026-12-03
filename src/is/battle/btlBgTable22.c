#include "common.h"
#include "battle/btlBg.h"
#include "battle/btlBgTable22.h"
#include "battle/btlOrder.h"
#include "facility/fclPersona.h"
#include "field/fldAutoMap.h"
#include "field/fldQuest.h"
#include "gte/gteMatrix.h"
#include "quest/qstDraw.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"
#include "system/sysMain.h"

static inline s32 btlBgTable22Max(s32 a, s32 b)
{
    return a > b ? a : b;
}
static inline u32 btlBgTable22VertexColor(const btlBgTableDrawId22Vertex_t *v)
{
    u32 color = btlBgInitNopIdCalc(v->r, v->g, v->b, 0);
    return color ? color | 0xFF000000U : 0;
}

INCLUDE_ASM(btlBgTableProcId22);
INCLUDE_ASM(btlBgDrawNopIdDraw);

#ifdef NON_MATCHING
/* Loop layout, register allocation and split data labels (615 words differ; 598 vs 616 words) */
void btlBgTableDrawId22(void)
{
    MATRIX view;
    s32 color[39];
    btlBgTableDrawId22Scratch_t *scratch = &btlGetScratchBuf(0)->drawId22;
    s8 baseColor = btlBgTableDrawId22Value[0];
    btlBgTableDrawId22Prim_t *prim = btlBgWork->drawId22Prim;
    btlBgTableDrawId22Prim_t *pattern;
    btlBgTableDrawId22Layer_t *layer;
    btlDrawWork_t *draw;
    SVECTOR *ring;
    SVECTOR *shifted;
    s32 i, angle, j;
    s32 winding;
    u8 red = baseColor + 0x40;
    u8 green = baseColor + 0x18;
    u8 blue = baseColor + 0x24;

    btlDrawWork->clearR = red;
    btlDrawWork->value = red;
    btlDrawWork->clearG = green;
    btlDrawWork->bgGreen = green;
    btlDrawWork->clearB = blue;
    btlDrawWork->bgBlue = blue;
    draw = btlDrawWork;
    i = draw->flags;
    scratch->frameValue = draw->frameValues[i];
    scratch->sceneBuf = draw->sceneBufs[i] + 12;

    pattern = scratch->templates;
    for (i = 0; i != 5; i++, pattern++) {
        const u16 *uv = btlBgTableDrawId22BufB[i];
        btlGetScratchBufSetD(&pattern->setup);
        pattern->vertices[1].texture = 0xB4;
        pattern->vertices[0].texture = 0x7E00;
        pattern->vertices[0].u = uv[0];
        pattern->vertices[0].v = (u8)uv[1] - 0x80;
        pattern->vertices[1].u = (u8)uv[0] + 0x20;
        pattern->vertices[1].v = (u8)uv[1] - 0x80;
        pattern->vertices[2].u = uv[0];
        pattern->vertices[2].v = (u8)uv[1] - 0x60;
        pattern->vertices[3].u = (u8)uv[0] + 0x20;
        pattern->vertices[3].v = (u8)uv[1] - 0x60;
    }

    scratch->sample.vy = -12;
    scratch->initial.basis[4] = 0x1000;
    scratch->initial.basis[0] = 0x1000;
    scratch->initial.basis[1] = 0;
    scratch->initial.basis[2] = 0x1000;
    scratch->initial.basis[3] = 0;
    scratch->initial.translation[0] = 0;
    scratch->sample.vz = 0x120;
    scratch->initial.translation[2] = 0;
    scratch->initial.translation[1] = 0;
    scratch->sample.vx = 0;
    /* Build two rings; the last position of each closes the strip. */
    ring = scratch->ring;
    shifted = scratch->shiftedRing;
    ReadRotMatrix(&view);
    view.t[2] = 0x400;
    view.t[1] = 0;
    view.t[0] = 0;
    PushMatrix();
    angle = 0;
    do {
        scratch->rotation = scratch->initial;
        SetRotMatrixY(angle, &scratch->rotation.matrix);
        angle += 107;
        ApplyMatrixSV(&scratch->rotation.matrix, &scratch->sample, ring);
        shifted->vx = ring->vx;
        shifted->vy = ring->vy + 24;
        shifted->vz = ring->vz;
        ring++;
        shifted++;
    } while (angle != 38 * 107);
    *ring = scratch->ring[0];
    *shifted = scratch->shiftedRing[0];

    layer = btlBgTableDrawId22BufC;
    for (i = 0; i != 3; i++, layer++) {
        s16 step = btlBgTableDrawId22Buf[i * 2];
        layer->transform = scratch->initial;
        layer->angles.vx += step;
        layer->angles.vz += step;
        layer->angles.vy += step >> 1;
        gteLoadRotMatrix(&layer->angles, &layer->transform.matrix);
        gteSetPrimBlendProc(&view, &layer->transform.matrix, &layer->transform.matrix);
    }

    layer = btlBgTableDrawId22BufC;
    for (j = 0; j != 3; j++, layer++) {
        btlBgTableDrawId22Prim_t *out;
        s32 *c = color;
        s32 phase;

        do {
            *c++ = 0;
        } while (c != color + 39);
        phase = (layer->phase + 0x20) & 0xFFF;
        layer->phase = phase;
        c = color;
        angle = 0;
        do {
            s32 delta = (angle & 0xFFF) - phase;
            s32 intensity = 0x60000;
            s32 distance = btlBgTable22Max(delta, -delta);
            if (delta != 0)
                intensity = 0x60000 / distance;
            *c += intensity < 0x1000 ? intensity : 0x1000;
            c++;
            angle += 107;
        } while (angle != 39 * 107);
        c = color;
        do {
            s32 level = (((*c / 3) * 239) >> 12) + 16;
            *c++ = level | (level << 8) | (level << 16);
        } while (c != color + 38);
        color[38] = color[0];

        gte_SetRotMatrix(&layer->transform.matrix);
        gte_SetTransMatrix(&layer->transform.matrix);
        ring = scratch->rings;
        for (i = 0; i != 78; i += 3) {
            gte_ldv3c(ring);
            ring += 3;
            gte_rtpt();
            gte_stsz3(&scratch->depth[i], &scratch->depth[i + 1], &scratch->depth[i + 2]);
            gte_stsxy3c(&scratch->xyHalfwords[2 * i]);
        }

        /* Build the quads left to right, then submit in texture order. */
        out = prim;
        for (i = 0; i != 38; i++, out++) {
            *out = scratch->templates[i % 5];
            out->vertices[0].xy = scratch->xy[i];
            out->vertices[1].xy = scratch->xy[i + 1];
            out->vertices[2].xy = scratch->xy[i + 39];
            out->vertices[3].xy = scratch->xy[i + 40];
        }
        for (i = 1; i != 6; i++) {
            s32 k = i - 1;
            btlBgTableDrawId22Prim_t *poly = &prim[k];
            s32 *depth0 = &scratch->depth[k];
            s32 *depth1 = &scratch->depth[i];
            s32 *depth2 = &scratch->depth[i + 1];
            s32 *depth3 = &scratch->depth[i + 2];
            do {
                s32 layerIndex, farDepth;
                s32 leftColor, rightColor;
                drawCmd_t *cmd;
                GuVertexTCV16 *v0, *v1, *v2, *v3;
                btlBgTableDrawId22Vertex_t *vertices = poly->vertices;

                gte_ldsxy0(vertices[0].sxy);
                gte_ldsxy1(vertices[1].sxy);
                gte_ldsxy2(vertices[2].sxy);
                gte_nclip();
                leftColor = color[k];
                vertices[0].rgb = leftColor | 0x3C000000;
                rightColor = color[k + 1];
                vertices[2].rgb = leftColor;
                vertices[3].rgb = rightColor;
                vertices[1].rgb = rightColor;
                gte_stopz(&winding);
                farDepth = btlBgTable22Max(btlBgTable22Max(*depth3, *depth1),
                                          btlBgTable22Max(*depth2, *depth0));
                vertices[1].texture = winding < 0 ? 0xF4 : 0xB4;
                if (winding < 0)
                    layerIndex = farDepth / 4 + 0x80;
                else
                    layerIndex = btlBgInitWorkCalc();

                cmd = drawCmdAlloc(layerIndex);
                cmd->layer = layerIndex;
                cmd->type = (vertices[1].texture & 0x1F) + 0xF2;
                cmd->flags = 1;
                cmd->color = 0xFFFFFFFFU;
                v0 = &cmd->vtx.tcv[0];
                v1 = &cmd->vtx.tcv[1];
                v2 = &cmd->vtx.tcv[2];
                v3 = &cmd->vtx.tcv[3];
                k += 5;
                depth0 += 5;
                depth1 += 5;
                depth2 += 5;
                depth3 += 5;

                v0->u = vertices[0].u;
                v0->v = vertices[0].v - 0x80;
                v1->u = vertices[1].u;
                v1->v = vertices[1].v - 0x80;
                v2->u = vertices[2].u;
                v2->v = vertices[2].v - 0x80;
                v3->u = vertices[3].u;
                v3->v = vertices[3].v - 0x80;
                v0->x = vertices[0].sxy[0];
                v0->z = 0;
                v0->y = vertices[0].sxy[1];
                v1->x = vertices[1].sxy[0];
                v1->z = 0;
                v1->y = vertices[1].sxy[1];
                v2->x = vertices[2].sxy[0];
                v2->z = 0;
                v2->y = vertices[2].sxy[1];
                v3->x = vertices[3].sxy[0];
                v3->z = 0;
                v3->y = vertices[3].sxy[1];
                v0->color = btlBgTable22VertexColor(&vertices[0]);
                v1->color = btlBgTable22VertexColor(&vertices[1]);
                v2->color = btlBgTable22VertexColor(&vertices[2]);
                v3->color = btlBgTable22VertexColor(&vertices[3]);
                poly += 5;
            } while (k < 38);
        }
        prim = out;
    }
    btlBgWork->drawId22Prim = prim;
    btlBgDrawNopIdDraw(&view);
    PopMatrix();
}
#else
INCLUDE_ASM(btlBgTableDrawId22);
#endif

void btlBgDrawNopId23(void)
{
}

void btlBgDrawNopId24(void)
{
}
