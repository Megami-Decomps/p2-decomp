#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlProject.h"
#include "casino/bngBingo.h"
#include "dungeon/cmbMap.h"
#include "effect/efcSys.h"
#include "facility/fclPersona.h"
#include "field/fldAutoMap.h"
#include "field/fldQuest.h"
#include "gte/gteMatrix.h"
#include "lib/libc/libc.h"
#include "quest/qstTopMenu.h"
#include "shop/shopSell.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"
#include "title/ttlScreen.h"

typedef struct efcStripVertex_tag {
    CVECTOR rgb;
    efcStripXY_t xy;
} efcStripVertex_t;
typedef struct efcStripLine_tag {
    u32 tag;
    efcStripVertex_t vertex[2];
} efcStripLine_t;
typedef struct efcStripQuad_tag {
    u32 tag;
    efcStripVertex_t vertex[4];
} efcStripQuad_t;
typedef union efcStripTexQuad_tag {
    efcUpdateSlotsWork_t draw;
    struct {
        u32 tag;
        struct {
            CVECTOR rgb;
            efcStripXY_t xy;
            u8 u, v;
            u16 page;
        } vertex[4];
    };
} efcStripTexQuad_t;
static inline __attribute__((always_inline)) void btlProjectStripColor(efcUpdateSlotsWorkB_t *work)
{
    s16 scale = work->ptr->scale;
    s16 age;
    s16 fadeIn;
    s16 fadeOutStart;

    work->scaleG = scale;
    age = work->ptrB->valueC;
    fadeIn = work->ptr->valueB;
    if (age < fadeIn) {
        work->scaleG = (scale * rsin(age * 1024 / fadeIn)) >> 12;
    }
    fadeOutStart = work->ptr->valueB + work->ptr->buf;
    work->valueR = fadeOutStart;
    age = work->ptrB->valueC;
    if (fadeOutStart < age) {
        s16 fadeOutAge = age - fadeOutStart;
        work->valueR = fadeOutAge;
        scale = work->scaleG;
        work->scaleG = (scale * rsin(fadeOutAge * 1024 / work->ptr->valueC + 1024)) >> 12;
    }
}
static inline __attribute__((always_inline)) s32 btlStripCameraBlend(efcUpdateSlotsWorkB_t *work)
{
    if (work->ptr->flags & 0x400) {
        s32 camera = btlActCameraId;
        return camera == 0x10a || camera == 0x10c || camera == 0x111 || camera == 0x168;
    }
    return 0;
}
static inline __attribute__((always_inline)) u32 btlStripColorOpaque(const CVECTOR *rgb)
{
    s32 r = rgb->r * 2;
    s32 g = rgb->g * 2;
    s32 b = rgb->b * 2;

    r = r < 255 ? r : 255;
    g = g < 255 ? g : 255;
    b = b < 255 ? b : 255;
    return (u8)r | ((u8)g << 8) | ((u8)b << 16) | 0xff000000;
}
static inline __attribute__((always_inline)) u32 btlStripColorAdditive(const CVECTOR *rgb)
{
    s32 r = rgb->r;
    s32 g = rgb->g;
    s32 b = rgb->b;
    u32 color = r | (g << 8) | (b << 16);

    if (color != 0) {
        s32 max = r > g ? r : g;
        max = b > max ? b : max;
        color |= (u32)max << 24;
    }
    return color;
}
static inline __attribute__((always_inline)) void btlStripDrawQuad(efcUpdateSlotsWorkB_t *work, s32 shaded,
        efcStripQuad_t **quad, GuVertexCV16 vertices[4])
{
    drawCmd_t *cmd;

    efcWorkPool->alloc(quad, sizeof(**quad));
    (*quad)->vertex[0].rgb.r = 8;
    (*quad)->vertex[0].xy.bytes[0] = 0x38;
    btlGetScratchBufNopESet(*quad, (work->ptr->flags >> 10) & 1);
    (*quad)->vertex[0].xy.word = work->quadXY[0].word;
    (*quad)->vertex[0].rgb.r = work->valueX;
    (*quad)->vertex[0].rgb.g = work->valueY;
    (*quad)->vertex[0].rgb.b = work->valueZ;
    (*quad)->vertex[1].xy.word = work->quadXY[1].word;
    (*quad)->vertex[1].rgb.r = shaded ? 0 : work->effectEffectValueX;
    (*quad)->vertex[1].rgb.g = shaded ? 0 : work->effectEffectValueY;
    (*quad)->vertex[1].rgb.b = shaded ? 0 : work->effectEffectValueZ;
    (*quad)->vertex[2].xy.word = work->quadXY[2].word;
    (*quad)->vertex[2].rgb.r = work->effectValueBGB;
    (*quad)->vertex[2].rgb.g = work->valueBE;
    (*quad)->vertex[2].rgb.b = work->valueBF;
    (*quad)->vertex[3].xy.word = work->quadXY[3].word;
    (*quad)->vertex[3].rgb.r = shaded ? 0 : work->valueBG;
    (*quad)->vertex[3].rgb.g = shaded ? 0 : work->valueBH;
    (*quad)->vertex[3].rgb.b = shaded ? 0 : work->valueBI;

    vertices[0].x = (*quad)->vertex[0].xy.x;
    vertices[0].y = (*quad)->vertex[0].xy.y;
    vertices[1].x = (*quad)->vertex[1].xy.x;
    vertices[1].y = (*quad)->vertex[1].xy.y;
    vertices[2].x = (*quad)->vertex[2].xy.x;
    vertices[2].y = (*quad)->vertex[2].xy.y;
    vertices[3].x = (*quad)->vertex[3].xy.x;
    vertices[3].y = (*quad)->vertex[3].xy.y;
    if (shaded && btlStripCameraBlend(work)) {
        vertices[0].color = btlStripColorAdditive(&(*quad)->vertex[0].rgb);
        vertices[1].color = btlStripColorAdditive(&(*quad)->vertex[1].rgb);
        vertices[2].color = btlStripColorAdditive(&(*quad)->vertex[2].rgb);
        vertices[3].color = btlStripColorAdditive(&(*quad)->vertex[3].rgb);
    } else {
        vertices[0].color = btlStripColorOpaque(&(*quad)->vertex[0].rgb);
        vertices[1].color = btlStripColorOpaque(&(*quad)->vertex[1].rgb);
        vertices[2].color = btlStripColorOpaque(&(*quad)->vertex[2].rgb);
        vertices[3].color = btlStripColorOpaque(&(*quad)->vertex[3].rgb);
    }
    vertices[0].z = 0;
    vertices[1].z = 0;
    vertices[2].z = 0;
    vertices[3].z = 0;
    cmd = drawCmdCreatePolyG4(work->bufD / 4 + 0x100, vertices);
    drawCmdSetSemiTrans((work->ptr->flags >> 10) & 1, cmd);
    if (shaded && btlStripCameraBlend(work)) {
        cmd->blend_op = 0;
        cmd->blend_src = 6;
        cmd->blend_dst = 5;
    }
}
static inline __attribute__((always_inline)) u32 btlStripTexU(const efcInitWorkPoolWorkB_t *effect)
{
    return (u32)(s16)(effect->valueH % 64) << ((2 - ((effect->flags >> 8) & 3)) & 31);
}

