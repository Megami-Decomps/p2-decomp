#include "common.h"
#include "event/evtScript.h"
#include "field/fldCmdModel.h"
#include "sound/sndControl.h"

INCLUDE_ASM(fldCmd_StopEventSound);
INCLUDE_ASM(fldCmd_WaitEventSound);
INCLUDE_ASM(fldCmd_GetBgmId);

void fldCmd_PlayEventSound(s32 *a1, u8 *a2)
{
    fldDrawObjsWork_t *CharaObj;

    CharaObj = scrGetArgValue(*a1);
    sndPlayEventSound(CharaObj);
    *a2 = 3;
}

INCLUDE_ASM(fldCmd_MDLMOV);
INCLUDE_ASM(fldCmd_MDLROT);
INCLUDE_ASM(fldCmd_MDLWAIT);
INCLUDE_ASM(fldCmd_MDLSTOP);
INCLUDE_ASM(fldCmd_MDLONOFF);
INCLUDE_ASM(fldCmd_MAPOFF);
INCLUDE_ASM(fldCmd_MAPON);
