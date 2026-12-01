#include "common.h"
#include "contact/comSelect.h"
#include "field/fldAutoMap.h"
#include "field/fldMain.h"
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
INCLUDE_ASM(fldGetTexPagePicture);
INCLUDE_ASM(fldSetTexPage);
INCLUDE_ASM(fldApplyTexPageFT4);
INCLUDE_ASM(fldApplyTexPageGT4);
INCLUDE_ASM(fldApplyTexPageFT3);
INCLUDE_ASM(fldApplyTexPageGT3);
INCLUDE_ASM(fldGetTexture);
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

INCLUDE_ASM(fldRotateByPlayerDir);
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
INCLUDE_ASM(fldTimerUpdateMove);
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

s32 *sysGetModeFieldIndex(void)
{
    return &sysModeFieldIndex;
}

s32 fldGetMarkedCellX(void)
{
    return fldMarkedCellX;
}

INCLUDE_ASM(fldGetMarkedCellY);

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
