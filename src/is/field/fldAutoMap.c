#include "common.h"
#include "field/fldAutoMap.h"

INCLUDE_ASM(menuResetWinModes);
INCLUDE_ASM(menuGetWinMode);
INCLUDE_ASM(menuSetWinMode);
INCLUDE_ASM(fldSelectFloorStepProc);
INCLUDE_ASM(menuDrawAreaFloor);
INCLUDE_ASM(menuDrawAreaMark);
INCLUDE_ASM(menuDrawAreaMapIcon);
INCLUDE_ASM(mapGetTileAttr);
INCLUDE_ASM(menuClearWinModes);
INCLUDE_ASM(func_089A3944);
INCLUDE_ASM(func_089A3980);
INCLUDE_ASM(fldDrawPlaceNameDraw);
INCLUDE_ASM(fldGetDebugWarpFlagProc);
INCLUDE_ASM(fldGetDebugWarpFlag);
INCLUDE_ASM(fldBuildVisitGrid);
INCLUDE_ASM(fldEnterMap);
INCLUDE_ASM(fldStartAutoMapDraw);
INCLUDE_ASM(fldSetNpcPlaceModeSet);

void qstTriggerMapInitSet(void)
{
    fldDebugPosSelectValueD = 1;
}

void fldSetNpcPlaceMode(s32 a1)
{
    fldNpcPlaceMode = a1;
}

void qstNpcPlaceTargetInitSet(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6)
{
    fldMapEntered = 1;
}

void fldSetFreeStaListEndSet(void)
{
    fldDebugPosSelectFlagD = 1;
}

void fldSetFreeStaListEnd()
{
  fldFreeStaListEnd = 1;
}

void fldSetFreeStaListEndSetB(void)
{
    fldObjReload = 1;
}

void fldClearObjReload(void)
{
    fldObjReload = 0;
}

INCLUDE_ASM(mapSetCursor);
INCLUDE_ASM(mapGetCursor);

void mapClearCursor(s32 a1)
{
  mapCursor = 0;
}

void qstNpcPlaceTargetUpdateSet(void)
{
    fldDebugPosSelectFlagC = 1;
}

INCLUDE_ASM(fldResumeMapDraw);
INCLUDE_ASM(fldPauseMapDraw);

s32 fldGetMapDrawPaused(void)
{
    return fldMapDrawPaused;
}

INCLUDE_ASM(fldSelectFloorInput);
INCLUDE_ASM(fldTriggerMapFree);
INCLUDE_ASM(fldDebugMoveCursor);

void fldSetEditPosMode(s32 a1)
{
    fldEditPosMode = a1;
}

INCLUDE_ASM(qstGetMapCursor);

s32 fldGetMapReady(void)
{
    return fldMapReady;
}

s32 *qstGetEditPos(void)
{
    return &qstEditPos;
}

void fldSetCursorDrawMode(s32 a1)
{
    fldCursorDrawMode = a1;
}

INCLUDE_ASM(qstDrawInfoPanelDraw);
INCLUDE_ASM(qstSetMapCursor);
INCLUDE_ASM(qstGetPos);
INCLUDE_ASM(qstSetPos);
INCLUDE_ASM(qstSetPosSet);
INCLUDE_ASM(fldGetMapGridSize);
INCLUDE_ASM(fldGetMapRoom);

s32 fldGetMapId(void)
{
    return fldMapId;
}

INCLUDE_ASM(fldGetCameraView);

s32 fldGetTriggerWork()
{
  return fldTriggerWork;
}

INCLUDE_ASM(fldSetFloor);
INCLUDE_ASM(qstPictureLoadRoom);
INCLUDE_ASM(qstGetPos_0);
INCLUDE_ASM(qstStartAutoMap);
INCLUDE_ASM(fldExitMap);
INCLUDE_ASM(qstGetDebugWarpPos);
INCLUDE_ASM(qstGetDebugWarpPosRun);
INCLUDE_ASM(fldWaitDebugWarpDraw);
INCLUDE_ASM(fldWaitDebugWarp);
INCLUDE_ASM(qstGetEditPosXyz);
INCLUDE_ASM(fldDrawPlaceName);
INCLUDE_ASM(fldCheckCellBlocked);
INCLUDE_ASM(qstTriggerMapUpdateProc);
INCLUDE_ASM(qstPictureWaitConfirm);
INCLUDE_ASM(qstWaitWarp);
INCLUDE_ASM(menuShowPlaceName);
INCLUDE_ASM(menuWinMapRestore);
INCLUDE_ASM(menuWinUpdateMap);
INCLUDE_ASM(fldStartEditPos);
INCLUDE_ASM(fldLeaveMap);
INCLUDE_ASM(qstTriggerPosExit);
INCLUDE_ASM(fldDebugWarp);
INCLUDE_ASM(evtPlaceNameStartOut);
INCLUDE_ASM(evtPlaceNameStartOutProc);
INCLUDE_ASM(menuPlaceNameSetMode);
INCLUDE_ASM(evtPlaceNameSetMode);
INCLUDE_ASM(menuStartPlaceNameMove);
INCLUDE_ASM(fldStepFloor);
INCLUDE_ASM(fldDrawFloorLabel);
INCLUDE_ASM(qstTriggerPosLoadRoom);
INCLUDE_ASM(fldDebugPosSelect);
INCLUDE_ASM(fldGetMapTileKind);
INCLUDE_ASM(menuDrawAutoMapCells);
INCLUDE_ASM(menuDrawAreaMap);
INCLUDE_ASM(fldDrawAutoMap);
INCLUDE_ASM(menuDrawAreaInfo);
