#include "common.h"
#include "contact/comSelect.h"
#include "field/fldAutoMap.h"
#include "field/fldMain.h"
#include "gte/gteMatrix.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"

INCLUDE_ASM(fldAllocMapWork);
INCLUDE_ASM(fldFreeMapWork);

fldMapHdr_t *fldGetMapHdr(void)
{
    return fldMapHdr;
}

fldMapWork_t *fldGetMapWork(void)
{
    return fldMapWork;
}

INCLUDE_ASM(fldSetupTempMapBuf);
INCLUDE_ASM(fldGetCellRoom);
INCLUDE_ASM(fldGetFloorRooms);
INCLUDE_ASM(fldClearTexPages);
INCLUDE_ASM(fldSaveTexPages);
INCLUDE_ASM(fldRestoreTexPages);

s32 fldGetTexPagePicture(u16 page, u32 flags, u16 v)
{
    return fldTexPageTable[(((v - 256) / 128) * 2 + ((flags >> 5) & 1)) * 3 + page * 12];
}

INCLUDE_ASM(fldSetTexPage);

#ifdef NON_MATCHING
/* 40 of 47 words differ: tv fields u16 loads ok; retail ext $x,7,9 for v>>7 (srl emitted); 12*a2 scheduling differs; 38 words */
s32 fldApplyTexPageFT4(drawCmd_t *a1, s32 a2)
{
    u16 v = a1->tv[0].v;
    u32 u = (u16)a1->tv[0].u;
    s32 v5 = ((u >> 6) & 1) + 2 * ((v >> 7) & 0x1FF);
    GuVertexTV16 *v6 = &a1->tv[1];
    GuVertexTV16 *v7 = &a1->tv[2];
    GuVertexTV16 *v8 = &a1->tv[3];
    fldTexPageTableRec_t *v9 = (fldTexPageTableRec_t *)&fldTexPageTable[12 * a2 + 3 * v5];
    if (v5) {
        s16 value = v9->value;
        u16 v11 = a1->tv[1].u;
        u16 v12 = a1->tv[2].u;
        a1->tv[0].u = value + u;
        s16 v13 = value + v12;
        s16 speed = v9->speed;
        u16 v15 = a1->tv[3].u;
        a1->tv[1].u = value + v11;
        s16 v16 = value + v15;
        a1->tv[0].v = speed + v;
        u16 v17 = v6->v;
        a1->tv[3].u = v16;
        v6->v = speed + v17;
        u16 v18 = v7->v;
        a1->tv[2].u = v13;
        v7->v = speed + v18;
        v8->v += speed;
    }
    return v9->mem;
}
#else
INCLUDE_ASM(fldApplyTexPageFT4);
#endif

INCLUDE_ASM(fldApplyTexPageGT4);
INCLUDE_ASM(fldApplyTexPageFT3);
INCLUDE_ASM(fldApplyTexPageGT3);

s32 fldGetTexture(u16 index)
{
    return fldTextureTable[index];
}

INCLUDE_ASM(fldSetTexture);
INCLUDE_ASM(fldFreeTextures);
INCLUDE_ASM(fldInvertTexPages);
INCLUDE_ASM(fldTintTexPages);
INCLUDE_ASM(fldGetMapBgm);
INCLUDE_ASM(fldSetBattleField);
INCLUDE_ASM(fldSaveLocation);

s32 fldGetLocationArg()
{
  return fldPlayerDir;
}

INCLUDE_ASM(fldUpdatePlayerTurn);
INCLUDE_ASM(fldCheckAnalogTilt);

s32 fldGetAnalogMin(void)
{
    return 80;
}

s32 fldGetAnalogMax(void)
{
    return 176;
}

INCLUDE_ASM(fldCheckDrawMapIcon);
INCLUDE_ASM(fldCheckTurnInput);
INCLUDE_ASM(fldCheckMapBit);
INCLUDE_ASM(fldUpdateTurnAngle);
INCLUDE_ASM(fldPlayWarpSe);

