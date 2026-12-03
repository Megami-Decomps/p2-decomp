#include "common.h"
#include "battle/btlCmdMenu.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "debug/dbgModelMenu.h"
#include "event/evtScript.h"
#include "facility/fclPersona.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldAutoMap.h"
#include "field/fldQuest.h"
#include "menu/menuCommon.h"
#include "menu/menuWin.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "shop/shopFee.h"
#include "shop/shopMain.h"
#include "sound/sndControl.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"

static inline s32 shopFeeIsFlagSet(u16 flag)
{
    return (sysGameWork.flags[flag >> 5] & (1U << (flag & 31))) != 0;
}

#ifdef NON_MATCHING
/* 6 of 51 words differ: 6 words: retail duplicates the update tail and the inner copy reuses the ==7 load (move v0,v1), ours reloads; Hex-Rays early-return form, local cur, cur set in both arms all worse (42-50) */
s32 shopFeeRunState(void)
{
    if (shopFeeCurState != shopFeeState) {
        s32 (*init)(void) = shopFeeStateTable[shopFeeState].init;

        shopFeeCurState = shopFeeState;
        init();
        if (shopFeeCurState == 7) {
            shopReturnToMenu();
            return (s32)sysCallbackRemove((void (*)())shopFeeRunDraw);
        }
    }
    return shopFeeStateTable[shopFeeCurState].update(0);
}
#else
INCLUDE_ASM(shopFeeRunState);
#endif

void shopFeeStateInitNopId0(void)
{
}

INCLUDE_ASM(shopFeeStartUpdate);

void shopFeeExitInit(void)
{
    shopFeeExitInitUnread[0] = 0;
}

INCLUDE_ASM(shopFeeExitUpdate);

void shopFeeStateInitNopId7(void)
{
}

INCLUDE_ASM(shopFeeInputInit);
INCLUDE_ASM(shopFeeInput);
INCLUDE_ASM(shopFeeInputMesInit);

#ifdef NON_MATCHING
/* 8 of 52 words differ: retest */
void shopFeeListMesUpdate(void)
{
    if ((shopFeeFlags & 4) == 0) {
        shopFeeMesWin = evtMesWinCreate((criFsBinderBindDirectoryWork_t *)evtMesGetEntry(&shopFeeMes, shopFeeMesId), 54, 200);
        shopFeeFlags |= 4;
    }
    if (sysPadCheckTrigger(0x4000)) {
        sndPlaySe(0, 1);
        evtMesClearChars();
        evtMesWinClose(shopFeeMesWin);
        menuMesBandClose(0);
        shopFeeState = 1;
        shopFeeInputValueD[0] = -1;
        shopFeeListScroll.anim = 0;
    }
}
#else
INCLUDE_ASM(shopFeeListMesUpdate);
#endif

INCLUDE_ASM(shopFeeStartDecide);
INCLUDE_ASM(shopFeeMain);
INCLUDE_ASM(shopFeeWaitDecide);
INCLUDE_ASM(shopFeeListInput);
INCLUDE_ASM(shopFeeInitList);
INCLUDE_ASM(shopFeeInit);

