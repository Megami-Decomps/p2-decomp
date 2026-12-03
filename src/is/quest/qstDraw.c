#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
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
#include "system/sysBoot.h"
#include "system/sysMain.h"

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
INCLUDE_ASM(qstDrawStartPanel);
INCLUDE_ASM(qstDrawPhasePanels);
INCLUDE_ASM(qstDrawPhaseTitle);
INCLUDE_ASM(qstDrawEventSummary);
INCLUDE_ASM(qstDrawSceneList);
INCLUDE_ASM(qstDrawSpriteDecimal);
INCLUDE_ASM(qstDrawSpriteFraction);
INCLUDE_ASM(qstDrawSpriteNumUnit);
INCLUDE_ASM(qstGetWork);
