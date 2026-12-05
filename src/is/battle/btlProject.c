#include "common.h"
#include "battle/btlAttack.h"
#include "battle/btlBgTable22.h"
#include "battle/btlCamera.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlMain.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "casino/bngBingo.h"
#include "contact/emtEmotion.h"
#include "debug/dbgHit.h"
#include "dungeon/cmbMap.h"
#include "effect/efcField01.h"
#include "effect/efcGry.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSummonGuards.h"
#include "effect/efcSys.h"
#include "event/eflwBranchFunc.h"
#include "event/evtModel.h"
#include "field/fldQuest.h"
#include "gte/gteMatrix.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/mmpAnalyzeMember.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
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
    POLY_FT4 poly;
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
typedef struct __attribute__((packed)) efcItemEmissionData_tag {
    efcRecPoolItemPair_t geometry;
    efcRecPoolItemPair_t vectors[3];
} efcItemEmissionData_t;
typedef struct __attribute__((packed)) efcItemColorData_tag {
    u32 rgba;
} efcItemColorData_t;
static inline void btlEffectPoolClearGroup(efcRec44_t *rec)
{
    s32 count = 16;
    do {
        --count;
        rec->unit = -1;
        rec->mode = 0;
        ++rec;
    } while (count != 0);
}

static inline void btlEffectPoolInitSlots(efcSys_t *pool, u8 *heap, s32 slotCount, u8 *buf, s32 bufShift)
{
    efcSlot_t *slot;
    efcSlot_t *cursor;
    efcRec44_t (*recs)[16];

    pool->ptrE = (const u8 *)btlEffectLoadNextBufD;
    pool->ptrF = (const u8 *)btlEffectLoadNextBufC;
    pool->alloc = efcResetEmittersPreNopSet;
    pool->initPoolsProcB = btlSetEffectBufs;
    pool->checkRunningNopCB = efcInitWorkPoolNopD;
    pool->playSe = efcInitWorkPoolNopB;
    slot = pool->slot;
    cursor = slot;
    pool->heapTop = heap;
    pool->checkRunningNopD = efcResetEmittersPreNop;
    pool->checkRunningNopBB = efcInitWorkPoolNopC;
    pool->ret0 = efcInitWorkPoolRet0;
    pool->slotList = slot;
    pool->heapCur = heap;
    pool->checkRunningNopC = efcResetEmittersPreNop;
    pool->checkRunningNop = efcResetEmittersPreNop;
    pool->checkRunningNopB = efcResetEmittersPreNop;
    if (slotCount > 0) {
        s16 count = slotCount;
        do {
            s16 *flags = &cursor->flags;
            --count;
            ++cursor;
            *flags = 0;
        } while ((u32)count != 0);
    }
    recs = pool->rec;
    btlEffectPoolClearGroup(recs[0]);
    pool->recEnd[0].unit = -1;
    btlEffectPoolClearGroup(recs[1]);
    pool->recEnd[1].unit = -1;
    btlEffectPoolClearGroup(recs[2]);
    pool->recEnd[2].unit = -1;
    pool->ptrG[1] = buf + (4u << (bufShift & 31));
    pool->valueC = bufShift;
    pool->valueE = 0;
    pool->ptrG[0] = buf;
    pool->valueD = 0;
}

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
void efcInitRecPool(efcRecPool_t *a1, s32 index, s32 a3, void (*a4)(void *out, s32 size))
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

void efcRecPoolClearRec(s32 a1)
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

