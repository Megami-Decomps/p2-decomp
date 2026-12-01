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

#ifdef NON_MATCHING
/* 5 of 109 words differ: retest */
s32 *dbgRotVecY(u32 *a1, s32 *a2, s16 a3)
{
    VECTOR v;
    MATRIX m;

    v.vx = a1[0] << 12;
    v.vy = a1[1] << 12;
    v.vz = a1[2] << 12;
    m = mapDrawModelValueD;
    m.m[0][0] = 4096;
    m.m[0][1] = 0;
    m.m[0][2] = 0;
    m.m[1][0] = 0;
    m.m[1][1] = 4096;
    m.m[1][2] = 0;
    m.m[2][0] = 0;
    m.m[2][1] = 0;
    m.m[2][2] = 4096;
    PushMatrix();
    SetRotMatrixY(a3, (s32 *)&m);
    ApplyMatrixLV(&m, &v, (VECTOR *)a2);
    PopMatrix();
    if (a2[0] < 0) {
        a2[0] = (a2[0] - 2048) / 4096;
    } else {
        a2[0] = (a2[0] + 2048) / 4096;
    }
    if (a2[2] < 0) {
        a2[2] = (a2[2] - 2048) / 4096;
    } else {
        a2[2] = (a2[2] + 2048) / 4096;
    }
    return a2;
}
#else
INCLUDE_ASM(dbgRotVecY);
#endif

void dbgClearCameraModeSet()
{
  dbgCameraMode.mode = 1;
}

INCLUDE_ASM(dbgClearCameraModeUpdate);
INCLUDE_ASM(dbgClearCameraModeSetB);

void dbgClearCameraMode()
{
  dbgCameraMode.mode = 0;
}

INCLUDE_ASM(dbgGetPadMoveVec);
INCLUDE_ASM(fldCameraGetZoom);
INCLUDE_ASM(dbgEventBgRotateCamera);
