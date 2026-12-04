#include "common.h"
#include "battle/btlBg.h"
#include "battle/btlBgTable22.h"
#include "battle/btlCamera.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/btlText.h"
#include "battle/frmForm.h"
#include "casino/bngBingo.h"
#include "contact/emtEmotion.h"
#include "debug/dbgHit.h"
#include "dungeon/cmbMap.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcField01.h"
#include "effect/efcGry.h"
#include "effect/efcHolyArk.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcStagnantAir.h"
#include "effect/efcSummonGuards.h"
#include "effect/efcUnderDrill.h"
#include "event/evtModel.h"
#include "facility/fclPersona.h"
#include "field/fldAutoMap.h"
#include "field/fldGroup.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "gte/gteMatrix.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/mmpAnalyzeMember.h"
#include "quest/qstEditor.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysMain.h"

typedef union {
    MATRIX matrix;
    s32 basis[5];
} btlEffectFT4Matrix_t;
static inline void btlResetEffectTransform(s32 *basis, s32 *offDiagonal, s32 *translation)
{
    basis[0] = 4096;
    basis[1] = 0;
    basis[2] = 4096;
    *offDiagonal = 0;
    basis[4] = 4096;
    translation[0] = 0;
    translation[1] = 0;
    translation[2] = 0;
}

static inline __attribute__((always_inline)) s32 btlTransformFT4Vertex(
    SVECTOR *vertex, s32 mode, MATRIX *transform, btlEffectFT4Matrix_t *translate, MATRIX *result)
{
    if (mode == 2) {
        vertex->vx = (vertex->vx * 23) >> 3;
        vertex->vy = (vertex->vy * 23) >> 3;
        vertex->vz = (vertex->vz * 23) >> 3;
    }
    if (transform != NULL) {
        translate->matrix.t[0] = vertex->vx;
        translate->matrix.t[1] = vertex->vy;
        translate->matrix.t[2] = vertex->vz;
        translate->basis[0] = 4096;
        translate->basis[1] = 0;
        translate->basis[2] = 4096;
        translate->basis[3] = 0;
        translate->basis[4] = 4096;
        gteSetPrimBlendProc(transform, &translate->matrix, result);
        vertex->vx = result->t[0];
        vertex->vy = result->t[1];
        vertex->vz = result->t[2];
        mode = btlProjMode;
    }
    return mode;
}

static inline __attribute__((always_inline)) void btlShadeGT4Vertex(
    btlEffectDrawRgb_t *rgb, const btlEffectDrawRgb_t *source, btlEffectPolyScratch_t *work)
{
    rgb->r = (source->r * work->shadeR) >> 12;
    rgb->g = (source->g * work->shadeG) >> 12;
    rgb->b = (source->b * work->shadeB) >> 12;
}

static inline s32 btlGT4Max(s32 a, s32 b)
{
    return a > b ? a : b;
}

#define BTL_GT4_TEXCOORD(n)                                   \
    cmd->vtx.tcv[n].u = poly->vertex[n].uv.u;                  \
    cmd->vtx.tcv[n].v = poly->vertex[n].uv.v
#define BTL_GT4_POSITION(n)                                   \
    cmd->vtx.tcv[n].x = poly->vertex[n].xy.axis[0];            \
    cmd->vtx.tcv[n].y = poly->vertex[n].xy.axis[1]
#define BTL_GT4_COLOR(n)                                        \
    color = btlBgInitNopIdCalc(poly->vertex[n].rgb.r,            \
                              poly->vertex[n].rgb.g,            \
                              poly->vertex[n].rgb.b, 0);        \
    cmd->vtx.tcv[n].color = color ? color | 0xFF000000 : 0
#define BTL_GT4_RAW_COLOR(n)                                  \
    color = poly->vertex[n].rgb.r |                            \
            (poly->vertex[n].rgb.g << 8) |                     \
            (poly->vertex[n].rgb.b << 16);                     \
    cmd->vtx.tcv[n].color = color ? color | 0xFF000000 : 0

static inline __attribute__((always_inline)) void btlDrawProjectedGT4(const btlEffectDrawGT4_t *poly, s32 layer)
{
    drawCmd_t *cmd = drawCmdAlloc(layer);
    s32 type;
    u32 color;

    cmd->layer = layer;
    cmd->color = -1;
    cmd->flags = 1;
    BTL_GT4_TEXCOORD(0);
    BTL_GT4_TEXCOORD(1);
    BTL_GT4_TEXCOORD(2);
    BTL_GT4_TEXCOORD(3);
    if (btlProjMode != 1) {
        type = (poly->poly.tpage & 31) + 0xF2;
        if (poly->poly.code & 2) {
            drawCmdSetSemiTrans((poly->poly.tpage >> 5) & 3, cmd);
        }
    } else {
        cmd->flags = 0x48;
        if (poly->poly.code & 2) {
            drawCmdSetSemiTrans((poly->poly.tpage >> 5) & 3, cmd);
        }
        type = -0x50;
    }
    cmd->type = type;
    BTL_GT4_POSITION(0);
    BTL_GT4_POSITION(1);
    BTL_GT4_POSITION(2);
    BTL_GT4_POSITION(3);
    BTL_GT4_COLOR(0);
    BTL_GT4_COLOR(1);
    BTL_GT4_COLOR(2);
    BTL_GT4_COLOR(3);
}

static inline __attribute__((always_inline)) void btlDrawClippedGT4(const btlEffectDrawGT4_t *poly, s32 layer)
{
    drawCmd_t *cmd = drawCmdAlloc(layer);
    s32 type;
    u32 color;

    cmd->layer = layer;
    cmd->color = -1;
    cmd->flags = 1;
    BTL_GT4_TEXCOORD(0);
    BTL_GT4_TEXCOORD(1);
    BTL_GT4_TEXCOORD(2);
    BTL_GT4_TEXCOORD(3);
    if (btlProjMode == 0) {
        type = (poly->poly.tpage & 31) + 0xF2;
    } else {
        cmd->flags = 0x48;
        type = -0x50;
    }
    cmd->type = type;
    BTL_GT4_POSITION(0);
    BTL_GT4_POSITION(1);
    BTL_GT4_POSITION(2);
    BTL_GT4_POSITION(3);
    BTL_GT4_RAW_COLOR(0);
    BTL_GT4_RAW_COLOR(1);
    BTL_GT4_RAW_COLOR(2);
    BTL_GT4_RAW_COLOR(3);
    cmd->blend_src = 6;
}

static inline __attribute__((always_inline)) s32 btlTransformGT4Vertex(
    SVECTOR *vertex, s32 projMode, MATRIX *transform)
{
    if (projMode == 2) {
        vertex->vx = (vertex->vx * 23) >> 3;
        vertex->vy = (vertex->vy * 23) >> 3;
        vertex->vz = (vertex->vz * 23) >> 3;
    }
    if (transform != NULL) {
        MATRIX translate;
        MATRIX result;
        translate.m[0][0] = 4096;
        translate.m[0][1] = 0;
        translate.m[0][2] = 0;
        translate.m[1][0] = 0;
        translate.m[1][1] = 4096;
        translate.m[1][2] = 0;
        translate.m[2][0] = 0;
        translate.m[2][1] = 0;
        translate.m[2][2] = 4096;
        translate.t[0] = vertex->vx;
        translate.t[1] = vertex->vy;
        translate.t[2] = vertex->vz;
        gteSetPrimBlendProc(transform, &translate, &result);
        vertex->vx = result.t[0];
        vertex->vy = result.t[1];
        vertex->vz = result.t[2];
        projMode = btlProjMode;
    }
    return projMode;
}

#define BTL_GT4_SHADE_CLIPPED(n)                                         \
    result->vertex[n].rgb.r = (poly->vertex[n].rgb.r * prim->gt4Alpha[n]) >> 12; \
    result->vertex[n].rgb.g = (poly->vertex[n].rgb.g * prim->gt4Alpha[n]) >> 12; \
    result->vertex[n].rgb.b = (poly->vertex[n].rgb.b * prim->gt4Alpha[n]) >> 12

static inline __attribute__((always_inline)) btlEffectNodeMatrix_t *
btlFindEffectMatrix(btlEffectNodeMatrix_t *node, s16 count, s16 owner, s16 key)
{
    s16 i = 0;

    if (key == -1) {
        for (; i < count; i++, node++) {
            if (node->bufIndex == owner) {
                break;
            }
        }
    } else {
        for (; i < count; i++, node++) {
            if (node->bufIndex == owner && node->value == key) {
                break;
            }
        }
    }
    return i == count ? (btlEffectNodeMatrix_t *)-1 : node;
}
/* A 0x61 resource is a directory of blocks with file-relative offsets. */
static inline __attribute__((always_inline)) btlEffectBlock_t *
btlGetEffectBlock(btlCalcEffectNodeMatricesWorkC_t *file, s16 index)
{
    return (btlEffectBlock_t *)((u8 *)file + file->directory[index].offset);
}
static inline __attribute__((always_inline)) u32
btlGetEffectFormat(btlInitEffectTableWork_t *effect)
{
    btlCalcEffectNodeMatricesWorkC_t *file = effect->effectNodeMatricesPtrB;
    u32 header = file->buf;

    if ((header & 0xFF) == 0x61) {
        header = btlGetEffectBlock(file, effect->effectNodeMatricesValueE)->commands[0].word;
    }
    return (header >> 8) & 0xFF;
}
static inline __attribute__((always_inline)) s16
btlFindFreeEffectMatrixKey(btlEffectNodeMatrix_t *nodes, s16 count, s16 owner)
{
    s16 key;

    for (key = 0x1000; key < 0x1100; key++) {
        if (btlFindEffectMatrix(nodes, count, owner, key) == (btlEffectNodeMatrix_t *)-1) {
            break;
        }
    }
    return key;
}

