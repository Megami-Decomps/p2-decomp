#include "common.h"
#include "battle/frmForm.h"
#include "contact/comUnitLists.h"
#include "section/bss_0001.h"

INCLUDE_ASM(comBuildUnitLists);
INCLUDE_ASM(comCompareUnitListMaxCalc);
INCLUDE_ASM(comCompareUnitListMax);
INCLUDE_ASM(comResetUnitObjs);
INCLUDE_ASM(comCmdSTTSCHGProcB);
INCLUDE_ASM(comGetUnitCmdList);
INCLUDE_ASM(comRollEnemyItemDrop);
INCLUDE_ASM(comCheckUnitSelectable);
INCLUDE_ASM(comCheckUnitStatus);
INCLUDE_ASM(comStartUnitHpChange);
INCLUDE_ASM(comStartUnitHpChangeProc);

s32 btlEcmSetUnitStatusAnim(void)
{
    return frmSetUnitStatusAnim();
}

INCLUDE_ASM(btlEcmSetUnitStatusAnimProc);
INCLUDE_ASM(btlEcmSetUnitStatusAnimRetSet);

s32 btlEcmSetUnitStatusAnimRet0(void)
{
    return 0;
}

void btlEcmSetUnitStatusAnimNop(void)
{
}

INCLUDE_ASM(comGetTargetUnits);
INCLUDE_ASM(comInitUnitLists);
INCLUDE_ASM(comInitUnitListsProc);
INCLUDE_ASM(comCmdICONRESETProc);
INCLUDE_ASM(comGetUnitName);
INCLUDE_ASM(comGetArcana);
INCLUDE_ASM(gwGetDemonArcanaName);
INCLUDE_ASM(gwCheckItemCountMax);
INCLUDE_ASM(gwGetItemCount);
INCLUDE_ASM(gwAddItem);
INCLUDE_ASM(gwGetItemMesName);
INCLUDE_ASM(gwCheckMoneyMax);

s32 gwGetMoney()
{
  return sysGameWork.money;
}

INCLUDE_ASM(comAddMoney);
INCLUDE_ASM(comCmdMXCNTJMPGet);
INCLUDE_ASM(gwGetMoneyCalc);
INCLUDE_ASM(fldGetLocationRun);
INCLUDE_ASM(fldGetLocation);

s32 fldGetLocationCalc(const void *a, const void *b)
{
    u32 v2 = *(const u16 *)a;
    u32 v3 = *(const u16 *)b;

    if (v2 < v3) {
        return 1;
    }
    if (v2 > v3) {
        return -1;
    }
    return 0;
}

INCLUDE_ASM(comAddCancelId);
