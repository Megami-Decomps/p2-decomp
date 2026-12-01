#include "common.h"
#include "field/mapRoom.h"
#include "lib/sceGu/sceGuSetCallback2.h"
#include "lib/sceVfpu/sceVfpu.h"
#include "section/bss_0001.h"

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
INCLUDE_ASM(mapMoveViewEye);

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
INCLUDE_ASM(mapInitView);
INCLUDE_ASM(casHelpUpdateNopDCalc);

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

INCLUDE_ASM(mapLoadTexPages);

void mapLoadTexPagesNop(void)
{
}

void mapAllocPrimPreNop(void)
{
}

INCLUDE_ASM(mapInitPrimWork);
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

INCLUDE_ASM(mapAllocPrim);
INCLUDE_ASM(mapInitModelWorkGet);
INCLUDE_ASM(mapInitModelWork);

void mapInitModelWorkNop(void)
{
}

void mapMakeRotMatrixPreNop(void)
{
}

#ifdef NON_MATCHING
/* 97 of 92 words differ: retail multiplies a3 and rot by -360 with li/mult, ours synthesizes shifts (tried a*-360, -(a*360)); also 5 float literal relocs (lit_F*_08c127fc..08, header_gaps) */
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
INCLUDE_ASM(fldMdlStopMove);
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

INCLUDE_ASM(mapGetBgGridSize);

void mapGetBgSize(s32 bgId, s32 *width, s32 *depth)
{
    s32 *v3;

    v3 = (s32 *)&mapBgSizeTable[8 * bgId];
    *width = *v3;
    *depth = v3[1];
}

INCLUDE_ASM(mapGetRoomMapType);
INCLUDE_ASM(mapInit);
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
INCLUDE_ASM(mapInitPolyG4);
INCLUDE_ASM(mapInitPolyFT3);
INCLUDE_ASM(mapInitPolyGT3);
INCLUDE_ASM(mapInitPolyFT4);
INCLUDE_ASM(mapInitPolyGT4);
INCLUDE_ASM(mapInitDrawParams);
INCLUDE_ASM(mapDrawPolyFT3);
INCLUDE_ASM(mapDrawPolyGT3);
INCLUDE_ASM(mapDrawPolyG4);
INCLUDE_ASM(mapDrawPolyFT4);
INCLUDE_ASM(mapDrawPolyGT4);