void fldPlayWarpSeNop(void)
{
}

void fldRotateByPlayerDirPreNop(void)
{
}

s32 fldPlayWarpSeRet0(void)
{
    return 0;
}

#ifdef NON_MATCHING
/* 2 of 28 words differ: only diff: local SVECTOR rot[8] initializer in .rodata vs retail fldDirTable (its copy source, data unit) */
s32 *fldRotateByPlayerDir(s32 *vec)
{
    s32 dir = (fldSavedPlayerDir[0] >> 9) & 7;
    SVECTOR rot[8] = {
        { 0, 0, 0 }, { 0, 0xE00, 0 }, { 0, 0xC00, 0 }, { 0, 0xA00, 0 },
        { 0, 0x800, 0 }, { 0, 0x600, 0 }, { 0, 0x400, 0 }, { 0, 0x200, 0 },
    };

    return fldSetRotMatrixYXZ(&rot[dir].vx, vec);
}
#else
INCLUDE_ASM(fldRotateByPlayerDir);
#endif

INCLUDE_ASM(fldSetCameraFromPlayer);
INCLUDE_ASM(fldInitCoords);
INCLUDE_ASM(fldSetObjFrame);
INCLUDE_ASM(fldDrawObjPrims);

void fldDrawObjPrimsNop(void)
{
}

INCLUDE_ASM(fldGetPlayerCoordField50);
INCLUDE_ASM(fldGetPlayerCoordField50_0);
INCLUDE_ASM(fldEndMapView);

void fldSetQuestMapData(void *data)
{
    fldQuestMapData = data;
}

INCLUDE_ASM(fldReloadQuestFloor);
INCLUDE_ASM(fldSetQuestChunkKind);

s32 fldGetQuestChunkKind(void)
{
    return fldQuestChunkKind[0];
}

void fldSetQuestChunkValue(s32 value)
{
    fldQuestChunkValue = value;
}

s32 fldGetQuestChunkValue(void)
{
    return fldQuestChunkValue;
}

INCLUDE_ASM(fldSetQuestEncState);

void fldClearQuestEncState(void)
{
    fldQuestEncState = 0;
}

s32 fldGetQuestEncState(void)
{
    return fldQuestEncState;
}

INCLUDE_ASM(fldResetQuestState);
INCLUDE_ASM(fldCheckItemTaken);
INCLUDE_ASM(fldSetItemTaken);
INCLUDE_ASM(cmbLoadScriptProc);
INCLUDE_ASM(mapGetCurFloorName);
INCLUDE_ASM(evtGetCurPlaceLongName);
INCLUDE_ASM(mapGetFloorName);
INCLUDE_ASM(evtGetCurPlaceName);
INCLUDE_ASM(fldGetRoomMapName);
INCLUDE_ASM(qstGetMapName);
INCLUDE_ASM(fldGetMapBgmId);
INCLUDE_ASM(func_08981340);
INCLUDE_ASM(func_089813AC);

void fldTimerStop()
{
  fldTimerRunning = 0;
}

void fldPauseTimer()
{
  fldTimerRunning = 2;
}

void fldStartTimer()
{
  fldTimerRunning = 1;
}

s32 fldGetTimerFrames()
{
  return fldTimerFrames;
}

INCLUDE_ASM(fldTimerStartMove);

void fldTimerUpdateMove(void)
{
    if (fldTimerRunning && fldTimerFlag) {
        if (menuMoveUpdate(5, &fldTimerMove) == 0) {
            fldTimerFlag = 0;
        }
    }
}

INCLUDE_ASM(fldTimerDraw);
INCLUDE_ASM(encGetStepRate);
INCLUDE_ASM(fldInitPlayerPos);
INCLUDE_ASM(fldMapMarkCell);
INCLUDE_ASM(fldMarkPlayerCell);
INCLUDE_ASM(cmbDrawMap);
INCLUDE_ASM(fldSwapPrimBuf);

