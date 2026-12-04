#include "common.h"
#include "battle/btlPersona.h"
#include "field/fldAutoMap.h"
#include "field/fldMain.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/menuPartyStatus.h"
#include "menu/mmpAnalyzeMember.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"

#ifdef NON_MATCHING
/* 10 of 34 words differ: nonmatch 10: retail walks an s32 *alpha pointer (start markers[0].alpha, end &dbgEditorMoveCharaValueB, x/y at -8/-4, first alpha stored before the loop); array index loop gives IV at markers+0x30 end markers+0xA0; pointer-walk draft was 24 off */
void menuResetWinModes(void)
{
    s32 i;

    memset(&menuWinModes, 0, sizeof(menuWinModes));
    menuWinModes.slide = 146;
    menuWinModes.markShown = 0;
    menuResetWinModesCountB = 0;
    menuWinModes.open = 0;
    menuWinModes.field_10 = 0;
    i = 0;
    do {
        menuWinModes.markers[i].x = 0;
        menuWinModes.markers[i].y = 0;
        menuWinModes.markers[i].alpha = 0;
        i++;
    } while (i != 7);
    menuResetWinModesFlagE = 0;
    menuResetWinModesFlagD = 0;
}
#else
INCLUDE_ASM(menuResetWinModes);
#endif

s32 menuGetWinMode(void)
{
    if (menuBgWork.menuWinMode)
        return menuWinModes.mode;
    return 0;
}

void menuSetWinMode(s32 a1, s32 a2)
{
    menuBgWork.menuWinMode = a1;
    menuWinModes.mode = a2;
    if (a1 == 2 && a2 == 1) {
        menuWinModes.offsetX = 0;
        menuWinModes.offsetY = 0;
    }
}

INCLUDE_ASM(fldSelectFloorStepProc);
INCLUDE_ASM(menuDrawAreaFloor);

#ifdef NON_MATCHING
/* 62 of 122 words differ: retail has the mark sprite call twice (122 words: after the 160 sprite and on the other paths, f20/f21 converted per path); one shared call gives 94 words, explicit duplicate calls give 107-136 with f22 or tails CSE'd. menuWinModes.markShown is the flag word at +0x18 (placeholder array) */
void menuDrawAreaMark(s32 index, s32 x, s32 y, s32 tex)
{
    u32 rectTex = tex - 1;
    s32 left = x - 1;
    s32 top = y - 1;
    s32 *pos;

    if (menuWinModes.markShown) {
        menuDrawRect(rectTex, x, y, 14, 14, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000);
        if (menuWinModes.markShown && index != 3 && index != 9 && index != 15)
            drawCmdCreateSprite(160, rectTex, -1, 0.0f, 0.0f, 16.0f, 16.0f, left, top);
    }
    pos = &menuAreaMarkPos[index * 3];
    drawCmdCreateSprite(pos[0] + 147, tex - 2, -1, pos[1], pos[2], 16.0f, 16.0f, left, top);
}
#else
INCLUDE_ASM(menuDrawAreaMark);
#endif

INCLUDE_ASM(menuDrawAreaMapIcon);
INCLUDE_ASM(mapGetTileAttr);
INCLUDE_ASM(menuClearWinModes);
INCLUDE_ASM(menuResetPlaceName);
INCLUDE_ASM(menuSetPlaceName);

#ifdef NON_MATCHING
/* 7 of 112 words differ: 7 off: 4 are the 14.0f literal reloc (.rodata.cst4 vs lit_F14_08c12c00, needs data unit), 3 v0/v1 swap in 16*(a2-1); (a2-1)*16 same */
void fldDrawPlaceNameDraw(u32 a1, s32 a2, s32 p7, s32 p8)
{
    if (a2 == 0) {
        drawCmdCreateSprite(190, a1, -1, 0.0f, 0.0f, 14.0f, 14.0f, p7, p8);
    } else if (a2 == -1) {
        menuDrawLineDstAlphaDraw(a1, p7, p8, 13, 13, 0xFF000043, 0xFF000043, 0xFF000043, 0xFF000043);
        menuDrawFrame(a1, p7, p8, 13, 13, 0xFF14145D);
    } else {
        menuDrawLineDstAlphaDraw(a1, p7, p8, 13, 13, 0xFF1010D8, 0xFF1010D8, 0xFF1010D8, 0xFF1010D8);
        menuDrawFrame(a1, p7, p8, 13, 13, 0xFF3E3E87);
        drawCmdCreateSprite(191, a1, -1, (a2 - 1) * 16, 0.0f, 14.0f, 14.0f, p7, p8);
    }
}
#else
INCLUDE_ASM(fldDrawPlaceNameDraw);
#endif

