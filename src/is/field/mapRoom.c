#include "common.h"
#include "dungeon/cmbMap.h"
#include "field/fldMain.h"
#include "field/mapRoom.h"
#include "gte/gteMatrix.h"
#include "lib/sceGu/sceGuSetCallback2.h"
#include "lib/sceVfpu/sceVfpu.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"

INCLUDE_ASM(casSlotDrawNumber);
INCLUDE_ASM(casDrawCoinPanels);
INCLUDE_ASM(casSlotDrawPayoutTable);
INCLUDE_ASM(casSlotDraw);
INCLUDE_ASM(casSlotDrawCallback);
INCLUDE_ASM(casSlotRollSpin);
INCLUDE_ASM(casSlotMainLoop);
INCLUDE_ASM(casSlotMain);
INCLUDE_ASM(casHelpFree);
INCLUDE_ASM(casHelpInit);
INCLUDE_ASM(casHelpDraw);
INCLUDE_ASM(casHelpUpdate);
INCLUDE_ASM(casHelpUpdateNopProc);

void casHelpUpdateNop(void)
{
}

void mapLoadTexPagesPreNop(void)
{
}

#ifdef NON_MATCHING
/* 11 of 11 words differ: error/nonmatch: view center and eye are float[3] vectors in retail (one base, +4/+8); header has separate floats and lacks D_08CECCF0 (header_gaps.tsv) */
float *mapSetViewEye(float a1, float a2, float a3)
{
  float *result;
  result = mapViewEyeX;
  mapViewEyeX[0] = a1;
  mapViewEyeX[1] = a2;
  if (mapViewCenter[2] != a3)
    mapViewEyeX[2] = a3;
  return result;
}
#else
INCLUDE_ASM(mapSetViewEye);
#endif

#ifdef NON_MATCHING
/* 11 of 11 words differ: error/nonmatch: view center and eye are float[3] vectors in retail (one base, +4/+8); header has separate floats and lacks D_08CECCF0 (header_gaps.tsv) */
void mapSetViewCenter(float f1, float f2, float f3)
{
    mapViewCenter[0] = f1;
    mapViewCenter[1] = f2;
    if (mapViewEyeX[2] != f3) {
        mapViewCenter[2] = f3;
    }
}
#else
INCLUDE_ASM(mapSetViewCenter);
#endif

INCLUDE_ASM(mapGetViewEyeSet);

#ifdef NON_MATCHING
/* 9 of 10 words differ: error/nonmatch: view center and eye are float[3] vectors in retail (one base, +4/+8); header has separate floats and lacks D_08CECCF0 (header_gaps.tsv) */
void mapGetViewEye(float *a1)
{
    float v1 = mapViewEyeX[2];
    float v2 = mapViewEyeX[1];

    *a1 = mapViewEyeX[0];
    a1[1] = v2;
    a1[2] = v1;
}
#else
INCLUDE_ASM(mapGetViewEye);
#endif

INCLUDE_ASM(mapGetViewCenter);

void mapMoveViewEye(float f1, float f2, float f3)
{
    float z = mapViewEyeX[2];

    mapViewEyeX[0] += f1;
    mapViewEyeX[1] += f2;
    if (z + f3 != mapViewCenter[2]) {
        mapViewEyeX[2] = z + f3;
    } else {
        mapViewEyeX[2] = z + f3 * D_08C127F4;
    }
}

void mapMoveViewCenter(float f1, float f2, float f3)
{
    mapViewCenter[0] += f1;
    mapViewCenter[1] += f2;
    if (mapViewCenter[2] + f3 != mapViewEyeX[2]) {
        mapViewCenter[2] += f3;
    } else {
        mapViewCenter[2] += f3 * D_08C127F8;
    }
}

INCLUDE_ASM(casHelpUpdateRetGet);
INCLUDE_ASM(casHelpUpdateRetSet);

s32 casHelpUpdateRet0(void)
{
    return 0;
}

INCLUDE_ASM(casHelpUpdateRetCalc);

void casHelpUpdateNopB(void)
{
}

void casHelpUpdateNopC(void)
{
}

INCLUDE_ASM(casHelpUpdateNopCDraw);
INCLUDE_ASM(casHelpUpdateNopCDrawB);
INCLUDE_ASM(mapInitViewProc);
INCLUDE_ASM(mapInitViewSet);

#ifdef NON_MATCHING
/* 40 of 40 words differ: retail copies vec3 constants from rodata literal tables (lit_InitFuncIs088c8b70_*) and compares via c.eq.s; ours uses mtc1 zero; likely vec3 struct assigns, not tried */
void mapInitView(void)
{
    f32 center_z;
    sysFloatPair_t pair;

    mapViewEyeX[0] = 0.0f;
    mapViewEyeX[1] = 0.0f;
    if (mapViewCenter[2] == 0.0f) {
        center_z = mapViewEyeX[2];
    } else {
        center_z = 0.0f;
        mapViewEyeX[2] = 0.0f;
    }
    mapViewCenter[0] = 0.0f;
    mapViewCenter[1] = 0.0f;
    if (center_z != 1.0f) {
        mapViewCenter[2] = 1.0f;
    }
    pair.d = 0.0078125;
    mapInitViewValueB[0] = 0.0f;
    mapInitViewValueB[1] = pair.v.x;
    mapInitViewValueB[2] = pair.v.y;
}
#else
INCLUDE_ASM(mapInitView);
#endif

u8 *casHelpUpdateNopDCalc(s32 index)
{
    u8 *v2[3];

    v2[0] = &mapPrimWork->pad_64[20];
    v2[1] = &mapPrimWork->pad_64[52];
    v2[2] = &mapPrimWork->pad_64[8244];
    return v2[index];
}

void casHelpUpdateNopD(void)
{
}

INCLUDE_ASM(casHelpUpdateNopDSet);

void casHelpUpdateNopE(void)
{
}

void casHelpUpdateNopF(void)
{
}

#ifdef NON_MATCHING
/* 3 of 84 words differ: 3 register-only (addu operand order, bnel order); for loop form; header gap: raw offsets into mapLoadTexPagesWork_t (entries of 2 words), sysCreateGimAlloc a1/a4 pointer types */
void mapLoadTexPages(mapLoadTexPagesWork_t *a1)
{
    s32 *entry;
    s32 n;
    s32 count;
    s16 *tex;
    u16 *gim;
    s32 slot;
    s32 page;
    size_t size[4];

    entry = &a1->buf;
    fldClearTexPages();
    count = a1->value / 2;
    for (n = 0; n < count; n++) {
        tex = (s16 *)(entry[1] + (char *)a1);
        gim = (u16 *)sysCreateGimAlloc((s32)(tex + 4), 2 * tex[2], tex[3],
                                       (u16 *)(8 + entry[0] + (char *)a1),
                                       *(s16 *)((char *)a1 + 4 + entry[0]),
                                       *(s16 *)((char *)a1 + 6 + entry[0]), size);
        slot = drawFindFreePictureSlot();
        page = 16 * (tex[1] / 256) + tex[0] / 64;
        drawLoadPicture(slot, gim, size[0]);
        fldSetTexPage(slot, page, tex[0], tex[1]);
        entry += 2;
        sysMemFree(gim);
    }
}
#else
INCLUDE_ASM(mapLoadTexPages);
#endif