static inline s32 btlClampGroundUV(s32 coord)
{
    if (coord < 0) {
        return 0;
    }
    return coord < 63 ? coord : 63;
}
static inline __attribute__((always_inline)) void btlDrawEffectGround(
    btlSprObj_t *mesh, btlEffectGroundScratch_t *work, drawCmdWork_t *dst)
{
    SVECTOR angle;
    s32 camX, camY, camZ;
    s32 xStep, zStep;
    s32 xLo, xHi, zLo, zHi;
    s32 xWave, zWave;
    s32 triangles;
    s32 i, j;
    const SVECTOR *input;

    btlDrawEffectNodesValueB = sysTaskFrameCount & 4095;
    xWave = btlDrawEffectNodesValueB * 13;
    zWave = btlDrawEffectNodesValueB * 8;
    work->view = *btlGetViewMatrix();
    memset(&work->rotation, 0, sizeof(work->rotation));
    work->rotation.m[0][0] = 4096;
    work->rotation.m[1][1] = 4096;
    work->rotation.m[2][2] = 4096;
    angle.vx = 0;
    angle.vy = (btlDrawEffectNodesValueB * 3) & 4095;
    angle.vz = 0;
    gteLoadRotMatrix(&angle, &work->rotation);
    work->projH = gteGetH();
    ReadGeomOffset(&work->geomOffset[0], &work->geomOffset[1]);
    if (btlBgInitNopIdGetB()) {
        sndFadeOutNopFSet(work->camOffsetWords, 0, 0, 0);
        camX = 0;
        camY = 0;
        camZ = 0;
    } else {
        btlDrawEffectNodesSetB(&work->camOffset);
        camX = btlCameraWork->targetX + work->camOffset.vx;
        camY = btlCameraWork->posY + work->camOffset.vy;
        camZ = btlCameraWork->posZ + work->camOffset.vz;
    }
    SetRotMatrix(&work->view);
    SetTransMatrix(&work->view);

    xStep = camX < 0 ? -576 : 576;
    zStep = camZ < 0 ? -576 : 576;
    xLo = camX - (xStep >> 1);
    zLo = camZ - (zStep >> 1);
    xHi = 65536;
    zHi = 65536;
    if (xStep < 0) {
        xHi = xLo;
        xLo = -65536;
    }
    if (zStep < 0) {
        zHi = zLo;
        zLo = -65536;
    }
    triangles = (mesh->value + 2) / 3;
    input = mesh->groundVertices;
    for (i = 0; i < triangles; i++) {
        s32 visible = 0;

        for (j = 0; j < 3; j++, input++) {
            SVECTOR *vertex = &work->vertices[j];
            s32 dx, dz, radiusSq, radius;

            vertex->vx = input->vx;
            vertex->vy = input->vy;
            vertex->vz = input->vz;
            if (vertex->vx < xLo || vertex->vx > xHi) {
                vertex->vx += xStep;
            }
            if (vertex->vz < zLo || vertex->vz > zHi) {
                vertex->vz += zStep;
            }
            dz = vertex->vz - camZ;
            work->rotated.vz = dz;
            dx = vertex->vx - camX;
            radiusSq = dx * dx + dz * dz;
            work->rotated.vx = dx;
            work->rotated.vy = vertex->vy - camY;
            radius = (s32)((u32)radiusSq << 12) / 68644;
            work->deltaX[j] = dx;
            work->deltaZ[j] = dz;
            if ((u32)(radiusSq - 0x6184) <= 0xAAA0) {
                s32 amplitude = ((radiusSq < 0x6184 ? 4 : 7) * radius) >> 12;
                vertex->vx += (amplitude * rsin(xWave + vertex->vx * 69)) >> 12;
                vertex->vz += (amplitude * rsin(zWave + vertex->vz * 51)) >> 12;
            }
            vertex->vx -= work->camOffset.vx;
            vertex->vz -= work->camOffset.vz;
            visible += radiusSq <= 0x18124;
            vertex->vy = input->vy + ((rsin(radius >> 2) * 7) >> 12);
        }
        if (!visible) {
            for (j = 0; j < 3; j++, dst++) {
                dst->flags = 0;
            }
            continue;
        }

        gte_ldv3c(work->vertices);
        gte_rtpt();
        work->projected[2].camOffZ = 4096;
        work->projected[1].camOffZ = 4096;
        work->projected[0].camOffZ = 4096;
        work->projected[2].flags = 0;
        work->projected[1].flags = 0;
        work->projected[0].flags = 0;
        gte_stsxy0(work->projected[0].xy);
        gte_stsxy1(work->projected[1].xy);
        gte_stsxy2(work->projected[2].xy);
        gte_stsz3(&work->depth[0], &work->depth[1], &work->depth[2]);
        gte_SetRotMatrix(&work->rotation);
        gte_SetTransMatrix(&work->rotation);
        for (j = 0; j < 3; j++, dst++) {
            drawCmdWork_t *projected = &work->projected[j];
            s32 dx = work->deltaX[j];
            s32 dz = work->deltaZ[j];
            s32 radiusSq = dx * dx + dz * dz;

            projected->valueC = work->depth[j] >> 2;
            projected->flags = radiusSq <= 68644;
            if (radiusSq > 0x8163) {
                s32 d = radiusSq < 68644 ? radiusSq : 68644;
                s32 absX = dx > -dx ? dx : -dx;
                s32 absZ = dz > -dz ? dz : -dz;
                s32 longest = absZ >= absX ? dz : dx;
                s32 scale = 4096;
                s32 fade, u, v;

                projected->camOffZ = 4096 - (((d - 0x8164) << 12) / 35520);
                if (longest != 0) {
                    scale = 0x1000000 / (longest > -longest ? longest : -longest);
                }
                work->vertices[0].vx = (scale * dx) >> 12;
                work->vertices[0].vz = (scale * dz) >> 12;
                gte_ldv0(&work->vertices[0]);
                gte_rt();
                projected->flags |= 6;
                if (projected->xy[1] >= 121) {
                    projected->flags &= ~4;
                }
                dst->valueB = projected->valueB;
                dst->flags = projected->flags;
                dst->camOffZ = projected->camOffZ;
                fade = 4096 - projected->camOffZ;
                dst->valueC = projected->valueC;
                gte_stlvnl(&work->rotated);
                u = btlClampGroundUV(((fade * work->rotated.vx) >> 19) + 32);
                v = btlClampGroundUV(((fade * work->rotated.vz) >> 19) + 32);
                projected->valueD = u | (v << 8);
                dst->valueD = projected->valueD;
            } else {
                dst->flags = projected->flags;
                dst->valueB = projected->valueB;
                dst->camOffZ = projected->camOffZ;
                dst->valueC = projected->valueC;
                dst->valueD = 0x2020;
            }
        }
        gte_SetRotMatrix(&work->view);
        gte_SetTransMatrix(&work->view);
    }
}
static inline __attribute__((always_inline)) void btlInitPrimScratch(
    btlEffectPolyScratch_t *work, btlSprObj_t *mesh, btlEffectPackedPrims_t *commands,
    btlEffectDrawPrims_t *prims, s32 *layerOverride, s32 layer,
    btlInitEffectTableWork_t *effect, MATRIX *transform, s32 red, s32 green, s32 blue)
{
    work->vertices = mesh->groundVertices;
    work->vertexCount = mesh->value;
    work->valueB = mesh->valueB;
    work->valueC = mesh->valueC;
    work->commandBase = mesh->commands;
    work->commandCount = mesh->commandCount;
    work->valueE = mesh->valueE;
    work->prims = prims;
    work->commands = commands;
    work->layerOverride = layerOverride;
    work->layer = layer;
    work->shadeR = red;
    work->shadeG = green;
    work->shadeB = blue;
    work->transform = transform;
    work->cull = effect->flagsB & 0x200;
    work->depthToLayer = btlEffectNodeDrawFuncs[(effect->flagsB >> 7) & 3];
}
static inline __attribute__((always_inline)) void btlTransformPrimVertex(
    SVECTOR *vertex, s32 projMode, MATRIX *transform)
{
    if (projMode == 2) {
        vertex->vx = (vertex->vx * 23) >> 3;
        vertex->vy = (vertex->vy * 23) >> 3;
        vertex->vz = (vertex->vz * 23) >> 3;
    }
    if (transform != NULL) {
        MATRIX translate;
        MATRIX result;

        translate.m[0][0] = 4096;
        translate.m[0][1] = 0;
        translate.m[0][2] = 0;
        translate.m[1][0] = 0;
        translate.m[1][1] = 4096;
        translate.m[1][2] = 0;
        translate.m[2][0] = 0;
        translate.m[2][1] = 0;
        translate.m[2][2] = 4096;
        translate.t[0] = vertex->vx;
        translate.t[1] = vertex->vy;
        translate.t[2] = vertex->vz;
        gteSetPrimBlendProc(transform, &translate, &result);
        vertex->vx = result.t[0];
        vertex->vy = result.t[1];
        vertex->vz = result.t[2];
    }
}
static inline __attribute__((always_inline)) u32 btlEffectPrimColor(u8 r, u8 g, u8 b)
{
    u32 result = btlBgInitNopIdCalc(r, g, b, 0);
    return result ? result | 0xFF000000 : 0;
}
static inline __attribute__((always_inline)) void btlDrawEffectPrimGT3(
    const POLY_GT3 *poly, s32 depthLayer, s32 *layerOverride)
{
    u32 color = btlBgInitNopIdCalc(poly->r0, poly->g0, poly->b0, 255);
    u32 layer = *layerOverride;
    drawCmd_t *cmd;
    s32 type;

    if (!layer) {
        layer = depthLayer;
    }
    cmd = drawCmdAlloc(layer);
    cmd->vertex_count = 3;
    cmd->layer = layer;
    cmd->color = color;
    cmd->flags = 1;
    cmd->vtx.tcv[0].u = poly->u0;
    cmd->vtx.tcv[0].v = poly->v0;
    cmd->vtx.tcv[1].u = poly->u1;
    cmd->vtx.tcv[1].v = poly->v1;
    cmd->vtx.tcv[2].u = poly->u2;
    cmd->vtx.tcv[2].v = poly->v2;
    if (btlProjMode != 1) {
        type = (poly->tpage & 31) + 0xF2;
        if (poly->code & 2) {
            drawCmdSetSemiTrans((poly->tpage >> 5) & 3, cmd);
        }
    } else {
        cmd->flags = 0x48;
        if (poly->code & 2) {
            drawCmdSetSemiTrans((poly->tpage >> 5) & 3, cmd);
        }
        type = -0x50;
    }
    cmd->type = type;
    cmd->vtx.tcv[0].x = poly->x0;
    cmd->vtx.tcv[0].y = poly->y0;
    cmd->vtx.tcv[1].x = poly->x1;
    cmd->vtx.tcv[1].y = poly->y1;
    cmd->vtx.tcv[2].x = poly->x2;
    cmd->vtx.tcv[2].y = poly->y2;
    cmd->vtx.tcv[0].color = btlEffectPrimColor(poly->r0, poly->g0, poly->b0);
    cmd->vtx.tcv[1].color = btlEffectPrimColor(poly->r1, poly->g1, poly->b1);
    cmd->vtx.tcv[2].color = btlEffectPrimColor(poly->r2, poly->g2, poly->b2);
}
static inline __attribute__((always_inline)) void btlDrawEffectPrimOverlay(
    const POLY_GT3 *poly, s32 *layerOverride)
{
    u32 color = btlBgInitNopIdCalc(poly->r0, poly->g0, poly->b0, 255);
    u32 layer = *layerOverride;
    drawCmd_t *cmd = drawCmdAlloc(layer);
    s32 type;

    cmd->layer = layer;
    cmd->vertex_count = 3;
    cmd->color = color;
    cmd->flags = 1;
    cmd->vtx.tcv[0].u = poly->u2;
    cmd->vtx.tcv[0].v = poly->v2;
    cmd->vtx.tcv[1].u = poly->u0;
    cmd->vtx.tcv[1].v = poly->v0;
    cmd->vtx.tcv[2].u = poly->u1;
    cmd->vtx.tcv[2].v = poly->v1;
    if (btlProjMode == 0) {
        type = (poly->tpage & 31) + 0xF2;
        if (poly->code & 2) {
            drawCmdSetSemiTrans((poly->tpage >> 5) & 3, cmd);
        }
    } else {
        cmd->flags = 0x48;
        if (poly->code & 2) {
            drawCmdSetSemiTrans((poly->tpage >> 5) & 3, cmd);
        }
        type = -0x50;
    }
    cmd->type = type;
    cmd->vtx.tcv[0].x = poly->x2;
    cmd->vtx.tcv[0].y = poly->y2;
    cmd->vtx.tcv[1].x = poly->x0;
    cmd->vtx.tcv[1].y = poly->y0;
    cmd->vtx.tcv[2].x = poly->x1;
    cmd->vtx.tcv[2].y = poly->y1;
    cmd->vtx.tcv[0].color = btlEffectPrimColor(poly->r2, poly->g2, poly->b2);
    cmd->vtx.tcv[1].color = btlEffectPrimColor(poly->r0, poly->g0, poly->b0);
    cmd->vtx.tcv[2].color = btlEffectPrimColor(poly->r1, poly->g1, poly->b1);
}
static inline __attribute__((always_inline)) void btlProjectEffectGT3(void)
{
    btlEffectPolyScratch_t *work = &btlGetScratchBuf(0)->effectPoly;
    btlEffectPackedGT3_t *packets = &work->commands->gt3;
    SVECTOR *vertices = work->vertices;
    s32 count = packets->header.count;
    btlEffectDrawGT3_t *output = &work->prims->gt3;
    btlEffectDrawGT3_t *tmp = &btlGetScratchBuf(0)->effectPoly.triangle;
    s32 i;

    for (i = 0; i < count; ++i, ++packets) {
        s32 projMode;
        u32 depth;
        s32 area;

        gte_ldv0(&vertices[packets->index[0]]);
        gte_ldv1(&vertices[packets->index[1]]);
        gte_ldv2(&vertices[packets->index[2]]);
        projMode = btlProjMode;
        btlTransformPrimVertex(&gteV0, projMode, work->transform);
        btlTransformPrimVertex(&gteV1, projMode, work->transform);
        btlTransformPrimVertex(&gteV2, projMode, work->transform);
        if (projMode != 2) {
            gte_rtpt();
        } else {
            gteRtptMap();
        }
        tmp->vertex[0].uv = packets->uv[0];
        tmp->vertex[1].uv = packets->uv[1];
        tmp->vertex[2].uv = packets->uv[2];
        tmp->poly.r0 = packets->rgb[0].r * work->shadeR >> 12;
        tmp->poly.g0 = packets->rgb[0].g * work->shadeG >> 12;
        tmp->poly.b0 = packets->rgb[0].b * work->shadeB >> 12;
        tmp->poly.r1 = packets->rgb[1].r * work->shadeR >> 12;
        tmp->poly.g1 = packets->rgb[1].g * work->shadeG >> 12;
        tmp->poly.b1 = packets->rgb[1].b * work->shadeB >> 12;
        gte_stsxy3_gt3(&tmp->poly);
        gte_stsz(&depth);
        gte_nclip();
        tmp->poly.r2 = packets->rgb[2].r * work->shadeR >> 12;
        tmp->poly.g2 = packets->rgb[2].g * work->shadeG >> 12;
        tmp->poly.b2 = packets->rgb[2].b * work->shadeB >> 12;
        gte_stopz(&area);
        if (!work->cull || area >= 0) {
            s32 depthLayer;

            tmp->tag = 0x09000000;
            tmp->poly.tpage = packets->uv[1].page;
            tmp->poly.clut = packets->uv[0].page;
            tmp->poly.code = (packets->header.code & 2) | 0x34;
            *output = *tmp;
            depthLayer = btlProjMode != 2 ? (s32)depth / 4 + 0x100 : depth + 0x100;
            btlDrawEffectPrimGT3(&output->poly, depthLayer, work->layerOverride);
            output++;
        }
    }
    work->count = i;
    work->prims = (btlEffectDrawPrims_t *)output;
    work->commands = (btlEffectPackedPrims_t *)packets;
}
static inline __attribute__((always_inline)) void btlProjectGroundGT3(void)
{
    btlEffectPolyScratch_t *work = &btlGetScratchBuf(0)->effectPoly;
    btlEffectPackedGT3_t *packets = &work->commands->gt3;
    btlEffectDrawPrims_t *output = work->prims;
    s32 count = packets->header.count;
    btlEffectPolyScratch_t *scratch = &btlGetScratchBuf(0)->effectPoly;
    drawCmdWork_t *projected = drawCmdWork;
    btlEffectDrawGT3_t *tmp = &scratch->triangle;
    s32 i;

    SetDrawTPage(scratch->drawPage, 0, 1, 0x40);
    scratch->normalRgb[0].code = 0x34;
    scratch->overlayRgb[0].code = 0x32;
    btlDrawEffectNodesSet(&scratch->overlay.setup);
    btlGetScratchBufNopESet(&scratch->overlay.semiTrans, 1);
    sndFadeOutNopD(&scratch->overlay, 1);
    scratch->overlay.poly.tpage = 0x54;
    scratch->overlay.poly.clut = 0x3E10;

    for (i = 0; i < count; ++i, ++packets) {
        s32 visible = 0;
        s32 fade = 0;
        s32 addOverlay = 0;
        s32 area;
        s32 j;

        for (j = 0; j < 3; j++) {
            drawCmdWork_t *p = &projected[packets->index[j]];

            scratch->overlayUV[j][0] = (u8)p->valueD;
            visible += p->flags & 1;
            scratch->overlayUV[j][1] = p->valueD >> 8;
            tmp->vertex[j].xy.word = p->valueB;
            tmp->vertex[j].rgb = packets->rgb[j];
            scratch->alpha[j] = p->camOffZ;
            if (p->flags & 2) {
                u8 shade = (p->camOffZ * 255) >> 12;
                fade++;
                addOverlay++;
                scratch->overlayRgb[j].r = shade;
                scratch->overlayRgb[j].b = shade;
                scratch->overlayRgb[j].g = shade;
            } else {
                scratch->normalRgb[j].word = 0x34808080;
                scratch->overlayRgb[j].word = 0x32FFFFFF;
            }
            if (!(p->flags & 4)) {
                addOverlay = 0;
            }
        }
        if (!visible) {
            continue;
        }

        /* This path passes the packed XY words as the GTE load addresses. */
        gte_ldsxy0(tmp->vertex[0].xy.ptr);
        gte_ldsxy1(tmp->vertex[1].xy.ptr);
        gte_ldsxy2(tmp->vertex[2].xy.ptr);
        gte_nclip();
        tmp->poly.tpage = (packets->uv[1].page & ~0x60) | 0x20;
        tmp->poly.code = 0x34;
        tmp->poly.clut = packets->uv[0].page;
        gte_stopz(&area);
        if (area >= 0) {
            continue;
        }
        if (((tmp->poly.x0 & tmp->poly.x1 & tmp->poly.x2) |
             (tmp->poly.y0 & tmp->poly.y1 & tmp->poly.y2)) & 0x8000) {
            continue;
        }
        if (fade) {
            tmp->poly.b0 = tmp->poly.b0 * scratch->alpha[0] >> 12;
            tmp->poly.b1 = tmp->poly.b1 * scratch->alpha[1] >> 12;
            tmp->poly.b2 = tmp->poly.b2 * scratch->alpha[2] >> 12;
            tmp->poly.r0 = tmp->poly.r0 * scratch->alpha[0] >> 12;
            tmp->poly.g0 = tmp->poly.g0 * scratch->alpha[0] >> 12;
            tmp->poly.r1 = tmp->poly.r1 * scratch->alpha[1] >> 12;
            tmp->poly.g1 = tmp->poly.g1 * scratch->alpha[1] >> 12;
            tmp->poly.r2 = tmp->poly.r2 * scratch->alpha[2] >> 12;
            tmp->poly.g2 = tmp->poly.g2 * scratch->alpha[2] >> 12;
            if (addOverlay) {
                tmp->poly.code |= 2;
            }
        }
        for (j = 0; j < 3; j++) {
            tmp->vertex[j].uv.u = packets->uv[j].u;
            tmp->vertex[j].uv.v = packets->uv[j].v;
        }
        output->gt3 = *tmp;
        output->gt3.poly.code |= packets->header.code & 2;
        output = (btlEffectDrawPrims_t *)(&output->gt3 + 1);
        if (addOverlay) {
            btlEffectDrawFT3_t *overlay = &output->ft3;

            overlay->vertex[0].xy = tmp->vertex[0].xy;
            overlay->vertex[1].xy = tmp->vertex[1].xy;
            overlay->poly.u0 = scratch->overlayUV[0][0];
            overlay->vertex[2].xy = tmp->vertex[2].xy;
            overlay->poly.v0 = scratch->overlayUV[0][1] - 128;
            overlay->poly.u1 = scratch->overlayUV[1][0];
            overlay->poly.v1 = scratch->overlayUV[1][1] - 128;
            overlay->poly.u2 = scratch->overlayUV[2][0];
            overlay->poly.tpage = scratch->overlay.poly.tpage;
            overlay->poly.v2 = scratch->overlayUV[2][1] - 128;
            overlay->poly.clut = scratch->overlay.poly.clut;
            overlay->rgb = scratch->overlay.rgb;
            /* The PSP converter reads a GT3 view of the overlay packet. */
            btlDrawEffectPrimOverlay(&output->gt3.poly, work->layerOverride);
            output = (btlEffectDrawPrims_t *)(overlay + 1);
        }
    }
    work->prims = output;
    work->count = i;
    work->commands = (btlEffectPackedPrims_t *)packets;
}

