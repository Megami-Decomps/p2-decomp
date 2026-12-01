#include "common.h"
#include "battle/btlEncounter.h"

INCLUDE_ASM(btlRunVoiceLoadFunc);
INCLUDE_ASM(btlVoiceLoadFuncsProcId0);
INCLUDE_ASM(btlRunVoiceLoadFuncUpdate);
INCLUDE_ASM(btlVoiceLoadFuncsProcId1);
INCLUDE_ASM(btlRunVoiceLoadFuncUpdateB);
INCLUDE_ASM(btlVoiceLoadFuncsProcId2);
INCLUDE_ASM(btlFreeEncounterResClearFieldDraw);
INCLUDE_ASM(btlFreeEncounterResClearFieldProc);

void btlFreeEncounterResClearField2(btlEncounterResClearField2Work_t *work)
{
    work->value = 0;
}

INCLUDE_ASM(btlFreeEncounterResSetField2);
INCLUDE_ASM(btlFreeEncounterResSetFieldUpdate);
INCLUDE_ASM(btlFreeEncounterResSetFieldUpdateB);
INCLUDE_ASM(btlFreeEncounterResClearFieldBProc);

void btlFreeEncounterResClearField2B(btlEncounterResClearField2BWork_t *a1)
{
    a1->value = 0;
}

void btlFreeEncounterResSetField2B(btlEncounterResSetField2BWork_t *a1)
{
    a1->flag = 1;
}

INCLUDE_ASM(btlVoiceLoadFuncsProcId3);
INCLUDE_ASM(btlFreeEncounterResSetFieldBUpdate);
INCLUDE_ASM(btlSelectTargetProc);
INCLUDE_ASM(btlFreeEncounterResClearFieldCDraw);
INCLUDE_ASM(btlFreeEncounterResClearFieldCProc);

void btlFreeEncounterResClearField2C(btlEncounterResClearField2CWork_t *a1)
{
    a1->value = 0;
}

void btlFreeEncounterResSetField2C(btlEncounterResSetField2CWork_t *a1)
{
    a1->flag = 1;
}