void mapLoadTexPagesNop(void)
{
}

void mapAllocPrimPreNop(void)
{
}

#ifdef NON_MATCHING
/* 103 of 103 words differ: header gap: mapPrimWork_t is fldPrimList_t[6] (3 groups of 2, 0x14 each), buf/valueD are pointers; draft uses casts; untuned, all words differ from frame/regs */
void mapInitPrimWork(mapPrimWork_t *a1)
{
    fldPrimList_t *list;
    fldPrimList_t *end;
    u8 *buf;

    mapPrimWork = a1;
    a1->valueN = 2;
    a1->flags = 0;
    buf = &a1->pad_64[20];
    for (list = (fldPrimList_t *)a1, end = list + 2; list != end; list++) {
        list->buf = (s32)buf;
        list->valueD = (s32)(buf + 12);
        list->value = 2;
        list->valueC = 0;
        list->valueB = 0;
        fldSetPrimPtrNopV(0, 0, a1);
        buf += 16;
    }
    buf = &a1->pad_64[52];
    a1->valueK = ((fldPrimList_t *)a1)[a1->flags].buf;
    for (list = (fldPrimList_t *)&mapPrimWork->bufB, end = list + 2; list != end; list++) {
        list->buf = (s32)buf;
        list->valueD = (s32)(buf + 4092);
        list->value = 10;
        list->valueC = 0;
        list->valueB = 0;
        fldSetPrimPtrNopV(0, 0, (mapPrimWork_t *)&mapPrimWork->bufB);
        buf += 4096;
    }
    buf = &a1->pad_64[8244];
    mapPrimWork->valueL = ((fldPrimList_t *)&mapPrimWork->bufB)[mapPrimWork->flags].buf;
    for (list = (fldPrimList_t *)&mapPrimWork->bufD, end = list + 2; list != end; list++) {
        list->buf = (s32)buf;
        list->valueD = (s32)(buf + 28);
        list->value = 3;
        list->valueC = 0;
        list->valueB = 0;
        fldSetPrimPtrNopV(0, 0, (mapPrimWork_t *)&mapPrimWork->bufD);
        buf += 32;
    }
    mapPrimWork->valueM = ((fldPrimList_t *)&mapPrimWork->bufD)[mapPrimWork->flags].buf;
}
#else
INCLUDE_ASM(mapInitPrimWork);
#endif

INCLUDE_ASM(mapInitModelWorkProc);

void mapLoadTexPagesNopB(void)
{
}

void mapLoadTexPagesNopC(void)
{
}

s32 mapLoadTexPagesRet0(void)
{
    return 0;
}

#ifdef NON_MATCHING
/* 28 of 29 words differ: retail uses li/mtlo/madd for *0xAC, ours sll chain; no C shape */
void *mapAllocPrim(s32 *id)
{
    s32 n;
    drawCmd_t *cmd;

    n = mapPrimPoolNext;
    if (n >= (u32)mapPrimPoolSize) {
        *id = 0;
        return NULL;
    }
    *id = n | 0x8000;
    mapPrimPoolNext = n + 1;
    cmd = &mapPrimPool[n];
    cmd->vertex_count = 4;
    cmd->blend_dst = 3;
    cmd->blend_src = 2;
    cmd->blend_op = 0;
    return cmd;
}
#else
INCLUDE_ASM(mapAllocPrim);
#endif

INCLUDE_ASM(mapInitModelWorkGet);
INCLUDE_ASM(mapInitModelWork);

void mapInitModelWorkNop(void)
{
}

void mapMakeRotMatrixPreNop(void)
{
}

#ifdef NON_MATCHING
/* 38 of 92 words differ: retail multiplies a3 and rot by -360 with li/mult, ours synthesizes shifts (tried a*-360, -(a*360)); also 5 float literal relocs (lit_F*_08c127fc..08, header_gaps) */
void mapMakeRotMatrix(s32 m, s32 rot, s32 a3, float *a4, s32 a5)
{
    ScePspFMatrix4 mat;
    f32 x;
    f32 y;
    f32 z;

    x = m * 360;
    z = -(a3 * 360);
    y = -(rot * 360);
    if (x != 0.0f)
        x = x * 0.00024414062f;
    x = x * 3.1415927f / 180.0f;
    if (y != 0.0f)
        y = y * 0.00024414062f;
    y = y * 3.1415927f / 180.0f;
    if (z != 0.0f)
        z = z * 0.00024414062f;
    a4[1] = y;
    a4[0] = x;
    a4[3] = 1.0f;
    a4[2] = z * 3.1415927f / 180.0f;
    sceVfpuMatrix4Unit(&mat);
    sceVfpuMatrix4RotZ(&mat, &mat, a4[2]);
    sceVfpuMatrix4Mul3(a5, a5, &mat);
    sceVfpuMatrix4Unit(&mat);
    sceVfpuMatrix4RotY(&mat, &mat, a4[1]);
    sceVfpuMatrix4Mul3(a5, a5, &mat);
    sceVfpuMatrix4Unit(&mat);
    sceVfpuMatrix4RotX(&mat, &mat, a4[0]);
    sceVfpuMatrix4Mul3(a5, a5, &mat);
}
#else
INCLUDE_ASM(mapMakeRotMatrix);
#endif

INCLUDE_ASM(mapModelStartMove);

void fldMdlStopMove(fldMdlStopRotWork_t *a1)
{
    mapModelAnimSlot_t *ptr;

    ptr = a1->ptr;
    if (ptr)
    {
        *(u8 *)ptr->status = 3;
        ptr->flag = 0;
        a1->ptr = NULL;
    }
}

INCLUDE_ASM(mapModelStartRot);

void fldMdlStopRot(fldMdlStopRotWork_t *a1)
{
    mapModelStartRotWorkB_t *ptrB;

    ptrB = a1->ptrB;
    if (ptrB) {
        *ptrB->status = 3;
        ptrB->inUse = 0;
        a1->ptrB = 0;
    }
}

