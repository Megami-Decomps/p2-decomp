#include "common.h"
#include "field/fldBg.h"
#include "section/bss_0001.h"

INCLUDE_ASM(evtInitBgWork);
INCLUDE_ASM(dbgModelEditUpdateInit);
INCLUDE_ASM(dbgModelEditUpdateProc);
INCLUDE_ASM(mapDrawBgObjCalc);
INCLUDE_ASM(dbgEditSaveEmkProc);
INCLUDE_ASM(mapDrawBgObj);
INCLUDE_ASM(evtDrawBgObjs);
INCLUDE_ASM(evtInitBgEntries);
INCLUDE_ASM(evtInitBgEntriesProc);
INCLUDE_ASM(evtInitBgEntriesProcB);
INCLUDE_ASM(evtInitBgEntriesProcC);
INCLUDE_ASM(fldStartRasterDraw);
INCLUDE_ASM(fldStartRasterProc);
INCLUDE_ASM(fldStartRasterProcB);
INCLUDE_ASM(fldStartRasterSet);
INCLUDE_ASM(fldStartRasterProcC);
INCLUDE_ASM(fldStartRasterProcD);
INCLUDE_ASM(evtWorkInitInit);
INCLUDE_ASM(evtDrawProc);
INCLUDE_ASM(fldStartRaster);
INCLUDE_ASM(mapSetProjection);
INCLUDE_ASM(dbgBattleInit);
INCLUDE_ASM(dbgBattleFindFormation);
INCLUDE_ASM(dbgBattleMenu);
INCLUDE_ASM(dbgBattleStart);
INCLUDE_ASM(frmConvertModelClutSet);
INCLUDE_ASM(frmConvertModelClutSetB);

void frmConvertModelClutSetC(s32 a1, s32 a2)
{
    drawTexBankTable[a1].cbp = a2;
}

INCLUDE_ASM(frmConvertModelClut);
INCLUDE_ASM(frmConvertModelClutCalc);
INCLUDE_ASM(frmConvertModelClutSetD);
INCLUDE_ASM(frmConvertModelClutSetE);

s32 frmConvertModelClutGet(s32 a1)
{
    return drawTexBankTable[a1].texAddr;
}

INCLUDE_ASM(drawCmdDrawBankTexGet);
INCLUDE_ASM(frmLoadModelEntryProc);
INCLUDE_ASM(drawCmdDrawBankTex);

s32 drawCmdDrawBankTexFlat(drawCmd_t *a1)
{
    return drawCmdDrawBankTex(a1, 1);
}

s32 drawCmdDrawBankTexGouraud(drawCmd_t *a1)
{
    return drawCmdDrawBankTex(a1, 0);
}

INCLUDE_ASM(drawCmdDrawPictureTex);
INCLUDE_ASM(btlFreeBnpEntryCalc);