INCLUDE_ASM(eflwPlayTimeaBranchEvent);

void eflwPlayTimeaBranchEventClearValueSet(void)
{
    eflwPlayTimeaBranchEventValue = 1;
}

void eflwPlayTimeaBranchEventClearValue(void)
{
    eflwPlayTimeaBranchEventValue = 0;
}

s32 eflwPlayTimeaBranchEventGetValue(void)
{
    return eflwPlayTimeaBranchEventValue;
}

#ifdef NON_MATCHING
/* 44 of 45 words differ: nonmatch: same shape as efcInitWorkPool: target keeps &a1[1] in a0 and iterates a copy; casts needed for rec/item element sizes */
void efcInitRecPool(efcRecPool_t *a1, s32 index, s32 a3, s32 (*a4)(u8 **a1, s32 index))
{
    efcRecPool_t *v5;
    s32 v6;
    efcRecPoolItem_t *v7;
    s32 *v8;
    s32 v9;
    u8 *v10;

    if (!a4) {
        a4 = efcGetActCameraIdSet;
    }
    efcRecPool = a1;
    v5 = a1 + 1;
    a1->recCount = index;
    a1->count = a3;
    a1->valueB = 0;
    a1->rec = (btlCalcEffectNodeMatricesWorkB_t *)&a1[1];
    a1->index = 0;
    if (index > 0) {
        for (v6 = 0; v6 != index; ++v6) {
            v5->bufIndex = 0;
            v5[1].bufIndex = 0;
            v5 = (efcRecPool_t *)((char *)v5 + 124);
        }
    }
    v7 = (efcRecPoolItem_t *)((char *)&a1[1] + 124 * index);
    a1->item = v7;
    v8 = (s32 *)v7;
    if (a3 > 0) {
        for (v9 = 0; v9 != a3; ++v9) {
            v8[1] = 0;
            v8[0] = 0;
            v8 += 20;
        }
    }
    v10 = (u8 *)&v7[a3];
    a1->alloc = a4;
    a1->bufSize = (u32)(80 * a3) >> 1;
    a1->bufBase = v10;
    a1->bufIndex = 0;
    a1->bufCur = v10;
}
#else
INCLUDE_ASM(efcInitRecPool);
#endif

