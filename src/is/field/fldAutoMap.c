#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "contact/comSelect.h"
#include "field/fldAutoMap.h"
#include "field/fldMain.h"
#include "field/fldQuest.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/menuPartyStatus.h"
#include "menu/mmpAnalyzeMember.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"

static inline __attribute__((always_inline)) void *menuAreaMapTileAddress(void *address)
{
    u32 offset = (u32)address;

    /* Some floor tables store an offset into the map data instead of an address. */
    if (offset <= 0x08000000) {
        return (void *)(mapTileAttrBase[0] + offset);
    }
    return address;
}
static inline __attribute__((always_inline)) s32 menuAreaMapTile(s32 x, s32 y, s32 checkX, s32 checkY)
{
    fldGetFloorInfoWork_t *map = cmbGetMapWork();
    s32 width = map->width;

    if (checkX && x < 0) {
        return 0xffff;
    }
    if (x < width) {
        if (checkY && y < 0) {
            return 0xffff;
        }
        if (y < map->height) {
            const u16 *tiles = menuAreaMapTileAddress(map->cellTiles);

            return (tiles + y * width)[x] & 0x3f;
        }
    }
    return 0xffff;
}
static inline __attribute__((always_inline)) s32 menuAreaMapVisited(s32 x, s32 y, const u8 *visit)
{
    if (menuWinModes.mode != 2) {
        u32 width = cmbGetMapWork()->width;
        s32 stride = (width >> 3) + ((width & 7) != 0);
        u8 mask = fldMapBitMasks[x % 8];

        return (fldMapBits[y * stride + x / 8] & mask) == mask;
    }
    return (*visit & 1) != 0;
}
static inline __attribute__((always_inline)) s32 menuAreaMapOverride(s32 x, s32 y)
{
    const menuAreaMapOverride_t *mark;

    for (mark = menuDrawAreaMapValueC; mark->map != -1; mark++) {
        if (mark->map == fldLocation.map && mark->floor == fldLocation.floor && mark->x == x && mark->y == y) {
            return mark->mark;
        }
    }
    return -1;
}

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
INCLUDE_ASM(func_089A3944);
INCLUDE_ASM(func_089A3980);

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
    fldDebugPosSelectValueD = 1;
}

void fldSetNpcPlaceMode(s32 a1)
{
    fldNpcPlaceMode = a1;
}

void qstNpcPlaceTargetInitSet(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6)
{
    fldMapEntered = 1;
}

void fldSetFreeStaListEndSet(void)
{
    fldDebugPosSelectFlagD = 1;
}

void fldSetFreeStaListEnd()
{
  fldFreeStaListEnd = 1;
}

void fldSetFreeStaListEndSetB(void)
{
    fldObjReload = 1;
}

void fldClearObjReload(void)
{
    fldObjReload = 0;
}

INCLUDE_ASM(mapSetCursor);
INCLUDE_ASM(mapGetCursor);

void mapClearCursor(s32 a1)
{
  mapCursor = 0;
}

void qstNpcPlaceTargetUpdateSet(void)
{
    fldDebugPosSelectFlagC = 1;
}

INCLUDE_ASM(fldResumeMapDraw);
INCLUDE_ASM(fldPauseMapDraw);

s32 fldGetMapDrawPaused(void)
{
    return fldMapDrawPaused;
}

INCLUDE_ASM(fldSelectFloorInput);
INCLUDE_ASM(fldTriggerMapFree);
INCLUDE_ASM(fldDebugMoveCursor);

void fldSetEditPosMode(s32 a1)
{
    fldEditPosMode = a1;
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
    return fldMapId;
}

INCLUDE_ASM(fldGetCameraView);

