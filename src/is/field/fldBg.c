#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlMain.h"
#include "battle/btlOrder.h"
#include "casino/bngBingo.h"
#include "debug/dbgMenu.h"
#include "debug/dbgModelMenu.h"
#include "dungeon/cmbMap.h"
#include "encount/encRoll.h"
#include "event/evtModelList.h"
#include "field/fldAutoMap.h"
#include "field/fldBg.h"
#include "field/fldQuest.h"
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
        scale.x = mapProjection.scale.vx * 0.00024414062f;
        scale.y = mapProjection.scale.vy * 0.00024414062f;
        scale.z = mapProjection.scale.vz * 0.00024414062f;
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

#ifdef NON_MATCHING
/* Literal/string relocations and input block layout (487 positional words differ; 563 vs 567 words) */
void dbgBattleMenu(void)
{
    s32 encounter, col, row, yOffset, state;
    s16 *stat;
    f32 x, markerY;
    const f32 labelX = 16.0f;
    const f32 valueX = 160.0f;
    const f32 statY = 144.0f;

    drawFadeInBlack(64);
    drawFadeWait();
    if (dbgBattleAreaCursor <= 0)
        dbgBattleAreaCursor = 1;

    sysWaitFrame(0);
    if (sysPadCheckPressed(0x2000))
        goto confirm;
    goto input;

confirm:
    dbgBattleMenuUnread[0] = 0;
    if (dbgBattleMenuCount != 0)
        goto forceBattle;
    dbgBattleForceSet[0] = -1;
    encForceSet = -1;
    dbgBattleForceGroup = -1;
    encForceGroup = -1;
    do {
        encounter = encGetAreaSet(fldLocation.encCount / 512, dbgBattleAreaCursor, fldLocation.encAreaSetIndex);
    } while (encounter == -1);
    if (encounter != 0)
        goto startBattle;

redraw:
    dbgDrawStr("EVENT BTL No.    ", labelX, 32.0f);
    dbgBattleMenuDraw(dbgBattleCursor, valueX, 32.0f);
    dbgDrawStr("ENCOUNT AREA     ", labelX, 64.0f);
    dbgBattleMenuDraw(dbgBattleAreaCursor, valueX, 64.0f);
    dbgDrawStr("ENEMY DEBUG      ", labelX, 96.0f);
    dbgBattleMenuDraw(dbgBattleMenuCount, valueX, 96.0f);
    dbgDrawStr("      TALK       ", labelX, 106.0f);
    if (dbgBattleMenuToggle)
        dbgDrawStr("ON", valueX, 106.0f);
    else
        dbgDrawStr("OFF", valueX, 106.0f);

    dbgDrawStr("STR", labelX, statY);
    dbgDrawStr("VIT", labelX, 160.0f);
    dbgDrawStr("TEC", labelX, 176.0f);
    dbgDrawStr("AGI", labelX, 192.0f);
    dbgDrawStr("LUC", labelX, 208.0f);

    for (col = 0; col != 6; col++) {
        stat = dbgBattleBuf[col];
        x = (f32)(col * 56) + 120.0f;
        for (yOffset = 0; yOffset != 80; yOffset += 16)
            dbgBattleMenuDraw(*stat++, x, (f32)yOffset + statY);
    }

    state = dbgBattleMenuState[0];
    if (state == 0)
        goto selectBattleId;
    if (state == 1)
        goto selectArea;
    if (state == 2)
        goto selectEnemy;
    if (state == 3)
        goto selectTalk;
    dbgDrawStr(">", (f32)(dbgBattleMenuCursor[0] * 56) + 112.0f, (f32)(state * 16 - 64) + statY);
    dbgDrawStr("<", (f32)(dbgBattleMenuCursor[0] * 56) + statY,
               (f32)(dbgBattleMenuState[0] * 16 - 64) + statY);

drawEnemyName:
    fontDrawStr(datGetEnemyName(dbgBattleMenuCount), 216, 96, 14, 14, 10, 0xFFFFFFFF, -1, 10);
    sysWaitFrame(0);
    if (sysPadCheckPressed(0x2000))
        goto confirm;

input:
    if (sysPadCheckPressed(0x4000)) {
        sysTaskSetMain(dbgMenuInit);
        return;
    }
    if (sysPadCheckRepeat(0x20)) {
        state = dbgBattleMenuState[0];
        if (state == 0) {
            dbgBattleAreaCursor = 1;
            dbgBattleCursor++;
            dbgBattleMenuCount = 0;
        } else if (state == 1) {
            if (++dbgBattleAreaCursor < 128) {
                dbgBattleCursor = 0;
                dbgBattleMenuCount = 0;
            } else {
                dbgBattleAreaCursor = 127;
            }
        } else if (state == 2) {
            if (++dbgBattleMenuCount < 160) {
                dbgBattleAreaCursor = 1;
                dbgBattleCursor = 0;
            } else {
                dbgBattleMenuCount = 159;
            }
        } else if (state == 3) {
            dbgBattleMenuToggle = (dbgBattleMenuToggle + 1) & 1;
        } else if (dbgPadCheckHeld(0x8000)) {
            for (col = 0; col != 6; col++) {
                stat = dbgBattleBuf[col];
                for (row = 0; row != 5; row++)
                    stat[row]++;
            }
        } else {
            dbgBattleBuf[dbgBattleMenuCursor[0]][dbgBattleMenuState[0] - 4]++;
        }
        goto redraw;
    }
    if (sysPadCheckRepeat(0x80)) {
        state = dbgBattleMenuState[0];
        if (state == 0) {
            dbgBattleMenuCount = 0;
            dbgBattleCursor--;
            dbgBattleAreaCursor = 1;
        } else if (state == 1) {
            if (--dbgBattleAreaCursor >= 0) {
                dbgBattleCursor = 0;
                dbgBattleMenuCount = 0;
            } else {
                dbgBattleAreaCursor = 0;
            }
        } else if (state == 2) {
            if (--dbgBattleMenuCount >= 0) {
                dbgBattleAreaCursor = 1;
                dbgBattleCursor = 0;
            } else {
                dbgBattleMenuCount = 0;
            }
        } else if (state == 3) {
            dbgBattleMenuToggle = (dbgBattleMenuToggle + 1) & 1;
        } else if (dbgPadCheckHeld(0x8000)) {
            for (col = 0; col != 6; col++) {
                stat = dbgBattleBuf[col];
                for (row = 0; row != 5; row++)
                    stat[row]--;
            }
        } else {
            dbgBattleBuf[dbgBattleMenuCursor[0]][dbgBattleMenuState[0] - 4]--;
        }
        goto redraw;
    }
    if (dbgCheckPadTrigger(0x40)) {
        if (++dbgBattleMenuState[0] >= 9)
            dbgBattleMenuState[0] = 0;
    } else if (dbgCheckPadTrigger(0x10)) {
        if (--dbgBattleMenuState[0] < 0)
            dbgBattleMenuState[0] = 8;
    } else if (dbgCheckPadTrigger(0x100)) {
        if (dbgBattleMenuState[0] >= 2 && dbgBattleMenuCursor[0] > 0)
            dbgBattleMenuCursor[0]--;
    } else if (dbgCheckPadTrigger(0x200)) {
        if (dbgBattleMenuState[0] >= 2 && dbgBattleMenuCursor[0] < 5)
            dbgBattleMenuCursor[0]++;
    }
    goto redraw;

selectBattleId:
    markerY = 32.0f;
    goto drawFieldMarker;
selectArea:
    markerY = 64.0f;
    goto drawFieldMarker;
selectEnemy:
    markerY = 96.0f;
    goto drawFieldMarker;
selectTalk:
    markerY = 106.0f;
drawFieldMarker:
    dbgDrawStr(">", 152.0f, markerY);
    dbgDrawStr("<", 184.0f, markerY);
    goto drawEnemyName;

forceBattle:
    if (!dbgBattleFindFormation(dbgBattleMenuCount))
        goto redraw;
    {
        s32 forceSet = dbgBattleForceSet[0];
        s32 forceGroup = dbgBattleForceGroup;
        u32 battleId = dbgBattleCursor;
        s32 area = dbgBattleAreaCursor;

        encForceSet = forceSet;
        encForceGroup = forceGroup;
        fldLocation.encGroupUnits[1] = battleId;
        fldLocation.sysBattleArea = area;
        fldLocation.sysModePrev = -2;
    }
    while (!encCheckStep(0x7FFF)) {
    }

startBattle:
    drawFadeOutBlack(16);
    drawFadeWait();
    btlAllocWork(0x200000);
    sysTaskSetMain(dbgBattleStart);
}
#else
INCLUDE_ASM(dbgBattleMenu);
#endif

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
