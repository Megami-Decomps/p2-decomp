#include "common.h"
#include "battle/btlAttack.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/btlSprite.h"
#include "casino/bjBlackjack.h"
#include "contact/emtEmotion.h"
#include "debug/dbgHit.h"
#include "debug/dbgModelMenu.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcField01.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSkill154.h"
#include "effect/efcStagnantAir.h"
#include "field/fldAutoMap.h"
#include "field/fldQuest.h"
#include "gte/gteMatrix.h"
#include "lib/libc/libc.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysMain.h"

INCLUDE_ASM(btlActRunTurnSetC);

s32 btlAddSpriteEffectPreRet0(void)
{
    return 0;
}

INCLUDE_ASM(btlDrawPopupDigits);
INCLUDE_ASM(btlDamageDigitsDrawProc);
INCLUDE_ASM(btlDamageDigitsDraw);
INCLUDE_ASM(btlDamageDigitsDrawProcB);
INCLUDE_ASM(btlDamageDigitsDrawDraw);
INCLUDE_ASM(btlSeqCmdAddPersonaRankExpProc);
INCLUDE_ASM(btlAddSpriteEffectDraw);
INCLUDE_ASM(btlAddSpriteEffect);
INCLUDE_ASM(btlAddSpriteEffectSet);

s32 btlFusionCreateUnitsTaskRun(s16 a1)
{
    btlFusionCreateUnitsTaskRunValue = a1;
    return btlForEachEffect(0, btlAddSpriteEffectSet);
}

INCLUDE_ASM(btlAddSpriteEffectSetB);

s32 btlAddSpriteEffectRun(s16 a1)
{
    btlAddSpriteEffectRunValue = a1;
    return btlForEachEffect(0, btlAddSpriteEffectSetB);
}

INCLUDE_ASM(btlAddSpriteEffectDrawB);
INCLUDE_ASM(btlRayEffectDrawProc);
INCLUDE_ASM(btlRayEffectDrawDraw);
INCLUDE_ASM(btlRayEffectDrawProcB);
INCLUDE_ASM(btlRayEffectDraw);

#ifdef NON_MATCHING
static inline btlEffectWork_t *btlRayEffectSlot(s32 slot)
{
    return &btlEffectWork->recs[slot];
}

/* Redundant sign extension when saving the length argument (1 aligned word differs) */
void btlAddRayEffect(const SVECTOR *origin, const CVECTOR *color, s16 length, s32 lengthStep)
{
    SVECTOR point = lit_InitAddRayEffect_08c0052c;
    SVECTOR rotation;
    union {
        MATRIX matrix;
        struct {
            s32 basis[5];
            s32 translation[3];
        };
    } transform;
    s32 callback = btlAddEffectFunc(btlRayEffectDraw);
    s32 slot;
    s32 rayLength;
    btlEffectWork_t *effect;

    if (callback == -1) {
        return;
    }
    rayLength = length;
    slot = btlAllocEffect();
    if (slot == -1) {
        return;
    }
    effect = btlRayEffectSlot(slot);
    effect->funcIndex = callback;
    effect->rayScale = 4096;
    effect->rayStep = -341;
    memcpy(effect->rayOriginWords, origin, sizeof(*origin));
    memcpy(&effect->rayColorWord, color, sizeof(*color));
    rotation.vx = rand() & 4095;
    rotation.vy = rand() & 4095;
    rotation.vz = rand() & 4095;
    PushMatrix();

    transform.basis[0] = 4096;
    transform.basis[1] = 0;
    transform.basis[2] = 4096;
    transform.basis[3] = 0;
    transform.basis[4] = 4096;
    transform.translation[0] = 0;
    transform.translation[1] = 0;
    transform.translation[2] = 0;
    gteLoadRotMatrix(&rotation, &transform.matrix);
    point.vz = rayLength;
    effect = btlRayEffectSlot(slot);
    ApplyMatrixSV(&transform.matrix, &point, &effect->rayDirection[0]);

    transform.basis[0] = 4096;
    transform.basis[1] = 0;
    transform.basis[2] = 4096;
    transform.basis[3] = 0;
    transform.basis[4] = 4096;
    transform.translation[0] = 0;
    transform.translation[1] = 0;
    transform.translation[2] = 0;
    gteLoadRotMatrix(&rotation, &transform.matrix);
    point.vz = rayLength + lengthStep;
    effect = btlRayEffectSlot(slot);
    ApplyMatrixSV(&transform.matrix, &point, &effect->rayDirection[1]);
    PopMatrix();
}
#else
INCLUDE_ASM(btlAddRayEffect);
#endif