INCLUDE_ASM(mapGetModelRec);
INCLUDE_ASM(fldMdlGetWaitState);
INCLUDE_ASM(fldMdlGetWaitStateUpdate);
INCLUDE_ASM(fldMdlGetWaitStateProc);
INCLUDE_ASM(mapGetBgGridSizeProc);
INCLUDE_ASM(mapGetBgGridSizeCalc);
INCLUDE_ASM(qstGetRoomNameGet);

s32 mapGetBgGridSizeGet(s32 a1, s32 a2)
{
    return mapGetBgGridSizeGetBuf[16 * a1 - 624 + a2];
}

#ifdef NON_MATCHING
/* 1 of 9 words differ: match on retest (was error): header gap: mapBgGridSizeTable is u8[280] but asm reads s32 pairs (header_gaps.tsv); draft uses a cast only to show the shape */
void mapGetBgGridSize(s32 bgId, s32 *width, s32 *depth)
{
  s32 *v3;

  v3 = (s32 *)(mapBgGridSizeTable + 8 * bgId);
  *width = v3[0];
  *depth = v3[1];
}
#else
INCLUDE_ASM(mapGetBgGridSize);
#endif

void mapGetBgSize(s32 bgId, s32 *width, s32 *depth)
{
    s32 *v3;

    v3 = (s32 *)&mapBgSizeTable[8 * bgId];
    *width = *v3;
    *depth = v3[1];
}

INCLUDE_ASM(mapGetRoomMapType);

void mapInit(void)
{
    mapPolyAlpha = 0x80000000;
    mapTexData = NULL;
    mapModelData = NULL;
    mapOfsData = NULL;
    mapAtrData = NULL;
    mapEffectData = NULL;
    mapAreaData = NULL;
    mapEmkData = NULL;
}

INCLUDE_ASM(mapFreeFiles);
INCLUDE_ASM(mapFree);

void *mapGetAreaData(void)
{
    return mapAreaData;
}

INCLUDE_ASM(mapLoadRoom);

s32 mapGetRoomId(void)
{
    return mapRoomId;
}

void mapSetRoomId(s32 room)
{
    mapRoomId = room;
}

s32 mapGetBgId(void)
{
    return mapBgId;
}

#ifdef NON_MATCHING
/* 12 of 19 words differ: 12 differ: retail keeps each load/store pair in order (stores alias the globals); header gives the globals distinct pointer types so gcc hoists the loads. Header type gap, see header_gaps */
void mapGetFiles(void **tex, void **model, void **ofs, void **atr, void **effect, void **emk)
{
    *tex = mapTexData;
    *model = mapModelData;
    *ofs = mapOfsData;
    *atr = mapAtrData;
    *effect = mapEffectData;
    *emk = mapEmkData;
}
#else
INCLUDE_ASM(mapGetFiles);
#endif

void mapGetFileSizes(s32 *tex, s32 *model, s32 *ofs, s32 *atr, s32 *effect, s32 *emk)
{
  *tex = mapTexSize;
  *model = mapModelSize;
  *ofs = mapOfsSize;
  *atr = mapAtrSize;
  *effect = mapEffectSize;
  *emk = mapEmkSize;
}

INCLUDE_ASM(mapLoadBgPack);
INCLUDE_ASM(mapFreeBgPack);
INCLUDE_ASM(mapCheckInArea);
INCLUDE_ASM(mapRequestExit);
INCLUDE_ASM(mapGetRoomLink);

u16 *mapGetRoomInfo(s32 room)
{
    return &mapRoomTable[15 * room];
}

INCLUDE_ASM(mapRequestRoom);
INCLUDE_ASM(mapSetCursorPos);

void mapSetCursorState(s32 state)
{
    mapCursorState = state;
}

INCLUDE_ASM(mapSetMarker);
INCLUDE_ASM(mapGetCursorPos);
INCLUDE_ASM(mapDrawCursor);
INCLUDE_ASM(mapDrawCursors);
INCLUDE_ASM(mapInitDraw);
INCLUDE_ASM(mapStartDraw);
INCLUDE_ASM(mapStopDraw);
INCLUDE_ASM(mapSetBnpEntry);
INCLUDE_ASM(mapDrawModel);
INCLUDE_ASM(mapFreeAllBgPack);
INCLUDE_ASM(mapFreeAll);
INCLUDE_ASM(mapDrawFrame);

s32 mapDrawFrameRet0(void)
{
    return 0;
}

INCLUDE_ASM(mapGetPrimCmd);

u32 mapMakeRgba(u8 r, u8 g, u8 b, s32 a)
{
    return r | (g << 8) | (b << 16) | (a << 24);
}

u32 mapMakeRgba_0(u8 r, u8 g, u8 b, s32 a)
{
    return r | (g << 8) | (b << 16) | (a << 24);
}

#ifdef NON_MATCHING
/* 24 of 29 words differ: mostly literal pool relocs (.rodata.cst4 vs lit_ symbols, order); store order tried 2 ways */
void mapResetDrawParams(void)
{
    mapProjW = 100.0f;
    mapDepthScale = 0.25f;
    mapResetDrawParamsUnreadB = 0.01f;
    mapResetDrawParamsUnread = 1.0f;
    mapDepthOfsScale = 400;
    mapResetDrawParamsUnreadC = 25.0f;
    mapPolyAlpha = 0x80000000;
    mapVertexScale = 1.0f;
}
#else
INCLUDE_ASM(mapResetDrawParams);
#endif

#ifdef NON_MATCHING
/* 83 of 149 words differ: if/else with one return fixed the block order; left: f2/f3 swap in the view/proj sums (60 reg-only) and float literal relocs (lit_F*_08c12838..48). Untried: ScePspFVector4 locals for e/p (tmp variant) */
s32 mapTransPers(s16 *sxy, float x, float y, float z)
{
    f32 vx;
    f32 vy;
    f32 vz;
    f32 ex;
    f32 ey;
    f32 ez;
    f32 ew;
    f32 px;
    f32 py;
    f32 pz;
    f32 pw;
    s32 otz;

    vx = mapVertexScale * x;
    vy = -mapVertexScale * y;
    vz = -mapVertexScale * z;
    ex = vx * sysGuViewMatrix.x.x + vy * sysGuViewMatrix.y.x + vz * sysGuViewMatrix.z.x + sysGuViewMatrix.w.x * mapProjW;
    ey = vx * sysGuViewMatrix.x.y + vy * sysGuViewMatrix.y.y + vz * sysGuViewMatrix.z.y + mapProjW * sysGuViewMatrix.w.y;
    ez = vx * sysGuViewMatrix.x.z + vy * sysGuViewMatrix.y.z + vz * sysGuViewMatrix.z.z + mapProjW * sysGuViewMatrix.w.z;
    ew = vx * sysGuViewMatrix.x.w + vy * sysGuViewMatrix.y.w + vz * sysGuViewMatrix.z.w + mapProjW * sysGuViewMatrix.w.w;
    pw = ex * sysGuProjMatrix.x.w + ey * sysGuProjMatrix.y.w + ez * sysGuProjMatrix.z.w + ew * sysGuProjMatrix.w.w;
    px = ex * sysGuProjMatrix.x.x + ey * sysGuProjMatrix.y.x + ez * sysGuProjMatrix.z.x + ew * sysGuProjMatrix.w.x;
    py = ex * sysGuProjMatrix.x.y + ey * sysGuProjMatrix.y.y + ez * sysGuProjMatrix.z.y + ew * sysGuProjMatrix.w.y;
    pz = ex * sysGuProjMatrix.x.z + ey * sysGuProjMatrix.y.z + ez * sysGuProjMatrix.z.z + ew * sysGuProjMatrix.w.z;
    if (pw > 0.0f && pz >= 0.0f) {
        otz = (s32)pz * mapDepthScale;
        sxy[1] = 272 - (s32)(py * 136.0f / pw + 2048.0f - 1912.0f);
        sxy[0] = px * 240.0f / pw + 2048.0f - 1808.0f;
    } else {
        gteFlag |= 0x80000000;
        otz = -1;
    }
    return otz;
}
#else
INCLUDE_ASM(mapTransPers);
#endif

