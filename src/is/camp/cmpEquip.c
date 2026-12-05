#include "common.h"
#include "battle/btlBgTable22.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPreload.h"
#include "camp/cmpEquip.h"
#include "camp/cmpStatus.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "debug/dbgHit.h"
#include "debug/dbgModelMenu.h"
#include "dungeon/cmbMap.h"
#include "facility/fclPersona.h"
#include "facility/fclVelvetRoom.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/menuItem.h"
#include "menu/menuWin.h"
#include "menu/mmpAnalyzeMember.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"
#include "sound/sndControl.h"
#include "system/sysItemCount.h"
#include "system/sysMain.h"

#ifdef NON_MATCHING
static inline __attribute__((always_inline)) void cmpEquipWaitListMoves(void)
{
    if (cmpEquipWork.buf == 1) {
        menuMoveStart(&cmpEquipWork.leftMove, -348, 26, 4, 26, 1, 0, 4);
    } else if (cmpEquipWork.buf <= 0 || cmpEquipWork.buf >= 7) {
        menuMoveStart(&cmpEquipWork.move, 0, 272, 0, 178, 1, 0, 4);
        menuMoveStart(&cmpEquipWork.topMove, 480, 16, 352, 16, 1, 0, 8);
    }
    if (cmpEquipWork.buf == 1) {
        while (menuMoveUpdate(5, &cmpEquipWork.leftMove)) {
            sysWaitFrame(0);
        }
    } else if (cmpEquipWork.buf <= 0 || cmpEquipWork.buf >= 7) {
        while (menuMoveUpdate(5, &cmpEquipWork.topMove)) {
            sysWaitFrame(0);
        }
    }
}

static inline __attribute__((always_inline)) void cmpEquipDrawLayoutSprite(
    const cmpEquipItemLayout_t *layout, u32 layer, u32 color, s32 x, s32 y)
{
    drawCmdCreateSprite(layout->sprite, layer, color, layout->u, layout->v,
                        layout->width, layout->height, x, y);
}

static inline __attribute__((always_inline)) void cmpEquipDrawLayoutSpriteDstAlpha(
    const cmpEquipItemLayout_t *layout, u32 layer, u32 color, s32 x, s32 y)
{
    drawCmdCreateSpriteDstAlpha(layout->sprite, layer, color, layout->u, layout->v,
                                layout->width, layout->height, x, y);
}
#endif

INCLUDE_ASM(cmpEquipInitMoves);
INCLUDE_ASM(cmpEquipSetBuf);

void cmpEquipSetWin(menuWin_t *a1)
{
    cmpEquipWork.win = a1;
}

void cmpEquipSetWinNop(void)
{
}

void cmpSetEquipWinShown(s32 a1)
{
    cmpEquipWinShown = a1;
}

s32 cmpEquipGetBuf()
{
  return cmpEquipWork.buf;
}