#ifdef NON_MATCHING
/* Vertex packing register allocation and scheduling (29 words differ, 27 register-only) */
s32 btlAddRayEffectDraw(btlFusionAddLineEffectWork_t *effect)
{
    struct {
        u32 depth;
        SVECTOR end;
        btlEffectDrawRgb_t colors[2];
    } draw;
    btlFusionLinePrim_t *prim = btlEffectWork->fusionLinePrims;
    s16 y;
    GuVertexCV16 *verts;
    u32 color0, color1;
    s32 layer;
    u16 coord, endY;
    u32 g0, b0, g1, b1;

    memcpy(draw.colors, lit_InitFuncIs089553c0_08c00534, sizeof(draw.colors));
    btlScaleEffectColor(effect, &draw.colors[0].r, &prim->vertex[0].rgb.word);
    btlScaleEffectColor(effect, &draw.colors[1].r, &prim->vertex[1].rgb.word);
    prim->vertex[0].rgb.code |= 2;
    effect->center.vy -= effect->state >> 1;
    gte_ldv0(&effect->center);
    gte_rtps();
    gte_stsxy(prim->vertex[0].xy.axis);
    prim->vertex[1].xy.axis[0] = prim->vertex[0].xy.axis[0];
    draw.end.vx = effect->center.vx;
    y = effect->center.vy;
    if (y >= y - ((rsin(effect->state * 102) * 52) >> 12)) {
        y = effect->center.vy - ((rsin(effect->state * 102) * 52) >> 12);
    } else {
        y = effect->center.vy;
    }
    draw.end.vy = y;
    draw.end.vz = effect->center.vz;
    gte_ldv0(&draw.end);
    gte_rtps();
    gte_stsxy(prim->vertex[1].xy.axis);
    gte_stsz(&draw.depth);

    coord = prim->vertex[0].xy.axis[0];
    verts = btlAddRayEffectDrawValue;
    color1 = prim->vertex[1].rgb.r;
    g1 = prim->vertex[1].rgb.g;
    b1 = prim->vertex[1].rgb.b;
    color0 = prim->vertex[0].rgb.r;
    g0 = prim->vertex[0].rgb.g;
    b0 = prim->vertex[0].rgb.b;
    verts[0].x = coord;
    color1 |= g1 << 8;
    coord = prim->vertex[0].xy.axis[1];
    verts[0].z = 0;
    verts[0].y = coord;
    color0 |= g0 << 8;
    color1 |= b1 << 16;
    color0 |= b0 << 16;
    coord = prim->vertex[1].xy.axis[0];
    verts[1].x = coord;
    layer = (s32)draw.depth / 4 + 0xE0;
    endY = prim->vertex[1].xy.axis[1];
    verts[0].color = color0 | 0xFF000000;
    verts[1].color = color1 | 0xFF000000;
    verts[1].y = endY;
    verts[1].z = 0;
    drawCmdSetSemiTrans(1, drawCmdCreateLineG2(layer, verts));
    return effect->state < 20;
}
#else
INCLUDE_ASM(btlAddRayEffectDraw);
#endif

INCLUDE_ASM(btlAddRayEffectDrawB);