INCLUDE_ASM(mapRotTransPers3);
INCLUDE_ASM(mapRotTransPers);

#ifdef NON_MATCHING
/* 2 of 144 words differ: 2 words off are only branch targets into retail split piece func_088CC594; code identical */
void mapInitPolyG4(mapPrimCtx_t *ctx)
{
    mapPrimCtxPrim_t *prim;
    drawCmd_t *cmd;
    u32 id[4];

    prim = ctx->prim;
    if ((((prim->g4.poly[0].pad1 << 8) + prim->g4.poly[0].pad2) & 0x8000) == 0) {
        cmd = mapAllocPrim((s32 *)id);
        if (cmd) {
            cmd->vertex_count = 4;
            drawCmdGetVertex(cmd, 0)->color = prim->g4.poly[0].r0 | (prim->g4.poly[0].g0 << 8) | (prim->g4.poly[0].b0 << 16);
            if (drawCmdGetVertex(cmd, 0)->color) {
                drawCmdGetVertex(cmd, 0)->color |= mapPolyAlpha;
            }
            drawCmdGetVertex(cmd, 1)->color = prim->g4.poly[0].r1 | (prim->g4.poly[0].g1 << 8) | (prim->g4.poly[0].b1 << 16);
            if (drawCmdGetVertex(cmd, 1)->color) {
                drawCmdGetVertex(cmd, 1)->color |= mapPolyAlpha;
            }
            drawCmdGetVertex(cmd, 2)->color = prim->g4.poly[0].r2 | (prim->g4.poly[0].g2 << 8) | (prim->g4.poly[0].b2 << 16);
            if (drawCmdGetVertex(cmd, 2)->color) {
                drawCmdGetVertex(cmd, 2)->color |= mapPolyAlpha;
            }
            drawCmdGetVertex(cmd, 3)->color = prim->g4.poly[0].r3 | (prim->g4.poly[0].g3 << 8) | (prim->g4.poly[0].b3 << 16);
            if (drawCmdGetVertex(cmd, 3)->color) {
                drawCmdGetVertex(cmd, 3)->color |= mapPolyAlpha;
            }
            cmd->blend_dst = 3;
            cmd->blend_src = 6;
            cmd->blend_op = 0;
            prim->g4.poly[0].pad1 = id[0] >> 8;
            prim->g4.poly[0].pad2 = id[0];
        } else {
            prim->g4.poly[0].pad2 = 0;
            prim->g4.poly[0].pad1 = 0;
        }
    }
}
#else
INCLUDE_ASM(mapInitPolyG4);
#endif

#ifdef NON_MATCHING
/* 13 of 84 words differ: color expr and lui/or order differ in branches, src/dst store order tried; 4 reg-only */
void mapInitPolyFT3(mapPrimCtx_t *ctx)
{
    mapPrimCtxPrim_t *prim;
    drawCmd_t *cmd;
    s32 blend;
    s32 id[4];

    prim = ctx->prim;
    if ((prim->ft3.poly[0].pad2 & 0x8000) == 0) {
        cmd = mapAllocPrim(id);
        if (cmd) {
            cmd->vertex_count = 3;
            cmd->tv[0].u = prim->g4.poly[0].r1;
            cmd->tv[0].v = prim->g4.poly[0].g1;
            cmd->tv[1].u = prim->g4.poly[0].r2;
            cmd->tv[1].v = prim->g4.poly[0].g2;
            cmd->tv[2].u = prim->g4.poly[0].r3;
            cmd->tv[2].v = prim->g4.poly[0].g3;
            cmd->type = fldApplyTexPageFT3(cmd, prim->ft3.poly[0].tpage & 0x1F);
            blend = ctx->flags & 4;
            if (blend) {
                cmd->color = prim->g4.poly[0].r0 | (prim->g4.poly[0].g0 << 8) | (prim->g4.poly[0].b0 << 16) | 0xFF000000;
                gteSetPrimBlend((prim->ft3.poly[0].tpage >> 5) & 3, cmd, 0);
            } else {
                cmd->color = prim->g4.poly[0].r0 | (prim->g4.poly[0].g0 << 8) | (prim->g4.poly[0].b0 << 16) | 0xFF000000;
                cmd->blend_src = 6;
                cmd->blend_dst = 3;
            }
            prim->ft3.poly[0].pad2 = id[0];
        } else {
            prim->ft3.poly[0].pad2 = 0;
        }
    }
}
#else
INCLUDE_ASM(mapInitPolyFT3);
#endif