INCLUDE_ASM(btlSetCmdWindowCursorRun);

void btlCmdWindowClose(void)
{
    btlCloseTextWork(btlCmdWindow->obj);
}

INCLUDE_ASM(btlCmdRunChecks);

void btlResultInitWork(void)
{
    btlResultDrawTimePtrB_t *p = &btlResultTimerWork;

    p->valueL = 2;
    btlResultDrawTimePtrB = p;
    p->kind = 1;
    p->timerFlag = 0;
    p->valueH = 0;
    p->valueG = 0;
    p->valueF = 0;
    p->timerRunning = 0;
}

INCLUDE_ASM(btlResultInitWorkProc);
INCLUDE_ASM(btlSetCmdWindowCursorNopDraw);

void btlSetCmdWindowCursorNop(void)
{
}

INCLUDE_ASM(btlSetCmdWindowCursorNopSet);

void btlResultStartTimerSet(s16 a1)
{
    btlResultDrawTimePtrB->value = a1;
}

INCLUDE_ASM(btlResultStartTimer);
INCLUDE_ASM(btlResultStopTimer);
INCLUDE_ASM(btlResultClearTimerFlag);
INCLUDE_ASM(btlResultSetKind);
INCLUDE_ASM(btlResultCheckEndSet);
INCLUDE_ASM(btlResultCheckEnd);
INCLUDE_ASM(btlSetCmdWindowCursorNopBSet);

void btlSetCmdWindowCursorNopB(void)
{
}

void btlSetCmdWindowCursorNopC(void)
{
}

INCLUDE_ASM(btlSetCmdWindowCursorNopCRun);
INCLUDE_ASM(btlResultDrawTimeCalc);
INCLUDE_ASM(btlResultDrawTime);

void btlInitEffectTable(fclSummonEffectMdlTable_t *table, s32 objCount, s32 dataCount)
{
    s32 i;

    btlEffectTable = table;
    table->nodeMatrices = (btlEffectNodeMatrix_t *)&table->objs[objCount];
    table->objCount = objCount;
    table->dataCount = dataCount;
    for (i = 0; i < objCount; i++) {
        table->objs[i].flagsB = 0;
    }
    for (i = 0; i < dataCount; i++) {
        btlEffectNodeMatrix_t *node = &table->nodeMatrices[i];
        s32 *flags = &node->flags;
        *flags = 0;
        node->bufIndex = -1;
        node->value = -1;
    }
    {
        s32 *effectTranslation = table->effectTransform.translation;
        s32 *baseTranslation = table->baseTransform.translation;
        table->value = 0;
        btlResetEffectTransform(table->effectTransform.basis, &table->valueE, effectTranslation);
        table->flags = 4096;
        btlResetEffectTransform(table->baseTransform.basis, &table->valueI, baseTranslation);
    }
    btlInitEffectTablePtrB = 4096;
}

btlInitEffectTableWork_t *btlGetEffectRec(s16 index)
{
    return &btlEffectTable->objs[index];
}

void btlGetEffectRecSet(s32 a1, s32 a2)
{
    btlEffectTable->objs[0].flagsB |= a2;
}

void btlGetEffectRecSetB(s16 index, s16 a2)
{
    btlEffectTable->objs[index].scale = a2;
}

INCLUDE_ASM(efcDeathsRouletteUpdateWheelCalc);

void btlCheckEffectSlotUsedSet(s16 a1)
{
    fclSummonEffectMdlTable_t *table = btlEffectTable;
    btlInitEffectTableWork_t *obj = &table->objs[a1];

    obj->flagsB |= 6;
}

s32 btlCheckEffectSlotUsedCalc(void)
{
    btlInitEffectTableWork_t *obj = btlEffectTable->objs;
    s32 i;

    for (i = 0; i < btlEffectTable->objCount; i++, obj++) {
        if (obj->flagsB) {
            break;
        }
    }
    return i != btlEffectTable->objCount;
}

