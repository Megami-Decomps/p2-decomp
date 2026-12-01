#include "common.h"
#include "battle/btlPreload.h"

INCLUDE_ASM(fldObjShadowSetPosDraw);
INCLUDE_ASM(btlClearEncounterProc);
INCLUDE_ASM(btlClearEncounter);
INCLUDE_ASM(btlSetEffectSeenProc);
INCLUDE_ASM(btlSetEffectSeenProcB);
INCLUDE_ASM(btlSetEffectSeen);

void j_btlClearEncounter(void)
{
    btlClearEncounter();
}

INCLUDE_ASM(sysSetupPartyStats);
INCLUDE_ASM(btlClearEffectSeen);
INCLUDE_ASM(btlCheckEffectSeen);
INCLUDE_ASM(sysGameResetUnits);
INCLUDE_ASM(btlAreaPackLoadEntryCalc);
INCLUDE_ASM(btlAreaPackLoadEntryProc);
INCLUDE_ASM(btlAreaPackLoadEntry);
INCLUDE_ASM(btlStartAreaPackLoad);
INCLUDE_ASM(btlPreloadUpdate);
INCLUDE_ASM(btlCheckPreloadBusy);
INCLUDE_ASM(btlStartPreload);

void sysGameResetUnitsNop(void)
{
}

INCLUDE_ASM(frmLoadModelCbProc);
INCLUDE_ASM(frmLoadModelCbProcB);
INCLUDE_ASM(frmLoadModelCbProcC);
INCLUDE_ASM(btlPreloadEntry);
INCLUDE_ASM(sysUpdatePartyList);
INCLUDE_ASM(btlUpdatePreload);