INCLUDE_ASM(fldGetDebugWarpFlagProc);

s32 fldGetDebugWarpFlag(void)
{
    return menuPlaceNameShown.debugWarpFlag;
}

INCLUDE_ASM(fldBuildVisitGrid);
INCLUDE_ASM(fldEnterMap);
INCLUDE_ASM(fldStartAutoMapDraw);
INCLUDE_ASM(fldSetNpcPlaceModeSet);

void qstTriggerMapInitSet(void)
{
    fldTriggerWork.posSelectValueD = 1;
}

void fldSetNpcPlaceMode(s32 a1)
{
    fldTriggerWork.npcPlaceMode = a1;
}

void qstNpcPlaceTargetInitSet(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6)
{
    fldTriggerWork.mapEntered = 1;
}

void fldSetFreeStaListEndSet(void)
{
    fldTriggerWork.posSelectFlagD = 1;
}

void fldSetFreeStaListEnd()
{
  fldTriggerWork.freeStaListEnd = 1;
}

void fldSetFreeStaListEndSetB(void)
{
    fldTriggerWork.objReload = 1;
}

void fldClearObjReload(void)
{
    fldTriggerWork.objReload = 0;
}

INCLUDE_ASM(mapSetCursor);
INCLUDE_ASM(mapGetCursor);

void mapClearCursor(s32 a1)
{
  fldTriggerWork.mapCursor = 0;
}

void qstNpcPlaceTargetUpdateSet(void)
{
    fldTriggerWork.posSelectFlagC = 1;
}

INCLUDE_ASM(fldResumeMapDraw);
INCLUDE_ASM(fldPauseMapDraw);

s32 fldGetMapDrawPaused(void)
{
    return fldTriggerWork.mapDrawPaused;
}

INCLUDE_ASM(fldSelectFloorInput);
INCLUDE_ASM(fldTriggerMapFree);
INCLUDE_ASM(fldDebugMoveCursor);

void fldSetEditPosMode(s32 a1)
{
    fldTriggerWork.editPosMode = a1;
}

INCLUDE_ASM(qstGetMapCursor);

s32 fldGetMapReady(void)
{
    return fldMapReady;
}

s32 *qstGetEditPos(void)
{
    return &qstEditPos;
}

void fldSetCursorDrawMode(s32 a1)
{
    fldCursorDrawMode = a1;
}

INCLUDE_ASM(qstDrawInfoPanelDraw);
INCLUDE_ASM(qstSetMapCursor);
INCLUDE_ASM(qstGetPos);
INCLUDE_ASM(qstSetPos);
INCLUDE_ASM(qstSetPosSet);
INCLUDE_ASM(fldGetMapGridSize);
INCLUDE_ASM(fldGetMapRoom);

s32 fldGetMapId(void)
{
    return fldTriggerWork.mapId;
}

INCLUDE_ASM(fldGetCameraView);

s32 fldGetTriggerWork()
{
  return fldTriggerWork.trigger;
}

INCLUDE_ASM(fldSetFloor);
INCLUDE_ASM(qstPictureLoadRoom);
INCLUDE_ASM(qstGetPos_0);
INCLUDE_ASM(qstStartAutoMap);
INCLUDE_ASM(fldExitMap);
INCLUDE_ASM(qstGetDebugWarpPos);
INCLUDE_ASM(qstGetDebugWarpPosRun);
INCLUDE_ASM(fldWaitDebugWarpDraw);
INCLUDE_ASM(fldWaitDebugWarp);
INCLUDE_ASM(qstGetEditPosXyz);
INCLUDE_ASM(fldDrawPlaceName);
INCLUDE_ASM(fldCheckCellBlocked);
INCLUDE_ASM(qstTriggerMapUpdateProc);
INCLUDE_ASM(qstPictureWaitConfirm);
INCLUDE_ASM(qstWaitWarp);

