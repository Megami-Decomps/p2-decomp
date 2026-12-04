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
#include "battle/frmForm.h"
#include "casino/bngBingo.h"
#include "contact/emtEmotion.h"
#include "debug/dbgHit.h"
#include "dungeon/cmbMap.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcField03.h"
#include "effect/efcGry.h"
#include "effect/efcHolyArk.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcStagnantAir.h"
#include "effect/efcSummonGuards.h"
#include "effect/efcSys.h"
#include "event/evtModel.h"
#include "event/evtModelList.h"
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
#include "system/sysMain.h"

static inline void efcFieldInitTransform(s32 *basis, s32 *offDiagonal, s32 *translation)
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
static inline btlEffectNodeMatrix_t *efcFieldNodeAtOffset(s32 offset, fclSummonEffectMdlTable_t *field)
{
    return (btlEffectNodeMatrix_t *)(offset + (s32)field->nodeMatrices);
}

static inline s32 efcField39ScaleTrailCoord(s32 coord)
{
    return (s32)((u32)coord * 0x2e00) >> 12;
}

static inline __attribute__((always_inline)) btlEffectNodeMatrix_t *efcFieldFindNode(
    btlEffectNodeMatrix_t *node, s16 count, s16 index, s16 id)
{
    s16 i = 0;

    if (id == -1) {
        for (; i < count; i++, node++) {
            if (node->bufIndex == index) {
                break;
            }
        }
    } else {
        for (; i < count; i++, node++) {
            if (node->bufIndex == index && node->value == id) {
                break;
            }
        }
    }
    if (i == count) {
        return (btlEffectNodeMatrix_t *)-1;
    }
    return node;
}
static inline __attribute__((always_inline)) btlEffectBlock_t *efcFieldScriptBlock(
    btlCalcEffectNodeMatricesWorkC_t *data, s16 index)
{
    return (void *)((u8 *)data + data->directory[index].offset);
}
static inline __attribute__((always_inline)) u32 efcFieldScriptEncoding(btlInitEffectTableWork_t *effect)
{
    btlCalcEffectNodeMatricesWorkC_t *data = effect->effectNodeMatricesPtrB;
    u32 header = data->buf;

    if ((header & 0xFF) == 0x61) {
        header = efcFieldScriptBlock(data, effect->effectNodeMatricesValueE)->commands[0].word;
    }
    return (header >> 8) & 0xFF;
}

static inline __attribute__((always_inline)) void efcField47SetupDraw(
    efcField47DrawWork_t *work, const btlSprObj_t *model, btlEffectPackedPrims_t *prim,
    const btlInitEffectTableWork_t *effect, btlEffectNodeMatrix_t *node,
    s32 r, s32 g, s32 b, s32 *layerOverride, s32 drawArg, void *packets)
{
    s32 flags;

    work->value = model->groundVertices;
    work->valueB = model->value;
    work->valueC = model->valueB;
    work->valueD = model->valueC;
    work->valueE = model->commands;
    work->valueF = model->commandCount;
    work->valueG = model->valueE;
    work->ptr = packets;
    work->ptrB = prim;
    work->funcArg = drawArg;
    work->tintR = r;
    work->tintG = g;
    work->tintB = b;
    work->matrix = node->matrix.m[0];
    flags = effect->flagsB;
    work->valueM = flags & 0x200;
    work->func = efcField47DrawFuncs[(flags >> 7) & 3];
    work->ptrC = layerOverride;
}
static inline __attribute__((always_inline)) void efcField47ProjectTri(
    efcField47DrawWork_t *work, SVECTOR *vertices, const u16 *indices)
{
    gte_ldv0(&vertices[indices[0]]);
    gte_ldv1(&vertices[indices[1]]);
    gte_ldv2(&vertices[indices[2]]);
    efcModelSetMatrixProc(&gteV0.vx, work->matrix);
    efcModelSetMatrixProc(&gteV1.vx, work->matrix);
    efcModelSetMatrixProc(&gteV2.vx, work->matrix);
    if (btlGetProjMode() != 2) {
        gte_rtpt();
    } else {
        gteRtptMap();
    }
}
static inline __attribute__((always_inline)) s32 efcField47AdjustLayer(s32 layer)
{
    if (btlGetProjMode() == 1) {
        s32 camera = efcGetActCameraId();
        if (camera == 0xAF || camera == 0x119 || camera == 0x11A || camera == 0x139) {
            return 0x100;
        }
    }
    return layer;
}
static inline __attribute__((always_inline)) void efcField47SetTexture(drawCmd_t *cmd, const u16 *tpage, const u8 *code)
{
    s32 type;

    if (btlGetProjMode() == 1) {
        cmd->flags = 0x48;
        type = -0x50;
        if (*code & 2) {
            drawCmdSetSemiTrans((*tpage >> 5) & 3, cmd);
        }
    } else {
        u16 page = *tpage;
        type = (page & 0x1F) + 0xF2;
        if (*code & 2) {
            drawCmdSetSemiTrans((page >> 5) & 3, cmd);
        }
    }
    cmd->type = type;
}
static inline __attribute__((always_inline)) u32 efcField47VertexColor(u8 r, u8 g, u8 b)
{
    u32 color = btlBgInitNopIdCalc(r, g, b, 0);
    return color != 0 ? color | 0xFF000000 : 0;
}

INCLUDE_ASM(efcField39InitTrail);

#ifdef NON_MATCHING
/* Final per-axis frame products and stores are ordered X/Y/Z instead of Z/X/Y (12 words differ) */
s32 efcField39UpdateTrail(efcField39Trail_t *trail)
{
    s16 frame = trail->hdr.frame;
    efcFieldXform_t *base = efcFieldPool->xformStorage;
    efcFieldXform_t *current = &base[trail->slot->index];
    efcFieldXform_t *previous = current + 32;
    s32 color = lit_InitField39UpdateTrail_08c01504;

    if (frame >= 9) {
        if (!efcInitWorkPoolGet(trail->index)) {
            efcInitWorkPoolNopProc(trail->index);
            return -1;
        }
        return 0;
    } else {
        s32 dx = (efcField39ScaleTrailCoord(current->x) - efcField39ScaleTrailCoord(previous->x)) * 178;
        s32 dy = (efcField39ScaleTrailCoord(current->y) - efcField39ScaleTrailCoord(previous->y)) * 178;
        s32 dz = (efcField39ScaleTrailCoord(current->z) - efcField39ScaleTrailCoord(previous->z)) * 178;

        trail->buf = (s32)((s64)dx * frame) >> 12;
        trail->value = (s32)((s64)dy * frame) >> 12;
        trail->valueB = (s32)((s64)dz * frame) >> 12;
        efcCalcDirAngles(trail->index, &trail->dirAngles, NULL, &color);
        return 0;
    }
}
#else
INCLUDE_ASM(efcField39UpdateTrail);
#endif

