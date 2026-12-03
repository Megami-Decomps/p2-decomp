#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "casino/bjBlackjack.h"
#include "debug/dbgModelMenu.h"
#include "dungeon/cmbMap.h"
#include "facility/fclPersona.h"
#include "field/fldAutoMap.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "menu/menuCommon.h"
#include "menu/menuWin.h"
#include "quest/qstDraw.h"
#include "quest/qstEditor.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"

static inline __attribute__((always_inline)) f32 qstPhaseTitleUsage(s32 count, s32 x, s32 y,
                                                                 u32 layer, u32 color)
{
    f32 digitU;
    f32 digitY;

    if (count == 0) {
        digitU = 0.0f;
        digitY = (f32)y;
        goto drawDigit;
    }
    if (count < 10) {
        digitY = (f32)y;
        goto lastDigit;
    }
    digitY = (f32)y;
    do {
        s32 next = count / 10;
        drawCmdCreateSprite(45, layer, color, (f32)((count % 10) * 8), 0.0f,
                            8.0f, 12.0f, (f32)x, digitY);
        count = next;
        x -= 8;
    } while (count >= 10);
    if (count == 0) {
        return digitY;
    }
lastDigit:
    digitU = (f32)(count * 8);
drawDigit:
    drawCmdCreateSprite(45, layer, color, digitU, 0.0f, 8.0f, 12.0f, (f32)x, digitY);
    return digitY;
}

static inline u32 qstTriggerAlpha(s32 alpha, s32 brightness)
{
    return ((u32)(alpha * brightness) / 100) << 24;
}

static inline void qstTriggerTiles(const qstTriggerPanelTile_t *tile, const qstTriggerPanelTile_t *end,
                                   u32 layer, u32 color, s32 x, s32 y)
{
    do {
        drawCmdCreateSprite(tile->texture, layer, color, tile->u, tile->v, tile->width, tile->height,
                            x + tile->x, y + tile->y);
        tile++;
    } while (tile != end);
}

static inline char *qstTriggerRoomName(s32 mapSet, s32 room)
{
    char *name;

    if (!mapSet || (u32)(mapSet - 39) >= 6) {
        return qstMesDashes;
    }
    if (room >= 0x2700) {
        name = qstRoomNameTable[mapSet * 13 + (room & 0xFF) - 38 * 13];
    } else {
        name = datGetName(26, mapGetRoomInfo(room & 0x1FF)[12]);
    }
    if (name == NULL) {
        name = qstMesDashes;
    }
    return name;
}

static inline void qstTriggerDigits(s32 value, s32 x, f32 y, u32 layer, u32 color)
{
    if (value != 0) {
        while (value >= 10) {
            s32 next = value / 10;
            drawCmdCreateSprite(45, layer, color, (value % 10) * 8, 0.0f, 8.0f, 12.0f, x, y);
            value = next;
            x -= 8;
        }
        if (value != 0) {
            drawCmdCreateSprite(45, layer, color, value * 8, 0.0f, 8.0f, 12.0f, x, y);
        }
    } else {
        drawCmdCreateSprite(45, layer, color, 0.0f, 0.0f, 8.0f, 12.0f, x, y);
    }
}

static inline s32 qstTriggerStartScene(const qstPhaseBackup_t *phase, u16 kind)
{
    const u8 *data = phase->scene;
    s32 count = phase->buf_count;
    s32 i;

    for (i = 0; i < count; i++) {
        const qstSceneHeader_t *header = (const qstSceneHeader_t *)data;
        if (header->kind == kind) {
            return i;
        }
        data += header->size + 2;
    }
    return -1;
}

INCLUDE_ASM(qstOverviewDrawMap);
INCLUDE_ASM(qstDrawSceneNameSprite);
INCLUDE_ASM(qstSceneDrawDraw);
INCLUDE_ASM(qstDrawSceneName);
INCLUDE_ASM(qstDrawNpcList);
INCLUDE_ASM(qstDrawPosPanel);

void qstResetSceneBlink(void)
{
    qstSceneBlinkTimer = 0;
    qstSceneBlinkOn = 0;
}

INCLUDE_ASM(qstResetSceneHover);

s32 qstGetItemSceneAllowed(void)
{
    return qstItemSceneAllowed;
}

INCLUDE_ASM(qstDrawEventListFrame);
INCLUDE_ASM(qstDrawDecimal);
INCLUDE_ASM(qstDrawSceneHelp);
INCLUDE_ASM(qstDrawIcon);
INCLUDE_ASM(qstDrawSceneIcon);
INCLUDE_ASM(qstCountSlots);
INCLUDE_ASM(qstCountSlotValues);
INCLUDE_ASM(qstSetSlotValue);
INCLUDE_ASM(qstGetSlotValue);
INCLUDE_ASM(qstSumSlotValues);
INCLUDE_ASM(qstGetEntry);

void *qstGetCurEntry(void)
{
    return qstCurEntry;
}

INCLUDE_ASM(qstDeletePhase);
INCLUDE_ASM(qstCheckPanelIdle);
INCLUDE_ASM(qstGetMapRoomName);
INCLUDE_ASM(qstGetDirName);
INCLUDE_ASM(qstGetSpeakerBuf);
INCLUDE_ASM(qstGetTextBuf);
INCLUDE_ASM(qstCheckHasEndScene);
INCLUDE_ASM(qstBuildSaveData);
INCLUDE_ASM(qstCalcPrice);
INCLUDE_ASM(qstCalcLevel);
INCLUDE_ASM(qstCountItemScenes);
INCLUDE_ASM(qstFlashHelpBar);

s32 qstFlashValue(s32 *value)
{
    s32 result;

    result = menuRunFlashSync((menuRunFlashSyncWork_t *)value);
    *value = 0;
    return result;
}

INCLUDE_ASM(qstFreeStartImage);
INCLUDE_ASM(qstFormatNumber);
INCLUDE_ASM(qstLoadPhaseImages);
INCLUDE_ASM(qstLoadRoomImages);
INCLUDE_ASM(qstInitNpcList);
INCLUDE_ASM(qstSelectEntry);
INCLUDE_ASM(qstClearSlots);
INCLUDE_ASM(qstClearEntries);
INCLUDE_ASM(qstFreeRoomImages);
INCLUDE_ASM(qstUpdateItemSceneAllowed);
INCLUDE_ASM(qstDrawSceneSummary);
INCLUDE_ASM(qstDrawSceneDetail);

