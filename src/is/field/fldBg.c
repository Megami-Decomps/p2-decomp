#include "common.h"
#include "dungeon/cmbMap.h"
#include "field/fldBg.h"
#include "lib/sceGum/sceGum.h"
#include "lib/sceGum/sceGumScale.h"
#include "section/bss_0001.h"
#include "system/sysMain.h"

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

void evtDrawProc(void)
{
    if (fldRasterOn[0]) {
        cmbDrawMapUpdate(&mapProjection);
    }
}

INCLUDE_ASM(fldStartRaster);

#ifdef NON_MATCHING
/* 12 of 59 words differ: only the 6 float literal relocs differ (.rodata.cst4 vs lit_F*_08c128d8..ec); code matches. Needs lit decls (header_gaps) or fldBg as data unit */
void mapSetProjection(void)
{
    ScePspFVector3 scale;

    if (fldRasterOn[0]) {
        sceGumMatrixMode(GU_PROJECTION);
        sceGumPushMatrix();
        sceGumLoadIdentity();
        scale.x = mapProjection.projectionPos * 0.00024414062f;
        scale.y = mapProjection.scaleY * 0.00024414062f;
        scale.z = mapProjection.scaleZ * 0.00024414062f;
        sceGumPerspective(sysGuGetFovDeg() * 3.1415927f / 180.0f, 1.7647059f, 1.0f, 1000000.0f);
        sceGumScale(&scale);
        sceGumStoreMatrix(&sysGuProjMatrix);
        sceGumPopMatrix();
        sceGumMatrixMode(GU_MODEL);
        sceGumLoadIdentity();
    }
}
#else
INCLUDE_ASM(mapSetProjection);
#endif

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