s32 fldGetTriggerWork()
{
  return fldTriggerWork;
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

#ifdef NON_MATCHING
/* loop register allocation/scheduling, jump-table and float data relocations (1363 words differ, 2 fewer) */
void menuDrawAreaMap(s32 originX, s32 originY, s32 showDetail)
{
    fldGetFloorInfoWork_t *map;
    fldFloorState_t *savedPosition;
    fldFloorState_t *position;
    fldGetFloorInfoWork_t *current;
    const menuAreaMapRegion_t *region;
    const menuAreaMarker_t *marker;
    u16 *attrs;
    const u8 *visit;
    s32 columns, rows, left, top;
    s32 x, y, column, row, screenX, screenY;
    u16 rectX, rectY;
    s32 mark, tile, kind, linked, flags, above, previous;
    u16 attr;
    s32 isBlank, layerOffset;
    u32 shade;
    s32 playerX, playerY;
    f32 imageX, imageY, imageU;

    menuWinModes.markShown = 0;
    map = cmbGetMapWork();
    savedPosition = sysGetModeFieldIndex();
    columns = 7;
    rows = 7;
    left = 3;
    top = 3;
    if (menuWinModes.mode == 2) {
        columns = 33;
        rows = 17;
        left = 16;
        top = 8;
    }
    position = sysGetModeFieldIndex();
    if (menuWinModes.mode != 2) {
        left = position->xB - left;
        top = position->yB - top;
    } else {
        left = menuWinModes.cursorX - left;
        top = menuWinModes.cursorY - top;
    }

    attrs = map->cellAttrs;
    for (row = 0, y = top, screenY = originY, rectY = originY; row != rows;
        row++, y++, screenY += 14, rectY += 14) {
        if (y < 0 || y >= map->height) {
            continue;
        }
        for (column = 0, x = left, screenX = originX, rectX = originX; column != columns;
            column++, x++, screenX += 14, rectX += 14) {
            if (x < 0 || x > map->width) {
                continue;
            }
            visit = &fldVisitGrid[y][x];
            attr = attrs[y * map->width + x];
            mark = -1;
            switch ((attr >> 13) & 3) {
            case 0:
                switch (attr & 0xfff) {
                case 1:
                case 2:
                    mark = 3;
                    break;
                case 3:
                case 4:
                    mark = 9;
                    break;
                case 5:
                    mark = 4;
                    break;
                case 6:
                    mark = 15;
                    break;
                }
                break;
            case 1:
                switch (attr & 0x1c00) {
                case 0x400:
                    mark = 12;
                    break;
                case 0x800:
                    mark = 1;
                    break;
                case 0xc00:
                    mark = 11;
                    break;
                case 0x1000:
                    mark = 13;
                    break;
                case 0x1400:
                    mark = 10;
                    break;
                case 0x1800:
                    mark = 16;
                    break;
                }
                break;
            case 2:
                if ((attr & 0x1800) == 0x800) {
                    mark = 6;
                }
                break;
            }

            tile = menuAreaMapTile(x, y, 0, 0);
            isBlank = tile == 0;
            if (mark == 1 && tile == 0x32) {
                mark = 7;
            }
            if (mark == 6 || (mark == -1 && tile == 0x2b)) {
                mark = menuAreaMapOverride(x, y);
                if (mark == -1 || mark == 6) {
                    mark = 0;
                    if (tile != 0x30) {
                        const u16 *parts = menuAreaMapTileAddress(map->value);

                        flags = (parts + (y / 2) * (map->width / 2))[x / 2] & 0xf000;
                        mark = flags == 0xc000 || flags == 0x4000 ? 17 : 6;
                    }
                    if (fldLocation.mapFloor == 0x116 && !(sysGameWork.flags[2] & 0x80)) {
                        if ((u32)(x - 14) < 2 && y == 39) {
                            mark = -1;
                        }
                    }
                }
            }
            if (mark == 10) {
                switch (attr & 0x3ff) {
                case 0:
                    mark = 19;
                    break;
                case 1:
                    mark = 20;
                    break;
                case 2:
                    mark = 18;
                    break;
                case 3:
                    mark = 21;
                    break;
                }
            }
            current = cmbGetMapWork();
            if (x >= current->width || y >= current->height) {
                continue;
            }
            if (menuWinModes.mode == 2 && !(visit[0] & 2) && !(visit[0] & 1)) {
                continue;
            }
            if ((tile == 0 || tile == 0x3b) && mark == 12) {
                mark = menuAreaMapOverride(x, y);
            } else if (mark == -1) {
                if (tile == 0x2a) {
                    mark = menuAreaMapOverride(x, y);
                }
                if (tile == 0x3b) {
                    attr = 0x8000;
                }
            }

            if (mark >= 0) {
                if (tile == 0x30) {
                    mark = 0;
                }
                if (!showDetail) {
                    menuDrawAreaMark(mark, screenX, screenY, 0x8a);
                } else if (((attr >> 13) & 3) == 0) {
                    if (menuAreaMapVisited(x, y, visit)) {
                        if (!(attr & 0x1000) || (attr & 0xfff) == 5) {
                            if (fldLocation.mapFloor != 0x316 || mark != 4 || (sysGameWork.flags[2] & 0x100000)) {
                                menuDrawAreaMark(mark, screenX, screenY, 0x8a);
                            }
                        }
                    }
                } else {
                    switch (mark) {
                    case 11:
                        if (menuDrawAreaMapCalc(attr) != 0) {
                            menuDrawAreaMark(11, screenX, screenY, 0x8a);
                        }
                        break;
                    case 12:
                        linked = -1;
                        if (menuAreaMapTile(x, y, 0, 0) == 0x2c) {
                            if (menuAreaMapTile(x + 1, y, 1, 0) == 0x2d) {
                                linked = 0;
                            }
                        }
                        if (menuAreaMapTile(x, y, 0, 0) == 0x2d) {
                            linked = 1;
                        }
                        if (menuAreaMapTile(x, y, 0, 0) == 0x2e) {
                            linked = 2;
                        }
                        if (menuAreaMapTile(x, y, 0, 0) == 0x2f) {
                            linked = 3;
                        }
                        if (linked >= 0) {
                            menuDrawAreaMapIcon(12, linked, screenX, screenY, 0x8a);
                        } else {
                            menuDrawAreaMark(12, screenX, screenY, 0x8a);
                        }
                        break;
                    case 13:
                        if (!(sysGameWork.chestOpened[(attr >> 3) & 0x7f] & cmbFlagBitMask[attr & 7])) {
                            menuDrawAreaMark(13, screenX, screenY, 0x8a);
                            shade = 0x804d2421;
                        } else {
                            shade = 0x3300a2ff;
                        }
                        menuDrawRect(0x8b, rectX, rectY, 14, 14, shade, shade, shade, shade);
                        break;
                    default:
                        menuDrawAreaMark(mark, screenX, screenY, 0x8a);
                        break;
                    }
                }
            }

            layerOffset = menuWinModes.mode == 2 ? 4 : 0;
            if ((u16)(tile - 0x33) < 2 && menuAreaMapVisited(x, y, visit)) {
                mark = tile == 0x33 ? 2 : 8;
                above = menuAreaMapTile(x, y - 1, 0, 1);
                previous = menuAreaMapTile(x - 1, y, 1, 0);
                menuDrawAreaMapIcon(mark, (above == tile ? 2 : 0) + (previous == tile), screenX, screenY, layerOffset + 0x8a);
            }

            for (region = menuDrawAreaMapValueD; region->map != -1; region++) {
                if (region->map == fldLocation.map && region->floor == fldLocation.floor &&
                    region->xMin <= x && x <= region->xMax && region->yMin <= y && y <= region->yMax) {
                    if (menuAreaMapVisited(x, y, visit)) {
                        shade = 0x4d00ff9c;
                        goto draw_shade;
                    }
                    break;
                }
            }

            if (fldLocation.map == 3 && x == 73 && y >= 20 && y < 22) {
                goto draw_position;
            }
            kind = fldLocation.mapFloor;
            if (kind == 0x11a && x >= 48 && x < 50 && y >= 24 && y < 26) {
                goto draw_position;
            }
            if (kind == 0x519 && x >= 36 && x < 38 && y >= 16 && y < 18) {
                goto draw_position;
            }

            if (tile == 0x3d || tile == 0x33 || tile == 0x34) {
                if (!menuAreaMapVisited(x, y, visit)) {
                    goto draw_position;
                }
                shade = 0x4d00ff9c;
            } else {
                if (menuAreaMapVisited(x, y, visit) && attr == 0x8000) {
                    shade = 0x4d00ff9c;
                } else if (menuAreaMapVisited(x, y, visit)) {
                    if (!isBlank && mark != 0 && mark != 12 && (attr & 0x8000)) {
                        goto draw_position;
                    }
                    shade = 0x3300a2ff;
                } else {
                    if (!isBlank) {
                        if (mark == 6 || mark == 17) {
                            goto draw_position;
                        }
                        if (mark != 0 && mark != 12 && (attr & 0x8000)) {
                            goto draw_position;
                        }
                    }
                    shade = 0x804d2421;
                }
            }
        draw_shade:
            menuDrawRect(layerOffset + 0x8b, rectX, rectY, 14, 14, shade, shade, shade, shade);
        draw_position:
            if (showDetail) {
                current = cmbGetMapWork();
                position = sysGetModeFieldIndex();
                if (current->request == position->floor) {
                    if (menuWinModes.mode != 2) {
                        playerX = menuPlaceNameShown.x - 14;
                        playerY = 154;
                    } else {
                        playerX = -10;
                        playerY = 11;
                    }
                    if (position->xB == x && position->yB == y) {
                        imageX = playerX + (screenX - originX);
                        imageY = playerY + row * 14;
                        imageU = position->dir * 48;
                        drawCmdCreateSpriteDstAlpha(0x9d, 0x87, 0xd4ffffff, imageU, 0.0f, 48.0f, 48.0f, imageX, imageY);
                        drawCmdCreateSpriteDstAlpha(0x9b, 0x87, 0xd4ffffff, imageU, 0.0f, 48.0f, 48.0f, imageX, imageY);
                    }
                }
            }
            if (map->request == savedPosition->floor) {
                for (marker = menuWinModes.markers; marker != menuWinModes.markers + 7; marker++) {
                    if (marker->alpha && marker->x == x && marker->y == y) {
                        if (savedPosition->xB != x || savedPosition->yB != y) {
                            j_drawCmdCreateQuad(0x9e, 0x8b, ((u32)marker->alpha << 24) | 0xffffff,
                                screenX, screenY, 16.0f, 16.0f, 0.0f, 0.0f, 8.0f, 8.0f, 1.0f, 1.0f, marker->u);
                        }
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM(menuDrawAreaMap);
#endif

INCLUDE_ASM(fldDrawAutoMap);
INCLUDE_ASM(menuDrawAreaInfo);