s32 btlCheckEffectSlotUsed(s16 index)
{
    return btlEffectTable->objs[index].flagsB != 0;
}

s32 btlGetProjMode(void)
{
    return btlProjMode;
}

s32 btlEffectNodeDrawFuncsGetId0(s32 a1, char a2)
{
    return a1 >> (14 - a2);
}

INCLUDE_ASM(btlEffectNodeDrawFuncsCalcId1);
INCLUDE_ASM(btlEffectNodeDrawFuncsCalcId2);
INCLUDE_ASM(efcModelSetMatrixProc);

#ifdef NON_MATCHING
/* First packed rotation load uses the saved node base rather than a0 (1 register-only word differs) */
MATRIX *efcModelSetMatrix(btlEffectNodeMatrix_t *node)
{
    btlEffectNodeTransform_t args;
    s32 projection = btlProjMode;
    MATRIX *matrix;
    MATRIX *result;
    s32 cameraFlags;
    s32 scaleY;
    s32 drift;

    {
        s32 rotZ = node->transform.rotationWords[1];
        s32 rotXY = node->transform.rotationWords[0];
        s32 sx = node->nodeScale.vx;
        s32 sy = node->nodeScale.vy;
        s32 sz = node->nodeScale.vz;
        s32 scalePad = node->nodeScale.pad;
        s32 tx = node->nodeTranslation.vx;
        s32 ty = node->nodeTranslation.vy;
        s32 tz = node->nodeTranslation.vz;
        s32 transPad = node->nodeTranslation.pad;
        args.rotationWords[1] = rotZ;
        args.rotationWords[0] = rotXY;
        args.vectors.scale.vx = sx;
        args.vectors.scale.vy = sy;
        args.vectors.scale.vz = sz;
        args.vectors.scale.pad = scalePad;
        args.vectors.translation.vx = tx;
        args.vectors.translation.vy = ty;
        args.vectors.translation.vz = tz;
        args.vectors.translation.pad = transPad;
    }
    if (projection == 1)
        goto project;
    matrix = &node->scaledMatrix;
rotate:
    gteLoadRotMatrix(&args.rotation, matrix);
finish:
    ScaleMatrix(matrix, &args.vectors.scale);
    result = TransMatrix(matrix, &args.vectors.translation);
    node->flags &= ~1;
    return result;

project:
    cameraFlags = btlGetActCameraFlagCalc();
    if (efcGetActCameraId() == 220)
        goto swapAxes;
checkScale:
    if (efcGetActCameraId() == 175)
        goto adjustScale;
    if (efcGetActCameraId() == 282)
        goto adjustScale;
checkDrift:
    if (__builtin_expect(efcGetActCameraId() == 313, 0))
        goto translate;
checkRotation:
    if (efcGetActCameraId() != 347 || (u16)(node->value - 2) >= 7) {
        matrix = &node->scaledMatrix;
        goto rotate;
    }
    matrix = &node->scaledMatrix;
    args.rotation.vy = 0xC00;
    args.rotation.vz = 0x200;
    args.rotation.vx = 0;
    gteLoadRotMatrixZYX(&args.rotation, matrix);
    goto finish;

adjustScale:
    {
        u32 scaleZ = args.vectors.scale.vz;
        s32 angleY = args.rotation.vy;
        u32 scaleX = args.vectors.scale.vx;
        args.rotation.vz = angleY;
        scaleX = scaleX * 0x1400;
        scaleZ = scaleZ * 0x1400;
        scaleY = args.vectors.scale.vy;
        args.vectors.scale.vx = (s32)scaleX >> 12;
        args.vectors.scale.vy = (s32)scaleZ >> 12;
        args.vectors.scale.vz = scaleY;
        args.rotation.vy = 0;
        goto checkDrift;
    }

translate:
    drift = node->effectNodeMatricesBuf + 2;
    args.vectors.translation.vx += drift;
    node->effectNodeMatricesBuf = drift;
    goto checkRotation;

swapAxes:
    if (cameraFlags == projection || cameraFlags == 3) {
        s32 angleX = args.rotation.vx;
        s32 angleZ = args.rotation.vz;
        s32 scaleX;
        args.rotation.vx = angleZ;
        args.rotation.vz = angleX;
        scaleX = args.vectors.scale.vx;
        args.vectors.scale.vx = args.vectors.scale.vz;
        args.vectors.scale.vz = scaleX;
    }
    goto checkScale;
}
#else
INCLUDE_ASM(efcModelSetMatrix);
#endif

void btlUpdateEffectsSet(s32 a1, s32 a2)
{
    btlEffectTable->valueB = a1;
    btlEffectTable->valueC = a2;
}

INCLUDE_ASM(efcSetEffectId);

void btlSetEffectTable(fclSummonEffectMdlTable_t *unkTable54)
{
    btlEffectTable = unkTable54;
}

fclSummonEffectMdlTable_t *btlGetEffectTable(s32 a1)
{
    return btlEffectTable;
}

INCLUDE_ASM(btlUpdateEffectsSetB);

void func_08923368(s32 (*a1)())
{
    drawCmdWork = a1;
}

void btlGetEffectTableNop(s32 a1)
{
}

void btlGetRecBufEntryPreNop(void)
{
}

INCLUDE_ASM(btlGetRecBufEntryPreNopCalc);

void btlGetEffectTableNopB(void)
{
}

void btlSetProjMode(s32 a1)
{
    btlProjMode = a1;
}

#ifdef NON_MATCHING
/* saved register allocation, scan temporaries and prologue scheduling (33 words differ, 31 register-only) */
void btlCalcEffectNodeMatrix(btlEffectNodeMatrix_t *node, s32 mode)
{
    btlEffectTableMatrix_t base;
    btlEffectNodeMatrix_t *parent = node->parent;
    btlInitEffectTableWork_t *effect = &btlEffectTable->objs[node->bufIndex];

    if (parent != NULL) {
        if (mode != 0 || !(parent->flags & 1)) {
            btlCalcEffectNodeMatrix(parent, mode);
            parent = node->parent;
        }
        if (parent != NULL) {
            base.transform = parent->matrix;
            goto finish;
        }
    }

    if (mode != 0)
        goto checkIdentity;
    if (effect->nodeMatrixScaledValue == 0)
        goto findSource;
copyBase:
    base = effect->nodeTransform;
finish:
    node->flags &= ~1;
    gteSetPrimBlendProc(&base.transform, &node->scaledMatrix, &node->matrix);
    if (mode == 0)
        node->flags |= 1;
    return;

checkIdentity:
    if (mode != 1)
        goto copyBase;
    base.basis[0] = 4096;
    base.basis[1] = 0;
    base.basis[2] = 4096;
    base.basis[3] = 0;
    base.basis[4] = 4096;
    base.translation[0] = 0;
    base.translation[1] = 0;
    base.translation[2] = 0;
    goto finish;

findSource:
    {
        s16 index = node->bufIndex;
        fclSummonEffectMdlTable_t *table = btlEffectTable;
        btlInitEffectTableWork_t *effects = table->objs;
        btlInitEffectTableWork_t *ownerEffect = &effects[index];
        s16 count = table->dataCount;
        btlEffectNodeMatrix_t *source = table->nodeMatrices;
        s16 i;
        s16 owner;

        if (count <= 0)
            goto copyBase;
        owner = ownerEffect->effectNodeMatrixIndex;
        for (i = 0; i != count; i++, source++) {
            if (effects[source->bufIndex].effectNodeMatrixIndex != owner)
                continue;
            if (source->value == -1)
                continue;
            if (source->drawType == 0x2f) {
                if (source != (btlEffectNodeMatrix_t *)-1) {
                    gteSetPrimBlendProc(&effect->nodeTransform.transform, &source->scaledMatrix, &base.transform);
                    goto finish;
                }
                break;
            }
        }
        goto copyBase;
    }
}
#else
INCLUDE_ASM(btlCalcEffectNodeMatrix);
#endif

void btlCalcEffectNodeMatrixArg0(btlEffectNodeMatrix_t *node)
{
    btlCalcEffectNodeMatrix(node, 0);
}

INCLUDE_ASM(btlCalcEffectNodeMatrixArgInit);
INCLUDE_ASM(btlCalcEffectNodeMatrixArgProc);
INCLUDE_ASM(btlCalcEffectNodeMatrixArgUpdate);
INCLUDE_ASM(btlCalcEffectNodeMatrixArgProcB);
INCLUDE_ASM(btlCalcEffectNodeMatrixArgBuild);

s32 btlCalcEffectNodeMatrixArgProcC(btlEffectNodeMatrixArgB_t *a1, void *a2, s16 flags, s16 a4, s32 *a5, s32 a6)
{
    return btlCalcEffectNodeMatrixArgBuild(a1, a2, flags, a4, a5, a6, 0, 1);
}

s32 btlDebugFuncTableProcId1(btlEffectNodeMatrixArgB_t *a1, void *a2, s16 flags, s16 a4, s32 *a5, s32 a6)
{
    return btlCalcEffectNodeMatrixArgBuild(a1, a2, flags, a4, a5, a6, 1, 0);
}

s16 btlDebugFuncTableProcId0(btlEffectNodeMatrixArgB_t *a1, void *a2, s16 flags, s16 a4, const void *a5, s32 a6)
{
    return btlCalcEffectNodeMatrixArgBuild(a1, a2, flags, a4, a5, a6, 0, 0);
}

INCLUDE_ASM(btlCalcEffectNodeMatrixArgProcD);
INCLUDE_ASM(btlCalcEffectNodeMatrixArgUpdateB);
INCLUDE_ASM(btlCalcEffectNodeMatricesProc);