#ifdef NON_MATCHING
/* 96 of 130 words differ: ctx kept in saved reg (move s2,a0) and scheduling of li s5,3 differ; tcv1/tcv2 hoisted above null check as retail; 7 reg-only */
void mapInitPolyGT3(mapPrimCtx_t *ctx)
{
    mapPrimCtxPrim_t *prim;
    drawCmd_t *cmd;
    GuVertexTCV16 *tcv1;
    GuVertexTCV16 *tcv2;
    s32 blend;
    s32 id[4];

    prim = ctx->prim;
    if ((prim->gt3.poly[0].pad2 & 0x8000) == 0) {
        cmd = mapAllocPrim(id);
        tcv1 = &cmd->vtx.tcv[1];
        tcv2 = &cmd->vtx.tcv[2];
        if (cmd) {
            cmd->vertex_count = 3;
            cmd->flags = 1;
            cmd->vtx.tcv[0].u = prim->g4.poly[0].r1;
            cmd->vtx.tcv[0].v = prim->g4.poly[0].g1;
            cmd->vtx.tcv[1].u = prim->gt3.poly[0].u1;
            cmd->vtx.tcv[1].v = prim->gt3.poly[0].v1;
            cmd->vtx.tcv[2].u = prim->ft3.poly[1].r0;
            cmd->vtx.tcv[2].v = prim->ft3.poly[1].g0;
            cmd->type = fldApplyTexPageGT3(&cmd->vtx.tcv[0].u, prim->g4.poly[0].y2 & 0x1F);
            blend = ctx->flags & 4;
            if (blend) {
                cmd->vtx.tcv[0].color = prim->g4.poly[0].r0 | (prim->g4.poly[0].g0 << 8) | (prim->g4.poly[0].b0 << 16) | 0xFF000000;
                tcv1->color = prim->gt3.poly[0].r1 | (prim->gt3.poly[0].g1 << 8) | (prim->gt3.poly[0].b1 << 16) | 0xFF000000;
                tcv2->color = prim->g4.poly[0].r3 | (prim->g4.poly[0].g3 << 8) | (prim->g4.poly[0].b3 << 16) | 0xFF000000;
                gteSetPrimBlend((prim->gt3.poly[0].tpage >> 5) & 3, cmd, 3);
            } else {
                cmd->vtx.tcv[0].color = prim->g4.poly[0].r0 | (prim->g4.poly[0].g0 << 8) | (prim->g4.poly[0].b0 << 16) | 0xFF000000;
                tcv1->color = prim->gt3.poly[0].r1 | (prim->gt3.poly[0].g1 << 8) | (prim->gt3.poly[0].b1 << 16) | 0xFF000000;
                tcv2->color = prim->g4.poly[0].r3 | (prim->g4.poly[0].g3 << 8) | (prim->g4.poly[0].b3 << 16) | 0xFF000000;
                cmd->blend_src = 6;
                cmd->blend_dst = 3;
            }
            prim->gt3.poly[0].pad2 = id[0];
        } else {
            prim->gt3.poly[0].pad2 = 0;
        }
    }
}
#else
INCLUDE_ASM(mapInitPolyGT3);
#endif

#ifdef NON_MATCHING
/* 17 of 85 words differ: as FT3, 11 reg-only */
void mapInitPolyFT4(mapPrimCtx_t *ctx)
{
    mapPrimCtxPrim_t *prim;
    drawCmd_t *cmd;
    s32 blend;
    s32 id[4];

    prim = ctx->prim;
    if ((prim->gt3.poly[0].pad2 & 0x8000) == 0) {
        cmd = mapAllocPrim(id);
        if (cmd) {
            cmd->tv[0].u = prim->g4.poly[0].r1;
            cmd->tv[0].v = prim->g4.poly[0].g1;
            cmd->tv[1].u = prim->g4.poly[0].r2;
            cmd->tv[1].v = prim->g4.poly[0].g2;
            cmd->tv[2].u = prim->g4.poly[0].r3;
            cmd->tv[2].v = prim->g4.poly[0].g3;
            cmd->tv[3].u = prim->ft3.poly[1].r0;
            cmd->tv[3].v = prim->ft3.poly[1].g0;
            cmd->type = fldApplyTexPageFT4(cmd, prim->ft3.poly[0].tpage & 0x1F);
            blend = ctx->flags & 4;
            if (blend) {
                cmd->color = prim->g4.poly[0].r0 | (prim->g4.poly[0].g0 << 8) | (prim->g4.poly[0].b0 << 16) | 0xFF000000;
                gteSetPrimBlend((prim->ft3.poly[0].tpage >> 5) & 3, cmd, 0);
            } else {
                cmd->color = prim->g4.poly[0].r0 | (prim->g4.poly[0].g0 << 8) | (prim->g4.poly[0].b0 << 16) | 0xFF000000;
                cmd->blend_src = 6;
                cmd->blend_dst = 3;
            }
            prim->gt3.poly[0].pad2 = id[0];
        } else {
            prim->gt3.poly[0].pad2 = 0;
        }
    }
}
#else
INCLUDE_ASM(mapInitPolyFT4);
#endif

#ifdef NON_MATCHING
/* 147 of 152 words differ: tcv1..3 pointers hoisted above null check as GT3, still 147 off; frame/regs differ */
void mapInitPolyGT4(mapPrimCtx_t *ctx)
{
    mapPrimCtxPrim_t *prim;
    drawCmd_t *cmd;
    GuVertexTCV16 *tcv1;
    GuVertexTCV16 *tcv2;
    GuVertexTCV16 *tcv3;
    s32 blend;
    s32 id[4];

    prim = ctx->prim;
    if (prim->ft3.poly[1].y1 >= 0) {
        cmd = mapAllocPrim(id);
        tcv1 = &cmd->vtx.tcv[1];
        tcv2 = &cmd->vtx.tcv[2];
        tcv3 = &cmd->vtx.tcv[3];
        if (cmd) {
            cmd->flags = 1;
            cmd->vtx.tcv[0].u = prim->g4.poly[0].r1;
            cmd->vtx.tcv[0].v = prim->g4.poly[0].g1;
            cmd->vtx.tcv[1].u = prim->gt3.poly[0].u1;
            cmd->vtx.tcv[1].v = prim->gt3.poly[0].v1;
            cmd->vtx.tcv[2].u = prim->ft3.poly[1].r0;
            cmd->vtx.tcv[2].v = prim->ft3.poly[1].g0;
            cmd->vtx.tcv[3].u = prim->g4.poly[1].r1;
            cmd->vtx.tcv[3].v = prim->g4.poly[1].g1;
            cmd->type = fldApplyTexPageGT4(cmd->vtx.tcv, prim->g4.poly[0].y2 & 0x1F);
            blend = ctx->flags & 4;
            cmd->vtx.tcv[0].color = prim->g4.poly[0].r0 | (prim->g4.poly[0].g0 << 8) | (prim->g4.poly[0].b0 << 16) | 0xFF000000;
            tcv1->color = prim->gt3.poly[0].r1 | (prim->gt3.poly[0].g1 << 8) | (prim->gt3.poly[0].b1 << 16) | 0xFF000000;
            tcv2->color = prim->g4.poly[0].r3 | (prim->g4.poly[0].g3 << 8) | (prim->g4.poly[0].b3 << 16) | 0xFF000000;
            if (blend) {
                tcv3->color = prim->g4.poly[1].r0 | (prim->g4.poly[1].g0 << 8) | (prim->g4.poly[1].b0 << 16) | 0xFF000000;
                gteSetPrimBlend((prim->gt3.poly[0].tpage >> 5) & 3, cmd, 4);
            } else {
                tcv3->color = prim->g4.poly[1].r0 | (prim->g4.poly[1].g0 << 8) | (prim->g4.poly[1].b0 << 16) | 0xFF000000;
                cmd->blend_src = 6;
                cmd->blend_dst = 3;
            }
            prim->ft3.poly[1].y1 = id[0];
        } else {
            prim->ft3.poly[1].y1 = 0;
        }
    }
}
#else
INCLUDE_ASM(mapInitPolyGT4);
#endif