#ifdef NON_MATCHING
/* Float pools in non-data unit; digit loop layout and register allocation (1088 words differ) */
void qstDrawTriggerPanel(u32 layer, u32 index, s32 x, s32 y, s32 alpha, s32 edit, s32 small)
{
    qstTriggerPanelLayout2_t panels = qstTriggerPanelLayout2;
    qstTriggerPanelLayout_t labels = qstTriggerPanelLayout;
    qstSceneIconTable_t icons;
    qstPhaseBackup_t *phase;
    s16 left = x;
    s16 top = y;
    s32 mapSet;
    s32 room;
    s32 mode;
    s32 gridX;
    s32 gridZ;
    u32 textLayer;
    u32 color;
    u32 textAlpha;
    f32 digitY;

    if (index >= 64) {
        return;
    }
    if (edit) {
        phase = &work1411E8Ptr->editRec;
    } else {
        phase = &work1411E8Ptr->rec[index];
    }
    mapSet = phase->buf[0].headerBytes[1];
    room = phase->buf[0].roomId;
    if (small) {
        u32 border = qstTriggerAlpha(alpha, 204) | 0x1E1AB9;
        u32 fill;
        u32 panelColor;
        menuDrawFrame(layer - 1, left, top, 223, 78, border);
        fill = qstTriggerAlpha(alpha, 127) | 0x1E1AB9;
        menuDrawRect(layer, left, top, 223, 78, fill, fill, fill, fill);
        panelColor = qstTriggerAlpha(alpha, 229) | 0xFFFFFF;
        qstTriggerTiles(panels.tiles, panels.tiles + 4, layer - 1, panelColor, x, y);
        textAlpha = qstTriggerAlpha(alpha, 255);
        qstTriggerTiles(labels.tiles, labels.tiles + 4, layer - 2, textAlpha | 0x080A75, x, y);
    } else {
        u32 border = qstTriggerAlpha(alpha, 204) | 0x1E1AB9;
        u32 fill;
        u32 imageAlpha;
        menuDrawFrame(layer - 1, left, top, 355, 114, border);
        fill = qstTriggerAlpha(alpha, 127) | 0x1E1AB9;
        menuDrawRect(layer, left, top, 355, 114, fill, fill, fill, fill);
        menuDrawFrame(layer - 1, left + 223, top + 2, 130, 74, border);
        imageAlpha = qstTriggerAlpha(alpha, 229);
        menuDrawRect(layer - 1, left + 224, top + 3, 129, 73, imageAlpha, imageAlpha, imageAlpha, imageAlpha);
        if (qstTriggerImageLoaded[0]) {
            menuLoadMesPicNopDraw(layer - 1, qstTriggerImageSlot, x + 224, y + 3,
                                  qstTriggerAlpha(alpha, 255) | 0xFFFFFF, 1);
        }
        qstTriggerTiles(panels.tiles, panels.tiles + 5, layer - 1, imageAlpha | 0xFFFFFF, x, y);
        textAlpha = qstTriggerAlpha(alpha, 255);
        qstTriggerTiles(labels.tiles, labels.tiles + 4, layer - 2, textAlpha | 0x080A75, x, y);
    }

    textLayer = layer - 6;
    color = textAlpha | 0xFFFFFF;
    mode = phase->buf[2].dir;
    if (!mode) {
        fontDrawStrCenter(qstMesDashes, left + 142, top + 22, 14, 14, textLayer, color, -1, 255);
        fontDrawStr(qstMesDashes, left + 67, top + 41, 14, 14, textLayer, color, -1, 255);
        fontDrawStr(qstMesDashes, left + 70, top + 60, 14, 14, textLayer, color, -1, 255);
        if (!small) {
            fontDrawStr(qstMesUnregisteredLine, left + 9, top + 79, 14, 14, textLayer, color, -1, 255);
        }
        return;
    }
    if (mode == 1) {
        char *name = qstTriggerRoomName(mapSet, room);
        fontDrawStrCenter(name, left + 142, top + 22, 14, 14, textLayer, color, -1, 255);
        if (phase->buf[0].roomId & 0x8000) {
            gridX = phase->buf[0].x;
            gridZ = phase->buf[0].z;
        } else {
            gridX = phase->buf[0].x / 100;
            gridZ = phase->buf[0].z / -100;
        }
    } else if ((u32)(mode - 2) < 3) {
        char *name = qstTriggerRoomName(mapSet, phase->buf[2].roomId);
        fontDrawStrCenter(name, left + 142, top + 22, 14, 14, textLayer, color, -1, 255);
        if (phase->buf[2].roomId & 0x8000) {
            gridX = (phase->buf[3].triggerX + 128) / 256;
            gridZ = -((phase->buf[3].x - 128) / 256);
        } else {
            gridX = phase->buf[3].triggerX / 100;
            gridZ = phase->buf[3].x / -100;
        }
    } else {
        char *name = qstTriggerRoomName(mapSet, phase->buf[2].roomId);
        fontDrawStrCenter(name, left + 142, top + 22, 14, 14, textLayer, color, -1, 255);
        gridX = 0;
        gridZ = 0;
    }

    digitY = y + 43;
    qstTriggerDigits(gridX, x + 81, digitY, textLayer, color);
    drawCmdCreateSprite(45, textLayer, color, 80.0f, 0.0f, 8.0f, 12.0f, x + 87, digitY);
    if (gridZ >= 100) {
        qstTriggerDigits(gridZ, x + 109, digitY, textLayer, color);
    } else if (gridZ >= 10) {
        qstTriggerDigits(gridZ, x + 101, digitY, textLayer, color);
    } else {
        qstTriggerDigits(gridZ, x + 93, digitY, textLayer, color);
    }

    if (phase->buf_count > 0) {
        qstPhaseBackup_t *current = &work1411E8Ptr->rec[work1411E8Ptr->cur_rec];
        s32 start = current->buf_count ? qstTriggerStartScene(current, 0x1001) : 0;
        qstScene_t *scene;
        const qstSceneIconEntry_t *entry;
        if (start == -1) {
            u16 kind;
            scene = qstGetScene(0);
            kind = scene->header.kind;
            if (!small) {
                qstDrawSceneDetail(kind, 0, scene, textLayer, x + 9, y + 79, color);
            }
            qstDrawSceneName(kind, textLayer, x + 65, y + 60, color);
            icons = qstSceneIconTable;
            for (entry = icons.entries; entry->kind != -1; entry++) {
                if (entry->kind == kind) {
                    qstDrawIcon(kind == 0x1001 ? 1 : entry->icon, textLayer, x + 201, y + 60, color);
                    return;
                }
            }
        } else {
            scene = qstGetScene(start);
            if (!small) {
                qstDrawSceneDetail(0x1001, 0, scene, textLayer, x + 9, y + 79, color);
            }
            qstDrawSceneName(0x1001, textLayer, x + 65, y + 60, color);
            icons = qstSceneIconTable;
            for (entry = icons.entries; entry->kind != -1; entry++) {
                if (entry->kind == 0x1001) {
                    qstDrawIcon(scene->data.args[0] == 0 ? 1 : 0, textLayer, x + 201, y + 60, color);
                    return;
                }
            }
        }
        qstDrawIcon(0, textLayer, x + 201, y + 60, color);
        return;
    }

    fontDrawStr(qstMesDashes, left + 70, top + 60, 14, 14, textLayer, color, -1, 255);
    if (!small) {
        fontDrawStr(qstMesUnregisteredLine, left + 9, top + 79, 14, 14, textLayer, color, -1, 255);
    }
}
#else
INCLUDE_ASM(qstDrawTriggerPanel);
#endif

