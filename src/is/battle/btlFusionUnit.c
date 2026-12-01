#include "common.h"
#include "battle/btlFusionUnit.h"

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
INCLUDE_ASM(btlSeqCmdKillUnitProc);
INCLUDE_ASM(btlSeqCmdKillUnitProcB);
INCLUDE_ASM(btlUpdateUnitDefeat);

void j_btlUpdateUnitDefeat(btlResClearFieldCDrawWork_t *btlWork8917DA4)
{
    btlUpdateUnitDefeat(btlWork8917DA4);
}

INCLUDE_ASM(btlEcmPatackTaskProc);
INCLUDE_ASM(btlGetViewMatrixUpdate);