#ifdef NON_MATCHING
/* 801 real diffs: heading layout, loop scheduling, and regalloc */
void cmpEquipDrawList(void)
{
    s32 x = cmpEquipWork.leftMove.x >> 16;
    s32 y = cmpEquipWork.leftMove.y >> 16;
    s32 left;
    s32 top;
    const sysGameRec_t *member = &sysGameWork.member[perPartyList.slot[cmpEquipWork.win->cursor]];
    s32 selectedIndex = cmpEquipWork.cursor + cmpEquipWork.scroll + 1;
    s16 listY;
    s32 count;
    s32 row, numberY;
    s32 nameX;
    s32 propertyX;
    s32 panelY;
    u16 textY;
    s32 cursorStyle = 2;
    cmpEquipListTexts_t affinity;

    left = (s16)x;
    top = (s16)y;
    menuDrawFilledFrame(0x1B, left, top, 347, 17, 0xFF1E1AB9, 0xE63C38D7);
    listY = top + 19;
    menuDrawRect(0x1B, left, listY, 347, 104, 0xE6000000, 0xE6000000, 0xE6000000, 0xE6000000);
    count = fldLocation.evtPressBuf;
    if (count >= 7) {
        s32 thumbY;
        s32 step = 0x280000 / (count - 6);
        s32 cursor = cmpEquipWork.cursor;
        s32 scroll = cmpEquipWork.scroll;
        s32 offset = step * scroll;
        if (scroll + cursor + 1 >= count) {
            thumbY = top + 60;
        } else {
            thumbY = top + (offset >> 16) + 20;
        }
        menuDrawRect(0x1A, left + 345, thumbY, 2, 63, 0xFF322DE9, 0xFF322DE9, 0xFF322DE9, 0xFF322DE9);
    } else {
        menuDrawRect(0x1A, left + 345, top + 20, 2, 104, 0xFF322DE9, 0xFF322DE9, 0xFF322DE9, 0xFF322DE9);
    }
    menuDrawFrame(0x19, left, listY, 344, 104, 0xFF1E1AB9);
    menuDrawFrame(0x18, left + 344, listY, 3, 104, 0xFF1E1AB9);
    menuDrawFilledFrame(0x1B, left, top + 125, 347, 19, 0xE607084F, 0xE63C38D7);

    switch (cmpEquipWork.slot) {
    case 4: {
        f32 headingY = (f32)(y + 1);
        f32 h = 16.0f;
        f32 uv = 96.0f;
        drawCmdCreateSprite(0x76, 0x17, -1, 176.0f, 80.0f, 56.0f, h, (f32)(x + 56), headingY);
        drawCmdCreateSprite(0x76, 0x17, -1, 128.0f, uv, uv, h, (f32)(x + 191), headingY);
        drawCmdCreateSprite(0x76, 0x17, -1, 134.0f, 64.0f, 48.0f, h, (f32)(x + 296), (f32)(y + 2));
        break;
    }
    case 1:
    case 2: {
        f32 headingY = (f32)(y + 1);
        f32 u = cmpEquipWork.slot == 1 ? 0.0f : 48.0f;
        drawCmdCreateSprite(0x76, 0x17, -1, u, 96.0f, 48.0f, 16.0f, (f32)(x + 59), headingY);
        drawCmdCreateSprite(0x76, 0x17, -1, 80.0f, 80.0f, 48.0f, 16.0f, (f32)(x + 185), headingY);
        drawCmdCreateSprite(0x76, 0x17, -1, 96.0f, 96.0f, 32.0f, 16.0f, (f32)(x + 250), headingY);
        goto drawQuantityHeading;
    }
    case 3: {
        f32 headingY = (f32)(y + 1);
        f32 h = 16.0f;
        f32 w = 48.0f;
        f32 armorU = 80.0f;
        drawCmdCreateSprite(0x76, 0x17, -1, 128.0f, armorU, w, h, (f32)(x + 59), headingY);
        drawCmdCreateSprite(0x76, 0x17, -1, armorU, armorU, w, h, (f32)(x + 185), headingY);
        drawCmdCreateSprite(0x76, 0x17, -1, 96.0f, 96.0f, 32.0f, h, (f32)(x + 250), headingY);
        goto drawQuantityHeading;
    }
    default: {
        f32 headingY = (f32)(y + 1);
        f32 statHeadingY = (f32)(y + 2);
        f32 h = 16.0f;
        f32 w = 32.0f;
        f32 v = 80.0f;
        drawCmdCreateSprite(0x76, 0x17, -1, 0.0f, v, w, h, (f32)(x + 67), headingY);
        drawCmdCreateSprite(0x76, 0x17, -1, w, v, 48.0f, h, (f32)(x + 185), headingY);
        drawCmdCreateSprite(0x76, 0x17, -1, 192.0f, h, w, h, (f32)(x + 250), statHeadingY);
        goto drawQuantityHeading;
    }
    drawQuantityHeading:
        drawCmdCreateSprite(0x76, 0x17, -1, 134.0f, 64.0f, 48.0f, 16.0f, (f32)(x + 296), (f32)(y + 2));
        break;
    }

    if (fldLocation.evtPressBuf == 1 && fldLocation.mmpAnalyzeRecBuf[1] == 0) {
        fontDrawStr(cmpEquipMesNoItems, left + 64, top + 55, 14, 14, 0x17, -1, -1, 255);
        return;
    }

    affinity = cmpEquipListTexts;
    textY = y + 20;
    nameX = x + 5;
    panelY = y + 21;
    numberY = y + 23;
    propertyX = x + 259;
    row = 0;
    do {
        s16 id;
        const itemRec_t *item;
        s32 numberColor, iconColor;
        s32 amount;

        if (row >= fldLocation.evtPressBuf) {
            break;
        }
        id = fldLocation.mmpAnalyzeRecBuf[cmpEquipWork.scroll + row + 1];
        item = &datItemRecs[id];
        if (!((datItemRecs[id & 0xFFF].memberMask >> (member->id - 1)) & 1)) {
            numberColor = 0xE64B4B4B;
            if (cmpEquipWork.cursor == row) {
                cursorStyle = 1;
                goto selectedColor;
            }
            iconColor = numberColor;
        } else if ((s8)sysGameWork.itemCount[id] > 0) {
            numberColor = -1;
            if (cmpEquipWork.cursor == row) {
                if ((u32)(cmpEquipWork.buf - 2) < 5) {
                    numberColor = 0xFF27E072;
                    cursorStyle = 2;
                }
                goto selectedColor;
            }
            iconColor = -1;
        } else {
            numberColor = 0xFF4B4B4B;
            if (cmpEquipWork.cursor == row) {
                cursorStyle = 1;
            selectedColor:
                iconColor = numberColor;
                if (cmpEquipResetWorkValueC != 0) {
                    numberColor = 0xFF27E072;
                    iconColor = 0xFF27E072;
                }
            } else {
                iconColor = numberColor;
            }
        }

        menuDrawItemTypeIcon(id, 0x17, nameX, numberY - 2, iconColor);
        if (cmpEquipWork.slot < 4) {
            if (cmpEquipWork.slot > 0) {
                s32 defense = item->statAdd2;
                s32 property;
                menuDrawDigitsColor(defense < 999 ? defense : 999, 0x17, x + 213, numberY, numberColor);
                property = item->memberMask >> 6;
                if (property == 1) {
                    fontDrawStr(datGetName(0x15, 13), propertyX, textY, 14, 14, 0x17, iconColor, -1, 255);
                } else if (property == 2) {
                    fontDrawStr(datGetName(0x15, 14), propertyX, textY, 14, 14, 0x17, iconColor, -1, 255);
                } else {
                    drawCmdCreateSprite(0x2D, 0x17, iconColor, 112.0f, 0.0f, 8.0f, 12.0f, (f32)(x + 262), (f32)(numberY - 1));
                }
            } else if (cmpEquipWork.slot == 0) {
                s32 attack = item->statAdd0;
                menuDrawDigitsColor(attack >= 1000 ? 999 : attack, 0x17, x + 211, numberY, numberColor);
                fontDrawStr(affinity.names[item->index], x + 260, textY + 1, 14, 14, 0x17, iconColor, -1, 255);
                id = fldLocation.mmpAnalyzeRecBuf[cmpEquipWork.scroll + row + 1];
                amount = (s8)sysGameWork.itemCount[id];
                amount += sysCountEquippedItem(id);
                amount = amount >= 1000 ? 999 : amount;
                goto drawAmount;
            } else {
                goto nextRow;
            }
        } else if (cmpEquipWork.slot == 4) {
            s32 stat, statX;
            for (stat = 0, statX = x + 197; stat != 5; stat++, statX += 19) {
                const itemRec_t *accessory = &datItemRecs[fldLocation.mmpAnalyzeRecBuf[cmpEquipWork.scroll + row + 1]];
                s32 value = (accessory->memberParam[stat / 2] >> (stat % 2 * 4)) & 15;
                if (value != 0) {
                    menuDrawDigitsColor(value, 0x17, statX - 2, numberY + 1, numberColor);
                } else {
                    drawCmdCreateSprite(0x2D, 0x17, iconColor, 112.0f, 0.0f, 8.0f, 12.0f, (f32)statX, (f32)numberY);
                }
            }
        } else {
            goto nextRow;
        }
        id = fldLocation.mmpAnalyzeRecBuf[cmpEquipWork.scroll + row + 1];
        amount = (s8)sysGameWork.itemCount[id];
        amount += sysCountEquippedItem(id);
        amount = amount < 999 ? amount : 999;
    drawAmount:
        menuDrawDigitsColor(amount, 0x17, x + 324, numberY, numberColor);
    nextRow:
        row++;
        numberY += 17;
        textY += 17;
    } while (row != 6);

    if ((u32)(cmpEquipWork.buf - 2) < 5) {
        fontDrawStr(datGetName(13, fldLocation.mmpAnalyzeRecBuf[selectedIndex]), nameX, y + 127, 14, 19, 0x17, 0xE606074F, -1, 255);
        menuDrawPanelBg(0x19, x + 3, panelY + cmpEquipWork.cursor * 17, 339, 16,
                        cmpEquipWork.flash.anim, cmpEquipResetWorkValueC == 0 ? cursorStyle : 2);
        if (cmpEquipWork.flashState != 0) {
            if (menuRunFlashSyncUpdate(&cmpEquipWork.flash, &cmpEquipWork.flashState) == 0) {
                cmpEquipWork.flashState = 0;
                cmpEquipWork.flash.anim = 0;
            }
        }
        menuUpdateCursorBlink(&cmpEquipWork.flash.anim);
        return;
    }
    if (cmpEquipWork.buf != 0) {
        s16 id = sysGameWork.member[perPartyList.slot[cmpEquipWork.win->cursor]].equip[cmpEquipWork.slot];
        if (id != 0) {
            fontDrawStr(datGetName(13, id), nameX, y + 127, 14, 19, 0x17, 0xE606074F, -1, 255);
        }
    }
}
#else
INCLUDE_ASM(cmpEquipDrawList);
#endif