INCLUDE_ASM(qstDrawNpcCount);

#ifdef NON_MATCHING
/* Float and local array literal pools, register allocation and digit-loop layout (928 words differ) */
void qstDrawStartPanel(u32 layer, u32 index, s32 x, s32 y, s32 alpha, s32 edit, s32 small)
{
    qstStartPanelLayout_t panels = qstStartPanelLayout2;
    qstStartPanelLayout_t labels = qstStartPanelLayout;
    qstPhaseBackup_t *phase;
    s32 mapSet, room;
    s16 left, top;
    u32 borderLayer, textLayer, textAlpha, color;
    s32 shift;
    s32 gridX, gridZ, npcCount;
    s32 coordX, textX, zDigitX;
    f32 digitY;
    qstNpc_t *npc;
    s32 remaining;
    char *name;

    if (index >= 64) {
        return;
    }
    if (edit) {
        phase = &work1411E8Ptr->editRec;
        mapSet = phase->buf[0].headerBytes[1];
        room = phase->buf[0].roomId;
    } else {
        phase = &work1411E8Ptr->rec[index];
        mapSet = phase->buf[0].headerBytes[1];
        room = phase->buf[0].roomId;
    }
    if (small) {
        u32 border = qstTriggerAlpha(alpha, 204) | 0x1E1AB9;
        u32 fill;
        u32 panelColor;
        borderLayer = layer - 1;
        left = x;
        top = y;
        menuDrawFrame(borderLayer, left, top, 223, 78, border);
        fill = qstTriggerAlpha(alpha, 127) | 0x1E1AB9;
        menuDrawRect(layer, left, top, 223, 78, fill, fill, fill, fill);
        panelColor = qstTriggerAlpha(alpha, 229) | 0xFFFFFF;
        qstTriggerTiles(panels.tiles, panels.tiles + 6, borderLayer, panelColor, x - 132, y);
        textAlpha = qstTriggerAlpha(alpha, 255);
        qstTriggerTiles(labels.tiles, labels.tiles + 6, layer - 2, textAlpha | 0x080A75, x - 132, y);
        shift = -132;
    } else {
        u32 border = qstTriggerAlpha(alpha, 204) | 0x1E1AB9;
        u32 fill;
        u32 imageAlpha;
        borderLayer = layer - 1;
        left = x;
        top = y;
        menuDrawFrame(borderLayer, left, top, 355, 78, border);
        fill = qstTriggerAlpha(alpha, 127) | 0x1E1AB9;
        menuDrawRect(layer, left, top, 355, 78, fill, fill, fill, fill);
        menuDrawFrame(borderLayer, left + 2, top + 2, 130, 74, border);
        imageAlpha = qstTriggerAlpha(alpha, 229);
        menuDrawRect(borderLayer, left + 3, top + 3, 129, 73, imageAlpha, imageAlpha, imageAlpha, imageAlpha);
        if (qstStartImageLoaded != 0) {
            menuLoadMesPicNopDraw(borderLayer, qstStartImageSlot, x + 3, y + 3,
                                  qstTriggerAlpha(alpha, 255) | 0xFFFFFF, 1);
        }
        qstTriggerTiles(panels.tiles, panels.tiles + 6, borderLayer, imageAlpha | 0xFFFFFF, x, y);
        textAlpha = qstTriggerAlpha(alpha, 255);
        qstTriggerTiles(labels.tiles, labels.tiles + 6, layer - 2, textAlpha | 0x080A75, x, y);
        shift = 0;
    }

    name = NULL;
    if (mapSet != 0 && (u32)(mapSet - 39) < 6) {
        if (room >= 0x2700) {
            name = qstRoomNameTable[mapSet * 13 + (room & 0xFF) - 38 * 13];
        } else {
            name = datGetName(26, mapGetRoomInfo(room & 0x1FF)[12]);
        }
    }
    textX = shift + (s16)x;
    color = textAlpha | 0xFFFFFF;
    textLayer = layer - 6;
    fontDrawStrCenter(name != NULL ? name : qstMesDashes, textX + 273, top + 21, 14, 14, textLayer, color, -1, 255);

    if (phase->buf[0].roomId & 0x8000) {
        gridX = phase->buf[0].x;
        gridZ = phase->buf[0].z;
    } else {
        gridX = phase->buf[0].x / 100;
        gridZ = phase->buf[0].z / -100;
    }
    coordX = shift + x;
    digitY = (f32)(y + 43);
    qstTriggerDigits(gridX, coordX + 213, digitY, textLayer, color);
    drawCmdCreateSprite(45, textLayer, color, 80.0f, 0.0f, 8.0f, 12.0f, (f32)(coordX + 219), digitY);
    if (gridZ >= 100) {
        zDigitX = coordX + 241;
    } else if (gridZ >= 10) {
        zDigitX = coordX + 233;
    } else {
        zDigitX = coordX + 225;
    }
    if (gridZ == 0) {
        drawCmdCreateSprite(45, textLayer, color, 0.0f, 0.0f, 8.0f, 12.0f, (f32)zDigitX, digitY);
    } else {
        while (gridZ >= 10) {
            s32 next = gridZ / 10;
            drawCmdCreateSprite(45, textLayer, color, (f32)((gridZ % 10) * 8), 0.0f, 8.0f, 12.0f, (f32)zDigitX, digitY);
            gridZ = next;
            zDigitX -= 8;
        }
        if (gridZ != 0) {
            drawCmdCreateSprite(45, textLayer, color, (f32)(gridZ * 8), 0.0f, 8.0f, 12.0f, (f32)zDigitX, digitY);
        }
    }

    npc = phase->npc;
    remaining = 32;
    npcCount = 0;
    do {
        npcCount += npc->used != 0;
        npc++;
    } while (--remaining != 0);
    {
        s32 digitX = coordX + 316;
        if (npcCount == 0) {
            goto drawFinalCountDigit;
        }
        if (npcCount >= 10) {
            do {
                s32 next = npcCount / 10;
                drawCmdCreateSprite(45, textLayer, color, (f32)((npcCount % 10) * 8), 0.0f, 8.0f, 12.0f, (f32)digitX, digitY);
                npcCount = next;
                digitX -= 8;
                if (npcCount < 10) {
                    break;
                }
                next = npcCount / 10;
                drawCmdCreateSprite(45, textLayer, color, (f32)((npcCount % 10) * 8), 0.0f, 8.0f, 12.0f, (f32)digitX, digitY);
                npcCount = next;
                digitX -= 8;
            } while (npcCount >= 10);
        }
        if (npcCount != 0) {
drawFinalCountDigit:
            drawCmdCreateSprite(45, textLayer, color, (f32)(npcCount * 8), 0.0f, 8.0f, 12.0f, (f32)digitX, digitY);
        }
    }
    drawCmdCreateSprite(45, textLayer, color, 128.0f, 0.0f, 8.0f, 12.0f, (f32)(coordX + 322), digitY);
    drawCmdCreateSprite(45, textLayer, color, 16.0f, 0.0f, 8.0f, 12.0f, (f32)(coordX + 336), digitY);
    drawCmdCreateSprite(45, textLayer, color, 24.0f, 0.0f, 8.0f, 12.0f, (f32)(coordX + 328), digitY);

    if (phase->buf[1].roomId) {
        s32 rank;
        s32 first[7];
        s32 last[7] = { 11, 21, 30, 40, 49, 60, 80 };
        menuDrawDigit(phase->buf[1].roomId, textLayer, textX + 218, top + 62, color);
        first[0] = qstPanelFuncTable[0];
        first[1] = qstPanelFuncTable[1];
        first[2] = qstPanelFuncTable[2];
        first[3] = qstPanelFuncTable[3];
        first[4] = qstPanelFuncTable[4];
        first[5] = qstPanelFuncTable[5];
        first[6] = qstPanelFuncTable[6];
        rank = phase->buf[1].x;
        if (rank > 0) {
            s32 lastRank = last[rank - 1];
            s32 rangeY = y + 62;
            menuDrawDigitsColor(first[rank - 1], textLayer, coordX + 311, rangeY, color);
            drawCmdCreateSprite(45, textLayer, color, 112.0f, 0.0f, 8.0f, 12.0f, (f32)(coordX + 323), (f32)rangeY);
            if (phase->buf[1].x != 7) {
                menuDrawDigitsColor(lastRank, textLayer, coordX + 339, rangeY, color);
            }
        } else {
            f32 rangeY = (f32)(y + 62);
            drawCmdCreateSprite(45, textLayer, color, 112.0f, 0.0f, 8.0f, 12.0f, (f32)(coordX + 311), rangeY);
            drawCmdCreateSprite(45, textLayer, color, 112.0f, 0.0f, 8.0f, 12.0f, (f32)(coordX + 323), rangeY);
            drawCmdCreateSprite(45, textLayer, color, 112.0f, 0.0f, 8.0f, 12.0f, (f32)(coordX + 335), rangeY);
        }
    } else {
        f32 rangeY;
        fontDrawMesStr(qstMesFloorNone, textX + 208, top + 61, 14, 14, textLayer, color, -1, 2);
        rangeY = (f32)(y + 62);
        drawCmdCreateSprite(45, textLayer, color, 112.0f, 0.0f, 8.0f, 12.0f, (f32)(coordX + 311), rangeY);
        drawCmdCreateSprite(45, textLayer, color, 112.0f, 0.0f, 8.0f, 12.0f, (f32)(coordX + 323), rangeY);
        drawCmdCreateSprite(45, textLayer, color, 112.0f, 0.0f, 8.0f, 12.0f, (f32)(coordX + 335), rangeY);
    }
}
#else
INCLUDE_ASM(qstDrawStartPanel);
#endif