#ifdef NON_MATCHING
/* Jump table in a non-data unit; inline node searches and register allocation differ (1417 words differ; 1406 vs 1422 words). */
s16 *btlCalcEffectNodeMatrixArgRun(btlCalcEffectNodeMatricesWork_t *p0, s16 p1, s32 unused)
{
    fclSummonEffectMdlTable_t *table = btlEffectTable;
    btlInitEffectTableWork_t *effect = &table->objs[p1];
    btlEffectMatrixWord_t *cursor = &p0->words[1];
    s32 format = btlGetEffectFormat(effect);
    u32 command = p0->value;
    s16 key = command;
    u32 opcode;
    u32 options;
    s16 count = table->dataCount;
    btlEffectNodeMatrix_t *nodes = table->nodeMatrices;
    btlEffectNodeMatrix_t *node;
    btlInitEffectTableWork_t *linkedEffect;

    /* The compact stream fits the opcode and options into a single byte. */
    if (format == 0) {
        opcode = (command >> 16) & 0xF;
        options = (command >> 20) & 0xF;
    } else if (format == 1) {
        opcode = (command >> 16) & 0xFF;
        options = command >> 24;
    } else {
        return cursor->sHalf;
    }

    linkedEffect = &table->objs[effect->effectNodeMatrixIndex];
    node = btlFindEffectMatrix(nodes, count, p1, key);

    switch (opcode) {
    case 0:
        node = btlFindEffectMatrix(nodes, count, p1, key);
        node->effectNodeMatricesValue = (node->effectNodeMatricesValue & cursor[0].word) | cursor[1].word;
        cursor += 2;
        break;

    case 1:
        node = btlFindEffectMatrix(nodes, count, p1, key);
        if (options & 1) {
            if (options & 2) {
                node->nodeRotX += cursor[0].word;
                node->nodeRotY += cursor[1].word;
                node->nodeMatrixScaledValue += cursor[2].word;
                cursor += 3;
            }
            if (options & 4) {
                node->nodeMatrixScaledBufB = (node->nodeMatrixScaledBufB * cursor[0].sHalf[0]) / 4096;
                node->nodeMatrixScaledValueB = (node->nodeMatrixScaledValueB * cursor[0].sHalf[1]) / 4096;
                node->nodeMatrixScaledValueC = (node->nodeMatrixScaledValueC * cursor[1].sHalf[0]) / 4096;
                cursor += 2;
            }
            if (options & 8) {
                node->nodeMatrixScaledBufC += cursor[0].signedWord;
                node->nodeMatrixScaledValueE += cursor[1].signedWord;
                node->nodeMatrixScaledValueF += cursor[2].signedWord;
                cursor += 3;
            }
            node->nodeMatrixScaledBufC += node->effectNodeMatricesBuf;
            node->nodeMatrixScaledValueE += node->effectNodeMatricesValueB;
            node->nodeMatrixScaledValueF += node->effectNodeMatricesValueC;
            efcModelSetMatrix(node);
        } else {
            if (options & 2) {
                node->nodeRotX = cursor[0].word;
                node->nodeRotY = cursor[1].word;
                node->nodeMatrixScaledValue = cursor[2].word;
                cursor += 3;
            }
            if (options & 4) {
                node->nodeMatrixScaledBufB = cursor[0].sHalf[0];
                node->nodeMatrixScaledValueB = cursor[0].sHalf[1];
                node->nodeMatrixScaledValueC = cursor[1].sHalf[0];
                cursor += 2;
            }
            if (options & 8) {
                s32 x = cursor[0].signedWord;
                s32 y = cursor[1].signedWord;
                s32 z = cursor[2].signedWord;

                node->nodeMatrixScaledBufC = x;
                node->nodeMatrixScaledValueE = y;
                node->nodeMatrixScaledValueF = z;
                if (btlGetEffectFormat(effect) == 0) {
                    node->nodeMatrixScaledBufC = x / 128;
                    node->nodeMatrixScaledValueE = y / 128;
                    node->nodeMatrixScaledValueF = z / 128;
                }
                node->nodeMatrixScaledBufC += node->effectNodeMatricesBuf;
                node->nodeMatrixScaledValueE += node->effectNodeMatricesValueB;
                node->nodeMatrixScaledValueF += node->effectNodeMatricesValueC;
                cursor += 3;
            }
            if (options & 0xE) {
                efcModelSetMatrix(node);
            }
        }
        break;

    case 2: {
        btlEffectMatrixWord_t texture;
        btlEffectMatrixWord_t palette;
        u16 tpage = effect->flags;
        u16 clut = effect->effectNodeMatricesValue;

        node = btlFindEffectMatrix(nodes, count, p1, key);
        texture.half[0] = (tpage & 0xF) << 6;
        texture.half[1] = ((tpage >> 4) & 1) << 8;
        palette.half[0] = (clut & 0x3F) << 4;
        palette.half[1] = (clut >> 6) & 0x1FF;
        switch (btlGetEffectFormat(effect)) {
        case 0:
            node = btlFindEffectMatrix(btlEffectTable->nodeMatrices, btlEffectTable->dataCount, p1, key);
            node->sprObj = &btlEffectTable->objs[p1].effectNodeMatricesPtr->sprites[(s16)(cursor[0].signedWord - 1)];
            cursor++;
            break;
        case 1:
            switch (node->drawType) {
            case 0:
                node = btlFindEffectMatrix(btlEffectTable->nodeMatrices, btlEffectTable->dataCount, p1, key);
                node->sprObj = &btlEffectTable->objs[p1].effectNodeMatricesPtr->sprites[cursor[0].sHalf[0]];
                break;
            case 2: {
                s16 index = sprObjCreate(&texture.signedWord, &palette.word, effect->effectNodeSpriteFrames, effect->effectNodeSpriteData);

                node->spriteHandle = index;
                sprObjSetAnim(index, cursor[0].signedWord, 0);
                fldCharaSprPool->obj[index].x = -128;
                fldCharaSprPool->obj[index].y = -128;
                break;
            }
            }
            cursor++;
            break;
        }
        break;
    }

    case 3:
        node = btlFindEffectMatrix(nodes, count, p1, key);
        node->parent = btlFindEffectMatrix(nodes, count, p1, cursor[0].sHalf[0]);
        cursor++;
        break;

    case 6:
        if (options & 2) {
            cursor += 3;
        }
        if (options & 4) {
            cursor++;
        }
        break;

    case 8:
        if (options == 0) {
            btlCalcEffectNodeMatrixArgUpdateB(p1, key);
            break;
        }
        goto freeNode;

    case 9:
    case 10:
        cursor += 2;
        break;

    case 11: {
        s32 scale = cursor[0].sHalf[0];
        s32 clamped = 0;

        node = btlFindEffectMatrix(nodes, count, p1, key);
        if (scale >= 0) {
            clamped = scale < 4096 ? scale : 4096;
        }
        node->scaleD = clamped;
        cursor++;
        break;
    }

    case 16:
        btlCalcEffectNodeMatrixArgUpdateB(p1, key);
        break;

    case 17:
    freeNode:
        node = btlFindEffectMatrix(nodes, count, p1, key);
        btlCalcEffectNodeMatrixArgInit(p1, key);
        node->value = -1;
        node->bufIndex = -1;
        effect->timer--;
        break;

    case 18:
        node = btlFindEffectMatrix(nodes, count, p1, key);
        node->flags |= (u32)cursor[0].half[0] << 24;
        cursor++;
        switch ((u32)node->flags >> 24) {
        case 3: {
            btlEffectNodeMatrix_t *dest = btlFindEffectMatrix(nodes, count, p1, key);

            if (btlFindEffectMatrix(nodes, count, p1, key) != (btlEffectNodeMatrix_t *)-1) {
                dest->effectNodeMatricesBufB = -2;
                dest->index = cursor[0].half[0];
                dest->effectNodeMatricesValueF = cursor[0].bytes[2];
                dest->effectNodeMatricesValueG = cursor[1].half[0];
            }
            cursor += 2;
            break;
        }
        case 6:
            node->spriteHandle = 1;
            break;
        case 47:
            node->parent = NULL;
            effect->flagsB |= 0x8000;
            break;
        }
        break;

    case 22:
        node->scaleX = cursor[0].half[0];
        node->scaleY = cursor[0].half[1];
        node->scaleZ = cursor[1].half[0];
        cursor += 2;
        break;

    case 39:
        if (cursor[0].sBytes[1] == -1) {
            s16 index;
            btlInitEffectTableWork_t *newEffect;

            btlCalcEffectNodeMatricesValue = effect->effectNodeMatricesValueE + cursor[0].sBytes[0];
            index = btlCalcEffectNodeMatrixArgBuild(effect->effectNodeMatricesPtr, effect->effectNodeMatricesPtrB,
                                                  effect->flags, effect->effectNodeMatricesValue, NULL, 0, 0, 0);
            newEffect = &btlEffectTable->objs[index];
            newEffect->effectNodeMatrixIndex = effect->effectNodeMatrixIndex;
            newEffect->flagsB = (newEffect->flagsB & ~0x180) | (effect->flagsB & 0x180);
            btlCalcEffectNodeMatricesProc(p1, cursor[1].sHalf[0], cursor[1].sHalf[1], index);
        }
        cursor += 2;
        break;

    case 40:
        if (cursor[0].sBytes[1] == -1) {
            s16 next = btlFindFreeEffectMatrixKey(nodes, count, p1);

            btlCalcEffectNodeMatrixArgUpdateB(p1, next);
            node = btlFindEffectMatrix(btlEffectTable->nodeMatrices, btlEffectTable->dataCount, p1, next);
            node->flags |= 0x07000000;
            node->effectNodeMatricesBufB = cursor[0].bytes[3];
            node->indexHi = cursor[0].bytes[3];
            node->indexLo = cursor[0].bytes[0];
            node->effectNodeMatricesValueG = cursor[1].half[0];
            node->effectNodeMatricesValueH = cursor[1].half[1];
        }
        cursor += 2;
        break;

    case 43: {
        u16 frame = cursor[0].half[0];
        u16 *repeatCount = &cursor[0].half[1];
        btlCalcEffectNodeMatricesWorkC_t *file;
        btlEffectMatrixWord_t *scan;
        s32 i;
        s32 frameCount;

        if (*repeatCount == 0) {
            cursor++;
            effect->effectNodeMatricesBuf = cursor;
            break;
        }
        file = effect->effectNodeMatricesPtrB;
        if ((file->buf & 0xFF) == 0x61) {
            scan = btlGetEffectBlock(file, effect->effectNodeMatricesValueE)->commands;
        } else {
            scan = file->words;
        }
        effect->effectNodeMatricesBuf = scan;
        frameCount = effect->field47Value;
        /* Each frame's commands end with -1 followed by the frame number. */
        scan += 3;
        effect->effectNodeMatricesBuf = scan;
        for (i = 0; i < frameCount; i++) {
            while (scan->signedWord != -1) {
                scan++;
                effect->effectNodeMatricesBuf = scan;
            }
            if (scan[1].word == frame) {
                break;
            }
            scan += 2;
            effect->effectNodeMatricesBuf = scan;
        }
        effect->effectNodesBuf = i - 1;
        if (i == frameCount) {
            effect->effectNodesBuf = -1;
            effect->effectNodeMatricesBuf = &btlGetEffectBlock(file, effect->effectNodeMatricesValueE)->commands[3];
        }
        cursor = effect->effectNodeMatricesBuf;
        if (*repeatCount != 0xFFFF) {
            --*repeatCount;
        }
        break;
    }

    case 48:
    case 51: {
        s32 vram[2];
        u16 color[3];
        u16 rect[6];
        u16 tpage;
        u16 clut;
        s32 size;
        s32 initFlags;
        u8 kind;

        node = btlFindEffectMatrix(nodes, count, p1, key);
        btlCalcEffectNodeMatrixArgInit(p1, key);
        node->value = -1;
        node->bufIndex = -1;
        effect->timer--;
        btlCalcEffectNodeMatrixArgUpdateB(effect->effectNodeMatrixIndex, key);
        table = btlEffectTable;
        linkedEffect->flagsB |= 0x400;
        node = btlFindEffectMatrix(table->nodeMatrices, table->dataCount, effect->effectNodeMatrixIndex, key);
        tpage = effect->flags;
        clut = effect->effectNodeMatricesValue;
        size = cursor[0].bytes[2];
        vram[0] = table->valueB;
        vram[1] = table->valueC;
        rect[0] = 128 - (size + 4) + ((tpage & 0xF) << 6);
        rect[1] = 248 - size * 2 + (((tpage >> 4) & 1) << 8);
        rect[2] = size;
        rect[3] = size;
        rect[4] = (clut & 0x3F) << 4;
        rect[5] = (clut >> 6) & 0x1FF;
        color[0] = cursor[4].bytes[3];
        color[1] = cursor[5].bytes[0];
        color[2] = cursor[5].bytes[1];
        node->flags |= 0x09000000;
        node->drawParams = cursor;
        kind = cursor[4].bytes[0];
        initFlags = cursor[4].bytes[1] ? 0x130 : 0x120;
        if (kind != 0) {
            initFlags |= 0x400 | btlCalcEffectNodeMatrixArgRunBuf[kind - 1];
        }
        if (cursor[4].bytes[2] != 0) {
            initFlags |= 0x80;
        }
        node->effectHandle = btlEffectInitProc(vram, color, rect, &node->matrix, initFlags);
        cursor += 6;
        break;
    }

    case 49: {
        s16 next = btlFindFreeEffectMatrixKey(nodes, count, p1);

        btlCalcEffectNodeMatrixArgUpdateB(p1, next);
        node = btlFindEffectMatrix(btlEffectTable->nodeMatrices, btlEffectTable->dataCount, p1, next);
        node->flags |= 0x31000000;
        node->effectNodeMatricesBufB = cursor[0].bytes[1];
        node->indexHi = cursor[0].bytes[1];
        node->indexLo = cursor[0].bytes[0];
        node->index2 = 0;
        node->indexB = cursor[0].bytes[2];
        cursor += 2;
        break;
    }
    }
    return cursor->sHalf;
}
#else
INCLUDE_ASM(btlCalcEffectNodeMatrixArgRun);
#endif

