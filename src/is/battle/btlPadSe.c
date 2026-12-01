#include "common.h"
#include "battle/btlCamera.h"
#include "battle/btlOrder.h"
#include "battle/btlPadSe.h"
#include "section/bss_0001.h"

s32 btlSetBgmIdCalc(void) {
    return btlBgmStartChannel == 1 ? 15 : 1;
}

s32 btlPlayPadSeStubCalc(s32 id) {
    return (btlBgmStartChannel == 1 ? 15 : 1) + id + 1;
}

s32 btlPlayPadSeStub(s32 id) {
    s32 ret = 0;

    if (id != -1) {
        btlGetScratchBufNopB(id);
        ret = 1;
    }
    return ret;
}

s32 btlPlayPadSeStubProc(s32 a, s32 b, s32 c) {
    s32 handle = sndFadePreRetProc(a, b);

    if (handle == -1) {
        return 0;
    }
    if (c == -1) {
        btlGetScratchBufNopB(handle);
    } else {
        btlGetScratchBufNopD(handle, c);
    }
    return 1;
}

s32 btlEcmPlaySeRet1(void) {
    return 1;
}