INCLUDE_ASM(qstDrawPhasePanels);

#ifdef NON_MATCHING
/* float literal pool, register allocation and block layout (659 words differ; 676 vs 678 words) */
void qstDrawPhaseTitle(u32 layer, s32 x, s32 y, s32 alpha, s32 edit, s32 small)
{
    typedef struct {
        s32 texture;
        s32 u, v;
        s32 width, height;
        s32 x, y;
        u32 color;
    } PhaseTitleTile;
    u8 titleOpacity = (u32)alpha * 255 / 100;
    u32 titleColor = ((u32)titleOpacity << 24) | 0x1010D8;
    u32 stateColor = ((u32)titleOpacity << 24) | 0x080A75;
    u32 textColor = ((u32)titleOpacity << 24) | 0xFFFFFF;
    qstPhaseBackup_t *phase;
    u32 panelAlpha, iconLayer, textLayer, digitLayer;
    PhaseTitleTile tiles[2];
    s32 number, titleY, state, stateInset;
    s16 sx, sy, panelY;
    char *stateText;
    s32 maxSize, digitX, maxDigitU;
    f32 digitY;

    if ((u32)qstPhaseIndex >= 64) {
        return;
    }
    if (edit == 0) {
        phase = &work1411E8Ptr->rec[qstPhaseIndex];
    } else {
        phase = &work1411E8Ptr->editRec;
    }
    {
        u8 tileOpacity = (u32)alpha * 204 / 100;
        u8 panelOpacity = (u32)alpha * 229 / 100;
        panelAlpha = (u32)panelOpacity << 24;
        titleY = y + 1;
        iconLayer = layer - 1;
        tiles[0].texture = 231;
        tiles[0].u = 221;
        tiles[0].v = 19;
        tiles[0].width = 131;
        tiles[0].height = 18;
        tiles[0].x = 0;
        tiles[0].y = 0;
        tiles[0].color = ((u32)tileOpacity << 24) | 0xFFFFFF;
        tiles[1].texture = 231;
        tiles[1].u = 221;
        tiles[1].v = 0;
        tiles[1].width = 131;
        tiles[1].height = 18;
        tiles[1].x = 0;
        tiles[1].y = 19;
        tiles[1].color = panelAlpha | 0xFFFFFF;
    }
    drawCmdCreateSprite(228, iconLayer, titleColor, 176.0f, 176.0f, 32.0f, 16.0f, (f32)(x + 31), (f32)titleY);

    number = qstPhaseIndex;
    if (edit != 0) {
        number = qstPhaseCount;
        if (number == 1) {
            if (qstPhaseCreateRecCount[0] == 0) {
                goto drawStart;
            }
            goto drawOneDigit;
        }
    } else if (number == 0) {
        goto drawStart;
    }
    if (number < 10) {
        goto drawOneDigit;
    }
    textLayer = layer - 2;
    if (number >= 100) {
        number = 64;
    }
    fontDrawNumber(number, textLayer, x + 81, titleY, textColor);
    sx = x;
    sy = y;
    goto drawState;

drawOneDigit:
    textLayer = layer - 2;
    fontDrawNumber(number, textLayer, x + 74, titleY, textColor);
    sx = x;
    sy = y;
    goto drawState;

drawStart:
    sx = x;
    sy = y;
    textLayer = layer - 2;
    fontDrawMesStr(qstMesStart, sx + 67, sy + 1, 14, 14, textLayer, textColor, -1, 2);

drawState:
    drawCmdCreateSprite(228, iconLayer, stateColor, 0.0f, 0.0f, 40.0f, 16.0f, (f32)(x + 10), (f32)(y + 19));
    state = phase->buf[0].dir;
    if (state >= 0x2B00) {
        stateText = qstMesMapStateAlt2;
        stateInset = -4;
    } else if (state >= 0x2A00) {
        goto altState;
    } else if (state >= 0x2900) {
        goto normalState;
    } else if (state >= 0x2800) {
    altState:
        stateText = qstMesMapStateAlt1;
        stateInset = -4;
    } else if (state >= 0x2700) {
    normalState:
        stateText = qstMesMapStateNormal;
        stateInset = 7;
    } else {
        stateText = qstMesMapStateNone;
        stateInset = 7;
    }
    panelY = sy + 19;
    fontDrawMesStr(stateText, sx + stateInset + 74, sy + 21, 14, 14, textLayer, textColor, -1, 255);

    if (!small) {
        s16 rectY;
        u32 rectColor;
        s32 count;
        s32 i = 0;
        do {
            drawCmdCreateSprite(tiles[i].texture, layer, tiles[i].color, (f32)tiles[i].u, (f32)tiles[i].v,
                                (f32)tiles[i].width, (f32)tiles[i].height, (f32)(x + tiles[i].x), (f32)(y + tiles[i].y));
        } while (++i < 2);
        drawCmdCreateSprite(228, iconLayer, panelAlpha | 0x0A0E2A, 0.0f, 32.0f, 72.0f, 16.0f,
                            (f32)(x + 132), (f32)(y + 21));
        menuDrawFrame(layer, sx + 132, panelY, 219, 17, panelAlpha | 0x292B6C);
        rectY = sy + 20;
        rectColor = panelAlpha | 0x3B4184;
        menuDrawRect(layer, sx + 133, rectY, 70, 16, rectColor, rectColor, rectColor, rectColor);
        menuDrawRect(layer, sx + 203, rectY, 148, 16, panelAlpha, panelAlpha, panelAlpha, panelAlpha);
        digitLayer = layer - 6;
        count = phase->buf_used;
        digitY = qstPhaseTitleUsage(count, x + 293, y + 22, digitLayer, textColor);
        drawCmdCreateSprite(45, digitLayer, textColor, 128.0f, 0.0f, 8.0f, 12.0f, (f32)(x + 299), digitY);
        digitX = x + 339;
        maxSize = 10000;
        count = 4;
        do {
            s32 next = maxSize / 10;
            maxDigitU = next * 8;
            drawCmdCreateSprite(45, digitLayer, textColor, (f32)((maxSize - (next * 2 + maxDigitU)) * 8),
                                0.0f, 8.0f, 12.0f, (f32)digitX, digitY);
            digitX -= 8;
            maxSize = next;
        } while (--count != 0);
    } else {
        s16 rectY;
        u32 rectColor;
        s32 count;
        s32 i = 0;
        do {
            drawCmdCreateSprite(tiles[i].texture, layer, tiles[i].color, (f32)tiles[i].u, (f32)tiles[i].v,
                                (f32)tiles[i].width, (f32)tiles[i].height, (f32)(x + tiles[i].x), (f32)(y + tiles[i].y));
        } while (++i < 2);
        drawCmdCreateSprite(228, iconLayer, panelAlpha | 0x0A0E2A, 0.0f, 32.0f, 72.0f, 16.0f,
                            (f32)(x + 132), (f32)(y + 21));
        menuDrawFrame(layer, sx + 132, panelY, 309, 17, panelAlpha | 0x292B6C);
        rectY = sy + 20;
        rectColor = panelAlpha | 0x3B4184;
        menuDrawRect(layer, sx + 133, rectY, 70, 16, rectColor, rectColor, rectColor, rectColor);
        menuDrawRect(layer, sx + 203, rectY, 238, 16, panelAlpha, panelAlpha, panelAlpha, panelAlpha);
        digitLayer = layer - 6;
        count = phase->buf_used;
        digitY = qstPhaseTitleUsage(count, x + 383, y + 22, digitLayer, textColor);
        drawCmdCreateSprite(45, digitLayer, textColor, 128.0f, 0.0f, 8.0f, 12.0f, (f32)(x + 389), digitY);
        digitX = x + 429;
        maxSize = 10000;
        count = 4;
        do {
            s32 next = maxSize / 10;
            maxDigitU = next * 8;
            drawCmdCreateSprite(45, digitLayer, textColor, (f32)((maxSize - (next * 2 + maxDigitU)) * 8),
                                0.0f, 8.0f, 12.0f, (f32)digitX, digitY);
            digitX -= 8;
            maxSize = next;
        } while (--count != 0);
    }
    if (maxSize != 0) {
        drawCmdCreateSprite(45, digitLayer, textColor, (f32)maxDigitU, 0.0f, 8.0f, 12.0f, (f32)digitX, digitY);
    }
}
#else
INCLUDE_ASM(qstDrawPhaseTitle);
#endif