INCLUDE_ASM(btlCalcEffectNodeMatricesProcB);

#ifdef NON_MATCHING
/* different loop layout and emitter-local spills (742 words differ) */
void btlCalcEffectNodeMatrices(void)
{
    fclSummonEffectMdlTable_t *table = btlEffectTable;
    btlInitEffectTableWork_t *effect = table->objs;
    btlEffectNodeMatrix_t *node;
    s16 count = table->objCount;
    s32 i;
    s32 active;

    for (i = 0; i < count; effect++) {
        s32 flags = effect->flagsB;
        i++;
        if ((flags & 1) && effect->effectNodeMatricesPtrB != NULL && (flags & 4))
            effect->flagsB = flags & ~0x20;
    }
    active = btlCalcEffectNodeMatricesProcB();
    table = btlEffectTable;
    count = table->dataCount;
    node = table->nodeMatrices;
    for (i = 0; i < count; i++, node++, count = table->dataCount) {
        s16 owner = node->bufIndex;
        s16 key = node->value;
        if (owner == -1 || key == -1)
            goto nextNode;
        effect = &table->objs[owner];
        if (btlGetEffectFormat(effect) != 1 || effect->effectNodesBuf >= effect->field47Value)
            goto nextNode;

        switch (node->drawType) {
        case 3: {
            btlEffectNodeMatrix_t *source;
            btlEffectMatrixWord_t *params;
            s16 emitterKey = node->index;
            u8 *delay = &node->effectNodeMatricesBufB;
            MATRIX *transform = &node->matrix;
            s32 n;

            source = btlFindEffectMatrix(table->nodeMatrices, count, effect->effectNodeMatrixIndex, emitterKey);
            if (source == (btlEffectNodeMatrix_t *)-1) {
                source = table->nodeMatrices;
                for (n = 0; n < count; n++, source++) {
                    if (source->bufIndex != -1 && source->value == emitterKey)
                        break;
                }
                if (n == count)
                    break;
            }
            params = source->drawParams;
            if (++*delay <= params[0].bytes[0])
                break;
            PushMatrix();
            btlCalcEffectNodeMatrix(node, 1);
            PopMatrix();
            for (n = 0; n < params[0].bytes[1]; n++) {
                s16 angles[4];
                SVECTOR direction, radial;
                union {
                    MATRIX matrix;
                    struct {
                        s32 basis[5];
                        s32 translation[3];
                    } words;
                } rotation;
                union {
                    u32 words[16];
                    struct {
                        SVECTOR scale;
                        SVECTOR pos;
                        SVECTOR velocity;
                        SVECTOR acceleration;
                    } particle[2];
                } emission;
                s32 spread = params[0].bytes[3];
                s32 maxRand = params[1].bytes[0] + spread + 1;
                s32 minSize = params[0].bytes[2] - spread;
                s32 randomSize = rand() % maxRand;
                s32 speed = params[5].sBytes[2] * 16;
                s16 angleX = params[1].sHalf[1];
                s16 spreadX = params[2].sHalf[0];
                s32 gravity = params[5].sBytes[3] * 16;
                s16 angleY = params[3].sHalf[0];
                s16 item = source->index;
                s16 spreadY = params[3].sHalf[1];
                s32 radius = params[1].bytes[1];
                s32 height = params[2].bytes[3];
                s32 size = ((minSize > 0 ? minSize : 0) + randomSize) * btlInitEffectTablePtrB >> 12;

                memset(&emission, 0, sizeof(emission));
                emission.particle[0].scale.vx = size;
                emission.particle[0].scale.vy = size;
                emission.particle[0].scale.vz = 0;
                if (spreadX != 0)
                    angleX = (angleX + rand() % spreadX - spreadX / 2) & 0xFFF;
                if (spreadY != 0)
                    angleY = (angleY + rand() % spreadY - spreadY / 2) & 0xFFF;
                angles[0] = angleX;
                angles[1] = angleY;
                angles[2] = 0;
                radial.vx = 0;
                radial.vy = 0;
                radial.vz = radius;
                radial.pad = 0;
                PushMatrix();
                rotation.words.basis[0] = 4096;
                rotation.words.basis[2] = 4096;
                rotation.words.basis[4] = 4096;
                rotation.words.basis[1] = 0;
                rotation.words.basis[3] = 0;
                rotation.words.translation[0] = 0;
                rotation.words.translation[1] = 0;
                rotation.words.translation[2] = 0;
                gteLoadRotMatrixZYX(angles, &rotation.matrix);
                ApplyMatrixSV(&rotation.matrix, &radial, &direction);
                direction.vy = (direction.vy * ((height << 12) / (radius > 1 ? radius : 1))) >> 12;
                PopMatrix();
                emission.particle[0].pos.vx = direction.vx * 8;
                emission.particle[0].pos.vy = direction.vy * 8;
                emission.particle[0].pos.vz = direction.vz * 8;
                VectorNormalSS(&direction, &emission.particle[0].velocity);
                speed >>= 3;
                emission.particle[0].acceleration.vy = gravity >> 3;
                emission.particle[0].velocity.vx = (speed * emission.particle[0].velocity.vx) >> 12;
                emission.particle[0].velocity.vy = (speed * emission.particle[0].velocity.vy) >> 12;
                emission.particle[0].velocity.vz = (speed * emission.particle[0].velocity.vz) >> 12;
                PushMatrix();
                ApplyMatrixSV(transform, &emission.particle[0].pos, &emission.particle[0].pos);
                emission.particle[0].pos.vx += transform->t[0] * 8;
                emission.particle[0].pos.vy += transform->t[1] * 8;
                emission.particle[0].pos.vz += transform->t[2] * 8;
                ApplyMatrixSV(transform, &emission.particle[0].velocity, &emission.particle[0].velocity);
                PopMatrix();
                efcAllocItem(item, emission.words, NULL, NULL);
            }
            *delay = params[0].bytes[0];
            break;
        }
        case 49: {
            btlEffectNodeMatrix_t *source = btlFindEffectMatrix(table->nodeMatrices, count, owner, key);
            if (++source->effectNodeMatricesBufB > source->indexHi) {
                s32 result = btlCalcEffectNodeMatricesGet(source->indexB, source->index2);
                if (result != -1) {
                    s16 childIndex, childKey;
                    btlInitEffectTableWork_t *child;
                    btlEffectNodeMatrix_t *childNode;

                    btlCalcEffectNodeMatricesValue = effect->effectNodeMatricesValueE + source->indexLo;
                    childIndex = btlCalcEffectNodeMatrixArgBuild(effect->effectNodeMatricesPtr, effect->effectNodeMatricesPtrB,
                                                                 effect->flags, effect->effectNodeMatricesValue, NULL, 0, 0, 0);
                    child = &btlEffectTable->objs[childIndex];
                    child->flagsB = (child->flagsB & ~0x180) | (effect->flagsB & 0x180);
                    btlCalcEffectNodeMatricesProcC(source->indexB, source->index2, &child->matrix);
                    childKey = btlFindFreeEffectMatrixKey(btlEffectTable->nodeMatrices, btlEffectTable->dataCount, childIndex);
                    btlCalcEffectNodeMatrixArgUpdateB(childIndex, childKey);
                    childNode = btlFindEffectMatrix(btlEffectTable->nodeMatrices, btlEffectTable->dataCount, childIndex, childKey);
                    childNode->effectNodeMatricesValueI = source->effectNodeMatricesValueI;
                    childNode->effectHandle = source->effectHandle;
                    childNode->drawParams = source->drawParams;
                    childNode->indexPair = source->indexPair;
                    childNode->flags |= 0x32000000;
                    source->effectNodeMatricesBufB = 0;
                } else {
                    source->index2 = result;
                }
            }
            break;
        }
        case 7:
            if (++node->effectNodeMatricesBufB > node->indexHi) {
                s16 childIndex;
                btlInitEffectTableWork_t *child;

                btlCalcEffectNodeMatricesValue = effect->effectNodeMatricesValueE + node->indexLo;
                childIndex = btlCalcEffectNodeMatrixArgBuild(effect->effectNodeMatricesPtr, effect->effectNodeMatricesPtrB,
                                                             effect->flags, effect->effectNodeMatricesValue, NULL, 0, 0, 0);
                child = &btlEffectTable->objs[childIndex];
                child->flagsB = (child->flagsB & ~0x180) | (effect->flagsB & 0x180);
                btlCalcEffectNodeMatricesProc(node->bufIndex, node->effectNodeMatricesValueG,
                                             node->effectNodeMatricesValueH, childIndex);
                node->effectNodeMatricesBufB = 0;
            }
            break;
        }
nextNode:
        table = btlEffectTable;
    }

    count = table->objCount;
    effect = table->objs;
    for (i = 0; i < count; i++, effect++) {
        s32 flags = effect->flagsB;
        if ((flags & 1) && effect->effectNodeMatricesPtrB != NULL && !(flags & 4))
            table->objs[(s16)i].flagsB |= 6;
    }
    active += btlCalcEffectNodeMatricesProcB();
    table = btlEffectTable;
    effect = table->objs;
    for (i = 0; i < table->objCount; i++, effect++) {
        s32 flags = effect->flagsB;
        if ((flags & 1) && ((flags & 0x10000) || (flags & 0x800) || (flags & 0x2000))) {
            if (active == 0 && efcCheckPoolBusy() == 0) {
                btlInitEffectTableWork_t *finished = &btlEffectTable->objs[(s16)i];
                s16 timer = finished->timer;
                s32 n;
                for (n = 0; n < timer; n++) {
                    btlEffectNodeMatrix_t *entry = btlFindEffectMatrix(btlEffectTable->nodeMatrices, btlEffectTable->dataCount, i, -1);
                    if (entry == (btlEffectNodeMatrix_t *)-1)
                        break;
                    btlCalcEffectNodeMatrixArgUpdate(i, entry->value);
                }
                finished->flagsB = 0;
            }
        }
        table = btlEffectTable;
    }
    if (active == 0) {
        table->matrix = 4096;
        table->matrixWords = 0;
        table->scale = 4096;
        table->valueE = 0;
        table->scaleC = 4096;
        table->valueF = 0;
        table->valueG = 0;
        table->resultBuf = 0;
    }
}
#else
INCLUDE_ASM(btlCalcEffectNodeMatrices);
#endif

INCLUDE_ASM(btlDrawEffectNodesDraw);