INCLUDE_ASM(efcField_39);
INCLUDE_ASM(efcField40InitSprite);
INCLUDE_ASM(efcField_40);
INCLUDE_ASM(efcField40EmitParticle);
INCLUDE_ASM(efcField40Update);
INCLUDE_ASM(efcField41InitSprite);
INCLUDE_ASM(efcField_41);
INCLUDE_ASM(efcField41EmitParticle);
INCLUDE_ASM(efcField41Update);
INCLUDE_ASM(efcField42InitSprite);
INCLUDE_ASM(efcField_42);
INCLUDE_ASM(efcField42EmitParticle);
INCLUDE_ASM(efcField42Update);
INCLUDE_ASM(efcField43InitSprite);
INCLUDE_ASM(efcField_43);
INCLUDE_ASM(efcField43EmitParticle);
INCLUDE_ASM(efcField43Update);
INCLUDE_ASM(efcField44InitSprite);
INCLUDE_ASM(efcField_44);
INCLUDE_ASM(efcField44EmitParticle);
INCLUDE_ASM(efcField44Update);
INCLUDE_ASM(efcField45InitSprite);
INCLUDE_ASM(efcField_45);
INCLUDE_ASM(efcField45EmitParticle);
INCLUDE_ASM(efcField45Update);
INCLUDE_ASM(efcField46InitSprite);
INCLUDE_ASM(efcField_46);
INCLUDE_ASM(efcField46EmitParticle);
INCLUDE_ASM(efcField46Update);
INCLUDE_ASM(efcField47InitSprite);
INCLUDE_ASM(efcField_47);
INCLUDE_ASM(efcField47EmitParticle);
INCLUDE_ASM(efcField47Update);
INCLUDE_ASM(efcFieldInitWork);
INCLUDE_ASM(efcFieldFindEntryGet);

void efcFieldFindEntrySet(s32 a1, s32 a2)
{
    efcField47Work->objs[0].flagsB |= a2;
}

#ifdef NON_MATCHING
/* 7 of 11 words differ: nonmatch 7 (5 reg): objs[a1].scale store matches; retail returns base+84*a1 in v0 (record pointer), lui scheduled after sll; return type/record layout open (header_gaps, proto_fixes) */
u16 *efcFieldFindEntrySetB(s16 a1, u16 a2)
{
    efcField47Work->objs[a1].scale = a2;
}
#else
INCLUDE_ASM(efcFieldFindEntrySetB);
#endif

INCLUDE_ASM(efcFieldFindEntry);

#ifdef NON_MATCHING
/* 7 of 14 words differ: gap closed (objs[].flagsB); 7 reg-only: index temps v0/v1 swapped; tried |= return, result local, base+index split; try void proto or s32 index */
s32 efcFieldCheckActiveSet(s16 a1)
{
    btlInitEffectTableWork_t *obj;

    obj = efcField47Work->objs;
    obj += a1;
    return obj->flagsB |= 6;
}
#else
INCLUDE_ASM(efcFieldCheckActiveSet);
#endif

#ifdef NON_MATCHING
/* 4 of 20 words differ: pc decoded (objs walk, stride 0x54); 4 reg-only: beq/xor operand order (i,count) swapped; tried i!=count, count!=i, count>i loop cond */
s32 efcFieldCheckActive(void)
{
    s32 count = efcField47Work->objCount;
    btlInitEffectTableWork_t *obj = efcField47Work->objs;
    s32 i;

    for (i = 0; count > i; i++, obj++) {
        if (obj->flagsB) {
            break;
        }
    }
    return count != i;
}
#else
INCLUDE_ASM(efcFieldCheckActive);
#endif

s32 efcFieldDrawPrimsGet(s16 a1)
{
    return efcField47Work->objs[a1].flagsB != 0;
}

s32 efcFieldDrawFuncsGetId0(s32 a1, s32 a2)
{
    return a1 >> (14 - a2);
}

INCLUDE_ASM(efcField47DrawPrims);

#ifdef NON_MATCHING
/* rotation Z-word load uses the saved copy of the input node base (1 word differs) */
MATRIX *efcModelSetMatrix_0(btlEffectNodeMatrix_t *node)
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
INCLUDE_ASM(efcModelSetMatrix_0);
#endif

INCLUDE_ASM(efcInitPoolsProc);
INCLUDE_ASM(efcInitPools);
INCLUDE_ASM(efcInitPoolsSet);
INCLUDE_ASM(efcInitPoolsProcB);
INCLUDE_ASM(efcUpdateSlots);

void efcCheckRunningSet(s32 flags)
{
    efcSlot_t *slotCur;
    void *result;

    result = efcFieldSys->heapCur - (flags & ~3);
    slotCur = efcFieldSys->slotCur;
    slotCur->pool = result;
    efcFieldSys->heapCur = result;
}

INCLUDE_ASM(efcCheckRunning);

void efcCheckRunningNop(void)
{
}

void efcProjectToScreenPreNop(void)
{
}

void efcCheckRunningNopB(void)
{
}

void efcCheckRunningNopC(void)
{
}

s32 efcCheckRunningRet0(void)
{
    return 0;
}

INCLUDE_ASM(efcCheckRunningRetCalc);
INCLUDE_ASM(fldCmdYKEFCSTPSet);
INCLUDE_ASM(efcCheckRunningRetProc);
INCLUDE_ASM(efcProjectToScreen);

void efcProjectToScreenNop(s32 group, s32 index)
{
}

void efcFieldStartLoadPreNop()
{
}

INCLUDE_ASM(efcFieldStartLoadPreNopSet);

void efcProjectToScreenNopB(void)
{
}

INCLUDE_ASM(efcFieldStartLoad);
INCLUDE_ASM(efcFieldLoadFile);
INCLUDE_ASM(efcFieldLoadFileDraw);
INCLUDE_ASM(efcCalcNodeMatrixDraw);

