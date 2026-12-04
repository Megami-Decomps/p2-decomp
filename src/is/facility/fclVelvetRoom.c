#include "common.h"
#include "battle/btlAct.h"
#include "battle/btlBg.h"
#include "battle/btlBgTable22.h"
#include "battle/btlCamera.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlMain.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "camp/cmpStatus.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "contact/comCmd.h"
#include "contact/emtEmotion.h"
#include "debug/dbgHit.h"
#include "debug/dbgModelMenu.h"
#include "dungeon/cmbMap.h"
#include "effect/efcBufu.h"
#include "effect/efcEclipseMirror.h"
#include "effect/efcField01.h"
#include "effect/efcGry.h"
#include "effect/efcHolyArk.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcStagnantAir.h"
#include "effect/efcSummonGuards.h"
#include "event/eflwBranchFunc.h"
#include "event/evtAtex.h"
#include "event/evtModel.h"
#include "event/evtScript.h"
#include "facility/fclPersona.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldGroup.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "font/fontStrWidth.h"
#include "gte/gteMatrix.h"
#include "lib/libc/libc.h"
#include "lib/sceWave/sceWave.h"
#include "menu/menuCommon.h"
#include "menu/menuItem.h"
#include "menu/menuPartyStatus.h"
#include "menu/menuWin.h"
#include "menu/mmpAnalyzeMember.h"
#include "quest/qstEditor.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"
#include "shop/shopFee.h"
#include "shop/shopMain.h"
#include "shop/shopSell.h"
#include "sound/sndControl.h"
#include "status/stsStatus.h"
#include "system/sysItemCount.h"
#include "system/sysMain.h"

typedef struct fclSummonIcon_tag {
    s32 slot;
    s32 u;
    s32 v;
    s32 width;
    s32 height;
} fclSummonIcon_t;

static inline s32 fclSummonDoubleChannel(u8 channel)
{
    s32 doubled = channel * 2;
    return doubled < 255 ? doubled : 255;
}
static inline void fclSummonEffectDrawSetColor(fclSummonEffectDrawScratch_t *work,
                                               const btlEffectNodeMatricesWorkBHead_t *node)
{
    s32 scale = work->scale;
    work->red = (node->red * scale) >> 12;
    work->blue = (node->blue * scale) >> 12;
    work->green = (node->green * scale) >> 12;
}

static inline __attribute__((always_inline)) s32 casExchangeReadDigits(void)
{
    char *digit = casDigits;
    s32 i = 0;
    s32 value = 0;
    do {
        s32 place = menuPowInt(10, i);
        value += place * *digit;
        digit++;
        i++;
    } while (i != 7);
    return value;
}
static inline __attribute__((always_inline)) s32 casExchangeCapacity(void)
{
    s32 coins = 0;
    if (sysGameWork.money >= casCoinRate) {
        s32 affordable = sysGameWork.money / casCoinRate;
        s32 room = 9999999 - sysGameWork.delta;
        coins = affordable < room ? affordable : room;
    }
    return coins;
}
static inline __attribute__((always_inline)) void casExchangeWriteDigits(s32 value)
{
    char *digit;
    casDigitValue = value;
    for (digit = casDigits; digit != casDigits + 7; digit++)
        *digit = 0;
    /* The retail reset extends through the low halfword of the saved digit. */
    D_08D0788B[0] = 0;
    casDigitPrevPos[0] &= ~0xFFFF;
    for (digit = casDigits; digit != casDigits + 7 && value >= 0; digit++) {
        *digit = value % 10;
        value /= 10;
    }
}

static inline __attribute__((always_inline)) u32 fclCardPaintAlpha(s32 opacity, s32 scale)
{
    return (u32)(opacity * scale / 100) << 24;
}
static inline __attribute__((always_inline)) void fclCardPaintDrawRules(s16 x, s16 y, u32 color)
{
    s16 start = x + 0x18;
    s16 right = start + 0x4b;
    s16 bottom = y + 0x5c;
    s16 top;
    s16 topRight;

    menuDrawLineDstAlpha(0x34, start + 0x33, bottom, right, bottom, 0x878787, color);
    top = y + 0x49;
    topRight = start + 0x57;
    menuDrawLineDstAlpha(0x34, right, bottom, 480, bottom, color, color);
    menuDrawLineDstAlpha(0x34, start + 0x3f, top, topRight, top, 0x878787, color);
    menuDrawLineDstAlpha(0x34, topRight, top, 480, top, color, color);
}

static inline __attribute__((always_inline)) btlEffectBlock_t *
mdlGetEffectBlock(btlCalcEffectNodeMatricesWorkC_t *file, s16 index)
{
    return (btlEffectBlock_t *)((u8 *)file + file->directory[index].offset);
}
static inline __attribute__((always_inline)) u32
mdlGetEffectFormat(btlInitEffectTableWork_t *effect)
{
    btlCalcEffectNodeMatricesWorkC_t *file = effect->effectNodeMatricesPtrB;
    u32 header = file->words[0].word;

    if ((header & 0xFF) == 0x61) {
        header = mdlGetEffectBlock(file, effect->effectNodeMatricesValueE)->commands[0].word;
    }
    return (header >> 8) & 0xFF;
}
static inline __attribute__((always_inline)) btlEffectNodeMatrix_t *
mdlFindScaledNode(btlEffectNodeMatrix_t *node, s16 count, s16 owner, s16 key)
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

