#include "common.h"
#include "event/evtModel.h"

INCLUDE_ASM(fldGetMemberRecUpdate);
INCLUDE_ASM(fldCheckActRoll);
INCLUDE_ASM(fldRollPerNum);

void fldResetSpotlightIndex(void)
{
    fldSpotlightIndex = -1;
}

INCLUDE_ASM(fldDrawSpotlight);
INCLUDE_ASM(fldSpotlightSet);
INCLUDE_ASM(evtDrawModelProc);
INCLUDE_ASM(evtDrawModelProcB);
INCLUDE_ASM(evtDrawModelSet);
INCLUDE_ASM(evtDrawModelCalc);
INCLUDE_ASM(func_089B623C);
INCLUDE_ASM(evtDrawModel);
INCLUDE_ASM(evtDrawModelObj);
INCLUDE_ASM(evtModelPoolInit);
INCLUDE_ASM(evtModelPoolInitProc);
INCLUDE_ASM(evtModelPoolInitInit);
INCLUDE_ASM(evtDrawModels);
