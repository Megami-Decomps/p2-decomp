#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlMain.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "camp/cmpStatus.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "debug/dbgHit.h"
#include "dungeon/cmbMap.h"
#include "effect/efcSealsRaid.h"
#include "event/evtScript.h"
#include "field/fldQuest.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/menuItem.h"
#include "menu/menuPartyStatus.h"
#include "menu/menuWin.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "shop/shopFee.h"
#include "shop/shopMain.h"
#include "shop/shopSell.h"
#include "system/sysItemCount.h"
#include "system/sysMain.h"

static inline s32 shopSellCollectRange(const shopSellInputRange_t *table, s32 index, s16 *out, s32 count)
{
    u32 i = 0;
    do {
        u16 offset = i++;
        if (sysGetItemCount((s16)(offset + table[index].first)) > 0) {
            ++out;
            ++count;
            *out = offset + table[index].first;
        }
    } while (i < table[index].count);
    return count;
}

#ifdef NON_MATCHING
/* Block layout and register allocation (124 words differ; 132/134 words) */
shopSellList_t *shopSellBuildList(s32 index)
{
    s32 count = 0;
    shopSellInputRange_t *range;
    shopSellList_t *list;

    memset(fldLocation.itemSelectWork, -1, sizeof(s16) * 2);
    range = shopSellInputPosTable + index;
    if (range->count != 0) {
        count = shopSellCollectRange(range, 0, fldLocation.itemSelectWork, count);
    }
    if (index == 1) {
        if (shopSellInputPosTable[2].count != 0) {
            count = shopSellCollectRange(shopSellInputPosTable, 2, &fldLocation.itemSelectWork[count], count);
        }
        if (shopSellInputPosTable[3].count != 0) {
            count = shopSellCollectRange(shopSellInputPosTable, 3, &fldLocation.itemSelectWork[count], count);
        }
    }
    list = &shopSellList;
    list->count = count;
    list->top = 1;
    list->cursor = 0;
    return list;
}
#else
INCLUDE_ASM(shopSellBuildList);
#endif

INCLUDE_ASM(shopSellRunState);

void shopSellStartInit(void)
{
}

void shopSellStartUpdate(void)
{
    shopSellState = 1;
}

void shopSellStateInitNopId6(void)
{
}

void shopSellExitUpdate(void)
{
    shopSellState = 7;
    menuSetMoneyDelta(0);
}

void shopSellStateInitNopId1(void)
{
}

s32 shopSellCloseInit(void)
{
    return menuPanelMoveInit(&shopSellListMove, 11, 63, -485, 63, 1, 0, 4);
}

INCLUDE_ASM(shopSellCloseUpdate);

void shopSellInputInit(void)
{
}

INCLUDE_ASM(shopSellStartDecide);
INCLUDE_ASM(shopSellWaitDecide);
INCLUDE_ASM(shopSellOpenInit);

void shopSellWaitUpdate(void)
{
    shopSellState = 2;
}

INCLUDE_ASM(shopSellInit);
INCLUDE_ASM(shopSellOpenUpdate);
INCLUDE_ASM(shopSellEndInit);