#ifdef NON_MATCHING
/* 20 aligned diffs: free-slot scan and first packed-copy store scheduling */
s32 efcAllocItem(s32 index, const void *motion, const void *angular, const void *color)
{
    const efcItemColorData_t *rgb = color;
    const efcItemEmissionData_t *rotation = angular;
    const efcItemEmissionData_t *linear = motion;
    efcRecPoolItem_t *item = efcRecPool->item;
    btlCalcEffectNodeMatricesWorkB_t *record = &efcRecPool->rec[index];
    s32 count;
    s32 i;
    s32 result;
    s32 ret;
    s16 itemIndex;
    efcRecPoolItemPair_t position, velocity, acceleration;

    if (index >= efcRecPool->recCount)
        goto full;
    count = efcRecPool->count;
    if (count <= 0)
        goto full;

    if (__builtin_expect(item->flags & 2, 2)) {
        i = 1;
        do {
            ++item;
            result = i++;
            if (result == count)
                goto full;
        } while (((u32)item->flags >> 1) & 1);
        itemIndex = result;
    } else {
        result = 0;
        itemIndex = 0;
    }
    if (rotation == NULL)
        rotation = (const efcItemEmissionData_t *)D_08CFB828;
    if (rgb == NULL)
        rgb = (const efcItemColorData_t *)efcAllocItemBuf;
    memset(item, 0, sizeof(*item));
    item->index = itemIndex;
    item->counter = 0;
    item->geometry = linear->geometry;
    item->flags = 2;
    position.words[0] = linear->vectors[0].words[0];
    position.words[1] = linear->vectors[0].words[1];
    item->motion[0].words[0] = position.words[0];
    item->motion[0].words[1] = position.words[1];
    velocity.words[0] = linear->vectors[1].words[0];
    velocity.words[1] = linear->vectors[1].words[1];
    item->motion[1].words[0] = velocity.words[0];
    item->motion[1].words[1] = velocity.words[1];
    acceleration.words[0] = linear->vectors[2].words[0];
    acceleration.words[1] = linear->vectors[2].words[1];
    item->motion[2].words[0] = acceleration.words[0];
    item->motion[2].words[1] = acceleration.words[1];
    item->geometryExtra = rotation->geometry;
    item->angular[0] = rotation->vectors[0];
    item->angular[1] = rotation->vectors[1];
    item->angular[2] = rotation->vectors[2];
    item->color = rgb->rgba;
    if (record->allocItemFlags & 0x2000) {
        item->angular[0].words[0] = position.words[0];
        item->angular[0].words[1] = position.words[1];
        item->angular[1].words[0] = velocity.words[0];
        item->angular[1].words[1] = velocity.words[1];
        item->angular[2].words[0] = acceleration.words[0];
        item->angular[2].words[1] = acceleration.words[1];
    }
    ret = result;
    item->head = record->head;
    record->head = &item->node;
    goto done;
full:
    ret = -1;
done:
    return ret;
}
#else
INCLUDE_ASM(efcAllocItem);
#endif

void efcCheckPoolBusyNop(void)
{
}

s32 efcGetActCameraId(void)
{
    return btlActCameraId;
}

INCLUDE_ASM(efcGetActCameraIdSet);

