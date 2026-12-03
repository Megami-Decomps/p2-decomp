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

INCLUDE_DATA(evtInitBgWorkUnread);
INCLUDE_DATA(evtBgWork);

void evtInitBgWork(evtBgWork_t *a1)
{
    evtInitBgWorkUnread = a1;
    evtBgWork = a1;
    a1->pool = evtPoolInit(a1 + 1, 0x120, 36);
    a1->head = NULL;
    a1->tail = a1;
}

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
INCLUDE_DATA(lit_F100_08c128c0);
INCLUDE_DATA(lit_F90_08c128c4);
INCLUDE_DATA(lit_F270_08c128c8);
INCLUDE_DATA(lit_F3p1415927_08c128cc);
INCLUDE_DATA(lit_F180_08c128d0);
INCLUDE_DATA(lit_F1_08c128d4);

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
INCLUDE_DATA(D_08CEDF54);

INCLUDE_ASM(fldStartRasterSet);
INCLUDE_ASM(fldStartRasterProcC);
INCLUDE_ASM(fldStartRasterProcD);

void evtWorkInitInit(void)
{
    memset(&fldRasterOn, 0, 0xC08u);
    fldRasterOn[0] = 0;
}

INCLUDE_DATA(mapProjection);
INCLUDE_DATA(fldRasterOn);

void evtDrawProc(void)
{
    if (fldRasterOn[0]) {
        cmbDrawMapUpdate(&mapProjection);
    }
}

INCLUDE_ASM(fldStartRaster);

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

INCLUDE_ASM(dbgBattleInit);
INCLUDE_ASM(dbgBattleFindFormation);

INCLUDE_DATA(lit_F16_08c128f0);
INCLUDE_DATA(lit_F32_08c128f4);
INCLUDE_DATA(lit_F160_08c128f8);
INCLUDE_DATA(lit_F64_08c128fc);
INCLUDE_DATA(lit_F96_08c12900);
INCLUDE_DATA(lit_F106_08c12904);
INCLUDE_DATA(lit_F144_08c12908);
INCLUDE_DATA(lit_F176_08c1290c);
INCLUDE_DATA(lit_F192_08c12910);
INCLUDE_DATA(lit_F208_08c12914);
INCLUDE_DATA(lit_F120_08c12918);
INCLUDE_DATA(lit_F152_08c1291c);
INCLUDE_DATA(lit_F184_08c12920);
INCLUDE_DATA(lit_F112_08c12924);
INCLUDE_DATA(lit_SEVENTBTLNo_08c1679c);
INCLUDE_DATA(lit_SENCOUNTAREA_08c167b0);
INCLUDE_DATA(lit_SENEMYDEBUG_08c167c4);
INCLUDE_DATA(lit_STALK_08c167d8);
INCLUDE_DATA(lit_SOFF_08c167ec);
INCLUDE_DATA(lit_SON_08c167f0);
INCLUDE_DATA(lit_SSTR_08c167f4);
INCLUDE_DATA(lit_SVIT_08c167f8);
INCLUDE_DATA(lit_STEC_08c167fc);
INCLUDE_DATA(lit_SAGI_08c16800);
INCLUDE_DATA(lit_SLUC_08c16804);
INCLUDE_DATA(lit_SSym_08c16808);
INCLUDE_DATA(lit_SSym_08c1680c);
INCLUDE_DATA(lit_SKatsuyama_08c16810);
INCLUDE_DATA(lit_SBattleStart_08c1681c);
INCLUDE_DATA(lit_SRotation_08c1682c);
INCLUDE_DATA(lit_SLoadSystemType_08c16838);
INCLUDE_DATA(lit_SBGMType_08c1684c);
INCLUDE_DATA(lit_SBtlEvt_08c16858);
INCLUDE_DATA(lit_SContact_08c16864);
INCLUDE_DATA(lit_S20000519231453_08c16870);
INCLUDE_DATA(lit_S20000520202247_08c16884);
INCLUDE_DATA(lit_SVer2104_08c16898);

#ifdef NON_MATCHING
/* 419 real positional diffs: draw argument scheduling and cold input/exit block layout */
void dbgBattleMenu(void)
{
    s32 encounter, col, row, xOffset, yOffset, state;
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

    col = 0;
    dbgDrawStr("STR", labelX, statY);
    dbgDrawStr("VIT", labelX, 160.0f);
    dbgDrawStr("TEC", labelX, 176.0f);
    dbgDrawStr("AGI", labelX, 192.0f);
    dbgDrawStr("LUC", labelX, 208.0f);

    xOffset = 0;
    do {
        x = (f32)xOffset + 120.0f;
        stat = dbgBattleBuf[col];
        yOffset = 0;
        do {
            s32 value = *stat++;
            f32 drawY = yOffset;
            yOffset += 16;
            dbgBattleMenuDraw(value, x, drawY + statY);
        } while (yOffset != 80);
        xOffset += 56;
    } while (++col != 6);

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
            goto redraw;
        }
        switch (state) {
        case 1:
            if (++dbgBattleAreaCursor < 128) {
                dbgBattleCursor = 0;
                dbgBattleMenuCount = 0;
            } else {
                dbgBattleAreaCursor = 127;
            }
            break;
        case 2:
            if (++dbgBattleMenuCount < 160) {
                dbgBattleAreaCursor = 1;
                dbgBattleCursor = 0;
            } else {
                dbgBattleMenuCount = 159;
            }
            break;
        case 3:
            dbgBattleMenuToggle = (dbgBattleMenuToggle + 1) & 1;
            break;
        default:
            if (dbgPadCheckHeld(0x8000)) {
                for (col = 0; col != 6; col++) {
                    stat = dbgBattleBuf[col];
                    for (row = 0; row != 5; row++, stat++)
                        ++*stat;
                }
            } else {
                dbgBattleBuf[dbgBattleMenuCursor[0]][dbgBattleMenuState[0] - 4]++;
            }
            break;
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
        fldLocation.sysBattleArea = area;
        fldLocation.sysModePrev = -2;
        fldLocation.encGroupUnits[1] = battleId;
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