#ifdef NON_MATCHING
/* float literal pool, scheduling and cross-jumped text/digit paths (693 words differ) */
void qstDrawEventSummary(u32 layer, s32 x, s32 y, s32 alpha)
{
    qstPhaseBackup_t *phase = &work1411E8Ptr->rec[work1411E8Ptr->cur_rec];
    u32 textAlpha = qstTriggerAlpha(alpha, 255);
    u32 color = textAlpha | 0xFFFFFF;
    qstTriggerPanelLayout2_t layout = qstEventSummaryLayout;
    u32 textLayer;
    u32 tint;
    s32 i, kind, mapSet, room;
    s32 gridX, gridZ;
    s32 drawX, total, remaining;
    f32 drawY;
    char *title;
    char *roomName;
    s16 textX = x;
    s16 textY = y;
    f32 glyph;
    s16 roomY;

    drawCmdCreateSprite(layout.tiles[0].texture, layer, qstTriggerAlpha(alpha, 229) | 0xFFFFFF,
                        layout.tiles[0].u, layout.tiles[0].v, layout.tiles[0].width,
                        layout.tiles[0].height, layout.tiles[0].x + x, layout.tiles[0].y + y);
    i = 1;
    tint = textAlpha | 0x080A75;
    do {
        const qstTriggerPanelTile_t *tile = &layout.tiles[i];
        drawCmdCreateSprite(tile->texture, layer, tint, tile->u, tile->v,
                            tile->width, tile->height, x + tile->x, y + tile->y);
        ++i;
        tint = i == 4 ? textAlpha | 0x0A0E2A : textAlpha | 0x080A75;
    } while (i < 5);

    kind = phase->buf[2].dir;
    if (kind <= 0) {
        title = qstMesUnregistered;
        roomName = qstMesUnregistered;
        gridX = 0;
        gridZ = 0;
    } else {
        title = datGetName(26, kind + 28);
        kind = phase->buf[2].dir;
        mapSet = phase->buf[0].headerBytes[1];
        if (kind == 1) {
            room = phase->buf[0].roomId;
            if (mapSet == 0) {
                roomName = NULL;
            } else if ((u32)(mapSet - 39) >= 6) {
                roomName = NULL;
            } else if (room >= 0x2700) {
                roomName = qstRoomNameTable[(mapSet - 38) * 13 + (room & 0xFF)];
            } else {
                roomName = datGetName(26, mapGetRoomInfo(room & 0x1FF)[12]);
                room = phase->buf[0].roomId;
            }
            gridX = phase->buf[0].x;
            gridZ = phase->buf[0].z;
            if (!(room & 0x8000))
                goto worldCoords;
        } else if ((u32)(kind - 2) < 3) {
            room = phase->buf[2].roomId;
            if (mapSet == 0) {
                roomName = NULL;
            } else if ((u32)(mapSet - 39) >= 6) {
                roomName = NULL;
            } else if (room >= 0x2700) {
                roomName = qstRoomNameTable[(mapSet - 38) * 13 + (room & 0xFF)];
            } else {
                roomName = datGetName(26, mapGetRoomInfo(room & 0x1FF)[12]);
                room = phase->buf[2].roomId;
            }
            gridX = phase->buf[3].triggerX;
            gridZ = phase->buf[3].x;
            if (!(room & 0x8000))
                goto worldCoords;
            gridX = (gridX + 128) / 256;
            gridZ = -((gridZ - 128) / 256);
        } else {
            room = phase->buf[2].roomId;
            if (mapSet == 0) {
                roomName = NULL;
            } else if ((u32)(mapSet - 39) >= 6) {
                roomName = NULL;
            } else if (room >= 0x2700) {
                roomName = qstRoomNameTable[(mapSet - 38) * 13 + (room & 0xFF)];
            } else {
                roomName = datGetName(26, mapGetRoomInfo(room & 0x1FF)[12]);
            }
            gridX = 0;
            gridZ = 0;
        }
    }

    textLayer = layer - 6;
    fontDrawStrCenter(title, textX + 227, textY + 2, 14, 14, textLayer, color, -1, 24);
    if (roomName == NULL)
        goto unknownRoom;
    roomY = textY + 20;
    goto drawRoom;

worldCoords:
    gridZ /= -100;
    gridX /= 100;
    textLayer = layer - 6;
    fontDrawStrCenter(title, textX + 227, textY + 2, 14, 14, textLayer, color, -1, 24);
    roomY = textY + 20;
    if (roomName == NULL) {
unknownRoom:
        roomName = qstMesUnregistered;
        gridX = 0;
        gridZ = 0;
        roomY = textY + 20;
    }
drawRoom:
    fontDrawStrCenter(roomName, textX + 146, roomY, 14, 14, textLayer, color, -1, 255);

    drawY = (f32)(y + 22);
    drawX = x + 294;
    if (gridX == 0) {
        glyph = 0.0f;
        goto drawLastX;
    }
    while (gridX >= 10) {
        s32 next = gridX / 10;
        drawCmdCreateSprite(45, textLayer, color, (f32)((gridX % 10) * 8), 0.0f, 8.0f, 12.0f, (f32)drawX, drawY);
        gridX = next;
        drawX -= 8;
    }
    if (gridX != 0) {
        glyph = (f32)(gridX * 8);
drawLastX:
        drawCmdCreateSprite(45, textLayer, color, glyph, 0.0f, 8.0f, 12.0f, (f32)drawX, drawY);
    }
    drawCmdCreateSprite(45, textLayer, color, 80.0f, 0.0f, 8.0f, 12.0f, (f32)(x + 300), drawY);
    drawX = x + 322;
    if (gridZ < 100) {
        drawX = x + 314;
        if (gridZ < 10) {
            drawX = x + 306;
            if (gridZ == 0) {
                drawCmdCreateSprite(45, textLayer, color, 0.0f, 0.0f, 8.0f, 12.0f, (f32)drawX, drawY);
                goto drawUsed;
            }
        }
    }
    while (gridZ >= 10) {
        s32 next = gridZ / 10;
        drawCmdCreateSprite(45, textLayer, color, (f32)((gridZ % 10) * 8), 0.0f, 8.0f, 12.0f, (f32)drawX, drawY);
        gridZ = next;
        drawX -= 8;
    }
    if (gridZ != 0)
        drawCmdCreateSprite(45, textLayer, color, (f32)(gridZ * 8), 0.0f, 8.0f, 12.0f, (f32)drawX, drawY);

drawUsed:
    drawY = (f32)(y + 41);
    total = phase->buf_used;
    drawX = x + 259;
    if (total == 0) {
        glyph = 0.0f;
        goto drawLastUsed;
    }
    while (total >= 10) {
        s32 next = total / 10;
        drawCmdCreateSprite(45, textLayer, color, (f32)((total % 10) * 8), 0.0f, 8.0f, 12.0f, (f32)drawX, drawY);
        total = next;
        drawX -= 8;
    }
    if (total != 0) {
        glyph = (f32)(total * 8);
drawLastUsed:
        drawCmdCreateSprite(45, textLayer, color, glyph, 0.0f, 8.0f, 12.0f, (f32)drawX, drawY);
    }
    drawCmdCreateSprite(45, layer, color, 128.0f, 0.0f, 8.0f, 12.0f, (f32)(x + 265), drawY);

    drawX = x + 305;
    remaining = 4;
    total = 10000;
    do {
        s32 next = total / 10;
        drawCmdCreateSprite(45, textLayer, color, (f32)((total % 10) * 8), 0.0f, 8.0f, 12.0f, (f32)drawX, drawY);
        total = next;
        drawX -= 8;
    } while (--remaining != 0);
    if (total != 0)
        drawCmdCreateSprite(45, textLayer, color, (f32)(total * 8), 0.0f, 8.0f, 12.0f, (f32)drawX, drawY);
}
#else
INCLUDE_ASM(qstDrawEventSummary);
#endif

