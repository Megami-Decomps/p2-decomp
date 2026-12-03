#include "common.h"
#include "battle/btlCamera.h"
#include "section/bss_0001.h"

btlCalcEffectNodeMatrixWork_t *btlGetViewMatrix(void)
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

#ifdef NON_MATCHING
/* 3 of 11 words differ: nonmatch 3: store order only (retail sw 12,0,4,8 with load regs a1,a2,a3,v1); likely a 16-byte struct copy, needs btlDebugWork typed s32[4]/vector (header s32[1], header_gaps.tsv); tried Hex-Rays order and all-locals */
void btlDrawEffectNodesSetB(s32 *a1)
{
    s32 v0 = btlDebugWork[0];
    s32 v1 = btlDebugWork[1];
    s32 v2 = btlDebugWork[2];
    s32 v3 = btlDebugWork[3];

    a1[3] = v3;
    a1[0] = v0;
    a1[1] = v1;
    a1[2] = v2;
}
#else
INCLUDE_ASM(btlDrawEffectNodesSetB);
#endif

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

void btlSetBgmStartChannel(s32 (*a1)())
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