static inline __attribute__((always_inline)) void fclInitModelIdentity(MATRIX *matrix)
{
    matrix->m[0][0] = 4096;
    matrix->m[0][1] = 0;
    matrix->m[0][2] = 0;
    matrix->m[1][0] = 0;
    matrix->m[1][1] = 4096;
    matrix->m[1][2] = 0;
    matrix->m[2][0] = 0;
    matrix->m[2][1] = 0;
    matrix->m[2][2] = 4096;
}
static inline __attribute__((always_inline)) void fclInitModelScratch(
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
    work->depthToLayer = fclEffectDrawFuncs[(effect->flagsB >> 7) & 3];
    work->cull = effect->flagsB & 0x200;
    work->transform = transform;
}
static inline __attribute__((always_inline)) u32 fclModelVertexColor(u8 r, u8 g, u8 b)
{
    u32 color = btlBgInitNopIdCalc(r, g, b, 0);

    return color ? color | 0xFF000000 : 0;
}
static inline __attribute__((always_inline)) void fclProjectModelGT3(void)
{
    btlEffectPolyScratch_t *work = &btlGetScratchBuf(0)->effectPoly;
    btlEffectPackedGT3_t *packets = &work->commands->gt3;
    SVECTOR *vertices = work->vertices;
    s32 count = packets->header.count;
    btlEffectDrawGT3_t *output = &work->prims->gt3;
    btlEffectDrawGT3_t *tmp = &btlGetScratchBuf(0)->effectPoly.triangle;
    s32 i;

    for (i = 0; i < count; ++i, ++packets) {
        u32 depth;
        s32 area;

        gte_ldv0(&vertices[packets->index[0]]);
        gte_ldv1(&vertices[packets->index[1]]);
        gte_ldv2(&vertices[packets->index[2]]);
        efcModelSetMatrixProc(&gteV0.vx, work->transform);
        efcModelSetMatrixProc(&gteV1.vx, work->transform);
        efcModelSetMatrixProc(&gteV2.vx, work->transform);
        if (btlGetProjMode() != 2) {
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
            POLY_GT3 *poly = &output->poly;
            s32 depthLayer;
            s32 layer;
            s32 type;
            u32 color;
            drawCmd_t *cmd;

            tmp->tag = 0x09000000;
            tmp->poly.tpage = packets->uv[1].page;
            tmp->poly.clut = packets->uv[0].page;
            tmp->poly.code = (packets->header.code & 2) | 0x34;
            *output = *tmp;
            depthLayer = btlGetProjMode() != 2 ? (s32)depth / 4 + 0x100 : depth + 0x100;
            color = btlBgInitNopIdCalc(poly->r0, poly->g0, poly->b0, 255);
            layer = *work->layerOverride;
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
            if (btlGetProjMode() != 1) {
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
            cmd->vtx.tcv[0].color = fclModelVertexColor(poly->r0, poly->g0, poly->b0);
            cmd->vtx.tcv[1].color = fclModelVertexColor(poly->r1, poly->g1, poly->b1);
            cmd->vtx.tcv[2].color = fclModelVertexColor(poly->r2, poly->g2, poly->b2);
            output++;
        }
    }
    work->prims = (void *)output;
    work->commands = (void *)packets;
    work->count = i;
}
static inline __attribute__((always_inline)) s32 fclModelMaxDepth(s32 a, s32 b)
{
    return a > b ? a : b;
}
static inline __attribute__((always_inline)) void fclProjectModelGT4(void)
{
    btlEffectPolyScratch_t *work = &btlGetScratchBuf(0)->effectPoly;
    btlEffectPackedGT4_t *packets = &work->commands->gt4;
    SVECTOR *vertices = work->vertices;
    s32 count = packets->header.count;
    btlEffectDrawGT4_t *output = &work->prims->gt4;
    btlEffectDrawGT4_t *tmp = &btlGetScratchBuf(0)->effectPoly.gouraudQuad;
    s32 i;

    tmp->tag = 0x0C000000;
    for (i = 0; i < count; ++i, ++packets) {
        u32 depth, depth3;
        s32 depth0, depth1, depth2, area;

        gte_ldv0(&vertices[packets->index[0]]);
        gte_ldv1(&vertices[packets->index[1]]);
        gte_ldv2(&vertices[packets->index[2]]);
        efcModelSetMatrixProc(&gteV0.vx, work->transform);
        efcModelSetMatrixProc(&gteV1.vx, work->transform);
        efcModelSetMatrixProc(&gteV2.vx, work->transform);
        if (btlGetProjMode() != 2) {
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
        gte_stsxy3_gt4(&tmp->poly);
        gte_stsz(&depth);
        gte_stsz3(&depth0, &depth1, &depth2);
        gte_nclip();
        tmp->poly.r2 = packets->rgb[2].r * work->shadeR >> 12;
        tmp->poly.g2 = packets->rgb[2].g * work->shadeG >> 12;
        tmp->poly.b2 = packets->rgb[2].b * work->shadeB >> 12;
        gte_stopz(&area);
        if (!work->cull || area >= 0) {
            POLY_GT4 *poly = &output->poly;
            s32 depthLayer;
            s32 layer;
            s32 type;
            drawCmd_t *cmd;

            gte_ldv0(&vertices[packets->index[3]]);
            efcModelSetMatrixProc(&gteV0.vx, work->transform);
            if (btlGetProjMode() != 2) {
                gte_rtps();
            } else {
                gteRtpsMap();
            }
            tmp->poly.tpage = packets->uv[1].page;
            tmp->poly.clut = packets->uv[0].page;
            tmp->poly.r3 = packets->rgb[3].r * work->shadeR >> 12;
            tmp->poly.g3 = packets->rgb[3].g * work->shadeG >> 12;
            tmp->poly.b3 = packets->rgb[3].b * work->shadeB >> 12;
            tmp->vertex[3].uv = packets->uv[3];
            tmp->poly.code = (packets->header.code & 2) | 0x3C;
            gte_stsxy(&tmp->poly.x3);
            gte_stsz(&depth3);
            *output = *tmp;
            if (btlGetProjMode() != 2) {
                s32 d = fclModelMaxDepth(fclModelMaxDepth(depth3, depth2),
                                         fclModelMaxDepth(depth1, depth0));

                depthLayer = d / 4 + 0x100;
            } else {
                depthLayer = depth + 0x100;
            }
            layer = *work->layerOverride;
            if (!layer) {
                layer = depthLayer;
            }
            cmd = drawCmdAlloc(layer);
            cmd->layer = layer;
            cmd->color = -1U;
            cmd->flags = 1;
            cmd->vtx.tcv[0].u = poly->u0;
            cmd->vtx.tcv[0].v = poly->v0;
            cmd->vtx.tcv[1].u = poly->u1;
            cmd->vtx.tcv[1].v = poly->v1;
            cmd->vtx.tcv[2].u = poly->u2;
            cmd->vtx.tcv[2].v = poly->v2;
            cmd->vtx.tcv[3].u = poly->u3;
            cmd->vtx.tcv[3].v = poly->v3;
            if (btlGetProjMode() != 1) {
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
            cmd->vtx.tcv[3].x = poly->x3;
            cmd->vtx.tcv[3].y = poly->y3;
            cmd->vtx.tcv[0].color = fclModelVertexColor(poly->r0, poly->g0, poly->b0);
            cmd->vtx.tcv[1].color = fclModelVertexColor(poly->r1, poly->g1, poly->b1);
            cmd->vtx.tcv[2].color = fclModelVertexColor(poly->r2, poly->g2, poly->b2);
            cmd->vtx.tcv[3].color = fclModelVertexColor(poly->r3, poly->g3, poly->b3);
            output++;
        }
    }
    work->prims = (void *)output;
    work->commands = (void *)packets;
    work->count = i;
}
static inline __attribute__((always_inline)) void fclTransformModelVertex(
    SVECTOR *vertex, MATRIX *transform, MATRIX *translate, MATRIX *result)
{
    translate->t[0] = vertex->vx;
    translate->t[1] = vertex->vy;
    translate->t[2] = vertex->vz;
    fclInitModelIdentity(translate);
    gteSetPrimBlendProc(transform, translate, result);
    vertex->vx = result->t[0];
    vertex->vy = result->t[1];
    vertex->vz = result->t[2];
}
static inline __attribute__((always_inline)) void fclProjectModelFT4(void)
{
    btlEffectPolyScratch_t *work = &btlGetScratchBuf(0)->effectPoly;
    btlEffectPackedFT4_t *packets = &work->commands->ft4;
    SVECTOR *vertices = work->vertices;
    s32 count = packets->header.count;
    POLY_FT4 *output = &work->prims->ft4;
    POLY_FT4 *tmp = &btlGetScratchBuf(0)->effectPoly.quad;
    MATRIX translate, result;
    s32 i;

    for (i = 0; i < count; ++i, ++packets) {
        u32 depth;
        s32 area;
        MATRIX *transform;

        gte_ldv0(&vertices[packets->index[0]]);
        gte_ldv1(&vertices[packets->index[1]]);
        gte_ldv2(&vertices[packets->index[2]]);
        transform = work->transform;
        if (transform != NULL) {
            fclTransformModelVertex(&gteV0, transform, &translate, &result);
            transform = work->transform;
            if (transform != NULL) {
                fclTransformModelVertex(&gteV1, transform, &result, &translate);
                transform = work->transform;
                if (transform != NULL) {
                    fclTransformModelVertex(&gteV2, transform, &translate, &result);
                }
            }
        }
        gteRtptMap();
        tmp->u0 = packets->uv[0].u + (u8)work->options[0];
        tmp->v0 = packets->uv[0].v + (u8)work->options[1];
        tmp->u1 = packets->uv[1].u + (u8)work->options[0];
        tmp->v1 = packets->uv[1].v + (u8)work->options[1];
        tmp->u2 = packets->uv[2].u + (u8)work->options[0];
        tmp->v2 = packets->uv[2].v + (u8)work->options[1];
        tmp->r0 = packets->rgb.r * work->shadeR >> 12;
        tmp->g0 = packets->rgb.g * work->shadeG >> 12;
        tmp->b0 = packets->rgb.b * work->shadeB >> 12;
        gte_stsxy3_ft4(tmp);
        gte_stsz(&depth);
        gte_nclip();
        tmp->tpage = packets->uv[1].page;
        tmp->clut = packets->uv[0].page;
        gte_stopz(&area);
        if (!work->cull || area >= 0) {
            u32 color;
            s32 layer;
            drawCmd_t *cmd;
            s32 u0, u1, u2, u3, v0, v1, v2, v3;

            gte_ldv0(&vertices[packets->index[3]]);
            transform = work->transform;
            if (transform != NULL) {
                fclTransformModelVertex(&gteV0, transform, &result, &translate);
            }
            gteRtpsMap();
            tmp->u3 = packets->uv[3].u + (u8)work->options[0];
            tmp->v3 = packets->uv[3].v + (u8)work->options[1];
            tmp->code = (packets->header.code & 2) | 0x2C;
            gte_stsxy(&tmp->x3);
            tmp->tag = 0x09000000;
            *output = *tmp;
            work->depthToLayer(depth, work->layer);
            layer = (s32)depth / 4 + 0x100;
            color = output->r0 | (output->g0 << 8) | (output->b0 << 16) | 0xFF000000;
            cmd = drawCmdAlloc(layer);
            cmd->layer = layer;
            cmd->color = color;
            u0 = output->u0;
            u1 = output->u1;
            u2 = output->u2;
            u3 = output->u3;
            v0 = output->v0;
            v1 = output->v1;
            v2 = output->v2;
            v3 = output->v3;
            if (u1 >= u0) {
                ++u1;
            } else {
                ++u0;
            }
            if (u3 >= u2) {
                ++u3;
            } else {
                ++u2;
            }
            if (v1 >= v0) {
                ++v1;
            } else {
                ++v0;
            }
            if (v3 >= v2) {
                ++v3;
            } else {
                ++v2;
            }
            cmd->tv[0].u = u0;
            cmd->tv[0].v = v0;
            cmd->tv[1].u = u1;
            cmd->tv[1].v = v1;
            cmd->tv[2].u = u2;
            cmd->tv[2].v = v2;
            cmd->tv[3].u = u3;
            cmd->tv[3].v = v3;
            cmd->type = 0x10A;
            gteSetPrimBlend((output->tpage >> 5) & 3, cmd, 0);
            cmd->tv[0].x = output->x0;
            cmd->tv[0].y = output->y0;
            cmd->tv[1].x = output->x1;
            cmd->tv[1].y = output->y1;
            cmd->tv[2].x = output->x2;
            cmd->tv[2].y = output->y2;
            cmd->tv[3].x = output->x3;
            cmd->tv[3].y = output->y3;
            output++;
        }
    }
    work->commands = (void *)packets;
    work->prims = (void *)output;
    work->count = i;
}

INCLUDE_ASM(casCounterInit);
INCLUDE_ASM(casCounterMain);

void casStartInit(void)
{
}

void casStartUpdate(void)
{
    casNextState = 1;
}

void casExitInit(void)
{
}

INCLUDE_ASM(casExitUpdate);

void casStateInitNopId8(void)
{
}

INCLUDE_ASM(casTradeDecideInit);
INCLUDE_ASM(casDrawDigits);
INCLUDE_ASM(casBuyDecideUpdate);
INCLUDE_ASM(casTradeDecideUpdate);
INCLUDE_ASM(casBuyDecideInit);

#ifdef NON_MATCHING
/* 52 aligned diffs: icon dispatch, loop scheduling, and saved registers (120 vs 122 words) */
void casPrizeSetupUpdate(void)
{
    s32 icon = 6;
    s32 kind = scrGetWorkReg(5) % 10 - 1;
    s32 prizeSet = casPrizeSet;
    casPrizeSet_t *set = casPrizeSets + prizeSet;
    u16 *items;
    s32 count;
    s32 selected = 0;

    casMenuMove.prizeKind = kind;
    count = set->count;
    items = set->items;
    if (kind != 2) {
        icon = 3;
        if (kind != 3) {
            icon = 0;
            if (kind != 0) {
                icon = -1;
            }
        }
    }
    if (__builtin_expect(count > 0, 0)) {
        if (icon >= 0) {
            u16 *item = items;
            s32 i = 0;
            s16 *clear = fldLocation.itemSelectWork;
            s16 *out = clear;
            s16 empty = -1;

            do {
                *clear = empty;
                if (icon != menuGetItemIconId(item[1])) {
                    continue;
                }
                ++selected;
                *out++ = item[1];
            } while (++i, ++clear, i != count && (++item, 1));
        } else {
            s16 *clear = fldLocation.itemSelectWork;
            u16 *item = items;
            s32 i = 0;
            s16 *out = clear;

            do {
                u32 id;

                *clear++ = -1;
                ++i;
                id = items[i];
                if ((u16)(id - 0xD2) < 0xF2E) {
                    *out++ = id;
                    ++selected;
                }
            } while (count != i);
        }
    }
    casMenuMove.prizeCount = selected;
    menuMoneyWinSetText(casTradeHelp);
    casNextState = 4;
    casPanelFlags &= ~16;
    casMenuMove.prizeCursor = 0;
    casMenuMove.prizeTop = 0;
    casMenuMove.menuLowShown = 0;
}
#else
INCLUDE_ASM(casPrizeSetupUpdate);
#endif

INCLUDE_ASM(casMenuUpdate);
INCLUDE_ASM(casSetPanels);

void casPrizeListInit(void)
{
    casSetPanels(1);
}

void casPrizeSetupInit(void)
{
    casSetPanels(16);
}

INCLUDE_ASM(casMenuInit);
INCLUDE_ASM(casCalcExchangeMax);

#ifdef NON_MATCHING
/* float/initializer pools and regalloc/scheduling (1535 words differ; -48 words) */
void casCounterDraw(void)
{
    if ((u32)(casNextState - 3) < 2) {
        drawButtonPrompt(0x14, 383, 6, 0);
        drawButtonPrompt(0x14, 431, 6, 1);
    }
    if (casPanelFlags & 0x100) {
        u32 color;

        if (shopDrawOneTimeListValueB[0] < 0) {
            shopDrawOneTimeListCountB.count -= 15;
            if (shopDrawOneTimeListCountB.count < 0) {
                shopDrawOneTimeListValueB[0] = 0;
                shopDrawOneTimeListCountB.count = 0;
            }
        } else if (shopDrawOneTimeListValueB[0] > 0) {
            shopDrawOneTimeListCountB.count += 15;
            if (shopDrawOneTimeListCountB.count > 128) {
                shopDrawOneTimeListCountB.count = 128;
                shopDrawOneTimeListValueB[0] = 0;
            }
        }
        color = (u32)(u8)shopDrawOneTimeListCountB.count << 24;
        menuDrawRect(0x1C, 0, 0, 480, 272, color, color, color, color);
    }
    if (casPrizeShown) {
        s32 x = casPrizeMove.x >> 16;
        s32 y = casPrizeMove.y >> 16;
        s32 kind = casPrizeKind;
        s32 icon, ownedLabel, priceLabel, coinLabel, itemLabel;
        f32 headerY, counterY;
        s32 row, rowY, textY, iconY;
        s32 total;

        menuDrawFilledFrame(0x3B, x, y, 464, 17, 0xCA1E1AB9, 0xCA3C38D7);
        menuDrawFilledFrame(0x3B, x, y + 19, 464, 104, 0xCA1E1AB9, 0xCA000000);
        menuDrawLine(0x3B, x + 461, y + 20, x + 461, y + 123, 0xCA1E1AB9, 0xCA1E1AB9);
        if (kind == 0 || kind == 3) {
            menuDrawFilledFrame(0x3B, x, y + 125, 464, 37, 0xE607084F, 0xCA3C38D7);
        } else {
            menuDrawFilledFrame(0x3B, x, y + 125, 464, 19, 0xE607084F, 0xCA3C38D7);
        }
        icon = menuGetItemIconId(fldLocation.mmpAnalyzeRecBuf[casPrizeTop]);
        ownedLabel = shopGetPictureSlotGet(8);
        priceLabel = shopGetPictureSlotGet(8);
        coinLabel = shopGetPictureSlotGet(8);
        itemLabel = shopGetPictureSlotGet(8);
        counterY = y + 2;
        drawCmdCreateSprite(0x76, 0x3A, -1, 134.0f, 64.0f, 48.0f, 16.0f, x + 296, counterY);
        headerY = y + 1;
        drawCmdCreateSprite(ownedLabel, 0x3A, -1, 0.0f, 48.0f, 40.0f, 16.0f, x + 358, headerY);
        drawCmdCreateSprite(priceLabel, 0x3A, -1, 40.0f, 48.0f, 48.0f, 16.0f, x + 410, headerY);
        if (casPrizeKind == 0) {
            drawCmdCreateSprite(coinLabel, 0x3A, -1, 232.0f, 16.0f, 48.0f, 16.0f, x + 59, headerY);
        } else if (casPrizeKind == 3) {
            drawCmdCreateSprite(itemLabel, 0x3A, -1, 232.0f, 48.0f, 48.0f, 16.0f, x + 67, headerY);
        } else if (icon == 4 || icon == 6) {
            drawCmdCreateSprite(0x76, 0x3A, -1, 176.0f, 80.0f, 56.0f, 16.0f, x + 56, headerY);
            drawCmdCreateSprite(0x76, 0x3A, -1, 128.0f, 96.0f, 96.0f, 16.0f, x + 191, headerY);
        } else if ((u32)(icon - 13) < 3) {
            drawCmdCreateSprite(0x76, 0x3A, -1, 16.0f, 96.0f, 32.0f, 16.0f, x + 61, headerY);
            drawCmdCreateSprite(0x76, 0x3A, -1, 80.0f, 80.0f, 48.0f, 16.0f, x + 185, headerY);
            drawCmdCreateSprite(0x76, 0x3A, -1, 96.0f, 96.0f, 32.0f, 16.0f, x + 250, headerY);
        } else {
            drawCmdCreateSprite(0x76, 0x3A, -1, 0.0f, 80.0f, 32.0f, 16.0f, x + 67, headerY);
            drawCmdCreateSprite(0x76, 0x3A, -1, 32.0f, 80.0f, 48.0f, 16.0f, x + 185, headerY);
            drawCmdCreateSprite(0x76, 0x3A, -1, 192.0f, 16.0f, 32.0f, 16.0f, x + 249, counterY);
        }
        total = casPrizeCount;
        if (total >= 7) {
            s32 step = 0x280000 / (total - 6);
            s32 offset = step * casPrizeTop >> 16;
            s32 scrollY;

            if (casPrizeTop + casPrizeCursor < total) {
                scrollY = y + offset + 20;
            } else {
                scrollY = y + 60;
            }
            menuDrawRect(0x3B, x + 462, scrollY, 2, 63,
                         0xFF1E2DEB, 0xFF1E2DEB, 0xFF1E2DEB, 0xFF1E2DEB);
        } else {
            menuDrawRect(0x3B, x + 462, y + 20, 2, 103,
                         0xFF1E2DEB, 0xFF1E2DEB, 0xFF1E2DEB, 0xFF1E2DEB);
        }
        rowY = y + 23;
        textY = y + 22;
        iconY = y + 21;
        for (row = 0; row < 6; ++row, rowY += 17, textY += 17, iconY += 17) {
            s16 id, cost;
            s32 color, rowMode;
            s32 detailX = x + 413;
            char *elements[20];
            itemRec_t *item;
            f32 textDrawY;

            if (row >= casPrizeCount) {
                break;
            }
            id = fldLocation.mmpAnalyzeRecBuf[casPrizeTop + row];
            if (id == -1) {
                break;
            }
            cost = datGetItemRec(id)->price / 10;
            if ((s32)sysGameWork.delta >= cost) {
                color = -1;
                rowMode = 2;
                if ((s32)sysGameWork.delta < (s32)(cost + casCoinCount)) {
                    color = 0xFF105A2E;
                    if (!shopGetPendingItemCount(id)) {
                        color = 0xFF4B4B4B;
                        rowMode = 1;
                    }
                }
            } else {
                color = 0xFF4B4B4B;
                rowMode = 1;
            }
            if (row == casPrizeCursor) {
                if (color == -1 || color == (s32)0xFF105A2E) {
                    color = 0xFF27E072;
                }
                menuDrawPanelBg(0x39, x + 3, iconY, 456, 16, casCounterDrawFlagB, rowMode);
                if (rowMode == 2) {
                    shopDrawListArrows(0x2B, x + 413, rowY, 0);
                }
            }
            menuDrawItemTypeIcon(id, 0x31, x + 5, iconY, color);
            memcpy(elements, casCounterDrawTable, sizeof(elements));
            item = &datItemRecs[id & 0xFFF];
            icon = menuGetItemIconId(id);
            textDrawY = textY;
            if (casPrizeKind != 0 && casPrizeKind != 3) {
                if (icon == 4 || icon == 6) {
                    const itemRec_t *equipment = &datItemRecs[id];
                    s32 i;
                    s32 statX = x + 197;

                    for (i = 0; i < 5; ++i, statX += 19) {
                        s32 value = equipment->memberParam[i / 2] >> ((i % 2) * 4) & 15;

                        if (value == 0) {
                            drawCmdCreateSprite(0x2D, 0x31, color, 112.0f, 0.0f, 8.0f, 12.0f, statX, rowY);
                        } else {
                            menuDrawDigitsColor(value, 0x31, statX + 2, rowY, color);
                        }
                    }
                } else if ((u32)(icon - 13) < 3) {
                    s32 stat = item->statAdd2;
                    s32 restriction;

                    menuDrawDigitsColor(stat < 999 ? stat : 999, 0x31, x + 213, rowY, color);
                    restriction = item->memberMask >> 6;
                    if (restriction == 1 || restriction == 2) {
                        fontDrawStr(datGetName(21, restriction + 12), x + 258, textY,
                                    14, 14, 0x31, color, -1, 1);
                    } else {
                        drawCmdCreateSprite(0x2D, 0x31, color, 112.0f, 0.0f, 8.0f, 12.0f, x + 262, textDrawY);
                    }
                } else {
                    s32 stat = item->statAdd0;

                    menuDrawDigitsColor(stat < 999 ? stat : 999, 0x31, x + 217, rowY + 2, color);
                    fontDrawStr(elements[item->index], x + 260, textY, 14, 14, 0x31, color, -1, 1);
                }
            }
            if (id != -1) {
                s32 owned = sysGetItemCount(id);

                if ((u32)(id - 76) < 638) {
                    owned += sysCountEquippedItem(id);
                }
                menuDrawAmount(owned, 0x31, x + 338, rowY, color);
            }
            menuDrawAmount(cost, 0x31, x + 409, rowY, color);
            drawCmdCreateSprite(shopGetPictureSlotGet(0), 0x33, 0x24FFFFFF,
                                0.0f, 0.0f, 44.0f, 14.0f, detailX, textDrawY);
            if (shopGetPendingItemCount(id) != 0 || color == (s32)0xFF27E072) {
                drawCmdCreateSprite(0x2D, 0x31, 0xFF27E072, 120.0f, 0.0f, 8.0f, 12.0f, x + 423, rowY);
                menuDrawAmount(shopGetPendingItemCount(id), 0x31, x + 451, rowY, 0xFF27E072);
            }
            if (row == casPrizeCursor) {
                char *name = NULL;

                if (id < 0x1000) {
                    name = datGetName(13, id & 0xFFF);
                } else if (id < 0x2000) {
                    name = datGetName(9, id & 0xFFF);
                } else if (id < 0x3000) {
                    name = datGetName(7, id & 0xFFF);
                }
                if (name != NULL) {
                    fontDrawStr(name, x + 5, y + 127, 14, 14, 0x31, 0xCA07084F, -1, 65);
                }
            }
        }
        if (casNextState == 4) {
            menuUpdateCursorBlink(&casCounterDrawFlagB);
        } else {
            casCounterDrawFlagB = 0;
        }
    }
    if (casCoinShown) {
        s32 x = casCoinMove.x >> 16;
        s32 y = casCoinMove.y >> 16;
        s32 title = shopGetPictureSlotGet(8);
        s32 rate = shopGetPictureSlotGet(8);
        s32 coins = shopGetPictureSlotGet(8);
        s32 countBg = shopGetPictureSlotGet(1);
        s32 countFrame = shopGetPictureSlotGet(1);
        s32 digitOffsets[] = {0, 8, 16, 29, 37, 45, 58};
        f32 labelY;
        f32 countY;
        f32 countX;
        f32 phase;
        s32 opacity;

        menuDrawFilledFrame(0x3B, x, y, 464, 17, 0xCA1E1AB9, 0xCA3C38D7);
        menuDrawFilledFrame(0x3B, x, y + 19, 464, 53, 0xCA1E1AB9, 0xCA000000);
        menuDrawLine(0x3B, x + 461, y + 20, x + 461, y + 72, 0xCA1E1AB9, 0xCA1E1AB9);
        menuDrawRect(0x3B, x + 462, y + 20, 2, 52, 0xFF1E2DEB, 0xFF1E2DEB, 0xFF1E2DEB, 0xFF1E2DEB);
        labelY = y + 1;
        drawCmdCreateSprite(title, 0x39, -1, 192.0f, 32.0f, 32.0f, 16.0f, x + 67, labelY);
        drawCmdCreateSprite(rate, 0x39, -1, 152.0f, 16.0f, 32.0f, 16.0f, x + 306, labelY);
        drawCmdCreateSprite(coins, 0x39, -1, 224.0f, 32.0f, 56.0f, 16.0f, x + 386, labelY);
        menuDrawItemIcon(2, 0x39, x + 5, y + 38, -1);
        countY = y + 38;
        fontDrawStr(casCounterStrTable, x + 25, y + 38, 14, 14, 0x39, -1, -1, 10);
        drawCmdCreateSprite(0x31, 0x39, -1, 0.0f, 0.0f, 16.0f, 16.0f, x + 293, countY);
        menuDrawAmount(100, 0x39, x + 338, y + 40, -1);
        drawCmdCreateSprite(0x2D, 0x39, -1, 120.0f, 0.0f, 8.0f, 12.0f, x + 342, y + 40);
        casDrawDigits(casCoinCount, 0x39, x + 440, y + 40);
        shopDrawCountArrows(0x39, x - digitOffsets[casDigitCursor] + 439, y + 26);
        countX = x + 370;
        drawCmdCreateSprite(countFrame, 0x3A, -1, 0.0f, 16.0f, 88.0f, 16.0f, countX, countY);
        if (sysGetFrameInterval() == 0) {
            phase = (f32)((u32)sysTaskFrameCount % 60);
        } else {
            phase = (f32)((u32)sysTaskFrameCount % 30) * 2.0f;
        }
        if (phase <= 20.0f) {
            opacity = phase * 5.0f;
        } else {
            opacity = (60.0f - phase) * 2.5f;
        }
        opacity = (opacity * 204) / 100;
        drawCmdCreateSprite(countBg, 0x3A, 0xFF000000, 0.0f, 0.0f, 88.0f, 16.0f, countX, countY);
        drawCmdCreateSprite(countBg, 0x3A, ((u32)opacity << 24) | 0xFFFFFF,
                            0.0f, 0.0f, 88.0f, 16.0f, countX, countY);
    }
    menuDrawFacilityPartyStatus();
    {
        s32 arrows[] = {18, 19, 20};
        u32 colors[] = {0xFF878787, 0xFF4CCEFF, 0xFF27E072, 0xFFB8B8B8, 0xFF2900FE};
        s16 id = fldLocation.mmpAnalyzeRecBuf[casPrizeTop + casPrizeCursor];
        u32 i;

        if (casPrizeKind == 0 || casPrizeKind == 3 || !casPrizeShown) {
            return;
        }
        for (i = 0; i < casMemberCount; ++i) {
            s32 slots[2][8];
            sysGameRec_t *member;
            sysGameRec_t current, proposed, preview;
            u32 x, y;
            s32 icon, category;
            s32 *slot;
            s16 before, after;
            s32 arrow;
            u32 color;

            menuGetPartyStatusPos(i, &x, &y);
            memcpy(slots, casCounterDrawInitB, sizeof(slots));
            icon = menuGetItemIconId(id);
            if (icon == 7 || icon == 9 || icon == 10 || icon == 8 || icon == 11 || icon == 12) {
                category = 0;
            } else if ((u32)(icon - 13) < 3 || icon == 4 || icon == 6) {
                category = 1;
            } else {
                category = 2;
            }
            member = &sysGameWork.member[D_08D078B4[i]];
            if (category < 2) {
                for (slot = slots[category]; *slot != -1; ++slot) {
                    if (member->equip[*slot] == id) {
                        break;
                    }
                }
                if (*slot != -1 || member->equip[4] == id) {
                    fontDrawEventStr(evtMesGetEntry(&shopMesTable, 12), x + 18, y + 22,
                                     14, 14, 0x1C, colors[1], 0x1103, 3);
                    continue;
                }
                if (sysPreviewMemberEquip(&preview, member, id) == 0) {
                    stsPreviewPartyEquip(i, member->refreshMemberStatsCount, &current);
                    before = current.battleStats[category];
                    stsPreviewPartyEquip(i, id, &proposed);
                    after = proposed.battleStats[category];
                    if (after == before) {
                        color = colors[3];
                        arrow = 1;
                    } else if (after <= before) {
                        color = colors[4];
                        arrow = 2;
                    } else {
                        color = colors[2];
                        arrow = 0;
                    }
                    menuDrawAmount(before, 0x1C, x + 36, y + 24, -1);
                    menuDrawAmount(after, 0x1C, x + 76, y + 24, color);
                    drawCmdCreateSprite(0x2D, 0x1C, color, arrows[arrow] * 8, 0.0f, 8.0f, 12.0f,
                                        (s32)(x + 36), (s32)(y + 24));
                    continue;
                }
            }
            fontDrawEventStr(evtMesGetEntry(&shopMesTable, 13), x + 12, y + 22,
                             14, 14, 0x1C, colors[0], 0x1103, 4);
        }
    }
}
#else
INCLUDE_ASM(casCounterDraw);
#endif

INCLUDE_ASM(casPrizeListUpdate);

#ifdef NON_MATCHING
/* control-flow/register scheduling and split digit-clear symbols (777 words differ; 875 vs 877 words) */
s32 casExchangeInput(void)
{
    s32 moving;
    char *digit;
    s32 i;

    menuPowInt(10, casDigitCursor);
    moving = menuMoveUpdate(5, &casCoinMove);
    if (moving != 0)
        return moving;
    menuSetMoneyDelta(-casBuyCost);
    i = 0;
    casDigitValue = 0;
    digit = casDigits;
    do {
        s32 place = menuPowInt(10, i);
        casDigitValue += place * *digit;
        digit++;
        i++;
    } while (i != 7);

    if (sysPadCheckTrigger(0x4000)) {
        shopSetPurposeHelp();
        casNextState = 7;
        sndPlaySe(0, 1);
        casKeyRepeat = 0;
        casDigitPrevPos[0] = 0;
        casDigitCursor = 0;
        casCoinCount = 0;
        casBuyCost = 0;
        casDigitPos = 0;
        casDigitValue = 0;
        for (digit = casDigits; digit != casDigits + 7; digit++)
            *digit = 0;
        casCoinShown = 0;
        casPanelFlags &= ~8;
        casCoinPanelFlag = 0;
    } else if (sysPadCheckTrigger(0x2000)) {
        if (casBuyCost == 0) {
            sndPlaySe(0, 4);
        } else {
            shopSetCheckoutLabel();
            casNextState = 5;
            sndPlaySe(0, 0);
        }
    } else if (sysPadGetRepeatBits(0x80)) {
        s32 prev = casDigitPos;
        casDigitPrevPos[0] = prev;
        casDigitPos = prev + 1;
        if (casDigitPos >= 7) {
            if (casKeyRepeat != 0)
                casDigitPos = prev;
            else
                casDigitPos = 0;
        }
        if (prev != casDigitPos)
            sndPlaySe(0, 2);
        casKeyRepeat = 1;
    } else if (sysPadGetRepeatBits(0x20)) {
        s32 prev = casDigitPos;
        casDigitPrevPos[0] = prev;
        casDigitPos = prev - 1;
        if (casDigitPos < 0) {
            if (casKeyRepeat != 0)
                casDigitPos = prev;
            else
                casDigitPos = 6;
        }
        if (prev != casDigitPos)
            sndPlaySe(0, 2);
        casKeyRepeat = 1;
    } else if (sysPadGetRepeatBits(0x10)) {
        s32 place;
        s32 affordable, room;
        s32 limit;
        if (sysGameWork.money < casCoinRate) {
            if (!casKeyRepeat)
                sndPlaySe(0, 4);
            casKeyRepeat = 1;
            goto finish;
        }
        place = menuPowInt(10, casDigitPos);
        affordable = sysGameWork.money / casCoinRate;
        room = 9999999 - sysGameWork.delta;
        limit = affordable < room ? affordable : room;
        if (limit >= place) {
            s32 oldValue, raisedValue;
            s32 raisedDigit;
            s32 maxDigit;
            s32 base;
            s32 saturate;
            s32 limitAfter;

            casDigitPrevPos[0] = casDigits[casDigitPos];
            oldValue = casExchangeReadDigits();
            limitAfter = casExchangeCapacity();
            casDigits[casDigitPos]++;
            raisedValue = casExchangeReadDigits();
            casDigits[casDigitPos]--;
            raisedDigit = casDigits[casDigitPos] + 1;
            saturate = (casDigitPos == casMaxDigits) & (raisedValue > limitAfter);
            limitAfter = casExchangeCapacity();
            base = casExchangeReadDigits();
            place = menuPowInt(10, casDigitPos);
            base -= place * casDigits[casDigitPos];
            maxDigit = 0;
            for (i = 0; i != 10; i++) {
                place = menuPowInt(10, casDigitPos);
                if (limitAfter < base + place * i)
                    break;
                maxDigit = i;
            }
            if (maxDigit < raisedDigit) {
                if (casKeyRepeat != 0) {
                    casDigits[casDigitPos] = casDigitPrevPos[0];
                } else if (saturate) {
                    s32 value = casExchangeCapacity();
                    casExchangeWriteDigits(value);
                    if (oldValue != casExchangeReadDigits())
                        sndPlaySe(0, 2);
                    else if (!casKeyRepeat)
                        sndPlaySe(0, 4);
                    casKeyRepeat = 1;
                    goto finish;
                } else {
                    casDigits[casDigitPos] = 0;
                }
            } else {
                casDigits[casDigitPos]++;
            }
            if (!saturate && casDigits[casDigitPos] != casDigitPrevPos[0]) {
                sndPlaySe(0, 2);
                shopSetCountArrows(1, 0);
            }
        } else {
            s32 oldValue = casExchangeReadDigits();
            s32 value = casExchangeCapacity();
            casExchangeWriteDigits(value);
            if (oldValue != casExchangeReadDigits())
                sndPlaySe(0, 2);
            else if (!casKeyRepeat)
                sndPlaySe(0, 4);
        }
        casKeyRepeat = 1;
    } else if (sysPadGetRepeatBits(0x40)) {
        s32 oldValue = casExchangeReadDigits();
        s32 newValue;
        s32 place, affordable, room, limit;
        if (sysGameWork.money < casCoinRate) {
            if (!casKeyRepeat)
                sndPlaySe(0, 4);
            casKeyRepeat = 1;
            goto finish;
        }
        place = menuPowInt(10, casDigitPos);
        affordable = sysGameWork.money / casCoinRate;
        room = 9999999 - sysGameWork.delta;
        limit = affordable < room ? affordable : room;
        if (limit >= place) {
            s32 pos = casDigitPos;
            s32 prev = casDigits[pos];
            casDigitPrevPos[0] = prev;
            if (prev - 1 >= 0) {
                casDigits[pos] = prev - 1;
            } else if (casKeyRepeat != 0) {
                casDigits[pos] = prev;
            } else if (pos != casMaxDigits) {
                s32 base;
                s32 maxDigit = 0;
                if (sysGameWork.money < casCoinRate)
                    limit = 0;
                base = casExchangeReadDigits();
                place = menuPowInt(10, casDigitPos);
                base -= place * casDigits[casDigitPos];
                for (i = 0; i != 10; i++) {
                    place = menuPowInt(10, casDigitPos);
                    if (limit < base + place * i)
                        break;
                    maxDigit = i;
                }
                casDigits[pos] = maxDigit;
            } else {
                if (sysGameWork.money < casCoinRate)
                    limit = 0;
                casExchangeWriteDigits(limit);
                newValue = casExchangeReadDigits();
                goto compare_down;
            }
            if (casDigits[casDigitPos] != casDigitPrevPos[0]) {
                sndPlaySe(0, 2);
                shopSetCountArrows(0, 1);
            }
        } else {
            if (sysGameWork.money < casCoinRate)
                limit = 0;
            casExchangeWriteDigits(limit);
            newValue = casExchangeReadDigits();
compare_down:
            if (oldValue != newValue)
                sndPlaySe(0, 2);
            else if (!casKeyRepeat)
                sndPlaySe(0, 4);
        }
        casKeyRepeat = 1;
    } else if (!sysPadCheckHeld(0x10) && !sysPadCheckHeld(0x40) &&
               !sysPadCheckHeld(0x80) && !sysPadCheckHeld(0x20)) {
        casKeyRepeat = 0;
    }

finish:
    casDigitValue = 0;
    digit = casDigits;
    i = 0;
    do {
        s32 place = menuPowInt(10, i);
        casDigitValue += place * *digit;
        digit++;
        i++;
    } while (i != 7);
    casCoinCount = casDigitValue;
    casDigitCursor = casDigitPos;
    casBuyCost = casCoinRate * casDigitValue;
    return casBuyCost;
}
#else
INCLUDE_ASM(casExchangeInput);
#endif

INCLUDE_ASM(fclSummonBuildItemList);
INCLUDE_ASM(fclSummonBuildStatItemList);

#ifdef NON_MATCHING
/* Float pool relocations, scheduling, and spills (667 words differ; 723 vs 713 words) */
void fclSummonDrawLists(s32 arg)
{
    fclSummonPanelsWork_t *panels = &fclSummonSetPanelsFlagB;
    const u32 outline = 0xCA1E1AB9;
    const u32 fill = 0xCA3C38D7;
    const u32 bg = 0xCA000000;
    const u32 divider = 0xFF1E2DEB;
    s32 leftX;
    s32 topY;
    s16 frameY;
    s16 lineY;
    s16 lineEndY;
    s16 leftDividerX;
    s16 rightX;
    s16 rightDividerX;
    s16 arcanaTextX;
    u16 arcanaTextY;
    s32 arcanaAmountX;
    s32 listY;
    s32 iconY;
    s32 firstRowY;
    s32 rowY;
    s32 baseX;
    s32 watermarkPic;
    s32 arcanaPic;
    s32 countPic;
    s32 levelPic;
    s32 personaPic;
    s32 arcanaLabelPic;
    s32 costPic;
    s32 i;
    f32 watermarkY;
    f32 headingY;
    f32 arcanaIconX;

    if (!(fclSummonPanelFlags & 0x10)) {
        return;
    }

    leftX = panels->titleMove.x >> 16;
    topY = panels->titleMove.y >> 16;
    watermarkPic = shopGetPictureSlot(9);
    arcanaPic = shopGetPictureSlot(6);
    countPic = shopGetPictureSlot(6);
    levelPic = shopGetPictureSlot(6);
    personaPic = shopGetPictureSlot(6);
    arcanaLabelPic = shopGetPictureSlot(6);
    costPic = shopGetPictureSlot(6);

    menuDrawFilledFrame(0x3B, leftX, topY, 127, 17, outline, fill);
    frameY = topY + 19;
    menuDrawFrame(0x3A, leftX, frameY, 127, 172, outline);
    menuDrawRect(0x3B, leftX, frameY, 127, 172, bg, bg, bg, bg);
    leftDividerX = leftX + 124;
    lineY = topY + 20;
    lineEndY = topY + 191;
    arcanaTextX = leftX + 39;
    menuDrawLine(0x3A, leftDividerX, lineY, leftDividerX, lineEndY, outline, outline);
    iconY = topY + 22;
    watermarkY = iconY;
    shopSetCountArrowsDraw(0x39, leftX + 125, topY + 20, 2, 171,
                           panels->arcanaTop - 1, panels->arcanaCursor, panels->arcanaCount - 1, 10, 255);
    drawCmdCreateSprite(watermarkPic, 0x3A, 0x24FFFFFF, 0.0f, 0.0f, 44.0f, 167.0f, leftX + 76, watermarkY);
    headingY = topY + 1;
    drawCmdCreateSprite(arcanaPic, 0x3A, -1, 0.0f, 0.0f, 48.0f, 16.0f, leftX + 17, headingY);
    drawCmdCreateSprite(countPic, 0x3A, -1, 48.0f, 0.0f, 48.0f, 16.0f, leftX + 73, headingY);

    firstRowY = topY + 21;
    arcanaTextY = firstRowY;
    rowY = firstRowY;
    arcanaAmountX = leftX + 118;
    arcanaIconX = leftX + 82;
    i = 0;
    do {
        s32 style = 1;
        u32 color = 0xFFFFFFFF;
        s32 amount = sysGetItemCount(i + panels->arcanaTop + 0x2000);
        const fclSummonPanelsWork_t *rowPanels;
        s32 amountY;

        if (amount != 0) {
            style = 2;
            if (panels->arcanaCursor == i) {
                color = 0xFF27E072;
            }
        } else {
            color = 0xFF4B4B4B;
        }
        rowPanels = lit_InitSummonDrawLists_08c12e74;
        amountY = rowY + 2;
        fontDrawStrCenter(datGetName(0x13, rowPanels->arcanaTop + i), arcanaTextX, arcanaTextY,
                          14, 14, 0x31, color, -1, 5);
        drawCmdCreateSprite(45, 0x31, color, 120.0f, 0.0f, 8.0f, 12.0f, arcanaIconX, amountY);
        menuDrawAmount(amount, 0x31, arcanaAmountX, amountY, color);
        if (rowPanels->arcanaCursor == i) {
            menuDrawPanelBg(0x39, leftX + 3, rowY, 119, 16, rowPanels->arcanaBlink.anim, style);
        }
        rowY += 17;
        arcanaTextY += 17;
    } while (++i != 10);

    baseX = panels->titleMove.x >> 16;
    rightX = baseX + 130;
    menuDrawFilledFrame(0x3B, rightX, topY, 258, 17, outline, fill);
    menuDrawRect(0x3B, rightX, frameY, 258, 172, bg, bg, bg, bg);
    menuDrawFrame(0x3A, rightX, frameY, 258, 172, outline);
    rightDividerX = rightX + 255;
    menuDrawLine(0x3A, rightDividerX, lineY, rightDividerX, lineEndY, outline, outline);
    menuDrawRect(0x3B, rightX + 256, lineY, 2, 171, divider, divider, divider, divider);
    drawCmdCreateSprite(watermarkPic, 0x3A, 0x24FFFFFF, 0.0f, 0.0f, 44.0f, 167.0f, baseX + 337, watermarkY);
    drawCmdCreateSprite(levelPic, 0x3A, -1, 96.0f, 0.0f, 24.0f, 16.0f, baseX + 132, headingY);
    drawCmdCreateSprite(personaPic, 0x3A, -1, 120.0f, 0.0f, 32.0f, 16.0f, baseX + 213, headingY);
    drawCmdCreateSprite(arcanaLabelPic, 0x3A, -1, 152.0f, 0.0f, 32.0f, 16.0f, baseX + 298, headingY);
    drawCmdCreateSprite(costPic, 0x3A, -1, 184.0f, 0.0f, 48.0f, 16.0f, baseX + 335, headingY);

    if (panels->personaCount > 0) {
        s16 nameX = rightX + 29;
        s16 arcanaX = rightX + 178;
        u16 textY = firstRowY;
        s32 levelX = baseX + 155;
        s32 costX = baseX + 379;
        f32 costIconX = baseX + 343;

        i = 0;
        listY = iconY;
        do {
            s16 persona = fclSummonPersonaList[i + 1];
            const fclSummonCostsRec_t *cost = &fclSummonCosts[persona];
            const datChar_t *data;
            s32 nameIndex;
            s32 amountY = listY + 1;
            s32 style;
            u32 color;
            s32 state;

            if ((u32)fclSummonLevelCap < (u8)datCharTable[persona & 0xFFF].level) {
                goto unavailable;
            }
            if (itemFindPersona(persona, 0) != NULL || itemFindPersona(persona, 1) != NULL) {
                goto unavailable;
            }
            if (itemFindFreePersona(1, 0, 0) == NULL) {
                goto unavailable;
            }
            if (sysGetItemCount(datGetArcana(persona, 1) + 0x2000) < (u16)cost->cost) {
                goto unavailable;
            }
            if ((cost->flags & 2) && sysGetItemCount(cost->kind) == 0) {
                goto unavailable;
            }
            color = 0xFFFFFFFF;
            style = 2;
            goto highlight;

unavailable:
            color = 0xFF4B4B4B;
            style = 1;

highlight:
            state = fclSummonNextState;
            if (state == 2 || state == 5 || state == 3) {
                if (color != 0xFFFFFFFF) {
                    if (i == panels->personaCursor) {
                        menuDrawPanelBg(0x39, baseX + 133, listY - 1, 250, 16, panels->personaBlink.anim, style);
                    }
                } else if (i == panels->personaCursor) {
                    color = 0xFF27E072;
                    menuDrawPanelBg(0x39, baseX + 133, listY - 1, 250, 16, panels->personaBlink.anim, style);
                }
            }
            data = &datCharTable[persona & 0xFFF];
            nameIndex = persona & 0xFF;
            menuDrawAmount((u8)data->level, 0x31, levelX, amountY, color);
            fontDrawMesStr(datGetName(2, nameIndex), nameX, textY, 14, 14, 0x31, color, -1, 10);
            fontDrawMesStr(datGetName(0x15, (u8)data->sysHalfBytes.b[0] >> 4), arcanaX, textY,
                           14, 14, 0x31, color, -1, 1);
            drawCmdCreateSprite(45, 0x31, color, 120.0f, 0.0f, 8.0f, 12.0f, costIconX, amountY);
            menuDrawAmount((u16)cost->cost, 0x31, costX, amountY, color);
            if (cost->flags & 2) {
                s32 width = fontGetStrWidth(datGetName(2, nameIndex), -1, 10);
                s32 requirementPic = shopGetPictureSlot(4);
                drawCmdCreateSprite(requirementPic, 0x31, color, 0.0f, 0.0f, 14.0f, 14.0f,
                                    rightX + width + 29, listY);
            }
            i++;
            listY += 17;
            textY += 17;
        } while (i < panels->personaCount);
    }

    if (fclSummonNextState == 1) {
        if (panels->arcanaBlink.anim >= 0) {
            menuUpdateCursorBlink(&fclSummonArcanaBlink.anim);
        } else {
            panels->arcanaBlink.anim = 0;
            menuUpdateCursorBlink(&fclSummonArcanaBlink.anim);
        }
    } else if (panels->arcanaBlinkOn && !menuRunFlashSyncUpdate(&fclSummonArcanaBlink, &fclSummonArcanaBlinkOn)) {
        panels->arcanaBlink.anim = -1;
        panels->arcanaBlinkOn = 0;
    }
    if (fclSummonNextState == 2) {
        menuUpdateCursorBlink(&fclSummonPersonaBlink.anim);
    }
    shopDrawPicture();
}
#else
INCLUDE_ASM(fclSummonDrawLists);
#endif

void fclSummonResetWork(void)
{
    fclSummonPanelsWork_t *panels = &fclSummonSetPanelsFlagB;
    s32 *flag;

    fclSummonArcanaList = NULL;
    fclSummonPersonaList = NULL;
    panels->arcanaTop = 1;
    panels->arcanaCursor = 0;
    panels->personaTop = 1;
    panels->personaCursor = 0;
    panels->itemTop = 1;
    panels->itemCursor = 0;
    panels->statItemTop = 1;
    panels->statItemCursor = 0;
    fclSummonItemList = NULL;
    fclSummonStatItemList = NULL;
    menuMoveStart(&fclSummonTitleMove, -391, 26, 4, 26, 1, 0, 4);
    menuMoveStart(&fclSummonLeftMove, -244, 71, 4, 71, 1, 0, 4);
    menuMoveStart(&fclSummonRightMove, 700, 71, 256, 71, 1, 0, 4);
    menuMoveStart(&fclSummonStatusMove, -352, 26, 4, 26, 1, 0, 4);
    menuMoveStart(&fclSummonParamMove, -352, 124, 4, 124, 1, 0, 4);
    menuMoveStart(&fclSummonHelpMove, 4, 272, 4, 213, 1, 0, 4);
    menuMoveStart(&fclSummonSkillMove, 480, 168, 306, 168, 1, 0, 4);
    {
        s8 rank = 15;
        fclSummonPreviewRank[0] = rank;
    }
    menuSetFacilityPartyStatusMode(0);
    fclSummonModelWait = 0;
    shopSetPicture(1, 1, 0);
    memset(fldLocation.summonMemberWork, 0, sizeof(fldLocation.summonMemberWork));
    flag = fclSummonResetWorkFlagR;
    do {
        *flag = 0;
    } while (++flag != fclSummonResetWorkFlagR + 2);
    fclSummonResetWorkUnreadD = 0;
    fclSummonResetWorkUnreadC = 0;
    fclSummonResetWorkFlagO[0] = 0;
    flag = fclSummonResetWorkFlagN;
    do {
        *flag = 0;
    } while (++flag != fclSummonResetWorkFlagN + 2);
    fclSummonResetWorkFlagM[0] = 0;
    flag = fclSummonResetWorkFlagL;
    do {
        *flag = 0;
    } while (++flag != fclSummonResetWorkFlagL + 2);
    fclSummonResetWorkUnreadB = 0;
    fclSummonResetWorkUnread = 0;
}

INCLUDE_ASM(fclSummonInit);

void fclSummonMain(void)
{
    if (fclSummonState[0] != fclSummonNextState) {
        s32 (*init)(void) = fclSummonStateTable[fclSummonNextState].init;

        fclSummonState[0] = fclSummonNextState;
        init();
        if (fclSummonState[0] == 9) {
            shopReturnToMenu();
            if (fclSummonFlags & 1)
                fldLocation.sysGameResetStateValueB[0] = 14;
            return;
        }
    }
    fclSummonStateTable[fclSummonState[0]].update(0);
}

INCLUDE_ASM(fclSummonStartInit);
INCLUDE_ASM(fclSummonStartUpdate);

void fclSummonExitUpdate(void)
{
  fclSummonNextState = 9;
  fclSummonResetWork();
  sysCallbackRemove((void (*)())fclSummonDraw);
}

void fclSummonStateInitNopId9(void)
{
}

void fclSummonItemStepUpdate(void)
{
    s32 leftMoving, rightMoving;

    shopUpdatePictureMove();
    leftMoving = menuMoveUpdate(5, &fclSummonLeftMove);
    rightMoving = menuMoveUpdate(5, &fclSummonRightMove);
    if (leftMoving + rightMoving == 0) {
        s32 step = fclSummonItemStep;
        if (step >= 0) {
            switch (step) {
            case 0:
            case 1:
                fclSummonNextState = 4;
                break;
            case 2:
                menuMoveStart(&fclSummonStatusMove, -352, 26, 4, 26, 1, 0, 4);
                menuMoveStart(&fclSummonParamMove, -352, 124, 4, 124, 1, 0, 4);
                menuMoveStart(&fclSummonHelpMove, 4, 272, 4, 213, 1, 0, 4);
                menuMoveStart(&fclSummonSkillMove, 480, 168, 306, 168, 1, 0, 4);
                fclSummonPreviewRank[0] = 15;
                menuGaugeAnimReset();
                fclSummonNextState = 6;
                fclSummonItemStepUpdateUnread[0] = 0;
                fclSummonSkillHelpOpen = 0;
                stsResetSkillCursor();
                shopPictureMoveStart(1);
                fclSummonModelWait = 0;
                break;
            }
        } else {
            fclSummonPanelsWork_t *panels;
            if (fclSummonArcana.item != 0)
                fclSummonArcana.item = 0;
            panels = &fclSummonSetPanelsFlagB;
            panels->personaBlink.anim = 0;
            fclSummonNextState = 2;
            fclSummonItemStep = 0;
            menuMoveStart(&fclSummonTitleMove, -391, 26, 4, 26, 1, 0, 4);
            menuSetFacilityPartyStatusMode(1);
            fclSummonItemStepUpdateUnread[0] = 0;
            shopUpdatePicture(fclSummonPersonaList[panels->personaTop + panels->personaCursor], 0, 0);
        }
    }
}

void fclSummonItemPickInit(void)
{
}

void fclSummonStatusUpdate(void)
{
    s32 statusMoving, paramMoving, helpMoving, skillMoving;
    fclSummonPanelsWork_t *panels;

    if (fclSummonModelWait == 8)
        goto updatePicture;
    if (fclSummonModelWait == 9)
        goto updatePictureMove;
updateMoves:
    statusMoving = menuMoveUpdate(5, &fclSummonStatusMove);
    paramMoving = menuMoveUpdate(5, &fclSummonParamMove);
    helpMoving = menuMoveUpdate(5, &fclSummonHelpMove);
    skillMoving = menuMoveUpdate(5, &fclSummonSkillMove);
    if (skillMoving | (helpMoving | (statusMoving | paramMoving)))
        return;

    menuGaugeAnimStep();
    if (++fclSummonModelWait >= 10)
        fclSummonModelWait = 9;

    panels = &fclSummonSetPanelsFlagB;
    if (panels->skillHelpOpen == 0) {
        if (sysPadCheckTrigger(0x4000)) {
            sndPlaySe(0, 1);
            fclSummonNextState = 2;
            shopPictureMoveStart(0);
        } else if (sysPadCheckTrigger(0x1000)) {
            panels->skillHelpOpen = 1;
            stsSetSkillHelpOpen(1);
            sndPlaySe(0, 0);
        } else {
            stsUpdateSkillCursor(0);
        }
    } else {
        if (sysPadCheckTrigger(0x4000) || sysPadCheckTrigger(0x1000)) {
            sndPlaySe(0, 1);
            stsSetSkillHelpOpen(0);
            panels->skillHelpOpen = 0;
        } else {
            stsUpdateSkillCursor(0);
        }
    }

    if (fclSummonNextState == 2) {
        menuMoveStart(&fclSummonTitleMove, -391, 26, 4, 26, 1, 0, 4);
        shopPictureMoveStart(0);
        menuSetFacilityPartyStatusMode(1);
    }
    return;

updatePicture:
    shopUpdatePicture(fclSummonPersonaList[fclSummonSetPanelsFlagB.personaTop + fclSummonSetPanelsFlagB.personaCursor], 0, 1);
    goto updateMoves;

updatePictureMove:
    shopUpdatePictureMove();
    goto updateMoves;
}

INCLUDE_ASM(fclSummonDecideUpdate);

#ifdef NON_MATCHING
/* 134 aligned diffs: script copy scheduling, register allocation, and generated string/table relocations */
void fclSummonPersonaListUpdate(void)
{
    fclSummonPanelsWork_t *panels;
    s32 position = fclSummonSetPanelsFlagB.personaTop;
    s32 selection = fclSummonSetPanelsFlagB.personaCursor;
    s32 index = position + selection;
    s16 persona = fclSummonPersonaList[index];
    s32 titleMoving;
    s32 error;
    const fclSummonCostsRec_t *cost;
    u16 personaId;
    s16 cursor;
    s16 top;
    char debug[256];

    cursor = selection;
    top = position - 1;
    sprintf(debug, lit_SCURDPERSONAD_08c16b3c, index, persona);
    shopUpdatePictureMove();
    titleMoving = menuMoveUpdate(5, &fclSummonTitleMove);
    if (menuUpdatePartyStatusMove(5) || titleMoving) {
        return;
    }
    if (fclSummonNgShown == 0) {
        goto readInput;
    }
    if (fclSummonScrStatus[0] == 3) {
        goto dismissError;
    }
afterError:
    if (fclSummonNextState == 1) {
        return;
    }
advancePicture:
    if (++fclSummonModelWait >= 13) {
        s16 shown = fclSummonPersonaList[fclSummonSetPanelsFlagB.personaTop + fclSummonSetPanelsFlagB.personaCursor];
        fclSummonModelWait = 12;
        shopUpdatePicture(shown, 0, 0);
    }
    return;

updatePicture:
    if (fclSummonNextState != 1) {
        goto advancePicture;
    }
    return;

readInput:
    panels = &fclSummonSetPanelsFlagB;
    if (sysPadCheckTrigger(0x4000)) {
        fclSummonNextState = 1;
        sndPlaySe(0, 1);
        panels->personaTop = 1;
        panels->personaCursor = 0;
        fclSummonFlags &= ~2;
        shopSetPicture(fclSummonArcana.arcana, 1, 0);
        goto updatePicture;
    }
    if (!sysPadCheckTrigger(0x2000)) {
        goto checkPreview;
    }
    personaId = persona;
    {
        u32 level = (u8)datCharTable[personaId & 0xFFF].level;
        u32 levelCap = (u32)fclSummonLevelCap;
        cost = &fclSummonCosts[persona];
        if (levelCap >= level) {
            goto checkCarry;
        }
    }
    sndPlaySe(0, 4);
    error = 0;
showError:
    {
        shopDrawOneTimeListValueB[0] = 1;
        fclSummonPanelFlags |= 0x4000;
        char carried[] = "SMN_NG_PST";
        char stored[] = "SMN_NG_VST";
        char level[] = "SMN_NG_LV";
        fclSummonNgShown = 1;
        char material[] = "SMN_NG_MTRL";
        char full[] = "SMN_NG_FULL";
        char tarot[] = "SMN_NG_TAROT";
        const char *script;
        switch (error) {
        case 0: script = level; break;
        case 1: script = carried; break;
        case 2: script = stored; break;
        case 3: script = full; break;
        case 4: script = tarot; break;
        case 5: script = material; break;
        default: script = NULL; break;
        }
        scrStartProcByName(script, fclSummonScrStatus);
        shopSetAltPicMode(1);
        goto updatePicture;
    }

checkPreview:
    if (!sysPadCheckTrigger(0x8000)) {
        goto checkUp;
    }
    menuMoveStart(&fclSummonStatusMove, -352, 26, 4, 26, 1, 0, 4);
    menuMoveStart(&fclSummonParamMove, -352, 124, 4, 124, 1, 0, 4);
    menuMoveStart(&fclSummonHelpMove, 4, 272, 4, 213, 1, 0, 4);
    menuMoveStart(&fclSummonSkillMove, 480, 168, 306, 168, 1, 0, 4);
    fclSummonPreviewRank[0] = 15;
    fclSummonPersona = persona;
    fclSummonNextState = 5;
    sndPlaySe(0, 0);
    fclSummonSkillHelpOpen = 0;
    panels->arcanaBlink.anim = 0;
    panels->arcanaBlinkOn = 0;
    panels->personaBlink.anim = 0;
    stsResetSkillCursor();
    fclSummonModelWait = 0;
    shopUpdatePicture(persona, 0, 1);
    goto updatePicture;

dismissError:
    shopSetAltPicMode(0);
    evtMesBoxClose();
    fclSummonPanelFlags &= ~0x4000;
    shopDrawOneTimeListCountB.values[0] = -1;
    shopDrawOneTimeListCountB.values[2] = 0;
    while (qstSetNpcFlagGet()) {
        sysWaitFrame(0);
    }
    fclSummonNgShown = 0;
    goto afterError;

checkCarry:
    if (itemFindPersona(persona, 0) != NULL) {
        sndPlaySe(0, 4);
        error = 1;
        goto showError;
    }
    goto checkStock;

checkUp:
    if (!sysPadCheckRepeat(0x10)) {
        goto checkDown;
    }
    if (panels->personaCursor + panels->personaTop != 1) {
        fclSummonModelWait = 0;
    }
    if (menuListMoveWrapPress(10, panels->personaCount, &cursor, &top, 0) == 1) {
        goto cursorMoved;
    }
writeCursor:
    panels->personaTop = top + 1;
    panels->personaCursor = cursor;
    goto updatePicture;

checkStock:
    if (itemFindPersona(persona, 1) != NULL) {
        sndPlaySe(0, 4);
        error = 2;
        goto showError;
    }
    goto checkCost;

checkDown:
    if (!sysPadCheckRepeat(0x40)) {
        goto checkPageUp;
    }
    if (panels->personaTop + panels->personaCursor != panels->personaCount) {
        fclSummonModelWait = 0;
    }
    if (menuListMoveWrapPress(10, panels->personaCount, &cursor, &top, 1) != 1) {
        goto writeCursor;
    }
cursorMoved:
    sndPlaySe(0, 2);
    goto writeCursor;

checkPageUp:
    if (!sysPadCheckRepeatDir(0x80)) {
        goto checkPageDown;
    }
    if (panels->personaCursor + panels->personaTop != 0) {
        fclSummonModelWait = 0;
    }
    if (menuListMovePage(10, panels->personaCount, &cursor, &top, 0) == 1) {
        sndPlaySe(0, 2);
    }
    goto writeCursor;

checkCost:
    if (itemFindFreePersona(1, 0, 0) == NULL) {
        goto stockFull;
    }
    if (sysGetItemCount(datGetArcana(persona, 1) + 0x2000) < (u16)cost->cost) {
        goto notEnoughTarot;
    }
    if ((cost->flags & 2) && sysGetItemCount(cost->kind) == 0) {
        goto missingItem;
    }
    fclSummonItemStep = 0;
    sndPlaySe(0, 0);
    menuRunFlashSync(&fclSummonPersonaBlink);
    {
        u16 previousPersona = fclSummonArcana.persona;
        fclSummonSetPanelsFlagB.personaBlink.anim = -1;
        if (persona != previousPersona) {
            if (fclSummonArcana.item != 0) {
                fclSummonArcana.item = 0;
            }
            if (fclSummonArcana.statItem != 0) {
                fclSummonArcana.statItem = 0;
            }
        }
    }
    fclSummonArcana.persona = personaId;
    fclSummonNextState = 3;
    menuMoveStart(&fclSummonLeftMove, -244, 71, 4, 71, 1, 0, 4);
    menuMoveStart(&fclSummonRightMove, 700, 71, 256, 71, 1, 0, 4);
    menuSetFacilityPartyStatusMode(0);
    fclSummonSetPanelsFlagB.itemTop = 1;
    fclSummonSetPanelsFlagB.itemCursor = 0;
    fclSummonSetPanelsFlagB.arcanaBlink.anim = 0;
    fclSummonSetPanelsFlagB.arcanaBlinkOn = 0;
    fclSummonSetPanelsFlagB.personaBlink.anim = 0;
    fclSummonSetPanelsFlagB.statItemCursor = 0;
    fclSummonSetPanelsFlagB.statItemTop = 1;
    goto updatePicture;

checkPageDown:
    if (!sysPadCheckRepeatDir(0x20)) {
        menuUpdateCursorRepeat();
        goto updatePicture;
    }
    if (panels->personaTop + panels->personaCursor != panels->personaCount) {
        fclSummonModelWait = 0;
    }
    if (menuListMovePage(10, panels->personaCount, &cursor, &top, 1) == 1) {
        sndPlaySe(0, 2);
    }
    goto writeCursor;

notEnoughTarot:
    sndPlaySe(0, 4);
    error = 4;
    goto showError;
stockFull:
    sndPlaySe(0, 4);
    error = 3;
    goto showError;
missingItem:
    sndPlaySe(0, 4);
    error = 5;
    goto showError;
}
#else
INCLUDE_ASM(fclSummonPersonaListUpdate);
#endif

INCLUDE_ASM(fclSummonSetPreview);
INCLUDE_ASM(fclSummonArcanaListUpdate);
INCLUDE_ASM(fclSummonItemPickUpdate);

#ifdef NON_MATCHING
/* External jump table, switch block layout, and register scheduling (638 positional words differ; 666 vs 652 words) */
s32 fclSummonSetPanels(s32 mask)
{
    s32 eligible[20];
    fclSummonPanelsWork_t *panels = &fclSummonSetPanelsFlagB;
    u32 panel = 0;

    do {
        s32 enabled = mask & (1 << panel);

        switch (panel) {
        case 0:
            if (!enabled) {
                if (!panels->active) {
                    break;
                }
                panels->active = 0;
                fclSummonPanelFlags &= ~1;
            } else {
                if (!panels->active) {
                    u32 count;
                    if (sysGameWork.flags[0x31] & 1) {
                        panels->arcanaCount = 22;
                    } else {
                        panels->arcanaCount = 21;
                    }
                    count = panels->arcanaCount;
                    if (count != 0) {
                        s16 *out = fclSummonPanelsBuf;
                        u32 i = 0;
                        do {
                            *out++ = ++i;
                        } while (i < count);
                    }
                    fclSummonArcanaList = fclSummonArcanaBuf;
                    panels->active = 1;
                }
                fclSummonPanelFlags |= 1;
            }
            break;
        case 1:
            if (!enabled) {
                if (!panels->value18) {
                    break;
                }
                panels->value18 = 0;
                fclSummonPanelFlags &= ~2;
            } else {
                if (!panels->value18) {
                    u32 arcana;
                    u32 i;

                    memset(fclSummonPersonas, -1, 0x16);
                    arcana = fclSummonArcana.arcana;
                    panels->personaCount = 0;
                    if (fclSummonTable[arcana].count == 0) {
                        goto personaListReady;
                    }
                    i = 0;
                    do {
                        s32 persona = i + fclSummonTable[arcana].first;
                        const fclSummonTableRec_t *range = &fclSummonTable[datGetArcana(persona, 1)];
                        u32 count = range->count;
                        if (count != 0) {
                            s32 first = range->first;
                            const fclSummonCostsRec_t *cost = &fclSummonCosts[first];
                            u32 n = 0;
                            u32 j = 0;
                            s32 *out = eligible;
                            const s32 *cursor;

                            do {
                                if (cost->flags & 1) {
                                    *out++ = first + j;
                                    n++;
                                }
                                cost++;
                            } while (++j < count);

                            if (n == 0) {
                                goto nextPersona;
                            }
                            j = 0;
                            cursor = eligible;
                            while (*cursor++ != persona) {
                                if (++j == n) {
                                    goto nextPersona;
                                }
                            }
                            /* With a following entry, either of the two may meet the cap. */
                            if (j + 1 < n) {
                                s32 k;
                                u32 cap = fclSummonLevelCap;
                                const s32 *id = &eligible[j];

                                for (k = 0; k < 2; k++, id++) {
                                    if (cap >= (u8)datCharTable[*id & 0xFFF].level) {
                                        goto appendPersona;
                                    }
                                }
                                goto nextPersona;
                            }
appendPersona:
                            count = panels->personaCount + 1;
                            fclSummonPersonas[count] = i + fclSummonTable[fclSummonArcana.arcana].first;
                            panels->personaCount = count;
                        }
nextPersona:
                        arcana = fclSummonArcana.arcana;
                    } while (++i < fclSummonTable[arcana].count);
personaListReady:
                    panels->value18 = 1;
                    fclSummonPersonaList = fclSummonPersonas;
                }
                fclSummonPanelFlags |= 2;
            }
            break;
        case 2:
            if (!enabled) {
                if (!fclSummonItemsBuilt) {
                    break;
                }
                fclSummonPanelFlags &= ~4;
            } else {
                s16 *list;
                if (panels->itemsBuilt) {
                    list = fclSummonItemList;
                } else {
                    s16 item;

                    memset(fclSummonItems, -1, sizeof(fclSummonItems));
                    panels->itemCount = 1;
                    fclSummonItems[1] = 0;
                    for (item = 0x202E; item < 0x2077; item++) {
                        if (sysGetItemCount(item) != 0) {
                            s32 n = panels->itemCount + 1;
                            fclSummonItems[n] = item;
                            panels->itemCount = n;
                        }
                    }
                    panels->itemsBuilt = 1;
                    list = fclSummonItems;
                    fclSummonItemList = list;
                }
                fclSummonPanelFlags |= 4;
                if (list == NULL) {
                    s16 item;

                    memset(fclSummonItems, -1, sizeof(fclSummonItems));
                    panels->itemCount = 1;
                    fclSummonItems[1] = 0;
                    for (item = 0x202E; item < 0x2077; item++) {
                        if (sysGetItemCount(item) != 0) {
                            s32 n = panels->itemCount + 1;
                            fclSummonItems[n] = item;
                            panels->itemCount = n;
                        }
                    }
                    fclSummonItemList = fclSummonItems;
                }
            }
            break;
        case 3:
            if (!enabled) {
                if (!fclSummonStatItemsBuilt) {
                    break;
                }
                fclSummonPanelFlags &= ~8;
            } else {
                s16 *list;
                if (panels->statItemsBuilt) {
                    list = fclSummonStatItemList;
                } else {
                    s16 item;

                    memset(fclSummonStatItems, -1, sizeof(fclSummonStatItems));
                    panels->statItemCount = 1;
                    fclSummonStatItems[1] = 0;
                    for (item = 0x2077; item < 0x207D; item++) {
                        if (sysGetItemCount(item) != 0) {
                            s32 n = panels->statItemCount + 1;
                            fclSummonStatItems[n] = item;
                            panels->statItemCount = n;
                        }
                    }
                    panels->statItemsBuilt = 1;
                    list = fclSummonStatItems;
                    fclSummonStatItemList = list;
                }
                fclSummonPanelFlags |= 8;
                if (list == NULL) {
                    s16 item;

                    memset(fclSummonStatItems, -1, sizeof(fclSummonStatItems));
                    panels->statItemCount = 1;
                    fclSummonStatItems[1] = 0;
                    for (item = 0x2077; item < 0x207D; item++) {
                        if (sysGetItemCount(item) != 0) {
                            s32 n = panels->statItemCount + 1;
                            fclSummonStatItems[n] = item;
                            panels->statItemCount = n;
                        }
                    }
                    fclSummonStatItemList = fclSummonStatItems;
                }
            }
            break;
        case 4:
            if (!enabled) {
                fclSummonPanelFlags &= ~0x10;
            } else {
                fclSummonPanelFlags |= 0x10;
            }
            break;
        case 5:
            if (!enabled) {
                fclSummonPanelFlags &= ~0x20;
            } else {
                fclSummonPanelFlags |= 0x20;
            }
            break;
        case 6:
            if (!enabled) {
                fclSummonPanelFlags &= ~0x40;
            } else {
                datGetPersonaArcanaName(fclSummonPersona);
                fclSummonPanelFlags |= 0x40;
            }
            break;
        case 7:
            if (!enabled) {
                fclSummonPanelFlags &= ~0x80;
            } else {
                fclSummonPanelFlags |= 0x80;
            }
            break;
        case 8:
            if (!enabled) {
                fclSummonPanelFlags &= ~0x100;
            } else {
                fclSummonPanelFlags |= 0x100;
            }
            break;
        case 9:
            if (!enabled) {
                fclSummonPanelFlags &= ~0x200;
            } else {
                fclSummonPanelFlags |= 0x200;
            }
            break;
        case 10:
            if (!enabled) {
                fclSummonPanelFlags &= ~0x400;
            } else {
                fclSummonPanelFlags |= 0x400;
            }
            break;
        case 11:
            if (!enabled) {
                fclSummonPanelFlags &= ~0x800;
            } else {
                fclSummonPanelFlags |= 0x800;
            }
            break;
        case 12:
            if (!enabled) {
                fclSummonPanelFlags &= ~0x1000;
            } else {
                fclSummonPanelFlags |= 0x1000;
            }
            break;
        case 13:
            if (!enabled) {
                fclSummonPanelFlags &= ~0x2000;
            } else {
                fclSummonPanelFlags |= 0x2000;
            }
            break;
        case 14:
            if (!enabled) {
                fclSummonPanelFlags &= ~0x4000;
                shopDrawOneTimeListValueB[0] = -1;
                shopDrawOneTimeListValueB[2] = 0;
            } else {
                shopDrawOneTimeListValueB[0] = 1;
                fclSummonPanelFlags |= 0x4000;
            }
            if (++panel == 15) {
                return 15;
            }
            continue;
        }
        ++panel;
    } while (panel != 15);
    return 1;
}
#else
INCLUDE_ASM(fclSummonSetPanels);
#endif

INCLUDE_ASM(fclSummonExitInit);
INCLUDE_ASM(fclSummonDecideInit);
INCLUDE_ASM(fclSummonConfirmUpdate);
INCLUDE_ASM(fclSummonConfirmInit);
INCLUDE_ASM(fclSummonStatusInit);
INCLUDE_ASM(fclSummonItemStepInit);
INCLUDE_ASM(fclSummonPersonaListInit);
INCLUDE_ASM(fclSummonArcanaListInit);

#ifdef NON_MATCHING
/* jump/initializer and float tables need a data unit; scheduling and register allocation (1161 words differ) */
void fclSummonDraw(void)
{
    if (fclSummonPanelFlags & 0x4000) {
        u32 color;
        if (shopDrawOneTimeListValueB[0] < 0) {
            shopDrawOneTimeListCountB.count -= 15;
            if (shopDrawOneTimeListCountB.count < 0) {
                shopDrawOneTimeListValueB[0] = 0;
                shopDrawOneTimeListCountB.count = 0;
            }
        } else if (shopDrawOneTimeListValueB[0] > 0) {
            shopDrawOneTimeListCountB.count += 15;
            if (shopDrawOneTimeListCountB.count > 128) {
                shopDrawOneTimeListCountB.count = 128;
                shopDrawOneTimeListValueB[0] = 0;
            }
        }
        color = (u32)(u8)shopDrawOneTimeListCountB.count << 24;
        menuDrawRect(0x1C, 0, 0, 480, 272, color, color, color, color);
    }
    if ((u32)(fclSummonNextState - 5) < 3) {
        s16 x;
        s16 y;
        stsDrawStatusCard(0x34, (s16)(fclSummonStatusMove.x >> 16), (s16)(fclSummonStatusMove.y >> 16), 0, 1);
        stsDrawStatusParams(0, 0x38, (s16)(fclSummonParamMove.x >> 16), (s16)(fclSummonParamMove.y >> 16));
        stsDrawStatusPersonality(0x38, (s16)(fclSummonHelpMove.x >> 16), (s16)(fclSummonHelpMove.y >> 16), 0, 1);
        menuDrawCardFrameArg100(0x3B, (s16)(fclSummonStatusMove.x >> 16), (s16)(fclSummonStatusMove.y >> 16), 1);
        menuDrawParamFrameArg100(0x3B, (s16)(fclSummonParamMove.x >> 16), (s16)(fclSummonParamMove.y >> 16), 1);
        menuDrawPersonalityFrameArg100(0x3B, (s16)(fclSummonHelpMove.x >> 16), (s16)(fclSummonHelpMove.y >> 16), 1);
        x = fclSummonSkillMove.x >> 16;
        y = fclSummonSkillMove.y >> 16;
        menuDrawSkillListFrameArg100(0x23, x, y, 1);
        stsDrawSkillListColor(0x21, x, y, 0, 1);
        if (fclSummonSkillHelpOpen != 0) {
            stsDrawSkillHelp(0x21, 0x36, 0x77, -1, 0);
        }
        shopDrawPicture();
    }
    if (fclSummonPanelFlags & 0x40) {
        fclSummonIcon_t icons[7] = {
            { shopGetPictureSlot(7), 0, 0, 0x60, 0x10 },
            { shopGetPictureSlot(7), 0, 0x10, 0x78, 0x10 },
            { shopGetPictureSlot(7), 0, 0x20, 0x60, 0x10 },
            { shopGetPictureSlot(7), 0, 0x30, 0x78, 0x10 },
            { shopGetPictureSlot(6), 0, 0x10, 0x48, 0x10 },
            { shopGetPictureSlot(6), 0x48, 0x10, 0x20, 0x10 },
            { shopGetPictureSlot(6), 0x30, 0, 0x30, 0x10 },
        };
        const fclSummonCostsRec_t *cost = &fclSummonCosts[(u16)fclSummonPersona];
        s32 step = fclSummonItemStep;
        s32 arcana = fclSummonArcanaList[fclSummonArcanaTop + fclSummonArcanaCursor];
        s16 persona = fclSummonPersonaList[fclSummonPersonaTop + fclSummonPersonaCursor];
        s32 specialItem = 0;
        s16 regularItem;
        s16 statItem;
        const datChar_t *personaData;
        s32 hasRegularItem;
        s32 regularStep;
        s32 checkItem;
        s32 noBonus = 0;
        s16 leftX;
        s16 leftY;
        s16 rightX;
        s16 rightY;
        s16 textY;
        s32 rowY;
        s32 row;
        s32 id;
        s32 index;
        s32 *count;
        s32 *top;
        s32 *cursor;
        s16 *items;
        fclSummonIcon_t *icon;
        f32 rightIconY;
        u8 level;

        step = step > 0 ? step : 0;
        if (cost->flags & 2) {
            specialItem = cost->kind;
        }
        if (fclSummonItemList == NULL) {
            memset(fclSummonItems, -1, sizeof(fclSummonItems));
            fclSummonItemCount = 1;
            fclSummonItems[1] = 0;
            for (id = 0x202E; id < 0x2077; id++) {
                if (sysGetItemCount(id) != 0) {
                    s32 next = fclSummonItemCount + 1;
                    fclSummonItems[next] = id;
                    fclSummonItemCount = next;
                }
            }
            fclSummonItemList = fclSummonItems;
        }
        if (fclSummonStatItemList == NULL) {
            memset(fclSummonStatItems, -1, sizeof(fclSummonStatItems));
            fclSummonStatItemCount = 1;
            fclSummonStatItems[1] = 0;
            for (id = 0x2077; id < 0x207D; id++) {
                if (sysGetItemCount(id) != 0) {
                    s32 next = fclSummonStatItemCount + 1;
                    fclSummonStatItems[next] = id;
                    fclSummonStatItemCount = next;
                }
            }
            fclSummonStatItemList = fclSummonStatItems;
        }
        regularItem = fclSummonItemList[fclSummonItemTop + fclSummonItemCursor];
        statItem = fclSummonStatItemList[fclSummonStatItemTop + fclSummonStatItemCursor];
        drawCmdCreateSprite(shopGetPictureSlot(10), 0x3B, 0xE6FFFFFF, 0.0f, 0.0f, 480.0f, 39.0f, 0.0f, 28.0f);
        personaData = &datCharTable[persona & 0xFFF];
        level = personaData->level;
        menuDrawAmount(level, 0x31, 0x75, 0x33, -1);
        fontDrawStrCenter(datGetName(0x13, arcana), 0x9B, 0x31, 14, 14, 0x31, -1, -1, 5);
        fontDrawStrCenter(datGetName(2, persona & 0xFF), 0x10D, 0x31, 14, 14, 0x31, -1, -1, 0x10);
        hasRegularItem = regularItem != 0;
        regularStep = step == 0;
        fontDrawMesStr(datGetName(0x15, (u8)personaData->sysHalfBytes.b[0] >> 4), 0x16B, 0x31, 14, 14, 0x31, -1, -1, 1);
        leftX = fclSummonLeftMove.x >> 16;
        leftY = fclSummonLeftMove.y >> 16;
        menuDrawFilledFrame(0x3B, leftX, leftY, 0xEF, 0x11, 0xCA1E1AB9, 0xCA3C38D7);
        icon = &icons[4];
        drawCmdCreateSprite(icon->slot, 0x3A, -1, icon->u, icon->v, icon->width, icon->height, leftX + 0x54, leftY + 1);
        cost = &fclSummonCosts[persona];
        checkItem = regularStep & hasRegularItem;
        for (row = 0, rowY = leftY + 0x13, textY = leftY + 0x25, icon = icons; row < 4;
             row++, rowY += 0x25, textY += 0x25, icon++) {
            u32 color;
            drawCmdCreateSprite(shopGetPictureSlot(11), 0x3B, 0xE6FFFFFF, 0.0f, 0.0f, 240.0f, 35.0f, leftX, rowY);
            drawCmdCreateSprite(icon->slot, 0x3B, -1, icon->u, icon->v, icon->width, icon->height, leftX + 1, rowY + 1);
            switch (row) {
            case 0: {
                u16 cardCount = cost->cost;
                menuDrawItemIconNameRight(arcana | 0x2000, 0x31, leftX + 0x97, rowY + 0x12, -1);
                fontDrawMesStr(fclSummonCrossMark, leftX + 0xA1, textY, 14, 14, 0x31, -1, -1, 0xA);
                fontDrawNumber(cardCount, 0x31, leftX + 0xCF, rowY + 0x11, -1);
                fontDrawMesStr(fclSummonCardCountUnit, leftX + 0xDE, textY, 14, 14, 0x31, -1, -1, 0xA);
                break;
            }
            case 1:
                if (specialItem == 0) {
                    fontDrawMesStr(fclSummonUnusedLabel, leftX + 0xA5, textY, 14, 14, 0x31, -1, -1, 0xA);
                } else {
                    menuDrawItemIconNameRight(specialItem, 0x31, leftX + 0xEB, rowY + 0x12, -1);
                }
                break;
            case 2:
                if (checkItem && datGetItemPersonaBonus(fclSummonPersona, regularItem) == 0) {
                    color = 0xFF4B4B4B;
                    noBonus = 1;
                } else {
                    color = -1;
                }
                if (regularStep && color == (u32)-1) {
                    color = 0xFF27E072;
                }
                if (hasRegularItem) {
                    menuDrawItemIconNameRight(regularItem, 0x31, leftX + 0xEB, rowY + 0x12, color);
                } else {
                    fontDrawMesStr(fclSummonUnusedLabel, leftX + 0xA5, textY, 14, 14, 0x31, color, -1, 0xA);
                }
                break;
            case 3:
                color = step != 0 ? 0xFF27E072 : -1U;
                if (statItem == 0) {
                    fontDrawMesStr(fclSummonUnusedLabel, leftX + 0xA5, textY, 14, 14, 0x31, color, -1, 0xA);
                } else {
                    menuDrawItemIconNameRight(statItem, 0x31, leftX + 0xEB, rowY + 0x12, color);
                }
                break;
            }
        }
        menuDrawPanelBg(0x39, leftX + 1, step == 0 ? leftY + 0x6F : leftY + 0x94, 0xEE, 0x10, -1, noBonus ? 1 : 2);
        rightX = fclSummonRightMove.x >> 16;
        rightY = fclSummonRightMove.y >> 16;
        menuDrawFilledFrame(0x3B, rightX, rightY, 0xDB, 0x11, 0xCA1E1AB9, 0xCA3C38D7);
        menuDrawShadedPanel(0x3B, rightX, rightY + 0x13, 0xDB, 0x8A, 100);
        menuDrawFilledFrame(0x3B, rightX, rightY + 0x9F, 0xDB, 0x25, 0xE607084F, 0xCA3C38D7);
        rightIconY = rightY + 1;
        icon = &icons[5];
        drawCmdCreateSprite(icon->slot, 0x3A, -1, icon->u, icon->v, icon->width, icon->height, rightX + 0x43, rightIconY);
        icon = &icons[6];
        drawCmdCreateSprite(icon->slot, 0x3A, -1, icon->u, icon->v, icon->width, icon->height, rightX + 0xAA, rightIconY);
        if (step != 0) {
            count = &fclSummonStatItemCount;
            items = fclSummonStatItemList;
            top = &fclSummonStatItemTop;
            cursor = &fclSummonStatItemCursor;
        } else {
            count = &fclSummonItemCount;
            items = fclSummonItemList;
            top = &fclSummonItemTop;
            cursor = &fclSummonItemCursor;
        }
        shopSetCountArrowsDraw(0x3A, rightX + 0xD9, rightY + 0x14, 2, 0x89, *top - 1, *cursor, *count - 1, 8, 0xFF);
        for (row = 0, rowY = rightY, textY = rightY + 0x15; row < 8; row++, rowY += 0x11, textY += 0x11) {
            s16 item;
            u32 color;
            s32 style;
            index = *top + row;
            if (index > *count) {
                break;
            }
            item = items[index];
            if (item != 0 && regularStep && datGetItemPersonaBonus(fclSummonPersona, item) == 0) {
                color = 0xFF4B4B4B;
                style = 1;
            } else {
                color = -1;
                style = 2;
            }
            if (fclSummonNextState == 4 && row == *cursor) {
                if (color == (u32)-1) {
                    color = 0xFF27E072;
                }
                menuDrawPanelBg(0x39, rightX + 3, textY, 0xD3, 0x10, fclSummonItemBlink.anim, style);
            }
            if (item == 0) {
                fontDrawMesStr(fclSummonUnusedLabel, rightX + 0x19, textY, 14, 14, 0x31, color, -1, 0xA);
            } else {
                s32 owned = sysGetItemCount(items[*top + row]);
                menuDrawItemTypeIcon(items[*top + row], 0x31, rightX + 5, rowY + 0x15, color);
                drawCmdCreateSprite(0x2D, 0x31, color, 120.0f, 0.0f, 8.0f, 12.0f, rightX + 0xB7, rowY + 0x16);
                menuDrawAmount(owned, 0x31, rightX + 0xD4, rowY + 0x17, color);
            }
        }
        index = *top + *cursor;
        if (index != 1) {
            fontDrawStr(datGetName(0x1B, items[index] & 0xFFF), rightX + 5, rightY + 0xA3, 14, 14, 0x31, 0xFF06074F, -1, 0x1F);
        }
        menuUpdateCursorBlink(&fclSummonItemBlink.anim);
    }
    fclSummonDrawLists(0x14);
    menuDrawFacilityPartyStatus();
    if (fclSummonSetPanelsFlagB.active != 0) {
        u32 colors[] = { 0xFFAC47FF, 0xFF00FFFF, 0xFF27E072, 0xFFE0BD00, 0xFF757575 };
        u16 labels[5][3] __attribute__((aligned(4))) = {
            { 0x8509, 0x4209, 0xFFFF },
            { 0x0711, 0x2201, 0xFFFF },
            { 0x410F, 0x4A0D, 0xFFFF },
            { 0xAB05, 0x2201, 0xFFFF },
            { 0xAB05, 0x8509, 0xFFFF },
        };
        const datChar_t *persona = &datCharTable[fclSummonPersonaList[fclSummonPersonaTop + fclSummonPersonaCursor] & 0xFFF];
        s32 i;
        for (i = 0; i < (s32)perPartyList.count; i++) {
            u32 x;
            u32 y;
            s32 member;
            s32 compat;
            menuGetPartyStatusPos(i, &x, &y);
            member = sysGameWork.member[perPartyList.slot[i]].id - 1;
            compat = (persona->compat[member >> 1] >> ((member & 1) * 4)) & 0xF;
            drawCmdCreateSprite(0x6D, 0x22, -1, (4 - compat) * 11, 0.0f, 11.0f, 11.0f, (s32)x + 0x13, (s32)y + 0x19);
            fontDrawMesStr((char *)labels[compat], x + 0x22, y + 0x16, 14, 14, 0x22, colors[compat], -1, 2);
        }
    }
    switch (fclSummonNextState) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 7:
        drawButtonPrompt(0x14, 0x1AF, 6, 1);
        drawButtonPrompt(0x14, 0x17F, 6, 0);
        break;
    case 2:
        drawButtonPrompt(0x14, 0x1AF, 6, 1);
        drawButtonPrompt(0x14, 0x17F, 6, 0);
        drawButtonPrompt(0x14, 0x14F, 6, 0xD);
        break;
    case 6:
        drawButtonPrompt(0x14, 0x1AF, 6, 1);
        if (fclSummonSkillHelpOpen == 0) {
            drawButtonPrompt(0x14, 0x14F, 6, 0xC);
            drawButtonPrompt(0x14, 0x17F, 6, 0);
        }
        break;
    case 5:
        drawButtonPrompt(0x14, 0x1AF, 6, 1);
        if (fclSummonSkillHelpOpen == 0) {
            drawButtonPrompt(0x14, 0x17F, 6, 0xC);
        }
        break;
    }
}
#else
INCLUDE_ASM(fclSummonDraw);
#endif

INCLUDE_ASM(mdlInitTable);
INCLUDE_ASM(mdlGetObj);

void mdlSetFlags(s16 index, s32 flags)
{
    mdlTable->objs[0].flagsB |= flags;
}

INCLUDE_ASM(mdlSetObjParam);
INCLUDE_ASM(mdlFindData);

#ifdef NON_MATCHING
/* 13 of 14 words differ: header gap: fclSummonEffectMdlTable_t has no objs array; asm element stride 0x54 at offset 0x54 (header_gaps.tsv) */
void mdlShowObj(s16 index)
{
  mdlTable->objs[index].flagsB |= 6u;
}
#else
INCLUDE_ASM(mdlShowObj);
#endif

s32 mdlCheckActive(void)
{
    btlInitEffectTableWork_t *obj = mdlTable->objs;
    s32 i;

    for (i = 0; i < mdlTable->objCount; i++, obj++) {
        if (obj->flagsB) {
            break;
        }
    }
    return i != mdlTable->objCount;
}

s32 mdlCheckObjActive(s16 index)
{
    return mdlTable->objs[index].flagsB != 0;
}

s32 fclEffectDrawFuncsGetId0(s32 a1, char a2)
{
    return a1 >> (14 - a2);
}

void mdlCheckObjActiveNop(void)
{
}

INCLUDE_ASM(mdlCheckObjActiveNopProc);

#ifdef NON_MATCHING
/* saved registers and scan temporaries (33 words differ, 31 register-only) */
void mdlCalcNodeMatrix(btlEffectNodeMatrix_t *node, s32 mode)
{
    btlEffectTableMatrix_t base;
    btlEffectNodeMatrix_t *parent = node->parent;
    btlInitEffectTableWork_t *effect = &mdlTable->objs[node->bufIndex];

    if (parent != NULL) {
        if (mode != 0 || !(parent->flags & 1)) {
            mdlCalcNodeMatrix(parent, mode);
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
        fclSummonEffectMdlTable_t *table = mdlTable;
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
INCLUDE_ASM(mdlCalcNodeMatrix);
#endif

void mdlCalcNodeMatrixArg0(btlEffectNodeMatrix_t *node)
{
    mdlCalcNodeMatrix(node, 0);
}

INCLUDE_ASM(mdlCalcNodeMatrixArgInit);
INCLUDE_ASM(mdlCalcNodeMatrixArgProc);
INCLUDE_ASM(mdlCalcNodeMatrixArgUpdate);
INCLUDE_ASM(mdlCalcNodeMatrixArgProcB);
INCLUDE_ASM(mdlCalcNodeMatrixArgBuild);

s32 fclEffectDrawModelTrisProc(btlEffectNodeMatrixArgB_t *a1, btlCalcEffectNodeMatricesWorkC_t *a2, s16 flags, s16 a4, s32 *a5, s32 a6)
{
    return mdlCalcNodeMatrixArgBuild(a1, a2, flags, a4, a5, a6, 0, 1);
}

s32 fclEffectDrawModelTrisProcB(btlEffectNodeMatrixArgB_t *a1, btlCalcEffectNodeMatricesWorkC_t *a2, s16 flags, s16 a4, s32 *a5, s32 a6)
{
    return mdlCalcNodeMatrixArgBuild(a1, a2, flags, a4, a5, a6, 1, 0);
}

s32 fclEffectDrawModelTrisProcC(btlEffectNodeMatrixArgB_t *a1, btlCalcEffectNodeMatricesWorkC_t *a2, s16 flags, s16 a4, s32 *a5, s32 a6)
{
    return mdlCalcNodeMatrixArgBuild(a1, a2, flags, a4, a5, a6, 0, 0);
}

INCLUDE_ASM(fclEffectDrawModelTrisProcD);
INCLUDE_ASM(fclEffectDrawModelTris);
INCLUDE_ASM(mdlCalcNodeMatrixScaledUpdate);
INCLUDE_ASM(mdlCalcNodeMatrixScaled);

#ifdef NON_MATCHING
/* jump table in non-data unit; inlined scans and register allocation differ (1341 words differ; 1331 vs 1347 words) */
s16 *mdlCalcNodeMatrixScaledBuild(mdlUpdateNodesWork_t *p0, s16 p1, s32 p2, s32 p3, s32 p4, u32 p5)
{
    fclSummonEffectMdlTable_t *table = mdlTable;
    btlInitEffectTableWork_t *effect = &table->objs[p1];
    btlEffectMatrixWord_t *cursor = &p0->words[1];
    u32 format = mdlGetEffectFormat(effect);
    u32 command = p0->words[0].word;
    s16 key = command;
    u32 opcode;
    u32 options;
    s16 count;
    btlEffectNodeMatrix_t *nodes;
    btlEffectNodeMatrix_t *node;
    btlInitEffectTableWork_t *linkedEffect;

    /* The caller dispatches only the compact and extended command formats. */
    if (format == 0) {
        opcode = (command >> 16) & 0xF;
        options = (command >> 20) & 0xF;
    } else if (format == 1) {
        opcode = (command >> 16) & 0xFF;
        options = command >> 24;
    } else {
        return cursor->sHalf;
    }
    count = table->dataCount;
    nodes = table->nodeMatrices;
    linkedEffect = &table->objs[effect->effectNodeMatrixIndex];

    switch (opcode) {
    case 0:
        node = mdlFindScaledNode(nodes, count, p1, key);
        node->effectNodeMatricesValue = (node->effectNodeMatricesValue & cursor[0].word) | cursor[1].word;
        cursor += 2;
        break;

    case 1:
        node = mdlFindScaledNode(nodes, count, p1, key);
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
            goto rebuildMatrix;
        }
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
            if (mdlGetEffectFormat(effect) == 0) {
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
rebuildMatrix:
            gteLoadRotMatrix(&node->nodeRotation, &node->scaledMatrix);
            ScaleMatrix(&node->scaledMatrix, &node->nodeScale);
            TransMatrix(&node->scaledMatrix, &node->nodeTranslation);
            node->flags &= ~1;
        }
        break;

    case 2: {
        btlEffectMatrixWord_t texture;
        btlEffectMatrixWord_t palette;
        u16 tpage;
        u16 clut;

        node = mdlFindScaledNode(nodes, count, p1, key);
        tpage = effect->flags;
        clut = effect->effectNodeMatricesValue;
        texture.half[0] = (tpage & 0xF) << 6;
        texture.half[1] = ((tpage >> 4) & 1) << 8;
        palette.half[0] = (clut & 0x3F) << 4;
        palette.half[1] = (clut >> 6) & 0x1FF;
        switch (mdlGetEffectFormat(effect)) {
        case 0:
            node = mdlFindScaledNode(nodes, table->dataCount, p1, key);
            node->sprObj = &mdlTable->objs[p1].effectNodeMatricesPtr->sprites[(s16)(cursor[0].signedWord - 1)];
            cursor++;
            break;
        case 1:
            switch (node->drawType) {
            case 0:
                node = mdlFindScaledNode(nodes, table->dataCount, p1, key);
                node->sprObj = &mdlTable->objs[p1].effectNodeMatricesPtr->sprites[cursor[0].sHalf[0]];
                break;
            case 2: {
                s16 index = sprObjCreate(&texture.signedWord, &palette.word, effect->effectNodeSpriteFrames, effect->effectNodeSpriteData);
                sprObj_t *sprite;

                node->spriteHandle = index;
                sprObjSetAnim(index, cursor[0].signedWord, 0);
                sprite = &fldCharaSprPool->obj[index];
                sprite->x = -128;
                sprite->y = -128;
                break;
            }
            }
            cursor++;
            break;
        }
        break;
    }

    case 3:
        node = mdlFindScaledNode(nodes, count, p1, key);
        node->parent = mdlFindScaledNode(nodes, count, p1, cursor[0].sHalf[0]);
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
        if (options != 0) {
            goto removeNode;
        }
        mdlCalcNodeMatrixScaledUpdate(p1, key);
        break;

    case 9:
    case 10:
        cursor += 2;
        break;

    case 11: {
        s32 scale = cursor[0].sHalf[0];
        s32 clamped = 0;

        node = mdlFindScaledNode(nodes, count, p1, key);
        if (scale >= 0) {
            clamped = scale < 4096 ? scale : 4096;
        }
        node->scaleD = clamped;
        cursor++;
        break;
    }

    case 16:
        mdlCalcNodeMatrixScaledUpdate(p1, key);
        break;

    case 17:
removeNode:
        node = mdlFindScaledNode(nodes, count, p1, key);
        mdlCalcNodeMatrixArgInit(p1, key);
        node->value = -1;
        node->bufIndex = -1;
        effect->timer--;
        break;

    case 18:
        node = mdlFindScaledNode(nodes, count, p1, key);
        node->flags |= (u32)cursor[0].half[0] << 24;
        cursor++;
        switch (node->drawType) {
        case 3: {
            btlEffectNodeMatrix_t *dest = mdlFindScaledNode(nodes, count, p1, key);

            if (mdlFindScaledNode(nodes, count, p1, key) != (btlEffectNodeMatrix_t *)-1) {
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
        node = mdlFindScaledNode(nodes, count, p1, key);
        node->scaleX = cursor[0].half[0];
        node->scaleY = cursor[0].half[1];
        node->scaleZ = cursor[1].half[0];
        cursor += 2;
        break;

    case 39:
        if (cursor[0].sBytes[1] == -1) {
            s16 index;
            btlInitEffectTableWork_t *newEffect;

            mdlUpdateNodesValueB = effect->effectNodeMatricesValueE + cursor[0].sBytes[0];
            index = mdlCalcNodeMatrixArgBuild(effect->effectNodeMatricesPtr, effect->effectNodeMatricesPtrB,
                                             effect->flags, effect->effectNodeMatricesValue, NULL, 0, 0, 0);
            newEffect = &mdlTable->objs[index];
            newEffect->effectNodeMatrixIndex = effect->effectNodeMatrixIndex;
            newEffect->flagsB = (newEffect->flagsB & ~0x180) | (effect->flagsB & 0x180);
            mdlCalcNodeMatrixScaled(p1, cursor[1].sHalf[0], cursor[1].sHalf[1], index);
        }
        cursor += 2;
        break;

    case 40:
        if (cursor[0].sBytes[1] == -1) {
            s16 next;

            for (next = 0x1000; next < 0x1100; next++) {
                if (mdlFindScaledNode(nodes, count, p1, next) == (btlEffectNodeMatrix_t *)-1) {
                    break;
                }
            }
            mdlCalcNodeMatrixScaledUpdate(p1, next);
            table = mdlTable;
            node = mdlFindScaledNode(table->nodeMatrices, table->dataCount, p1, next);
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
        if (file->words[0].bytes[0] == 0x61) {
            scan = mdlGetEffectBlock(file, effect->effectNodeMatricesValueE)->commands;
        } else {
            scan = file->words;
        }
        effect->effectNodeMatricesBuf = scan;
        frameCount = effect->field47Value;
        /* Frame records end in -1 followed by the frame number. */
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
            effect->effectNodeMatricesBuf = &mdlGetEffectBlock(file, effect->effectNodeMatricesValueE)->commands[3];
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

        node = mdlFindScaledNode(nodes, count, p1, key);
        mdlCalcNodeMatrixArgInit(p1, key);
        node->value = -1;
        node->bufIndex = -1;
        effect->timer--;
        mdlCalcNodeMatrixScaledUpdate(effect->effectNodeMatrixIndex, key);
        table = mdlTable;
        linkedEffect->flagsB |= 0x400;
        node = mdlFindScaledNode(table->nodeMatrices, table->dataCount, effect->effectNodeMatrixIndex, key);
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
            initFlags |= 0x400 | mdlCalcNodeMatrixScaledBuildBuf[kind - 1];
        }
        if (cursor[4].bytes[2] != 0) {
            initFlags |= 0x80;
        }
        node->effectHandle = fclSummonEffectInitModelProc(vram, color, rect, &node->matrix, initFlags);
        cursor += 6;
        break;
    }
    }
    return cursor->sHalf;
}
#else
INCLUDE_ASM(mdlCalcNodeMatrixScaledBuild);
#endif

INCLUDE_ASM(mdlUpdateNodesProc);

#ifdef NON_MATCHING
/* Node scan and particle-loop layout/register scheduling (552 positional words differ; 553 vs 566 words) */
void mdlUpdateNodes(void)
{
    fclSummonEffectMdlTable_t *work = mdlTable;
    btlInitEffectTableWork_t *effect, *effects;
    btlEffectNodeMatrix_t *node;
    s32 i, updates, count;

    count = work->objCount;
    effect = work->objs;
    for (i = 0; i < count; i++, effect++) {
        s32 flags = effect->flagsB;
        if ((flags & 1) && effect->effectNodeMatricesPtrB != NULL && (flags & 4))
            effect->flagsB = flags & ~0x20;
    }
    updates = mdlUpdateNodesProc();
    work = mdlTable;
    count = work->dataCount;
    for (node = work->nodeMatrices, i = 0; i < count; i++, node++, work = mdlTable, count = work->dataCount) {
        s16 owner = node->bufIndex;

        if (owner == -1 || node->value == -1)
            continue;
        effect = &work->objs[owner];
        if (mdlGetEffectFormat(effect) != 1)
            continue;
        if (effect->effectNodesBuf >= effect->field47Value)
            continue;
        if (node->drawType == 3) {
            btlEffectNodeMatrix_t *source;
            efcField47UpdateNodesWorkB_t *params;
            s16 n, key = node->index;
            s16 nodeCount = count;
            u8 *delay = &node->effectNodeMatricesBufB;
            MATRIX *transform;
            s32 particle;

            source = mdlFindScaledNode(work->nodeMatrices, nodeCount, effect->effectNodeMatrixIndex, key);
            if (source == (btlEffectNodeMatrix_t *)-1) {
                source = work->nodeMatrices;
                for (n = 0; n < nodeCount; n++, source++) {
                    if (source->bufIndex != -1 && source->value == key)
                        break;
                }
                if (n == nodeCount)
                    continue;
            }
            params = source->field47Emission;
            if (++*delay <= params->value)
                continue;
            PushMatrix();
            mdlCalcNodeMatrix(node, 1);
            PopMatrix();
            transform = &node->matrix;
            for (particle = 0; particle < params->count; particle++) {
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
                s32 spread = params->sizeSpread;
                s32 maxRand = params->randomSize + spread + 1;
                s32 minSize = params->size - spread;
                s32 randomSize = rand() % maxRand;
                s32 speed = params->speed * 16;
                s16 angleX = params->valueB;
                s16 spreadX = params->valueC;
                s32 gravity = params->gravity * 16;
                s16 angleY = params->valueD;
                s16 item = source->index;
                s16 spreadY = params->valueE;
                s32 radius = params->radius;
                s32 height = params->height;
                s32 size = ((minSize > 0 ? minSize : 0) + randomSize) * mdlScale >> 12;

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
                fclAllocEffectWorkNopProc(item, emission.words, NULL, NULL);
            }
            *delay = params->value;
        } else if (node->drawType == 7) {
            if (++node->effectNodeMatricesBufB > node->indexHi) {
                btlInitEffectTableWork_t *entry;
                s16 child;

                mdlUpdateNodesValueB = effect->effectNodeMatricesValueE + node->indexLo;
                child = mdlCalcNodeMatrixArgBuild(effect->effectNodeMatricesPtr, effect->effectNodeMatricesPtrB,
                                             effect->flags, effect->effectNodeMatricesValue, NULL, 0, 0, 0);
                entry = &mdlTable->objs[child];
                entry->flagsB = (entry->flagsB & ~0x180) | (effect->flagsB & 0x180);
                mdlCalcNodeMatrixScaled(node->bufIndex, node->effectNodeMatricesValueG, node->effectNodeMatricesValueH,
                                       child);
                node->effectNodeMatricesBufB = 0;
            }
        }
    }

    effects = work->objs;
    count = work->objCount;
    for (effect = effects, i = 0; i < count; i++) {
        s32 flags = effect->flagsB;
        btlCalcEffectNodeMatricesWorkC_t *file = effect->effectNodeMatricesPtrB;
        effect++;
        if ((flags & 1) && file != NULL) {
            btlInitEffectTableWork_t *entry = &effects[(s16)i];
            if (!(flags & 4))
                entry->flagsB |= 6;
        }
    }
    updates += mdlUpdateNodesProc();
    work = mdlTable;
    for (effect = work->objs, i = 0; i < work->objCount; effect++, i++, work = mdlTable) {
        btlInitEffectTableWork_t *other, *finished;
        s32 flags = effect->flagsB;
        s32 n;
        s16 index, timer;

        if (!(flags & 1))
            continue;
        if (!(flags & (0x10000 | 0x800 | 0x2000)))
            continue;
        for (other = work->objs, n = 0; n < work->objCount; n++, other++) {
            if ((other->flagsB & 1) && other->effectNodeMatrixIndex == effect->effectNodeMatrixIndex &&
                other->effectNodesBuf < other->field47Value)
                break;
        }
        if (n != work->objCount)
            continue;
        index = i;
        finished = &work->objs[index];
        timer = finished->timer;
        for (n = 0; n < timer; n++) {
            btlEffectNodeMatrix_t *owned = mdlFindScaledNode(mdlTable->nodeMatrices, mdlTable->dataCount,
                                                            index, -1);
            if (owned == (btlEffectNodeMatrix_t *)-1)
                break;
            mdlCalcNodeMatrixArgUpdate(index, owned->value);
        }
        finished->flagsB = 0;
    }
    if (updates == 0) {
        work->matrix = 4096;
        work->matrixWords = 0;
        work->scale = 4096;
        work->valueE = 0;
        work->scaleC = 4096;
        work->valueF = 0;
        work->valueG = 0;
        work->resultBuf = 0;
    }
}
#else
INCLUDE_ASM(mdlUpdateNodes);
#endif

#ifdef NON_MATCHING
/* jump table in an asm-data unit and regalloc/scheduling (1686 words differ; +9 words) */
void fclEffectDrawModel(s32 *layerOverride, s32 layer, btlEffectDrawPrims_t *prims,
                        s32 projMode, s32 skipDraw)
{
    MATRIX view, identity, active;
    ScePspFMatrix4 savedView;
    btlEffectNodeMatrix_t *node;
    s32 projection;
    s32 i;

    btlProjMode = projMode;
    node = mdlTable->nodeMatrices;
    projection = gteGetH();
    view = *btlGetViewMatrix();
    gte_SetRotMatrix(&view);
    gte_SetTransMatrix(&view);
    mdlUpdateNodes();
    fclInitModelIdentity(&identity);
    identity.t[0] = 0;
    identity.t[1] = 0;
    identity.t[2] = 0;
    view = *btlGetViewMatrix();
    PushMatrix();
    savedView = sysGuViewMatrix;

    for (i = 0; i < mdlTable->dataCount; ++i, ++node) {
        btlInitEffectTableWork_t *effect;
        s32 kind;
        s32 scale, red, green, blue;

        if (node->bufIndex == -1) {
            continue;
        }
        effect = &mdlTable->objs[node->bufIndex];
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
        mdlCalcNodeMatrix(node, 0);
        if (node->sprObj == (btlSprObj_t *)-1) {
            continue;
        }
        gteSetPrimBlendProc(&identity, &node->matrix, &active);
        fclEffectDrawModelValueD = node->matrix;
        gte_SetRotMatrix(&active);
        gte_SetTransMatrix(&active);
        scale = scale * (s16)node->scaleD >> 12;
        blue = (s16)node->scaleZ * scale >> 12;
        red = (s16)node->scaleX * scale >> 12;
        green = (s16)node->scaleY * scale >> 12;
        switch ((s8)(node->flags >> 24)) {
        case 0: {
            btlSprObj_t *mesh = node->sprObj;
            btlEffectPackedPrims_t *commands = mesh->commands;
            u32 n;

            for (n = 0; n < mesh->commandCount; ++n) {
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
                    fclInitModelScratch(work, mesh, commands, prims, layerOverride, layer,
                                        effect, &node->matrix, red, green, blue);
                    if (!skipDraw) {
                        fclEffectDrawModelTris();
                        commands = work->commands;
                        prims = work->prims;
                    }
                    n += work->count - 1;
                    break;
                case 0x2D:
                    work = &btlGetScratchBuf(0)->effectPoly;
                    fclInitModelScratch(work, mesh, commands, prims, layerOverride, layer,
                                        effect, &node->matrix, red, green, blue);
                    work->options[0] = effect->polyOptions[0];
                    work->options[1] = effect->polyOptions[1];
                    if (!skipDraw) {
                        fclProjectModelFT4();
                        commands = work->commands;
                        prims = work->prims;
                    }
                    n += work->count - 1;
                    break;
                case 0x35:
                    work = &btlGetScratchBuf(0)->effectPoly;
                    fclInitModelScratch(work, mesh, commands, prims, layerOverride, layer,
                                        effect, NULL, red, green, blue);
                    if (!skipDraw) {
                        fclProjectModelGT3();
                    }
                    commands = work->commands;
                    prims = work->prims;
                    n += work->count - 1;
                    break;
                case 0x3C:
                    work = &btlGetScratchBuf(0)->effectPoly;
                    fclInitModelScratch(work, mesh, commands, prims, layerOverride, layer,
                                        effect, NULL, red, green, blue);
                    if (!skipDraw) {
                        btlEffectPolyScratch_t *state = &btlGetScratchBuf(0)->effectPoly;
                        btlEffectPackedPrims_t *commandsSaved = state->commands;
                        btlEffectDrawPrims_t *primsSaved = state->prims;

                        btlGetScratchBuf(0);
                        state->prims = primsSaved;
                        state->commands = commandsSaved;
                        state->count = 0;
                        commands = work->commands;
                        prims = work->prims;
                    }
                    n += work->count - 1;
                    break;
                case 0x3D:
                    work = &btlGetScratchBuf(0)->effectPoly;
                    fclInitModelScratch(work, mesh, commands, prims, layerOverride, layer,
                                        effect, NULL, red, green, blue);
                    if (!skipDraw) {
                        fclProjectModelGT4();
                    }
                    commands = work->commands;
                    prims = work->prims;
                    n += work->count - 1;
                    break;
                }
            }
            break;
        }
        case 2: {
            sprObj_t *sprite = &fldCharaSprPool->obj[node->spriteIndex];
            SVECTOR center = fclEffectDrawModelValueC[0];
            u32 depth;
            s32 priority;
            s16 spriteScale;

            gte_ldv0(&center);
            gte_rtps();
            gte_stsxy(&sprite->x);
            gte_stsz(&depth);
            priority = fclEffectDrawFuncs[(effect->flagsB >> 7) & 3](depth, layer);
            sprite->colorR = red * 255 >> 12;
            sprite->colorG = green * 255 >> 12;
            sprite->colorB = blue * 255 >> 12;
            sprite->prio = priority;
            spriteScale = ((projection << 12) / (s32)depth) * node->nodeMatrixScaledBufB >> 12;
            sprite->scale = spriteScale * mdlScale >> 12;
            if (effect->flagsB & 0x4000) {
                sprite->flags |= 8;
            } else {
                sprite->flags &= ~8;
            }
            break;
        }
        case 5:
            efcField47DrawValueF[2] = blue * 255 >> 12;
            efcField47DrawValueF[0] = red * 255 >> 12;
            efcField47DrawValueF[1] = green * 255 >> 12;
            break;
        }
    }
    sysGuViewMatrix = savedView;
    PopMatrix();
    view = *btlGetViewMatrix();
    gte_SetRotMatrix(&view);
    gte_SetTransMatrix(&view);
}
#else
INCLUDE_ASM(fclEffectDrawModel);
#endif

INCLUDE_ASM(fclEffectFreeWork);

void fclEffectFreeWorkNop(void)
{
}

INCLUDE_ASM(fclAllocEffectWork);

s32 fclAllocEffectWorkCalc(void)
{
    s32 count = sysMemWork->recCount;
    btlCalcEffectNodeMatricesWorkB_t *rec = sysMemWork->rec;
    s32 i;

    for (i = 0; i < count; i++, rec++) {
        if (rec->head != NULL) {
            return 1;
        }
    }
    return 0;
}

void mdlRecClear(s32 index)
{
    btlCalcEffectNodeMatricesWorkB_t *rec = &sysMemWork->rec[index];
    btlEffectNodeMatricesWorkBHead_t *head;

    for (head = rec->head; head != NULL; head = head->head) {
        if (head->value & 2) {
            head->value = 0;
        }
    }
    rec->allocItemFlags = 0;
    rec->head = NULL;
}

void fclAllocEffectWorkSet(s32 index, s16 a2)
{
    sysMemWork->rec[index].scale = a2;
}

INCLUDE_ASM(fclAllocEffectWorkNopSet);
INCLUDE_ASM(fclAllocEffectWorkNopProc);

void fclAllocEffectWorkNop(void)
{
}

#ifdef NON_MATCHING
/* Register allocation, loop layout and quad setup scheduling (591 words differ; 601 vs 603 words) */
void fclSummonEffectDrawDraw(char flags, s32 drawArg)
{
    s32 bank = flags & 1;
    fclSummonEffectDrawScratch_t *work;
    btlCalcEffectNodeMatricesWorkB_t *rec;
    btlEffectNodeMatricesWorkBHead_t *node;
    s32 i;

    sysMemWork->bufIndex = bank;
    sysMemWork->bufCur = sysMemWork->bufBase;
    work = &btlGetScratchBuf(0)->summonEffectDraw;
    work->drawArg = drawArg;
    rec = sysMemWork->rec;
    work->pool = sysMemWork;
    sysMemWork->valueB = 0;
    work->rec = rec;

    for (i = 0; i < sysMemWork->recCount; i++) {
        work->bankValue = rec->bankValue[bank];
        work->node = rec->head;
        for (node = work->node; node != NULL; node = work->node) {
            union {
                MATRIX matrix;
                struct { s32 basis[5]; VECTOR origin; };
            } local;
            s16 scale = rec->scale;
            s16 age = node->age;
            s16 fadeIn = rec->fadeIn;
            SVECTOR *cornerOffset;
            fclSummonScreenPoint_t *screen;
            s32 j;
            s16 x, y, z;
            s16 reflectedY, reflectedVelocity;
            fclSummonScreenPoint_t updatedPoint;

            work->scale = scale;
            if (age < fadeIn) {
                work->scale = (scale * rsin((age * 1024) / fadeIn)) >> 12;
                rec = work->rec;
                node = work->node;
            }
            work->fadeTime = rec->fadeIn + rec->hold;
            if (work->fadeTime < node->age) {
                work->fadeTime = node->age - work->fadeTime;
                scale = work->scale;
                work->scale = (scale * rsin((work->fadeTime * 1024) / rec->fadeOut + 1024)) >> 12;
                node = work->node;
                rec = work->rec;
                fclSummonEffectDrawSetColor(work, node);
                if (rec->allocItemFlags & 0x2000) {
                    work->node = node->head;
                    continue;
                }
            } else {
                fclSummonEffectDrawSetColor(work, node);
                if (rec->allocItemFlags & 0x2000) {
                    work->node = node->head;
                    continue;
                }
            }

            work->transformWords[0] = 0x1000;
            x = node->width >> 1;
            work->halfWidth = x;
            work->transformWords[2] = 0x1000;
            y = node->height >> 1;
            work->halfHeight = y;
            z = node->quadZ;
            work->transformWords[1] = 0;
            work->corners[0].vx = -x;
            work->transformWords[3] = 0;
            work->corners[1].vx = x;
            work->transformWords[4] = 0x1000;
            work->corners[2].vx = -x;
            work->corners[3].vx = x;
            work->transform.t[0] = 0;
            work->corners[0].vy = -y;
            work->corners[2].vy = y;
            work->corners[0].vz = z;
            work->corners[1].vy = -y;
            work->corners[3].vy = y;
            work->corners[3].vz = z;
            work->corners[2].vz = z;
            work->corners[1].vz = z;
            work->transform.t[1] = 0;
            work->transform.t[2] = 0;
            PushMatrix();
            gteLoadRotMatrixProc(work->node->angles, work->transformWords);
            node = work->node;
            work->transform.t[1] = node->position.vy >> 3;
            work->transform.t[2] = node->position.vz >> 3;
            work->transform.t[0] = node->position.vx >> 3;
            local.matrix = work->transform;
            if (work->rec->allocItemFlags & 0x20) {
                MATRIX rollMatrix;
                VECTOR rotated;
                work->roll.vx = 0;
                work->roll.vz = node->rotation.vz;
                work->roll.vy = 0;
                gteLoadRotMatrix(&work->roll, &rollMatrix);
                ApplyMatrixLV(&rollMatrix, &local.origin, &rotated);
                local.origin.vx = rotated.vx;
                local.origin.vy = rotated.vy;
                local.origin.vz = rotated.vz;
            }
            gte_SetRotMatrix(btlGetViewMatrix());
            gte_SetTransMatrix(btlGetViewMatrix());
            cornerOffset = work->corners;
            screen = work->screen;
            j = 0;
            do {
                SVECTOR corner;
                corner.vx = local.origin.vx + cornerOffset->vx;
                corner.vy = local.origin.vy + cornerOffset->vy;
                corner.vz = local.origin.vz + cornerOffset->vz;
                cornerOffset++;
                gte_ldv0(&corner);
                gteRtpsMap();
                if (j == 0)
                    gte_stsz(&work->depth);
                j++;
                gte_stsxy(screen->xy);
                screen++;
            } while (j != 4);
            PopMatrix();
            if (work->rec->allocItemFlags & 4) {
                POLY_GT4 prim;
                f32 corners[12];
                u32 color;
                s32 u0, u1, v0, v1, layer;
                drawCmd_t *cmd;

                prim.r0 = 9;
                *(u8 *)&prim.x0 = 0x2C;
                btlGetScratchBufNopESet(&prim, (work->rec->allocItemFlags >> 10) & 1);
                memcpy(&prim.x0, &work->screen[0], sizeof(work->screen[0]));
                memcpy(&prim.x1, &work->screen[1], sizeof(work->screen[1]));
                memcpy(&prim.x2, &work->screen[2], sizeof(work->screen[2]));
                memcpy(&prim.x3, &work->screen[3], sizeof(work->screen[3]));
                prim.r0 = work->red;
                prim.g0 = work->green;
                prim.b0 = work->blue;
                rec = work->rec;
                prim.tpage = btlGetScratchBufPreNopGet((rec->allocItemFlags >> 8) & 3,
                                                       (rec->allocItemFlags >> 11) & 3, rec->pageX, rec->pageY);
                rec = work->rec;
                prim.clut = btlGetWorkMemNopGet(rec->clutX, rec->clutY);
                u0 = work->textureU;
                prim.u2 = u0;
                prim.u0 = u0;
                u1 = (u8)(work->textureU + work->rec->textureWidth - 1);
                prim.u3 = u1;
                prim.u1 = u1;
                v0 = work->textureV;
                prim.v1 = v0;
                prim.v0 = v0;
                color = fclSummonDoubleChannel(prim.r0) | (fclSummonDoubleChannel(prim.g0) << 8) |
                        (fclSummonDoubleChannel(prim.b0) << 16);
                v1 = (u8)(work->textureV + work->rec->textureHeight - 1);
                prim.v3 = v1;
                prim.v2 = v1;
                layer = (s32)work->depth / 4 + 0x100;
                memset(corners, 0, sizeof(corners));
                if (color != 0)
                    color |= 0xFF000000U;
                corners[0] = prim.x0;
                corners[3] = prim.x1;
                corners[6] = prim.x2;
                corners[9] = prim.x3;
                corners[1] = prim.y0;
                corners[4] = prim.y1;
                corners[7] = prim.y2;
                corners[10] = prim.y3;
                cmd = drawCmdCreateSpriteScaled(0x10A, layer, color, corners, u1 - u0, v1 - v0, u0, v0);
                cmd->clutOffset = 0;
                gteSetPrimBlend((prim.tpage >> 5) & 3, cmd, 0);
            } else {
                GuVertexCV16 quad[4];
                /* The untextured fallback uses the low halfword for both coordinates. */
                quad[0].y = work->screen[0].xy[0];
                quad[1].y = work->screen[1].xy[0];
                quad[2].y = work->screen[2].xy[0];
                quad[3].y = work->screen[3].xy[0];
                quad[0].color = -1;
                quad[0].x = work->screen[0].xy[0];
                quad[1].x = work->screen[1].xy[0];
                quad[2].x = work->screen[2].xy[0];
                quad[3].x = work->screen[3].xy[0];
                quad[3].color = -1;
                quad[2].color = -1;
                quad[1].color = -1;
                drawCmdCreatePolyG4(10, quad);
            }
            node = work->node;
            rec = work->rec;
            node->position.vx += node->velocity.vx;
            node->position.vz += node->velocity.vz;
            node->velocity.vx += node->acceleration.vx;
            node->velocity.vz += node->acceleration.vz;
            node->rotation.vx += node->angularVelocity.vx;
            node->rotation.vy += node->angularVelocity.vy;
            node->rotation.vz += node->angularVelocity.vz;
            node->angularVelocity.vx += node->angularAcceleration.vx;
            node->angularVelocity.vy += node->angularAcceleration.vy;
            node->angularVelocity.vz += node->angularAcceleration.vz;
            node->position.vy += node->velocity.vy;
            node->velocity.vy += node->acceleration.vy;
            if ((rec->allocItemFlags & 0x10) && node->position.vy > 0) {
                reflectedY = -node->position.vy;
                reflectedVelocity = -node->velocity.vy;
                node->position.vy = reflectedY;
                node->velocity.vy = reflectedVelocity;
                node->position.vy = (reflectedY * rec->bounceScale) >> 12;
                node->velocity.vy = (reflectedVelocity * rec->bounceScale) >> 12;
            }
            gteRtpsMapClip(node->position.vx >> 1, node->position.vy >> 1, node->position.vz >> 1);
            gte_stsxy(updatedPoint.xy);
            node = work->node;
            rec = work->rec;
            work->node = node->head;
        }

        work->link = &rec->head;
        work->node = rec->head;
        rec->field04Value = 0;
        if (work->node != NULL) {
            do {
                node = work->node;
                node->age++;
                if (rec->limit < node->age) {
                    node->value = 0;
                } else {
                    *work->link = node;
                    work->pool->valueB++;
                    work->link = &work->node->head;
                    rec->field04Value++;
                }
                work->node = work->node->head;
            } while (work->node != NULL);
            work->rec = ++rec;
            *work->link = NULL;
        } else {
            *work->link = NULL;
            work->rec = ++rec;
        }
    }
}
#else
INCLUDE_ASM(fclSummonEffectDrawDraw);
#endif

INCLUDE_ASM(fclSummonEffectInitModelProc);

s32 fclSummonEffectGetParam(fclSummonEffectGetParamWorkB_t *a1, fclSummonEffectGetParamWork_t *a2)
{
    switch (a1->entryId) {
    case 1:
        a2->distSq = ((u32)fclSummonEffectMainValueD[1] << 16) | (u16)fclSummonEffectMainValueD[0];
        break;
    case 2:
        a2->distSq = ((u32)fclSummonEffectMainFlagF[1] << 16) | (u16)fclSummonEffectMainFlagF[0];
        break;
    }
    return 0;
}

INCLUDE_ASM(fclSummonEffectDrawPoints);
INCLUDE_ASM(fclSummonEffectDrawModel);
INCLUDE_ASM(fclSummonEffectLoadMesWin);
INCLUDE_ASM(fclSummonEffectLoadDone);
INCLUDE_ASM(fclSummonEffectDrawWobble);
INCLUDE_ASM(fclSummonEffectDrawWobbleLoad);
INCLUDE_ASM(fclSummonEffectMainLoad);
INCLUDE_ASM(fclSummonEffectMain);

void fclSummonEffectStateInitNopId0(s32 a1)
{
}

void fclSummonEffectClearPersona(void)
{
    fclSummonDecidedPersona = 0;
}

INCLUDE_ASM(fclSummonEffectStartEndAtex);
INCLUDE_ASM(fclSummonEffectEnd);
INCLUDE_ASM(fclSummonEffectStartAnime);

void fclSummonEffectResetCount(void)
{
    fclSummonEffectEndAtexFlag = 0;
    fclSummonEffectWaitCount = 0;
}

INCLUDE_ASM(fclSummonEffectWaitModel);
INCLUDE_ASM(fclSummonEffectSetCharaAnime);
INCLUDE_ASM(fclSummonEffectFadeInSprite);

void fclSummonEffectStartMes(void)
{
    fclSummonEffectEndAtexFlag = 0;
    fclSummonEffectStepMask |= 0xC0u;
}

INCLUDE_ASM(fclSummonEffectFadeOut);
INCLUDE_ASM(fclSummonEffectStartAtex);
INCLUDE_ASM(fclSummonEffectWaitMes);

#ifdef NON_MATCHING
/* 14 of 13 words differ: retest */
void *fclSummonEffectResetFade(void)
{
  fclSummonEffectFade1.flag = 1;
  fclSummonEffectFade1.frames = 64;
  fclSummonEffectFade1.personaMutateEffectAlphaDown = (s32 *)fclSummonEffectAlphaDown;
  fclSummonEffectFadeOutFlag = 0;
  fclSummonEffectFade1.count = 0;
  return fclSummonEffectAlphaDown;
}
#else
INCLUDE_ASM(fclSummonEffectResetFade);
#endif

INCLUDE_ASM(fclSummonEffectInit);
INCLUDE_ASM(fclSummonEffectDraw);

#ifdef NON_MATCHING
/* 16 aligned diffs: primitive and model work store scheduling */
void fclSummonEffectInitModel(void)
{
    struct {
        fclSummonEffectColor_t color __attribute__((aligned(4)));
        u8 *prims[2];
        u16 rect[6];
    } args;
    fclSummonEffectModelSetup_t *setup = &fclSummonEffectFadeOutValueB;
    btlEffectNodeMatrixArgB_t *entry = fclSummonEffectEntryBuf;
    btlCalcEffectNodeMatricesWorkC_t *file;
    fclSummonEffectModelWorkPtr_t *work;
    mapPrimWork_t *prim;
    s32 index;
    s32 frame;

    args.color = lit_InitFuncIs089f439c_08c01fb8;
    /* This symbol aliases the fourth packed matrix word. */
    fclSummonEffectFadeOutFlagC[0] = 0;
    file = fclSummonEffectFileBuf;
    setup->model.transform.basis[0] = 4096;
    setup->model.transform.basis[1] = 0;
    setup->model.transform.basis[2] = 4096;
    setup->model.transform.basis[4] = 4096;
    setup->model.transform.translation[0] = 0;
    setup->model.transform.translation[1] = 0;
    setup->model.transform.translation[2] = 0;
    setup->file = file;
    setup->color = 0x7F00;
    setup->entry = entry;
    setup->flags = 0;
    mdlInitTable(&fclSummonEffectMdlTable, 1, entry->count);
    index = fclEffectDrawModelTrisProcC(setup->entry, setup->file, setup->flags, setup->color,
                                       setup->model.transform.basis, 0);
    setup->model.indexWord = index;
    mdlShowObj(index);
    fclSummonEffectModelParamPtr = &setup->model;
    fclSummonEffectDrawModelFlagB = 1;
    sysSetFrameInterval(3);
    if (fclSummonEffectModelReady == 0) {
        sndPlayVelvetSe(1);
    }

    args.prims[1] = mapPrimWork->summonPrims[1];
    args.prims[0] = mapPrimWork->summonPrims[0];
    fclSummonEffectDrawCountB = 30;
    args.rect[0] = 620;
    args.rect[1] = 472;
    args.rect[2] = 16;
    args.rect[3] = 16;
    args.rect[5] = 508;
    args.rect[4] = 0;
    index = fclSummonEffectInitModelProc(args.prims, args.color.rgb, args.rect, NULL, 0xDB0);
    fclSummonEffectModelWork.index = index;
    fclSummonEffectModelWorkPtr = &fclSummonEffectModelWork;
    /* Clear the corresponding matrix word in the second work record. */
    fclSummonEffectInitModelUnread[0] = 0;
    work = fclSummonEffectModelWorkPtr;
    work->accelY = 4;
    work->flagsLow = 32;
    work->spreadY = 1024;
    work->radius = 600;
    work->height = 100;
    work->speed = 256;
    work->flagsHigh = 16;
    work->transform.basis[0] = 4096;
    work->transform.basis[1] = 0;
    work->transform.basis[2] = 4096;
    work->spreadX = 512;
    work->transform.basis[4] = 4096;
    work->transform.translation[0] = 0;
    work->transform.translation[1] = 0;
    work->transform.translation[2] = 0;
    fclSummonEffectEndAtexFlag = 0;
    fclSummonEffectWaitCount = 0;
    frame = fclSummonEffectFrameCount;
    work->angleY = (frame & 3) << 10;
    work->params = NULL;
    work->angleX = 512;
}
#else
INCLUDE_ASM(fclSummonEffectInitModel);
#endif

INCLUDE_ASM(fclSummonEffectWaitInput);

#ifdef NON_MATCHING
/* Saved-register rotation and a missing rematerialized wait-count address at loop exit (34 aligned diffs). */
void fclSummonEffectWaitAtex(void)
{
    s32 done = fclSummonEffectDoneMask;
    s32 ready;
    s32 ending;

    if (done & 0x20) {
        if (done & 2) {
            if (fclSummonEffectEndAtexFlag == 0) {
                s32 modelReady;
                fclSummonEffectEndAtexFlag = 1;
                modelReady = fclSummonEffectModelReady;
                if (modelReady == 0)
                    sndPlayVelvetSe(modelReady);
                evtAtexAlloc(13, 0, &fclSummonEffectWaitAtexState);
                sysSetFrameInterval(2);
            }
        }
    }
    if (fclSummonEffectWaitCount == 85) {
        fclPersonaStockWork[0] = 1;
    } else if (fclSummonEffectWaitCount >= 90) {
        fclSummonEffectNextState = 3;
        fclSummonEffectWaitCount = 0;
    }
    ending = fclSummonEffectEndAtexFlag;
    if ((u32)ending != 1)
        return;

    ++fclSummonEffectWaitCount;
    if (fclSummonEffectModelReady == 0) {
        if (sysPadCheckTrigger(8)) {
            drawFadeOutWhite(16);
            drawFadeWait();
            fclSummonEffectModelReady = ending;
        }
    }
    ready = fclSummonEffectModelReady;
    if (ready) {
        fclSummonEffectInitFlags_t *work = &fclSummonEffectInitFlagB;
        u32 timer;

        sysWaitFrame(0);
    updateAtex:
        do {
            evtAtexStopByIdUpdate();
            timer = ++fclSummonEffectWaitCount;
            if (timer == 85)
                goto showStock;
        } while (timer < 90);
        fclSummonEffectNextState = 3;
        fclSummonEffectWaitCount = 0;
        return;

    showStock:
        work->stockVisible = 1;
        goto updateAtex;
    }
}
#else
INCLUDE_ASM(fclSummonEffectWaitAtex);
#endif

INCLUDE_ASM(fclPersonaStockSetupPicks);
INCLUDE_ASM(fclPersonaStockDrawPrompts);

void fclPersonaStockClearWork(void)
{
    s32 *flag;

    fclPersonaStockClearWorkUnreadF = 0;
    fclPersonaStockCarryIdPtr = NULL;
    fclPersonaStockStoredIdPtr = NULL;
    fclPersonaStockClearWorkUnreadE = 0;
    fclPersonaStockMesWin = 0;
    flag = fclPersonaStockClearWorkFlagT;
    do {
        *flag = 0;
    } while (++flag != fclPersonaStockClearWorkFlagT + 2);
    fclPersonaStockClearWorkUnreadD = 0;
    fclPersonaStockClearWorkUnreadC = 0;
    fclPersonaStockClearWorkFlagQ[0] = 0;
    flag = fclPersonaStockClearWorkFlagP;
    do {
        *flag = 0;
    } while (++flag != fclPersonaStockClearWorkFlagP + 2);
    fclPersonaStockClearWorkFlagO[0] = 0;
    flag = fclPersonaStockClearWorkFlagN;
    do {
        *flag = 0;
    } while (++flag != fclPersonaStockClearWorkFlagN + 2);
    fclPersonaStockClearWorkUnreadB = 0;
    fclPersonaStockClearWorkUnread = 0;
    menuMoveStart(&fclPersonaStockStatusMove, -352, 26, 4, 26, 1, 0, 4);
    menuMoveStart(&fclPersonaStockParamsMove, -352, 124, 4, 124, 1, 0, 4);
    menuMoveStart(&fclPersonaStockPersonalityMove, 4, 272, 4, 213, 1, 0, 4);
    menuMoveStart(&fclPersonaStockPanelMove, 480, 168, 306, 168, 1, 0, 4);
    menuMoveStart(&fclPersonaStockLeftListMove, -259, 125, 4, 125, 1, 0, 4);
    menuMoveStart(&fclPersonaStockRightListMove, 657, 125, 299, 125, 1, 0, 4);
    menuMoveStart(&fclPersonaStockPartyMove, 558, 32, 376, 32, 1, 0, 4);
    fclPersonaStockMoneyWinTextPtr = fclPersonaStockMoneyWinText;
    menuMoneyWinSetText(fclPersonaStockMoneyWinText);
    shopSetPicture(0, 1, 0);
}

INCLUDE_ASM(fclPersonaStockInit);

s32 fclPersonaStockRunState(void)
{
    s32 (*init)();

    if (fclPersonaStockPrevState != fclPersonaStockState
        && (init = fclPersonaStockStateTable[fclPersonaStockState].init,
            fclPersonaStockPrevState = fclPersonaStockState,
            init(),
            fclPersonaStockPrevState == 7))
    {
        return shopReturnToMenu();
    }
    else
    {
        return fclPersonaStockStateTable[fclPersonaStockPrevState].update(0);
    }
}

INCLUDE_ASM(fclPersonaStockStartInit);

void fclPersonaStockStartUpdate(void)
{
    fclPersonaStockState = 1;
}

INCLUDE_ASM(fclPersonaStockExitUpdate);

s32 fclPersonaStockStateInitId7(void)
{
    return shopRefreshPartyStats();
}

INCLUDE_ASM(fclPersonaStockListUpdate);
INCLUDE_ASM(fclPersonaStockPickInit);
INCLUDE_ASM(fclPersonaStockPickUpdate);

#ifdef NON_MATCHING
/* Fallback input path reuses the window base instead of rematerializing it (2 aligned diffs). */
void fclPersonaStockMesUpdate(void)
{
    fclPersonaStockWork_t *work = &fclPersonaStockCarryTop;

    if (evtMesWinCheckFlag(fclPersonaStockMesWin, 4)) {
        fclPersonaStockPersona = DAT_PERSONA_NULL;
        evtMesClearChars();
        evtMesWinClose(fclPersonaStockMesWin);
        menuMesBandClose(0);
        work->listUpdateFlags[2] = 1;
        menuMoveStart(&fclPersonaStockMove, 0, 292, 0, -224, 1, 0, 30);
        while (menuMoveUpdate(5, &fclPersonaStockMove))
            sysWaitFrame(0);
        work->listUpdateFlags[2] = 0;
        fclPersonaStockState = 9;
        menuMoveStart(&fclPersonaStockStatusMove, -352, 26, 4, 26, 1, 0, 4);
        menuMoveStart(&fclPersonaStockLeftListMove, -259, 125, 4, 125, 1, 0, 4);
        menuMoveStart(&fclPersonaStockRightListMove, 657, 125, 299, 125, 1, 0, 4);
        menuMoveStart(&fclPersonaStockPartyMove, 558, 32, 376, 32, 1, 0, 4);
        work->listUpdateFlags[0] = 0;
    } else if (evtMesWinCheckFlag(fclPersonaStockMesWin, 6)) {
        if (sysPadCheckTrigger(0x2000))
            evtMesWinSetFlags(fclPersonaStockMesWin, 0x10);
    } else if (sysPadCheckTrigger(0x2000)) {
        evtMesWinSetFlags(fclPersonaStockMesWin, 0x20);
    }
}
#else
INCLUDE_ASM(fclPersonaStockMesUpdate);
#endif

INCLUDE_ASM(fclPersonaStockStatusUpdate);
INCLUDE_ASM(fclPersonaStockBuildList);
INCLUDE_ASM(fclPersonaStockSwapUpdate);
INCLUDE_ASM(fclPersonaStockSetPanels);
INCLUDE_ASM(fclPersonaStockExitInit);
INCLUDE_ASM(fclPersonaStockStatusInit);
INCLUDE_ASM(fclPersonaStockMesInit);
INCLUDE_ASM(fclPersonaStockDeleteInit);

void fclPersonaStockSwapInit(void)
{
    fclPersonaStockSetPanels(11);
    fclPersonaStockMoneyWinTextPtr = fclPersonaStockMoneyWinText;
    menuMoneyWinSetText(fclPersonaStockMoneyWinText);
}

INCLUDE_ASM(fclPersonaStockListInit);
INCLUDE_ASM(fclPersonaStockDeleteUpdate);

#ifdef NON_MATCHING
/* literal pools, split data symbols, register allocation and scheduling (1465 words differ; 17 words larger) */
void fclPersonaStockDraw(void)
{
    fclPersonaStockWork_t *work = &fclPersonaStockCarryTop;

    if (fclPersonaStockDrawFlags & 0x200) {
        u32 color;

        if (shopDrawOneTimeListValueB[0] < 0) {
            shopDrawOneTimeListCountB.count -= 15;
            if (shopDrawOneTimeListCountB.count < 0) {
                shopDrawOneTimeListValueB[0] = 0;
                shopDrawOneTimeListCountB.count = 0;
            }
        } else if (shopDrawOneTimeListValueB[0] > 0) {
            shopDrawOneTimeListCountB.count += 15;
            if (shopDrawOneTimeListCountB.count > 128) {
                shopDrawOneTimeListCountB.count = 128;
                shopDrawOneTimeListValueB[0] = 0;
            }
        }
        color = (u32)(u8)shopDrawOneTimeListCountB.count << 24;
        menuDrawRect(0x1C, 0, 0, 480, 272, color, color, color, color);
    }

    switch (fclPersonaStockState) {
    case 9:
    case 3:
    case 4: {
        char stockLabel[] = { 0, 8, 0, 8, 0, 8, -1, -1 };
        s32 title = shopGetPictureSlot(12);
        s32 titleStrip = shopGetPictureSlot(12);
        s32 titleEnd = shopGetPictureSlot(12);
        s32 level = shopGetPictureSlot(6);
        s32 name = shopGetPictureSlot(6);
        s32 number = shopGetPictureSlot(6);
        s32 arcana = shopGetPictureSlot(6);
        s32 details = shopGetPictureSlot(6);
        s32 background = shopGetPictureSlot(13);
        s32 cardIcon = shopGetPictureSlot(5);
        s32 arrow = shopGetPictureSlot(1);
        s32 y = fclPersonaStockTitleMove.y >> 16;
        s32 x = fclPersonaStockTitleMove.x >> 16;
        f32 titleY = y;
        s16 frameY;
        s16 frameRight;
        s32 i;
        s32 tileX;
        s32 limit;
        s32 rowOffset;
        f32 headingsY;

        drawCmdCreateSprite(title, 0x3A, -1, 0.0f, 0.0f, 256.0f, 18.0f, x, titleY);
        drawCmdCreateSprite(titleEnd, 0x3A, -1, 250.0f, 0.0f, 9.0f, 18.0f, x + 463, titleY);
        for (i = 0, tileX = x + 256; i < 26; i++, tileX += 8) {
            drawCmdCreateSprite(titleStrip, 0x3A, -1, 8.0f, 0.0f, 18.0f, 18.0f, tileX, titleY);
        }
        frameY = y + 20;
        shopSetCountArrowsDraw(0x3A, x + 468, y + 21, 4, 172, work->listTop - 1,
                               work->listCursor, work->listLen, 10, 255);
        menuDrawFrame(0x3A, x, frameY, 472, 173, 0xCA1E1AB9);
        frameRight = x + 468;
        menuDrawFrame(0x3A, frameRight, frameY, 4, 173, 0xCA1E1AB9);
        menuDrawRect(0x3B, frameRight, frameY, 4, 173, 0xCA000000, 0xCA000000, 0xCA000000, 0xCA000000);
        drawCmdCreateSprite(background, 0x3A, 0xCAFFFFFF, 0.0f, 0.0f, 467.0f, 171.0f, x + 1, y + 22);
        headingsY = y + 1;
        drawCmdCreateSprite(level, 0x3A, 0xFF080A75, 96.0f, 0.0f, 24.0f, 16.0f, x + 2, headingsY);
        drawCmdCreateSprite(name, 0x3A, 0xFF080A75, 72.0f, 32.0f, 80.0f, 16.0f, x + 38, headingsY);
        drawCmdCreateSprite(number, 0x3A, 0xFF080A75, 152.0f, 32.0f, 32.0f, 16.0f, x + 176, headingsY);
        drawCmdCreateSprite(arcana, 0x3A, 0xFF080A75, 104.0f, 16.0f, 48.0f, 16.0f, x + 232, headingsY);
        drawCmdCreateSprite(details, 0x3A, 0xFF080A75, 0.0f, 48.0f, 64.0f, 16.0f, x + 363, headingsY);
        menuDrawDigits(work->carryCount + work->storedCount, 0x3A, x + 126, y + 3);
        drawCmdCreateSprite(45, 0x39, -1, 128.0f, 0.0f, 8.0f, 12.0f, x + 134, y + 3);
        menuDrawDigits(34, 0x3A, x + 150, y + 3);

        limit = itemGetPersonaCarryMax();
        for (i = 0, rowOffset = 0; i < limit; i++, rowOffset += 17) {
            u32 id = work->listIds[i + work->listTop];
            u32 counts[2];
            fclPersonaStockListEntry_t *entry;
            s32 source;
            s16 rowY;
            s16 lineRight = x + 296;
            s16 boxX;

            counts[0] = itemGetPersonaCarryMax();
            counts[1] = itemGetPersonaStockMax();
            entry = &fclPersonaStockPickRecs[0];
            if (entry->id != id) {
                entry = NULL;
                for (source = 0; source < 2; source++) {
                    u32 j;
                    for (j = 0; j < counts[source]; j++) {
                        if (fclPersonaStockListBuf[source][j].id == id) {
                            entry = &fclPersonaStockListBuf[source][j];
                            break;
                        }
                    }
                    if (entry != NULL) {
                        break;
                    }
                }
            }
            if (i + work->listTop == work->carryCount + 1) {
                s16 lineY;

                rowY = y + (s16)rowOffset;
                lineY = rowY + 22;
                menuDrawLine(0x3A, x + 1, lineY, frameRight, lineY, 0xCA1E1AB9, 0xCA1E1AB9);
                lineY = rowY + 39;
                menuDrawLine(0x3A, x + 1, lineY, frameRight, lineY, 0xCA1E1AB9, 0xCA1E1AB9);
                menuDrawRect(0x3B, x + 216, rowY + 23, 79, 15, 0xCA000000, 0xCA000000, 0xCA000000, 0xCA000000);
                lineY = rowY + 38;
                menuDrawLine(0x3B, x + 216, lineY, lineRight, lineY, 0xCA000000, 0xCA000000);
                y += 17;
                limit = itemGetPersonaCarryMax() - 1;
                if (i == limit) {
                    break;
                }
            }
            rowY = y + (s16)rowOffset;
            boxX = x + 217;
            menuDrawRect(0x38, boxX, rowY + 23, 78, 15, 0xCA020217, 0xCA020217, 0xCA020217, 0xCA020217);
            menuDrawLine(0x3B, boxX, rowY + 38, lineRight, rowY + 38, 0xCA000000, 0xCA000000);
            if (id < 256 && id != 0 && entry != NULL) {
                u32 color = -1;
                s32 drawY = y + rowOffset;
                s16 labelY;
                char *personaName;
                sysGameRec_t *sources[2];
                s32 status;

                if (i == work->listCursor) {
                    menuDrawPanelBg(0x39, x + 2, drawY + 22, 464, 16, work->listBlink, 2);
                    color = 0xFF27E072;
                }
                menuDrawAmount((u8)datCharTable[id & 0xFFF].level, 0x31, x + 24, drawY + 25, color);
                personaName = datGetName(2, id & 0xFF);
                labelY = rowY + 22;
                fontDrawMesStr(personaName, x + 30, labelY, 14, 14, 0x31, color, -1, 10);
                sources[0] = fclPersonaStockListSrcs[0];
                sources[1] = fclPersonaStockListSrcs[1];
                status = (s8)sources[entry->source][entry->index].statusUnitFlags & 0xFFF;
                if (status == 8) {
                    drawCmdCreateSprite(cardIcon, 0x31, color == 0xFF27E072 ? color : 0xCA3C38D7,
                                        0.0f, 0.0f, 24.0f, 10.0f, x + 181, drawY + 24);
                } else {
                    menuDrawAmount(status, 0x31, x + 197, drawY + 25, color);
                }
                if (work->listPhase >= 20) {
                    drawCmdCreateSprite(arrow, 0x31, -1, 0.0f, 0.0f, 15.0f, 17.0f, x + 301, drawY + 20);
                } else {
                    drawCmdCreateSprite(arrow, 0x31, 0xB3FFFFFF, 0.0f, 0.0f, 15.0f, 17.0f, x + 301, drawY + 20);
                }
                if (status == 8) {
                    menuDrawItemName(sysNameTable[id].item, 0x31, x + 324, drawY + 22, color);
                } else {
                    fontDrawMesStr(stockLabel, x + 324, labelY, 14, 14, 0x31, color, -1, 3);
                }
            }
        }
        if (++work->listPhase >= 41) {
            work->listPhase = 0;
        }
        menuUpdateCursorBlink(&work->listBlink);
        break;
    }
    }

    menuDrawFacilityPartyStatus();
    if ((!fclPersonaStockListUpdateFlagB[0] || fclPersonaStockState == 5) && fclPersonaStockListUpdateFlagB[1]) {
        s16 skillX;
        s16 skillY;

        stsDrawStatusCard(0x34, fclPersonaStockStatusMove.x >> 16, fclPersonaStockStatusMove.y >> 16, 0, 1);
        stsDrawStatusParams(0, 0x38, fclPersonaStockParamsMove.x >> 16, fclPersonaStockParamsMove.y >> 16);
        stsDrawStatusPersonality(0x38, fclPersonaStockPersonalityMove.x >> 16, fclPersonaStockPersonalityMove.y >> 16, 0, 1);
        menuDrawCardFrameArg100(0x3B, fclPersonaStockStatusMove.x >> 16, fclPersonaStockStatusMove.y >> 16, 1);
        menuDrawParamFrameArg100(0x3B, fclPersonaStockParamsMove.x >> 16, fclPersonaStockParamsMove.y >> 16, 1);
        menuDrawPersonalityFrameArg100(0x3B, fclPersonaStockPersonalityMove.x >> 16, fclPersonaStockPersonalityMove.y >> 16, 1);
        skillY = fclPersonaStockPanelMove.y >> 16;
        skillX = fclPersonaStockPanelMove.x >> 16;
        menuDrawSkillListFrameArg100(0x23, skillX, skillY, 1);
        stsDrawSkillList(0x21, skillX, skillY, 0);
        if (D_08D0F3E8) {
            stsDrawSkillHelp(0x21, 54, 119, -1, 0);
        }

        if (fclPersonaStockDrawFlags & 1) {
            s32 x = fclPersonaStockLeftListMove.x >> 16;
            s32 y = fclPersonaStockLeftListMove.y >> 16;
            s32 title = shopGetPictureSlot(12);
            s32 level = shopGetPictureSlot(6);
            s32 name = shopGetPictureSlot(6);
            s32 arcana = shopGetPictureSlot(6);
            f32 xDraw = x;
            s32 frameY = y + 20;
            f32 frameDrawY = frameY;
            f32 headingY;
            s32 top;
            s32 cursor;
            s32 rowY;
            s32 i;

            drawCmdCreateSprite(title, 0x3A, -1, 0.0f, 0.0f, 259.0f, 18.0f, xDraw, y);
            drawCmdCreateSprite(127, 0x3A, 0xCAFFFFFF, 0.0f, 0.0f, 173.0f, 122.0f, xDraw, frameDrawY);
            drawCmdCreateSprite(127, 0x3A, 0xCAFFFFFF, 262.0f, 0.0f, 86.0f, 122.0f, x + 173, frameDrawY);
            menuDrawDigits(work->carryCount, 0x3A, x + 126, y + 3);
            drawCmdCreateSprite(45, 0x39, -1, 128.0f, 0.0f, 8.0f, 12.0f, x + 134, y + 3);
            menuDrawDigits(work->carryLen - 1, 0x3A, x + 150, y + 3);
            headingY = y + 1;
            drawCmdCreateSprite(level, 0x3A, -1, 96.0f, 0.0f, 24.0f, 16.0f, x + 2, headingY);
            drawCmdCreateSprite(name, 0x3A, -1, 0.0f, 32.0f, 72.0f, 16.0f, x + 34, headingY);
            drawCmdCreateSprite(arcana, 0x3A, -1, 104.0f, 16.0f, 48.0f, 16.0f, x + 190, headingY);
            top = work->carryTop;
            cursor = work->carryCursor;
            shopSetCountArrowsDraw(0x3A, x + 256, frameY, 2, 122, top - 1, cursor, itemGetPersonaCarryMax() - 1, 7, 255);
            rowY = y + 22;
            for (i = 0; i < 7; i++, rowY += 17, y += 17) {
                u16 id = fclPersonaStockCarryIdPtr[i + work->carryTop];
                u32 color = -1;

                if (i == work->carryCursor && fclPersonaStockFlag == 0) {
                    color = 0xFF27E072;
                    menuDrawPanelBg(0x39, x + 2, rowY, 252, 16, work->carryBlink, 2);
                }
                if (id == fclPersonaStockSwapPick0[0].id) {
                    color = 0xFF27E072;
                }
                if (id < 256) {
                    menuDrawAmount((u8)datCharTable[id & 0xFFF].level, 0x31, x + 24, y + 25, color);
                    fontDrawMesStr(datGetName(2, id & 0xFF), x + 30, y + 22, 14, 14, 0x31, color, -1, 10);
                } else {
                    fontDrawMesStr(fclPersonaStockEmptyLabel, x + 30, rowY, 14, 14, 0x31, color, -1, 10);
                }
            }
            if (fclPersonaStockFlag != 0) {
                work->carryBlink = 0;
            } else {
                menuUpdateCursorBlink(&work->carryBlink);
            }
        }

        if (fclPersonaStockDrawFlags & 2) {
            s32 title = shopGetPictureSlot(12);
            s32 titleEnd = shopGetPictureSlot(12);
            s32 level = shopGetPictureSlot(6);
            s32 y = fclPersonaStockRightListMove.y >> 16;
            s32 name = shopGetPictureSlot(6);
            s32 x = fclPersonaStockRightListMove.x >> 16;
            f32 titleY = y;
            f32 headingY;
            s16 frameY;
            s32 top;
            s32 cursor;
            s32 rowY;
            s32 amountY;
            s32 i;

            drawCmdCreateSprite(title, 0x3A, -1, 0.0f, 0.0f, 168.0f, 18.0f, x, titleY);
            drawCmdCreateSprite(titleEnd, 0x3A, -1, 250.0f, 0.0f, 9.0f, 18.0f, x + 168, titleY);
            menuDrawDigits(work->storedCount, 0x3A, x + 126, y + 3);
            drawCmdCreateSprite(45, 0x39, -1, 128.0f, 0.0f, 8.0f, 12.0f, x + 134, y + 3);
            menuDrawDigits(work->storedLen - 1, 0x3A, x + 150, y + 3);
            headingY = y + 1;
            drawCmdCreateSprite(level, 0x3A, -1, 96.0f, 0.0f, 24.0f, 16.0f, x + 2, headingY);
            drawCmdCreateSprite(name, 0x3A, -1, 152.0f, 16.0f, 80.0f, 16.0f, x + 34, headingY);
            frameY = y + 20;
            menuDrawFrame(0x3A, x, frameY, 177, 122, 0xCA1E1AB9);
            menuDrawFrame(0x3A, x + 173, frameY, 4, 122, 0xCA1E1AB9);
            menuDrawRect(0x3B, x, frameY, 177, 122, 0xCA000000, 0xCA000000, 0xCA000000, 0xCA000000);
            top = work->storedTop;
            cursor = work->storedCursor;
            shopSetCountArrowsDraw(0x3A, x + 173, frameY, 4, 122, top - 1, cursor, itemGetPersonaStockMax() - 1, 7, 255);
            rowY = y + 22;
            amountY = y + 25;
            for (i = 0; i < 7; i++, rowY += 17, amountY += 17) {
                u16 id = fclPersonaStockStoredIdPtr[i + work->storedTop];
                u32 color = -1;

                if (i == work->storedCursor && fclPersonaStockFlag == 1) {
                    color = 0xFF27E072;
                    menuDrawPanelBg(0x39, x + 2, rowY, 170, 16, work->storedBlink, 2);
                }
                if (id == fclPersonaStockSwapPick0[0].id) {
                    color = 0xFF27E072;
                }
                if (id < 256) {
                    menuDrawAmount((u8)datCharTable[id & 0xFFF].level, 0x31, x + 24, amountY, color);
                    fontDrawMesStr(datGetName(2, id & 0xFF), x + 30, rowY, 14, 14, 0x31, color, -1, 10);
                } else {
                    fontDrawMesStr(fclPersonaStockEmptyLabel, x + 30, rowY, 14, 14, 0x31, color, -1, 10);
                }
            }
            if (fclPersonaStockFlag != 1) {
                work->storedBlink = 0;
            } else {
                menuUpdateCursorBlink(&work->storedBlink);
            }
        }

        if (work->showArrows) {
            drawCmdCreateSprite(104, 0x3B, 0xB3FFFFFF, 0.0f, 16.0f, 24.0f, 24.0f, 272.0f, 173.0f);
            drawCmdCreateSprite(104, 0x3B, 0xB3FFFFFF, 24.0f, 16.0f, 24.0f, 24.0f, 272.0f, 216.0f);
            if (work->arrowPhase >= 21) {
                drawCmdCreateSprite(104, 0x3B, -1, 0.0f, 16.0f, 24.0f, 24.0f, 272.0f, 173.0f);
                drawCmdCreateSprite(104, 0x3B, -1, 24.0f, 16.0f, 24.0f, 24.0f, 272.0f, 216.0f);
            }
            if (work->arrowPhase >= 41) {
                work->arrowPhase = 0;
            }
            work->arrowPhase++;
        }
        if (fclPersonaStockState == 5) {
            shopDrawPicture();
        }
    }

    fclPersonaStockDrawPrompts();
    if (fclPersonaStockListUpdateFlagB[2]) {
        s16 x = fclPersonaStockMove.x >> 16;
        s16 y = fclPersonaStockMove.y >> 16;

        menuDrawRect(0x13, x, y, 480, 112, 0x60FF8346, 0x00FF8346, 0x60FF8346, 0x00FF8346);
        menuDrawRect(0x13, x, y, 480, 112, 0x40FFFFFF, 0x00FFFFFF, 0x40FFFFFF, 0x00FFFFFF);
        menuDrawRect(0x13, x, y + 112, 480, 112, 0x00FF8346, 0x60FF8346, 0x00FF8346, 0x60FF8346);
        menuDrawRect(0x13, x, y + 112, 480, 112, 0x00FFFFFF, 0x40FFFFFF, 0x00FFFFFF, 0x40FFFFFF);
    }
}
#else
INCLUDE_ASM(fclPersonaStockDraw);
#endif

INCLUDE_ASM(fclCardPaintSetPanels);
INCLUDE_ASM(fclCardPaintMain);
INCLUDE_ASM(fclCardPaintStartInit);

void fclCardPaintStartUpdate(void)
{
    fclCardPaintNextState = 1;
}

INCLUDE_ASM(fclCardPaintExitInit);
INCLUDE_ASM(fclCardPaintExitUpdate);

void fclCardPaintStateInitNopId4(void)
{
}

INCLUDE_ASM(fclCardPaintCountInit);
INCLUDE_ASM(fclCardPaintCountUpdate);
INCLUDE_ASM(fclCardPaintDecideInit);
INCLUDE_ASM(fclCardPaintDecideUpdate);

#ifdef NON_MATCHING
/* float literal pools in non-data unit; register allocation and scheduling (860 words differ; 889 vs 887 words) */
void fclCardPaintDraw(void)
{
    fclCardPaintTitleMove_t *work = &fclCardPaintTitleMove;
    s32 countPicture;
    s32 cardCountPicture;
    s32 glowPicture;
    s32 cardIndex;
    s32 cardItem;
    s32 pending;
    s32 owned;
    s32 slot;
    s16 x;
    s16 y;
    s32 amountY;
    s32 opacity;
    u32 white;
    u32 countColor;
    u32 altCountColor;
    u32 outline;
    u32 panelAlpha;
    u32 green;
    u32 textureColor;
    s32 titlePicture;
    s32 titleTextPicture;
    s32 listPicture;
    s16 contentsY;
    s16 listRight;
    s16 nameX;
    s16 nameY;
    s16 rowBaseY;
    s32 rowY;
    s32 i;
    f32 titleY;
    f32 listX;

    if (fclCardPaintPanelFlags & 4) {
        u32 color;
        if (shopDrawOneTimeListValueB[0] < 0) {
            shopDrawOneTimeListCountB.count -= 15;
            if (shopDrawOneTimeListCountB.count < 0) {
                shopDrawOneTimeListValueB[0] = 0;
                shopDrawOneTimeListCountB.count = 0;
            }
        } else if (shopDrawOneTimeListValueB[0] > 0) {
            shopDrawOneTimeListCountB.count += 15;
            if (shopDrawOneTimeListCountB.count > 128) {
                shopDrawOneTimeListCountB.count = 128;
                color = (u32)(u8)shopDrawOneTimeListCountB.count << 24;
                shopDrawOneTimeListValueB[0] = 0;
                menuDrawRect(0x1c, 0, 0, 480, 272, color, color, color, color);
                goto drawPanels;
            }
        }
        color = (u32)(u8)shopDrawOneTimeListCountB.count << 24;
        menuDrawRect(0x1c, 0, 0, 480, 272, color, color, color, color);
    }

drawPanels:
    countPicture = shopGetPictureSlot(8);
    cardCountPicture = shopGetPictureSlot(8);
    glowPicture = shopGetPictureSlot(2);
    shopGetPictureSlot(0);
    cardIndex = work->top + work->cursor;
    cardItem = cardIndex | 0x2000;
    pending = shopGetPendingItemCount(cardIndex + 0x2000);
    owned = sysGetItemCount(cardItem);
    opacity = work->count.alpha >> 16;
    x = work->count.x >> 16;
    y = work->count.y >> 16;
    white = fclCardPaintAlpha(opacity, 255) | 0xffffff;
    slot = shopGetPictureSlot(0xe);
    amountY = y + 0x4d;
    j_drawCmdCreateQuad(slot, 0x30, white, (f32)(x + 0x16), (f32)(y + 0xc), 80.0f, 120.0f,
                        0.0f, 0.0f, 40.0f, 60.0f, 1.0f, 1.0f, 5.76f);
    slot = shopGetPictureSlot(0);
    j_drawCmdCreateQuad(slot, 0x31, fclCardPaintAlpha(opacity, 127) | 0xffffff,
                        (f32)(x + 0x17), (f32)(y + 0x11), 80.0f, 120.0f,
                        0.0f, 0.0f, 40.0f, 60.0f, 1.0f, 1.0f, 5.76f);
    drawCmdCreateSprite(countPicture, 0x33, white, 0.0f, 0.0f, 48.0f, 16.0f, (f32)(x + 0xf2), (f32)(y + 0x4b));
    menuDrawItemKindIconNameRight(0x2017, 0x2a, x + 0x148, y + 0x37,
                                 fclCardPaintAlpha(work->count.alpha >> 16, 255) | 0x878787);
    altCountColor = fclCardPaintAlpha(work->count.alpha >> 16, 255) | 0x2900fe;
    countColor = sysGetItemCount(0x2017) == fclCardPaintItemCount ? white : altCountColor;
    drawCmdCreateSprite(0x2d, 0x2a, countColor, 120.0f, 0.0f, 8.0f, 12.0f, (f32)(x + 0x128), (f32)amountY);
    menuDrawAmount(fclCardPaintItemCount, 0x2a, x + 0x14c, amountY, countColor);
    fclCardPaintDrawRules(x, y, fclCardPaintAlpha(work->count.alpha >> 16, 127) | 0x878787);

    x = work->panel2.x >> 16;
    y = work->panel2.y >> 16;
    drawCmdCreateSprite(cardCountPicture, 0x33, fclCardPaintAlpha(work->panel2.alpha >> 16, 255) | 0xffffff,
                        48.0f, 0.0f, 48.0f, 16.0f, (f32)(x + 0xc1), (f32)(y + 0x4b));
    amountY = y + 0x4d;
    menuDrawItemKindIconNameRight(cardItem, 0x2a, x + 0x116, y + 0x37,
                                 fclCardPaintAlpha(work->panel2.alpha >> 16, 255) | 0x878787);
    countColor = fclCardPaintAlpha(work->panel2.alpha >> 16, 255) | 0x27e072;
    drawCmdCreateSprite(0x2d, 0x2a, countColor, 120.0f, 0.0f, 8.0f, 12.0f, (f32)(x + 0xf6), (f32)amountY);
    menuDrawAmount(pending + owned, 0x2a, x + 0x11a, amountY, countColor);
    fclCardPaintDrawRules(x, y, fclCardPaintAlpha(work->panel2.alpha >> 16, 127) | 0x878787);

    if (fclCardPaintStartInitFlagB != 0 && work->paintState == 9) {
        opacity = work->panel.alpha >> 16;
        x = work->panel.x >> 16;
        y = work->panel.y >> 16;
        j_drawCmdCreateQuad(work->cardPicture, 0x30, fclCardPaintAlpha(opacity, 255) | 0xffffff,
                            (f32)(x + 0x17), (f32)(y + 0xd), 80.0f, 120.0f,
                            0.0f, 0.0f, 40.0f, 60.0f, 1.0f, 1.0f, 5.76f);
        slot = shopGetPictureSlot(0);
        j_drawCmdCreateQuad(slot, 0x31, fclCardPaintAlpha(opacity, 127) | 0xffffff,
                            (f32)(x + 0x18), (f32)(y + 0x12), 80.0f, 120.0f,
                            0.0f, 0.0f, 40.0f, 60.0f, 1.0f, 1.0f, 5.76f);
        if (fclCardPaintMoveDone == 1) {
            menuDrawSpriteGlow(glowPicture, 0x33, 0, 0x10, 0x20, 0x18, 0x14c, 0x8a);
        }
    }

    opacity = work->title.alpha >> 16;
    outline = fclCardPaintAlpha(opacity, 229) | 0x1e1ab9;
    white = fclCardPaintAlpha(opacity, 255) | 0xffffff;
    x = fclCardPaintDrawValueB[0];
    y = work->title.y >> 16;
    textureColor = fclCardPaintAlpha(opacity, 35) | 0xffffff;
    panelAlpha = fclCardPaintAlpha(opacity, 204);
    green = fclCardPaintAlpha(opacity, 255) | 0x27e072;
    titlePicture = shopGetPictureSlot(6);
    titleTextPicture = shopGetPictureSlot(6);
    listPicture = shopGetPictureSlot(9);
    menuDrawFilledFrame(0x3b, x, y, 0x7f, 0x11, outline, panelAlpha | 0x3c38d7);
    contentsY = y + 0x13;
    menuDrawFrame(0x3a, x, contentsY, 0x7f, 0xdf, outline);
    listRight = x + 0x7c;
    menuDrawLine(0x3a, listRight, y + 0x14, listRight, y + 0xf2, outline, outline);
    menuDrawRect(0x3b, x, contentsY, 0x7f, 0xdf, panelAlpha, panelAlpha, panelAlpha, panelAlpha);
    shopSetCountArrowsDraw(0x3a, x + 0x7d, y + 0x14, 2, 0xde, work->top - 1, work->cursor,
                           work->listCount - 1, 13, (work->title.alpha >> 16) * 255 / 100);
    titleY = (f32)(y + 1);
    drawCmdCreateSprite(titlePicture, 0x3a, white, 0.0f, 0.0f, 48.0f, 16.0f, (f32)(x + 0x11), titleY);
    drawCmdCreateSprite(titleTextPicture, 0x3a, white, 64.0f, 48.0f, 48.0f, 16.0f, (f32)(x + 0x49), titleY);
    listX = (f32)(x + 0x4c);
    drawCmdCreateSprite(listPicture, 0x3a, textureColor, 0.0f, 0.0f, 44.0f, 167.0f, listX, (f32)(y + 0x16));
    drawCmdCreateSprite(listPicture, 0x3a, textureColor, 0.0f, 0.0f, 44.0f, 48.0f, listX, (f32)(y + 0xc0));
    nameX = x + 0x27;
    nameY = y + 0x15;
    rowBaseY = y;
    rowY = y + 0x17;
    for (i = 0; i < 13; i++) {
        u32 color = white;
        s32 amount;

        if (i == work->cursor) {
            shopDrawListArrows(0x31, x + 0x4a, rowY, 1);
            menuDrawPanelBg(0x39, x + 3, rowBaseY + 0x15, 0x77, 0x10, work->cursorColor, 2);
            color = green;
        }
        rowBaseY += 0x11;
        fontDrawStrCenter(datGetName(0x13, i + work->top), nameX, nameY, 14, 14, 0x31, color, -1, 5);
        nameY += 0x11;
        amount = shopGetPendingItemCount(i + work->top + 0x2000);
        if (amount >= 1) {
            color = green;
        }
        drawCmdCreateSprite(0x2d, 0x31, color, 120.0f, 0.0f, 8.0f, 12.0f, (f32)(x + 0x52), (f32)rowY);
        menuDrawAmount(amount, 0x31, x + 0x76, rowY, color);
        rowY += 0x11;
    }
    menuUpdateCursorBlink(&fclCardPaintCursorBlink);
    if ((u32)fclCardPaintNextState < 3) {
        drawButtonPrompt(0x14, 0x17f, 6, 0);
        drawButtonPrompt(0x14, 0x1af, 6, 1);
    }
}
#else
INCLUDE_ASM(fclCardPaintDraw);
#endif

INCLUDE_ASM(fclCardPaintInit);
INCLUDE_ASM(fclVelvetAnimeInit);
INCLUDE_ASM(fclVelvetAnimeMain);

void fclVelvetAnimeStateInitNopId0(void)
{
}

INCLUDE_ASM(fclVelvetAnimeStartUpdate);

void fclVelvetAnimeStateInitNopId2(void)
{
}

INCLUDE_ASM(fclVelvetAnimeEndUpdate);
INCLUDE_ASM(fclVelvetAnimeExitInit);
INCLUDE_ASM(fclVelvetAnimePlayInit);
INCLUDE_ASM(fclVelvetAnimePlayUpdate);
INCLUDE_ASM(stsSetupPersona);
INCLUDE_ASM(fclPersonaMutateSetPanels);

#ifdef NON_MATCHING
/* jump and initializer tables need a data unit; scheduling and register allocation (976 words differ) */
void fclPersonaMutateDraw(void)
{
    s32 promptX, promptId;

    if (fclMutatePanelFlags & 0x80) {
        u32 color;
        if (shopDrawOneTimeListValueB[0] < 0) {
            shopDrawOneTimeListCountB.count -= 15;
            if (shopDrawOneTimeListCountB.count < 0) {
                shopDrawOneTimeListValueB[0] = 0;
                shopDrawOneTimeListCountB.count = 0;
            }
        } else if (shopDrawOneTimeListValueB[0] > 0) {
            shopDrawOneTimeListCountB.count += 15;
            if (shopDrawOneTimeListCountB.count > 128) {
                shopDrawOneTimeListCountB.count = 128;
                color = (u32)(u8)shopDrawOneTimeListCountB.count << 24;
                shopDrawOneTimeListValueB[0] = 0;
                menuDrawRect(0x1C, 0, 0, 480, 272, color, color, color, color);
                goto drawList;
            }
        }
        color = (u32)(u8)shopDrawOneTimeListCountB.count << 24;
        menuDrawRect(0x1C, 0, 0, 480, 272, color, color, color, color);
    }

drawList:
    switch (fclPersonaMutateNextState) {
    case 1:
    case 4:
        if (fclPersonaMutateInitFlagD != 1) {
            s32 titleA = shopGetPictureSlot(6);
            s32 titleB = shopGetPictureSlot(6);
            s32 titleC = shopGetPictureSlot(6);
            s32 titleD = shopGetPictureSlot(6);
            s32 arrow = shopGetPictureSlot(1);
            s32 backdropA = shopGetPictureSlot(13);
            s32 backdropB = shopGetPictureSlot(13);
            s32 backdropC = shopGetPictureSlot(13);
            /* Portrait indices for character IDs 54 through 59. */
            s32 portraits[6] = { 22, 25, 23, 24, 27, 26 };
            s16 x, y, lineLeft, lineRight;
            s16 rectX, dividerX;
            u16 rectY, textY;
            s32 row = 0;
            s32 rowY;
            f32 backdropY, headingY, portraitX;
            f32 backdropHeight = 173.0f;
            f32 columnX = 120.0f;
            f32 headingU = 96.0f;
            f32 headingHeight = 16.0f;
            f32 headingNameWidth = 24.0f;
            f32 headingArrowWidth = 32.0f;
            f32 headingResultWidth = 48.0f;

            if (menuGetBattlePartyStatusSetValueGet() != 0) {
                portraits[1] = 28;
            }
            x = fclPersonaMutateDrawValueB[0];
            y = fclPersonaMutateTitleMove.move.y >> 16;
            menuDrawFilledFrame(0x3B, x, y, 471, 17, 0xE61E1AB9, 0xE63C38D7);

            backdropY = (f32)(y + 19);
            drawCmdCreateSprite(backdropA, 0x3A, 0xE6FFFFFF, 0.0f, 0.0f, 175.0f, backdropHeight, (f32)x, backdropY);
            portraitX = (f32)(x + 175);
            drawCmdCreateSprite(backdropB, 0x3A, 0xE6FFFFFF, 217.0f, 0.0f, columnX, backdropHeight, portraitX, backdropY);
            drawCmdCreateSprite(backdropC, 0x3A, 0xE6FFFFFF, 295.0f, 0.0f, 177.0f, backdropHeight, (f32)(x + 295), backdropY);

            headingY = (f32)(y + 1);
            drawCmdCreateSprite(titleA, 0x39, -1, headingU, 0.0f, headingNameWidth, headingHeight, (f32)(x + 2), headingY);
            drawCmdCreateSprite(titleB, 0x39, -1, columnX, 0.0f, headingArrowWidth, headingHeight, (f32)(x + 83), headingY);
            drawCmdCreateSprite(titleC, 0x39, -1, 104.0f, headingHeight, headingResultWidth, headingHeight, (f32)(x + 190), headingY);
            drawCmdCreateSprite(titleA, 0x39, -1, headingU, 0.0f, headingNameWidth, headingHeight, (f32)(x + 297), headingY);
            drawCmdCreateSprite(titleD, 0x39, -1, 184.0f, headingArrowWidth, headingResultWidth, headingHeight, (f32)(x + 370), headingY);

            shopSetCountArrowsDraw(0x3A, x + 469, y + 20, 2, 171,
                                   fclPersonaMutateTitleMove.top, fclPersonaMutateTitleMove.cursor,
                                   fclPersonaMutateTitleMove.count - 1, 10, 255);

            lineLeft = x + 1;
            lineRight = x + 468;
            rectX = x + 175;
            dividerX = x + 234;
            rowY = (s16)(y + 21);
            rectY = y + 21;
            textY = y + 21;
            do {
                s32 index = row + fclPersonaMutateTitleMove.top;
                const fclPersonaMutatePanelsRec_t *panel = &fclPersonaMutatePanels[index];
                const u32 emptyColor = 0xE6020220;
                const u32 portraitColor = 0xFF03012E;
                s32 arrowY = rowY - 1;
                s16 persona;
                u16 owner;
                s32 panelKind, color, showMutation;
                s32 amountY;
                s8 result;

                if (panel->kind == 3) {
                    menuDrawLine(0x3A, lineLeft, rectY - 1, lineRight, rectY - 1, 0xE61E1AB9, 0xE61E1AB9);
                    menuDrawLine(0x3A, lineLeft, rectY + 16, lineRight, rectY + 16, 0xE61E1AB9, 0xE61E1AB9);
                    menuDrawRect(0x3B, rectX, rectY, 78, 16, 0xE6000000, 0xE6000000, 0xE6000000, 0xE6000000);
                    fontDrawStrCenter(sysCenterTable, dividerX, rectY, 14, 14, 0x37, 0xFF1E1AB9, -1, 36);
                    goto nextRow;
                }
                persona = panel->pictureId;
                if (persona == 0 || index >= fclPersonaMutateTitleMove.count) {
                    menuDrawRect(0x3B, rectX, rectY, 78, 16, emptyColor, emptyColor, emptyColor, emptyColor);
                    goto nextRow;
                }

                owner = panel->owner;
                if (owner == 109 || owner == 53) {
                    showMutation = 1;
                    panelKind = 2;
                    color = -1;
                } else {
                    drawCmdCreateSprite(portraits[owner - 54] + 0x3A, 0x36, -1,
                                        0.0f, 0.0f, 78.0f, 16.0f, portraitX, (f32)rowY);
                    showMutation = 0;
                    panelKind = 1;
                    color = 0xFF4B4B4B;
                }
                if (row == fclPersonaMutateTitleMove.cursor) {
                    if (color == -1) {
                        color = 0xFF27E072;
                    }
                    menuDrawPanelBg(0x39, x + 3, rowY, 463, 16,
                                    fclPersonaMutateTitleMove.cursorBlink, panelKind);
                }
                if (showMutation) {
                    menuDrawRect(0x3B, rectX, rectY, 78, 16, emptyColor, emptyColor, emptyColor, emptyColor);
                } else if (row == fclPersonaMutateTitleMove.cursor) {
                    menuDrawRect(0x37, rectX, rectY, 78, 16, portraitColor, portraitColor, portraitColor, portraitColor);
                } else {
                    menuDrawRect(0x3B, rectX, rectY, 78, 16, portraitColor, portraitColor, portraitColor, portraitColor);
                }

                amountY = rowY + 2;
                menuDrawAmount((u8)datCharTable[persona & 0xFFF].level, 0x31, x + 25, amountY, color);
                fontDrawMesStr(datGetName(2, persona), x + 30, textY, 14, 14, 0x31, color, -1, 10);
                menuDrawSpriteGlow(arrow, 0x31, 0, 0, 15, 17, x + 268, arrowY);
                result = fclPersonaMutatePanels[row + fclPersonaMutateTitleMove.top].flags;
                if (result == 0) {
                    goto nextRow;
                }
                menuDrawAmount((u8)datCharTable[(u8)result].level, 0x31, x + 320, amountY, color);
                fontDrawMesStr(datGetName(2, (u8)result), x + 324, textY, 14, 14, 0x31, color, -1, 10);
                rectY += 17;
                row++;
                textY += 17;
                rowY += 17;
                continue;

            nextRow:
                rectY += 17;
                row++;
                textY += 17;
                rowY += 17;
            } while (row != 10);
            if (++fclPersonaMutateTitleMove.blinkTimer >= 41) {
                fclPersonaMutateTitleMove.blinkTimer = 0;
                menuUpdateCursorBlink(&fclPersonaMutateCursorBlink);
            } else {
                menuUpdateCursorBlink(&fclPersonaMutateCursorBlink);
            }
        }
        break;
    }

    if (fclPersonaMutateNextState == 1) {
        menuDrawFacilityPartyStatus();
    } else if (fclPersonaMutateNextState == 4 && fclPersonaMutateInitFlagD == 0) {
        menuDrawFacilityPartyStatus();
    }
    if ((u32)(fclPersonaMutateNextState - 2) < 2 ||
        (fclPersonaMutateNextState == 4 && fclPersonaMutateInitFlagD != 0)) {
        s16 x, y;
        stsDrawStatusCard(0x34, fclSummonStatusMove.x >> 16, fclSummonStatusMove.y >> 16, 0, 1);
        stsDrawStatusParams(0, 0x38, fclSummonParamMove.x >> 16, fclSummonParamMove.y >> 16);
        stsDrawStatusPersonality(0x38, fclSummonHelpMove.x >> 16, fclSummonHelpMove.y >> 16, 0, 1);
        menuDrawCardFrameArg100(0x3B, fclSummonStatusMove.x >> 16, fclSummonStatusMove.y >> 16, 1);
        menuDrawParamFrameArg100(0x3B, fclSummonParamMove.x >> 16, fclSummonParamMove.y >> 16, 1);
        menuDrawPersonalityFrameArg100(0x3B, fclSummonHelpMove.x >> 16, fclSummonHelpMove.y >> 16, 1);
        y = fclSummonSkillMove.y >> 16;
        x = fclSummonSkillMove.x >> 16;
        menuDrawSkillListFrameArg100(0x23, x, y, 1);
        stsDrawSkillListColor(0x21, x, y, 0, 0);
        if (fclPersonaMutateStatusUpdateFlagB != 0) {
            stsDrawSkillHelp(0x21, 54, 119, -1, 0);
            shopDrawPicture();
        } else {
            shopDrawPicture();
        }
    }

    switch (fclPersonaMutateNextState) {
    case 1:
    case 4:
        if (fclPersonaMutateInitFlagD != 1) {
            const fclPersonaMutatePanelsRec_t *panel = &fclPersonaMutatePanels[
                fclPersonaMutateTitleMove.top + fclPersonaMutateTitleMove.cursor];
            /* Compatibility labels in the game's two-byte font encoding. */
            char compatibility[5][6] __attribute__((aligned(4))) = {
                "\x09\x85\x09\x42\xFF\xFF",
                "\x11\x07\x01\x22\xFF\xFF",
                "\x0F\x41\x0D\x4A\xFF\xFF",
                "\x05\xAB\x01\x22\xFF\xFF",
                "\x09\x85\x05\xAB\xFF\xFF",
            };
            u32 colors[5] = { 0xFFAC47FF, 0xFF00FFFF, 0xFF27E072, 0xFFE0BD00, 0xFF757575 };
            const datChar_t *persona = &datCharTable[panel->flags];
            const u8 *slot = perPartyList.slot;
            s32 i;
            for (i = 0; i < perPartyList.count; i++, slot++) {
                u32 x, y;
                s32 character, rating;
                menuGetPartyStatusPos(i, &x, &y);
                character = sysGameWork.member[*slot].id - 1;
                rating = (persona->compat[character >> 1] >> ((character & 1) * 4)) & 15;
                drawCmdCreateSprite(0x6D, 0x22, -1, (f32)((4 - rating) * 11), 0.0f,
                                    11.0f, 11.0f, (f32)((s32)x + 19), (f32)((s32)y + 25));
                fontDrawMesStr(compatibility[rating], x + 34, y + 22, 14, 14, 0x22, colors[rating], -1, 2);
            }
        }
        break;
    }

    switch (fclPersonaMutateNextState) {
    case 0:
    case 4:
        promptX = 431;
        promptId = 1;
        goto drawTwoPrompts;
    case 1:
        drawButtonPrompt(0x14, 383, 6, 0);
        drawButtonPrompt(0x14, 335, 6, 13);
        drawButtonPrompt(0x14, 431, 6, 1);
        break;
    case 2:
    case 3:
        drawButtonPrompt(0x14, 431, 6, 1);
        if (fclPersonaMutateStatusUpdateFlagB == 0) {
            promptX = 335;
            promptId = 12;
    drawTwoPrompts:
            drawButtonPrompt(0x14, promptX, 6, promptId);
            drawButtonPrompt(0x14, 383, 6, 0);
        }
        break;
    }

    if (fclPersonaMutateClearWorkFlagR == 0 || (u32)(fclPersonaMutateNextState - 2) >= 2) {
        menuGaugeAnimStep();
        return;
    }
    {
        s32 leftX = 356;
        if (fclPersonaMutateDrawFlagC != 0) {
            fclPersonaMutateDrawFlagC = 0;
            leftX = 354;
            if (fclPersonaMutateDrawFlagD != 0) {
                goto drawShiftedRight;
            }
        } else if (fclPersonaMutateDrawFlagD != 0) {
    drawShiftedRight:
            fclPersonaMutateDrawFlagD = 0;
            menuDrawSpriteGlow(0x68, 0x3B, 0, 0, 16, 16, leftX, 24);
            menuDrawSpriteGlow(0x68, 0x3B, 16, 0, 32, 16, 456, 24);
            goto stepGauge;
        }
        menuDrawSpriteGlow(0x68, 0x3B, 0, 0, 16, 16, leftX, 24);
        menuDrawSpriteGlow(0x68, 0x3B, 16, 0, 32, 16, 454, 24);
    stepGauge:
        menuGaugeAnimStep();
    }
}
#else
INCLUDE_ASM(fclPersonaMutateDraw);
#endif

INCLUDE_ASM(fclPersonaMutateClearWork);
INCLUDE_ASM(fclPersonaMutateInit);
INCLUDE_ASM(fclPersonaMutateMain);
INCLUDE_ASM(fclPersonaMutateStartInit);

void fclPersonaMutateStartUpdate(void)
{
    fclPersonaMutateNextState = 1;
}

INCLUDE_ASM(fclPersonaMutateExitInit);

s32 fclPersonaMutateExitUpdate(void)
{
  fclPersonaMutateNextState = 6;
  fclPersonaMutateClearWork();
  return (s32)sysCallbackRemove((void (*)())fclPersonaMutateDraw);
}

void fclPersonaMutateStateInitNopId6(void)
{
}

INCLUDE_ASM(fclPersonaMutateListInit);
INCLUDE_ASM(fclPersonaMutateListUpdate);
INCLUDE_ASM(fclPersonaMutateStatusInit);
INCLUDE_ASM(fclPersonaMutateStatusUpdate);

void fclPersonaMutateStateInitNopId3(void)
{
}

void fclPersonaMutateStateUpdateNopId3(void)
{
}

INCLUDE_ASM(fclPersonaMutateDecideInit);
INCLUDE_ASM(fclPersonaMutateDecideUpdate);