#ifdef NON_MATCHING
/* Register allocation and branch layout in the stat preview drawing (791 words differ; 859 vs 853 words) */
void cmpEquipDrawItemList(void)
{
    s16 baseX = cmpEquipWork.move.x >> 16;
    s32 baseY = cmpEquipWork.move.y >> 16;
    s32 itemIndex = cmpEquipWork.cursor + cmpEquipWork.scroll + 1;
    cmpEquipItemLayout_t slots[5];
    cmpEquipItemLayout_t labels[9];
    cmpEquipItemLayout_t numbers[5];
    s32 current[5];
    s32 changed[5];
    sysGameRec_t preview;
    const cmpEquipItemLayout_t *label;
    s32 firstRow;
    s32 lineY;
    s32 columnX;
    s32 textY;
    s16 frameY;
    u16 y;
    s32 i;
    s32 prevItem;
    s32 showSelection;
    s32 showPreview = 0;
    u32 valueLayer = 0x17;
    const s16 *item;
    s32 dash;

    memcpy(slots, cmpEquipItemLayout_2, sizeof(slots));
    firstRow = baseY + 5;
    menuDrawRect(0x1a, baseX, baseY, 480, 94, 0x99000000, 0x99000000, 0x99000000, 0x99000000);
    columnX = baseX + 10;
    frameY = baseY + 4;
    menuDrawRect(0x19, columnX, frameY, 54, 86, 0x99000000, 0x99000000, 0x99000000, 0x99000000);
    textY = firstRow;
    for (label = slots; label != slots + 5; label++, textY += 17) {
        cmpEquipDrawLayoutSprite(label, 0x17, 0xff3c38d7, baseX + 13, textY);
    }
    menuDrawFrame(0x18, columnX, frameY, 53, 85, 0xff1e1ab9);
    y = frameY + 17;
    for (i = 0; i < 4; i++, y += 17) {
        menuDrawLine(0x18, columnX, y, columnX + 53, y, 0xff1e1ab9, 0xff1e1ab9);
    }

    memcpy(labels, cmpEquipItemLayout_1, sizeof(labels));
    memcpy(numbers, cmpEquipItemLayout_0, sizeof(numbers));
    columnX = baseX + 258;
    menuDrawFrameDstAlpha(0x18, columnX, frameY, 91, 85, 0xff090838);
    for (lineY = 0; lineY != 85; lineY += 17) {
        menuDrawLineDstAlphaDraw(0x19, columnX + 1, (u16)firstRow + lineY, 18, 16,
                                 0xcc3b4187, 0xcc3b4187, 0xcc3b4187, 0xcc3b4187);
    }
    y = frameY + 17;
    for (i = 4; i != 0; i--, y += 17) {
        menuDrawLineDstAlpha(0x18, columnX + 1, y, columnX + 91, y, 0xff090838, 0xff090838);
    }
    textY = firstRow;
    for (label = labels; label != labels + 5; label++, textY += 17) {
        cmpEquipDrawLayoutSprite(label, 0x17, 0xff0a0e2a, baseX + 260, textY);
    }

    columnX = baseX + 351;
    menuDrawFrameDstAlpha(0x18, columnX, frameY, 124, 68, 0xff090838);
    for (lineY = 0; lineY != 68; lineY += 17) {
        menuDrawLineDstAlphaDraw(0x19, columnX + 1, (u16)firstRow + lineY, 51, 16,
                                 0xcc3b4187, 0xcc3b4187, 0xcc3b4187, 0xcc3b4187);
    }
    y = frameY + 17;
    for (i = 3; i != 0; i--, y += 17) {
        menuDrawLineDstAlpha(0x18, columnX + 1, y, columnX + 124, y, 0xff090838, 0xff090838);
    }
    label = labels + 5;
    textY = firstRow;
    cmpEquipDrawLayoutSprite(label, 0x17, 0xff0a0e2a, columnX + 3, textY);
    for (i = 1; i < 4; i++) {
        label++;
        textY += 17;
        cmpEquipDrawLayoutSprite(label, 0x17, 0xff0a0e2a, columnX + 1, textY);
    }

    item = cmpEquipDrawItemListBuf;
    showSelection = (u32)(cmpEquipWork.buf - 1) < 6;
    for (i = 0, lineY = 0; i < 5; i++, lineY += 17, item++) {
        u32 color = 0xffffffff;
        if (cmpEquipWork.slot == i && showSelection) {
            color = 0xff27e072;
        }
        if (*item == 0) {
            fontDrawStr(datGetName(0x15, 12), baseX + 68, (u16)firstRow + lineY,
                        14, 19, 0x17, color, -1, 255);
        } else {
            menuDrawItemTypeIcon(*item, 0x17, baseX + 68, firstRow + lineY, color);
        }
    }
    if (cmpEquipWork.buf == 1) {
        cmpEquipWork.slotFlag = 0;
        menuDrawPanelBg(0x19, baseX + 66, firstRow + cmpEquipWork.slot * 17, 168, 16,
                        cmpEquipWork.slotFlash.anim, 2);
        menuUpdateCursorBlink(&cmpEquipWork.slotFlash.anim);
        valueLayer = 0x19;
    } else if ((u32)(cmpEquipWork.buf - 2) < 5) {
        menuDrawPanelBg(0x19, baseX + 66, firstRow + cmpEquipWork.slot * 17, 168, 16, -1, 2);
        valueLayer = 0x19;
    }
    prevItem = fldLocation.mmpAnalyzeRecBuf[itemIndex];
    if ((datItemRecs[prevItem & 0xfff].memberMask >> ((stsStatusUnit->id - 1) & 31)) & 1) {
        showPreview = 1;
        stsPreviewPartyEquip(cmpEquipWork.win->cursor, prevItem, &preview);
        cmpEquipWork.equipPower[0] = (s16)preview.equipPower;
        cmpEquipWork.equipPower[3] = (s16)preview.refreshMemberStatsCount;
        cmpEquipWork.equipPower[1] = preview.rateBonus;
        cmpEquipWork.equipPower[2] = (s16)preview.equipPowerB;
    }
    if ((u32)(cmpEquipWork.buf - 2) >= 5) {
        showPreview = 0;
    }
    current[0] = (s8)stsStatusUnit->stats[0];
    current[1] = (s8)stsStatusUnit->stats[1];
    current[2] = (s8)stsStatusUnit->stats[2];
    current[3] = (s8)stsStatusUnit->stats[3];
    current[4] = (s8)stsStatusUnit->stats[4];
    if (showPreview) {
        changed[0] = (s8)preview.stats[0];
        changed[1] = (s8)preview.stats[1];
        changed[2] = (s8)preview.stats[2];
        changed[3] = (s8)preview.stats[3];
        changed[4] = (s8)preview.stats[4];
    }
    dash = numbers[0].sprite;
    textY = baseY + 7;
    for (i = 0; i < 5; i++, textY += 17) {
        s32 now = current[i];
        if (now >= 100) {
            current[i] = now = 99;
        } else if (now < 0) {
            current[i] = now = 0;
        }
        menuDrawNumberAdd(now, valueLayer, baseX + 295, textY, 0xffffffff);
        if (showPreview) {
            s32 next = changed[i];
            u32 color;
            s32 icon;
            if (next < now) {
                color = 0xff2900fe;
                cmpEquipDrawLayoutSpriteDstAlpha(&numbers[4], valueLayer, color, baseX + 309, textY);
            } else {
                if (next > now) {
                    color = 0xff27e072;
                    icon = 2;
                } else {
                    color = 0xffb8b8b8;
                    icon = 3;
                }
                cmpEquipDrawLayoutSpriteDstAlpha(&numbers[icon], valueLayer, color, baseX + 309, textY);
            }
            if (next >= 100) {
                changed[i] = 99;
            } else if (next < 0) {
                changed[i] = 0;
            }
            menuDrawNumberAdd(changed[i], valueLayer, baseX + 335, textY, color);
        } else {
            f32 u = numbers[0].u;
            f32 v = numbers[0].v;
            f32 w = numbers[0].width;
            f32 h = numbers[0].height;
            f32 y = textY;
            drawCmdCreateSpriteDstAlpha(dash, valueLayer, -1, u, v, w, h, baseX + 329, y);
            drawCmdCreateSpriteDstAlpha(dash, valueLayer, -1, u, v, w, h, baseX + 337, y);
        }
    }
    current[0] = (s16)stsStatusUnit->battleStats[0];
    current[1] = (s16)stsStatusUnit->battleStats[1];
    current[2] = (s16)stsStatusUnit->battleStats[2];
    current[3] = (s16)stsStatusUnit->battleStats[3];
    if (showPreview) {
        changed[0] = (s16)preview.battleStats[0];
        changed[1] = (s16)preview.battleStats[1];
        changed[2] = (s16)preview.battleStats[2];
        changed[3] = (s16)preview.battleStats[3];
    }
    textY = baseY + 7;
    for (i = 0; i < 4; i++, textY += 17) {
        s32 now = current[i];
        menuDrawNumberAdd(now, valueLayer, baseX + 422, textY, 0xffffffff);
        if (now >= 1000) {
            current[i] = 999;
        } else if (now < 0) {
            current[i] = 0;
        }
        if (showPreview) {
            s32 next = changed[i];
            u32 color;
            s32 icon;
            if (next < current[i]) {
                color = 0xff2900fe;
                cmpEquipDrawLayoutSpriteDstAlpha(&numbers[4], valueLayer, color, baseX + 435, textY);
            } else {
                if (next > current[i]) {
                    color = 0xff27e072;
                    icon = 2;
                } else {
                    color = 0xffb8b8b8;
                    icon = 3;
                }
                cmpEquipDrawLayoutSpriteDstAlpha(&numbers[icon], valueLayer, color, baseX + 435, textY);
            }
            if (next >= 1000) {
                changed[i] = 999;
            } else if (next < 0) {
                changed[i] = 0;
            }
            menuDrawNumberAdd(changed[i], valueLayer, baseX + 462, textY, color);
        } else {
            f32 u = numbers[0].u;
            f32 v = numbers[0].v;
            f32 w = numbers[0].width;
            f32 h = numbers[0].height;
            f32 y = textY;
            drawCmdCreateSpriteDstAlpha(dash, valueLayer, -1, u, v, w, h, baseX + 448, y);
            drawCmdCreateSpriteDstAlpha(dash, valueLayer, -1, u, v, w, h, baseX + 456, y);
            drawCmdCreateSpriteDstAlpha(dash, valueLayer, -1, u, v, w, h, baseX + 464, y);
        }
    }
}
#else
INCLUDE_ASM(cmpEquipDrawItemList);
#endif

