#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "contact/comCmd.h"
#include "contact/comSelect.h"
#include "contact/emtEmotion.h"
#include "debug/dbgHit.h"
#include "dungeon/cmbMap.h"
#include "effect/efcGry.h"
#include "effect/efcOhm.h"
#include "effect/efcRagnarok.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSummonGuards.h"
#include "facility/fclPersona.h"
#include "field/fldAutoMap.h"
#include "field/fldCamera.h"
#include "field/fldMain.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "font/fontStrWidth.h"
#include "gte/gteMatrix.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/menuPartyStatus.h"
#include "menu/mmpAnalyzeMember.h"
#include "quest/qstDraw.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"

static inline void fldDebugWarpSetPlayerPosition(s32 y, s32 z, s32 x)
{
    fldDebugWarpX = x;
    cmbPlayerSprPos.worldPos.vx = x;
    cmbPlayerSprPos.worldPos.vy = y;
    cmbPlayerSprPos.worldPos.vz = z;
    fldDebugWarpY = y;
    fldDebugWarpZ = z;
}

static inline __attribute__((always_inline)) void fldDrawPlaceNameCompassGlyphs(s32 x, s32 y, s32 yaw)
{
    s32 index = (-(u32)yaw >> 5) & 127;
    const fldPlaceNameGlyph_t *glyphs = fldPlaceNameGlyphs;
    const fldPlaceNameGlyph_t *glyph, *last;

    glyph = &glyphs[index];
    fldDrawPlaceNameDraw(122, 0, x + glyph->x, y + glyph->y);
    glyph = &glyphs[(index + 16) & 127];
    fldDrawPlaceNameDraw(122, -1, x + glyph->x, y + glyph->y);
    glyph = &glyphs[(index + 32) & 127];
    fldDrawPlaceNameDraw(122, 1, x + glyph->x, y + glyph->y);
    glyph = &glyphs[(index + 48) & 127];
    fldDrawPlaceNameDraw(122, -1, x + glyph->x, y + glyph->y);
    glyph = &glyphs[(index + 64) & 127];
    fldDrawPlaceNameDraw(122, 3, x + glyph->x, y + glyph->y);
    glyph = &glyphs[(index + 80) & 127];
    fldDrawPlaceNameDraw(122, -1, x + glyph->x, y + glyph->y);
    glyph = &glyphs[(index + 96) & 127];
    fldDrawPlaceNameDraw(122, 2, x + glyph->x, y + glyph->y);
    last = &glyphs[(index + 112) & 127];
    fldDrawPlaceNameDraw(122, -1, x + last->x, y + last->y);
}
static inline void fldDrawPlaceNameCompassFrame(s16 x, s16 y)
{
    menuDrawRect(123, x, y, 48, 48, 0xCC000000, 0xCC000000, 0xCC000000, 0xCC000000);
    x += 17;
    y += 17;
    menuDrawFrameDstAlpha(122, x, y, 13, 13, 0xFF1010D8);
}

static inline __attribute__((always_inline)) void fldDrawAutoMapCursorQuad(GuVertexCV16 *v, u32 color, s16 right, s16 bottom)
{
    v[0].x = 231;
    v[2].x = 231;
    v[1].y = 140;
    v[3].x = right;
    v[3].y = bottom;
    v[0].color = color;
    v[1].color = color;
    v[2].color = color;
    v[3].color = color;
    v[0].y = 140;
    v[0].z = 0;
    v[1].x = right;
    v[1].z = 0;
    v[2].y = bottom;
    v[2].z = 0;
    v[3].z = 0;
}
static inline __attribute__((always_inline)) void fldDrawAutoMapWarpQuad(GuVertexCV16 *v, u32 color,
                                                                       s16 *nw, s16 *ne, s16 *se, s16 *sw)
{
    v[0].x = nw[0];
    v[0].y = nw[1];
    v[1].x = sw[0];
    v[1].y = sw[1];
    v[3].color = color;
    v[2].x = ne[0];
    v[2].y = ne[1];
    v[2].color = color;
    v[3].x = se[0];
    v[3].y = se[1];
    v[1].color = color;
    v[0].color = color;
    v[0].z = 0;
    v[1].z = 0;
    v[2].z = 0;
    v[3].z = 0;
}
static inline __attribute__((always_inline)) void fldDrawAutoMapProject(SVECTOR *v, s16 x, s16 z, s16 *out)
{
    v->vx = x;
    v->vy = 0;
    v->vz = z;
    gte_ldv0(v);
    gteRtpsGum();
    gte_stsxy(out);
}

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

void menuResetWinModes(void)
{
    menuAreaMarker_t *marker;

    memset(&menuWinModes, 0, sizeof(menuWinModes));
    menuWinModes.slide = 146;
    menuWinModes.open = 0;
    menuWinModes.field_10 = 0;
    menuWinModes.markShown = 0;
    menuResetWinModesCountB = 0;
    marker = menuWinModes.markers;
    do {
        marker->alpha = 0;
        marker->x = 0;
        marker->y = 0;
        marker++;
    } while (marker != &menuWinModes.markers[7]);
    menuResetWinModesFlagE = 0;
    menuResetWinModesFlagD = 0;
}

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
INCLUDE_DATA(lit_F120_08c12bdc);
INCLUDE_DATA(lit_F8_08c12be0);
INCLUDE_DATA(lit_F459_08c12be4);
INCLUDE_DATA(lit_F33_08c12be8);
INCLUDE_DATA(lit_F16_08c12bec);
INCLUDE_DATA(lit_F455_08c12bf0);
INCLUDE_DATA(lit_F42_08c12bf4);

INCLUDE_ASM(menuDrawAreaFloor);

INCLUDE_DATA(lit_F16_08c12bf8);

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

INCLUDE_DATA(lit_F12_08c12bfc);

INCLUDE_ASM(menuDrawAreaMapIcon);
INCLUDE_ASM(mapGetTileAttr);
INCLUDE_ASM(menuClearWinModes);
INCLUDE_ASM(func_089A3944);
INCLUDE_ASM(func_089A3980);

INCLUDE_DATA(lit_F14_08c12c00);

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

