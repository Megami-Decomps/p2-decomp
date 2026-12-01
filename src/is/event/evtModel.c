#include "common.h"
#include "battle/btlPersona.h"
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

fldCmdTableWorkO_t *evtDrawModelCalc(s16 a1)
{
    fldCmdTableWorkO_t *i;

    for (i = evtModelPool->animData[0].pos; i; i = i->next) {
        if (i->value == a1)
            return i;
    }
    return NULL;
}

INCLUDE_ASM(func_089B623C);
INCLUDE_ASM(evtDrawModel);
INCLUDE_ASM(evtDrawModelObj);
INCLUDE_ASM(evtModelPoolInit);
INCLUDE_ASM(evtModelPoolInitProc);
INCLUDE_ASM(evtModelPoolInitInit);
INCLUDE_ASM(evtDrawModels);
