#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlMain.h"
#include "battle/btlOrder.h"
#include "battle/btlPreload.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "debug/dbgHit.h"
#include "dungeon/cmbMap.h"
#include "event/evtScript.h"
#include "facility/fclVelvetRoom.h"
#include "menu/menuCommon.h"
#include "menu/menuItem.h"
#include "menu/menuPartyStatus.h"
#include "menu/menuWin.h"
#include "menu/mmpAnalyzeMember.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "shop/shopBuy.h"
#include "shop/shopFee.h"
#include "shop/shopMain.h"
#include "system/sysItemCount.h"
#include "system/sysMain.h"

INCLUDE_ASM(shopClearSellMenuTexts);
INCLUDE_ASM(shopGetEquipStatDelta);

#ifdef NON_MATCHING
/* 949 real diffs: branch layout and register allocation; initializer and float pools also differ */
void shopDrawBuy(void)
{
    if (shopBuyState == 2 || shopBuyState == 0 || shopBuyState == 1) {
        drawButtonPrompt(0x14, 383, 6, 0);
        drawButtonPrompt(0x14, 431, 6, 1);
    }
    if (shopBuyFlags & 4) {
        s32 color;
        s32 direction = shopDrawOneTimeListCountB.values[0];
        if (direction < 0) {
            shopDrawOneTimeListCountB.count -= 15;
            if (shopDrawOneTimeListCountB.count < 0) {
                shopDrawOneTimeListCountB.values[0] = 0;
                shopDrawOneTimeListCountB.count = 0;
            }
        } else if (direction > 0) {
            shopDrawOneTimeListCountB.count += 15;
            if (shopDrawOneTimeListCountB.count > 128) {
                shopDrawOneTimeListCountB.count = 128;
                shopDrawOneTimeListCountB.values[0] = 0;
            }
        }
        color = (u32)(u8)shopDrawOneTimeListCountB.count << 24;
        menuDrawRect(0x1C, 0, 0, 480, 272, color, color, color, color);
    }
    if (shopBuyListMove.visible) {
        s16 x = shopBuyListMove.panelMove.x >> 16;
        s16 y = shopBuyListMove.panelMove.y >> 16;
        s32 notEquip = shopCheckNotEquip(shopBuyItemList[shopBuyListMove.top]);
        s16 listY = y + 20;
        s16 edgeX = x + 461;
        s16 item;
        s32 icon, buyHeader, ownedHeader, priceHeader;
        f32 topY, headerY;
        s32 count;
        s32 row, rowY, iconY;

        menuDrawFilledFrame(0x3B, x, y, 464, 17, 0xCA1E1AB9, 0xCA3C38D7);
        menuDrawFilledFrame(0x3B, x, y + 19, 464, 104, 0xCA1E1AB9, 0xCA000000);
        menuDrawLine(0x3A, edgeX, listY, edgeX, y + 123, 0xCA1E1AB9, 0xCA1E1AB9);
        if (notEquip) {
            menuDrawFilledFrame(0x3B, x, y + 125, 464, 37, 0xE607084F, 0xCA3C38D7);
        } else {
            menuDrawFilledFrame(0x3B, x, y + 125, 464, 19, 0xE607084F, 0xCA3C38D7);
        }
        item = shopBuyItemList[shopBuyListMove.top];
        icon = menuGetItemIconId(item);
        buyHeader = shopGetPictureSlotGet(8);
        ownedHeader = shopGetPictureSlotGet(8);
        topY = y + 2;
        priceHeader = shopGetPictureSlotGet(8);
        drawCmdCreateSprite(0x76, 0x3A, -1, 134.0f, 64.0f, 48.0f, 16.0f, x + 296, topY);
        headerY = y + 1;
        drawCmdCreateSprite(ownedHeader, 0x3A, -1, 152.0f, 16.0f, 32.0f, 16.0f, x + 362, headerY);
        drawCmdCreateSprite(priceHeader, 0x3A, -1, 184.0f, 16.0f, 48.0f, 16.0f, x + 410, headerY);
        if (!shopCheckNotEquip(item)) {
            if (icon == 6) {
                goto drawParameterHeader;
            }
            if (icon >= 7) {
                if ((u32)(icon - 13) < 3) {
                    drawCmdCreateSprite(0x76, 0x3A, -1, 16.0f, 96.0f, 32.0f, 16.0f, x + 67, headerY);
                    drawCmdCreateSprite(0x76, 0x3A, -1, 80.0f, 80.0f, 48.0f, 16.0f, x + 185, headerY);
                    drawCmdCreateSprite(0x76, 0x3A, -1, 96.0f, 96.0f, 32.0f, 16.0f, x + 249, headerY);
                    goto drawScrollbar;
                }
            } else if (icon == 4) {
            drawParameterHeader:
                drawCmdCreateSprite(0x76, 0x3A, -1, 176.0f, 80.0f, 56.0f, 16.0f, x + 55, headerY);
                drawCmdCreateSprite(0x76, 0x3A, -1, 128.0f, 96.0f, 96.0f, 16.0f, x + 191, headerY);
                goto drawScrollbar;
            }
            drawCmdCreateSprite(0x76, 0x3A, -1, 0.0f, 80.0f, 32.0f, 16.0f, x + 67, headerY);
            drawCmdCreateSprite(0x76, 0x3A, -1, 32.0f, 80.0f, 48.0f, 16.0f, x + 185, headerY);
            drawCmdCreateSprite(0x76, 0x3A, -1, 192.0f, 16.0f, 32.0f, 16.0f, x + 249, topY);
        } else {
            drawCmdCreateSprite(buyHeader, 0x3A, -1, 232.0f, 16.0f, 48.0f, 16.0f, x + 59, headerY);
        }

    drawScrollbar:
        count = shopPressCount;
        if (count >= 7) {
            s32 step = 0x280000 / (count - 6);
            s32 offset = (step * (shopBuyListMove.top - 1)) >> 16;
            if (shopBuyListMove.top + shopBuyListMove.cursor < count) {
                menuDrawRect(0x3B, x + 462, y + offset + 20, 2, 63, 0xFF1E2DEB, 0xFF1E2DEB, 0xFF1E2DEB, 0xFF1E2DEB);
            } else {
                menuDrawRect(0x3B, x + 462, y + 60, 2, 63, 0xFF1E2DEB, 0xFF1E2DEB, 0xFF1E2DEB, 0xFF1E2DEB);
            }
        } else {
            menuDrawRect(0x3B, x + 462, listY, 2, 103, 0xFF1E2DEB, 0xFF1E2DEB, 0xFF1E2DEB, 0xFF1E2DEB);
        }

        rowY = y;
        iconY = y + 21;
        for (row = 0; row != 6; ++row, rowY += 17, iconY += 17) {
            s16 item = shopBuyItemList[shopBuyListMove.top + row];
            s32 price, color, cursorStyle, owned;
            s32 textY, arrowsX;
            s8 held;
            shopBuyStatNames_t statNames;
            itemRec_t *rec;

            if (item < 0) {
                break;
            }
            price = datGetItemRec(item)->price;
            color = -1;
            cursorStyle = 2;
            if (sysGameWork.money < price) {
                color = 0xFF4B4B4B;
                cursorStyle = 1;
            }
            held = sysGameWork.itemCount[item];
            owned = held + sysCountEquippedItem(item);
            if (item >= 0x174) {
                if (item >= 0x1AC) {
                    if (item < 0x1B3 || (u32)(item - 0x1EB) <= 6) {
                        goto checkOwned;
                    }
                }
            } else if (item >= 0x16D) {
                goto checkOwned;
            } else if (item >= 0xFC) {
                if (item < 0x103 || (u32)(item - 0x135) <= 6) {
                    goto checkOwned;
                }
            }
        checkPrice:
            if (color == -1 && sysGameWork.money < price + shopBuyTotal) {
                color = 0xFF105A2E;
                if (!shopGetPendingItemCount(item)) {
                    color = 0xFF4B4B4B;
                    cursorStyle = 1;
                }
            }
            goto drawItem;
        checkOwned:
            if (!owned) {
                goto checkPrice;
            }
            color = 0xFF4B4B4B;
            cursorStyle = 1;
        drawItem:
            arrowsX = x + 413;
            textY = rowY + 23;
            if (row == shopBuyListMove.cursor) {
                if (color == -1 || color == 0xFF105A2E) {
                    color = 0xFF27E072;
                }
                menuDrawPanelBg(0x39, x + 3, iconY, 456, 16, shopBuyListMove.cursorBlink, cursorStyle);
                if (cursorStyle == 2) {
                    shopDrawListArrows(0x2B, arrowsX, textY, 0);
                }
            }
            menuDrawItemTypeIcon(item, 0x33, x + 5, iconY, color);
            statNames = shopBuyTotalTable;
            rec = &datItemRecs[item & 0xFFF];
            icon = menuGetItemIconId(item);
            if (!shopCheckNotEquip(item)) {
                if (icon == 6) {
                    goto drawParameters;
                }
                if (icon >= 7) {
                    if ((u32)(icon - 13) < 3) {
                        s32 stat = rec->statAdd2;
                        u32 mask;
                        char *label;
                        menuDrawDigitsColor(stat < 999 ? stat : 999, 0x33, x + 213, textY, color);
                        mask = rec->memberMask >> 6;
                        if (mask == 1) {
                            label = datGetName(21, 13);
                            goto drawMaskLabel;
                        }
                        if (mask != 2) {
                            drawCmdCreateSprite(0x2D, 0x33, color, 112.0f, 0.0f, 8.0f, 12.0f, x + 260, rowY + 24);
                        } else {
                            label = datGetName(21, 14);
                        drawMaskLabel:
                            fontDrawStr(label, x + 259, rowY + 20, 14, 14, 0x33, color, -1, 1);
                        }
                        goto drawAmounts;
                    }
                } else if (icon == 4) {
                    itemRec_t *params;
                    s16 posX;
                    s32 i;
                    f32 dashY;
                drawParameters:
                    params = &datItemRecs[item];
                    posX = x + 197;
                    dashY = rowY + 24;
                    for (i = 0; i != 5; i++, posX += 19) {
                        s32 digit = (params->memberParam[i / 2] >> ((i % 2) * 4)) & 15;
                        if (digit) {
                            menuDrawDigitsColor(digit, 0x33, posX, rowY + 25, color);
                        } else {
                            drawCmdCreateSprite(0x2D, 0x33, color, 112.0f, 0.0f, 8.0f, 12.0f, posX, dashY);
                        }
                    }
                    goto drawAmounts;
                }
                {
                    s32 stat = rec->statAdd0;
                    menuDrawDigitsColor(stat < 999 ? stat : 999, 0x33, x + 213, textY, color);
                    fontDrawStr(statNames.name[rec->index], x + 260, rowY + 21, 14, 14, 0x33, color, -1, 1);
                }
            }

        drawAmounts:
            if (item != -1) {
                s32 count = sysGetItemCount(item);
                if ((u32)(item - 76) < 638) {
                    count += sysCountEquippedItem(item);
                }
                menuDrawAmount(count, 0x33, x + 338, textY, color);
            }
            menuDrawAmount(price, 0x33, x + 409, textY, color);
            drawCmdCreateSprite(shopGetPictureSlotGet(0), 0x33, 0x24FFFFFF, 0.0f, 0.0f, 44.0f, 14.0f, arrowsX, rowY + 22);
            if (shopBuyMarks[shopBuyListMove.top + row]) {
                shopDrawBlinkSprite(0x31, x + 5, iconY);
            }
            if (shopGetPendingItemCount(item) != 0 || color == 0xFF27E072) {
                drawCmdCreateSprite(0x2D, 0x33, 0xFF27E072, 120.0f, 0.0f, 8.0f, 12.0f, x + 423, textY);
                menuDrawAmount(shopGetPendingItemCount(item), 0x33, x + 450, textY, 0xFF27E072);
            }
            if (row == shopBuyListMove.cursor) {
                fontDrawStr(datGetName(13, item & 0xFFF), x + 5, y + 127, 14, 14, 0x33, 0xCA07084F, -1, 0x41);
            }
        }
        if (shopBuyState == 2) {
            menuUpdateCursorBlink(&shopBuyCursorBlink);
        }
    }
    {
        s32 previewColor[] = { 0xFF878787, 0xFF4CCEFF, 0xFF27E072, 0xFFB8B8B8, 0xFF2900FE };
        s32 deltaIcon[3];
        s16 item = shopBuyItemList[shopBuyListMove.top + shopBuyListMove.cursor];
        u32 i;

        deltaIcon[0] = shopGetEquipStatDeltaValueB[0];
        deltaIcon[1] = shopGetEquipStatDeltaValueB[1];
        deltaIcon[2] = shopGetEquipStatDeltaValueB[2];
        if (shopBuyOpen && (shopBuyFlags & 2) && !shopCheckNotEquip(item) && shopEquipMembers.memberCount != 0) {
            u32 x, before, after, y;
            s32 delta;
            s32 color;
            s32 betterColor = previewColor[1];
            s32 sameColor = previewColor[0];

            i = 0;
            goto readMember;
        drawDelta:
            if (__builtin_expect((u32)delta < 5, 1)) {
                menuDrawAmount(before, 0x1C, x + 36, y + 24, -1);
                color = previewColor[delta];
                menuDrawAmount(after, 0x1C, x + 76, y + 24, color);
                drawCmdCreateSprite(0x2D, 0x1C, color, deltaIcon[delta - 2] * 8, 0.0f, 8.0f, 12.0f, (s32)(x + 36), (s32)(y + 24));
            }
        nextMember:
            if (++i < shopEquipMembers.memberCount) {
            readMember:
                menuGetPartyStatusPos(i, &x, &y);
                delta = shopGetEquipStatDelta(i, item, &before, &after);
                if (delta == 1)
                    goto drawBetter;
                if (__builtin_expect(delta != 0, 1))
                    goto drawDelta;
                fontDrawEventStr(evtMesGetEntry(&shopMesTable, 13), x + 12, y + 22, 14, 14, 0x1C, sameColor, 0x1103, 4);
                goto nextMember;
            }
            goto previewsDone;
        drawBetter:
            fontDrawEventStr(evtMesGetEntry(&shopMesTable, 12), x + 18, y + 22, 14, 14, 0x1C, betterColor, 0x1103, 3);
            goto nextMember;
        }
    }
previewsDone:
    menuDrawFacilityPartyStatus();
}
#else
INCLUDE_ASM(shopDrawBuy);
#endif