#ifdef NON_MATCHING
/* register scheduling and branch layout, plus float literal relocations (803 words differ; 817 vs 829 words) */
drawCmd_t *shopFeeDraw(void)
{
    char *labels[2] = { shopFeeDrawPtrB[0], shopFeeDrawPtrB[1] };
    char **label;
    menuMove_t *tabMove;
    s32 *enabled;
    s32 i, visible;
    s16 x, y;
    s16 listY;
    s32 listTop;
    s32 opacity;
    u32 panelAlpha, textAlpha;
    u32 outline, fill, highlight, white, dim;
    s16 count;
    s32 picture;
    const shopFeeInputFunc_t *rumor;

    if (shopFeeInputState != 3)
        drawButtonPrompt(20, 383, 6, 0);
    drawButtonPrompt(20, 431, 6, 1);
    tabMove = shopFeeListMoves;
    enabled = shopFeeEnabled;
    label = labels;
    i = 0;
    do {
        s16 tabX = tabMove->x >> 16;
        s16 tabY = tabMove->y >> 16;
        u32 color, alpha;
        s32 style;
        if (shopFeeInitFlagB != 0)
            opacity = 255 - (tabMove->alpha >> 16);
        else
            opacity = tabMove->alpha >> 16;
        alpha = ((u32)(opacity * 255) / 100) << 24;
        color = alpha | 0x27E072;
        style = 2;
        if (i != shopFeeCursor) {
            color = alpha | 0x1010D8;
            style = 3;
        }
        tabMove++;
        if (*enabled++ != 0) {
            color = alpha | 0xFFFFFF;
            style = 1;
            if (i != shopFeeCursor) {
                color = alpha | 0x4B4B4B;
                style = 4;
            }
        }
        i++;
        menuDrawFadeBox(32, tabX, tabY, 90, 16, opacity, shopFeeMenuScroll.anim, style);
        fontDrawStr(*label, tabX + 4, tabY, 14, 14, 31, color, -1, 16);
        label++;
    } while (i != 2);

    if (shopFeeMenuScrollPos == 0) {
        if (shopFeeInputState == 0) {
            s32 blink = shopFeeMenuScroll.anim;
            shopFeeMenuScroll.anim = blink < 0 ? 0 : blink;
            menuUpdateCursorBlink(&shopFeeMenuScroll.anim);
        }
    } else if (menuRunFlashSyncUpdate(&shopFeeMenuScroll, &shopFeeMenuScrollPos) == 0) {
        shopFeeMenuScroll.anim = -1;
        shopFeeMenuScrollPos = 0;
    }

    opacity = shopFeeMoves[0].alpha >> 16;
    y = shopFeeMoves[0].y >> 16;
    x = shopFeeMoves[0].x >> 16;
    panelAlpha = ((u32)(opacity * 229) / 100) << 24;
    textAlpha = ((u32)(opacity * 255) / 100) << 24;
    outline = panelAlpha | 0x1E1AB9;
    fill = panelAlpha | 0x3C38D7;
    highlight = textAlpha | 0x27E072;
    dim = textAlpha | 0x4B4B4B;
    white = textAlpha | 0xFFFFFF;
    menuDrawFrame(31, x, y, 369, 17, outline);
    menuDrawRect(32, x, y, 369, 17, fill, fill, fill, fill);
    listTop = y + 19;
    listY = listTop;
    picture = shopGetPictureSlotGet(8);
    drawCmdCreateSprite(picture, 30, panelAlpha | 0xFFFFFF, 88.0f, 48.0f, 56.0f, 18.0f, x + 158, y + 1);
    menuDrawFrame(31, x, listY, 369, 157, outline);
    menuDrawRect(32, x, listY, 369, 157, panelAlpha, panelAlpha, panelAlpha, panelAlpha);
    menuDrawLine(31, x + 366, listY + 1, x + 366, listY + 157, outline, outline);
    if (shopFeeCursor == 0)
        count = shopFeeInitSaveD;
    else
        count = shopFeeInitSaveC;
    shopSetCountArrowsDraw(32, x + 367, y + 20, 2, 156, shopFeeScrollCount - 1, shopFeeScrollPos, count - 1, 9, 255);

    visible = 0;
    if (shopFeeCursor == 0) {
        s32 index = 0;
        s32 unlocked = 0;
        do {
            s16 *record;
            s32 id;
            if (visible >= (s16)shopFeeInitSaveD)
                break;
            record = &fldLocation.mmpAnalyzeRecBuf[index + 1];
            id = *record;
            if (id != -1 && shopFeeIsFlagSet(shopFeeInputFuncTable[id].boughtFlag)) {
                unlocked++;
                if (unlocked >= shopFeeScrollCount) {
                    s32 rowY = listTop + visible * 17 + 2;
                    u32 color = white;
                    if (shopFeeScrollPos == visible && shopFeeInputState != 0 && shopFeeInputState != 4) {
                        shopFeeRecIndex = index + 1;
                        menuDrawPanelBg(30, x + 3, rowY, 361, 16, shopFeeFlash, 2);
                        color = highlight;
                    }
                    fontDrawEventStr(evtMesGetEntry(&shopFeeMesTable_2, shopFeeInputFuncTable[*record].index),
                                     x + 6, rowY, 14, 14, 29, color, 0x1103, 20);
                    visible++;
                }
            }
            index++;
        } while (visible < 9);
    } else {
        s32 selected = shopFeeScrollPos;
        s32 skipped = 0;
        s32 rowsY = y + 21;
        s32 highlightY = rowsY + selected * 17 + 1;
        s32 textX = x + 6;
        const shopFeeTable_t *entry = shopFeeTable;
        opacity = shopFeeMoves[0].alpha >> 16;
        textAlpha = ((u32)(opacity * 255) / 100) << 24;
        highlight = textAlpha | 0x27E072;
        white = textAlpha | 0xFFFFFF;
        do {
            if (entry->state < 0)
                break;
            if (shopFeeIsFlagSet(entry->flags[0]) && shopFeeIsFlagSet(entry->flags[1]) &&
                shopFeeIsFlagSet(entry->flags[2])) {
                if (skipped < shopFeeScrollCount - 1) {
                    skipped++;
                } else {
                    u32 color = white;
                    if (selected == visible && shopFeeInputState != 0) {
                        menuDrawPanelBg(30, x + 3, highlightY, 361, 17, shopFeeFlash, 2);
                        color = highlight;
                    }
                    fontDrawStr(datGetName(34, entry->state), textX, rowsY + visible * 17 + 1,
                                14, 14, 29, color, -1, 32);
                    visible++;
                }
            }
            entry++;
        } while (visible < 9);
    }
    if (shopFeeFlash >= 0)
        menuUpdateCursorBlink(&shopFeeFlash);
    if (visible == 0) {
        char *message;
        if (shopFeeCursor != 0)
            message = shopFeeMesNoDemonRumors;
        else
            message = shopFeeMesNoRumors;
        fontDrawStrCenter(message, x + 185, listY + 69, 14, 14, 29, dim, -1, 24);
    }

    opacity = shopFeeMoves[1].alpha >> 16;
    rumor = &shopFeeInputFuncTable[fldLocation.mmpAnalyzeRecBuf[shopFeeRecIndex]];
    y = shopFeeMoves[1].y >> 16;
    x = shopFeeMoves[1].x >> 16;
    panelAlpha = ((u32)(opacity * 229) / 100) << 24;
    textAlpha = ((u32)(opacity * 255) / 100) << 24;
    outline = panelAlpha | 0x1E1AB9;
    fill = panelAlpha | 0x3C38D7;
    dim = textAlpha | 0x4B4B4B;
    white = textAlpha | 0xFFFFFF;
    menuDrawFrame(31, x, y, 369, 17, outline);
    menuDrawRect(32, x, y, 369, 17, fill, fill, fill, fill);
    picture = shopGetPictureSlotGet(8);
    drawCmdCreateSprite(picture, 30, panelAlpha | 0xFFFFFF, 176.0f, 48.0f, 56.0f, 18.0f, x + 157, y + 1);
    listY = y + 19;
    menuDrawFrame(31, x, listY, 369, 36, outline);
    menuDrawRect(32, x, listY, 369, 36, panelAlpha, panelAlpha, panelAlpha, panelAlpha);
    if (shopFeeCursor != 0) {
        if (shopFeeInputState != 0 && shopFeeInputState != 4) {
            const shopFeeTable_t *entry = shopFeeTable;
            s32 skip = shopFeeScrollCount - 1;
            s32 selected = shopFeeScrollPos;
            s32 unlocked = 0;
            s32 row = 0;
            while (entry->state >= 0) {
                if (shopFeeIsFlagSet(entry->flags[0]) && shopFeeIsFlagSet(entry->flags[1]) &&
                    shopFeeIsFlagSet(entry->flags[2])) {
                    if (unlocked < skip) {
                        unlocked++;
                    } else if (row == selected) {
                        fontDrawStrCenter(datGetName(35, entry->state), x + 178, listY + 11,
                                          14, 14, 29, white, -1, 32);
                        break;
                    } else {
                        row++;
                    }
                }
                entry++;
            }
        } else {
            goto draw_empty;
        }
    } else if (shopFeeInputState != 0 && shopFeeInputState != 4) {
        for (i = 0; i != rumor->count; i++) {
            if (shopFeeIsFlagSet(rumor->showFlags[i]) &&
                (!shopFeeIsFlagSet(rumor->boughtFlag) || shopFeeIsFlagSet(rumor->enableFlags[i]))) {
                shopFeeDrawDraw(evtMesGetEntry(&shopFeeMesTable_1, rumor->titleMes[i]),
                               x + 178, y + 30, 14, 14, 29, white, 0x1103, 25);
                shopFeeDrawValueD = i;
                break;
            }
        }
    } else {
draw_empty:
        fontDrawStrCenter(drawCenterTable, x + 185, listY + 11, 14, 14, 29, dim, -1, 8);
    }
    if ((u32)(shopFeeInputState - 2) < 2) {
        u32 overlay = (u32)shopFeeInputCount[0] << 24;
        return menuDrawRect(28, 0, 0, 480, 272, overlay, overlay, overlay, overlay);
    }
    return NULL;
}
#else
INCLUDE_ASM(shopFeeDraw);
#endif

