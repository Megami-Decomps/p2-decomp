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

evtModelNode_t *evtDrawModelCalc(s16 id)
{
    evtModelNode_t *i;

    for (i = evtModelPool->head; i; i = i->next) {
        if (i->id == id)
            return i;
    }
    return NULL;
}

INCLUDE_ASM(fldFindModelAnim);
INCLUDE_ASM(evtDrawModel);
INCLUDE_ASM(evtDrawModelObj);
INCLUDE_ASM(evtModelPoolInit);
INCLUDE_ASM(evtModelPoolInitProc);
INCLUDE_ASM(evtModelPoolInitInit);
INCLUDE_ASM(evtDrawModels);