#ifdef NON_MATCHING
/* Loop-invariant clipping/address calculation and register allocation (60 words differ; size exact) */
void fldBuildVisitGrid(void)
{
    fldGetFloorInfoWork_t *work = cmbGetMapWork();
    u8 *grid = (u8 *)&fldVisitGrid;
    u32 y;
    u8 *row;

    memset(grid, 0, 0x3400);
    if (work->height == 0) {
        return;
    }

    row = grid;
    y = 0;
    do {
        s32 width = work->width;
        if (width > 0) {
            s32 x = 0;
            u8 *cell = row;
            do {
                s32 tile = work->cellTiles[y * width + x] & 0x3F;
                if (tile != 0) {
                    if (tile == 0x3D || tile == 0x33 || tile == 0x34) {
                        *cell |= 1;
                    }
                }
                cell++;
            } while (++x < (width = work->width));
        }
        row += sizeof(fldVisitGrid[0]);
    } while ((s32)++y < work->height);

    for (y = 0; (s32)y < work->height; y++) {
        u32 x;
        u8 *base = grid;
        for (x = 0; (s32)x < work->width; x++) {
            s32 top, bottom, left, right;
            s32 height, width;
            u8 *scanRow;

            if ((work->cellTiles[y * work->width + x] & 0x3F) == 0x3D) {
                continue;
            }
            height = work->height;
            width = work->width;
            bottom = y + 4;
            top = (s32)((u32)y - 4);
            if (bottom >= height) {
                bottom = height - 1;
            }
            right = x + 4;
            top = top < 0 ? 0 : top;
            left = (s32)((u32)x - 4);
            if (right >= width) {
                right = width - 1;
            }
            left = left < 0 ? 0 : left;
            if (top <= bottom) {
                scanRow = base + (top * sizeof(fldVisitGrid[0]) + left);
                for (; top <= bottom; ++top, scanRow += sizeof(fldVisitGrid[0])) {
                    s32 col;
                    u8 *cell = scanRow;
                    for (col = left; col <= right; col++, cell++) {
                        *cell |= 2;
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM(fldBuildVisitGrid);
#endif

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
INCLUDE_DATA(lit_InitFuncIs089a43d0_08c00cbc);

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

INCLUDE_DATA(fldCursorDrawMode);
INCLUDE_DATA(menuResetWinModesCountB);

void fldSetCursorDrawMode(s32 a1)
{
    fldCursorDrawMode = a1;
}

INCLUDE_DATA(lit_F8_08c12c04);
INCLUDE_DATA(lit_F12_08c12c08);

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
  return fldTriggerWork.mode;
}

INCLUDE_ASM(fldSetFloor);
INCLUDE_ASM(qstPictureLoadRoom);
INCLUDE_ASM(qstGetPos_0);
INCLUDE_ASM(qstStartAutoMap);
INCLUDE_ASM(fldExitMap);
INCLUDE_ASM(qstGetDebugWarpPos);

s32 qstGetDebugWarpPosRun(void)
{
    fldGetFloorInfoWork_t *work = cmbGetMapWork();
    s32 x = menuWinModes.cursorX;
    s32 y = menuWinModes.cursorY;
    const u16 *attrs = work->cellAttrs;
    u32 room = (u16)(fldGetCellRoom(fldLocation.floor, x, y) - 1);
    s32 baseRoom = mapGetBgGridSizeGet(fldLocation.map, fldLocation.floor);
    s32 index;

    s32 kind;
    u32 tile;
    u32 attr;
    s32 mode;
    const u16 *tiles;

    room += baseRoom;
    room &= 0xFFFF;
    if (!mapGetBgGridSizeCalc(room)) {
        if (!qstGetRoomNameGet(room)) {
            return 0;
        }
    }
    index = x + y * work->width;
    attr = attrs[index];
    tiles = work->cellTiles;
    tile = tiles[index] & 0x3F;
    mode = (attr >> 13) & 3;
    if (mode == 0) {
        switch (attr & 0xFFF) {
        default: kind = -1; break;
        case 1: kind = 3; break;
        case 2: kind = 3; break;
        case 3: kind = 9; break;
        case 4: kind = 9; break;
        case 5: kind = 4; break;
        case 6: kind = 15; break;
        }
    } else if (mode == 1) {
        switch (attr & 0x1C00) {
        default: kind = -1; break;
        case 0x400: kind = 12; break;
        case 0x800: kind = 1; break;
        case 0xC00: kind = 11; break;
        case 0x1000: kind = 13; break;
        case 0x1400: kind = 10; break;
        case 0x1800: kind = 16; break;
        }
    } else if (mode == 2) {
        kind = 6;
        if ((attr & 0x1800) != 0x800) {
            kind = -1;
        }
    } else {
        kind = -1;
    }
    if (tile != 0x3D && tile != 0x33 && tile != 0x34 && kind != 6) {
        return 0;
    }
    return 1;
}

INCLUDE_DATA(lit_F15_08c12c0c);

INCLUDE_ASM(fldWaitDebugWarpDraw);
INCLUDE_ASM(fldWaitDebugWarp);
INCLUDE_ASM(qstGetEditPosXyz);

void fldDrawPlaceName(void)
{
    menuPlaceName_t *banner = &menuPlaceNameShown;

    if (banner->shown != 0) {
        if (banner->value != 0) {
            s16 *name;
            s32 yOffset, width, frameWidth;
            s32 centerX, textX, textY;

            if (banner->valueB == 0) {
                yOffset = 0;
                name = evtGetCurPlaceName();
            } else {
                yOffset = 24;
                name = fldGetRoomMapName();
            }
            if (*name == -1) {
                return;
            }

            width = fontGetStrWidth((char *)name, -1, 32);
            if (width < 140) {
                width = 140;
            }
            textX = banner->x;
            textY = banner->y + (u32)yOffset;
            centerX = width / 2;
            frameWidth = width + 24;
            fontDrawStrCenter((char *)name, (s16)(12 + (textX + centerX)), (s16)(textY + 3),
                              14, 14, 123, 0xFFFFFFFF, -1, 32);
            mmpDrawNameFrame(124, banner->x, yOffset + banner->y, frameWidth, 21, 100);
            if (banner->debugWarpFlag < 0) {
                s32 x = banner->x - 76;
                banner->x = x;
                if (x < -304) {
                    banner->x = -304;
                    banner->debugWarpFlag = 0;
                    banner->shown = 0;
                }
            } else if (banner->debugWarpFlag > 0) {
                s32 x = banner->x + 76;
                banner->x = x;
                if (x > 4) {
                    banner->x = 4;
                    banner->debugWarpFlag = 0;
                }
            }
            if (banner->valueB != 0) {
                s32 compassX = -(u32)banner->x;
                s32 compassY = banner->y;
                compassX += 428;
                compassY += 33;
                fldDrawPlaceNameCompassFrame(compassX, compassY);
                fldDrawPlaceNameCompassGlyphs(compassX, compassY, fldGetCameraRotY());
            }
        } else {
            fldFloorState_t *floor = sysGetModeFieldIndex();
            s32 width, yOffset, room, compassX, compassY;
            u16 *suffix;

            if (banner->shown == 0) {
                return;
            }
            if (banner->valueB != 0) {
                yOffset = 24;
            } else {
                yOffset = 0;
            }
            suffix = banner->valueC;
            if ((u8)(fldLocation.map - 39) < 6 &&
                (room = fldGetCellRoom(fldLocation.floor, fldLocation.x, fldLocation.y)) != 0) {
                s32 base = mapGetBgGridSizeGet(fldLocation.map, fldLocation.floor);
                s16 *name = qstGetMapName(room + base - 1);
                s32 centerX, textX, textY;
                if ((width = fontGetStrWidth((char *)name, -1, 256)) < 140) {
                    width = 140;
                }
                textY = banner->y + (u32)yOffset;
                textX = banner->x;
                centerX = width / 2;
                fontDrawStrCenter((char *)name, (s16)(12 + (textX + centerX)), (s16)(textY + 3),
                                  14, 14, 123, 0xFFFFFFFF, -1, 32);
            } else {
                s32 total = fontGetEventStrWidth(floor->floorEntryTable->name, 4096, 10);
                s32 xOffset;

                if (suffix != NULL && *suffix != 0) {
                    s32 suffixWidth = fontGetEventStrWidth(suffix, 4096, 10);
                    if (suffixWidth != 0) {
                        total += suffixWidth + 14;
                    }
                }
                xOffset = 0;
                if (total < 140) {
                    xOffset = 70 - total / 2;
                }
                fontDrawEventStr(floor->floorEntryTable->name, xOffset + banner->x + 12, yOffset + banner->y + 3,
                                 14, 14, 123, 0xFFFFFFFF, 4096, 10);
                width = fontGetEventStrWidth(floor->floorEntryTable->name, 4096, 10);
                if (suffix != NULL && *suffix != 0) {
                    u32 color = banner->valueD != 0 ? 0xFF555555 : 0xFFFFFFFF;
                    if (fontDrawEventStr(suffix, width + (xOffset + banner->x) + 26, yOffset + banner->y + 3,
                                         14, 14, 123, color, 4096, 10) > 0) {
                        u16 separator[2] = {0x0600, 0xFFFF};
                        fontDrawStr((char *)separator, banner->x + xOffset + width + 12, banner->y + yOffset + 3,
                                    14, 14, 123, color, -1, 1);
                        width += fontGetEventStrWidth(suffix, 4096, 10) + 14;
                    }
                }
            }
            mmpDrawNameFrame(124, banner->x, yOffset + banner->y, width < 140 ? 164 : width + 24, 21, 100);
            fldTimerDraw();
            compassX = -(u32)banner->x;
            compassY = banner->y;
            compassX += 428;
            compassY += 33;
            fldDrawPlaceNameCompassFrame(compassX, compassY);
            fldDrawPlaceNameCompassGlyphs(compassX, compassY, fldInitPlayerValueB.rotation.vy);
            if (banner->debugWarpFlag < 0) {
                s32 x = banner->x - 76;
                banner->x = x;
                if (x < -304) {
                    banner->x = -304;
                    banner->debugWarpFlag = 0;
                    banner->shown = 0;
                }
            } else if (banner->debugWarpFlag > 0) {
                s32 x = banner->x + 76;
                banner->x = x;
                if (x > 4) {
                    banner->x = 4;
                    banner->debugWarpFlag = 0;
                }
            }
            fldTimerUpdateMove();
        }
    }
}

INCLUDE_DATA(lit_JtblCheckCellBlocked_08c00cec);

INCLUDE_ASM(fldCheckCellBlocked);
INCLUDE_ASM(qstTriggerMapUpdateProc);
INCLUDE_ASM(qstPictureWaitConfirm);
INCLUDE_ASM(qstWaitWarp);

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
        menuWinModes.mode = 1;
        menuWinModes.offsetX = 0;
        menuWinModes.offsetY = 0;
        menuPlaceNameShown.shown = 1;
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

INCLUDE_ASM(menuWinMapRestore);
INCLUDE_ASM(menuWinUpdateMap);
INCLUDE_ASM(fldStartEditPos);
INCLUDE_ASM(fldLeaveMap);
INCLUDE_ASM(qstTriggerPosExit);
INCLUDE_DATA(fldDebugWarpFlagC);
INCLUDE_DATA(menuWinFlag);
INCLUDE_DATA(fldMapReady);
INCLUDE_DATA(qstEditPos);
INCLUDE_DATA(fldTriggerWork);
INCLUDE_DATA(D_08D03D5C);

#ifdef NON_MATCHING
/* cursor comparison order and camera conversion register allocation (13 words differ) */
void fldDebugWarp(s32 findPlace)
{
    s32 cursorX, cursorY;
    s32 x, y, scaledY;
    s32 xBias, zBias;
    s32 fadeIn;
    menuPlaceName_t *banner = &menuPlaceNameShown;
    void (*loadRoom)(void);

    drawFadeOutBlack(16);
    drawFadeWait();
    fldTriggerWork.mode = 1;
    sysFlushStart();
    sysReopenPack();
    loadRoom = fldTriggerWork.loadRoomCallback;
    if (loadRoom != NULL) {
        loadRoom();
    }
    sysFlushPendingFrames();
    cursorX = menuWinModes.cursorX;
    cursorY = menuWinModes.cursorY;
    y = (s32)((u32)cursorY << 24) >> 24;
    scaledY = y * 256;
    x = (s32)((u32)cursorX << 24) >> 24;
    xBias = zBias = 127;
    if (x > 0) xBias = 128;
    if (y < 0) zBias = 128;
    fldDebugWarpFlagC[0] = 0;
    fldCursorDrawMode = 0;
    fldLocation.x = cursorX;
    fldLocation.y = cursorY;
    fldLocation.dir = 0;
    fldInitPlayer(x * 256 - xBias, 0, zBias - scaledY);

    fldDebugWarpSetPlayerPosition(fldInitPlayerValueB.camOffset[1], fldInitPlayerValueB.camOffset[2],
                                 fldInitPlayerValueB.camOffset[0]);
    fldInitCoords();
    fldUpdatePlayerTile(1);
    if (findPlace != 0) {
        goto place;
    }
    fadeIn = 1;

showName:
    fldLocation.fldTimerRunning = 0;
    banner->value = 0;
    banner->valueB = 1;
    banner->shown = 1;
    if (banner->debugWarpFlag == 0) {
        if (banner->x < -299) {
            banner->debugWarpFlag = 1;
        }
    }
    fldTimerStartMove(3);
    if (fadeIn != 0) {
        goto fade;
    }

wait:
    do {
        sysWaitFrame(0);
    } while (banner->debugWarpFlag != 0);
    return;

place:
    if (qstFindPlaceAtCursor() < 0) {
        fadeIn = 1;
        goto showName;
    }
    fadeIn = 0;
    qstNpcPlacePickAtCursor();
    goto showName;

fade:
    drawFadeInBlack(16);
    drawFadeWait();
    goto wait;
}
#else
INCLUDE_ASM(fldDebugWarp);
#endif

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
INCLUDE_DATA(lit_F128_08c12c10);
INCLUDE_DATA(lit_F32_08c12c14);
INCLUDE_DATA(lit_F16_08c12c18);
INCLUDE_DATA(lit_F8_08c12c1c);
INCLUDE_DATA(lit_F12_08c12c20);
INCLUDE_DATA(lit_F80_08c12c24);

INCLUDE_ASM(fldDrawFloorLabel);

static inline __attribute__((always_inline)) void qstOffsetEntryX(s16 *axis, u16 origin, s32 step)
{
    s16 start = origin;
    s16 pos = start + step;
    s16 remainder;

    *axis = pos;
    if ((s16)(pos % 100) == 0)
        *axis = start + step * 2;
    pos = *axis;
    remainder = pos % 50;
    if (remainder != 0) {
        pos -= remainder;
        *axis = pos;
        if ((s16)(pos % 100) == 0)
            *axis = pos + step;
    }
}

static inline __attribute__((always_inline)) void qstOffsetEntryAxis(s16 *axis, s32 step)
{
    s16 start = *axis;
    s32 first = (s16)(start + step);
    s16 remainder;
    s16 snapped;

    *axis = first;
    if ((s16)(first % 100) == 0)
        *axis = start + step * 2;
    snapped = *axis;
    remainder = snapped % 50;
    if (remainder != 0) {
        snapped -= remainder;
        *axis = snapped;
        if ((s16)(snapped % 100) == 0)
            *axis = snapped + step;
    }
}

s32 qstTriggerPosLoadRoom(s32 findPlace, s32 roomEntry)
{
    s32 roomId = (u16)(fldGetCellRoom(fldLocation.floor, menuWinModes.cursorX, menuWinModes.cursorY) - 1);
    s32 baseRoom = mapGetBgGridSizeGet(fldLocation.map, fldLocation.floor);
    mapAreaData_t *areas;
    mapArea_t *entry;
    u32 entryDir;
    u16 x, z;
    u32 view;
    menuPlaceName_t *placeName;

    roomId += baseRoom;
    drawFadeOutBlack(16);
    roomId = (u16)roomId;
    drawFadeWait();
    fldSaveTexPages();
    fldTriggerWork.mode = 2;
    fldTriggerWork.fldMapId = roomId;
    sysFlushStart();
    sysReopenPack();
    qstInitMapImages(1);
    mapLoadRoom(roomId);
    mapInitDraw();
    fldTriggerWork.x = 0;
    fldTriggerWork.y = 0;
    fldTriggerWork.z = 0;
    fldCameraSetOffset(&fldTriggerWork.x);
    sysWaitFrame(0);
    if (fldTriggerWork.loadRoomCallback != NULL)
        fldTriggerWork.loadRoomCallback();
    sysFlushPendingFrames();

    areas = mapGetAreaData();
    entry = areas->entries + roomEntry;
    z = entry->entryZ;
    x = entry->entryX;
    entryDir = entry->entryDir;
    fldTriggerWork.z = z;
    fldTriggerWork.x = x;
    fldTriggerWork.y = 0;
    switch (entryDir) {
    case 1:
        qstOffsetEntryX(&fldTriggerWork.x, x, 50);
        qstOffsetEntryAxis(&fldTriggerWork.z, 50);
        view = 4;
        break;
    case 4:
        qstOffsetEntryX(&fldTriggerWork.x, x, 50);
        qstOffsetEntryAxis(&fldTriggerWork.z, -50);
        view = 6;
        break;
    case 0x10:
        qstOffsetEntryX(&fldTriggerWork.x, x, 50);
        qstOffsetEntryAxis(&fldTriggerWork.z, -50);
        view = 0;
        break;
    case 0x40:
        qstOffsetEntryX(&fldTriggerWork.x, x, -50);
        qstOffsetEntryAxis(&fldTriggerWork.z, -50);
        view = 2;
        break;
    default:
        view = (u16)entryDir;
        break;
    }
    if (fldTriggerWork.entryX != -1) {
        if (roomId == fldTriggerWork.entryRoom) {
            fldTriggerWork.x = fldTriggerWork.entryX;
            fldTriggerWork.z = fldTriggerWork.entryZ;
        }
    }
    fldSetCameraView((view - 1u) & 7);
    mapSetCursorPos(fldTriggerWork.x, fldTriggerWork.y, fldTriggerWork.z);
    mapSetCursorPos(fldTriggerWork.x, fldTriggerWork.y, fldTriggerWork.z);
    if (findPlace && qstFindPlaceInRoom() >= 0)
        qstNpcPlacePickAtCursor();
    fldLocation.fldTimerRunning = 0;
    menuPlaceNameShown.shown = 1;
    menuPlaceNameShown.value = 1;
    menuPlaceNameShown.valueB = 1;
    if (!menuPlaceNameShown.debugWarpFlag && menuPlaceNameShown.x < -299)
        menuPlaceNameShown.debugWarpFlag = 1;
    drawFadeInBlack(16);
    drawFadeWait();
    placeName = &menuPlaceNameShown;
    do {
        sysWaitFrame(0);
    } while (placeName->debugWarpFlag != 0);
    return 0;
}

INCLUDE_DATA(lit_InitFuncIs089a7b30_08c00d08);
INCLUDE_DATA(lit_JtblFuncIs089a7b30_08c00d10);

#ifdef NON_MATCHING
/* switch and text literal data, branch scheduling and regalloc (687 words differ; 10 words longer) */
s32 fldDebugPosSelect(void)
{
    fldGetFloorInfoWork_t *map = cmbGetMapWork();
    u16 *cellAttrs = map->cellAttrs;
    s32 index = (u16)menuWinModes.cursorX + (u16)menuWinModes.cursorY * map->width;
    u16 attr = cellAttrs[index];
    s32 kind;
    s32 tile;
    s32 attrType;
    s32 findPlace;
    s32 skipExit;
    s32 skipSound;
    cmbExit_t *exit;
    s32 mode;
    s32 region = (attr >> 13) & 3;

    if (region == 0) {
        switch (attr & 0xfff) {
        case 1:
        case 2:
            kind = 3;
            break;
        case 3:
        case 4:
            kind = 9;
            break;
        case 5:
            kind = 4;
            break;
        case 6:
            kind = 15;
            break;
        default:
            kind = -1;
            break;
        }
    } else if (region == 1) {
        switch (attr & 0x1c00) {
        case 0x400:
            kind = 12;
            break;
        case 0x800:
            kind = 1;
            break;
        case 0xc00:
            kind = 11;
            break;
        case 0x1000:
            kind = 13;
            break;
        case 0x1400:
            kind = 10;
            break;
        case 0x1800:
            kind = 16;
            break;
        default:
            kind = -1;
            break;
        }
    } else if (region == 2) {
        kind = 6;
        if ((attr & 0x1800) != 0x800) {
            kind = -1;
        }
    } else {
        kind = -1;
    }
    tile = map->cellTiles[index] & 0x3f;
    attrType = attr & 0x7800;
    findPlace = fldTriggerWork.fldDebugPosSelectFlagC;
    skipExit = fldTriggerWork.fldDebugPosSelectFlagD;
    skipSound = fldTriggerWork.fldFreeStaListEnd;
    fldTriggerWork.fldDebugPosSelectFlagC = 0;
    fldTriggerWork.fldDebugPosSelectFlagD = 0;
    fldTriggerWork.fldFreeStaListEnd = 0;
    btlUpdatePadKeyState();

    if (attrType == 0x4800) {
        exit = &FLD_EXITS_FROM_LINK(map->rec->cmbExit)[attr & 0x1ff];
        if (exit->kind != 0) {
            exit = NULL;
        }
    } else {
        exit = NULL;
    }
    if ((attr & 0x7c00) == 0x2800) {
        exit = &FLD_EXITS_FROM_LINK(map->rec->cmbExit)[attr & 0x3ff];
    }

    if (sysPadCheckTrigger(0x2000) && fldTriggerWork.fldDebugPosSelectValueC != 0) {
        if (attr == 0x8000 || qstGetDebugWarpPosRun() != 0) {
            mode = fldTriggerWork.mode;
            if (mode == 0) {
                goto reject;
            }
        } else {
            mode = fldTriggerWork.mode;
            if (mode == 0) {
                s32 roomKind;
                s32 roomTile;
                if (exit != NULL) {
                    u8 floor;
                    sndPlaySe(0, 0);
                    floor = (u8)exit->floor;
                    fldLocation.floor = floor;
                    menuWinModes.cursorY = (s16)exit->z;
                    menuWinModes.cursorX = (s16)exit->x;
                    map->request = floor;
                    fldGetFloorInfo(map, floor);
                    fldFindFloorEntry();
                    fldChangeFloor(0);
                    fldBuildVisitGrid();
                    goto move;
                }
                roomKind = kind == 6;
                roomTile = tile == 0x3d;
                if (!roomKind && !roomTile) {
                    if (fldTriggerWork.fldDebugPosSelectValueD != 0) {
                        goto reject;
                    }
                    sndPlaySe(0, 0);
                    fldDebugWarp(findPlace);
                    if (findPlace != 0 && qstFindPlaceAtCursor() >= 0) {
                        fldMapReady = 1;
                        goto savePosition;
                    }
                    goto move;
                }
                if (fldTriggerWork.fldDebugPosSelectValueD == 0) {
                    s32 room;
                    if (fldTriggerWork.fldNpcPlaceMode != 0) {
                        if (kind == 1 || roomKind || kind == 7 || roomTile) {
                            goto reject;
                        }
                    }
                    sndPlaySe(0, 0);
                    room = 0;
                    if (attrType == 0x4800) {
                        room = (attr & 0x3f) - 0x38;
                        if (room < 0) {
                            room = 0;
                        }
                    }
                    qstTriggerPosLoadRoom(findPlace, room);
                    if (findPlace != 0 && qstFindPlaceInRoom() >= 0) {
                        fldMapReady = 2;
                        goto savePosition;
                    }
                    goto move;
                }
                if (qstGetDebugWarpPosRun() == 0) {
                    s32 room;
                    fldMapReady = 1;
                    room = fldGetCellRoom(fldLocation.floor, menuWinModes.cursorX, menuWinModes.cursorY) - 1;
                    qstEditPos[6] = room;
                    qstEditPos[6] = room + mapGetBgGridSizeGet(fldLocation.map, fldLocation.floor);
                    return 0;
                }
                goto reject;
            }
        }
        if (mode == 1 || mode == 2) {
            fldMapReady = mode;
            if (skipSound == 0) {
                sndPlaySe(0, 0);
            }
            goto savePosition;
        }
        goto move;
    }

    if (!skipExit && sysPadCheckTrigger(0x4000) && (u32)(fldTriggerWork.mode - 1) < 2) {
        sndPlaySe(0, 1);
        qstTriggerPosExit();
        goto move;
    }
    if (sysPadCheckTrigger(0x4000) && fldTriggerWork.mode == 0) {
        sndPlaySe(0, 1);
        fldMapReady = 0;
        return 0;
    }
    if (sysPadCheckTrigger(0x8000) && fldTriggerWork.fldMapEntered == 0) {
        switch (fldTriggerWork.mode) {
        case 0:
            if (attr == 0x8000 || kind == 1 || kind == 7 || exit != NULL) {
                goto reject;
            }
            if (kind == 6 || tile == 0x3d) {
                sndPlaySe(0, 0x100);
                qstTriggerPosLoadRoom(0, 0);
            } else {
                sndPlaySe(0, 0x100);
                fldDebugWarp(0);
            }
            break;
        case 1: {
            fldFloorState_t *state;
            sndPlaySe(0, 0x100);
            drawFadeOutBlack(16);
            drawFadeWait();
            fldTriggerWork.mode = 0;
            fldSaveFloorState();
            state = sysGetModeFieldIndex();
            menuWinModes.cursorX = state->x;
            menuWinModes.cursorY = (s8)state->y;
            drawFadeInBlack(16);
            drawFadeWait();
            break;
        }
        case 2:
            sndPlaySe(0, 0x100);
            drawFadeOutBlack(16);
            drawFadeWait();
            mapFreeAll();
            fldRestoreTexPages();
            fldTriggerWork.mode = 0;
            drawFadeInBlack(16);
            drawFadeWait();
            break;
        }
    }
    goto move;

reject:
    sndPlaySe(0, 4);
move:
    mode = fldTriggerWork.mode;
    if (mode == 0) {
        s32 oldX;
        s32 oldY;
        s32 moved;
        map = cmbGetMapWork();
        fldSaveFloorState();
        oldX = menuWinModes.cursorX;
        oldY = menuWinModes.cursorY;
        if (sysPadGetRepeatBits(0x10)) {
            if (--menuWinModes.cursorY < 0) {
                menuWinModes.cursorY = 0;
                goto movedCursor;
            }
        } else if (sysPadGetRepeatBits(0x40)) {
            if (++menuWinModes.cursorY >= map->height) {
                menuWinModes.cursorY = map->height - 1;
                goto movedCursor;
            }
        } else if (sysPadGetRepeatBits(0x80)) {
            if (--menuWinModes.cursorX < 0) {
                menuWinModes.cursorX = 0;
                goto movedCursor;
            }
        } else if (sysPadGetRepeatBits(0x20)) {
            if (++menuWinModes.cursorX >= map->width) {
                menuWinModes.cursorX = map->width - 1;
                goto movedCursor;
            }
        }
        fldSelectFloorInput();
    movedCursor:
        moved = oldX != menuWinModes.cursorX || oldY != menuWinModes.cursorY;
        attr = cellAttrs[(u16)menuWinModes.cursorX + (u16)menuWinModes.cursorY * map->width];
        if ((attr & 0x7800) == 0x4800) {
            exit = &FLD_EXITS_FROM_LINK(map->rec->cmbExit)[attr & 0x1ff];
            if (exit->kind == 0) {
                char *name = fldDebugPosSelectCalc((s16)exit->map, (s16)exit->floor);
                if (name != NULL) {
                    char suffix[8] = "\x01\x56\x05\xda\x0d\xee\xff\xff";
                    s32 width = fontGetStrWidth(name, -1, 0x20);
                    s32 left = 240 - (width + 24) / 2;
                    s16 textX = left;
                    fontDrawStr(name, textX + 12, 104, 14, 14, 122, 0xffe6e6e6, -1, 0x20);
                    fontDrawStr(suffix, textX + width + 12, 104, 14, 14, 122, 0xffe6e6e6, -1, 0x20);
                    mmpDrawNameFrame(124, left, 101, width + 66, 21, 100);
                }
            }
        }
        if (moved) {
            sndPlaySe(0, 2);
        }
    } else if (mode == 1) {
        s8 oldX;
        s8 oldY;
        fldDebugWarpX = fldInitPlayerValueB.camOffset[0];
        fldDebugWarpY = fldInitPlayerValueB.camOffset[1];
        fldDebugWarpZ = fldInitPlayerValueB.camOffset[2];
        oldX = fldLocation.x;
        oldY = fldLocation.y;
        fldUpdateTurnInput();
        fldUpdatePlayerTurn();
        fldUpdatePlayerTile(1);
        cmbUpdatePlayerSpr(0);
        fldDrawObjPrimsNop();
        if (oldX != fldLocation.x || oldY != fldLocation.y) {
            sndPlaySe(0, 2);
        }
    } else if (mode == 2) {
        s16 oldX = fldTriggerWork.x;
        s16 oldZ = fldTriggerWork.z;
        fldDebugMoveCursor();
        if (oldX != fldTriggerWork.x || oldZ != fldTriggerWork.z) {
            sndPlaySe(0, 2);
        }
    }
    return 1;

savePosition:
    if (fldTriggerWork.mode == 1) {
        menuWinModes.cursorY = fldLocation.y;
        menuWinModes.cursorX = fldLocation.x;
    }
    qstEditPos[1] = fldLocation.map;
    qstEditPos[2] = fldLocation.floor;
    qstEditPos[3] = menuWinModes.cursorX;
    qstEditPos[4] = menuWinModes.cursorY;
    qstEditPos[5] = fldLocation.dir;
    qstEditPos[0] = 0;
    if (fldMapReady == 2) {
        qstEditPos[0] = 1;
        qstEditPos[6] = fldTriggerWork.fldMapId;
        qstEditPos[7] = fldTriggerWork.positionWords[0];
        qstEditPos[8] = fldTriggerWork.positionWords[1];
        qstEditPos[9] = 0;
    }
    return 0;
}
#else
INCLUDE_ASM(fldDebugPosSelect);
#endif

INCLUDE_DATA(lit_JtblFuncIs089a8630_08c00d2c);

INCLUDE_ASM(fldGetMapTileKind);
INCLUDE_ASM(menuDrawAutoMapCells);

INCLUDE_DATA(lit_JtblFuncIs089a8fe4_08c00d48);
INCLUDE_DATA(lit_F48_08c12c28);
INCLUDE_DATA(lit_F16_08c12c2c);
INCLUDE_DATA(lit_F8_08c12c30);
INCLUDE_DATA(lit_F1_08c12c34);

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

INCLUDE_DATA(lit_JtblFuncIs089aa58c_08c00d64);
INCLUDE_DATA(cmbClearCharasEndB);
INCLUDE_DATA(fldDebugPosSelectValueC);
INCLUDE_DATA(fldDebugPosSelectValueD);
INCLUDE_DATA(fldNpcPlaceMode);
INCLUDE_DATA(fldMapDrawPaused);
INCLUDE_DATA(fldEditPosMode);
INCLUDE_DATA(fldMapEntered);
INCLUDE_DATA(fldDebugPosSelectFlagC);
INCLUDE_DATA(fldDebugPosSelectFlagD);
INCLUDE_DATA(fldObjReload);
INCLUDE_DATA(fldFreeStaListEnd);
INCLUDE_DATA(mapCursor);
INCLUDE_DATA(D_08D03D94);
INCLUDE_DATA(map0);
INCLUDE_DATA(skipPlace);
INCLUDE_DATA(skipMob);
INCLUDE_DATA(D_08D03DA8);
INCLUDE_DATA(fldLeaveMapFunc);
INCLUDE_DATA(D_08D03DB4);
INCLUDE_DATA(fldMapId);
INCLUDE_DATA(qstPosCount);
INCLUDE_DATA(D_08D03DC0);
INCLUDE_DATA(fldDebugWarpZ);
INCLUDE_DATA(fldDebugWarpY);
INCLUDE_DATA(fldDebugWarpX);
INCLUDE_DATA(menuResetWinModesFlagD);
INCLUDE_DATA(menuResetWinModesFlagE);
INCLUDE_DATA(menuPlaceNameShown);
INCLUDE_DATA(menuWinModes);
INCLUDE_DATA(lit_F6_08c12c38);
INCLUDE_DATA(lit_F9_08c12c3c);
INCLUDE_DATA(lit_F47_08c12c40);
INCLUDE_DATA(lit_F15_08c12c44);
INCLUDE_DATA(lit_F25_08c12c48);
INCLUDE_DATA(lit_F135_08c12c4c);
INCLUDE_DATA(lit_F128_08c12c50);

#ifdef NON_MATCHING
/* 512 real diffs: cold block order, quad stores and warp draw scheduling */
void fldDrawAutoMap(void)
{
    fldTriggerWork_t *work = &fldTriggerWork;
    s32 mode = work->mode;
    struct {
        s32 layer;
        SVECTOR point;
        s16 nw[2], ne[2], se[2], sw[2];
        GuVertexCV16 quad[4];
    } draw;

    if (work->fldMapDrawPaused)
        return;

    if (mode == 0) {
        s32 cursorState;
        s32 select;
        s32 timer;
        s32 frame;
        s32 cursorWidth, cursorX;
        u32 color;

        menuDrawAreaFloor();
        menuDrawAreaMap(7, 28, 0);
        menuDrawAutoMapCells(7, 28);
        if (work->fldDebugPosSelectValueC) {
            s16 x, y;
            s32 i;
            s32 pixel;
            const menuAreaMapWork_t *winModes = &menuWinModes;

            x = 7;
            do {
                menuDrawLine(0x95, x, 28, x, 267, 0x3327E072, 0x3327E072);
                x += 14;
            } while (x != 497);
            y = 28;
            do {
                menuDrawLine(0x95, 4, y, 475, y, 0x3327E072, 0x3327E072);
                y += 14;
            } while (y != 280);
            menuDrawLine(0x95, 7, 57, 442, 57, -1, -1);

            i = 0;
            pixel = 29;
            do {
                u32 cursor = winModes->cursorX;
                u32 number = cursor + (u32)i - 15;
                s32 leadingX;

                color = number == cursor ? -1 : 0xFF4B4B4B;
                leadingX = pixel - 6;
                if (number < 100) {
                    const u8 *digits = (const u8 *)sysSplitDigits(number);
                    if (digits[1] != 0)
                        drawCmdCreateSprite(0xED, 0x95, color, digits[1] * 6, 0.0f, 6.0f, 9.0f, leadingX, 47.0f);
                    drawCmdCreateSprite(0xED, 0x95, color, digits[0] * 6, 0.0f, 6.0f, 9.0f, pixel, 47.0f);
                }
                i++;
                pixel += 14;
            } while (i != 30);
            menuDrawLine(0x95, 21, 48, 21, 238, color, color);

            {
                s32 row = 0;
                s32 rowPixel = 60;
                do {
                    u32 cursor = winModes->cursorY;
                    u32 number = cursor + (u32)row - 6;
                    u32 rowColor = number == cursor ? -1 : 0xFF4B4B4B;

                    if (number < 100) {
                        const u8 *digits = (const u8 *)sysSplitDigits(number);
                        if (digits[1] != 0)
                            drawCmdCreateSprite(0xED, 0x95, rowColor, digits[1] * 6, 0.0f, 6.0f, 9.0f, 9.0f, (f32)rowPixel);
                        drawCmdCreateSprite(0xED, 0x95, rowColor, digits[0] * 6, 0.0f, 6.0f, 9.0f, 15.0f, (f32)rowPixel);
                    }
                    ++row;
                    rowPixel += 14;
                } while (row != 13);
            }
        }

        select = work->mapCursor;
        cursorState = work->fldEditPosMode;
        if (select == 1) {
            s32 x = menuWinModes.cursorX;
            s32 y = menuWinModes.cursorY;
            fldGetFloorInfoWork_t *floor = cmbGetMapWork();
            u16 attr = floor->cellAttrs[x + y * floor->width];
            s32 kind = (attr >> 13) & 3;
            s32 mark = -1;

            if (kind == 0) {
                switch (attr & 0xFFF) {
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
            } else if (kind == select) {
                u32 detail = attr & 0x1C00;
                if (detail == 0xC00)
                    mark = 11;
                else if (detail < 0xC01) {
                    if (detail == 0x400)
                        mark = 12;
                    else if (detail == 0x800)
                        mark = 1;
                } else if (detail == 0x1400)
                    mark = 10;
                else if (detail == 0x1800)
                    mark = 16;
                else if (detail == 0x1000)
                    mark = 13;
            } else if (kind == 2 && (attr & 0x1800) == 0x800) {
                mark = 6;
            }
            if (attr == 0x8000 || mark == 1 || mark == 7)
                cursorState = 1;
            else if (qstGetDebugWarpPosRun())
                cursorState = 1;
        } else if (select == 2) {
            s32 x = menuWinModes.cursorX;
            s32 y = menuWinModes.cursorY;
            fldGetFloorInfoWork_t *floor = cmbGetMapWork();
            s32 index = x + y * floor->width;
            u16 tiles = floor->cellTiles[index];
            u16 attr = floor->cellAttrs[index];
            s32 kind = (attr >> 13) & 3;

            if ((tiles & 0x3F) != 0x3D && (kind != select || (attr & 0x1800) != 0x800))
                cursorState = 1;
            else if (qstGetDebugWarpPosRun())
                cursorState = 1;
        }

        timer = ++work->cursorTimer;
        if ((u32)timer == 40) {
            work->cursorTimer = 0;
            work->cursorFrame = 0;
        } else if (timer < 10) {
            work->cursorFrame = 0;
        } else if (timer < 20) {
            work->cursorFrame = 1;
        } else if (timer < 30) {
            work->cursorFrame = 2;
        } else if (timer < 40) {
            work->cursorFrame = 1;
        }

        fldDrawAutoMapCursorQuad(draw.quad, -1, 245, 154);
        drawCmdCreatePolyG4(0x8D, draw.quad);
        if (cursorState == 0)
            color = 0x157B34;
        else if (cursorState == 1)
            color = 0xFF;
        else if (cursorState == 2) {
            menuDrawAreaMark(11, 231, 140, 138);
            color = 0xFF0000;
        } else
            color = -1;
        color = menuGetBlinkColorCalc(&cmbClearCharasEndB, color, 100);
        menuUpdateCursorBlink(&cmbClearCharasEndB);
        fldDrawAutoMapCursorQuad(draw.quad, color, 246, 155);
        drawCmdCreatePolyG4(0x8C, draw.quad);
        if (cursorState != 0)
            goto alternateBorder;
        color = 0xFF157B34;

    drawBorder:
        menuDrawLine(0x8B, 231, 140, 245, 140, color, color);
        menuDrawLine(0x8B, 245, 140, 245, 154, color, color);
        menuDrawLine(0x8B, 231, 154, 246, 154, color, color);
        menuDrawLine(0x8B, 231, 140, 231, 154, color, color);

        frame = work->cursorFrame;
        cursorWidth = frame == 2 ? 24 : 25;
        cursorX = frame == 2 ? 227 : 226;
        if (cursorState == 0)
            drawCmdCreateSprite(0xE1, 0x8D, -1, frame * 25, 0.0f, cursorWidth, 25.0f, cursorX, 135.0f);
        else if (cursorState == 1)
            drawCmdCreateSprite(0xE1, 0x8D, 0xFF0000FF, frame * 25, 25.0f, cursorWidth, 25.0f, cursorX, 135.0f);
        else if (cursorState == 2)
            drawCmdCreateSprite(0xE1, 0x8D, 0xFFFF0000, frame * 25, 25.0f, cursorWidth, 25.0f, cursorX, 135.0f);
        if (!menuMesBandCheckActive())
            fldDrawFloorLabel(0x7B, menuWinModes.cursorX, menuWinModes.cursorY, 4, 248);
        goto drawOverlay;

    alternateBorder:
        if (cursorState == 1)
            goto blueBorder;
        if (cursorState == 2)
            color = 0xFFFF0000;
        goto drawBorder;

    blueBorder:
        color = 0xFF0000FF;
        goto drawBorder;
    } else if (mode == 1) {
        f32 x, z;
        s16 xMin, xMax, zMin, zMax;
        s32 cursorState;
        s32 mapCursor, x0, y0, map0, skipPlace, skipMob;
        u32 color;

        fldMapViewDraw();
        mapCursor = work->mapCursor;
        x = fldDebugWarpX;
        z = fldDebugWarpZ;
        cursorState = fldCursorDrawMode;
        x0 = work->x0;
        y0 = work->y0;
        map0 = work->map0;
        skipPlace = work->skipPlace;
        skipMob = work->skipMob;
        if (mapCursor) {
            if (qstCheckCellOccupied(fldLocation.x, fldLocation.y, ((fldLocation.map << 8) + fldLocation.floor) | 0x8000,
                                     x0, y0, map0, skipPlace, skipMob))
                cursorState = mode;
        }

        xMin = (s32)(x - 128.0f);
        zMin = (s32)(z - 128.0f);
        fldDrawAutoMapProject(&draw.point, xMin, zMin, draw.nw);
        xMax = (s32)(x + 128.0f);
        zMax = (s32)(z + 128.0f);
        fldDrawAutoMapProject(&draw.point, xMax, zMin, draw.ne);
        fldDrawAutoMapProject(&draw.point, xMax, zMax, draw.se);
        fldDrawAutoMapProject(&draw.point, xMin, zMax, draw.sw);
        gte_stszotz(&draw.layer);
        draw.layer = 256;
        fldDrawAutoMapWarpQuad(draw.quad, -1, draw.nw, draw.ne, draw.se, draw.sw);
        drawCmdCreatePolyG4(256, draw.quad);
        if (cursorState == 0)
            color = 0x157B34;
        else if (cursorState == mode)
            color = 0xFF;
        else if (cursorState == 2)
            color = 0xFF0000;
        else
            color = -1;
        color = menuGetBlinkColorCalc(fldDebugWarpFlagC, color, 100);
        menuUpdateCursorBlink(fldDebugWarpFlagC);
        fldDrawAutoMapWarpQuad(draw.quad, color, draw.nw, draw.ne, draw.se, draw.sw);
        drawCmdCreatePolyG4(draw.layer - 1, draw.quad);
        if (cursorState == 0)
            color = 0xFF27E072;
        else if (cursorState == 1)
            color = 0xFF0000FF;
        else if (cursorState == 2)
            color = 0xFFFF0000;
        menuDrawLine(draw.layer - 2, draw.sw[0], draw.sw[1], draw.se[0], draw.se[1], color, color);
        menuDrawLine(draw.layer - 2, draw.se[0], draw.se[1], draw.ne[0], draw.ne[1], color, color);
        menuDrawLine(draw.layer - 2, draw.ne[0], draw.ne[1], draw.nw[0], draw.nw[1], color, color);
        menuDrawLine(draw.layer - 2, draw.nw[0], draw.nw[1], draw.sw[0], draw.sw[1], color, color);
        work->mapCursor = 0;
        fldCursorDrawMode = 0;
        if (!menuMesBandCheckActive())
            fldDrawFloorLabel(0x20, fldLocation.x, fldLocation.y, 4, 248);
    } else if (mode == 2) {
        if (!menuMesBandCheckActive())
            fldDrawFloorLabel(0x20, (s16)(work->x / 100), -(s16)(work->z / 100), 4, 248);
    }

drawOverlay:
    if (work->draw != NULL)
        work->draw();
    if (work->fldObjReload) {
        if (work->mode == 2)
            mapSetCursorState(2);
        else
            fldCursorDrawMode = 2;
    }
}
#else
INCLUDE_ASM(fldDrawAutoMap);
#endif

INCLUDE_DATA(menuAreaInfoTitleLayout);
INCLUDE_DATA(menuDrawAreaMapValueC);
INCLUDE_DATA(menuDrawAreaMapValueD);
INCLUDE_DATA(menuDrawAreaMapBuf);
INCLUDE_DATA(fldMapBitMasks);
INCLUDE_DATA(fldGetMapTileKindValue);
INCLUDE_DATA(fldGetMapTileKindBuf);
INCLUDE_DATA(fldPlaceNameGlyphs);
INCLUDE_DATA(menuAreaInfoText_CurrentArea);
INCLUDE_DATA(menuAreaInfoTexts);
INCLUDE_DATA(menuAreaInfoText_WarpFloor);
INCLUDE_DATA(menuAreaInfoText_PoisonDamage);
INCLUDE_DATA(menuAreaInfoText_DarkZone);
INCLUDE_DATA(menuAreaInfoText_Item);
INCLUDE_DATA(menuAreaInfoText_Elevator);
INCLUDE_DATA(menuAreaInfoText_Message);
INCLUDE_DATA(menuAreaInfoText_MovingFloor);
INCLUDE_DATA(menuAreaInfoText_SpDamage);
INCLUDE_DATA(menuAreaInfoText_VelvetRoom);
INCLUDE_DATA(menuAreaInfoText_StairsDown);
INCLUDE_DATA(menuAreaInfoText_Door);
INCLUDE_DATA(menuAreaInfoText_Event);
INCLUDE_DATA(menuAreaInfoText_Pitfall);
INCLUDE_DATA(menuAreaInfoText_HpDamage);
INCLUDE_DATA(menuAreaInfoText_Recovery);
INCLUDE_DATA(menuAreaInfoText_StairsUp);
INCLUDE_DATA(menuAreaInfoText_Exit);
INCLUDE_DATA(menuAreaMarkPos);
INCLUDE_DATA(menuDrawAreaMapIconBuf);
INCLUDE_DATA(sysFileTable);
INCLUDE_DATA(cmbCharaTable);
INCLUDE_DATA(sysGameBnpFiles0);
INCLUDE_DATA(sysGameBnpFiles1);
INCLUDE_DATA(sysGameBnpFiles2);
INCLUDE_DATA(sysGameBnpFiles3);
INCLUDE_DATA(sysGameFuncTable);
INCLUDE_DATA(D_08CA047C);
INCLUDE_DATA(qstExtraPictureFile);
INCLUDE_DATA(menuAreaInfoLayout);
INCLUDE_DATA(menuDrawAreaInfoValueB);
INCLUDE_DATA(lit_Fm0p785_08c12c54);
INCLUDE_DATA(lit_F98_08c12c58);
INCLUDE_DATA(lit_F120_08c12c5c);
INCLUDE_DATA(lit_F8_08c12c60);
INCLUDE_DATA(lit_F110_08c12c64);
INCLUDE_DATA(lit_F10_08c12c68);
INCLUDE_DATA(lit_F13_08c12c6c);
INCLUDE_DATA(lit_F100_08c12c70);

INCLUDE_ASM(menuDrawAreaInfo);
