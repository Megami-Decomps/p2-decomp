#include "common.h"
#include "battle/btlBgm.h"
#include "battle/btlOrder.h"

INCLUDE_ASM(btlGetBgmStartChannelProc);
INCLUDE_ASM(btlGetBgmStartChannelRun);

s32 btlPlayPadSeAltFuncProc(s32 a1)
{
    if (a1 >= 0) {
        sndStop();
        return 1;
    }
    return 0;
}

s32 btlEcmPlaySeProc(s32 a1)
{
    if (a1 >= 0) {
        sndFadeOut();
        return 1;
    }
    return 0;
}

INCLUDE_ASM(btlResultRunBannerProcB);
INCLUDE_ASM(btlEcmPlaySe);
INCLUDE_ASM(btlSetBgmId);
INCLUDE_ASM(btlSetBgmIdWait);