INCLUDE_ASM(cmpEquipDrawArrows);

#ifdef NON_MATCHING
/* 21 of 24 words differ: gcc folds buf==1 || (buf>0 && buf<7) into one sltiu range; retail keeps beq 1, blez, slti 7 (unfolded, maybe an inline helper). Nested ifs duplicate the call; goto forms get bb-reorder tail duplication */
void cmpEquipDrawScreen(void)
{
    if (cmpEquipWinShown) {
        if (cmpEquipWork.buf == 1 || (cmpEquipWork.buf > 0 && cmpEquipWork.buf < 7))
            cmpEquipDrawList();
        cmpEquipDrawArrows();
        cmpEquipDrawItemList();
    }
}
#else
INCLUDE_ASM(cmpEquipDrawScreen);
#endif

INCLUDE_ASM(cmpUpdateEquipTopMove);
INCLUDE_ASM(cmpUpdateEquipLeftMove);

s32 cmpEquipMoveUpdate(s32 a1)
{
    return menuMoveUpdate(a1, &cmpEquipWork);
}

s32 cmpEquipInitCursor(void)
{
    if (sysGameWork.cursorReset) {
        cmpEquipWork.win->cursor = 0;
    } else {
        cmpEquipWork.win->cursor = menuGetPartyIndex(fldLocation.cmpEquipSavedMemberId);
        cmpSetStatusMember(cmpEquipWork.win->cursor);
    }
}