#ifdef NON_MATCHING
/* 9 real diffs: the compiler sinks both loop-entry cursor copies past their guards */
void efcInitWorkPool(efcWorkPool_t *pool, s32 effectCount, s32 recCount, void (*alloc)(void *out, s32 size))
{
    efcInitWorkPoolWorkB_t *effects;
    efcInitWorkPoolWorkB_t *effect;
    efcUpdateSlotsWorkC_t *recs;
    efcUpdateSlotsWorkC_t *rec;
    u8 *buf;
    s32 i;
    u32 effectIndex;
    s32 count;

    if (!alloc) {
        alloc = btlSetEffectBufsSet;
    }
    efcWorkPool = pool;
    effects = (efcInitWorkPoolWorkB_t *)(pool + 1);
    effect = effects;
    pool->effectCount = effectCount;
    pool->count = 0;
    pool->effects = effects;
    count = pool->effectCount;
    if (count > 0) {
        effectIndex = 0;
        do {
            effect->flags = 0;
            ++effect;
        } while (++effectIndex != (u32)count);
    }
    recs = (efcUpdateSlotsWorkC_t *)(effects + effectCount);
    pool->recCount = recCount;
    rec = recs;
    pool->valueG = 0;
    pool->recs = recs;
    for (i = 0; i < pool->recCount; ++i) {
        (rec++)->rec.flags = 0;
    }
    buf = (u8 *)(recs + recCount);
    pool->alloc = alloc;
    pool->bufSize = (u32)(832 * recCount) >> 1;
    pool->bufBase = pool->bufCur = buf;
    pool->bufIndex = 0;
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

#ifdef NON_MATCHING
/* 52 aligned diffs: work-register allocation and scan/direction branch scheduling (123 vs 121 words) */
s32 efcCalcDirAngles(s32 id, efcCalcDirAnglesWork_t *params, const u16 *angles, const void *color)
{
    efcWorkPool_t *pool = efcWorkPool;
    efcInitWorkPoolWorkB_t *effect = &pool->effects[id];
    s32 count = pool->recCount;
    efcUpdateSlotsWorkC_t *entry = pool->recs;
    s32 i = 0;
    s32 result = -1;
    const SVECTOR *reference;
    SVECTOR delta;
    s16 *rotation;
    u16 angleX, angleY, angleZ, angleW;

    if (count > 0 && (entry->rec.flags & 2)) {
        const u8 *flags = (const u8 *)(entry + 1) + __builtin_offsetof(efcUpdateSlotsWorkC_t, rec.flags);
        u32 used;

        do {
            ++i;
            ++entry;
            if (count == i) {
                break;
            }
            used = ((u32)*(const u16 *)flags >> 1) & 1;
            flags += sizeof(*entry);
        } while (used);
    }
    if (i >= count) {
        goto done;
    }
    if (angles == NULL) {
        angles = D_08CFB820;
    }
    if (color == NULL) {
        color = efcCalcDirAnglesBuf;
    }
    entry->rec.flags = 2;
    memcpy(entry->rec.positionWords, params->bytes, sizeof(entry->rec.positionWords));
    memcpy(&entry->rec.color, color, sizeof(entry->rec.color));
    entry->rec.valueB = 0;
    entry->next = NULL;
    if (!(effect->flags & 0x4000)) {
        goto previous;
    }
    reference = NULL;
orient:
    angleW = angles[3];
    angleX = angles[0];
    angleY = angles[1];
    angleZ = angles[2];
    rotation = entry->rec.angles;
    entry->rec.rotX = angleX;
    rotation[1] = angleY;
    rotation[2] = angleZ;
    rotation[3] = angleW;
    if (reference != NULL) {
        delta.vx = params->position.vx - reference->vx;
        delta.vy = params->position.vy - reference->vy;
        delta.vz = params->position.vz - reference->vz;
        VectorNormalSS(&delta, &delta);
        if (delta.vy != 0) {
            entry->rec.rotX = ratan2(delta.vz, delta.vy);
        }
        if (delta.vz != 0) {
            rotation[1] = ratan2(delta.vx, delta.vz);
        }
    }
    result = i;
    entry->next = effect->bufC;
    effect->bufC = entry;
done:
    return result;

previous:
    reference = effect->bufC != NULL ? &effect->bufC->rec.position : NULL;
    goto orient;
}
#else
INCLUDE_ASM(efcCalcDirAngles);
#endif

INCLUDE_ASM(btlSetEffectBufsSet);
INCLUDE_ASM(btlSetEffectBufsProc);
INCLUDE_ASM(btlSetEffectBufsSetB);
INCLUDE_ASM(btlSetEffectBufs);

void efcResetEmittersPreNopSet(s32 size)
{
    efcSys_t *sys;
    efcSlot_t *slot;
    void *heap;

    sys = btlEffectPool;
    slot = sys->slotCur;
    heap = sys->heapCur - (size & ~3);
    slot->pool = heap;
    sys->heapCur = heap;
}

void efcResetEmittersPreNop(sprObj_t *obj, void *rec, void *arg)
{
}

void efcInitWorkPoolNopB(void *arg)
{
}

void efcInitWorkPoolNopC(s32 arg)
{
}

void efcInitWorkPoolNopD(s32 group, s32 index)
{
}

s32 efcInitWorkPoolRet0(s32 a0, s32 a1, s32 a2, s32 a3, void *a4, void *rec, s32 a6)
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

void btlEffectLoadNextUpdate(MATRIX *mtx, s8 index)
{
    btlEffectLoadNextDirs_t dirs;
    btlEffectLoadNextAxes_t axes;
    s32 x, y, z;
    s32 id, entryId;
    s32 xAxis, zAxis, xOffset, zOffset;
    const s16 *entry;
    frmUnit_t *unit = &frmUnitWork->unit[(u8)index];
    s32 scale;
    btlPartyRec_t *rec;

    axes = lit_InitFuncIs089650a8_08c00614;
    dirs = lit_InitFuncIs089650a8_08c0060c;
    scale = 0x1000000 / rsin(0x200);
    rec = btlGetUnitRec(unit->index);

    for (entry = btlEffectLoadNextUpdateValue; (entryId = *entry) != -1; entry++) {
        id = rec->gameRec.id;
        if (id == entryId) {
            y = -32;
            x = 0;
            z = 0;
            goto translate;
        }
    }
    btlGetModelOffsetRight(unit->model, dirs.dir[unit->playerAnimsBufIndex]);
    xAxis = axes.axis[unit->playerAnimsBufIndex].x;
    xOffset = btlGetModelOffsetRight(unit->model, dirs.dir[unit->playerAnimsBufIndex]);
    y = btlGetModelOffsetBottom(unit->model, dirs.dir[unit->playerAnimsBufIndex]);
    zAxis = axes.axis[unit->playerAnimsBufIndex].z;
    zOffset = btlGetModelOffsetRight(unit->model, dirs.dir[unit->playerAnimsBufIndex]);
    z = (scale * (zAxis * zOffset)) >> 12;
    x = (scale * (xAxis * xOffset)) >> 12;
translate:
    mtx->t[0] += x;
    mtx->t[1] += y;
    mtx->t[2] += z;
}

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

#ifdef NON_MATCHING
/* 32 aligned diffs: pool base, slot cursor and callback store schedule */
void btlEffectPoolInit(efcSys_t *sys, u8 *heap, s16 slotCount, u8 *buf, s32 shift)
{
    efcSys_t *pool;

    sys->pool = 1;
    sys->slotCount = slotCount;
    btlEffectPool = sys;
    eflwPlayTimeaBranchEventValue = 0;
    sys->ptr = (u8 *)btlGetWorkMem() + 0x13D000;
    pool = btlEffectPool;
    pool->animData = (u8 *)btlGetWorkMem() + 0x13D680;
    pool = btlEffectPool;
    pool->ptrC = (u8 *)btlGetWorkMem() + 0x13DC00;
    pool = btlEffectPool;
    pool->ptrD = (u8 *)btlGetWorkMem() + 0x13A000;
    pool = btlEffectPool;
    btlEffectPoolInitSlots(pool, heap, slotCount, buf, shift);
}
#else
INCLUDE_ASM(btlEffectPoolInit);
#endif

INCLUDE_ASM(btlEffectInit);
INCLUDE_ASM(btlEffectInitProc);

#ifdef NON_MATCHING
/* Register allocation and projection/update scheduling (842 words differ) */
void btlEffectInitDraw(btlUpdateEffectsWork_t *work)
{
    btlUpdateEffectsWorkD_t *rec = work->rec;
    btlUpdateEffectsWorkC_t *node = rec->buf;
    efcStripLine_t *line;
    efcStripTexQuad_t *textured;
    POLY_F4 *flat;
    void *page;
    SVECTOR point;
    VECTOR offset, transformed, translation;
    MATRIX rotation;
    GuVertexCV16 vertices[4];
    s32 i;

    work->ptrB = node;
    while (node != NULL) {
        s16 fade = rec->value;
        s16 age;
        s16 fadeIn;
        s16 end;
        s16 velX, velY, velZ;
        s16 posY;
        s16 rotVelX, rotVelY, rotVelZ;

        work->fade = fade;
        age = node->flagsB;
        fadeIn = rec->valueC;
        if (age < fadeIn) {
            work->fade = (fade * rsin(age * 1024 / fadeIn)) >> 12;
            rec = work->rec;
            node = work->ptrB;
        }
        end = rec->valueC + rec->valueD;
        work->valueO = end;
        age = node->flagsB;
        if (end < age) {
            s16 elapsed = age - end;
            s16 period = rec->period;
            work->valueO = elapsed;
            fade = work->fade;
            work->fade = (fade * rsin(elapsed * 1024 / period + 1024)) >> 12;
            rec = work->rec;
            node = work->ptrB;
        }
        fade = work->fade;
        work->colorR = (node->rgb.r * fade) >> 12;
        work->colorB = (node->rgb.b * fade) >> 12;
        work->colorG = (node->rgb.g * fade) >> 12;

        if (rec->flags & 0x2000) {
            work->y0 = node->posY >> 3;
            work->z0 = node->posZ >> 3;
            work->x0 = node->posX >> 3;
            work->scale = 4096;
            work->y1 = node->rotY >> 3;
            work->value = 0;
            work->valueB = 4096;
            work->z1 = (s16)node->rotZ >> 3;
            work->valueC = 0;
            work->x1 = node->rotX >> 3;
            work->valueD = 4096;
            work->bufB = 0;
            work->valueE = 0;
            work->valueF = 0;
            PushMatrix();
            if (work->rec->ptr != NULL) {
                gteSetPrimBlendProc(work->rec->ptr, &work->transform, &work->transform);
            }
            if (!(work->rec->flags & 0x4000)) {
                gteSetPrimBlendProc(work->ptrC, &work->transform, &work->drawMatrix);
            } else {
                work->drawMatrix = work->transform;
            }
            gte_SetRotMatrix(&work->drawMatrix);
            gte_SetTransMatrix(&work->drawMatrix);
            for (i = 0; i != 2; i++) {
                gte_ldv0(&work->points[i]);
                if (!eflwPlayTimeaBranchEventValue) {
                    gte_rtps();
                } else {
                    gteRtpsMap();
                }
                if (i == 0) {
                    gte_stsz(&work->depth);
                }
                gte_stsxy(work->projectedXY[i]);
            }
            PopMatrix();
            efcRecPool->alloc(&line, sizeof(*line));
            btlGetScratchBufNopESet(line, (work->rec->flags >> 10) & 1);
            line->vertex[0].xy.word = work->projectedWords[0];
            line->vertex[1].xy.word = work->projectedWords[1];
            line->vertex[0].rgb.r = work->colorR;
            line->vertex[0].rgb.g = work->colorG;
            line->vertex[0].rgb.b = work->colorB;
            line->vertex[1].rgb.r = 0;
            line->vertex[1].rgb.g = 0;
            line->vertex[1].rgb.b = 0;
            efcRecPool->alloc(&page, 8);
            SetDrawTPage(page, 0, 1, 0);

            node = work->ptrB;
            rec = work->rec;
            velX = node->velX;
            velY = node->velY;
            velZ = node->velZ;
            posY = node->posY + velY;
            node->prevXWord = node->posXYWord;
            node->prevZWord = node->posZWord;
            node->posX += velX;
            node->posZ += velZ;
            node->velX = velX + node->accX;
            node->velZ = velZ + node->accZ;
            node->posY = posY;
            node->velY = velY + node->accY;
            if ((rec->flags & 0x10) && posY > 0) {
                node->posY = (s16)-posY / 2;
                node->velY = (s16)-node->velY / 2;
            }
        } else {
            s16 halfX = node->valueZ >> 1;
            s16 halfY = node->valueBG >> 1;
            s16 z = node->valueY;
            s32 texFlags;

            work->scale = 4096;
            work->drawValueZ = halfX;
            work->value = 0;
            work->valueBG = halfY;
            work->valueB = 4096;
            work->x0 = -halfX;
            work->valueC = 0;
            work->x1 = halfX;
            work->valueD = 4096;
            work->x2 = -halfX;
            work->valueZ = halfX;
            work->bufB = 0;
            work->y0 = -halfY;
            work->valueX = halfY;
            work->z0 = z;
            work->y1 = -halfY;
            work->drawValueBG = halfY;
            work->z3 = z;
            work->valueY = z;
            work->z1 = z;
            work->valueE = 0;
            work->valueF = 0;
            PushMatrix();
            gteLoadRotMatrixProc(&work->ptrB->rotX, &work->scale);
            node = work->ptrB;
            work->valueE = node->posY >> 3;
            translation.vx = node->posX >> 3;
            work->valueF = node->posZ >> 3;
            translation.vy = work->valueE;
            translation.vz = work->valueF;
            work->bufB = translation.vx;
            if (work->rec->flags & 0x20) {
                if (!eflwPlayTimeaBranchEventValue && (node->rotX != 0 || btlActCameraId == 0x15B)) {
                    work->rotX = node->rotX;
                    work->rotZ = node->rotZ;
                    work->rotY = 0;
                    offset.vz = -node->valueG;
                    offset.vx = node->valueE;
                    offset.vy = node->valueF;
                    rotation.m[2][2] = 4096;
                    rotation.m[0][0] = 4096;
                    rotation.m[0][1] = 0;
                    rotation.m[0][2] = 0;
                    rotation.m[1][0] = 0;
                    rotation.m[1][1] = 4096;
                    rotation.m[1][2] = 0;
                    rotation.m[2][0] = 0;
                    rotation.m[2][1] = 0;
                    rotation.t[0] = 0;
                    rotation.t[1] = 0;
                    rotation.t[2] = 0;
                    gteLoadRotMatrixZYX(&work->rotation.vx, &rotation);
                    ApplyMatrixLV(&rotation, &offset, &transformed);
                    translation.vx += transformed.vx;
                    translation.vy += transformed.vy;
                    translation.vz += transformed.vz;
                } else {
                    work->rotX = 0;
                    work->rotZ = node->rotZ;
                    work->rotY = 0;
                    gteLoadRotMatrix(&work->rotation, &rotation);
                    ApplyMatrixLV(&rotation, &translation, &transformed);
                    translation.vx = transformed.vx;
                    translation.vy = transformed.vy;
                    translation.vz = transformed.vz;
                }
            }
            gte_SetRotMatrix(btlGetViewMatrix());
            gte_SetTransMatrix(btlGetViewMatrix());
            for (i = 0; i != 4; i++) {
                if (!eflwPlayTimeaBranchEventValue) {
                    point.vx = translation.vx + work->points[i].vx;
                    point.vy = translation.vy + work->points[i].vy;
                    point.vz = translation.vz + work->points[i].vz;
                    gte_ldv0(&point);
                    gte_rtps();
                } else {
                    point.vx = translation.vx + work->points[i].vx;
                    point.vy = translation.vy + work->points[i].vy;
                    point.vz = translation.vz + work->points[i].vz;
                    gte_ldv0(&point);
                    gteRtpsMap();
                }
                if (i == 0) {
                    gte_stsz(&work->depth);
                }
                gte_stsxy(work->projectedXY[i]);
            }
            PopMatrix();
            rec = work->rec;
            texFlags = rec->flags;
            if (texFlags & 4) {
                s16 u = (rec->valueF % 128) * (1 << (2 - ((texFlags >> 8) & 3)));
                s16 v;

                work->count = u;
                if (!((rec->valueF / 64) & 1) && eflwPlayTimeaBranchEventValue) {
                    work->count = u + 128;
                }
                v = rec->flags3 % 256;
                work->valueBM = v;
                switch (rec->flags & 0xC0) {
                case 0xC0:
                    work->count += (s16)rec->speed * (work->ptrB->flags & 1);
                    work->valueBM = v + (s16)rec->valueG * ((work->ptrB->flagsB >> 1) & 1);
                    break;
                case 0x80:
                    work->count += (s16)rec->speed * (work->ptrB->flagsB & 1);
                    work->valueBM = v + (s16)rec->valueG * ((work->ptrB->flagsB >> 1) & 1);
                    break;
                case 0x40:
                    for (i = 0; i != 2; i++) {
                        drawCmdSetSemiTransProc(&work->projectedWords[i]);
                        gte_nclip();
                        gte_stopz(&work->clip[i]);
                    }
                    if (work->clip[0] > 0 || work->clip[1] > 0) {
                        work->count += work->rec->speed;
                    }
                    break;
                }
                efcRecPool->alloc(&textured, sizeof(textured->poly));
                textured->vertex[0].rgb.r = 9;
                textured->vertex[0].xy.bytes[0] = 0x2C;
                btlGetScratchBufNopESet(textured, (work->rec->flags >> 10) & 1);
                textured->vertex[0].xy.word = work->projectedWords[0];
                textured->vertex[1].xy.word = work->projectedWords[1];
                textured->vertex[2].xy.word = work->projectedWords[2];
                textured->vertex[3].xy.word = work->projectedWords[3];
                textured->poly.r0 = work->colorR;
                textured->poly.g0 = work->colorG;
                textured->poly.b0 = work->colorB;
                rec = work->rec;
                textured->poly.tpage = btlGetScratchBufPreNopGet((rec->flags >> 8) & 3, (rec->flags >> 11) & 3, rec->valueF, rec->flags3);
                rec = work->rec;
                textured->poly.clut = btlGetWorkMemNopGet(rec->valueI, rec->valueJ);
                textured->poly.u0 = textured->poly.u2 = work->count;
                textured->poly.u1 = textured->poly.u3 = work->count + work->rec->speed - 1;
                textured->poly.v0 = textured->poly.v1 = work->valueBM;
                textured->poly.v2 = textured->poly.v3 = work->valueBM + work->rec->valueG - 1;
                if (!eflwPlayTimeaBranchEventValue) {
                    itemGetPersonaStockMaxPreNopDrawB(&textured->poly, work->sz / 4 + 256);
                } else {
                    efcFieldLoadFileDraw(&textured->poly, work->sz / 4 + 256);
                }
            } else {
                union {
                    POLY_F4 prim;
                    struct {
                        u32 tag;
                        CVECTOR rgb;
                        efcStripXY_t xy[4];
                    } packet;
                } *quad;
                u32 color;
                s32 r, g, b;
                efcRecPool->alloc(&quad, sizeof(*quad));
                quad->packet.rgb.r = 5;
                quad->packet.xy[0].bytes[0] = 0x28;
                btlGetScratchBufNopESet(quad, (work->rec->flags >> 10) & 1);
                quad->packet.xy[0].word = work->projectedWords[0];
                quad->packet.xy[1].word = work->projectedWords[1];
                quad->packet.xy[2].word = work->projectedWords[2];
                quad->packet.xy[3].word = work->projectedWords[3];
                flat = &quad->prim;
                flat->r0 = work->colorR;
                flat->g0 = work->colorG;
                flat->b0 = work->colorB;
                r = flat->r0 * 2;
                g = flat->g0 * 2;
                b = flat->b0 * 2;
                r = r < 255 ? r : 255;
                g = g < 255 ? g : 255;
                b = b < 255 ? b : 255;
                color = (u8)r | ((u8)g << 8) | ((u8)b << 16);
                if (color != 0) {
                    color |= 0xFF000000;
                }
                vertices[0].x = flat->x0;
                vertices[0].y = flat->y0;
                vertices[0].color = color;
                vertices[1].x = flat->x1;
                vertices[3].color = color;
                vertices[1].y = flat->y1;
                vertices[2].color = color;
                vertices[2].x = flat->x2;
                vertices[1].color = color;
                vertices[2].y = flat->y2;
                vertices[3].x = flat->x3;
                vertices[3].z = 0;
                vertices[3].y = flat->y3;
                vertices[2].z = 0;
                vertices[1].z = 0;
                vertices[0].z = 0;
                drawCmdCreatePolyG4(work->sz / 4 + 256, vertices);
                efcRecPool->alloc(&page, 8);
                SetDrawTPage(page, 0, 1, 0);
            }

            rec = work->rec;
            node = work->ptrB;
            velX = node->velX;
            velY = node->velY;
            velZ = node->velZ;
            rotVelX = node->rotVelX;
            rotVelY = node->rotVelY;
            rotVelZ = node->rotVelZ;
            posY = node->posY + velY;
            node->posX += velX;
            node->posZ += velZ;
            node->velX = velX + node->accX;
            node->velZ = velZ + node->accZ;
            node->rotX += rotVelX;
            node->rotY += rotVelY;
            node->rotZ += rotVelZ;
            node->rotVelX = rotVelX + node->rotAccX;
            node->rotVelY = rotVelY + node->rotAccY;
            node->rotVelZ = rotVelZ + node->rotAccZ;
            node->posY = posY;
            node->velY = velY + node->accY;
            if ((rec->flags & 0x10) && posY > 0) {
                s16 bouncedY = -posY;
                s16 bouncedVelY = -node->velY;
                node->posY = bouncedY;
                node->velY = bouncedVelY;
                node->posY = (bouncedY * rec->valueB) >> 12;
                work->ptrB = node->next;
                node->velY = (bouncedVelY * rec->valueB) >> 12;
                node = work->ptrB;
                continue;
            }
        }
        node = node->next;
        work->ptrB = node;
    }
}
#else
INCLUDE_ASM(btlEffectInitDraw);
#endif

INCLUDE_ASM(efcRecPoolInitInit);
INCLUDE_ASM(efcRecPoolInit);
INCLUDE_ASM(btlInitEffectPools);

#ifdef NON_MATCHING
/* control-flow layout and instruction scheduling (981 words differ; 1021 vs 1014 words) */
s32 btlInitEffectPoolsDraw(s32 flags, MATRIX *matrix)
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