#ifdef NON_MATCHING
/* 33 of 56 words differ: nonmatch 33: most words are relocs (float literals named lit_F* in retail, eflwEventId own symbol, header_gaps). Swapping the two 1.0f stores (mapVertexScale first in source) puts Unread and VertexScale where retail has them; mapPolyAlpha still 6 words early (moving it first or last in source is worse) */
void mapInitDrawParams(void)
{
    mapProjW = 100.0f;
    mapVertexScale = 1.0f;
    mapResetDrawParamsUnreadB = 0.01f;
    mapPolyAlpha = 0x80000000;
    mapDepthScale = 0.25f;
    mapDepthOfsScale = 400;
    mapResetDrawParamsUnreadC = 25.0f;
    mapResetDrawParamsUnread = 1.0f;
    if (fldLocation.eflwEventId == 30) {
        mapDepthOfsScale = 800;
        mapDepthScale = 0.5f;
        mapResetDrawParamsUnreadC = 50.0f;
    } else if ((u16)(fldLocation.eflwEventId - 80) < 2) {
        mapDepthOfsScale = 800;
        mapDepthScale = 0.5f;
        mapResetDrawParamsUnreadC = 50.0f;
    }
}
#else
INCLUDE_ASM(mapInitDrawParams);
#endif

#ifdef NON_MATCHING
/* 208 of 198 words differ: redraft vs current header: 188/198 off; reg alloc (s3/s5 hold &x1/&x2 early, gteFlag lui hoisted), size 214 vs 198; ternary max */
s32 mapDrawPolyFT3(mapPrimCtx_t *ctx)
{
    mapPrimCtxPrim_t *prim = ctx->prim;
    mapPrimCtxVerticesRec_t *vertices = ctx->vertices;
    mapPrimCtxVerticesRec_t *v0;
    mapPrimCtxVerticesRec_t *v1;
    mapPrimCtxVerticesRec_t *v2;
    POLY_FT3 *poly;
    drawCmd_t *cmd;
    s32 sz[4];
    s32 layer;
    s32 depth;

    v0 = &vertices[prim->ft3.verts[0]];
    v1 = &vertices[prim->ft3.verts[1]];
    v2 = &vertices[prim->ft3.verts[2]];
    sz[3] = 0;
    sz[2] = 0;
    sz[1] = 0;
    sz[0] = 0;
    gteFlag = 0;
    poly = &prim->ft3.poly[0];
    gteSz0 = mapTransPers(&poly->x0, v0->x, v0->y, v0->z);
    if (gteSz0 >= 0) {
        gteSz1 = mapTransPers(&poly->x1, v1->x, v1->y, v1->z);
        if (gteSz1 >= 0) {
            gteSz2 = mapTransPers(&poly->x2, v2->x, v2->y, v2->z);
        }
    }
    if (gteFlag) {
        return gteFlag;
    }
    if (poly->x0 * poly->y1 + poly->x1 * poly->y2 + poly->x2 * poly->y0
        - poly->x0 * poly->y2 - poly->x1 * poly->y0 - poly->x2 * poly->y1 <= 0) {
        if (!(ctx->flags & 2)) {
            return 0;
        }
    }
    gte_stsz3(&sz[0], &sz[1], &sz[2]);
    if (!((u16)poly->x0 < 0x201 && (u16)poly->y0 < 0x131)
        && !((u16)poly->x1 < 0x201 && (u16)poly->y1 < 0x131)
        && !((u16)poly->x2 < 0x201 && (u16)poly->y2 < 0x131)) {
        return 0;
    }
    depth = sz[1] > sz[0] ? sz[1] : sz[0];
    depth = sz[2] > depth ? sz[2] : depth;
    depth += ctx->depthBias;
    if (poly->pad2 == 0) {
        return 0;
    }
    cmd = &mapPrimPool[poly->pad2 & 0x7FFF];
    layer = depth + 256;
    if (layer < 4096) {
        cmd->tv[0].x = poly->x0;
        cmd->tv[0].y = poly->y0;
        cmd->tv[1].x = poly->x1;
        cmd->tv[1].y = poly->y1;
        cmd->tv[2].x = poly->x2;
        cmd->tv[2].y = poly->y2;
        if (drawCmdLayerHead[layer]) {
            drawCmdLayerTail[layer]->next = cmd;
        } else {
            drawCmdLayerHead[layer] = cmd;
        }
        drawCmdLayerTail[layer] = cmd;
        cmd->next = 0;
    }
    return 0;
}
#else
INCLUDE_ASM(mapDrawPolyFT3);
#endif

