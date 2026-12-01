#include "common.h"
#include "debug/dbgMenu.h"
#include "event/evtScript.h"
#include "field/fldCmdModel.h"
#include "field/mapRoom.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"

void fldCmd_StopEventSound(s32 *a1, u8 *a2)
{
    if (fldLocation.sndEventSoundOn) {
        sndStopStream(0);
    } else {
        sndStopEventSound(scrGetArgValue(*a1));
    }
    *a2 = 3;
}

#ifdef NON_MATCHING
/* 3 of 17 words differ: nonmatch 3: target fills the beqz delay slot with result=2, ours emits li after; tried local result var and early assign */
s32 fldCmd_WaitEventSound(s32 *a1, u8 *a2)
{
    s32 result;
    s32 busy;

    *a2 = 3;
    busy = sndCheckEventSound(scrGetArgValue(*a1)) == 0;
    result = 2;
    if (!busy) {
        *a2 = 2;
    }
    return result;
}
#else
INCLUDE_ASM(fldCmd_WaitEventSound);
#endif

INCLUDE_ASM(fldCmd_GetBgmId);

void fldCmd_PlayEventSound(s32 *a1, u8 *a2)
{
    fldDrawObjsWork_t *CharaObj;

    CharaObj = scrGetArgValue(*a1);
    sndPlayEventSound(CharaObj);
    *a2 = 3;
}

INCLUDE_ASM(fldCmd_MDLMOV);

void fldCmd_MDLROT(fldCmdMDLROTWork_t *a1, u8 *a2)
{
    mapModelStartRot(mapGetModelRec(a1->model), a1->rotX, a1->rotY, a1->rotZ, a1->frames, a1->valueF, a2);
}

void fldCmd_MDLWAIT(s32 *a1, u8 *a2)
{
    *a2 = fldMdlGetWaitState(mapGetModelRec(*a1));
}

INCLUDE_ASM(fldCmd_MDLSTOP);
INCLUDE_ASM(fldCmd_MDLONOFF);
INCLUDE_ASM(fldCmd_MAPOFF);
INCLUDE_ASM(fldCmd_MAPON);