s32 efcCheckPoolBusy(void)
{
    s32 count = efcRecPool->recCount;
    btlCalcEffectNodeMatricesWorkB_t *rec = efcRecPool->rec;
    s32 i;

    for (i = 0; i < count; i++, rec++) {
        if (rec->head != NULL) {
            return 1;
        }
    }
    return 0;
}

void func_089640E0(s32 a1)
{
    btlCalcEffectNodeMatricesWorkB_t *rec = &efcRecPool->rec[a1];
    btlEffectNodeMatricesWorkBHead_t *head;

    for (head = rec->head; head != NULL; head = head->head) {
        if (head->value & 2) {
            head->value = 0;
        }
    }
    rec->allocItemFlags = 0;
    rec->head = NULL;
}

void efcAllocItemSet(s32 index, s16 a2)
{
    efcRecPool->rec[index].scale = a2;
}

INCLUDE_ASM(efcAllocItemSetB);
INCLUDE_ASM(efcAllocItem);

void efcCheckPoolBusyNop(void)
{
}

s32 efcGetActCameraId(void)
{
    return btlActCameraId;
}

INCLUDE_ASM(efcGetActCameraIdSet);

#ifdef NON_MATCHING
/* 26 of 47 words differ: nonmatch: loops count up with a separate pointer (target v5 = copy of a0 = &pool[1], counter t0); tried for(<), if(>0)+for(!=), typed element pointers (worse); structs fit only via casts (header: effects/recs element sizes 0x70/0x1c, pool+1 is 0x2c) */
void efcInitWorkPool(efcWorkPool_t *btlWork8CFB84C, s32 a2, s32 a3, void (*a4)(void *out, s32 size))
{
    efcWorkPool_t *v5;
    s32 i;
    efcInitWorkPoolWorkC_t *v7;
    efcInitWorkPoolWorkC_t *v8;
    s32 j;
    s32 v10;

    if (!a4) {
        a4 = btlSetEffectBufsSet;
    }
    efcWorkPool = btlWork8CFB84C;
    v5 = btlWork8CFB84C + 1;
    btlWork8CFB84C->effectCount = a2;
    btlWork8CFB84C->count = 0;
    btlWork8CFB84C->effects = (efcInitWorkPoolWorkB_t *)v5;
    if (a2 > 0) {
        for (i = 0; i != a2; ++i) {
            v5->bufIndex = 0;
            v5 = (efcWorkPool_t *)((char *)v5 + 112);
        }
    }
    v7 = (efcInitWorkPoolWorkC_t *)((char *)&btlWork8CFB84C[1] + 112 * a2);
    btlWork8CFB84C->recCount = a3;
    v8 = v7;
    btlWork8CFB84C->valueG = 0;
    btlWork8CFB84C->recs = v7;
    if (a3 > 0) {
        for (j = 0; j != a3; ++j) {
            v8->flags = 0;
            v8 = (efcInitWorkPoolWorkC_t *)((char *)v8 + 28);
        }
    }
    v10 = (s32)v7 + 28 * a3;
    btlWork8CFB84C->alloc = a4;
    btlWork8CFB84C->bufSize = (u32)(832 * a3) >> 1;
    btlWork8CFB84C->bufBase = v10;
    btlWork8CFB84C->bufIndex = 0;
    btlWork8CFB84C->bufCur = v10;
}
#else
INCLUDE_ASM(efcInitWorkPool);
#endif

INCLUDE_ASM(efcInitWorkPoolCalc);
INCLUDE_ASM(efcInitWorkPoolGet);
INCLUDE_ASM(efcInitWorkPoolProc);
INCLUDE_ASM(efcInitWorkPoolNopProc);
INCLUDE_ASM(efcInitWorkPoolNopSet);