#ifdef NON_MATCHING
/* register allocation, duplicated state-setup scheduling and overwritten legacy primitive stores (553 positional words differ, 560 vs 572 words) */
s32 btlFusionAddLineEffectDraw(btlFusionAddLineEffectWork_t *effect)
{
    struct {
        u32 depth;
        s32 area;
        u8 shadedColor[4];
        union {
            u8 channels[4];
            u32 word;
        } outerColor;
        u32 innerShade;
        u32 outerShade;
        SVECTOR edge;
        u32 tpage[2];
        VECTOR scale;
        union {
            MATRIX matrix;
            struct {
                u32 basis[5];
                s32 translation[3];
            };
        } rotation;
        btlEffectDrawXY_t screen[2][12];
        SVECTOR vertices[24];
    } draw;
    btlFusionLinePrim_t *prim = btlEffectWork->fusionLinePrims;
    frmUnit_t *unit;
    frmSprObj_t *sprite;
    s32 intensity;
    s32 state, radial, angle, ring, i, innerOffset;
    btlAddRayEffectWork_t *origin;
    SVECTOR *vertex, *translated, *ringVertices;
    btlEffectDrawXY_t *screen;
    s32 inner, next, layer;
    drawCmd_t *cmd;

    draw.edge = btlFusionAddLineEffectDrawValue[0];
    draw.outerColor.word = lit_InitFuncIs08955df8_08c00548;
    PushMatrix();
    if ((s16)effect->value == 0) {
        switch ((s16)effect->count) {
        case 0:
            state = effect->state;
            intensity = state * 1024;
            if (intensity > 4096) {
                intensity = 4096;
            }
            if (state >= 8) {
                angle = state < 33 ? state * 32 + 1024 : 2048;
                draw.scale.vy = ((rsin(angle) * 0x1700) >> 12) + 0x900;
            } else {
                angle = state * 256;
                draw.scale.vy = rsin(angle < 1024 ? angle : 1024) * 2;
            }
            state = effect->state;
            radial = state * 1024;
            radial = radial < 4096 ? radial : 4096;
            draw.scale.vx = radial;
            draw.scale.vz = radial;
            if (state >= 40) {
                effect->state = 0;
                effect->count++;
            }
            break;
        case 2:
            state = effect->state;
            intensity = state < 5 ? 4096 - state * 1024 : 0;
            draw.scale.vy = 0x900;
            origin = effect->ptr;
            draw.scale.vx = 4096;
            draw.scale.vz = 4096;
            ring = 0;
            effect->speed = origin->speed;
            ringVertices = draw.vertices;
            effect->buf = origin->value;
            innerOffset = 0;
            effect->valueE = origin->valueC;
            goto generate;
        case 1:
        default:
            draw.scale.vy = 0x900;
            origin = effect->ptr;
            draw.scale.vx = 4096;
            ringVertices = draw.vertices;
            intensity = 4096;
            draw.scale.vz = 4096;
            innerOffset = 0;
            effect->buf = origin->value;
            effect->speed = origin->speed;
            effect->valueE = origin->valueC;
            ring = 0;
            goto generate;
        }
    } else if ((s16)effect->value == 1) {
        state = effect->state;
        intensity = rsin(state < 17 ? state * 128 : 2048) >> 1;
        state = effect->state;
        if (state >= 8) {
            angle = state < 33 ? state * 32 + 1024 : 2048;
            draw.scale.vy = ((rsin(angle) * 0x1A00) >> 12) + 0x600;
        } else {
            angle = state * 256;
            draw.scale.vy = rsin(angle < 1024 ? angle : 1024) * 2;
        }
        radial = effect->state * 1024;
        radial = radial < 4096 ? radial : 4096;
        draw.scale.vx = radial;
        ringVertices = draw.vertices;
        draw.scale.vz = radial;
        innerOffset = 0;
        origin = effect->ptr;
        effect->valueE = origin->valueC;
        effect->speed = origin->speed;
        effect->buf = origin->value;
        ring = 0;
        goto generate;
    } else {
        draw.scale.vx = 4096;
        draw.scale.vy = 0x900;
        draw.scale.vz = 4096;
        intensity = 4096;
    }
    origin = effect->ptr;
    innerOffset = 0;
    effect->valueE = origin->valueC;
    ringVertices = draw.vertices;
    effect->buf = origin->value;
    effect->speed = origin->speed;
    ring = 0;
generate:
    do {
        vertex = ringVertices;
        translated = &draw.vertices[innerOffset];
        angle = 0;
        do {
            s16 direction = angle & 0xFFF;

            draw.rotation.basis[0] = 4096;
            draw.rotation.basis[1] = 0;
            draw.edge.vy = (s16)effect->valueB * -ring;
            draw.rotation.basis[2] = 4096;
            draw.rotation.basis[3] = 0;
            draw.rotation.basis[4] = 4096;
            draw.rotation.translation[0] = 0;
            draw.rotation.translation[1] = 0;
            draw.rotation.translation[2] = 0;
            draw.rotation.matrix.m[0][0] = rcosRaw(direction);
            draw.rotation.matrix.m[0][2] = rsinRaw(direction);
            draw.rotation.matrix.m[2][0] = -rsinRaw(direction);
            draw.rotation.matrix.m[2][2] = rcosRaw(direction);
            ScaleMatrix(&draw.rotation.matrix, &draw.scale);
            ApplyMatrixSV(&draw.rotation.matrix, &draw.edge, vertex);
            translated->vy += effect->speed;
            translated->vx += effect->buf;
            translated->vz += effect->valueE;
            translated++;
            vertex++;
            angle += 0x155;
        } while (angle != 0xFFC);
        innerOffset += 12;
        ringVertices += 12;
    } while (++ring != 2);
    PopMatrix();
    for (ring = 0; ring != 2; ring++) {
        vertex = &draw.vertices[ring * 12];
        screen = draw.screen[ring];
        i = 0;
        do {
            gte_ldv0(vertex);
            gte_rtps();
            gte_stsxy(screen->axis);
            vertex++;
            screen++;
        } while (++i != 12);
    }
    gte_ldv0(&effect->center);
    gte_rtps();
    gte_stsz(&draw.depth);
    unit = effect->ptrB;
    if (unit != NULL) {
        sprite = unit->sprObj[0].sprObj;
        if (sprite != NULL && sprite != (frmSprObj_t *)-1) {
            draw.depth = sprite->unitStatusIconsFlags;
        }
    }
    draw.shadedColor[0] = (intensity * effect->colorR) >> 12;
    draw.shadedColor[2] = (intensity * effect->colorB) >> 12;
    draw.shadedColor[1] = (intensity * effect->colorG) >> 12;
    SetDrawTPage(draw.tpage, 0, 1, 0x20);
    btlScaleEffectColor(effect, draw.shadedColor, &draw.innerShade);
    btlScaleEffectColor(effect, draw.outerColor.channels, &draw.outerShade);

    i = 0;
    do {
        s32 xy0, xy1, xy2;
        s32 offset;

        prim->vertex[0].rgb.word = draw.innerShade;
        inner = i % 12;
        ++i;
        prim->vertex[1].rgb.word = draw.innerShade;
        prim->vertex[2].rgb.word = draw.outerShade;
        prim->vertex[0].rgb.code |= 2;
        next = i % 12;
        prim->vertex[3].rgb.word = draw.outerShade;
        xy0 = draw.screen[0][inner].word;
        prim->vertex[0].xy.word = xy0;
        xy1 = draw.screen[0][next].word;
        prim->vertex[1].xy.word = xy1;
        xy2 = draw.screen[1][inner].word;
        prim->vertex[2].xy.word = xy2;
        gte_ldsxy3(xy0, xy1, xy2);
        gte_nclip();
        prim->vertex[3].xy.word = draw.screen[1][next].word;
        gte_stopz(&draw.area);
        unit = effect->ptrB;
        offset = draw.area < 0 ? 6 : -4;
        if (unit != NULL) {
            sprite = unit->sprObj[0].sprObj;
            if (sprite != NULL && sprite != (frmSprObj_t *)-1) {
                layer = draw.depth + offset;
                if ((unit->cmdPair & 0xFFF) != 0x130) {
                    goto allocate;
                }
                offset = draw.area < 0 ? 12 : -4;
            }
        }
        layer = draw.depth + offset;
    allocate:
        cmd = drawCmdAlloc(layer);
        cmd->layer = layer;
        cmd->type = -128;
        drawCmdGetVertex(cmd, 0)->color = 0xFF000000U | prim->vertex[0].rgb.r |
            (prim->vertex[0].rgb.g << 8) | (prim->vertex[0].rgb.b << 16);
        drawCmdGetVertex(cmd, 1)->color = 0xFF000000U | prim->vertex[1].rgb.r |
            (prim->vertex[1].rgb.g << 8) | (prim->vertex[1].rgb.b << 16);
        drawCmdGetVertex(cmd, 2)->color = 0xFF000000U | prim->vertex[2].rgb.r |
            (prim->vertex[2].rgb.g << 8) | (prim->vertex[2].rgb.b << 16);
        drawCmdGetVertex(cmd, 3)->color = 0xFF000000U | prim->vertex[3].rgb.r |
            (prim->vertex[3].rgb.g << 8) | (prim->vertex[3].rgb.b << 16);
        drawCmdGetVertex(cmd, 0)->x = prim->vertex[0].xy.axis[0];
        drawCmdGetVertex(cmd, 0)->y = prim->vertex[0].xy.axis[1];
        drawCmdGetVertex(cmd, 1)->x = prim->vertex[1].xy.axis[0];
        drawCmdGetVertex(cmd, 1)->y = prim->vertex[1].xy.axis[1];
        drawCmdGetVertex(cmd, 2)->x = prim->vertex[2].xy.axis[0];
        drawCmdGetVertex(cmd, 2)->y = prim->vertex[2].xy.axis[1];
        drawCmdGetVertex(cmd, 3)->x = prim->vertex[3].xy.axis[0];
        drawCmdGetVertex(cmd, 3)->y = prim->vertex[3].xy.axis[1];
        drawCmdSetSemiTrans(1, cmd);
        prim->tpage[0] = draw.tpage[0];
        prim->tpage[1] = draw.tpage[1];
        prim++;
    } while (i != 12);
    switch ((s16)effect->value) {
    case 0:
        if ((u32)(s16)effect->count > 1) {
            return effect->state < 4;
        }
        break;
    case 1:
        return effect->state < 16;
    }
    return 1;
}
#else
INCLUDE_ASM(btlFusionAddLineEffectDraw);
#endif

INCLUDE_ASM(btlFusionAddLineEffectDrawB);
INCLUDE_ASM(btlFusionAddLineEffect);
INCLUDE_ASM(btlFusionUnitUpdateProc);
INCLUDE_ASM(btlFusionUnitUpdateProcB);
INCLUDE_ASM(btlFusionCreateUnitsTaskProc);
INCLUDE_ASM(btlFusionCreateUnitsTaskProcB);
INCLUDE_ASM(btlFusionAddLineEffectDrawC);
INCLUDE_ASM(btlFusionAddLineEffectProc);
INCLUDE_ASM(btlPlayUnitSeRandDraw);
INCLUDE_ASM(btlPlayUnitSeRandProcB);
INCLUDE_ASM(btlPlayUnitSeRandDrawB);
INCLUDE_ASM(btlPlayUnitSeRandProcC);
INCLUDE_ASM(btlPlayUnitSeRandDrawC);
INCLUDE_ASM(btlPlayUnitSeRandProcD);
INCLUDE_ASM(btlPlayUnitSeRandProcE);
INCLUDE_ASM(btlPlayUnitSeRand);
