#include "common.h"
#include "dungeon/cmbMap.h"
#include "event/evtModelList.h"
#include "field/fldBg.h"
#include "lib/libc/libc.h"
#include "lib/sceGum/sceGum.h"
#include "lib/sceGum/sceGumScale.h"
#include "section/bss_0001.h"
#include "system/sysMain.h"

#ifdef NON_MATCHING
/* 6 of 19 words differ: retest */
void evtInitBgWork(evtBgWork_t *a1)
{
    evtBgWork = a1;
    evtInitBgWorkUnread = a1;
    a1->pool = evtPoolInit(a1 + 1, 0x120, 36);
    a1->tail = a1;
    a1->head = NULL;
}
#else
INCLUDE_ASM(evtInitBgWork);
#endif

INCLUDE_ASM(dbgModelEditUpdateInit);
INCLUDE_ASM(dbgModelEditUpdateProc);

void mapDrawBgObjCalc(u8 a1)
{
    evtCModelEdit_t *head;

    head = evtBgWork->head;
    while (head) {
        head->flags = a1;
        head = head->next;
    }
}

INCLUDE_ASM(dbgEditSaveEmkProc);
INCLUDE_ASM(mapDrawBgObj);
INCLUDE_ASM(evtDrawBgObjs);
INCLUDE_ASM(evtInitBgEntries);

void evtInitBgEntriesProc(void)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        evtFindPoolObjDraw(i, 0, i + 480, 256, 1);
    }
}

INCLUDE_ASM(evtInitBgEntriesProcB);
INCLUDE_ASM(evtInitBgEntriesProcC);
INCLUDE_ASM(fldStartRasterDraw);
INCLUDE_ASM(fldStartRasterProc);
INCLUDE_ASM(fldStartRasterProcB);
INCLUDE_ASM(fldStartRasterSet);
INCLUDE_ASM(fldStartRasterProcC);
INCLUDE_ASM(fldStartRasterProcD);

void evtWorkInitInit(void)
{
    memset(&fldRasterOn, 0, 0xC08u);
    fldRasterOn[0] = 0;
}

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
