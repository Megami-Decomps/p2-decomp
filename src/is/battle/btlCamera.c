#include "common.h"
#include "battle/btlCamera.h"
#include "section/bss_0001.h"

MATRIX *btlGetViewMatrix(void)
{
    return &btlViewMatrix;
}

INCLUDE_ASM(btlGetViewMatrixSet);
INCLUDE_ASM(btlGetCameraPos);
INCLUDE_ASM(btlCameraUpdate);
INCLUDE_ASM(btlCameraCheckBusy);
INCLUDE_ASM(btlEcmCheckCameraTurnGet);
INCLUDE_ASM(btlCameraStartRotate);

s32 btlEcmCmdCameraGet(void)
{
    return btlCameraWork->angle;
}

INCLUDE_ASM(btlCameraCalcOffset);
INCLUDE_ASM(btlCameraMoveTo);
INCLUDE_ASM(btlCameraMoveToProc);
INCLUDE_ASM(btlCameraMoveToProcB);
INCLUDE_ASM(btlCameraSetShakeProc);
INCLUDE_ASM(btlCameraSetShakeProcB);
INCLUDE_ASM(btlCameraSetShake);

void btlDrawEffectNodesSetB(VECTOR *a1)
{
    *a1 = btlDebugWork;
}

void btlCameraSetShakeNop(void)
{
}

INCLUDE_ASM(btlCameraInit);
INCLUDE_ASM(btlCameraStopShake);
INCLUDE_ASM(btlCameraSetTargetOffset);
INCLUDE_ASM(btlCameraSetTargetOffsetProc);
INCLUDE_ASM(btlClearLightsProc);
INCLUDE_ASM(btlUpdateFrameProc);
INCLUDE_ASM(btlUpdateFrameProcB);
INCLUDE_ASM(btlClearLights);
INCLUDE_ASM(btlAddLight);
INCLUDE_ASM(btlLightSetFade);
INCLUDE_ASM(btlLightSetColor);
INCLUDE_ASM(btlUpdateLightsDraw);
INCLUDE_ASM(btlUpdateLights);

void btlCameraStopShakeNop(void)
{
}

void btlSetBgmStartChannel(s32 a1)
{
    btlBgmStartChannel = a1;
}

s32 btlGetBgmStartChannel(void)
{
    return btlBgmStartChannel;
}

s32 btlGetBgmStartChannelCalc(void)
{
    s32 result;

    result = 15;
    if (btlBgmStartChannel == 1)
        return result;
    return 1;
}