#ifdef NON_MATCHING
/* 209 of 198 words differ: 207/198 off; correct C from current headers (u16 verts, z at +4); original keeps vertex ptrs in more saved regs, shares tail labels; not tuned */
s32 mapDrawPolyGT3(mapPrimCtx_t *ctx)
{
    mapPrimCtxPrim_t *prim = ctx->prim;
    mapPrimCtxVerticesRec_t *vertices = ctx->vertices;
    POLY_GT3 *poly = &prim->gt3.poly[0];
    mapPrimCtxVerticesRec_t *v0 = &vertices[prim->gt3.verts[0]];
    mapPrimCtxVerticesRec_t *v1 = &vertices[prim->gt3.verts[1]];
    mapPrimCtxVerticesRec_t *v2 = &vertices[prim->gt3.verts[2]];
    s32 sz0 = 0;
    s32 sz1 = 0;
    s32 sz2 = 0;
    s32 depth;
    drawCmd_t *cmd;
    s32 layer;

    gteFlag = 0;
    gteSz0 = mapTransPers(&poly->x0, v0->x, v0->y, v0->z);
    if (gteSz0 >= 0) {
        gteSz1 = mapTransPers(&poly->x1, v1->x, v1->y, v1->z);
        if (gteSz1 >= 0) {
            gteSz2 = mapTransPers(&poly->x2, v2->x, v2->y, v2->z);
        }
    }
    if (gteFlag != 0) {
        return gteFlag;
    }
    if (poly->x1 * poly->y2 + poly->x0 * poly->y1 + poly->y0 * poly->x2 - poly->x0 * poly->y2 - poly->y0 * poly->x1 - poly->y1 * poly->x2 <= 0) {
        if ((ctx->flags & 2) == 0) {
            return 0;
        }
    }
    gte_stsz3(&sz0, &sz1, &sz2);
    if (!((u16)poly->x0 < 0x201 && (u16)poly->y0 < 0x131) && !((u16)poly->x1 < 0x201 && (u16)poly->y1 < 0x131) &&
        !((u16)poly->x2 < 0x201 && (u16)poly->y2 < 0x131)) {
        return 0;
    }
    depth = sz0;
    if (sz1 > depth) {
        depth = sz1;
    }
    if (sz2 > depth) {
        depth = sz2;
    }
    depth += ctx->depthBias;
    if (poly->pad2 != 0) {
        cmd = &mapPrimPool[poly->pad2 & 0x7FFF];
        layer = depth + 256;
        if (layer < 4096) {
            cmd->vtx.tcv[0].x = poly->x0;
            cmd->vtx.tcv[0].y = poly->y0;
            cmd->vtx.tcv[1].x = poly->x1;
            cmd->vtx.tcv[1].y = poly->y1;
            cmd->vtx.tcv[2].x = poly->x2;
            cmd->vtx.tcv[2].y = poly->y2;
            if (drawCmdLayerHead[layer] != NULL) {
                drawCmdLayerTail[layer]->next = cmd;
            } else {
                drawCmdLayerHead[layer] = cmd;
            }
            drawCmdLayerTail[layer] = cmd;
            cmd->next = NULL;
        }
    }
    return 0;
}
#else
INCLUDE_ASM(mapDrawPolyGT3);
#endif

#ifdef NON_MATCHING
/* 276 of 281 words differ: 245/281 off; correct C from current headers; register allocation (original more saved regs); not tuned */
s32 mapDrawPolyG4(mapPrimCtx_t *ctx)
{
    mapPrimCtxPrim_t *prim = ctx->prim;
    mapPrimCtxVerticesRec_t *vertices = ctx->vertices;
    POLY_G4 *poly = &prim->g4.poly[0];
    mapPrimCtxVerticesRec_t *v0 = &vertices[prim->g4.verts[0]];
    mapPrimCtxVerticesRec_t *v1 = &vertices[prim->g4.verts[1]];
    mapPrimCtxVerticesRec_t *v2 = &vertices[prim->g4.verts[2]];
    mapPrimCtxVerticesRec_t *v3;
    s32 sz0 = 0;
    s32 sz1 = 0;
    s32 sz2 = 0;
    u32 sz3 = 0;
    s32 depth;
    s32 index;
    s32 layer;
    drawCmd_t *cmd;

    gteFlag = 0;
    gteSz0 = mapTransPers(&poly->x0, v0->x, v0->y, v0->z);
    if (gteSz0 >= 0) {
        gteSz1 = mapTransPers(&poly->x1, v1->x, v1->y, v1->z);
        if (gteSz1 >= 0) {
            gteSz2 = mapTransPers(&poly->x2, v2->x, v2->y, v2->z);
        }
    }
    if (gteFlag != 0) {
        return gteFlag;
    }
    if (poly->x1 * poly->y2 + poly->x0 * poly->y1 + poly->y0 * poly->x2 - poly->x0 * poly->y2 - poly->y0 * poly->x1 - poly->y1 * poly->x2 <= 0) {
        if ((ctx->flags & 2) == 0) {
            return 0;
        }
    }
    gte_stsz3(&sz0, &sz1, &sz2);
    v3 = &vertices[prim->g4.verts[3]];
    gteSz0 = mapTransPers(&poly->x3, v3->x, v3->y, v3->z);
    gte_stsz(&sz3);
    if (gteFlag != 0) {
        return 0;
    }
    if (!((u16)poly->x0 < 0x201 && (u16)poly->y0 < 0x131) && !((u16)poly->x1 < 0x201 && (u16)poly->y1 < 0x131) &&
        !((u16)poly->x2 < 0x201 && (u16)poly->y2 < 0x131) && !((u16)poly->x3 < 0x201 && (u16)poly->y3 < 0x131)) {
        return 0;
    }
    depth = sz0;
    if (sz1 > depth) {
        depth = sz1;
    }
    if (sz2 > depth) {
        depth = sz2;
    }
    if ((s32)sz3 > depth) {
        depth = sz3;
    }
    depth += ctx->depthBias;
    index = (poly->pad1 << 8) + poly->pad2;
    if (index != 0) {
        cmd = &mapPrimPool[index & 0x7FFF];
        layer = depth + 256;
        if (layer < 4096) {
            cmd->type = -128;
            drawCmdGetVertex(cmd, 0)->x = poly->x0;
            drawCmdGetVertex(cmd, 0)->y = poly->y0;
            drawCmdGetVertex(cmd, 1)->x = poly->x1;
            drawCmdGetVertex(cmd, 1)->y = poly->y1;
            drawCmdGetVertex(cmd, 2)->x = poly->x2;
            drawCmdGetVertex(cmd, 2)->y = poly->y2;
            drawCmdGetVertex(cmd, 3)->x = poly->x3;
            drawCmdGetVertex(cmd, 3)->y = poly->y3;
            if (drawCmdLayerHead[layer] == NULL) {
                drawCmdLayerHead[layer] = cmd;
            } else {
                drawCmdLayerTail[layer]->next = cmd;
            }
            drawCmdLayerTail[layer] = cmd;
            cmd->next = NULL;
        }
    }
    return 0;
}
#else
INCLUDE_ASM(mapDrawPolyG4);
#endif

