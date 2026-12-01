#include "common.h"
#include "event/evtScript.h"
#include "field/fldCmdModel.h"
#include "sound/sndControl.h"

INCLUDE_ASM(fldCmd_StopEventSound);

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
INCLUDE_ASM(fldCmd_MDLROT);
INCLUDE_ASM(fldCmd_MDLWAIT);
INCLUDE_ASM(fldCmd_MDLSTOP);
INCLUDE_ASM(fldCmd_MDLONOFF);
INCLUDE_ASM(fldCmd_MAPOFF);
INCLUDE_ASM(fldCmd_MAPON);
