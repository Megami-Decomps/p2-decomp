#include "common.h"
#include "contact/comCmd.h"
#include "contact/comScript.h"

INCLUDE_ASM(comInitForBattle);
INCLUDE_ASM(comUpdateFrame);
INCLUDE_ASM(btlUpdateFrameProcC);
INCLUDE_ASM(comInit);

void j_comAddScriptLoadEntry(void)
{
    comAddScriptLoadEntry();
}

INCLUDE_ASM(btlPlayIntroProcC);

char *j_comInitScriptLoad(void)
{
    return comInitScriptLoad();
}

void comInitNop(void)
{
}

void j_comSetSpriteFlag(void)
{
    comSetSpriteFlag();
}

INCLUDE_ASM(comStartScriptTask);
INCLUDE_ASM(comUpdateScriptTask);
INCLUDE_ASM(comSetFrameRate);
INCLUDE_ASM(comResetScene);