#ifdef NON_MATCHING
/* Float literal pool, register allocation and duplicated draw paths (983 words differ) */
void qstDrawSceneList(u32 layer, s32 x, s32 y, s32 alpha)
{
    u8 *scene;
    s32 slot;
    s16 panelX;
    u16 frameX;
    s32 numberOffset;
    u32 spriteLayer;
    u32 bgAlpha, fgAlpha, bgColor, fgColor, digitColor;
    u32 frameColor, stripColor, summaryColor;
    s32 i;

    if (work1411E8Ptr->rec[work1411E8Ptr->cur_rec].buf_count <= 0) {
        qstDrawSceneListFlagD[0] = 0;
        return;
    }

    bgAlpha = qstTriggerAlpha(alpha, 229);
    fgAlpha = qstTriggerAlpha(alpha, 255);
    bgColor = bgAlpha | 0xFFFFFF;
    digitColor = fgAlpha | 0x080A75;
    frameColor = bgAlpha | 0x1E1AB9;
    stripColor = bgAlpha | 0x3C38D7;
    summaryColor = fgAlpha | 0x06074F;
    fgColor = fgAlpha | 0xFFFFFF;
    drawCmdCreateSprite(0xEB, layer, bgColor, 0.0f, 0.0f, 332.0f, 130.0f, (f32)x, (f32)y);
    spriteLayer = layer - 1;
    drawCmdCreateSprite(0xE4, spriteLayer, digitColor, 56.0f, 176.0f, 88.0f, 16.0f, (f32)(x + 122), (f32)(y + 1));

    scene = work1411E8Ptr->rec[work1411E8Ptr->cur_rec].scene;
    if (qstSceneTop >= 2) {
        s32 skip = qstSceneTop - 1;
        if (skip != 0) {
            i = 0;
            do {
                const qstSceneHeader_t *header = (const qstSceneHeader_t *)scene;
                scene += header->size + 2;
            } while (++i != skip);
        }
    }

    frameX = x - 34;
    panelX = x - 33;
    numberOffset = -37;
    for (slot = -1; slot != 10; slot++, numberOffset += 37, panelX += 37, frameX += 37) {
        s32 index = qstSceneTop + slot;
        u8 *current = scene;
        const qstSceneHeader_t *header;
        qstDrawSceneSummaryWork_t *summary;
        u32 iconLayer;
        u32 iconColor;
        s16 kind;
        s32 size;
        s32 flag;
        s32 icon, entry;
        s32 number, digitX, indent;
        s16 frameY;
        qstSceneIconTable_t icons;
        f32 digitY, digitWidth, digitHeight;

        if (index < 0) {
            continue;
        }
        if (index >= work1411E8Ptr->rec[work1411E8Ptr->cur_rec].buf_count) {
            break;
        }
        header = (const qstSceneHeader_t *)current;
        kind = header->kind;
        size = header->size;
        scene = current + size + 2;
        flag = 0;
        if (kind == 0x1001) {
            flag = ((const qstSceneFlagHeader_t *)current)->flag;
        }
        if (slot == -1) {
            continue;
        }
        if (slot == 9) {
            break;
        }

        frameY = (s16)y + 24;
        menuDrawRect(layer, (s16)frameX, frameY, 29, 16, stripColor, stripColor, stripColor, stripColor);
        menuDrawFrame(spriteLayer, (s16)frameX, frameY, 29, 16, frameColor);
        summary = (qstDrawSceneSummaryWork_t *)current;
        if (qstSceneCursor == slot && qstSceneCopySrc < 0 && qstSceneAddPos < 0) {
            const qstPhaseBackup_t *phase;
            switch (qstButtonCursor) {
            case 2:
                if (work1411E8Ptr->rec[work1411E8Ptr->cur_rec].buf_count >= 64) {
                    goto listFull;
                }
                goto sceneAvailable;
            case 4:
                phase = &work1411E8Ptr->rec[work1411E8Ptr->cur_rec];
                if (phase->buf_count >= 64) {
                    goto listFull;
                }
                if (kind == 0x1008 && qstItemSceneAllowed == 0) {
                    iconColor = fgAlpha | 0x4B4B4B;
                    menuDrawPanelBg(spriteLayer, panelX, y + 43, 28, 26, qstCursorPulse, 1);
                    qstDrawSceneListFlagE[0] = 1;
                    qstDrawSceneListFlagF = 0;
                    qstDrawSceneListFlagD[0] = 0;
                    qstDrawSceneListUnread[0] = (u16)kind;
                } else if (10000 - phase->buf_used < size) {
                    iconColor = fgAlpha | 0x4B4B4B;
                    menuDrawPanelBg(spriteLayer, panelX, y + 43, 28, 26, qstCursorPulse, 1);
                    qstDrawSceneListFlagF = 0;
                    goto setSceneFlags;
                } else {
                    menuDrawPanelBg(spriteLayer, panelX, y + 43, 28, 26, qstCursorPulse, 2);
                    iconColor = 0xFF27E072;
                    qstDrawSceneListFlagF = 1;
                    qstDrawSceneListFlagE[0] = 0;
                    qstDrawSceneListFlagD[0] = 0;
                    qstDrawSceneListUnread[0] = (u16)kind;
                }
                break;
            default:
sceneAvailable:
                menuDrawPanelBg(spriteLayer, panelX, y + 43, 28, 26, qstCursorPulse, 2);
                qstDrawSceneListFlagF = 1;
                iconColor = 0xFF27E072;
setSceneFlags:
                qstDrawSceneListFlagE[0] = 0;
                qstDrawSceneListFlagD[0] = 0;
                qstDrawSceneListUnread[0] = (u16)kind;
                break;
listFull:
                iconColor = fgAlpha | 0x4B4B4B;
                menuDrawPanelBg(spriteLayer, panelX, y + 43, 28, 26, qstCursorPulse, 1);
                qstDrawSceneListFlagD[0] = 1;
                qstDrawSceneListFlagF = 0;
                qstDrawSceneListFlagE[0] = 0;
                qstDrawSceneListUnread[0] = (u16)kind;
                break;
            }
            iconLayer = layer - 6;
            qstDrawSceneSummary((u16)kind, flag, summary, iconLayer, x + 5, y + 78, summaryColor);
        } else {
            index = qstSceneTop + slot;
            if (index == qstSceneCopySrc || index == qstSceneAddPos) {
                qstHoverScene = summary;
                qstHoverSceneType = (u16)kind;
                iconLayer = layer - 6;
                qstHoverSceneFlag = flag;
                menuDrawPanelBg(spriteLayer, panelX, y + 43, 28, 26, 0, 2);
                iconColor = 0xFF27E072;
            } else {
                frameY = (s16)y + 42;
                menuDrawRect(layer, (s16)frameX, frameY, 29, 27, bgAlpha, bgAlpha, bgAlpha, bgAlpha);
                menuDrawFrame(spriteLayer, (s16)frameX, frameY, 29, 27, frameColor);
                iconColor = fgColor;
                iconLayer = layer - 6;
            }
        }

        index = qstSceneTop + slot;
        indent = 8;
        if (index >= 9) {
            indent = index >= 99 ? 0 : 4;
        }
        number = index + 1;
        digitX = x - indent + numberOffset + 22;
        if (number >= 999) {
            s32 count = 2;
            digitY = (f32)(y + 27);
            digitWidth = 8.0f;
            digitHeight = 12.0f;
            number = 999;
            do {
                s32 next = number / 10;
                drawCmdCreateSprite(0x2D, spriteLayer, digitColor, (f32)((number % 10) * 8), 0.0f, digitWidth, digitHeight, (f32)digitX, digitY);
                digitX -= 8;
                number = next;
            } while (--count != 0);
            if (number != 0) {
                drawCmdCreateSprite(0x2D, spriteLayer, digitColor, (f32)(number * 8), 0.0f, digitWidth, digitHeight, (f32)digitX, digitY);
            }
        } else {
            digitY = (f32)(y + 27);
            if (number == 0) {
                goto drawLastDigit;
            }
            if (number < 10) {
                goto drawLastDigit;
            }
            do {
                s32 next = number / 10;
                drawCmdCreateSprite(0x2D, spriteLayer, digitColor, (f32)((number % 10) * 8), 0.0f, 8.0f, 12.0f, (f32)digitX, digitY);
                digitX -= 8;
                number = next;
            } while (number >= 10);
            if (number != 0) {
drawLastDigit:
                drawCmdCreateSprite(0x2D, spriteLayer, digitColor, (f32)(number * 8), 0.0f, 8.0f, 12.0f, (f32)digitX, digitY);
            }
        }

        icons = qstSceneIconTable;
        for (entry = 0; icons.entries[entry].kind != -1; entry++) {
            if (icons.entries[entry].kind == (u16)kind) {
                icon = icons.entries[entry].icon;
                if (kind == 0x1001) {
                    icon = flag == 0;
                }
                goto drawListIcon;
            }
        }
        icon = 0;
drawListIcon:
        qstDrawIcon(icon, iconLayer, panelX + 6, y + 48, iconColor);
        if (qstSceneCopySrc == -1 && qstSceneAddPos == qstSceneCopySrc && slot < 8 &&
            qstSceneTop + slot < work1411E8Ptr->rec[work1411E8Ptr->cur_rec].buf_count - 1) {
            drawCmdCreateSprite(0xE0, spriteLayer, -1, 0.0f, 0.0f, 4.0f, 8.0f, (f32)(panelX + 31), (f32)(y + 52));
        }
    }

    if (qstSceneCopySrc != -1) {
        if (work1411E8Ptr->rec[work1411E8Ptr->cur_rec].buf_count >= 2) {
            menuDrawSpriteGlow(0xDB, spriteLayer, 0, 32, 16, 24, x - 16, y + 37);
            menuDrawSpriteGlow(0xDB, spriteLayer, 24, 32, 16, 24, x + 332, y + 37);
        }
        if (qstHoverSceneType < 0) {
            goto drawDestination;
        }
        qstDrawSceneSummary(qstHoverSceneType, qstHoverSceneFlag, qstHoverScene, layer - 6, x + 5, y + 78, summaryColor);
        goto drawDestination;
    }
    if (qstSceneAddPos != qstSceneCopySrc) {
        if (work1411E8Ptr->rec[work1411E8Ptr->cur_rec].buf_count >= 2) {
            menuDrawSpriteGlow(0xDB, spriteLayer, 0, 32, 16, 24, x - 16, y + 37);
            menuDrawSpriteGlow(0xDB, spriteLayer, 24, 32, 16, 24, x + 332, y + 37);
        }
        if (qstHoverSceneType >= 0) {
            qstDrawSceneSummary(qstHoverSceneType, qstHoverSceneFlag, qstHoverScene, layer - 6, x + 5, y + 78, summaryColor);
        }
        goto drawDestination;
    }
    if (work1411E8Ptr->rec[work1411E8Ptr->cur_rec].buf_count >= 2) {
        menuDrawSpriteGlow(0xDB, spriteLayer, 0, 32, 16, 24, x - 16, y + 37);
        menuDrawSpriteGlow(0xDB, spriteLayer, 24, 32, 16, 24, x + 332, y + 37);
    }

drawDestination:
    {
        s32 destX;
        f32 u, v, width, spriteX, spriteY;
        f32 arrowX;
        u32 destLayer;
        if (qstSceneCopySrc != -1) {
            destX = x + qstSceneCopyDst * 37;
        } else if (qstSceneAddPos != qstSceneCopySrc) {
            destX = x + qstSceneAddDst * 37;
        } else {
            goto updateCursor;
        }
        if (qstSceneBlinkOn != 0) {
            u = 0.0f;
            v = 0.0f;
            width = 5.0f;
            spriteX = (f32)(destX + 34);
            spriteY = (f32)(y + 25);
        } else {
            u = 1.0f;
            v = 1.0f;
            width = 3.0f;
            spriteX = (f32)(destX + 35);
            spriteY = (f32)(y + 26);
        }
        destLayer = layer - 7;
        drawCmdCreateSprite(0xDD, destLayer, bgColor, u, v, width, 44.0f, spriteX, spriteY);
        arrowX = (f32)(destX + 28);
        drawCmdCreateSprite(0xDB, destLayer, bgColor, 48.0f, 24.0f, 16.0f, 16.0f, arrowX, (f32)(y + 14));
        drawCmdCreateSprite(0xDB, destLayer, bgColor, 48.0f, 40.0f, 16.0f, 16.0f, arrowX, (f32)(y + 63));
        if (++qstSceneBlinkTimer != 41) {
            goto updateCursor;
        }
        qstSceneBlinkTimer = 0;
        qstSceneBlinkOn ^= 1;
        menuUpdateCursorBlink(&qstCursorPulse);
        return;
    }
updateCursor:
    menuUpdateCursorBlink(&qstCursorPulse);
}
#else
INCLUDE_ASM(qstDrawSceneList);
#endif

INCLUDE_ASM(qstDrawSpriteDecimal);
INCLUDE_ASM(qstDrawSpriteFraction);
INCLUDE_ASM(qstDrawSpriteNumUnit);
INCLUDE_ASM(qstGetWork);