void efcInitWorkPoolNop(void)
{
}

INCLUDE_ASM(efcCalcDirAngles);
INCLUDE_ASM(btlSetEffectBufsSet);
INCLUDE_ASM(btlSetEffectBufsProc);
INCLUDE_ASM(btlSetEffectBufsSetB);
INCLUDE_ASM(btlSetEffectBufs);

#ifdef NON_MATCHING
/* 8 of 9 words differ: 8 off (4 reg-only, one extra move v0): btlEffectPool now efcSys_t * (gap closed); s32 heapCur stored into slotCur->pool (utlPool_t *) is an int to pointer conversion, header gap; tried no locals, reversed stores */
s32 efcResetEmittersPreNopSet(s32 size)
{
    efcSys_t *sys;
    efcSlot_t *slot;
    s32 heap;

    sys = btlEffectPool;
    slot = sys->slotCur;
    heap = sys->heapCur - (size & ~3);
    sys->heapCur = heap;
    slot->pool = heap;
    return heap;
}
#else
INCLUDE_ASM(efcResetEmittersPreNopSet);
#endif

void efcResetEmittersPreNop(void)
{
}

void efcInitWorkPoolNopB(void)
{
}

void efcInitWorkPoolNopC(void)
{
}

void efcInitWorkPoolNopD(void)
{
}

s32 efcInitWorkPoolRet0(void)
{
    return 0;
}

INCLUDE_ASM(efcResetEmitters);
INCLUDE_ASM(efcGetSkillIndexSet);
INCLUDE_ASM(efcProphecyInitModelProc);
INCLUDE_ASM(efcGetSkillIndex);
INCLUDE_ASM(btlEffectLoadNext);
INCLUDE_ASM(btlCalcEffectNodeMatricesGet);
INCLUDE_ASM(btlCalcEffectNodeMatricesProcC);
INCLUDE_ASM(btlEffectLoadNextUpdate);
INCLUDE_ASM(btlGetActCameraFlagCalc);
INCLUDE_ASM(btlGetActCameraFlag);
INCLUDE_ASM(btlUpdateEffectsProc);
INCLUDE_ASM(btlEcmPatackTaskProcB);
INCLUDE_ASM(btlProjectActPointRun);
INCLUDE_ASM(btlProjectActPointRunB);
INCLUDE_ASM(btlSeqCmdStartEffectRun);
INCLUDE_ASM(btlSeqCmdStartEffectProc);
INCLUDE_ASM(btlProjectActPointProc);
INCLUDE_ASM(btlProjectActPointProcB);
INCLUDE_ASM(btlProjectActPoint);

s32 j_btlProjectActPoint(btlProjectActPointWork_t *a1, efcField06Particle_t *a2, u32 *a3)
{
    return btlProjectActPoint(a1, a2, a3);
}

s32 j_btlProjectActPointB(btlProjectActPointWork_t *a1, efcField06Particle_t *a2, u32 *a3)
{
    return btlProjectActPoint(a1, a2, a3);
}

s32 j_btlProjectActPointC(btlProjectActPointWork_t *a1, efcField06Particle_t *a2, u32 *a3)
{
    return btlProjectActPoint(a1, a2, a3);
}

s32 j_btlProjectActPointD(btlProjectActPointWork_t *a1, efcField06Particle_t *a2, u32 *a3)
{
    return btlProjectActPoint(a1, a2, a3);
}

INCLUDE_ASM(btlProjectActPointSet);
INCLUDE_ASM(btlProjectActPointDraw);
INCLUDE_ASM(btlEcmPatackTaskProcC);
INCLUDE_ASM(efcClearRecsTimed);
INCLUDE_ASM(btlStartActEffect);
INCLUDE_ASM(btlEffectPoolInit);
INCLUDE_ASM(btlEffectInit);
INCLUDE_ASM(btlEffectInitProc);
INCLUDE_ASM(btlEffectInitDraw);
INCLUDE_ASM(efcRecPoolInitInit);
INCLUDE_ASM(efcRecPoolInit);
INCLUDE_ASM(btlInitEffectPools);