#ifdef NON_MATCHING
/* 249 of 251 words differ: redraft vs current header: 243/251 off; reg alloc/schedule differs (size 239 vs 251), ternary max, sz3 as separate u32 */
s32 mapDrawPolyFT4(mapPrimCtx_t *ctx)
{
    mapPrimCtxPrim_t *prim = ctx->prim;
    mapPrimCtxVerticesRec_t *vertices = ctx->vertices;
    mapPrimCtxVerticesRec_t *v0;
    mapPrimCtxVerticesRec_t *v1;
    mapPrimCtxVerticesRec_t *v2;
    mapPrimCtxVerticesRec_t *v3;
    POLY_FT4 *poly;
    drawCmd_t *cmd;
    s32 sz[3];
    u32 sz3;
    s32 layer;
    s32 depth;
    s32 depthB;

    v0 = &vertices[prim->ft4.verts[0]];
    v1 = &vertices[prim->ft4.verts[1]];
    v2 = &vertices[prim->ft4.verts[2]];
    sz3 = 0;
    sz[2] = 0;
    sz[1] = 0;
    sz[0] = 0;
    gteFlag = 0;
    poly = &prim->ft4.poly[0];
    gteSz0 = mapTransPers(&poly->x0, v0->x, v0->y, v0->z);
    if (gteSz0 >= 0) {
        gteSz1 = mapTransPers(&poly->x1, v1->x, v1->y, v1->z);
        if (gteSz1 >= 0) {
            gteSz2 = mapTransPers(&poly->x2, v2->x, v2->y, v2->z);
        }
    }
    if (gteFlag) {
        return gteFlag;
    }
    if (poly->x0 * poly->y1 + poly->x1 * poly->y2 + poly->x2 * poly->y0
        - poly->x0 * poly->y2 - poly->x1 * poly->y0 - poly->x2 * poly->y1 <= 0) {
        if (!(ctx->flags & 2)) {
            return 0;
        }
    }
    gte_stsz3(&sz[0], &sz[1], &sz[2]);
    v3 = &vertices[prim->ft4.verts[3]];
    gteSz0 = mapTransPers(&poly->x3, v3->x, v3->y, v3->z);
    gte_stsz(&sz3);
    if (gteFlag) {
        return gteFlag;
    }
    if (!((u16)poly->x0 < 0x201 && (u16)poly->y0 < 0x131)
        && !((u16)poly->x1 < 0x201 && (u16)poly->y1 < 0x131)
        && !((u16)poly->x2 < 0x201 && (u16)poly->y2 < 0x131)
        && !((u16)poly->x3 < 0x201 && (u16)poly->y3 < 0x131)) {
        return 0;
    }
    depth = (s32)sz3 > sz[2] ? (s32)sz3 : sz[2];
    depthB = sz[1] > sz[0] ? sz[1] : sz[0];
    depth = depth > depthB ? depth : depthB;
    depth += ctx->depthBias;
    if (poly->pad3 == 0) {
        return 0;
    }
    cmd = &mapPrimPool[poly->pad3 & 0x7FFF];
    layer = depth + 256;
    if (layer < 4096) {
        cmd->tv[0].x = poly->x0;
        cmd->tv[0].y = poly->y0;
        cmd->tv[1].x = poly->x1;
        cmd->tv[1].y = poly->y1;
        cmd->tv[2].x = poly->x2;
        cmd->tv[2].y = poly->y2;
        cmd->tv[3].x = poly->x3;
        cmd->tv[3].y = poly->y3;
        if (drawCmdLayerHead[layer]) {
            drawCmdLayerTail[layer]->next = cmd;
        } else {
            drawCmdLayerHead[layer] = cmd;
        }
        drawCmdLayerTail[layer] = cmd;
        cmd->next = 0;
    }
    return 0;
}
#else
INCLUDE_ASM(mapDrawPolyFT4);
#endif

#ifdef NON_MATCHING
/* 251 of 251 words differ: redraft vs current header: all words off from frame start; not tuned, same shape as FT4 with gt4 poly (x3 at 0x2C, pad3 0x32, tcv) */
s32 mapDrawPolyGT4(mapPrimCtx_t *ctx)
{
    mapPrimCtxPrim_t *prim = ctx->prim;
    mapPrimCtxVerticesRec_t *vertices = ctx->vertices;
    mapPrimCtxVerticesRec_t *v0;
    mapPrimCtxVerticesRec_t *v1;
    mapPrimCtxVerticesRec_t *v2;
    mapPrimCtxVerticesRec_t *v3;
    POLY_GT4 *poly;
    drawCmd_t *cmd;
    s32 sz[3];
    u32 sz3;
    s32 layer;
    s32 depth;
    s32 depthB;

    v0 = &vertices[prim->gt4.verts[0]];
    v1 = &vertices[prim->gt4.verts[1]];
    v2 = &vertices[prim->gt4.verts[2]];
    sz3 = 0;
    sz[2] = 0;
    sz[1] = 0;
    sz[0] = 0;
    gteFlag = 0;
    poly = &prim->gt4.poly[0];
    gteSz0 = mapTransPers(&poly->x0, v0->x, v0->y, v0->z);
    if (gteSz0 >= 0) {
        gteSz1 = mapTransPers(&poly->x1, v1->x, v1->y, v1->z);
        if (gteSz1 >= 0) {
            gteSz2 = mapTransPers(&poly->x2, v2->x, v2->y, v2->z);
        }
    }
    if (gteFlag) {
        return gteFlag;
    }
    if (poly->x0 * poly->y1 + poly->x1 * poly->y2 + poly->x2 * poly->y0
        - poly->x0 * poly->y2 - poly->x1 * poly->y0 - poly->x2 * poly->y1 <= 0) {
        if (!(ctx->flags & 2)) {
            return 0;
        }
    }
    gte_stsz3(&sz[0], &sz[1], &sz[2]);
    v3 = &vertices[prim->gt4.verts[3]];
    gteSz0 = mapTransPers(&poly->x3, v3->x, v3->y, v3->z);
    gte_stsz(&sz3);
    if (gteFlag) {
        return gteFlag;
    }
    if (!((u16)poly->x0 < 0x201 && (u16)poly->y0 < 0x131)
        && !((u16)poly->x1 < 0x201 && (u16)poly->y1 < 0x131)
        && !((u16)poly->x2 < 0x201 && (u16)poly->y2 < 0x131)
        && !((u16)poly->x3 < 0x201 && (u16)poly->y3 < 0x131)) {
        return 0;
    }
    depth = (s32)sz3 > sz[2] ? (s32)sz3 : sz[2];
    depthB = sz[1] > sz[0] ? sz[1] : sz[0];
    depth = depth > depthB ? depth : depthB;
    depth += ctx->depthBias;
    if (poly->pad3 == 0) {
        return 0;
    }
    cmd = &mapPrimPool[poly->pad3 & 0x7FFF];
    layer = depth + 256;
    if (layer < 4096) {
        cmd->vtx.tcv[0].x = poly->x0;
        cmd->vtx.tcv[0].y = poly->y0;
        cmd->vtx.tcv[1].x = poly->x1;
        cmd->vtx.tcv[1].y = poly->y1;
        cmd->vtx.tcv[2].x = poly->x2;
        cmd->vtx.tcv[2].y = poly->y2;
        cmd->vtx.tcv[3].x = poly->x3;
        cmd->vtx.tcv[3].y = poly->y3;
        if (drawCmdLayerHead[layer]) {
            drawCmdLayerTail[layer]->next = cmd;
        } else {
            drawCmdLayerHead[layer] = cmd;
        }
        drawCmdLayerTail[layer] = cmd;
        cmd->next = 0;
    }
    return 0;
}
#else
INCLUDE_ASM(mapDrawPolyGT4);
#endif