#ifdef NON_MATCHING
/* Projection/cull block layout and scheduling (540 positional words differ; 561 vs 564 words) */
void btlDrawEffectNodesDrawB(void)
{
    btlEffectPolyScratch_t *work = &btlGetScratchBuf(0)->effectPoly;
    btlEffectPackedFT4_t *packet = &work->commands->ft4;
    SVECTOR *vertices = work->vertices;
    s32 count = packet->header.count;
    POLY_FT4 *out = &work->prims->ft4;
    POLY_FT4 *quad = &btlGetScratchBuf(0)->effectPoly.quad;
    u32 depth, farDepth;
    s32 area, z0, z1, z2;
    btlEffectFT4Matrix_t first, second;
    s32 i = 0;

    if (count <= 0) {
        work->count = i;
        work->commands = (btlEffectPackedPrims_t *)packet;
        work->prims = (btlEffectDrawPrims_t *)out;
        return;
    }
    do {
        s32 mode, layer, type;
        u32 color;
        drawCmd_t *cmd;

        gte_ldv0(&vertices[packet->index[0]]);
        gte_ldv1(&vertices[packet->index[1]]);
        gte_ldv2(&vertices[packet->index[2]]);
        mode = btlTransformFT4Vertex(&gteV0, btlProjMode, work->transform, &first, &second.matrix);
        mode = btlTransformFT4Vertex(&gteV1, mode, work->transform, &second, &first.matrix);
        mode = btlTransformFT4Vertex(&gteV2, mode, work->transform, &first, &second.matrix);
        if (mode == 2)
            gteRtptMap();
        else
            gte_rtpt();
        quad->u0 = packet->uv[0].u + (u8)work->options[0];
        quad->v0 = packet->uv[0].v + (u8)work->options[1];
        quad->u1 = packet->uv[1].u + (u8)work->options[0];
        quad->v1 = packet->uv[1].v + (u8)work->options[1];
        quad->u2 = packet->uv[2].u + (u8)work->options[0];
        quad->v2 = packet->uv[2].v + (u8)work->options[1];
        quad->r0 = (packet->rgb.r * work->shadeR) >> 12;
        quad->g0 = (packet->rgb.g * work->shadeG) >> 12;
        quad->b0 = (packet->rgb.b * work->shadeB) >> 12;
        gte_stsxy3_ft4(quad);
        gte_stsz(&depth);
        gte_stsz3(&z0, &z1, &z2);
        gte_nclip();
        quad->tpage = packet->uv[1].page;
        quad->clut = packet->uv[0].page;
        gte_stopz(&area);
        if (work->cull && area >= 0)
            goto advancePacket;

        gte_ldv0(&vertices[packet->index[3]]);
        mode = btlTransformFT4Vertex(&gteV0, btlProjMode, work->transform, &second, &first.matrix);
        if (mode == 2)
            gteRtpsMap();
        else
            gte_rtps();
        quad->u3 = packet->uv[3].u + (u8)work->options[0];
        quad->v3 = packet->uv[3].v + (u8)work->options[1];
        quad->code = (packet->header.code & 2) | 0x2C;
        gte_stsxy(&quad->x3);
        gte_stsz(&farDepth);
        quad->tag = 0x09000000;
        *out = *quad;
        work->depthToLayer(depth, work->layer);
        depth = z0;
        if (btlProjMode == 2) {
            depth = (z0 + z1 + z2 + (s32)farDepth) / 4;
            layer = (s32)depth + 256;
        } else {
            layer = (s32)depth / 4 + 256;
        }
        if (btlProjMode == 1) {
            s32 camera = efcGetActCameraId();
            if (camera == 0xAF || camera == 0x119 || camera == 0x11A || camera == 0x139)
                layer = 256;
        }
        color = btlBgInitNopIdCalc(out->r0, out->g0, out->b0, 255);
        if (*work->layerOverride != 0)
            layer = *work->layerOverride;
        cmd = drawCmdAlloc(layer);
        cmd->layer = layer;
        cmd->color = color;
        cmd->tv[0].u = out->u0;
        cmd->tv[0].v = out->v0;
        cmd->tv[1].u = out->u1;
        cmd->tv[1].v = out->v1;
        cmd->tv[2].u = out->u2;
        cmd->tv[2].v = out->v2;
        cmd->tv[3].u = out->u3;
        cmd->tv[3].v = out->v3;
        if (btlProjMode != 1) {
            type = (out->tpage & 31) + 0xF2;
            if (out->code & 2)
                drawCmdSetSemiTrans((out->tpage >> 5) & 3, cmd);
        } else {
            cmd->flags = 0x48;
            if (out->code & 2)
                drawCmdSetSemiTrans((out->tpage >> 5) & 3, cmd);
            type = -0x50;
        }
        cmd->type = type;
        cmd->tv[0].x = out->x0;
        cmd->tv[0].y = out->y0;
        cmd->tv[1].x = out->x1;
        cmd->tv[1].y = out->y1;
        cmd->tv[2].x = out->x2;
        cmd->tv[2].y = out->y2;
        cmd->tv[3].x = out->x3;
        cmd->tv[3].y = out->y3;
        out++;
advancePacket:
        packet++;
    } while (++i != count);
    work->prims = (btlEffectDrawPrims_t *)out;
    work->commands = (btlEffectPackedPrims_t *)packet;
    work->count = i;
}
#else
INCLUDE_ASM(btlDrawEffectNodesDrawB);
#endif

#ifdef NON_MATCHING
/* Projection and clipping block layout, scratch color literals and register allocation (1043 words differ) */
void btlDrawEffectNodesDrawC(btlInitEffectTableWork_t *effect)
{
    if (!(effect->flagsB & 0x40)) {
        btlEffectPolyScratch_t *work = &btlGetScratchBuf(0)->effectPoly;
        btlEffectPackedGT4_t *packet = &work->commands->gt4;
        SVECTOR *vertices = work->vertices;
        s32 count = packet->header.count;
        btlEffectDrawGT4_t *out = &work->prims->gt4;
        btlEffectDrawGT4_t *poly = &btlGetScratchBuf(0)->effectPoly.gouraudQuad;
        s32 i;

        poly->tag = 0x0C000000;
        for (i = 0; i < count; i++, packet++) {
            s32 mode;
            s32 area;
            u32 depth;
            u32 lastDepth;
            s32 z0, z1, z2;
            s32 layer;
            s32 override;

            gte_ldv0(&vertices[packet->index[0]]);
            gte_ldv1(&vertices[packet->index[1]]);
            gte_ldv2(&vertices[packet->index[2]]);
            mode = btlTransformGT4Vertex(&gteV0, btlProjMode, work->transform);
            mode = btlTransformGT4Vertex(&gteV1, mode, work->transform);
            mode = btlTransformGT4Vertex(&gteV2, mode, work->transform);
            if (mode == 2) {
                gteRtptMap();
            } else {
                gte_rtpt();
            }
            poly->vertex[0].uv.word = packet->uv[0].word;
            poly->vertex[1].uv.word = packet->uv[1].word;
            poly->vertex[2].uv.word = packet->uv[2].word;
            btlShadeGT4Vertex(&poly->vertex[0].rgb, &packet->rgb[0], work);
            btlShadeGT4Vertex(&poly->vertex[1].rgb, &packet->rgb[1], work);
            gte_stsxy3_gt4(&poly->poly);
            gte_stsz(&depth);
            gte_stsz3(&z0, &z1, &z2);
            gte_nclip();
            btlShadeGT4Vertex(&poly->vertex[2].rgb, &packet->rgb[2], work);
            gte_stopz(&area);
            if (!work->cull || area >= 0) {
                gte_ldv0(&vertices[packet->index[3]]);
                mode = btlTransformGT4Vertex(&gteV0, btlProjMode, work->transform);
                if (mode == 2) {
                    gteRtpsMap();
                } else {
                    gte_rtps();
                }
                poly->poly.tpage = packet->uv[1].page;
                poly->poly.clut = packet->uv[0].page;
                btlShadeGT4Vertex(&poly->vertex[3].rgb, &packet->rgb[3], work);
                poly->vertex[3].uv.word = packet->uv[3].word;
                poly->poly.code = (packet->header.code & 2) | 0x3C;
                gte_stsxy(poly->vertex[3].xy.axis);
                gte_stsz(&lastDepth);
                *out = *poly;
                mode = btlProjMode;
                btlDrawEffectNodesDrawCValue = vertices;
                btlDrawEffectNodesDrawCPtr = packet;
                if (mode == 2) {
                    layer = depth + 256;
                } else {
                    s32 max = btlGT4Max(btlGT4Max(lastDepth, z2), btlGT4Max(z1, z0));
                    layer = max / 4 + 256;
                }
                override = *work->layerOverride;
                if (override) {
                    if (work->cull) {
                        layer += override;
                        if (layer > 4095) {
                            layer = 4095;
                        }
                    } else {
                        layer = override;
                    }
                }
                btlDrawProjectedGT4(out, layer);
                out++;
            }
        }
        work->count = i;
        work->prims = (btlEffectDrawPrims_t *)out;
        work->commands = (btlEffectPackedPrims_t *)packet;
    } else {
        btlEffectPolyScratch_t *work = &btlGetScratchBuf(0)->effectPoly;
        btlEffectPackedGT4_t *packet = &work->commands->gt4;
        u8 *out = (u8 *)work->prims;
        s32 count = packet->header.count;
        btlEffectPolyScratch_t *prim = &btlGetScratchBuf(0)->effectPoly;
        btlEffectDrawGT4_t *poly = &prim->temporaryGT4;
        btlEffectDrawGT4Overlay_t *overlay = &prim->gt4Overlay.packet;
        drawCmdWork_t *projected = drawCmdWork;
        s32 i;

        SetDrawTPage(prim->gt4Overlay.tpage, 0, 1, 64);
        prim->gt4OverlayRgb[0].code = 0x3A;
        prim->gt4NormalRgb[0].code = 0x3C;
        btlGetScratchBufSetB(&prim->gt4Overlay.init);
        btlGetScratchBufNopESet(&overlay->ft3.semiTrans, 1);
        sndFadeOutNopD(overlay, 1);
        overlay->ft3.poly.tpage = 0x54;
        overlay->ft3.poly.clut = 0x3E10;
        poly->poly.code = 0x3C;
        gte_ldrgb(&poly->vertex[0].rgb.vector);
        for (i = 0; i < count; i++, packet++) {
            const s16 *index = packet->projectedIndices;
            s32 flags = 2;
            s32 j;
            s32 maxDepth = 0;
            s32 shaded = 0;
            s32 overlayCount = 0;
            s32 area;
            s32 layer;
            btlEffectDrawGT4_t *result;

            do {
                flags = (flags << 1) | (projected[*index++].flags & 1);
            } while (!(flags & 0x21));
            if (!(flags & 1)) {
                continue;
            }
            for (j = 0; j < 4; j++) {
                const drawCmdWork_t *vtx = &projected[packet->projectedIndices[j]];
                s16 depth = vtx->valueC;
                prim->gt4OverlayUV[j] = vtx->valueD;
                maxDepth = btlGT4Max(maxDepth, depth);
                poly->vertex[j].xy.word = vtx->valueB;
                poly->vertex[j].rgb.word = packet->rgb[j].word;
                prim->gt4Alpha[j] = vtx->camOffZ;
                if (vtx->flags & 2) {
                    u8 opacity = (vtx->camOffZ * 255) >> 12;
                    shaded++;
                    prim->gt4OverlayRgb[j].r = opacity;
                    prim->gt4OverlayRgb[j].b = opacity;
                    prim->gt4OverlayRgb[j].g = opacity;
                } else {
                    prim->gt4NormalRgb[j].word = 0x3C808080;
                    prim->gt4OverlayRgb[j].word = 0x3AFFFFFF;
                }
                overlayCount += (vtx->flags & 4) != 0;
            }
            gte_ldsxy3(poly->vertex[0].xy.word, poly->vertex[1].xy.word, poly->vertex[2].xy.word);
            gte_nclip();
            poly->poly.tpage = (packet->uv[1].page & ~0x60) | 0x20;
            poly->poly.code = 0x3C;
            poly->poly.clut = packet->uv[0].page;
            gte_stopz(&area);
            if (area >= 0 || ((poly->poly.x0 & poly->poly.x1 & poly->poly.x2 & poly->poly.x3) & 0x8000)) {
                continue;
            }
            result = (btlEffectDrawGT4_t *)out;
            if (shaded == 0) {
                result->poly.u0 = packet->uv[0].u;
                result->poly.v0 = packet->uv[0].v;
                result->poly.u1 = packet->uv[1].u;
                result->poly.v1 = packet->uv[1].v;
                result->poly.u2 = packet->uv[2].u;
                result->poly.v2 = packet->uv[2].v;
                result->poly.u3 = packet->uv[3].u;
                result->poly.v3 = packet->uv[3].v;
                result->vertex[0].rgb.word = poly->vertex[0].rgb.word;
                result->vertex[1].rgb.word = poly->vertex[1].rgb.word;
                result->vertex[2].rgb.word = poly->vertex[2].rgb.word;
                result->vertex[3].rgb.word = poly->vertex[3].rgb.word;
                result->vertex[0].xy.word = poly->vertex[0].xy.word;
                result->vertex[1].xy.word = poly->vertex[1].xy.word;
                result->vertex[2].xy.word = poly->vertex[2].xy.word;
                result->vertex[3].xy.word = poly->vertex[3].xy.word;
            } else {
                BTL_GT4_SHADE_CLIPPED(0);
                BTL_GT4_SHADE_CLIPPED(1);
                BTL_GT4_SHADE_CLIPPED(2);
                BTL_GT4_SHADE_CLIPPED(3);
                result->vertex[0].xy.word = poly->vertex[0].xy.word;
                result->vertex[0].uv.coords = packet->uv[0].coords;
                result->vertex[1].xy.word = poly->vertex[1].xy.word;
                result->vertex[1].uv.coords = packet->uv[1].coords;
                result->vertex[2].xy.word = poly->vertex[2].xy.word;
                result->vertex[2].uv.coords = packet->uv[2].coords;
                result->vertex[3].xy.word = poly->vertex[3].xy.word;
                result->vertex[3].uv.coords = packet->uv[3].coords;
            }
            result->poly.tpage = poly->poly.tpage;
            result->poly.clut = poly->poly.clut;
            result->poly.code |= packet->header.code & 2;
            layer = *work->layerOverride;
            if (!layer) {
                layer = maxDepth + 256;
            }
            btlDrawClippedGT4(result, layer);
            out += sizeof(*result);
            if (overlayCount != 0) {
                result->poly.code |= 2;
                overlay->ft3.vertex[0].uv.coords = prim->gt4OverlayUV[0];
                overlay->ft3.vertex[1].uv.coords = prim->gt4OverlayUV[1];
                overlay->ft3.vertex[2].uv.coords = prim->gt4OverlayUV[2];
                overlay->extraUV.coords = prim->gt4OverlayUV[3];
                overlay->ft3.vertex[0].uv.v -= 128;
                overlay->ft3.vertex[1].uv.v -= 128;
                overlay->ft3.vertex[2].uv.v -= 128;
                overlay->extraUV.v -= 128;
                *(btlEffectDrawGT4Overlay_t *)out = *overlay;
                out += sizeof(*overlay);
            }
        }
        work->count = i;
        work->prims = (btlEffectDrawPrims_t *)out;
        work->commands = (btlEffectPackedPrims_t *)packet;
    }
}
#else
INCLUDE_ASM(btlDrawEffectNodesDrawC);
#endif
#undef BTL_GT4_TEXCOORD
#undef BTL_GT4_POSITION
#undef BTL_GT4_COLOR
#undef BTL_GT4_RAW_COLOR
#undef BTL_GT4_SHADE_CLIPPED

