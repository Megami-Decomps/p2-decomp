#include "common.h"
#include "field/mapRoom.h"
#include "lib/sceGu/sceGuSetCallback2.h"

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

#ifdef NON_MATCHING
/* 46 of 22 words differ: nonmatch: usercall float args need float regs, 46 vs 22 words */
s32 mapMoveViewCenter(float f1, float f2, float f3)
{
  s32 result;

  result = 147783680;
  mapViewCenter[0] = mapViewCenter[0] + f1;
  mapViewCenter[1] = mapViewCenter[1] + f2;
  if ( (float)(mapViewCenter[2] + f3) == mapViewEyeX[2] )
  {
    mapViewCenter[2] = mapViewCenter[2] + (float)(f3 * 1.01);
    return 146866176;
  }
  mapViewCenter[2] = mapViewCenter[2] + f3;
  return result;
}
#else
INCLUDE_ASM(mapMoveViewCenter);
#endif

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

INCLUDE_ASM(mapMakeRotMatrix);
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
INCLUDE_ASM(mapGetBgGridSizeGet);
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

INCLUDE_ASM(mapResetDrawParams);
INCLUDE_ASM(mapTransPers);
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
