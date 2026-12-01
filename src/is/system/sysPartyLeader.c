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

frmInitEnableMapWork_t *sysCheckPartyLeaderProcH(btlResClearFieldCDrawWork_t *btlWork8917DA4)
{
  frmInitEnableMapWork_t *result;
  btlWork8917DA4->unitTaskNop = btlFusionUnitUpdateDraw;
  result = frmFindUnitTask(btlWork8917DA4);
  if (result)
    return (frmInitEnableMapWork_t *)frmEnableListRun(btlWork8917DA4);
  return result;
}

INCLUDE_ASM(sysCheckPartyLeaderProcI);
INCLUDE_ASM(sysCheckPartyLeaderProcJ);
INCLUDE_ASM(sysCheckPartyLeaderDraw);
INCLUDE_ASM(btlFusionUnitUpdateDraw);
INCLUDE_ASM(btlFusionUnitUpdateDrawB);
