#include "common.h"
#include "battle/btlBgm.h"
#include "battle/btlOrder.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"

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

s32 btlEcmPlaySe(s32 a1, s32 a2)
{
    return sndPlaySe(3, a1);
}

void btlSetBgmId(char a1)
{
    btlBgmId[0] = a1;
}

s32 btlSetBgmIdWait(void)
{
    return sndWait() != 0;
}