#ifdef NON_MATCHING
/* 1160 real diffs: branch layout and register allocation */
void shopDrawSell(void)
{
    if (shopSellState == 3) {
        drawButtonPrompt(0x14, 383, 6, 0);
        drawButtonPrompt(0x14, 431, 6, 1);
    }

    if (shopSellFlags & 8) {
        s32 color;

        if (shopDrawOneTimeListValueB[0] < 0) {
            shopDrawOneTimeListCountB.count -= 15;
            if (shopDrawOneTimeListCountB.count < 0) {
                shopDrawOneTimeListValueB[0] = 0;
                shopDrawOneTimeListCountB.count = 0;
            }
        } else if (shopDrawOneTimeListValueB[0] > 0) {
            shopDrawOneTimeListCountB.count += 15;
            if (shopDrawOneTimeListCountB.count > 128) {
                shopDrawOneTimeListCountB.count = 128;
                shopDrawOneTimeListValueB[0] = 0;
            }
        }
        color = (u32)(u8)shopDrawOneTimeListCountB.count << 24;
        menuDrawRect(0x1C, 0, 0, 480, 272, color, color, color, color);
    }

    if (shopSellList.visible != 0) {
        s32 x = shopSellList.panelMove.x >> 16;
        s32 y = shopSellList.panelMove.y >> 16;
        s16 listY, edgeX;
        s32 icon, sellHeader, ownedHeader, priceHeader;
        f32 topY, headerY;
        s32 count;
        s32 row;
        s32 textY;
        s32 priceBgY;
        u16 statLabelY;

        menuDrawFilledFrame(0x3B, x, y, 464, 17, 0xCA1E1AB9, 0xCA3C38D7);
        menuDrawFilledFrame(0x3B, x, y + 19, 464, 104, 0xCA1E1AB9, 0xCA000000);
        edgeX = x + 461;
        listY = y + 20;
        menuDrawLine(0x3B, edgeX, listY, edgeX, y + 123, 0xCA1E1AB9, 0xCA1E1AB9);
        if (shopSellListKind == 5) {
            menuDrawFilledFrame(0x3B, x, y + 125, 464, 37, 0xE607084F, 0xCA3C38D7);
        } else {
            menuDrawFilledFrame(0x3B, x, y + 125, 464, 19, 0xE607084F, 0xCA3C38D7);
        }

        icon = menuGetItemIconId(fldLocation.mmpAnalyzeRecBuf[shopSellList.top + shopSellList.cursor]);
        sellHeader = shopGetPictureSlotGet(8);
        ownedHeader = shopGetPictureSlotGet(8);
        priceHeader = shopGetPictureSlotGet(8);
        topY = y + 2;
        drawCmdCreateSprite(0x76, 0x3A, -1, 134.0f, 64.0f, 48.0f, 16.0f, x + 296, topY);
        headerY = y + 1;
        drawCmdCreateSprite(ownedHeader, 0x3A, -1, 0.0f, 32.0f, 32.0f, 16.0f, x + 362, headerY);
        drawCmdCreateSprite(priceHeader, 0x3A, -1, 32.0f, 32.0f, 48.0f, 16.0f, x + 410, headerY);
        if (shopSellListKind != 5) {
            if (icon < 4) {
                goto drawDefaultHeader;
            }
            if (icon >= 7) {
                if ((u32)(icon - 13) < 3) {
                    drawCmdCreateSprite(0x76, 0x3A, -1, 16.0f, 96.0f, 32.0f, 16.0f, x + 67, headerY);
                    drawCmdCreateSprite(0x76, 0x3A, -1, 80.0f, 80.0f, 48.0f, 16.0f, x + 185, headerY);
                    drawCmdCreateSprite(0x76, 0x3A, -1, 96.0f, 80.0f, 32.0f, 16.0f, x + 249, headerY);
                } else {
                drawDefaultHeader:
                    drawCmdCreateSprite(0x76, 0x3A, -1, 0.0f, 80.0f, 32.0f, 16.0f, x + 67, headerY);
                    drawCmdCreateSprite(0x76, 0x3A, -1, 32.0f, 80.0f, 48.0f, 16.0f, x + 185, headerY);
                    drawCmdCreateSprite(0x76, 0x3A, -1, 192.0f, 16.0f, 32.0f, 16.0f, x + 249, topY);
                }
            } else {
                drawCmdCreateSprite(0x76, 0x3A, -1, 176.0f, 80.0f, 56.0f, 16.0f, x + 55, headerY);
                drawCmdCreateSprite(0x76, 0x3A, -1, 128.0f, 96.0f, 96.0f, 16.0f, x + 191, headerY);
            }
        } else {
            drawCmdCreateSprite(sellHeader, 0x3A, -1, 232.0f, 16.0f, 48.0f, 16.0f, x + 59, headerY);
        }

        count = shopSellList.count;
        if (count >= 7) {
            s32 step = 0x280000 / (count - 6);
            s32 offset = (step * (shopSellList.top - 1)) >> 16;
            if (shopSellList.top + shopSellList.cursor >= count) {
                menuDrawRect(0x3B, x + 462, y + 60, 2, 63, 0xFF1E2DEB, 0xFF1E2DEB, 0xFF1E2DEB, 0xFF1E2DEB);
            } else {
                menuDrawRect(0x3B, x + 462, y + offset + 20, 2, 64, 0xFF1E2DEB, 0xFF1E2DEB, 0xFF1E2DEB, 0xFF1E2DEB);
            }
        } else {
            menuDrawRect(0x3B, x + 462, listY, 2, 103, 0xFF1E2DEB, 0xFF1E2DEB, 0xFF1E2DEB, 0xFF1E2DEB);
        }

        textY = y + 23;
        priceBgY = y + 22;
        statLabelY = y + 20;
        for (row = 0; row != 6 && row < shopSellList.count; row++) {
            s16 item = fldLocation.mmpAnalyzeRecBuf[shopSellList.top + row];
            u32 rate = shopSellTotalFuncTable[shopSellListId][1] >> 8;
            s32 price = datGetItemRec(item)->price;
            s32 color;
            s32 hitsLimit = 0;
            shopSellStatNames_t statNames;
            itemRec_t *rec;
            f32 bgY;
            s32 arrowsX = x + 413;

            if (rate == 1) {
                price /= 2;
            } else if (rate == 0) {
                price = price * 3 / 4;
            } else if (rate == 2) {
                price /= 4;
            }
            color = (datGetItemRec(item)->flags & 4) ? 0xFF4B4B4B : -1;
            if ((u32)price + ((u32)sysGameWork.money + (u32)shopSellTotal) > 999999999U) {
                color = 0xFF4B4B4B;
                hitsLimit = 1;
            }

            if (shopSellList.cursor == row) {
                s32 cursorStyle = color == 0xFF4B4B4B ? 1 : 2;
                s32 panelY = y + shopSellList.cursor * 17;
                if (color == -1 || color == 0xFF105A2E) {
                    color = 0xFF27DF72;
                }
                menuDrawPanelBg(0x39, x + 3, panelY + 21, 456, 16, shopSellList.cursorBlink, cursorStyle);
                if (!hitsLimit) {
                    shopDrawListArrows(0x2B, arrowsX, panelY + 23, 0);
                }
            }
            menuDrawItemTypeIcon(item, 0x31, x + 5, textY - 2, color);
            statNames = shopSellTotalTable;
            rec = &datItemRecs[item & 0xFFF];
            icon = menuGetItemIconId(item);
            bgY = priceBgY;
            if (shopSellListKind != 5) {
                if (icon < 4) {
                    goto drawDefaultStat;
                }
                if (icon < 7) {
                    itemRec_t *params = &datItemRecs[item];
                    s32 posX = x + 197;
                    s32 i;
                    for (i = 0; i != 5; i++, posX += 19) {
                        s32 digit = (params->memberParam[i / 2] >> ((i % 2) * 4)) & 15;
                        if (digit != 0) {
                            menuDrawDigitsColor(digit, 0x31, posX, textY, color);
                        } else {
                            drawCmdCreateSprite(0x2D, 0x31, color, 112.0f, 0.0f, 8.0f, 12.0f, posX, bgY);
                        }
                    }
                } else if ((u32)(icon - 13) < 3) {
                    s32 stat = rec->statAdd2;
                    u32 mask;
                    s32 label;
                    menuDrawDigitsColor(stat < 999 ? stat : 999, 0x31, x + 213, textY, color);
                    mask = rec->memberMask >> 6;
                    if (mask == 1) {
                        label = 13;
                        goto drawMaskLabel;
                    }
                    if (mask != 2) {
                        drawCmdCreateSprite(0x2D, 0x31, color, 112.0f, 0.0f, 8.0f, 12.0f, x + 260, textY);
                    } else {
                        label = 14;
                    drawMaskLabel:
                        fontDrawStr(datGetName(21, label), x + 257, statLabelY, 14, 14, 0x31, color, -1, 1);
                    }
                } else {
                    s32 stat;
                drawDefaultStat:
                    stat = rec->statAdd0;
                    menuDrawDigitsColor(stat < 999 ? stat : 999, 0x31, x + 213, textY, color);
                    fontDrawStr(statNames.name[rec->index], x + 260, statLabelY + 1, 14, 14, 0x31, color, -1, 1);
                }
            }
            if (item != -1) {
                s32 owned = sysGetItemCount(item);
                if ((u32)(item - 76) < 638) {
                    owned += sysCountEquippedItem(item);
                }
                menuDrawAmount(owned, 0x31, x + 337, textY, color);
            }
            drawCmdCreateSprite(shopGetPictureSlotGet(0), 0x31, 0x24FFFFFF, 0.0f, 0.0f, 44.0f, 14.0f, arrowsX, bgY);
            if (!(datGetItemRec(item)->flags & 4)) {
                menuDrawAmount(price, 0x31, x + 409, textY, color);
                if (shopGetPendingItemCount(item) != 0 || color == 0xFF27DF72) {
                    drawCmdCreateSprite(0x2D, 0x31, 0xFF27DF72, 120.0f, 0.0f, 8.0f, 12.0f, x + 423, textY);
                    menuDrawAmount(shopGetPendingItemCount(item), 0x31, x + 450, textY, 0xFF27DF72);
                }
            } else {
                s32 posX = x + 397;
                s32 i = 6;
                do {
                    drawCmdCreateSprite(0x2D, 0x31, color, 112.0f, 0.0f, 8.0f, 12.0f, posX, textY);
                    posX -= 9;
                } while (--i != 0);
            }
            if (shopSellList.cursor == row) {
                fontDrawStr(datGetName(13, item & 0xFFF), x + 5, y + 127, 14, 14, 0x31, 0xCA07084F, -1, 0x41);
            }
            textY += 17;
            priceBgY += 17;
            statLabelY += 17;
        }
        if (shopSellState == 3) {
            menuUpdateCursorBlink(&shopSellCursorBlink);
        }
    }

    {
        s32 deltaIcon[] = { 18, 19, 20 };
        s32 previewColor[] = { 0xFF878787, 0xFF4CCEFF, 0xFF27E072, 0xFFB8B8B8, 0xFF2900FE };
        s16 item = fldLocation.mmpAnalyzeRecBuf[shopSellList.top + shopSellList.cursor];

        if (shopSellList.visible != 0 && shopSellListKind != 5 && shopSellState != 4 && shopSellTotalWork.memberCount != 0) {
            u32 i = 0;
            s32 *memberIndex = D_08D07814;
            do {
                u32 x, y;
                shopSellEquipSlots_t slots;
                s32 icon;
                u32 statType;
                sysGameRec_t *member;
                sysGameRec_t equip, before, after;
                s32 *slot;
                s16 oldStat, newStat;
                s32 difference;
                s32 delta, color;

                menuGetPartyStatusPos(i, &x, &y);
                slots = shopDrawSellInitB;
                icon = menuGetItemIconId(item);
                if (icon == 7 || icon == 9 || icon == 10 || icon == 8 || icon == 11 || icon == 12) {
                    statType = 0;
                } else if ((u32)(icon - 13) < 3 || icon == 4 || icon == 6) {
                    statType = 1;
                } else {
                    statType = 2;
                }
                member = &sysGameWork.member[*memberIndex];
                if (statType >= 2) {
                    goto notEquippable;
                }
                slot = slots.slot[statType];
                if (*slot != -1) {
                    if (item == member->equip[*slot]) {
                        goto alreadyEquipped;
                    }
                    for (++slot; *slot != -1; ++slot) {
                        if (item == member->equip[*slot]) {
                            goto alreadyEquipped;
                        }
                    }
                }
                if (member->equip[4] == item) {
                    goto alreadyEquipped;
                }
                if (sysPreviewMemberEquip(&equip, member, item) != 0) {
                    goto notEquippable;
                }
                stsPreviewPartyEquip(i, member->refreshMemberStatsCount, &before);
                if (statType == 0) {
                    oldStat = before.battleStats[0];
                } else {
                    oldStat = statType == 1 ? before.battleStats[1] : 0;
                }
                stsPreviewPartyEquip(i, item, &after);
                if (statType == 0) {
                    newStat = after.battleStats[0];
                } else {
                    newStat = statType == 1 ? after.battleStats[1] : 0;
                }
                difference = newStat - oldStat;
                delta = 1;
                if (difference != 0) {
                    delta = 2;
                    if (difference > 0) {
                        delta = 0;
                    }
                }
                menuDrawAmount(oldStat, 0x1C, x + 36, y + 24, -1);
                color = previewColor[2 + delta];
                menuDrawAmount(newStat, 0x1C, x + 76, y + 24, color);
                drawCmdCreateSprite(0x2D, 0x1C, color, deltaIcon[delta] * 8, 0.0f, 8.0f, 12.0f, (s32)(x + 36), (s32)(y + 24));
                continue;

            notEquippable:
                fontDrawEventStr(evtMesGetEntry(&shopMesTable, 13), x + 12, y + 22, 14, 14, 0x1C, previewColor[0], 0x1103, 4);
                continue;

            alreadyEquipped:
                fontDrawEventStr(evtMesGetEntry(&shopMesTable, 12), x + 18, y + 22, 14, 14, 0x1C, previewColor[1], 0x1103, 3);
            } while (++memberIndex, ++i < shopSellTotalWork.memberCount);
        }
    }
    menuDrawFacilityPartyStatus();
}
#else
INCLUDE_ASM(shopDrawSell);
#endif

INCLUDE_ASM(shopSellInput);
