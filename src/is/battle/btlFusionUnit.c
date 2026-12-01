#include "common.h"
#include "battle/btlFusionUnit.h"
#include "battle/frmForm.h"

INCLUDE_ASM(btlFusionUnitUpdate);
INCLUDE_ASM(btlFusionSetUnitsProc);
INCLUDE_ASM(btlFusionSetUnitsProcB);
INCLUDE_ASM(btlFusionSetUnitsProcC);
INCLUDE_ASM(btlFusionSetUnits);
INCLUDE_ASM(btlFusionCreateUnit);
INCLUDE_ASM(btlFusionCreateUnitsTask);
INCLUDE_ASM(btlFusionUnitInit);
INCLUDE_ASM(btlResultRunBannerProc);
INCLUDE_ASM(btlEcmCmdPcomeProc);
INCLUDE_ASM(btlFusionUnitInitProc);
INCLUDE_ASM(btlPlayDefeatSound);

void btlSeqCmdKillUnitProc(btlVoiceLoadFuncsWork_t *a1)
{
    a1->task = btlUpdateUnitDefeat;
    a1->flags = (void *)256;
    a1->scale = NULL;
    frmInitTaskListProc(a1);
}

void btlSeqCmdKillUnitProcB(btlVoiceLoadFuncsWork_t *a1)
{
    a1->task = j_btlUpdateUnitDefeat;
    a1->flags = (void *)256;
    a1->scale = NULL;
    frmInitTaskListProc(a1);
}

INCLUDE_ASM(btlUpdateUnitDefeat);

void j_btlUpdateUnitDefeat(btlResClearFieldCDrawWork_t *btlWork8917DA4)
{
    btlUpdateUnitDefeat(btlWork8917DA4);
}

INCLUDE_ASM(btlEcmPatackTaskProc);
INCLUDE_ASM(btlGetViewMatrixUpdate);