#ifdef NON_MATCHING
/* control-flow layout and instruction scheduling (981 words differ; 1021 vs 1014 words) */
s32 btlInitEffectPoolsDraw(char flags, MATRIX *matrix)
{
    efcStripLine_t *line;
    efcStripTexQuad_t *texQuad;
    efcStripQuad_t *quad;
    void *drawPage;
    GuVertexCV16 vertices[4];
    s32 i;
    s32 bufIndex = flags & 1;
    efcUpdateSlotsWorkB_t *work;
    efcWorkPool_t *pool;
    efcInitWorkPoolWorkB_t *effect;
    s32 effectCount;

    efcWorkPool->bufIndex = bufIndex;
    efcWorkPool->bufCur = efcWorkPool->bufSize * bufIndex + efcWorkPool->bufBase;
    work = &btlGetScratchBuf(0)->projectStrip;
    memset(work, 0, sizeof(*work));
    pool = efcWorkPool;
    pool->count = 0;
    pool->valueG = 0;
    work->scaleD = 4096;
    work->valueJ = 0;
    work->scaleE = 4096;
    work->valueL = 0;
    work->scaleF = 4096;
    work->valueN = 0;
    work->valueP = 0;
    work->valueO = 0;
    effect = pool->effects;
    effectCount = pool->effectCount;
    work->buf = pool;
    work->drawMatrix = matrix;
    work->ptr = effect;
    if (effectCount <= 0) {
        return effectCount;
    }
    i = 0;
    do {
        if (effect->flags & 2) {
            work->ptrB = effect->bufC;
            work->drawBuffer = effect->drawBuffers[bufIndex];
            if (work->ptrB != NULL) {
                s16 scale;
                u8 red, green, blue;

                btlProjectActPointDraw(work, 0);
                btlProjectStripColor(work);
                blue = work->ptrB->valueF;
                scale = work->scaleG;
                red = work->ptrB->valueD;
                green = work->ptrB->valueE;
                work->strips[0].rgb.b = (blue * scale) >> 12;
                work->strips[0].rgb.r = (red * scale) >> 12;
                work->strips[0].rgb.g = (green * scale) >> 12;
                work->ptrB = work->ptrB->next;
                while (work->ptrB != NULL) {
                    s32 j;
                    const u8 *edge;

                    btlProjectActPointDraw(work, 1);
                    btlProjectStripColor(work);
                    scale = work->scaleG;
                    red = work->ptrB->valueD;
                    blue = work->ptrB->valueF;
                    green = work->ptrB->valueE;
                    work->strips[1].rgb.r = (red * scale) >> 12;
                    work->strips[1].rgb.b = (blue * scale) >> 12;
                    work->strips[1].rgb.g = (green * scale) >> 12;
                    edge = work->ptr->stripEdges;
                    for (j = 0; j < work->ptr->valueF; j++, edge++) {
                        u32 left = *edge >> 4;
                        u32 right = *edge & 0xf;
                        u8 r0 = work->strips[0].rgb.r;
                        u8 g0 = work->strips[0].rgb.g;
                        u8 b0 = work->strips[0].rgb.b;
                        u8 r1 = work->strips[1].rgb.r;
                        u8 g1 = work->strips[1].rgb.g;
                        u8 b1 = work->strips[1].rgb.b;

                        work->quadXY[0] = work->strips[0].points[left];
                        work->quadXY[1] = work->strips[0].points[right];
                        work->quadXY[2] = work->strips[1].points[left];
                        work->quadXY[3] = work->strips[1].points[right];
                        work->effectEffectValueX = r0;
                        work->effectEffectValueY = g0;
                        work->effectEffectValueZ = b0;
                        work->valueBG = r1;
                        work->valueBH = g1;
                        work->valueBI = b1;
                        work->valueX = r0;
                        work->valueY = g0;
                        work->valueZ = b0;
                        work->effectValueBGB = r1;
                        work->valueBE = g1;
                        work->valueBF = b1;

                        if (left != right) {
                            if (work->ptr->flags & 4) {
                                efcInitWorkPoolWorkB_t *texEffect;

                                efcWorkPool->alloc(&texQuad, sizeof(*texQuad));
                                texQuad->vertex[0].rgb.r = 12;
                                texQuad->vertex[0].xy.bytes[0] = 0x3c;
                                btlGetScratchBufNopESet(texQuad, (work->ptr->flags >> 10) & 1);
                                texEffect = work->ptr;
                                texQuad->vertex[1].page = btlGetScratchBufPreNopGet((texEffect->flags >> 8) & 3,
                                    (texEffect->flags >> 11) & 3, texEffect->valueH, texEffect->flags3);
                                texQuad->vertex[0].page = btlGetWorkMemNopGet(work->ptr->valueK, work->ptr->valueL);
                                texQuad->vertex[0].u = btlStripTexU(work->ptr);
                                texQuad->vertex[0].v = work->ptr->flags3;
                                texQuad->vertex[1].u = btlStripTexU(work->ptr) + (u8)work->ptr->valueI;
                                texQuad->vertex[1].v = work->ptr->flags3;
                                texQuad->vertex[2].u = btlStripTexU(work->ptr);
                                texQuad->vertex[2].v = work->ptr->flags3 % 256 + (u8)work->ptr->valueJ;
                                texQuad->vertex[3].u = btlStripTexU(work->ptr) + (u8)work->ptr->valueI;
                                texQuad->vertex[3].v = work->ptr->flags3 % 256 + (u8)work->ptr->valueJ;
                                texQuad->vertex[0].xy.word = work->quadXY[0].word;
                                texQuad->vertex[0].rgb.r = work->valueX;
                                texQuad->vertex[0].rgb.g = work->valueY;
                                texQuad->vertex[0].rgb.b = work->valueZ;
                                texQuad->vertex[1].xy.word = work->quadXY[1].word;
                                texQuad->vertex[1].rgb.r = work->effectEffectValueX;
                                texQuad->vertex[1].rgb.g = work->effectEffectValueY;
                                texQuad->vertex[1].rgb.b = work->effectEffectValueZ;
                                texQuad->vertex[2].xy.word = work->quadXY[2].word;
                                texQuad->vertex[2].rgb.r = work->effectValueBGB;
                                texQuad->vertex[2].rgb.g = work->valueBE;
                                texQuad->vertex[2].rgb.b = work->valueBF;
                                texQuad->vertex[3].xy.word = work->quadXY[3].word;
                                texQuad->vertex[3].rgb.r = work->valueBG;
                                texQuad->vertex[3].rgb.g = work->valueBH;
                                texQuad->vertex[3].rgb.b = work->valueBI;
                                if (eflwPlayTimeaBranchEventValue == 0) {
                                    itemGetPersonaStockMaxDraw(&texQuad->draw, work->bufD / 4 + 0x100);
                                } else {
                                    efcCalcNodeMatrixDraw(&texQuad->draw, work->bufD / 4 + 0x100);
                                }
                                continue;
                            }
                            if (work->ptr->flags & 8) {
                                btlStripDrawQuad(work, 1, &quad, vertices);
                            } else {
                                btlStripDrawQuad(work, 0, &quad, vertices);
                            }
                        } else {
                            efcWorkPool->alloc(&line, sizeof(*line));
                            btlGetScratchBufNopESet(line, (work->ptr->flags >> 10) & 1);
                            line->vertex[0].xy.word = work->quadXY[0].word;
                            line->vertex[0].rgb.r = work->valueX;
                            line->vertex[0].rgb.g = work->valueY;
                            line->vertex[0].rgb.b = work->valueZ;
                            line->vertex[1].xy.word = work->quadXY[2].word;
                            line->vertex[1].rgb.r = work->effectValueBGB;
                            line->vertex[1].rgb.g = work->valueBE;
                            line->vertex[1].rgb.b = work->valueBF;
                        }
                        efcWorkPool->alloc(&drawPage, 8);
                        SetDrawTPage(drawPage, 0, 1, 0);
                    }
                    work->ptrB = work->ptrB->next;
                    work->strips[0] = work->strips[1];
                }
                effect = work->ptr;
            }
            work->stripTail = &effect->bufC;
            work->ptrB = effect->bufC;
            effect->valueG = 0;
            pool = work->buf;
            while (work->ptrB != NULL) {
                efcUpdateSlotsWorkC_t *part = work->ptrB;

                ++part->valueC;
                if (effect->valueD < part->valueC) {
                    part->valueB = 0;
                } else {
                    *work->stripTail = part;
                    ++effect->valueG;
                    work->stripTail = &work->ptrB->next;
                    ++pool->valueG;
                }
                work->ptrB = work->ptrB->next;
            }
            *work->stripTail = NULL;
            if ((effect->flags & 0x2000) && effect->bufC == NULL && effect->valueG == 0) {
                effect->flags = 0;
            }
            ++pool->count;
        }
        work->ptr = ++effect;
        ++i;
    } while (i < efcWorkPool->effectCount);
    return 0;
}
#else
INCLUDE_ASM(btlInitEffectPoolsDraw);
#endif

INCLUDE_ASM(btlUpdateEffectsRun);
INCLUDE_ASM(btlUpdateEffects);
