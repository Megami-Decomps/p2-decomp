#include "common.h"
#include "casino/bngBingo.h"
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

void fldCmd_WaitEventSound(s32 *a1, u8 *a2)
{
    *a2 = 3;
    if (sndCheckEventSound(scrGetArgValue(*a1))) {
        *a2 = 2;
    }
}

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