#ifdef NON_MATCHING
/* Packed primitive jump table and inlined projection scheduling/stack allocation (2000 positional words differ; 1992 vs. 2036 total) */
void *btlDrawEffectNodes(s32 *layerOverride, s32 layer, void *prims, s32 projMode)
{
    btlEffectNodeMatrix_t *node;
    MATRIX view;
    MATRIX identity;
    MATRIX active;
    s32 projection;
    s32 i;

    btlProjMode = projMode;
    node = btlEffectTable->nodeMatrices;
    projection = gteGetH();
    view = *btlGetViewMatrix();
    gte_SetRotMatrix(&view);
    gte_SetTransMatrix(&view);
    btlCalcEffectNodeMatrices();
    identity.m[0][0] = 4096;
    identity.m[0][1] = 0;
    identity.m[0][2] = 0;
    identity.m[1][0] = 0;
    identity.m[1][1] = 4096;
    identity.m[1][2] = 0;
    identity.m[2][0] = 0;
    identity.m[2][1] = 0;
    identity.m[2][2] = 4096;
    identity.t[0] = 0;
    identity.t[1] = 0;
    identity.t[2] = 0;
    view = *btlGetViewMatrix();
    PushMatrix();

    for (i = 0; i < btlEffectTable->dataCount; i++, node++) {
        btlInitEffectTableWork_t *effect;
        s32 kind;
        s32 scale;
        s32 scaleX, scaleY, scaleZ;

        if (node->bufIndex == -1) {
            continue;
        }
        effect = &btlEffectTable->objs[node->bufIndex];
        if (!(effect->flagsB & 1)) {
            continue;
        }
        if (!(effect->flagsB & 2)) {
            continue;
        }
        if (effect->effectNodesBuf < 2) {
            continue;
        }
        kind = (s8)(node->flags >> 24);
        scale = effect->scale;
        if (kind == 3 || kind == 47) {
            continue;
        }
        btlCalcEffectNodeMatrix(node, 0);
        if (node->sprObj == (btlSprObj_t *)-1) {
            continue;
        }
        view = *btlGetViewMatrix();
        active = *(effect->flagsB & 0x10 ? &identity : &view);
        btlDrawEffectNodesValueC = node->matrix;
        gte_SetRotMatrix(&active);
        gte_SetTransMatrix(&active);
        scale = scale * (s16)node->scaleD >> 12;
        scaleZ = (s16)node->scaleZ * scale >> 12;
        scaleX = (s16)node->scaleX * scale >> 12;
        scaleY = (s16)node->scaleY * scale >> 12;

        switch ((s8)(node->flags >> 24)) {
        case 0: {
            btlSprObj_t *mesh = node->sprObj;
            btlEffectPackedPrims_t *commands = mesh->commands;
            drawCmdWork_t *dst = drawCmdWork;
            btlScratchBuf_t *scratch = btlGetScratchBuf(0);
            u32 n;

            if (effect->flagsB & 0x40) {
                btlDrawEffectGround(mesh, &scratch->effectGround, dst);
            }
            for (n = 0; n < mesh->commandCount; n++) {
                btlEffectPolyScratch_t *work;

                switch (commands->header.code & ~2) {
                case 0x20:
                    commands = (void *)(&commands->f3 + 1);
                    break;
                case 0x30:
                    commands = (void *)(&commands->ft3 + 1);
                    break;
                case 0x34:
                case 0x39:
                    commands = (void *)(&commands->g4 + 1);
                    break;
                case 0x25:
                    work = &btlGetScratchBuf(0)->effectPoly;
                    btlInitPrimScratch(work, mesh, commands, prims, layerOverride, layer,
                                       effect, &node->matrix, scaleX, scaleY, scaleZ);
                    btlDrawEffectNodesDraw();
                    commands = work->commands;
                    n += work->count - 1;
                    break;
                case 0x2D:
                    work = &btlGetScratchBuf(0)->effectPoly;
                    btlInitPrimScratch(work, mesh, commands, prims, layerOverride, layer,
                                       effect, &node->matrix, scaleX, scaleY, scaleZ);
                    work->options[0] = effect->polyOptions[0];
                    work->options[1] = effect->polyOptions[1];
                    btlDrawEffectNodesDrawB();
                    commands = work->commands;
                    n += work->count - 1;
                    break;
                case 0x35:
                    work = &btlGetScratchBuf(0)->effectPoly;
                    btlInitPrimScratch(work, mesh, commands, prims, layerOverride, layer,
                                       effect, &node->matrix, scaleX, scaleY, scaleZ);
                    if (effect->flagsB & 0x40) {
                        btlProjectGroundGT3();
                    } else {
                        btlProjectEffectGT3();
                    }
                    commands = work->commands;
                    n += work->count - 1;
                    break;
                case 0x3C: {
                    btlEffectPolyScratch_t *state;
                    btlEffectPackedPrims_t *commandsSaved;
                    btlEffectDrawPrims_t *primsSaved;

                    work = &btlGetScratchBuf(0)->effectPoly;
                    btlInitPrimScratch(work, mesh, commands, prims, layerOverride, layer,
                                       effect, &node->matrix, scaleX, scaleY, scaleZ);
                    state = &btlGetScratchBuf(0)->effectPoly;
                    commandsSaved = state->commands;
                    primsSaved = state->prims;
                    btlGetScratchBuf(0);
                    state->count = 0;
                    state->commands = commandsSaved;
                    state->prims = primsSaved;
                    commands = work->commands;
                    n += work->count - 1;
                    break;
                }
                case 0x3D:
                    work = &btlGetScratchBuf(0)->effectPoly;
                    btlInitPrimScratch(work, mesh, commands, prims, layerOverride, layer,
                                       effect, &node->matrix, scaleX, scaleY, scaleZ);
                    btlDrawEffectNodesDrawC(effect);
                    commands = work->commands;
                    n += work->count - 1;
                    break;
                }
            }
            break;
        }
        case 2: {
            sprObj_t *sprite = &fldCharaSprPool->obj[node->spriteIndex];
            SVECTOR center = btlDrawEffectNodesValue[0];
            u32 depth;
            s32 priority;
            s16 spriteScale;

            gte_ldv0(&center);
            gte_rtps();
            gte_stsxy(&sprite->x);
            gte_stsz(&depth);
            priority = btlEffectNodeDrawFuncs[(effect->flagsB >> 7) & 3](depth, layer);
            sprite->colorR = (scaleX * 255) >> 12;
            sprite->colorG = (scaleY * 255) >> 12;
            sprite->colorB = (scaleZ * 255) >> 12;
            sprite->prio = priority;
            spriteScale = ((projection << 12) / (s32)depth) * node->nodeMatrixScaledBufB >> 12;
            sprite->scale = spriteScale * btlInitEffectTablePtrB >> 12;
            if (effect->flagsB & 0x4000) {
                sprite->flags |= 8;
            } else {
                sprite->flags &= ~8;
            }
            break;
        }
        case 5:
            efcField47DrawValueF[2] = (scaleZ * 255) >> 12;
            efcField47DrawValueF[0] = (scaleX * 255) >> 12;
            efcField47DrawValueF[1] = (scaleY * 255) >> 12;
            break;
        }
    }
    PopMatrix();
    view = *btlGetViewMatrix();
    gte_SetRotMatrix(&view);
    gte_SetTransMatrix(&view);
    return prims;
}
#else
INCLUDE_ASM(btlDrawEffectNodes);
#endif

INCLUDE_ASM(btlGetRecBufEntryProc);

void btlGetRecBufEntrySet(s32 index, s32 a2)
{
    btlRecBuf[index] = a2;
}

s32 btlGetRecBufEntry(s32 index)
{
    return btlRecBuf[index];
}

INCLUDE_ASM(btlGetRecBufEntryRun);

s32 btlGetRecBufEntryRet1(void)
{
    return 1;
}

INCLUDE_ASM(btlGetRecBufEntryRetGet);

char *btlGetRandBuf(void)
{
    return &btlRandBuf;
}

INCLUDE_ASM(btlGetRandBufGet);
INCLUDE_ASM(btlPickRandBufEntry);

char *btlSetRandBufEntry(s32 index, char a2)
{
    btlRandBuf[index] = a2;
    return btlRandBuf;
}

INCLUDE_ASM(btlSetRandBufEntryProc);
INCLUDE_ASM(btlCheckUnitAilmentIs);
INCLUDE_ASM(btlCheckUnitCharIs);
INCLUDE_ASM(btlCheckUnitStateIs);
INCLUDE_ASM(btlRandPickUnique);
INCLUDE_ASM(btlRandPickUniqueProc);
INCLUDE_ASM(btlRandPickUniqueProcB);
INCLUDE_ASM(btlRandPickUniqueProcC);
INCLUDE_ASM(btlInitEffectPoolProc);
INCLUDE_ASM(btlFusionSetupMembersProc);
