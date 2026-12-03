#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPreload.h"
#include "camp/cmpEquip.h"
#include "camp/cmpStatus.h"
#include "casino/bngBingo.h"
#include "debug/dbgHit.h"
#include "dungeon/cmbMap.h"
#include "facility/fclPersona.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldAutoMap.h"
#include "menu/menuCommon.h"
#include "menu/menuItem.h"
#include "menu/menuWin.h"
#include "menu/mmpAnalyzeMember.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"
#include "system/sysBoot.h"
#include "system/sysItemCount.h"
#include "system/sysMain.h"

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
/* float literal pools, scheduling and register allocation (814 words differ) */
void cmpEquipDrawList(void)
{
    s16 x = cmpEquipWork.leftMove.x >> 16;
    s16 y = cmpEquipWork.leftMove.y >> 16;
    const sysGameRec_t *member = &sysGameWork.member[perPartyList.slot[cmpEquipWork.win->cursor]];
    s32 selectedIndex = cmpEquipWork.cursor + cmpEquipWork.scroll + 1;
    s16 listY;
    s32 count;
    s32 row, numberY;
    s32 nameX = x + 5;
    u16 textY;
    s32 cursorStyle = 2;
    cmpEquipListTexts_t affinity;

    menuDrawFilledFrame(0x1B, x, y, 347, 17, 0xFF1E1AB9, 0xE63C38D7);
    listY = y + 19;
    menuDrawRect(0x1B, x, listY, 347, 104, 0xE6000000, 0xE6000000, 0xE6000000, 0xE6000000);
    count = fldLocation.evtPressBuf;
    if (count >= 7) {
        s32 thumbY;
        s32 step = 0x280000 / (count - 6);
        if (cmpEquipWork.scroll + cmpEquipWork.cursor + 1 >= count) {
            thumbY = y + 60;
        } else {
            thumbY = y + ((step * cmpEquipWork.scroll) >> 16) + 20;
        }
        menuDrawRect(0x1A, x + 345, thumbY, 2, 63, 0xFF322DE9, 0xFF322DE9, 0xFF322DE9, 0xFF322DE9);
    } else {
        menuDrawRect(0x1A, x + 345, y + 20, 2, 104, 0xFF322DE9, 0xFF322DE9, 0xFF322DE9, 0xFF322DE9);
    }
    menuDrawFrame(0x19, x, listY, 344, 104, 0xFF1E1AB9);
    menuDrawFrame(0x18, x + 344, listY, 3, 104, 0xFF1E1AB9);
    menuDrawFilledFrame(0x1B, x, y + 125, 347, 19, 0xE607084F, 0xE63C38D7);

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
        fontDrawStr(cmpEquipMesNoItems, x + 64, y + 55, 14, 14, 0x17, -1, -1, 255);
        return;
    }

    affinity = cmpEquipListTexts;
    row = 0;
    numberY = y + 23;
    textY = y + 20;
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
                if (property == 1 || property == 2) {
                    s32 nameId = property == 1 ? 13 : 14;
                    fontDrawStr(datGetName(0x15, nameId), x + 259, textY, 14, 14, 0x17, iconColor, -1, 255);
                } else {
                    drawCmdCreateSprite(0x2D, 0x17, iconColor, 112.0f, 0.0f, 8.0f, 12.0f, (f32)(x + 262), (f32)(numberY - 1));
                }
            } else if (cmpEquipWork.slot == 0) {
                s32 attack = item->statAdd0;
                menuDrawDigitsColor(attack >= 1000 ? 999 : attack, 0x17, x + 211, numberY, numberColor);
                fontDrawStr(affinity.names[item->index], nameX + 255, textY + 1, 14, 14, 0x17, iconColor, -1, 255);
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
        menuDrawPanelBg(0x19, x + 3, y + 21 + cmpEquipWork.cursor * 17, 339, 16,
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

INCLUDE_ASM(cmpEquipDrawItemList);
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
INCLUDE_ASM(cmpEquipUpdateList);
