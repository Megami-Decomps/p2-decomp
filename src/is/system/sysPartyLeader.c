#include "common.h"
#include "battle/frmForm.h"
#include "system/sysPartyLeader.h"

INCLUDE_ASM(sysCheckPartyLeaderProc);
INCLUDE_ASM(sysCheckPartyLeaderProcB);
INCLUDE_ASM(sysCheckPartyLeaderLoad);
INCLUDE_ASM(sysCheckPartyLeaderProcC);
INCLUDE_ASM(sysCheckPartyLeaderProcD);
INCLUDE_ASM(sysCheckPartyLeaderProcE);

frmInitEnableMapWork_t *sysCheckPartyLeaderProcF(btlResClearFieldCDrawWork_t *a1)
{
  frmInitEnableMapWork_t *result;
  a1->unitTaskNop = sysCheckPartyLeaderDraw;
  result = frmFindUnitTask(a1);
  if (result)
    return (frmInitEnableMapWork_t *)frmEnableListRun(a1);
  return result;
}

INCLUDE_ASM(sysCheckPartyLeaderProcG);
INCLUDE_ASM(sysCheckPartyLeaderProcH);
INCLUDE_ASM(sysCheckPartyLeaderProcI);
INCLUDE_ASM(sysCheckPartyLeaderProcJ);
INCLUDE_ASM(sysCheckPartyLeaderDraw);
INCLUDE_ASM(btlFusionUnitUpdateDraw);
INCLUDE_ASM(btlFusionUnitUpdateDrawB);