#ifdef NON_MATCHING
/* saved registers and scan temporaries (33 words differ, 31 register-only) */
void efcCalcNodeMatrix(btlEffectNodeMatrix_t *node, s32 mode)
{
    btlEffectTableMatrix_t base;
    btlEffectNodeMatrix_t *parent = node->parent;
    btlInitEffectTableWork_t *effect = &efcField47Work->objs[node->bufIndex];

    if (parent != NULL) {
        if (mode != 0 || !(parent->flags & 1)) {
            efcCalcNodeMatrix(parent, mode);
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
        fclSummonEffectMdlTable_t *table = efcField47Work;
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
INCLUDE_ASM(efcCalcNodeMatrix);
#endif

void efcCalcNodeMatrixArg0(btlEffectNodeMatrix_t *node)
{
    efcCalcNodeMatrix(node, 0);
}

INCLUDE_ASM(efcCalcNodeMatrixArgInit);
INCLUDE_ASM(efcCalcNodeMatrixArgProc);
INCLUDE_ASM(efcInitFieldSysUpdate);
INCLUDE_ASM(efcInitFieldSysProc);

#ifdef NON_MATCHING
/* 91 of 116 words differ: nonmatch 91: register assignment (target s2=v7 via seh, s1=a1; ours swapped) and store order differ; proto a5 s32 (no seh); draft is the Hex-Rays body against the header with no casts */
void efcInitFieldSys(efcSys_t *a1, u8 *a2, s16 a3, s32 a4, s32 a5)
{
    s32 v7;
    s32 *p_attr;
    u8 *p_table;
    evtInitAtexListWork_t *animData;
    btlEffectNodeMatrixArgB_t *p_scaleB;
    efcSlot_t *slot;
    s16 v15;
    efcRec44_t *v16;
    s32 v17;
    efcRec44_t *v18;
    s32 v19;
    efcRec44_t *v20;
    s32 v21;
    s32 result;

    v7 = a3;
    eflwPlayTimeaBranchEventClearValueSet();
    p_attr = efcFieldPool->slotWork;
    p_table = efcFieldPool->animBuf;
    animData = &efcFieldPool->animData;
    efcFieldSys = a1;
    p_scaleB = &efcFieldPool->resource;
    a1->pool = 1;
    a1->ptrC = p_scaleB;
    a1->ptrE = efcInitFieldSysBufB;
    a1->ptrF = efcInitFieldSysBuf;
    a1->alloc = efcCheckRunningSet;
    a1->initPoolsProcB = efcInitPoolsProcB;
    a1->checkRunningNopCB = efcCheckRunningNopC;
    a1->playSe = efcProjectToScreenPreNop;
    slot = a1->slot;
    a1->ptr = p_table;
    a1->animData = animData;
    a1->ptrD = p_attr;
    a1->heapTop = a2;
    a1->checkRunningNopD = efcCheckRunningNop;
    a1->checkRunningNopBB = efcCheckRunningNopB;
    a1->ret0 = efcCheckRunningRet0;
    a1->slotCount = v7;
    a1->slotList = a1->slot;
    a1->heapCur = a2;
    a1->checkRunningNop = efcCheckRunningNop;
    a1->checkRunningNopB = efcCheckRunningNop;
    a1->checkRunningNopC = efcCheckRunningNop;
    if (v7 > 0) {
        v15 = v7;
        do {
            v15--;
            slot->flags = 0;
            ++slot;
        } while (v15);
    }
    v16 = a1->rec[0];
    v17 = 16;
    do {
        --v17;
        v16->unit = -1;
        ++v16;
    } while (v17);
    a1->recEnd[0].unit = -1;
    v18 = a1->rec[1];
    v19 = 16;
    do {
        --v19;
        v18->unit = -1;
        ++v18;
    } while (v19);
    a1->recEnd[1].unit = -1;
    v20 = a1->rec[2];
    v21 = 16;
    do {
        --v21;
        v20->unit = -1;
        ++v20;
    } while (v21);
    result = a4 + (4 << a5);
    a1->recEnd[2].unit = -1;
    a1->ptrG[1] = (void *)result;
    a1->valueC = a5;
    a1->valueE = 0;
    a1->ptrG[0] = (void *)a4;
    a1->valueD = 0;
}
#else
INCLUDE_ASM(efcInitFieldSys);
#endif

INCLUDE_ASM(efcInitFieldSysBuild);

s32 efcStartFieldEffectProc(btlEffectNodeMatrixArgB_t *a1, btlCalcEffectNodeMatricesWorkC_t *a2, s16 a3, s16 a4, s32 *a5, s32 a6)
{
    s32 result;

    result = efcInitFieldSysBuild(a1, a2, a3, a4, a5, a6, 0, 1);
    return result;
}

s32 efcStartFieldEffectProcB(btlEffectNodeMatrixArgB_t *a1, btlCalcEffectNodeMatricesWorkC_t *a2, s16 a3, s16 a4, s32 *a5, s32 a6)
{
    return efcInitFieldSysBuild(a1, a2, a3, a4, a5, a6, 1, 0);
}

s32 efcStartFieldEffectProcC(btlEffectNodeMatrixArgB_t *a1, btlCalcEffectNodeMatricesWorkC_t *a2, s16 flags, s16 a4, s32 *a5, const char *a6)
{
    return efcInitFieldSysBuild(a1, a2, flags, a4, a5, (s32)a6, 0, 0);
}

INCLUDE_ASM(efcStartFieldEffectProcD);

#ifdef NON_MATCHING
/* slot scan block layout, register allocation and scheduling (110 words differ) */
efcSlot_t *efcStartFieldEffect(s32 index, s32 value, s32 state, u8 *status)
{
    s32 (*update)(efcSys_t *);
    efcFieldNode_t *oldTail, *newTail, *node;
    efcFieldList_t *pool;
    efcFieldList_t *buffers;
    efcFieldNode_t **tail;
    efcSlot_t *result;
    efcSys_t *sys;
    efcSlot_t *slots, *slot;
    s16 i;
    s32 count;
    s32 slotIndex;

    efcResetEmitters();
    update = efcFieldTable[index];
    pool = efcFieldPool;
    efcField04Emitter = -1;
    efcField05Emitter = -1;
    efcFieldSharedEmitter = -1;
    tail = &pool->tail;
    fldCmdFuncTable = -1;
    oldTail = *tail;
    newTail = evtPoolAlloc(1, &pool->free, sizeof(*oldTail));
    sys = efcFieldSys;
    node = pool->tail;
    oldTail->next = newTail;
    node = node->next;
    slots = sys->slotList;
    slot = slots;
    count = sys->slotCount;
    node->next = NULL;
    pool->tail = node;
    if (__builtin_expect(count <= 0, 0))
        goto empty;
    i = 0;
    if (slots->flags & 1) {
        efcSlot_t *next = slots + 1;
        efcSlot_t *test = next;
        do {
            ++i;
            slot = next;
            if (i == count)
                goto exhausted;
            ++next;
        } while (test++->flags & 1);
    }
initialize:
    slotIndex = i;
    slot->flags = 1;
    slot->frame = 0;
    slot->group = 2;
    slot->index = 0;
    memcpy(&slot->x, sys->ptrE, sizeof(slot->x));
    buffers = efcFieldPool;
    slot->valueB = &buffers->resource;
    slot->ptrC = buffers->slotWork;
    memcpy(&slot->attr, sys->ptrF, sizeof(slot->attr));
    node = *tail;
    result = &slots[slotIndex];
    node->value = value;
    slot->anim = buffers->animBuf;
    slot->valueD = update;
    slot->animData = &buffers->animData;
    node->slot = result;
    node->state = status;
    *status = 2;
    result->index = value;
    result->group = 2;
    pool->states[value] = state;
    return result;

empty:
    i = 0;
    if (count != 0)
        goto initialize;
exhausted:
    slotIndex = -1;
    node = *tail;
    result = slots + slotIndex;
    node->value = value;
    node->slot = result;
    node->state = status;
    *status = 2;
    result->index = value;
    result->group = 2;
    pool->states[value] = state;
    return result;
}
#else
INCLUDE_ASM(efcStartFieldEffect);
#endif

void efcFieldPoolInit(efcFieldBlock_t *block, s32 a2, s32 a3)
{
    efcFieldList_t *list = &block->list;
    efcSys_t *sys;
    fclSummonEffectMdlTable_t *field;
    efcFieldNode_t *freeList;
    u8 *heap;
    s32 i;
    s32 offset;

    efcFieldPool = list;
    freeList = evtPoolInit(block->nodes, sizeof(block->nodes), 16);
    sys = &block->sys;
    list->free = freeList;
    heap = ((efcFieldBlock_t *)((u8 *)efcFieldPool - __builtin_offsetof(efcFieldBlock_t, list)))->sysBuf;
    list->head = NULL;
    list->tail = (efcFieldNode_t *)list;
    efcInitFieldSys(sys, heap, 16, a2, a3);

    field = (fclSummonEffectMdlTable_t *)((u32)sys + (__builtin_offsetof(efcFieldBlock_t, field47) - __builtin_offsetof(efcFieldBlock_t, sys)));
    sys->valueD = 0;
    sys->valueE = 0;
    sys->checkRunningNop = efcProjectToScreen;
    sys->checkRunningNopB = efcProjectToScreen;
    sys->checkRunningNopC = efcProjectToScreen;
    sys->playSe = efcFieldStartLoadPreNop;
    sys->checkRunningNopD = efcProjectToScreen;
    field->objCount = 16;
    sys->checkRunningNopBB = efcFieldStartLoadPreNop;
    field->dataCount = 16;
    efcField47Work = field;
    field->nodeMatrices = (btlEffectNodeMatrix_t *)((u32)sys + (__builtin_offsetof(efcFieldBlock_t, field47Recs) - __builtin_offsetof(efcFieldBlock_t, sys)));
    sys->checkRunningNopCB = efcProjectToScreenNop;

    for (i = 0; i < 16; i++) {
        field->objs[i].flagsB = 0;
    }

    offset = 0;
    do {
        btlEffectNodeMatrix_t *node = efcFieldNodeAtOffset(offset, field);
        s32 *flags = &node->flags;
        *flags = 0;
        node->bufIndex = -1;
        node->value = -1;
    } while ((offset += (s32)sizeof(btlEffectNodeMatrix_t)) != (s32)sizeof(block->field47Recs));

    field->value = 0;
    efcFieldInitTransform(field->effectTransform.basis, &field->valueE, field->effectTransform.translation);
    field->flags = 4096;
    efcFieldInitTransform(field->baseTransform.basis, &field->valueI, field->baseTransform.translation);
    efcField47FuncTable = 4096;
    eflwPlayTimeaBranchEventClearValueSet();
    efcInitRecPool(&block->recPool, 8, 256, efcFieldStartLoadPreNopSet);
    efcInitWorkPool(&block->workPool, 64, 256, efcFieldStartLoadPreNopSet);
    efcFieldSys->pool |= 2;
}

INCLUDE_ASM(efcFieldPoolInitUpdate);
INCLUDE_ASM(efcFieldUpdateNodesProc);

#ifdef NON_MATCHING
/* Jump table remains in asm; redundant node scans, scheduling and register allocation differ (1328 words off; 1298 vs. 1335 words). */
btlEffectMatrixWord_t *efcFieldPoolInitRun(btlEffectMatrixWord_t *cmd, s16 index, s32 unused)
{
    fclSummonEffectMdlTable_t *work = efcField47Work;
    btlInitEffectTableWork_t *effect = &work->objs[index];
    u32 encoding = efcFieldScriptEncoding(effect);
    u32 command = cmd->word;
    btlEffectMatrixWord_t *args = cmd + 1;
    btlEffectNodeMatrix_t *nodes = work->nodeMatrices;
    s16 count = work->dataCount;
    btlEffectNodeMatrix_t *node;
    btlEffectNodeMatrix_t *scaleNode;
    btlInitEffectTableWork_t *linked;
    s16 id = command;
    u32 opcode;
    u32 options;

    if (encoding == 0) {
        options = (command >> 20) & 0xF;
        opcode = (command >> 16) & 0xF;
    } else if (encoding == 1) {
        options = command >> 24;
        opcode = (command >> 16) & 0xFF;
    } else {
        /* The script walker only calls this decoder for encodings 0 and 1. */
        return args;
    }

    linked = &work->objs[effect->effectNodeMatrixIndex];
    scaleNode = efcFieldFindNode(nodes, count, index, id);
    switch (opcode) {
    case 0:
        node = efcFieldFindNode(nodes, count, index, id);
        node->effectNodeMatricesValue = (node->effectNodeMatricesValue & args[0].word) | args[1].word;
        args = &cmd[3];
        break;
    case 1:
        node = efcFieldFindNode(nodes, count, index, id);
        if (options & 1) {
            if (options & 2) {
                node->nodeRotX += args[0].word;
                node->nodeRotY += args[1].word;
                node->nodeMatrixScaledValue += args[2].word;
                args += 3;
            }
            if (options & 4) {
                node->nodeMatrixScaledBufB = node->nodeMatrixScaledBufB * args[0].sHalf[0] / 4096;
                node->nodeMatrixScaledValueB = node->nodeMatrixScaledValueB * args[0].sHalf[1] / 4096;
                node->nodeMatrixScaledValueC = node->nodeMatrixScaledValueC * args[1].sHalf[0] / 4096;
                args += 2;
            }
            if (options & 8) {
                node->nodeMatrixScaledBufC += args[0].signedWord;
                node->nodeMatrixScaledValueE += args[1].signedWord;
                node->nodeMatrixScaledValueF += args[2].signedWord;
                args += 3;
            }
            node->nodeMatrixScaledBufC += node->effectNodeMatricesBuf;
            node->nodeMatrixScaledValueE += node->effectNodeMatricesValueB;
            node->nodeMatrixScaledValueF += node->effectNodeMatricesValueC;
            efcModelSetMatrix_0(node);
        } else {
            if (options & 2) {
                node->nodeRotX = args[0].word;
                node->nodeRotY = args[1].word;
                node->nodeMatrixScaledValue = args[2].word;
                args += 3;
            }
            if (options & 4) {
                node->nodeMatrixScaledBufB = args[0].sHalf[0];
                node->nodeMatrixScaledValueB = args[0].sHalf[1];
                node->nodeMatrixScaledValueC = args[1].sHalf[0];
                args += 2;
            }
            if (options & 8) {
                s32 x = args[0].signedWord;
                s32 y = args[1].signedWord;
                s32 z = args[2].signedWord;

                node->nodeMatrixScaledBufC = x;
                node->nodeMatrixScaledValueE = y;
                node->nodeMatrixScaledValueF = z;
                if (efcFieldScriptEncoding(&work->objs[opcode]) == 0) {
                    node->nodeMatrixScaledBufC = x / 128;
                    node->nodeMatrixScaledValueE = y / 128;
                    node->nodeMatrixScaledValueF = z / 128;
                }
                node->nodeMatrixScaledBufC += node->effectNodeMatricesBuf;
                node->nodeMatrixScaledValueE += node->effectNodeMatricesValueB;
                node->nodeMatrixScaledValueF += node->effectNodeMatricesValueC;
                args += 3;
            }
            if (options & 0xE) {
                efcModelSetMatrix_0(node);
            }
        }
        break;
    case 2: {
        u8 modelEncoding;
        union { s32 word; u16 half[2]; } clut;
        union { u32 word; u16 half[2]; } texture;

        node = efcFieldFindNode(nodes, count, index, id);
        clut.half[0] = (effect->flags & 0xF) << 6;
        clut.half[1] = ((effect->flags >> 4) & 1) << 8;
        texture.half[0] = (effect->effectNodeMatricesValue & 0x3F) << 4;
        texture.half[1] = ((u16)effect->effectNodeMatricesValue >> 6) & 0x1FF;
        modelEncoding = efcFieldScriptEncoding(effect);
        if (modelEncoding == 0) {
            s16 model = args[0].word - 1;

            node = efcFieldFindNode(nodes, efcField47Work->dataCount, index, id);
            node->sprObj = &efcField47Work->objs[index].effectNodeMatricesPtr->sprites[model];
            args++;
        } else if (modelEncoding == 1) {
            switch (node->drawType) {
            case 0:
                node = efcFieldFindNode(nodes, efcField47Work->dataCount, index, id);
                node->sprObj = &efcField47Work->objs[index].effectNodeMatricesPtr->sprites[args[0].sHalf[0]];
                break;
            case 2: {
                s16 sprite = sprObjCreate(&clut.word, &texture.word,
                                          effect->effectNodeSpriteFrames, effect->effectNodeSpriteData);
                sprObj_t *obj;

                node->spriteHandle = sprite;
                sprObjSetAnim(sprite, args[0].signedWord, 0);
                obj = &fldCharaSprPool->obj[sprite];
                obj->x = -128;
                obj->y = -128;
                break;
            }
            }
            args++;
        }
        break;
    }
    case 3:
        node = efcFieldFindNode(nodes, count, index, id);
        node->parent = efcFieldFindNode(nodes, count, index, args[0].sHalf[0]);
        args++;
        break;
    case 6:
        if (options & 2) {
            args = &cmd[4];
        }
        if (options & 4) {
            args++;
        }
        break;
    case 8:
        if (options == 0) {
            efcFieldPoolInitUpdate(index, id);
            break;
        }
        /* fall through */
    case 0x11:
        node = efcFieldFindNode(nodes, count, index, id);
        efcCalcNodeMatrixArgInit(index, id);
        node->value = -1;
        node->bufIndex = -1;
        effect->timer--;
        break;
    case 9:
    case 0xA:
        args = &cmd[3];
        break;
    case 0xB: {
        s32 scale = args[0].sHalf[0];

        node = efcFieldFindNode(nodes, count, index, id);
        if (scale < 0) {
            scale = 0;
        } else {
            scale = scale < 4096 ? scale : 4096;
        }
        node->scaleD = scale;
        args++;
        break;
    }
    case 0x10:
        efcFieldPoolInitUpdate(index, id);
        break;
    case 0x12:
        node = efcFieldFindNode(nodes, count, index, id);
        node->flags |= (u32)args[0].half[0] << 24;
        args++;
        switch (node->drawType) {
        case 3: {
            btlEffectNodeMatrix_t *target = efcFieldFindNode(nodes, count, index, id);
            btlEffectNodeMatrix_t *found = efcFieldFindNode(nodes, count, index, id);

            if (found != (btlEffectNodeMatrix_t *)-1) {
                target->effectNodeMatricesBufB = 0xFE;
                target->index = args[0].sHalf[0];
                target->effectNodeMatricesValueF = args[0].bytes[2];
                target->effectNodeMatricesValueG = args[1].half[0];
            }
            args = &cmd[4];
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
    case 0x16:
        scaleNode->scaleX = args[0].half[0];
        scaleNode->scaleY = args[0].half[1];
        scaleNode->scaleZ = args[1].half[0];
        args += 2;
        break;
    case 0x27:
        if (args[0].sBytes[1] == -1) {
            s16 child;
            btlInitEffectTableWork_t *entry;

            efcField47UpdateNodesValueB = effect->effectNodeMatricesValueE + args[0].sBytes[0];
            child = efcInitFieldSysBuild(effect->effectNodeMatricesPtr, effect->effectNodeMatricesPtrB,
                                         effect->flags, effect->effectNodeMatricesValue, NULL, 0, 0, 0);
            entry = &efcField47Work->objs[child];
            entry->effectNodeMatrixIndex = effect->effectNodeMatrixIndex;
            entry->flagsB = (entry->flagsB & ~0x180) | (effect->flagsB & 0x180);
            efcFieldUpdateNodesProc(index, args[1].sHalf[0], args[1].sHalf[1], child);
        }
        args = &cmd[3];
        break;
    case 0x28:
        if (args[0].sBytes[1] == -1) {
            s16 child;

            for (child = 0x1000; child != 0x1100; child++) {
                if (efcFieldFindNode(nodes, count, index, child) == (btlEffectNodeMatrix_t *)-1) {
                    break;
                }
            }
            efcFieldPoolInitUpdate(index, child);
            node = efcFieldFindNode(efcField47Work->nodeMatrices, efcField47Work->dataCount, index, child);
            node->flags |= 0x07000000;
            node->effectNodeMatricesBufB = args[0].bytes[3];
            node->indexHi = args[0].bytes[3];
            node->indexLo = args[0].bytes[0];
            node->effectNodeMatricesValueG = args[1].half[0];
            node->effectNodeMatricesValueH = args[1].half[1];
        }
        args = &cmd[3];
        break;
    case 0x2B: {
        u16 frame = args[0].half[0];
        u16 *repeat = &args[0].half[1];

        if (*repeat != 0) {
            btlCalcEffectNodeMatricesWorkC_t *file = effect->effectNodeMatricesPtrB;
            btlEffectMatrixWord_t *data;
            s32 i = 0;
            s32 entries;

            if (file->words[0].bytes[0] == 0x61) {
                data = efcFieldScriptBlock(file, effect->effectNodeMatricesValueE)->commands;
            } else {
                data = file->words;
            }
            effect->effectNodeMatricesBuf = data;
            entries = effect->field47Value;
            effect->effectNodeMatricesBuf = data += 3;
            for (; i < entries; i++) {
                while (data->signedWord != -1) {
                    effect->effectNodeMatricesBuf = ++data;
                }
                if (data[1].word == frame) {
                    break;
                }
                effect->effectNodeMatricesBuf = data += 2;
            }
            effect->effectNodesBuf = i - 1;
            if (i == entries) {
                effect->effectNodesBuf = -1;
                effect->effectNodeMatricesBuf = &efcFieldScriptBlock(file, effect->effectNodeMatricesValueE)->commands[3];
            }
            args = effect->effectNodeMatricesBuf;
            if (*repeat != 0xFFFF) {
                --*repeat;
            }
        } else {
            args++;
            effect->effectNodeMatricesBuf = args;
        }
        break;
    }
    case 0x30:
    case 0x33: {
        s32 origin[2];
        u16 color[3];
        u16 rect[6];
        u8 size;
        u8 option;
        s32 flags;

        node = efcFieldFindNode(nodes, count, index, id);
        efcCalcNodeMatrixArgInit(index, id);
        node->value = -1;
        node->bufIndex = -1;
        effect->timer--;
        efcFieldPoolInitUpdate(effect->effectNodeMatrixIndex, id);
        work = efcField47Work;
        linked->flagsB |= 0x400;
        node = efcFieldFindNode(work->nodeMatrices, work->dataCount, effect->effectNodeMatrixIndex, id);

        size = args[0].bytes[2];
        rect[0] = 128 - ((size * 2 + 8) >> 1) + ((effect->flags & 0xF) << 6);
        rect[1] = 248 - size * 2 + (((effect->flags >> 4) & 1) << 8);
        rect[2] = size;
        rect[3] = size;
        rect[4] = (effect->effectNodeMatricesValue & 0x3F) << 4;
        rect[5] = ((u16)effect->effectNodeMatricesValue >> 6) & 0x1FF;
        color[0] = args[4].bytes[3];
        color[1] = args[5].bytes[0];
        color[2] = args[5].bytes[1];
        origin[0] = work->valueB;
        origin[1] = work->valueC;
        node->flags |= 0x09000000;
        node->drawParams = args;
        option = args[4].bytes[0];
        flags = args[4].bytes[1] ? 0x130 : 0x120;
        if (option != 0) {
            flags |= 0x400 | efcField47Table[option - 1];
        }
        if (args[4].bytes[2] != 0) {
            flags |= 0x80;
        }
        node->effectHandle = btlEffectInitProc(origin, color, rect, &node->matrix, flags);
        args += 6;
        break;
    }
    }
    return args;
}
#else
INCLUDE_ASM(efcFieldPoolInitRun);
#endif

INCLUDE_ASM(efcFieldUpdateNodesProcB);

#ifdef NON_MATCHING
/* Node scan and particle-loop layout/register scheduling (551 positional words differ; 553 vs 566 words) */
void efcField47UpdateNodes(void)
{
    fclSummonEffectMdlTable_t *work = efcField47Work;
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
    updates = efcFieldUpdateNodesProcB();
    work = efcField47Work;
    for (node = work->nodeMatrices, i = 0; i < work->dataCount; i++, node++, work = efcField47Work) {
        s16 owner = node->bufIndex;
        if (owner == -1 || node->value == -1)
            continue;
        effect = &work->objs[owner];
        if (efcFieldScriptEncoding(effect) != 1)
            continue;
        if (effect->effectNodesBuf >= effect->field47Value)
            continue;
        if (node->drawType == 3) {
            btlEffectNodeMatrix_t *source;
            efcField47UpdateNodesWorkB_t *params;
            s16 n, key = node->index;
            s16 nodeCount = work->dataCount;
            u8 *delay = &node->effectNodeMatricesBufB;
            MATRIX *transform;
            s32 particle;

            source = efcFieldFindNode(work->nodeMatrices, nodeCount, effect->effectNodeMatrixIndex, key);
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
            efcCalcNodeMatrix(node, 1);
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
                s32 size = ((minSize > 0 ? minSize : 0) + randomSize) * efcField47FuncTable >> 12;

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
            *delay = params->value;
        } else if (node->drawType == 7) {
            if (++node->effectNodeMatricesBufB > node->indexHi) {
                btlInitEffectTableWork_t *entry;
                s16 child;

                efcField47UpdateNodesValueB = effect->effectNodeMatricesValueE + node->indexLo;
                child = efcInitFieldSysBuild(effect->effectNodeMatricesPtr, effect->effectNodeMatricesPtrB,
                                             effect->flags, effect->effectNodeMatricesValue, NULL, 0, 0, 0);
                entry = &efcField47Work->objs[child];
                entry->flagsB = (entry->flagsB & ~0x180) | (effect->flagsB & 0x180);
                efcFieldUpdateNodesProc(node->bufIndex, node->effectNodeMatricesValueG, node->effectNodeMatricesValueH,
                                       child);
                node->effectNodeMatricesBufB = 0;
            }
        }
    }

    effects = work->objs;
    count = work->objCount;
    for (effect = effects, i = 0; i < count; i++, effect++) {
        s32 flags = effect->flagsB;
        if ((flags & 1) && effect->effectNodeMatricesPtrB != NULL && !(flags & 4))
            effects[(s16)i].flagsB |= 6;
    }
    updates += efcFieldUpdateNodesProcB();
    work = efcField47Work;
    for (effect = work->objs, i = 0; i < work->objCount; effect++, i++, work = efcField47Work) {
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
            btlEffectNodeMatrix_t *owned = efcFieldFindNode(efcField47Work->nodeMatrices, efcField47Work->dataCount,
                                                            index, -1);
            if (owned == (btlEffectNodeMatrix_t *)-1)
                break;
            efcInitFieldSysUpdate(index, owned->value);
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
INCLUDE_ASM(efcField47UpdateNodes);
#endif

#ifdef NON_MATCHING
/* 1510 words differ: jump table remains in asm; stack spills, register allocation and scheduling differ (1547 vs. 1528 words). */
void efcField47Draw(s32 *layerOverride, s32 drawArg, void *packets, s32 projMode)
{
    fclSummonEffectMdlTable_t *table = efcField47Work;
    btlEffectNodeMatrix_t *node = table->nodeMatrices;
    union {
        s32 clip;
        u32 depth;
    } front, back;
    SVECTOR vertex __attribute__((aligned(4)));
    s32 z0, z1, z2;
    u32 z3;
    union {
        MATRIX matrix;
        struct { u32 rotation[5]; s32 translation[3]; };
    } identity;
    MATRIX view, camera;
    s32 h;
    s32 i;

    btlProjMode = projMode;
    h = gteGetH();
    view = *btlGetViewMatrix();
    gte_SetRotMatrix(&view);
    gte_SetTransMatrix(&view);
    efcField47UpdateNodes();
    identity.rotation[0] = 4096;
    identity.rotation[1] = 0;
    identity.rotation[2] = 4096;
    identity.rotation[3] = 0;
    identity.rotation[4] = 4096;
    identity.translation[0] = 0;
    identity.translation[1] = 0;
    identity.translation[2] = 0;
    view = *btlGetViewMatrix();
    PushMatrix();

    for (i = 0, table = efcField47Work; i < table->dataCount; i++, node++, table = efcField47Work) {
        btlInitEffectTableWork_t *effect;
        s32 flags, scale;
        s32 r, g, b;

        if (node->bufIndex == -1) {
            continue;
        }
        effect = &table->objs[node->bufIndex];
        flags = effect->flagsB;
        if (!(flags & 1)) {
            continue;
        }
        if (!(flags & 2)) {
            continue;
        }
        if (effect->effectNodesBuf < 2) {
            continue;
        }
        scale = effect->scale;
        if (node->drawType == 3 || node->drawType == 0x2F) {
            continue;
        }
        efcCalcNodeMatrix(node, 0);
        if (node->sprObj == (btlSprObj_t *)-1) {
            continue;
        }

        view = *btlGetViewMatrix();
        camera = (effect->flagsB & 0x10) ? identity.matrix : view;
        efcField47DrawValueE = node->matrix;
        gte_SetRotMatrix(&camera);
        gte_SetTransMatrix(&camera);
        scale = (scale * (s16)node->scaleD) >> 12;
        b = ((s16)node->scaleZ * scale) >> 12;
        r = ((s16)node->scaleX * scale) >> 12;
        g = ((s16)node->scaleY * scale) >> 12;

        if (node->drawType == 2) {
            sprObj_t *sprite = &fldCharaSprPool->obj[node->spriteIndex];
            s32 prio;
            s16 size;

            vertex = efcField47DrawValueD[0];
            gte_ldv0(&vertex);
            gte_rtps();
            gte_stsxy(&sprite->x);
            gte_stsz(&front.depth);
            prio = efcField47DrawFuncs[(effect->flagsB >> 7) & 3](front.depth, drawArg);
            sprite->colorR = (r * 255) >> 12;
            sprite->colorG = (g * 255) >> 12;
            sprite->colorB = (b * 255) >> 12;
            size = (((h << 12) / front.clip) * node->nodeMatrixScaledBufB) >> 12;
            sprite->prio = prio;
            sprite->scale = (size * efcField47FuncTable) >> 12;
            if (effect->flagsB & 0x4000) {
                sprite->flags |= 8;
            } else {
                sprite->flags &= ~8;
            }
        } else if (node->drawType == 5) {
            efcField47DrawValueF[0] = (r * 255) >> 12;
            efcField47DrawValueF[1] = (g * 255) >> 12;
            efcField47DrawValueF[2] = (b * 255) >> 12;
        } else if (node->drawType == 0) {
            btlSprObj_t *model = node->sprObj;
            btlEffectPackedPrims_t *prim = model->commands;
            u32 count = model->commandCount;
            u32 j;

            for (j = 0; j < count; j++) {
                switch (prim->header.code & ~2) {
                case 0x20:
                    prim = (void *)(&prim->f3 + 1);
                    break;
                case 0x30:
                    prim = (void *)(&prim->ft3 + 1);
                    break;
                case 0x34:
                case 0x39:
                    prim = (void *)(&prim->g4 + 1);
                    break;
                case 0x25: {
                    efcField47DrawWork_t *setup = &btlGetScratchBuf(0)->f89d4ab8;
                    efcField47DrawWork_t *work;
                    btlEffectPackedFT3_t *src;
                    SVECTOR *vertices;
                    s32 n, k;
                    POLY_FT3 *dst, *p;

                    efcField47SetupDraw(setup, model, prim, effect, node, r, g, b, layerOverride, drawArg, packets);
                    work = &btlGetScratchBuf(0)->f89d4ab8;
                    src = &work->ptrB->flatTriangle;
                    vertices = work->value;
                    n = src->header.count;
                    dst = work->ptr;
                    p = &btlGetScratchBuf(0)->f89d4ab8.ft3;
                    for (k = 0; k < n; k++, src++) {
                        s32 layer;
                        u32 color;
                        drawCmd_t *cmd;

                        efcField47ProjectTri(work, vertices, src->index);
                        memcpy(&p->u0, &src->uv[0], sizeof(src->uv[0]));
                        memcpy(&p->u1, &src->uv[1], sizeof(src->uv[1]));
                        memcpy(&p->u2, &src->uv[2], sizeof(src->uv[2]));
                        p->r0 = (src->rgb.r * work->tintR) >> 12;
                        p->g0 = (src->rgb.g * work->tintG) >> 12;
                        p->b0 = (src->rgb.b * work->tintB) >> 12;
                        gte_stsxy3_ft3(p);
                        gte_stsz(&back.depth);
                        gte_stsz3(&z0, &z1, &z2);
                        gte_nclip();
                        p->tpage = src->uv[1].page;
                        p->clut = src->uv[0].page;
                        gte_stopz(&front.clip);
                        if (work->valueM && front.clip >= 0) {
                            continue;
                        }
                        p->code = (src->header.code & 2) | 0x24;
                        p->tag = 0x07000000;
                        *dst = *p;
                        work->func(back.depth, work->funcArg);
                        layer = btlGetProjMode() == 2 ? z0 + 0x100 : z0 / 4 + 0x100;
                        layer = efcField47AdjustLayer(layer);
                        color = btlBgInitNopIdCalc(dst->r0, dst->g0, dst->b0, 0xFF);
                        if (*work->ptrC != 0) {
                            layer = *work->ptrC;
                        }
                        cmd = drawCmdAlloc(layer);
                        cmd->layer = layer;
                        cmd->color = color;
                        cmd->vertex_count = 3;
                        cmd->tv[0].u = dst->u0;
                        cmd->tv[0].v = dst->v0;
                        cmd->tv[1].u = dst->u1;
                        cmd->tv[1].v = dst->v1;
                        cmd->tv[2].u = dst->u2;
                        cmd->tv[2].v = dst->v2;
                        efcField47SetTexture(cmd, &dst->tpage, &dst->code);
                        cmd->tv[0].x = dst->x0;
                        cmd->tv[0].y = dst->y0;
                        cmd->tv[1].x = dst->x1;
                        cmd->tv[1].y = dst->y1;
                        cmd->tv[2].x = dst->x2;
                        cmd->tv[2].y = dst->y2;
                        dst++;
                    }
                    work->valueH = k;
                    work->ptrB = (void *)src;
                    work->ptr = dst;
                    j += setup->valueH - 1;
                    prim = setup->ptrB;
                    count = model->commandCount;
                    break;
                }
                case 0x2D: {
                    efcField47DrawWork_t *setup = &btlGetScratchBuf(0)->f89d4ab8;
                    efcField47DrawWork_t *work;
                    btlEffectPackedFT4_t *src;
                    SVECTOR *vertices;
                    s32 n, k;
                    POLY_FT4 *dst, *p;

                    efcField47SetupDraw(setup, model, prim, effect, node, r, g, b, layerOverride, drawArg, packets);
                    setup->uvOffsetU = effect->polyOptions[0];
                    setup->uvOffsetV = effect->polyOptions[1];
                    work = &btlGetScratchBuf(0)->f89d4ab8;
                    src = &work->ptrB->ft4;
                    vertices = work->value;
                    n = src->header.count;
                    dst = work->ptr;
                    p = &btlGetScratchBuf(0)->f89d4ab8.ft4;
                    for (k = 0; k < n; k++, src++) {
                        s32 layer;
                        u32 color;
                        drawCmd_t *cmd;

                        efcField47ProjectTri(work, vertices, src->index);
                        p->u0 = src->uv[0].u + (u8)work->uvOffsetU;
                        p->v0 = src->uv[0].v + (u8)work->uvOffsetV;
                        p->u1 = src->uv[1].u + (u8)work->uvOffsetU;
                        p->v1 = src->uv[1].v + (u8)work->uvOffsetV;
                        p->u2 = src->uv[2].u + (u8)work->uvOffsetU;
                        p->v2 = src->uv[2].v + (u8)work->uvOffsetV;
                        p->r0 = (src->rgb.r * work->tintR) >> 12;
                        p->g0 = (src->rgb.g * work->tintG) >> 12;
                        p->b0 = (src->rgb.b * work->tintB) >> 12;
                        gte_stsxy3_ft4(p);
                        gte_stsz(&front.depth);
                        gte_stsz3(&z0, &z1, &z2);
                        gte_nclip();
                        p->tpage = src->uv[1].page;
                        p->clut = src->uv[0].page;
                        gte_stopz(&back.clip);
                        if (work->valueM && back.clip >= 0) {
                            continue;
                        }
                        gte_ldv0(&vertices[src->index[3]]);
                        efcModelSetMatrixProc(&gteV0.vx, work->matrix);
                        if (btlGetProjMode() == 2) {
                            gteRtpsMap();
                        } else {
                            gte_rtps();
                        }
                        p->u3 = src->uv[3].u + (u8)work->uvOffsetU;
                        p->v3 = src->uv[3].v + (u8)work->uvOffsetV;
                        p->code = (src->header.code & 2) | 0x2C;
                        gte_stsxy(&p->x3);
                        gte_stsz(&z3);
                        p->tag = 0x09000000;
                        *dst = *p;
                        work->func(front.depth, work->funcArg);
                        if (btlGetProjMode() == 2) {
                            layer = (z0 + z1 + z2 + (s32)z3) / 4 + 0x100;
                        } else {
                            layer = z0 / 4 + 0x100;
                        }
                        layer = efcField47AdjustLayer(layer);
                        color = btlBgInitNopIdCalc(dst->r0, dst->g0, dst->b0, 0xFF);
                        if (*work->ptrC != 0) {
                            layer = *work->ptrC;
                        }
                        cmd = drawCmdAlloc(layer);
                        cmd->layer = layer;
                        cmd->color = color;
                        cmd->tv[0].u = dst->u0;
                        cmd->tv[0].v = dst->v0;
                        cmd->tv[1].u = dst->u1;
                        cmd->tv[1].v = dst->v1;
                        cmd->tv[2].u = dst->u2;
                        cmd->tv[2].v = dst->v2;
                        cmd->tv[3].u = dst->u3;
                        cmd->tv[3].v = dst->v3;
                        efcField47SetTexture(cmd, &dst->tpage, &dst->code);
                        cmd->tv[0].x = dst->x0;
                        cmd->tv[0].y = dst->y0;
                        cmd->tv[1].x = dst->x1;
                        cmd->tv[1].y = dst->y1;
                        cmd->tv[2].x = dst->x2;
                        cmd->tv[2].y = dst->y2;
                        cmd->tv[3].x = dst->x3;
                        cmd->tv[3].y = dst->y3;
                        dst++;
                    }
                    work->valueH = k;
                    work->ptrB = (void *)src;
                    work->ptr = dst;
                    j += setup->valueH - 1;
                    prim = setup->ptrB;
                    count = model->commandCount;
                    break;
                }
                case 0x35: {
                    efcField47DrawWork_t *setup = &btlGetScratchBuf(0)->f89d4ab8;
                    efcField47DrawWork_t *work;
                    btlEffectPackedGT3_t *src;
                    SVECTOR *vertices;
                    s32 n, k;
                    POLY_GT3 *dst, *p;

                    efcField47SetupDraw(setup, model, prim, effect, node, r, g, b, layerOverride, drawArg, packets);
                    work = &btlGetScratchBuf(0)->f89d4ab8;
                    src = &work->ptrB->gt3;
                    vertices = work->value;
                    n = src->header.count;
                    dst = work->ptr;
                    p = &btlGetScratchBuf(0)->f89d4ab8.gt3;
                    for (k = 0; k < n; k++, src++) {
                        s32 layer;
                        u32 color;
                        drawCmd_t *cmd;

                        efcField47ProjectTri(work, vertices, src->index);
                        memcpy(&p->u0, &src->uv[0], sizeof(src->uv[0]));
                        memcpy(&p->u1, &src->uv[1], sizeof(src->uv[1]));
                        memcpy(&p->u2, &src->uv[2], sizeof(src->uv[2]));
                        p->r0 = (src->rgb[0].r * work->tintR) >> 12;
                        p->g0 = (src->rgb[0].g * work->tintG) >> 12;
                        p->b0 = (src->rgb[0].b * work->tintB) >> 12;
                        p->r1 = (src->rgb[1].r * work->tintR) >> 12;
                        p->g1 = (src->rgb[1].g * work->tintG) >> 12;
                        p->b1 = (src->rgb[1].b * work->tintB) >> 12;
                        gte_stsxy3_gt3(p);
                        gte_stsz(&back.depth);
                        gte_nclip();
                        p->r2 = (src->rgb[2].r * work->tintR) >> 12;
                        p->g2 = (src->rgb[2].g * work->tintG) >> 12;
                        p->b2 = (src->rgb[2].b * work->tintB) >> 12;
                        gte_stopz(&front.clip);
                        if (work->valueM && front.clip < 0) {
                            continue;
                        }
                        p->tag = 0x09000000;
                        p->tpage = src->uv[1].page;
                        p->clut = src->uv[0].page;
                        p->code = (src->header.code & 2) | 0x34;
                        *dst = *p;
                        layer = btlGetProjMode() == 2 ? back.clip + 0x100 : back.clip / 4 + 0x100;
                        color = btlBgInitNopIdCalc(dst->r0, dst->g0, dst->b0, 0xFF);
                        if (*work->ptrC != 0) {
                            layer = *work->ptrC;
                        }
                        cmd = drawCmdAlloc(layer);
                        cmd->vertex_count = 3;
                        cmd->layer = layer;
                        cmd->color = color;
                        cmd->flags = 1;
                        cmd->vtx.tcv[0].u = dst->u0;
                        cmd->vtx.tcv[0].v = dst->v0;
                        cmd->vtx.tcv[1].u = dst->u1;
                        cmd->vtx.tcv[1].v = dst->v1;
                        cmd->vtx.tcv[2].u = dst->u2;
                        cmd->vtx.tcv[2].v = dst->v2;
                        efcField47SetTexture(cmd, &dst->tpage, &dst->code);
                        cmd->vtx.tcv[0].x = dst->x0;
                        cmd->vtx.tcv[0].y = dst->y0;
                        cmd->vtx.tcv[1].x = dst->x1;
                        cmd->vtx.tcv[1].y = dst->y1;
                        cmd->vtx.tcv[2].x = dst->x2;
                        cmd->vtx.tcv[2].y = dst->y2;
                        cmd->vtx.tcv[0].color = efcField47VertexColor(dst->r0, dst->g0, dst->b0);
                        cmd->vtx.tcv[1].color = efcField47VertexColor(dst->r1, dst->g1, dst->b1);
                        cmd->vtx.tcv[2].color = efcField47VertexColor(dst->r2, dst->g2, dst->b2);
                        dst++;
                    }
                    work->valueH = k;
                    work->ptrB = (void *)src;
                    work->ptr = dst;
                    j += setup->valueH - 1;
                    prim = setup->ptrB;
                    count = model->commandCount;
                    break;
                }
                case 0x3C: {
                    efcField47DrawWork_t *setup = &btlGetScratchBuf(0)->f89d4ab8;
                    efcField47DrawWork_t *work;
                    btlEffectPackedPrims_t *src;
                    void *dst;

                    efcField47SetupDraw(setup, model, prim, effect, node, r, g, b, layerOverride, drawArg, packets);
                    work = &btlGetScratchBuf(0)->f89d4ab8;
                    src = work->ptrB;
                    dst = work->ptr;
                    btlGetScratchBuf(0);
                    work->valueH = 0;
                    work->ptrB = src;
                    work->ptr = dst;
                    j += setup->valueH - 1;
                    prim = setup->ptrB;
                    count = model->commandCount;
                    break;
                }
                case 0x3D: {
                    efcField47DrawWork_t *setup = &btlGetScratchBuf(0)->f89d4ab8;

                    efcField47SetupDraw(setup, model, prim, effect, node, r, g, b, layerOverride, drawArg, packets);
                    efcField47DrawPrims();
                    j += setup->valueH - 1;
                    prim = setup->ptrB;
                    count = model->commandCount;
                    break;
                }
                }
            }
        }
    }
    PopMatrix();
    view = *btlGetViewMatrix();
    gte_SetRotMatrix(&view);
    gte_SetTransMatrix(&view);
}
#else
INCLUDE_ASM(efcField47Draw);
#endif

#ifdef NON_MATCHING
/* 5 aligned edits: register copies and null-guard scheduling in field-list traversal */
void efcUpdateFieldSys(s32 flags)
{
    efcFieldList_t *pool = efcFieldPool;
    efcSys_t *sys = efcFieldSys;
    efcSys_t *active;
    void *prev = pool;
    efcFieldNode_t *cur = pool->head;
    MATRIX matrix;
    s32 count;
    s32 i;
    efcSlot_t *slot;
    char *buf;

    mapLoadTexPagesNopC();
    if (cur != NULL) {
        do {
            if (cur->slot->flags == 0 && !efcCheckPoolBusy()) {
                *cur->state = 3;
                evtPoolFree(&cur, &pool->tail, &pool->free, prev, sizeof(*cur));
            }
            prev = cur;
            cur = cur->next;
        } while (cur != NULL);
    }
    if (pool->head == NULL) {
        return;
    }
    PushMatrix();
    btlSetProjMode(2);
    active = efcFieldSys;
    slot = active->slotList;
    if (active->pool & 2) {
        count = 0;
        for (i = 0; i < active->slotCount; i++, slot++) {
            if (slot->flags & 1) {
                active->slotCur = slot;
                if (slot->valueD(active) == 1) {
                    count++;
                    slot->frame = slot->frame + 1;
                    if (slot->frame >= 30001) {
                        slot->frame = 1;
                    }
                } else {
                    slot->flags = 0;
                }
            }
            active = efcFieldSys;
        }
        ReadRotMatrix(&matrix);
        efcRecPoolInitInit(flags, &matrix);
        btlInitEffectPoolsDraw(flags, &matrix);
        if (count == 0) {
            efcFieldSys->heapCur = efcFieldSys->heapTop;
        }
    }
    buf = sysMemZalloc(0x4000);
    efcField47Draw(sys->ptrG[flags], 10, buf, 2);
    sysMemFree(buf);
    PopMatrix();
}
#else
INCLUDE_ASM(efcUpdateFieldSys);
#endif
