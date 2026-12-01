#include "common.h"
#include "field/fldCamera.h"
#include "gte/gteMatrix.h"
#include "section/bss_0001.h"

INCLUDE_ASM(fldCameraInit);
INCLUDE_ASM(fldCameraUpdateSet);
INCLUDE_ASM(fldCameraUpdate);
INCLUDE_ASM(fldCameraCalcRotY);
INCLUDE_ASM(fldGetCameraRotY);
INCLUDE_ASM(func_088CF21C);
INCLUDE_ASM(fldCameraStepTurn);
INCLUDE_ASM(fldCameraSetCenter);
INCLUDE_ASM(fldCameraFocus);
INCLUDE_ASM(fldCameraStartZoom);
INCLUDE_ASM(fldCameraUpdateZoom);
INCLUDE_ASM(fldSetCameraView);
INCLUDE_ASM(fldCameraStartMove);
INCLUDE_ASM(fldCameraStartRotate);
INCLUDE_ASM(fldCameraStepRotate);
INCLUDE_ASM(fldCameraStepMove);
INCLUDE_ASM(fldCameraSetOffset);

s32 fldGetDirFromVector(s32 a1, s32 a2)
{
    s32 v = ratan2(a1 << 12, a2 << 12);

    if (v < 0) {
        v += 0x1000;
    }
    return ((v + 128) / 512 + 4) % 8;
}

INCLUDE_ASM(dbgRotVecY);

void dbgClearCameraModeSet()
{
  dbgCameraMode = 1;
}

INCLUDE_ASM(dbgClearCameraModeUpdate);
INCLUDE_ASM(dbgClearCameraModeSetB);

void dbgClearCameraMode()
{
  dbgCameraMode = 0;
}

INCLUDE_ASM(dbgGetPadMoveVec);
INCLUDE_ASM(fldCameraGetZoom);
INCLUDE_ASM(dbgEventBgRotateCamera);