#ifdef NON_MATCHING
/* 1 of 61 words differ: 1 word: the RunState shape (inner update tail reuses the ==6 load, move v0,v1); duplicated returns in source give 51. utlState_t.update arg is a pointer (proto_fixes) */
s32 shopBuyRunState(void)
{
    if (shopBuyCurState != shopBuyState) {
        s32 (*init)(void) = shopBuyStateTable[shopBuyState].init;

        shopBuyCurState = shopBuyState;
        init();
        if (shopBuyCurState == 6) {
            shopReturnToMenu();
            return (s32)sysCallbackRemove(shopDrawBuy);
        }
    }
    return shopBuyStateTable[shopBuyCurState].update(&shopBuyStateBuf[1024 * shopBuyStateBufIndex[0]]);
}
#else
INCLUDE_ASM(shopBuyRunState);
#endif

void shopBuyStartInit(void)
{
}

void shopBuyStartUpdate(void)
{
    shopBuyState = 1;
}

void shopBuyStateInitNopId5(void)
{
}

INCLUDE_ASM(shopBuyResetUpdate);

void shopBuyStateInitNopId6(void)
{
}

INCLUDE_ASM(shopBuyOpenUpdate);
INCLUDE_ASM(shopBuyCloseInit);
INCLUDE_ASM(shopBuyCloseUpdate);

void shopBuyInputInit(void)
{
}

INCLUDE_ASM(shopBuyStartDecide);
INCLUDE_ASM(shopBuyWaitDecide);
INCLUDE_ASM(shopBuyOpenInit);
INCLUDE_ASM(shopBuyInput);
INCLUDE_ASM(shopBuyInit);