void fldMapViewDraw(void)
{
    fldSwapPrimBuf();
    cmbDrawMap(1);
}

INCLUDE_ASM(fldDraw);
INCLUDE_ASM(fldDebugPosSelectCalc);
INCLUDE_ASM(fldLoadMapTextureCalc);
INCLUDE_ASM(fldLoadMapTextureCalcB);
INCLUDE_ASM(fldLoadMapTexture);
INCLUDE_ASM(fldPlayMapBgm);
INCLUDE_ASM(fldUpdateSceneInit);
INCLUDE_ASM(fldUpdateScene);
INCLUDE_ASM(fldUpdateSceneUpdate);
INCLUDE_ASM(fldUpdatePlayerPos);
INCLUDE_ASM(fldUpdatePlayerTile);
INCLUDE_ASM(fldInitPlayer);
INCLUDE_ASM(fldSetupFloor);
INCLUDE_ASM(fldTimerStart);
INCLUDE_ASM(fldLoadMapObjs);
INCLUDE_ASM(fldChangeFloor);
INCLUDE_ASM(cmbLoadExitRoomFloor);
INCLUDE_ASM(fldLoadTexPage);
INCLUDE_ASM(fldMapViewInit);
INCLUDE_ASM(fldAllocMapWorkLarge);
INCLUDE_ASM(fldAllocMapWorkSmall);
INCLUDE_ASM(fldWaitFrames);
INCLUDE_ASM(fldLoadMap);
INCLUDE_ASM(fldWarp);
INCLUDE_ASM(fldWarpFade);
INCLUDE_ASM(fldPlayerInput);
INCLUDE_ASM(cmbUpdatePlayerMove);
INCLUDE_ASM(cmbUpdatePlayerFrame);
INCLUDE_ASM(sysModeFieldInit);

void dbgMenuUpdateProc(void)
{
    sysModeFieldInit(1);
    fldFreeMapWork();
}

void sysModeField(s32 a1)
{
    sysModeFieldInit(0);
    fldFreeMapWork();
}

INCLUDE_ASM(fldUpdateTurnInput);
INCLUDE_ASM(fldBuildMapTiles);
INCLUDE_ASM(fldSaveFloorState);
INCLUDE_ASM(fldInitFloorState);
INCLUDE_ASM(fldUpdateMapVisitProc);
INCLUDE_ASM(fldCalcMarkedCell);
INCLUDE_ASM(fldUnpackVisitBits);
INCLUDE_ASM(cmbLoadExitRoom);

cmbGetMapWork_t *cmbGetMapWork(void)
{
    return &cmbMapWork;
}

fldFloorState_t *sysGetModeFieldIndex(void)
{
    return &sysModeFieldIndex;
}

s32 fldGetMarkedCellX(void)
{
    return fldMarkedCellX;
}

s32 fldGetMarkedCellY(void)
{
    return fldMarkedCellY[0];
}

void cmbSaveMapWork(void)
{
    cmbMapWorkBackup = cmbMapWork;
}

void cmbRestoreMapWork(void)
{
    cmbMapWork = cmbMapWorkBackup;
}

INCLUDE_ASM(fldClearFloorVisited);
INCLUDE_ASM(menuDrawAreaMapCalc);
INCLUDE_ASM(fldGetFloorInfo);
INCLUDE_ASM(fldUpdateFloorVisited);
INCLUDE_ASM(fldFindFloorEntry);
INCLUDE_ASM(fldUpdateMapVisit);

void sysRunRequestLoad(void)
{
    cmbLoadExitRoom();
    fldUpdateMapVisit(0);
    fldWaitDebugWarpDraw();
}

INCLUDE_ASM(fldSelectFloorStep);
INCLUDE_ASM(fldBuildCurFloor);
INCLUDE_ASM(fldLoadMapWait);