#ifdef NON_MATCHING
/* 2 of 60 words differ: nonmatch 2: init block written twice (shown==0 / else x<0) gives retail's duplicated block; 2nd copy swaps sw [0][2] and sw shown. Tried ||, goto, reordered stores (worse) */
void menuShowPlaceName(void)
{
    if (menuPlaceNameShown.shown == 0) {
        menuBgWork.menuWinMode = 2;
        menuPlaceNameShown.shown = 1;
        menuWinModes.mode = 1;
        menuWinModes.offsetX = 0;
        menuWinModes.offsetY = 0;
        menuPlaceNameShown.value = 0;
        menuPlaceNameShown.valueB = 0;
        if (menuPlaceNameShown.debugWarpFlag == 0 && menuPlaceNameShown.x < -299) {
            menuPlaceNameShown.debugWarpFlag = 1;
        }
        fldTimerStartMove(3);
    } else if (menuPlaceNameShown.x < 0) {
        menuBgWork.menuWinMode = 2;
        menuPlaceNameShown.shown = 1;
        menuWinModes.mode = 1;
        menuWinModes.offsetX = 0;
        menuWinModes.offsetY = 0;
        menuPlaceNameShown.value = 0;
        menuPlaceNameShown.valueB = 0;
        if (menuPlaceNameShown.debugWarpFlag == 0 && menuPlaceNameShown.x < -299) {
            menuPlaceNameShown.debugWarpFlag = 1;
        }
        fldTimerStartMove(3);
    }
    if (evtGetPartyMoveState() == 0) {
        menuSetPartyMoveStatusMode(2);
    }
    fldTimerTick();
}
#else
INCLUDE_ASM(menuShowPlaceName);
#endif

INCLUDE_ASM(menuWinMapRestore);
INCLUDE_ASM(menuWinUpdateMap);
INCLUDE_ASM(fldStartEditPos);
INCLUDE_ASM(fldLeaveMap);
INCLUDE_ASM(qstTriggerPosExit);
INCLUDE_ASM(fldDebugWarp);

void evtPlaceNameStartOut(void)
{
    menuPlaceNameShown.value = 1;
    menuPlaceNameShown.valueB = 0;
    if (menuPlaceNameShown.debugWarpFlag == 0 && menuPlaceNameShown.x >= 4) {
        menuPlaceNameShown.debugWarpFlag = -1;
    }
}

void evtPlaceNameStartOutProc(void)
{
    if (menuPlaceNameShown.shown == 0) {
        menuPlaceNameShown.value = 1;
        menuPlaceNameShown.shown = 1;
        menuPlaceNameShown.valueB = 0;
        if (!menuPlaceNameShown.debugWarpFlag) {
            if (menuPlaceNameShown.x < -299) {
                menuPlaceNameShown.debugWarpFlag = 1;
            }
        }
    } else if (menuPlaceNameShown.x < 0) {
        menuPlaceNameShown.value = 1;
        menuPlaceNameShown.shown = 1;
        menuPlaceNameShown.valueB = 0;
        if (!menuPlaceNameShown.debugWarpFlag) {
            if (menuPlaceNameShown.x < -299) {
                menuPlaceNameShown.debugWarpFlag = 1;
            }
        }
    }
}

void menuPlaceNameSetMode(s32 a1)
{
    menuPlaceNameShown.value = 0;
    menuPlaceNameShown.valueB = 0;
    if (a1 == 2) {
        menuPlaceNameShown.x = -304;
        menuPlaceNameShown.debugWarpFlag = 0;
        menuPlaceNameShown.shown = 0;
    } else if (a1 < 3) {
        if (a1 == 1) {
            menuPlaceNameShown.x = 4;
            menuPlaceNameShown.debugWarpFlag = 0;
            menuPlaceNameShown.shown = 1;
        }
    } else if (a1 == 3) {
        menuPlaceNameShown.shown = 1;
        if (menuPlaceNameShown.debugWarpFlag == 0 && menuPlaceNameShown.x < -299) {
            menuPlaceNameShown.debugWarpFlag = 1;
        }
    } else if (a1 == 4 && menuPlaceNameShown.debugWarpFlag == 0 && menuPlaceNameShown.x >= 4) {
        menuPlaceNameShown.debugWarpFlag = -1;
    }
    fldTimerStartMove(a1);
}

INCLUDE_ASM(evtPlaceNameSetMode);
INCLUDE_ASM(menuStartPlaceNameMove);
INCLUDE_ASM(fldStepFloor);
INCLUDE_ASM(fldDrawFloorLabel);
INCLUDE_ASM(qstTriggerPosLoadRoom);
INCLUDE_ASM(fldDebugPosSelect);
INCLUDE_ASM(fldGetMapTileKind);
INCLUDE_ASM(menuDrawAutoMapCells);
INCLUDE_ASM(menuDrawAreaMap);
INCLUDE_ASM(fldDrawAutoMap);
INCLUDE_ASM(menuDrawAreaInfo);