INCLUDE_ASM(shopFeeRunInit);
INCLUDE_ASM(shopFeeInputMesUpdate);
INCLUDE_ASM(shopFeeListMesInit);

#ifdef NON_MATCHING
/* float literal pools, control flow and register allocation (861 words differ) */
drawCmd_t *shopFeeRunDraw(void)
{
    u32 overlay;
    s32 state = shopFeeState;
    if (state == 1 || state == 5) {
        s16 id;
        drawButtonPrompt(0x14, 383, 6, 0);
        drawButtonPrompt(0x14, 431, 6, 1);
        id = fldLocation.mmpAnalyzeRecBuf[shopFeeStartUpdateValueB + shopFeeStartUpdateSaveB];
        if (shopFeeIsFlagSet(shopFeeInputFuncTable[id].boughtFlag)) {
            drawButtonPrompt(0x14, 335, 6, 27);
            goto drawChoices;
        }
    } else if (state == 2) {
        drawButtonPrompt(0x14, 335, 6, 27);
        drawButtonPrompt(0x14, 383, 6, 0);
        goto drawCancel;
    } else if ((u32)(state - 3) < 2) {
    drawCancel:
        drawButtonPrompt(0x14, 431, 6, 1);
    }
    if (shopFeeState == 5) {
        s32 x = shopFeeInputMoveWork.x >> 16;
        s32 y = shopFeeInputMoveWork.y >> 16;
        s32 alpha = shopFeeInputMoveWork.alpha >> 16;
        u32 fill = (u32)(alpha * 178 / 100) << 24;
        u32 textAlpha = (u32)(alpha * 255 / 100) << 24;
        u32 outline = fill | 0x1E1AB9;
        u32 labelColor = textAlpha | 0x878787;
        u32 textColor = textAlpha | 0x3C38D7;
        u32 colors[2] = { fill, fill | 0x07085D };
        s16 id = fldLocation.mmpAnalyzeRecBuf[shopFeeStartUpdateSaveB + shopFeeStartUpdateValueB];
        const shopFeeInputFunc_t *rumor = &shopFeeInputFuncTable[id];
        u16 rowY;
        s32 row;
        s16 dividerY;
        s16 labelX;

        menuDrawFrame(0x3B, x, y, 291, 70, outline);
        dividerY = y + 35;
        menuDrawLine(0x3B, x, dividerY, x + 291, dividerY, outline, outline);
        rowY = y;
        for (row = 0; row != 4; row++, rowY += 17) {
            u32 color = colors[row % 2];
            menuDrawRect(0x3C, x + 1, rowY + 1 + (row >= 2), 290, 17, color, color, color, color);
        }
        labelX = x + 6;
        fontDrawStr(shopFeeRunRumorTypeLabel, labelX, y + 2, 14, 14, 0x32, labelColor, -1, 5);
        fontDrawStr(shopFeeRunRumorTextLabel, labelX, y + 37, 14, 14, 0x32, labelColor, -1, 5);
        fontDrawEventStr(evtMesGetEntry(&shopFeeMesTable_2, rumor->index), x + 6, y + 19, 14, 14, 0x32, textColor, 0x1103, 20);
        fontDrawEventStr(evtMesGetEntry(&shopFeeMesTable_1, rumor->titleMes[shopFeeRunMesIndex]),
                         x + 6, y + 54, 14, 14, 0x32, textColor, 0x1103, 20);
    }

drawChoices:
    state = shopFeeState;
    if ((u32)(state - 1) < 4) {
        s16 id = fldLocation.mmpAnalyzeRecBuf[shopFeeStartUpdateSaveB + shopFeeStartUpdateValueB];
        s32 y = shopFeeListMove.y >> 16;
        s32 x = shopFeeListMove.x >> 16;
        const shopFeeInputFunc_t *rumor = &shopFeeInputFuncTable[id];
        s32 heading = shopGetPictureSlotGet(8);
        s16 frameY = y + 19;
        s16 right = x + 370;
        u16 lineY;
        s32 i, visibleRow;
        s32 rowY;

        menuDrawFilledFrame(0x3B, x, y, 369, 17, 0xCA1E1AB9, 0xCA3C38D7);
        menuDrawFrame(0x3A, x, frameY, 369, 87, 0xCA1E1AB9);
        menuDrawRect(0x3B, x, frameY, 369, 87, 0xCA000000, 0xCA000000, 0xCA000000, 0xCA000000);
        for (i = 0, lineY = y + 37; i != 4; i++, lineY += 17) {
            menuDrawLine(0x10, x, lineY, right, lineY, 0x441D1AA9, 0x441D1AA9);
        }
        drawCmdCreateSprite(heading, 0x3A, -1, 176.0f, 48.0f, 56.0f, 18.0f, (f32)(x + 157), (f32)(y + 1));
        rowY = y;
        visibleRow = 0;
        i = 0;
        if (rumor->count != 0) {
            s32 count = rumor->count;
            do {
                if (shopFeeIsFlagSet(rumor->showFlags[i])) {
                    u32 color = -1;
                    if (shopFeeIsFlagSet(rumor->boughtFlag) && !shopFeeIsFlagSet(rumor->enableFlags[i])) {
                        color = 0xFF4B4B4B;
                    }
                    if ((u32)(shopFeeState - 2) < 2) {
                        if (color == (u32)-1) {
                            if (visibleRow == shopFeeInputCursor) {
                                menuDrawPanelBg(0x39, x + 3, rowY + 21, 364, 16, shopFeeInputValueC.anim, 2);
                                color = 0xFF27E072;
                                shopFeeRunMesIndex = i;
                            }
                        }
                    }
                    fontDrawEventStr(evtMesGetEntry(&shopFeeMesTable_1, rumor->titleMes[i]),
                                     x + 6, rowY + 21, 14, 14, 0x31, color, 0x1103, 20);
                    rowY += 17;
                    visibleRow++;
                    count = rumor->count;
                }
            } while (++i < count);
        }
        if (shopFeeState == 2) {
            if (shopFeeInputValueC.anim >= 0) {
                menuUpdateCursorBlink(&shopFeeInputValueC.anim);
            } else {
                shopFeeInputValueC.anim = 0;
                menuUpdateCursorBlink(&shopFeeInputValueC.anim);
            }
        }
        if (shopFeeListScrollPos != 0 && menuRunFlashSyncUpdate(&shopFeeListScroll, &shopFeeListScrollPos) == 0) {
            shopFeeListScroll.anim = -1;
            shopFeeListScrollPos = 0;
        }
    }

    if ((u32)(shopFeeState - 1) < 4) {
        s32 y = shopFeeMoveWork.y >> 16;
        s32 x = shopFeeMoveWork.x >> 16;
        s32 headingA = shopGetPictureSlotGet(8);
        s32 headingB = shopGetPictureSlotGet(8);
        s16 frameY = y + 19;
        s32 boughtIcon = shopGetPictureSlotGet(4);
        s32 priceIcon = shopGetPictureSlotGet(0);
        s16 dividerX;
        s32 row, rowY;
        f32 headingY;
        f32 headingV = 48.0f;
        f32 headingHeight = 16.0f;

        menuDrawFilledFrame(0x3B, x, y, 369, 17, 0xCA1E1AB9, 0xCA3C38D7);
        menuDrawFrame(0x3A, x, frameY, 369, 104, 0xCA1E1AB9);
        dividerX = x + 366;
        menuDrawLine(0x3A, dividerX, y + 20, dividerX, y + 123, 0xCA1E1AB9, 0xCA1E1AB9);
        menuDrawRect(0x3B, x, frameY, 369, 104, 0xCA000000, 0xCA000000, 0xCA000000, 0xCA000000);
        headingY = (f32)(y + 1);
        drawCmdCreateSprite(headingA, 0x3A, -1, 88.0f, headingV, 56.0f, headingHeight, (f32)(x + 118), headingY);
        drawCmdCreateSprite(headingB, 0x3A, -1, 144.0f, headingV, 32.0f, headingHeight, (f32)(x + 312), headingY);
        shopSetCountArrowsDraw(0x3B, x + 367, y + 20, 2, 103, shopFeeStartUpdateValueB - 1,
                               shopFeeStartUpdateSaveB, shopFeeListCursor - 1, 6, 255);
        rowY = y + 21;
        for (row = 0; row != 6; row++, rowY += 17) {
            s16 id = fldLocation.mmpAnalyzeRecBuf[shopFeeStartUpdateValueB + row];
            const shopFeeInputFunc_t *rumor;
            u32 color;
            s32 style = 1;
            s32 bought;
            if (id == -1) {
                break;
            }
            rumor = &shopFeeInputFuncTable[id];
            if (shopFeeIsFlagSet(rumor->boughtFlag)) {
                color = 0xFF4B4B4B;
            } else {
                color = -1;
                if (shopFeeStartUpdateSaveB == row) {
                    color = 0xFF27E072;
                    style = 2;
                }
            }
            fontDrawEventStr(evtMesGetEntry(&shopFeeMesTable_2, rumor->index),
                             x + 6, rowY, 14, 14, 0x31, color, 0x1103, 20);
            bought = shopFeeIsFlagSet(rumor->boughtFlag);
            if (shopFeeStartUpdateSaveB == row) {
                menuDrawPanelBg(0x39, x + 3, rowY, 361, 16, shopFeeListScroll.anim, style);
            }
            if (bought) {
                drawCmdCreateSprite(boughtIcon, 0x31, -1, 0.0f, 0.0f, 46.0f, 16.0f, (f32)(x + 305), (f32)rowY);
                continue;
            }
            if (shopFeeStartUpdateSaveB != row) {
                drawCmdCreateSprite(priceIcon, 0x31, 0x24FFFFFF, 0.0f, 0.0f, 44.0f, 14.0f, (f32)(x + 306), (f32)(rowY + 1));
            }
        }
        if (shopFeeState == 1) {
            if (shopFeeListScroll.anim >= 0) {
                menuUpdateCursorBlink(&shopFeeListScroll.anim);
            } else {
                shopFeeListScroll.anim = 0;
                menuUpdateCursorBlink(&shopFeeListScroll.anim);
            }
        }
    }

    if (shopFeeInputValueD[0] < 0) {
        shopFeeInputValueD[1] -= 15;
        if (shopFeeInputValueD[1] < 0) {
            shopFeeInputValueD[0] = 0;
            shopFeeInputValueD[1] = 0;
        }
    } else if (shopFeeInputValueD[0] > 0) {
        shopFeeInputValueD[1] += 15;
        if (shopFeeInputValueD[1] > 128) {
            shopFeeInputValueD[1] = 128;
            shopFeeInputValueD[0] = 0;
        }
    }
    overlay = (u32)(u8)shopFeeInputValueD[1] << 24;
    return menuDrawRect(0x1C, 0, 0, 480, 272, overlay, overlay, overlay, overlay);
}
#else
INCLUDE_ASM(shopFeeRunDraw);
#endif

INCLUDE_ASM(shopClearMoneyWinText);

void shopSetPurposeHelp(void)
{
    menuMoneyWinSetText(shopPurposeHelp);
}

void shopSetTopicHelp(void)
{
    menuMoneyWinSetText(shopTopicHelp);
}

void shopSetTopicSelectHelp(void)
{
    menuMoneyWinSetText(shopTopicSelectHelp);
}

void shopSetSellTypeHelp(void)
{
    menuMoneyWinSetText(shopSellInputTextTable);
}

void shopSetRedeemTypeHelp(void)
{
    menuMoneyWinSetText(shopRedeemTypeHelp);
}

INCLUDE_ASM(shopSetCheckoutLabel);

void shopSetMoneyWinBuyText(void)
{
    menuMoneyWinSetText(qstBuyInputTable);
}