INCLUDE_ASM(cmpEquipResetWork);

#ifdef NON_MATCHING
/* Jump table in a non-data unit, branch scheduling and register allocation (785 words differ; 784 vs 816 words) */
s32 cmpEquipUpdateList(void)
{
    s32 result = 0;
    s32 state = cmpEquipWork.buf;
    s32 previous;
    s32 selected;
    menuWin_t *win;

    if (state == 1) {
        goto selectSlot;
    }
    if (state > 0) {
        if (state < 7) {
            goto selectItem;
        }
    }
    if (menuCheckCancel(NULL, 0, 1)) {
        result = 1;
        if (!sysGameWork.cursorReset) {
            fldLocation.cmpEquipSavedMemberId = sysGameWork.member[perPartyList.slot[cmpEquipWork.win->cursor]].id;
        }
    } else if (menuCheckConfirm(cmpEquipWork.win, 1, 1)) {
        if (sysGameWork.cursorReset) {
            cmpEquipWork.slot = 0;
        } else {
            cmpEquipWork.slot = fldLocation.menuSavedCursor[0];
        }
        menuStripSetX(384);
        mmpAnalyzeBuildRecs(cmpEquipWork.slot + 1, cmpEquipWork.win->cursor);
        cmpEquipWork.scroll = 0;
        cmpEquipWork.cursor = 0;
        cmpEquipWork.buf = 1;
        menuSetCursorRepeat(1);
        cmpEquipWaitListMoves();
    } else {
        previous = cmpEquipWork.win->cursor;
        menuWinResetCursorRepeat(cmpEquipWork.win);
        if (previous != cmpEquipWork.win->cursor) {
            menuMoveStart(&cmpEquipWork.topMove, 480, 16, 352, 16, 1, 0, 8);
            cmpSetStatusMember(cmpEquipWork.win->cursor);
        }
    }
    menuMoveUpdate(5, &cmpEquipWork.topMove);
    return result;

selectItem:
    if (menuCheckCancel(NULL, 0, 1)) {
        cmpEquipWork.buf = 1;
        cmpEquipWork.slotFlash.anim = 0;
        cmpEquipWork.slotFlag = 0;
        menuSetCursorRepeat(1);
        goto updateTitle;
    }
    if (menuCheckConfirm(cmpEquipWork.win, 0, 0)) {
        s32 listIndex = cmpEquipWork.cursor + cmpEquipWork.scroll + 1;
        s16 item = fldLocation.mmpAnalyzeRecBuf[listIndex];
        sysGameRec_t *party = sysGameWork.member;
        sysGameRec_t *member = &party[perPartyList.slot[cmpEquipWork.win->cursor]];
        u16 *statsDst = member->equipStats;
        s32 slot = cmpEquipWork.slot;
        s16 previousItem;
        const s32 *stat;
        s32 equipped;

        if ((s8)sysGameWork.itemCount[item] > 0 &&
            ((datItemRecs[item & 0xfff].memberMask >> ((member->id - 1) & 31)) & 1)) {
            sndPlaySe(0, 0);
            previousItem = member->equip[slot];
            if (previousItem != 0) {
                sysGameWork.itemCount[previousItem]++;
            }
            item = fldLocation.mmpAnalyzeRecBuf[listIndex];
            member->equip[slot] = item;
            sysGameWork.itemCount[item]--;
            for (stat = cmpEquipWork.equipPower; stat != cmpEquipWork.equipPower + 4; stat++) {
                *statsDst++ = *stat;
            }
            cmpEquipUpdateListProc(0, perPartyList.slot[cmpEquipWork.win->cursor], 2);
            member->battleStats[0] = stsStatusUnit->battleStats[0];
            member->battleStats[1] = stsStatusUnit->battleStats[1];
            member->battleStats[2] = stsStatusUnit->battleStats[2];
            member->battleStats[3] = stsStatusUnit->battleStats[3];
            equipped = 1;
        } else {
            sndPlaySe(0, 4);
            equipped = 0;
        }
        cmpEquipResetWorkValueC = equipped;
        mmpAnalyzeBuildRecs(cmpEquipWork.slot + 1, cmpEquipWork.win->cursor);
        if (cmpEquipResetWorkValueC != 0) {
            cmpEquipWork.flashState = 0;
            menuRunFlashSync(&cmpEquipWork.equipFlash);
            cmpEquipResetWorkValueC = 0;
        }
        goto updateTitle;
    }
    if (sysPadCheckTrigger(0x1000)) {
        goto refreshStats;
    }
    if (sysPadGetRepeatBits(0x100) && cmpEquipWork.win->state >= 2) {
        goto previousMember;
    }
    if (sysPadGetRepeatBits(0x200) && cmpEquipWork.win->state >= 2) {
        goto nextMember;
    }
    if (sysPadCheckRepeat(0x10)) {
        if (menuListMoveWrapPress(6, fldLocation.evtPressBuf, &cmpEquipWork.cursor, &cmpEquipWork.scroll, 0) == 1) {
            sndPlaySe(0, 2);
        }
    } else if (sysPadCheckRepeat(0x40)) {
        if (menuListMoveWrapPress(6, fldLocation.evtPressBuf, &cmpEquipWork.cursor, &cmpEquipWork.scroll, 1) == 1) {
            sndPlaySe(0, 2);
        }
    } else if (sysPadCheckRepeatDir(0x80)) {
        if (menuListMovePage(6, fldLocation.evtPressBuf, &cmpEquipWork.cursor, &cmpEquipWork.scroll, 0) == 1) {
            sndPlaySe(0, 2);
        }
    } else if (sysPadCheckRepeatDir(0x20)) {
        if (menuListMovePage(6, fldLocation.evtPressBuf, &cmpEquipWork.cursor, &cmpEquipWork.scroll, 1) == 1) {
            sndPlaySe(0, 2);
        }
    } else {
        menuUpdateCursorRepeat();
    }
    goto updateTitle;

selectSlot:
    if (menuCheckCancel(NULL, 0, 1)) {
        menuStripSetX(0);
        cmpEquipWork.buf = 0;
        if (!sysGameWork.cursorReset) {
            fldLocation.menuSavedCursor[0] = cmpEquipWork.slot;
        } else {
            cmpEquipWork.slot = 0;
        }
        goto updateTitle;
    }
    if (sysPadCheckRepeat(0x10)) {
        previous = cmpEquipWork.slot;
        if (--cmpEquipWork.slot < 0) {
            cmpEquipWork.slot = cmpEquipResetWorkFlagB ? previous : 4;
        }
        if (previous != cmpEquipWork.slot) {
            sndPlaySe(0, 2);
        }
        goto reloadSlot;
    }
    if (sysPadCheckRepeat(0x40)) {
        previous = cmpEquipWork.slot;
        if (++cmpEquipWork.slot >= 5) {
            cmpEquipWork.slot = cmpEquipResetWorkFlagB ? previous : 0;
        }
        if (previous != cmpEquipWork.slot) {
            sndPlaySe(0, 2);
        }
        goto reloadSlot;
    }
    if (sysPadCheckRepeat(0x80)) {
        if (cmpEquipResetWorkFlagB == 0 && cmpEquipWork.slot != 0) {
            sndPlaySe(0, 2);
            cmpEquipWork.slot = 0;
        }
        goto reloadSlot;
    }
    if (sysPadCheckRepeat(0x20)) {
        if (cmpEquipResetWorkFlagB == 0 && cmpEquipWork.slot != 4) {
            sndPlaySe(0, 2);
            cmpEquipWork.slot = 4;
        }
reloadSlot:
        selected = cmpEquipWork.slot;
        win = cmpEquipWork.win;
        cmpEquipResetWorkFlagB = 1;
        mmpAnalyzeBuildRecs(selected + 1, win->cursor);
        cmpEquipWork.cursor = 0;
        cmpEquipWork.scroll = 0;
        goto updateTitle;
    }
    if (sysPadGetRepeatBits(0x100) && cmpEquipWork.win->state >= 2) {
previousMember:
        if (--cmpEquipWork.win->cursor < 0) {
            if (menuGetCursorRepeat()) {
                cmpEquipWork.win->cursor = 0;
                menuSetCursorRepeat(1);
                goto updateTitle;
            }
            cmpEquipWork.win->cursor = cmpEquipWork.win->state - 1;
        }
        sndPlaySe(0, 2);
        cmpEquipWork.leftArrowOn = 1;
        goto memberChanged;
    }
    if (sysPadGetRepeatBits(0x200) && cmpEquipWork.win->state >= 2) {
nextMember:
        win = cmpEquipWork.win;
        if (++win->cursor > win->state - 1) {
            if (menuGetCursorRepeat()) {
                cmpEquipWork.win->cursor = cmpEquipWork.win->state - 1;
                menuSetCursorRepeat(1);
                goto updateTitle;
            }
            cmpEquipWork.win->cursor = 0;
        }
        sndPlaySe(0, 2);
        cmpEquipWork.rightArrowOn = 1;
memberChanged:
        menuMoveStart(&cmpEquipWork.topMove, 480, 16, 352, 16, 1, 0, 8);
        mmpAnalyzeBuildRecs(cmpEquipWork.slot + 1, cmpEquipWork.win->cursor);
        cmpEquipWork.scroll = 0;
        cmpEquipWork.cursor = 0;
        cmpSetStatusMember(cmpEquipWork.win->cursor);
        menuSetCursorRepeat(1);
        goto updateTitle;
    }
    if (sysPadCheckTrigger(0x2000)) {
        if (fldLocation.evtPressBuf == 1 && fldLocation.mmpAnalyzeRecBuf[1] == 0) {
            sndPlaySe(0, 4);
            goto updateTitle;
        }
        sndPlaySe(0, 0);
        menuRunFlashSync(&cmpEquipWork.slotFlash);
        switch (cmpEquipWork.slot) {
        case 0:
            cmpEquipWork.buf = 2;
            break;
        case 1:
            cmpEquipWork.buf = 3;
            break;
        case 2:
            cmpEquipWork.buf = 4;
            break;
        case 3:
            cmpEquipWork.buf = 5;
            break;
        case 4:
            cmpEquipWork.buf = 6;
            break;
        }
        cmpEquipWaitListMoves();
    } else if (sysPadCheckTrigger(0x1000)) {
refreshStats:
        {
            u16 stats[5];
            sndPlaySe(0, 0);
            cmpEquipUpdateListUpdate(stsStatusUnit, cmpEquipWork.win->cursor);
            datRefreshMemberStats(stsStatusUnit);
            stats[0] = 0;
            stats[1] = 0;
            stats[2] = 0;
            stats[3] = 0;
            stats[4] = 0;
            datRefreshMemberStatsInit(stsStatusUnit, stats);
            mmpAnalyzeBuildRecs(cmpEquipWork.slot + 1, cmpEquipWork.win->cursor);
        }
    } else if (!sysPadCheckHeld(0x10) && !sysPadCheckHeld(0x40) &&
               !sysPadCheckHeld(0x80) && !sysPadCheckHeld(0x20)) {
        cmpEquipResetWorkFlagB = 0;
        menuUpdateCursorRepeat();
    }
updateTitle:
    menuMoveUpdate(5, &cmpEquipWork.topMove);
    return 0;
}
#else
INCLUDE_ASM(cmpEquipUpdateList);
#endif
