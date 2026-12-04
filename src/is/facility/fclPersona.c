#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "debug/dbgHit.h"
#include "debug/dbgModelMenu.h"
#include "dungeon/cmbMap.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcStagnantAir.h"
#include "effect/efcSummonGuards.h"
#include "event/evtScript.h"
#include "facility/fclPersona.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldAutoMap.h"
#include "field/fldQuest.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/menuItem.h"
#include "menu/menuPartyStatus.h"
#include "menu/menuWin.h"
#include "menu/mmpAnalyzeMember.h"
#include "movie/movPlayer.h"
#include "quest/qstDraw.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "section/sceStub_text.h"
#include "shop/shopFee.h"
#include "shop/shopMain.h"
#include "shop/shopSell.h"
#include "sound/sndControl.h"
#include "status/stsStatus.h"
#include "system/sysMain.h"

static inline __attribute__((always_inline)) void qstWaitForNpcClose(void)
{
    shopSetAltPicMode(0);
    evtMesBoxClose();
    while (qstSetNpcFlagGet() != 0) {
        sysWaitFrame(0);
    }
}
static inline __attribute__((always_inline)) qstListMove_t *qstFindFreeShopEntry(s32 *index)
{
    s32 slot;
    s32 i;
    qstListMove_t *entry;

    for (slot = 0; slot < 53; slot++) {
        if (qstListIndex[slot] == -1) {
            break;
        }
    }
    if (slot == 53) {
        slot = 0;
    }
    i = 0;
    entry = qstQuests;
    do {
        qstListMove_t *candidate = entry++;
        if (candidate->title == NULL) {
            qstListIndex[slot] = i;
            if (index != NULL) {
                *index = i;
            }
            return candidate;
        }
        i++;
    } while (i != 53);
    if (index != NULL) {
        *index = -1;
    }
    return NULL;
}
static inline __attribute__((always_inline)) void qstReadShopEntry(
    qstListMove_t *entry, qstShopLoadUpdateWork_t *work, ttlQuestNetLoadDataWork_t *file)
{
    saveGetSlotProc(work, file);
    entry->title = sysMemZalloc(work->titleSize);
    entry->author = sysMemZalloc(work->authorSize);
    entry->desc = sysMemZalloc(work->descSize);
    work->title = entry->title;
    work->author = entry->author;
    work->desc = entry->desc;
    qstShopLoadUpdateProc(work, file);
}
static inline __attribute__((always_inline)) void qstFreeShopFiles(void)
{
    s32 i;
    for (i = 0; i < 53; i++) {
        if (qstFiles[i] != NULL) {
            sysMemFree(qstFiles[i]);
            qstFiles[i] = NULL;
            qstFileSizes[i].size = 0;
        }
    }
    qstFileCount = 0;
}

s32 fclPersonaMutateEffectGetParam(fclMutateEffectGetParamWorkB_t *a1, fclMutateEffectGetParamWork_t *a2)
{
    switch (a1->entryId) {
    case 1:
        a2->distSq = (fclPersonaMutateEffectMainValueB[1] << 16) | (u16)fclPersonaMutateEffectMainValueB[0];
        break;
    case 2:
        a2->distSq = (fclPersonaMutateEffectMainFlagB[1] << 16) | (u16)fclPersonaMutateEffectMainFlagB[0];
        break;
    }
    return 0;
}

INCLUDE_DATA(lit_F80_08c12fac);
INCLUDE_DATA(lit_F120_08c12fb0);

INCLUDE_ASM(fclPersonaMutateEffectDrawPoints);
INCLUDE_ASM(fclPersonaMutateEffectDrawModel);
INCLUDE_ASM(fclPersonaMutateEffectLoadMesWin);
INCLUDE_DATA(fclPersonaMutateEffectSprData);
INCLUDE_DATA(fclPersonaMutateEffectPictureSlot);

INCLUDE_ASM(fclPersonaMutateEffectLoadDone);
INCLUDE_ASM(fclPersonaMutateEffectDrawLoad);
INCLUDE_ASM(fclPersonaMutateEffectDrawLoadB);
INCLUDE_ASM(fclPersonaMutateEffectDraw);

void fclPersonaMutateEffectStateInitNopId0(s32 a1)
{
}

INCLUDE_ASM(fclPersonaMutateEffectClearPersona);
INCLUDE_ASM(fclPersonaMutateEffectGotoResetAnime);
INCLUDE_ASM(fclPersonaMutateEffectEnd);
INCLUDE_ASM(fclPersonaMutateEffectLoadPicture);
INCLUDE_DATA(fclPersonaMutateEffectFadeInSpriteValueC);
INCLUDE_DATA(fclPersonaMutateEffectFadeInSpriteValueD);

INCLUDE_ASM(fclPersonaMutateEffectFadeInSprite);
INCLUDE_ASM(fclPersonaMutateEffectStartMes);
INCLUDE_ASM(fclPersonaMutateEffectFadeOut);
INCLUDE_ASM(fclPersonaMutateEffectStartAnime);
INCLUDE_ASM(fclPersonaMutateEffectResetAnime);

#ifdef NON_MATCHING
/* 14 of 13 words differ: retest */
s64 *fclPersonaMutateEffectResetFade(void)
{
    fclPersonaMutateEffectFade1.flag = 1;
    fclPersonaMutateEffectFade1.frames = 64;
    fclPersonaMutateEffectFade1.personaMutateEffectAlphaDown = (s32 *)fclPersonaMutateEffectAlphaDown;
    fclPersonaMutateEffectFadeOutFlag = 0;
    fclPersonaMutateEffectFade1.count = 0;
    return (s64 *)fclPersonaMutateEffectAlphaDown;
}
#else
INCLUDE_ASM(fclPersonaMutateEffectResetFade);
#endif

INCLUDE_ASM(fclPersonaMutateEffectWaitLoad);
INCLUDE_ASM(fclPersonaMutateEffectWaitInput);
INCLUDE_ASM(fclPersonaMutateEffectWaitMes);
INCLUDE_DATA(fclPersonaMutateEffectInitValueH);
INCLUDE_DATA(fclPersonaMutateEffectSprId);
INCLUDE_DATA(D_08D17508);

INCLUDE_ASM(fclPersonaMutateEffectInit);
INCLUDE_DATA(fclPersonaMutateEffectStateTable);
INCLUDE_DATA(fclPersonaMutateEffectPictureId);
INCLUDE_DATA(fclPersonaMutateEffectAlphaUp);
INCLUDE_DATA(fclPersonaMutateEffectAlphaBase);
INCLUDE_DATA(fclPersonaMutateEffectAlphaDown);
INCLUDE_DATA(fclPersonaMutateEffectBnpLoad);
INCLUDE_DATA(D_08CADDB4);
INCLUDE_DATA(fclMutateEffectFiles);
INCLUDE_DATA(fclMutateEffectBnpIds);
INCLUDE_DATA(fclPersonaMutateEffectPoints);
INCLUDE_DATA(lit_JtblPersonaMutateEffectMain_08c021ac);

INCLUDE_ASM(fclPersonaMutateEffectMain);
INCLUDE_ASM(fclPersonaMutateEffectInitModel);
INCLUDE_ASM(fclPersonaMutateEffectWaitModel);
INCLUDE_DATA(fclPersonaMutateEffectCurFade);
INCLUDE_DATA(fclPersonaMutateEffectInitFlagD);
INCLUDE_DATA(fclPersonaMutateEffectMesWin);
INCLUDE_DATA(fclPersonaMutateEffectMesWinBuf);
INCLUDE_DATA(D_08D1751C);
INCLUDE_DATA(fclPersonaMutateEffectModelParamPtr);
INCLUDE_DATA(fclPersonaMutateEffectDrawModelFlagB);
INCLUDE_DATA(fclPersonaMutateEffectInitBuf);
INCLUDE_DATA(fclPersonaMutateEffectFade0);
INCLUDE_DATA(fclPersonaMutateEffectFade1);
INCLUDE_DATA(fclPersonaMutateEffectModelObj);
INCLUDE_DATA(D_08D17971);
INCLUDE_DATA(fclPersonaMutateEffectBuf);
INCLUDE_DATA(fclPersonaMutateEffectFileBuf);
INCLUDE_DATA(fclPersonaMutateEffectEntryBuf);
INCLUDE_DATA(fclPersonaMutateEffectFadeOutFlag);
INCLUDE_DATA(fclPersonaMutateEffectWhiteDone);
INCLUDE_DATA(fclPersonaMutateEffectPersonas);
INCLUDE_DATA(fclPersonaMutateEffectFrameCount);
INCLUDE_DATA(fclPersonaMutateEffectFadeOutFlagE);
INCLUDE_DATA(fclPersonaMutateEffectDoneMask);
INCLUDE_DATA(fclPersonaMutateEffectStepMask);
INCLUDE_DATA(fclPersonaMutateEffectNextState);
INCLUDE_DATA(fclPersonaMutateEffectState);
INCLUDE_DATA(fclPersonaMutateEffectEndUnread);
INCLUDE_DATA(fclPersonaMutateEffectMainFlagB);
INCLUDE_DATA(fclPersonaMutateEffectMainValueB);

INCLUDE_ASM(fclPersonaMutateEffectShowSprite);

INCLUDE_DATA(lit_F136_08c12fb4);
INCLUDE_DATA(lit_F32_08c12fb8);
INCLUDE_DATA(lit_F56_08c12fbc);
INCLUDE_DATA(lit_F16_08c12fc0);
INCLUDE_DATA(lit_F224_08c12fc4);
INCLUDE_DATA(lit_F48_08c12fc8);
INCLUDE_DATA(lit_F152_08c12fcc);

#ifdef NON_MATCHING
/* register/stack allocation and branch scheduling, plus float pool relocations (576 words differ; size 626 vs 627) */
void cdsDraw(void)
{
    struct {
        s32 picture;
        s32 u;
        s32 v;
        s32 width;
        s32 height;
    } tabs[5], *tab;
    s32 tabPicture0, tabPicture1, tabPicture2, tabPicture3, tabPicture4;
    s32 titlePicture, ownedPicture, pricePicture;
    s32 *hidden;
    menuMove_t *move;
    s32 i;
    s32 x, y;
    s16 frameX, frameY;
    s32 opacity, state;
    s32 rowY, amountBaseY;
    s16 dividerX, dividerY;
    f32 titleY;
    u32 alpha, panelAlpha;
    u32 white, selected, gray, helpColor, dividerColor, frameColor, edgeColor;
    s32 hideCursor;

    if ((u32)cdsBuyInputState < 4) {
        drawButtonPrompt(0x14, 383, 6, 0);
        drawButtonPrompt(0x14, 431, 6, 1);
    }
    tabPicture0 = shopGetPictureSlotGet(2);
    tabPicture1 = shopGetPictureSlotGet(2);
    tabPicture2 = shopGetPictureSlotGet(2);
    tabPicture3 = shopGetPictureSlotGet(2);
    tabPicture4 = shopGetPictureSlotGet(2);
    tabs[0].picture = tabPicture0;
    tabs[0].u = 0;
    tabs[0].v = 0;
    tabs[0].width = 48;
    tabs[0].height = 16;
    tabs[1].picture = tabPicture1;
    tabs[1].u = 0;
    tabs[1].v = 16;
    tabs[1].width = 72;
    tabs[1].height = 16;
    tabs[2].picture = tabPicture2;
    tabs[2].u = 0;
    tabs[2].v = 32;
    tabs[2].width = 48;
    tabs[2].height = 16;
    tabs[3].picture = tabPicture3;
    tabs[3].u = 0;
    tabs[3].v = 48;
    tabs[3].width = 64;
    tabs[3].height = 16;
    tabs[4].picture = tabPicture4;
    tabs[4].u = 0;
    tabs[4].v = 64;
    tabs[4].width = 56;
    tabs[4].height = 16;
    tab = tabs;
    hidden = cdsWidgets;
    move = cdsBuyInputMoveBuf;
    i = 0;
    do {
        if (*hidden == 0) {
            s16 tabX = move->x >> 16;
            s16 tabY = move->y >> 16;
            s32 tabOpacity, mode, blink;
            u32 tabAlpha, color;

            if (cdsClosingFlag != 0) {
                tabOpacity = 100 - (move->alpha >> 16);
                tabAlpha = (u32)(tabOpacity * 255 / 100) << 24;
                blink = cdsDrawValueB.anim;
                color = tabAlpha | 0x1010D8;
                mode = 3;
                if (cdsBuyInputStrIndex == i) {
                    goto selectedTab;
                }
            } else {
                tabOpacity = move->alpha >> 16;
                tabAlpha = (u32)(tabOpacity * 255 / 100) << 24;
                blink = cdsDrawValueB.anim;
                color = tabAlpha | 0x1010D8;
                mode = 3;
                if (cdsBuyInputStrIndex == i) {
selectedTab:
                    color = tabAlpha | 0x27E072;
                    mode = 2;
                }
            }
            menuDrawFadeBox(0x20, tabX, tabY, 90, 16, tabOpacity, blink, mode);
            drawCmdCreateSprite(tab->picture, 0x20, color, tab->u, tab->v, tab->width, tab->height, tabX + 1, tabY);
        }
        i++;
        hidden++;
        tab++;
        move++;
    } while (i != 5);

    if (cdsBuyInputState == 2) {
        s32 blink = cdsDrawValueB.anim;
        cdsDrawValueB.anim = blink < 0 ? 0 : blink;
        menuUpdateCursorBlink(&cdsDrawValueB.anim);
    }
    if (cdsDrawFlagD != 0 && menuRunFlashSyncUpdate(&cdsDrawValueB, &cdsDrawFlagD) == 0) {
        cdsDrawValueB.anim = -1;
        cdsDrawFlagD = 0;
    }

    x = cdsWinMove.x >> 16;
    y = cdsWinMove.y >> 16;
    if (cdsClosingFlag != 0) {
        opacity = 100 - (cdsWinMove.alpha >> 16);
    } else {
        opacity = cdsWinMove.alpha >> 16;
    }
    panelAlpha = (u32)(opacity * 229 / 100) << 24;
    alpha = (u32)(opacity * 255 / 100) << 24;
    white = alpha | 0xFFFFFF;
    helpColor = panelAlpha | 0x07084F;
    dividerColor = alpha | 0x1E2DEB;
    state = cdsBuyInputState;
    hideCursor = ((u32)state - 1 < 2) | (state == 4);
    selected = alpha | 0x27E072;
    frameColor = panelAlpha | 0x1E1AB9;
    gray = alpha | 0x4B4B4B;
    titlePicture = shopGetPictureSlotGet(8);
    ownedPicture = shopGetPictureSlotGet(8);
    frameY = y;
    edgeColor = panelAlpha | 0x3C38D7;
    frameX = x;
    pricePicture = shopGetPictureSlotGet(8);

    menuDrawFilledFrame(0x20, frameX, frameY, 347, 17, frameColor, edgeColor);
    menuDrawFilledFrame(0x20, frameX, frameY + 19, 347, 104, frameColor, panelAlpha);
    menuDrawFilledFrame(0x20, frameX, frameY + 125, 347, 19, helpColor, edgeColor);
    dividerY = frameY + 20;
    dividerX = frameX + 344;
    menuDrawLine(0x20, dividerX, dividerY, dividerX, frameY + 123, frameColor, frameColor);
    titleY = y + 1;
    drawCmdCreateSprite(titlePicture, 0x20, white, 136.0f, 32.0f, 56.0f, 16.0f, x + 56, titleY);
    drawCmdCreateSprite(ownedPicture, 0x20, white, 224.0f, 0.0f, 48.0f, 16.0f, x + 227, titleY);
    drawCmdCreateSprite(pricePicture, 0x20, white, 152.0f, 16.0f, 32.0f, 16.0f, x + 305, titleY);
    menuDrawRect(0x20, frameX + 345, dividerY, 2, 103, dividerColor, dividerColor, dividerColor, dividerColor);

    if (cdsBuyInputPressCount > 0) {
        i = 0;
        rowY = y + 21;
        amountBaseY = y;
        do {
            s16 genre = cdsBuyInputStrIndex;
            cdsStockTableRecPRecView_t *stock = cdsStockTable[genre];
            u16 row = i;
            s16 ownedFlag = stock[(s16)row].ownedFlag;
            cdsStockTableRecPRecView_t *entry = stock + i;
            s16 price = entry->price;
            s32 owned = (sysGameWork.flags[ownedFlag / 32] & (1u << (ownedFlag & 31))) != 0;
            s16 item = entry->itemId;
            s16 availability;
            u32 color;
            s32 panelMode, amountY;

            if (row == 4 && genre == 3) {
                owned = (sysGameWork.flags[0x1A] & 0x2000) ? owned : 2;
            }
            availability = owned;
            if (availability != 2) {
                color = gray;
                if (sysGameWork.money >= price) {
                    color = white;
                    panelMode = 2;
                    if (availability == 1) {
                        color = gray;
                        goto inactive;
                    }
                } else {
inactive:
                    panelMode = 1;
                }
                if (hideCursor == 0) {
                    if (i == cdsBuyInputPressFlag) {
                        menuDrawPanelBg(0x1F, x + 3, rowY, 339, 16, cdsBuyInputCursorBlink.anim, panelMode);
                        color = color == 0xFFFFFFFF ? selected : color;
                    }
                }
                if (cdsBuyInputOptEnabled[cdsBuyInputStrIndex] != 0) {
                    if (cdsBuyInputStrIndex != 3 || i != 4) {
                        shopDrawBlinkSprite(0x1C, x + 7, rowY);
                    }
                }
                if (i == 4 && cdsBuyInputStrIndex == 3 && cdsInitFlagE != 0) {
                    shopDrawBlinkSprite(0x1C, x + 7, y + 89);
                }
                menuDrawItemTypeIcon(item, 0x1E, x + 5, rowY, color);
                amountY = amountBaseY + 23;
                menuDrawAmount(availability == 1, 0x1E, x + 267, amountY, color);
                menuDrawAmount(price, 0x1E, x + 338, amountY, color);
            }
            i++;
            rowY += 17;
            amountBaseY += 17;
        } while (i < cdsBuyInputPressCount);
    }
    fontDrawStr(cdsStockStrTable[cdsBuyInputStrIndex], frameX + 5, frameY + 127, 14, 14, 0x1E, helpColor, -1, 0x20);
    if (cdsBuyInputState == 3) {
        s32 blink = cdsBuyInputCursorBlink.anim;
        cdsBuyInputCursorBlink.anim = blink < 0 ? 0 : blink;
        menuUpdateCursorBlink(&cdsBuyInputCursorBlink.anim);
    }
    if (cdsDrawFlagC[0] != 0 && menuRunFlashSyncUpdate(&cdsBuyInputCursorBlink, cdsDrawFlagC) == 0) {
        cdsBuyInputCursorBlink.anim = -1;
        cdsDrawFlagC[0] = 0;
    }
    if (cdsFlags & 4) {
        s32 direction = shopDrawOneTimeListValueB[0];
        u32 color;
        if (direction < 0) {
            shopDrawOneTimeListCountB.count -= 15;
            if (shopDrawOneTimeListCountB.count < 0) {
                shopDrawOneTimeListValueB[0] = 0;
                shopDrawOneTimeListCountB.count = 0;
            }
        } else if (direction > 0) {
            shopDrawOneTimeListCountB.count += 15;
            if (shopDrawOneTimeListCountB.count > 128) {
                shopDrawOneTimeListCountB.count = 128;
                shopDrawOneTimeListValueB[0] = 0;
            }
        }
        color = (u32)(u8)shopDrawOneTimeListCountB.count << 24;
        menuDrawRect(0x1C, 0, 0, 480, 272, color, color, color, color);
    }
}
#else
INCLUDE_ASM(cdsDraw);
#endif

INCLUDE_DATA(cdsStateTable);

INCLUDE_ASM(cdsMain);

void cdsStateInitNopId0(void)
{
}

void cdsStateTableSetId0(void)
{
    cdsBuyInputState = 1;
}

void cdsExitInit(void)
{
}

void cdsExitUpdate(void)
{
    cdsBuyInputState = 7;
    menuSetMoneyDelta(0);
}

void cdsEndInit(void)
{
}

void cdsStateInitNopId1(void)
{
}

INCLUDE_ASM(cdsOpenUpdate);
INCLUDE_ASM(cdsCloseInit);
INCLUDE_ASM(cdsCloseUpdate);

void cdsStateInitNopId2(void)
{
}

INCLUDE_ASM(cdsBuyInputInit);
INCLUDE_ASM(cdsBuyStartDecide);
INCLUDE_DATA(D_08CAE59C);
INCLUDE_DATA(cdsSoldOutLabel_Sesto);
INCLUDE_DATA(cdsSoldOutLabel_Quinto);
INCLUDE_DATA(cdsSoldOutLabel_Quarto);
INCLUDE_DATA(cdsSoldOutLabel_Terzo);
INCLUDE_DATA(cdsSoldOutLabel_Secondo);
INCLUDE_DATA(cdsSoldOutLabel_Primo);

INCLUDE_ASM(cdsStartBuyScript);
INCLUDE_ASM(cdsBuyWaitDecide);
INCLUDE_DATA(cdsMoneyWinText);

INCLUDE_ASM(cdsBuyInput);
INCLUDE_DATA(cdsMoneyWinTextPtr);
INCLUDE_DATA(cdsMoneyWinText_SelectASingle);
INCLUDE_DATA(cdsMoneyWinMes);
INCLUDE_DATA(cdsStockTable);
INCLUDE_DATA(D_08CAE654);
INCLUDE_DATA(cdsStockTable_4);
INCLUDE_DATA(cdsStockTable_3);
INCLUDE_DATA(cdsStockTable_2);
INCLUDE_DATA(cdsStockTable_1);
INCLUDE_DATA(cdsStockTable_0);
INCLUDE_DATA(cdsStockStrTable);
INCLUDE_DATA(cdsStockStr_GenreSesto);
INCLUDE_DATA(cdsStockStr_GenreQuinto);
INCLUDE_DATA(cdsStockStr_GenreQuarto);
INCLUDE_DATA(cdsStockStr_GenreTerzo);
INCLUDE_DATA(cdsStockStr_GenreSecondo);
INCLUDE_DATA(cdsStockStr_GenrePrimo);

INCLUDE_ASM(cdsBuyExec);
INCLUDE_ASM(cdsInit);
INCLUDE_DATA(cdsSelectUpdateFlagB);
INCLUDE_DATA(cdsClosingFlag);
INCLUDE_DATA(cdsWinMove);
INCLUDE_DATA(cdsBuyInputCount);
INCLUDE_DATA(cdsWidgets);
INCLUDE_DATA(D_08D17AF0);
INCLUDE_DATA(cdsSelectUpdateBuf);
INCLUDE_DATA(cdsSelectUpdateValueB);
INCLUDE_DATA(cdsBuyInputMoveBuf);
INCLUDE_DATA(cdsStockBuf);
INCLUDE_DATA(cdsBuyInputPressCount);
INCLUDE_DATA(cdsDrawFlagC);
INCLUDE_DATA(cdsBuyInputCursorBlink);
INCLUDE_DATA(cdsBuyInputPressFlag);
INCLUDE_DATA(cdsBuyInputPressScroll);
INCLUDE_DATA(cdsDrawFlagD);
INCLUDE_DATA(cdsDrawValueB);
INCLUDE_DATA(cdsBuyInputStrIndex);
INCLUDE_DATA(cdsInitUnread);
INCLUDE_DATA(cdsBuyInputState);
INCLUDE_DATA(cdsCurState);
INCLUDE_DATA(cdsFlags);
INCLUDE_DATA(cdsBuyInputNameFlag);

INCLUDE_ASM(cdsSelectUpdate);

INCLUDE_DATA(lit_JtblPlayDraw_08c021c8);
INCLUDE_DATA(lit_F136_08c12fd0);
INCLUDE_DATA(lit_F32_08c12fd4);
INCLUDE_DATA(lit_F56_08c12fd8);
INCLUDE_DATA(lit_F16_08c12fdc);

#ifdef NON_MATCHING
/* External jump table and float pool, block layout and register scheduling (608 positional words differ; 628 vs 633 words) */
void cdsPlayDraw(void)
{
    s32 i;
    s32 x;
    s32 y;
    s32 opacity;
    s32 picture;
    s32 plainList;
    s32 lineTop;
    s32 lineX;
    s32 state;
    u32 alpha;
    u32 panelAlpha;
    u32 white;
    u32 green;
    u32 divider;
    u32 outline;
    u32 fill;
    u32 help;

    state = cdsPlayNextState;
    if ((u32)state < 7 && state != 4) {
        drawButtonPrompt(20, 383, 6, state == 3 ? 21 : 0);
        drawButtonPrompt(20, 431, 6, 1);
    }

    {
        s32 pic0 = shopGetPictureSlotGet(2);
        s32 pic1 = shopGetPictureSlotGet(2);
        s32 pic2 = shopGetPictureSlotGet(2);
        s32 pic3 = shopGetPictureSlotGet(2);
        s32 pic4 = shopGetPictureSlotGet(2);
        struct {
            s32 picture;
            s32 u;
            s32 v;
            s32 w;
            s32 h;
        } sprites[5] = {
            {pic0, 0, 0, 48, 16},
            {pic1, 0, 16, 72, 16},
            {pic2, 0, 32, 48, 16},
            {pic3, 0, 48, 64, 16},
            {pic4, 0, 64, 56, 16}
        };
        const menuMove_t *move = sysMoveBuf;
        const s32 *hidden = cdsPlayWidgets;

        for (i = 0; i != 5; i++, move++, hidden++) {
            if (*hidden == 0) {
                s32 buttonX = move->x >> 16;
                s32 buttonY = move->y >> 16;
                s32 style;
                u32 color;

                if (cdsPlayExiting) {
                    opacity = 100 - (move->alpha >> 16);
                    alpha = (u32)(opacity * 255 / 100) << 24;
                    color = alpha | 0x1010D8;
                    style = 3;
                    if (sysStrIndex == i) {
                        goto selected;
                    }
                } else {
                    opacity = move->alpha >> 16;
                    alpha = (u32)(opacity * 255 / 100) << 24;
                    color = alpha | 0x1010D8;
                    style = 3;
                    if (sysStrIndex != i) {
                        goto drawButton;
                    }
selected:
                    color = alpha | 0x27E072;
                    style = 2;
                }
drawButton:
                menuDrawFadeBox(32, buttonX, buttonY, 90, 16, opacity, cdsPlayGenreScroll.anim, style);
                drawCmdCreateSprite(sprites[i].picture, 32, color, sprites[i].u, sprites[i].v,
                                    sprites[i].w, sprites[i].h, buttonX + 1, buttonY);
            }
        }
    }

    if (cdsPlayNextState == 2) {
        cdsPlayGenreScroll.anim = cdsPlayGenreScroll.anim < 0 ? 0 : cdsPlayGenreScroll.anim;
        menuUpdateCursorBlink(&cdsPlayGenreScroll.anim);
    }
    if (cdsPlayGenreScrollPos && !menuRunFlashSyncUpdate(&cdsPlayGenreScroll, &cdsPlayGenreScrollPos)) {
        cdsPlayGenreScroll.anim = -1;
        cdsPlayGenreScrollPos = 0;
    }

    y = cdsPlayMove.y >> 16;
    x = cdsPlayMove.x >> 16;
    if (cdsPlayExiting) {
        opacity = 100 - (cdsPlayMove.alpha >> 16);
    } else {
        opacity = cdsPlayMove.alpha >> 16;
    }
    alpha = (u32)(opacity * 255 / 100) << 24;
    white = alpha | 0xFFFFFF;
    panelAlpha = (u32)(opacity * 229 / 100) << 24;
    outline = panelAlpha | 0x1E1AB9;
    fill = panelAlpha | 0x3C38D7;
    green = alpha | 0x27E072;
    divider = alpha | 0x1E2DEB;
    plainList = (((u32)cdsPlayNextState - 1) < 2) | (cdsPlayNextState == 4);
    help = panelAlpha | 0x07084F;
    picture = shopGetPictureSlotGet(8);
    menuDrawFilledFrame(32, x, y, 347, 17, outline, fill);
    menuDrawFilledFrame(32, x, y + 19, 347, 104, outline, panelAlpha);
    menuDrawFilledFrame(32, x, y + 125, 347, 19, help, fill);
    lineTop = y + 20;
    lineX = x + 344;
    menuDrawLine(32, lineX, lineTop, lineX, y + 123, outline, outline);
    drawCmdCreateSprite(picture, 32, white, 136.0f, 32.0f, 56.0f, 16.0f, x + 56, y + 1);
    menuDrawRect(32, x + 345, lineTop, 2, 103, divider, divider, divider, divider);

    if (cdsPlayListCount > 0) {
        s32 rowY = y + 21;
        s32 iconX = x + 5;
        s16 item = sysNameBuf[0];
        const s16 *next = &sysNameBuf[1];
        i = 0;
        if (item == -1) {
            goto quote;
        }
        if (plainList) {
            do {
                menuDrawItemTypeIcon(item, 30, iconX, rowY,
                                     next[-1] == cdsPlayCurCd ? green : white);
                if (++i >= cdsPlayListCount) {
                    break;
                }
                item = *next++;
                rowY += 17;
                if (item == -1) {
                    goto quote;
                }
            } while (1);
        } else {
            do {
                u32 color = white;

                if (i == sysPressFlag) {
                    menuDrawPanelBg(31, x + 3, rowY, 339, 16, cdsPlayListScroll.anim, 2);
                    color = green;
                }
                if (next[-1] == cdsPlayCurCd) {
                    color = green;
                }
                menuDrawItemTypeIcon(item, 30, iconX, rowY, color);
                if (++i >= cdsPlayListCount) {
                    break;
                }
                item = *next++;
                rowY += 17;
                if (item == -1) {
                    goto quote;
                }
            } while (1);
        }
    }
    {
        s32 rowY = y + 21;
        for (i = 0; i != 5; i++) {
            s16 genre = sysStrIndex;
            s16 flag = cdsGenreCdLists[genre][i].ownedFlag;
            if (!(sysGameWork.flags[flag / 32] & (1U << ((u32)flag & 31)))) {
                continue;
            }
            if (cdsPlayNewFlags[genre][i]) {
                shopDrawBlinkSprite(29, x + 7, rowY);
            }
            rowY += 17;
        }
    }
    fontDrawStr(cdsGenreTexts[sysStrIndex], x + 5, y + 127, 14, 14, 30, help, -1, 32);
    if (cdsPlayNextState == 3) {
        cdsPlayListScroll.anim = cdsPlayListScroll.anim < 0 ? 0 : cdsPlayListScroll.anim;
        menuUpdateCursorBlink(&cdsPlayListScroll.anim);
    }
    if (cdsPlayListScrollPos && !menuRunFlashSyncUpdate(&cdsPlayListScroll, &cdsPlayListScrollPos)) {
        cdsPlayListScroll.anim = -1;
        cdsPlayListScrollPos = 0;
    }

quote:
    if (cdsPlayNextState != 6 || !cdsPlayMesBandOpen) {
        return;
    }
    fontDrawStr(cdsQuoteTextPtr[0], 46, 200, 14, 14, 26, -1, -1, 32);
    x = menuDrawItemName(sysNameBuf[sysPressFlag], 26, 60, 200, -1);
    fontDrawStr(cdsQuoteTextPtr[1], x + 60, 200, 14, 14, 26, -1, -1, 32);
    if (cdsPlayWaitTimer != 0) {
        i = 0;
        do {
            if (i == 0) {
                fontDrawStr(cdsQuoteTextPtr[2], 54, 218, 14, 14, 26, -1, -1, 1);
            } else {
                fontDrawStr(cdsQuoteTextPtr[2], i % 20 * 14 + 54, i / 20 * 18 + 218,
                            14, 14, 26, -1, -1, 1);
            }
        } while ((u32)++i < (u32)cdsPlayWaitTimer);
    }
}
#else
INCLUDE_ASM(cdsPlayDraw);
#endif

void cdsPlayMainSet(void)
{
    cdsPlayCurCd = -1;
}

INCLUDE_DATA(cdsPlayStateTable);
INCLUDE_DATA(cdsGenreCdLists);
INCLUDE_DATA(cdsGenreCdList_Quinto);
INCLUDE_DATA(cdsGenreCdList_Quarto);
INCLUDE_DATA(cdsGenreCdList_Terzo);
INCLUDE_DATA(cdsGenreCdList_Secondo);
INCLUDE_DATA(cdsGenreCdList_Primo);

INCLUDE_ASM(cdsPlayMain);

void cdsPlayStateInitNopId0(void)
{
}

void cdsPlayStartUpdate(void)
{
    cdsPlayNextState = 1;
}

void cdsPlayStateInitNopId8(void)
{
}

INCLUDE_ASM(cdsPlayStateTableProcId8);

void cdsPlayStateInitNopId9(void)
{
}

void cdsPlayStateInitNopId1(void)
{
}

INCLUDE_ASM(cdsPlayOpenUpdate);
INCLUDE_ASM(cdsPlayExitInit);
INCLUDE_DATA(cdsPlayGenreFlags);
INCLUDE_DATA(cdsPlayNewFlags);
INCLUDE_DATA(cdsPlayWaitTimer);
INCLUDE_DATA(cdsPlayCurCd);

INCLUDE_ASM(cdsPlayExitUpdate);

void cdsPlayStateInitNopId2(void)
{
}

INCLUDE_DATA(cdsPlayGenreHelp);

INCLUDE_ASM(cdsPlayGenreUpdate);

INCLUDE_DATA(cdsPlayListHelp);
INCLUDE_DATA(cdsPlayListHelpText);
INCLUDE_DATA(cdsPlayGenreHelpText);
INCLUDE_DATA(cdsGenreTexts);
INCLUDE_DATA(cdsGenreText_Sesto);
INCLUDE_DATA(cdsGenreText_Quinto);
INCLUDE_DATA(cdsGenreText_Quarto);
INCLUDE_DATA(cdsGenreText_Terzo);
INCLUDE_DATA(cdsGenreText_Secondo);
INCLUDE_DATA(cdsGenreText_Primo);
INCLUDE_DATA(cdsQuoteTextPtr);
INCLUDE_DATA(D_08CAEB40);
INCLUDE_DATA(cdsNoteGlyphText);
INCLUDE_DATA(cdsNowPlayingText);
INCLUDE_DATA(cdsQuoteText);

void cdsPlayListInit(void)
{
    menuMoneyWinSetText(cdsPlayListHelp);
}

INCLUDE_ASM(cdsPlayListUpdate);
INCLUDE_DATA(cdsPlayCdReg);
INCLUDE_DATA(cdsPlayMesBandOpen);
INCLUDE_DATA(sysNameBuf);
INCLUDE_DATA(cdsPlayDrawBuf);
INCLUDE_DATA(cdsPlayGenreReady);
INCLUDE_DATA(cdsPlayExiting);
INCLUDE_DATA(cdsPlayMove);

INCLUDE_ASM(cdsPlayStartCdInit);
INCLUDE_ASM(cdsPlayStartCdUpdate);
INCLUDE_ASM(cdsPlayOpenMesBand);
INCLUDE_ASM(cdsPlayPlayingUpdate);
INCLUDE_ASM(cdsPlayStopCdInit);
INCLUDE_ASM(cdsPlayStopCdUpdate);
INCLUDE_DATA(cdsPlayInitCountB);
INCLUDE_DATA(cdsPlayWidgets);
INCLUDE_DATA(cdsPlayGenreUpdateBuf);
INCLUDE_DATA(cdsPlayGenreUpdateBufB);
INCLUDE_DATA(cdsPlayGenreUpdateValueB);
INCLUDE_DATA(sysMoveBuf);
INCLUDE_DATA(cdsPlayDrawBufB);
INCLUDE_DATA(cdsPlayListCount);
INCLUDE_DATA(cdsPlayListScrollPos);
INCLUDE_DATA(cdsPlayListScroll);
INCLUDE_DATA(sysPressFlag);
INCLUDE_DATA(cdsPlayListCursor);
INCLUDE_DATA(cdsPlayGenreScrollPos);
INCLUDE_DATA(cdsPlayGenreScroll);
INCLUDE_DATA(sysStrIndex);
INCLUDE_DATA(cdsPlayInitUnread);
INCLUDE_DATA(cdsPlayNextState);
INCLUDE_DATA(cdsPlayState);
INCLUDE_DATA(cdsPlayProcState);
INCLUDE_DATA(lit_InitPlayInit_08c12fe0);

INCLUDE_ASM(cdsPlayInit);
INCLUDE_ASM(stsSetupPersona_0);
INCLUDE_ASM(fclPersonaSwapClearWork);
INCLUDE_ASM(fclPersonaSwapInit);

INCLUDE_DATA(fclPersonaSwapStateTable);

s32 fclPersonaSwapMain(void)
{
    s32 (*init)(void);

    if (fclPersonaSwapPrevState != fclPersonaSwapState) {
        init = fclPersonaSwapStateTable[fclPersonaSwapState].init;
        fclPersonaSwapPrevState = fclPersonaSwapState;
        init();
        if (fclPersonaSwapPrevState == 7) {
            return shopReturnToMenu();
        }
    }
    return fclPersonaSwapStateTable[fclPersonaSwapPrevState].update(0);
}

INCLUDE_ASM(fclPersonaSwapStartInit);

void fclPersonaSwapStartUpdate(void)
{
    fclPersonaSwapState = 1;
}

s32 fclPersonaSwapEnd(void)
{
  fclPersonaSwapState = 7;
  fclPersonaSwapClearWork();
  return (s32)sysCallbackRemove((void (*)())fclPersonaSwapDraw);
}

s32 fclPersonaSwapStateInitId7(void)
{
    return shopRefreshPartyStats();
}

void fclPersonaSwapStateInitNopId9(void)
{
}

void fclPersonaSwapStateUpdateNopId9(void)
{
}

void fclPersonaSwapStateInitNopId3(void)
{
}

void fclPersonaSwapStateUpdateNopId3(void)
{
}

void fclPersonaSwapStateInitNopId4(void)
{
}

void fclPersonaSwapStateUpdateNopId4(void)
{
}

INCLUDE_DATA(fclPersonaSwapListSrcs2);
INCLUDE_DATA(lit_InitPersonaSwapBuildList_08c12fe4);

INCLUDE_ASM(fclPersonaSwapBuildList);

INCLUDE_DATA(fclPersonaSwapEmptyLabel);
INCLUDE_DATA(fclPersonaSwapPickRecs);
INCLUDE_DATA(fclPersonaSwapSelectText);
INCLUDE_DATA(D_08C0224C);
INCLUDE_DATA(lit_InitPersonaSwapDraw_08c02264);
INCLUDE_DATA(lit_InitPersonaSwapDraw_08c0227c);
INCLUDE_DATA(lit_InitPersonaSwapDraw_08c02290);
INCLUDE_DATA(lit_JtblPersonaSwapDraw_08c022b0);
INCLUDE_DATA(lit_F11_08c12fe8);
INCLUDE_DATA(lit_F259_08c12fec);
INCLUDE_DATA(lit_F18_08c12ff0);
INCLUDE_DATA(lit_F128_08c12ff4);
INCLUDE_DATA(lit_F8_08c12ff8);
INCLUDE_DATA(lit_F12_08c12ffc);
INCLUDE_DATA(lit_F96_08c13000);
INCLUDE_DATA(lit_F24_08c13004);
INCLUDE_DATA(lit_F16_08c13008);
INCLUDE_DATA(lit_F32_08c1300c);
INCLUDE_DATA(lit_F72_08c13010);
INCLUDE_DATA(lit_F104_08c13014);
INCLUDE_DATA(lit_F48_08c13018);
INCLUDE_DATA(lit_F173_08c1301c);
INCLUDE_DATA(lit_F122_08c13020);
INCLUDE_DATA(lit_F262_08c13024);
INCLUDE_DATA(lit_F86_08c13028);
INCLUDE_DATA(lit_F78_08c1302c);
INCLUDE_DATA(lit_F168_08c13030);
INCLUDE_DATA(lit_F250_08c13034);
INCLUDE_DATA(lit_F9_08c13038);
INCLUDE_DATA(lit_F152_08c1303c);
INCLUDE_DATA(lit_F80_08c13040);
INCLUDE_DATA(lit_F12p45_08c13044);
INCLUDE_DATA(lit_F225_08c13048);
INCLUDE_DATA(lit_F13p6_08c1304c);
INCLUDE_DATA(lit_F480_08c13050);

#ifdef NON_MATCHING
/* stack/register allocation and branch layout; jump/initializer tables and float literals in a non-data unit (1361 words differ; size 1358 vs 1391) */
void fclPersonaSwapDraw(void)
{
    fclPersonaSwapDrawWork_t *work = &fclPersonaSwapCarryTop;
    s32 i;

    if (fclPersonaSwapDrawFlags & 0x200) {
        s32 direction = shopDrawOneTimeListValueB[0];
        u32 color;
        if (direction < 0) {
            shopDrawOneTimeListCountB.count -= 15;
            if (shopDrawOneTimeListCountB.count < 0) {
                shopDrawOneTimeListValueB[0] = 0;
                shopDrawOneTimeListCountB.count = 0;
            }
        } else if (direction > 0) {
            shopDrawOneTimeListCountB.count += 15;
            if (shopDrawOneTimeListCountB.count > 128) {
                shopDrawOneTimeListCountB.count = 128;
                shopDrawOneTimeListValueB[0] = 0;
            }
        }
        color = (u32)(u8)shopDrawOneTimeListCountB.count << 24;
        menuDrawRect(0x1C, 0, 0, 480, 272, color, color, color, color);
    }

    {
        u32 affinityColors[5] = { 0xFFAC47FF, 0xFF00FFFF, 0xFF27E072, 0xFFE0BD00, 0xFF757575 };
        u16 affinityText[5][3] __attribute__((aligned(4))) = {
            { 0x8509, 0x4209, 0xFFFF },
            { 0x0711, 0x2201, 0xFFFF },
            { 0x410F, 0x4A0D, 0xFFFF },
            { 0xAB05, 0x2201, 0xFFFF },
            { 0x8509, 0xAB05, 0xFFFF },
        };
        if (fclPersonaSwapState == 9 || fclPersonaSwapState == 3) {
            s32 persona = work->rows[work->top + work->cursor] & 0xFFF;
            for (i = 0; i < perPartyList.count; i++) {
                u32 x, y;
                s32 member;
                s32 affinity;
                menuGetPartyStatusPos(i, &x, &y);
                member = sysGameWork.member[perPartyList.slot[i]].id - 1;
                affinity = (datCharTable[persona].compat[member >> 1] >> ((member & 1) * 4)) & 15;
                drawCmdCreateSprite(0x6D, 0x22, -1, (4 - affinity) * 11, 0.0f, 11.0f, 11.0f, (s32)x + 19, (s32)y + 25);
                fontDrawMesStr((char *)affinityText[affinity], x + 34, y + 22, 14, 14, 0x22, affinityColors[affinity], -1, 2);
            }
        }
    }

    menuDrawFacilityPartyStatus();
    if ((work->listState158 == 0 || fclPersonaSwapState == 5) && work->statusShown != 0) {
        s16 skillX, skillY;
        stsDrawStatusCard(0x34, fclPersonaSwapStatusMove.x >> 16, fclPersonaSwapStatusMove.y >> 16, 0, 1);
        stsDrawStatusParams(0, 0x38, fclPersonaSwapParamsMove.x >> 16, fclPersonaSwapParamsMove.y >> 16);
        stsDrawStatusPersonality(0x38, fclPersonaSwapPersonalityMove.x >> 16, fclPersonaSwapPersonalityMove.y >> 16, 0, 1);
        menuDrawCardFrameArg100(0x3B, fclPersonaSwapStatusMove.x >> 16, fclPersonaSwapStatusMove.y >> 16, 1);
        menuDrawParamFrameArg100(0x3B, fclPersonaSwapParamsMove.x >> 16, fclPersonaSwapParamsMove.y >> 16, 1);
        menuDrawPersonalityFrameArg100(0x3B, fclPersonaSwapPersonalityMove.x >> 16, fclPersonaSwapPersonalityMove.y >> 16, 1);
        skillX = fclPersonaSwapPanelMove.x >> 16;
        skillY = fclPersonaSwapPanelMove.y >> 16;
        menuDrawSkillListFrameArg100(0x23, skillX, skillY, 1);
        stsDrawSkillList(0x21, skillX, skillY, 0);
        if (work->skillHelpShown != 0) {
            stsDrawSkillHelp(0x21, 54, 119, -1, 0);
        }

        if (fclPersonaSwapDrawFlags & 1) {
            s32 x = work->leftMove.x >> 16;
            s32 y = work->leftMove.y >> 16;
            s32 header = shopGetPictureSlot(12);
            s32 rankHeader = shopGetPictureSlot(6);
            s32 nameHeader = shopGetPictureSlot(6);
            s32 ownerHeader = shopGetPictureSlot(6);
            s32 ownerTex[6] = { 22, 25, 23, 24, 27, 26 };
            s32 top, cursor;
            u32 capacity;
            s32 rowY = y + 21;
            f32 ownerX;

            if (menuGetBattlePartyStatusSetValueGet() != 0) {
                ownerTex[1] = 28;
            }
            drawCmdCreateSprite(header, 0x3A, -1, 0.0f, 0.0f, 259.0f, 18.0f, x, y);
            menuDrawDigits(work->carry.count, 0x3A, x + 124, y + 3);
            drawCmdCreateSprite(45, 0x39, -1, 128.0f, 0.0f, 8.0f, 12.0f, x + 134, y + 3);
            menuDrawDigits(work->carry.len - 1, 0x3A, x + 148, y + 3);
            drawCmdCreateSprite(rankHeader, 0x3A, -1, 96.0f, 0.0f, 24.0f, 16.0f, x + 2, y + 1);
            drawCmdCreateSprite(nameHeader, 0x3A, -1, 0.0f, 32.0f, 72.0f, 16.0f, x + 44, y + 1);
            drawCmdCreateSprite(ownerHeader, 0x3A, -1, 104.0f, 16.0f, 48.0f, 16.0f, x + 190, y + 1);
            drawCmdCreateSprite(127, 0x3A, 0xE6FFFFFF, 0.0f, 0.0f, 173.0f, 122.0f, x, y + 19);
            ownerX = x + 173;
            drawCmdCreateSprite(127, 0x3A, 0xE6FFFFFF, 262.0f, 0.0f, 86.0f, 122.0f, ownerX, y + 19);
            top = work->carry.top;
            cursor = work->carry.cursor;
            capacity = itemGetPersonaCarryMax();
            shopSetCountArrowsDraw(0x3A, x + 256, y + 20, 2, 120, top - 1, cursor, capacity - 1, 7, 255);

            for (i = 0; i < 7; i++, rowY += 17) {
                u16 id = fclPersonaSwapCarryIdPtr[work->carry.top + i];
                u32 color = -1;
                if (i == work->carry.cursor && fclPersonaSwapStoredFlag == 0) {
                    menuDrawPanelBg(0x39, x + 3, rowY, 250, 16, work->carry.blink, 2);
                    color = 0xFF27E072;
                }
                if (id == (u16)fclPersonaSwapPick0[0][1]) {
                    color = 0xFF27E072;
                }
                if ((u32)(id - 1) < 255) {
                    u32 limits[2];
                    const fclPersonaWork_t *entry = NULL;
                    s32 group;
                    u32 j;
                    s32 owner;

                    menuDrawAmount((u8)datCharTable[id & 0xFFF].level, 0x31, x + 25, rowY + 2, color);
                    fontDrawMesStr(datGetName(2, id & 0xFF), x + 30, rowY, 14, 14, 0x31, color, -1, 10);
                    limits[0] = itemGetPersonaCarryMax();
                    limits[1] = itemGetPersonaStockMax();
                    if (id == (u16)fclPersonaSwapPickRecs[0].buf) {
                        owner = (u16)fclPersonaSwapPickRecs[0].valueB;
                    } else {
                        for (group = 0; group < 2 && entry == NULL; group++) {
                            for (j = 0; j < limits[group]; j++) {
                                if (fclPersonaSwapListBuf[group][j].id == id) {
                                    entry = &fclPersonaSwapListBuf[group][j];
                                    break;
                                }
                            }
                        }
                        /* Every displayed carry ID comes from one of these source lists. */
                        owner = entry->owner;
                    }
                    if (owner != 0x35) {
                        drawCmdCreateSprite(ownerTex[owner - 54] + 0x3A, 0x36, -1, 0.0f, 0.0f, 78.0f, 16.0f, ownerX, rowY);
                        menuDrawRect(0x37, x + 173, rowY, 78, 16, 0xFF03012E, 0xFF03012E, 0xFF03012E, 0xFF03012E);
                    }
                } else {
                    fontDrawMesStr(fclPersonaSwapEmptyLabel, x + 30, rowY, 14, 14, 0x31, color, -1, 10);
                }
            }
            if (fclPersonaSwapStoredFlag == 0) {
                menuUpdateCursorBlink(&work->carry.blink);
            } else {
                work->carry.blink = 0;
            }
        }

        if (fclPersonaSwapDrawFlags & 2) {
            s32 header = shopGetPictureSlot(12);
            s32 cap = shopGetPictureSlot(12);
            s32 rankHeader = shopGetPictureSlot(6);
            s32 x = work->rightMove.x >> 16;
            s32 y = work->rightMove.y >> 16;
            s32 nameHeader = shopGetPictureSlot(6);
            s32 top, cursor;
            s32 rowY = y + 21;

            drawCmdCreateSprite(header, 0x3A, -1, 0.0f, 0.0f, 168.0f, 18.0f, x, y);
            drawCmdCreateSprite(cap, 0x3A, -1, 250.0f, 0.0f, 9.0f, 18.0f, x + 168, y);
            menuDrawDigits(work->stored.count, 0x3A, x + 124, y + 3);
            drawCmdCreateSprite(45, 0x39, -1, 128.0f, 0.0f, 8.0f, 12.0f, x + 134, y + 3);
            menuDrawDigits(work->stored.len - 1, 0x3A, x + 148, y + 3);
            drawCmdCreateSprite(rankHeader, 0x3A, -1, 96.0f, 0.0f, 24.0f, 16.0f, x + 2, y + 1);
            drawCmdCreateSprite(nameHeader, 0x3A, -1, 152.0f, 16.0f, 80.0f, 16.0f, x + 34, y + 1);
            menuDrawShadedPanel(0x3B, x, y + 19, 176, 121, 100);
            top = work->stored.top;
            cursor = work->stored.cursor;
            shopSetCountArrowsDraw(0x3A, x + 174, y + 20, 2, 120, top - 1, cursor, itemGetPersonaStockMax() - 1, 7, 255);

            for (i = 0; i < 7; i++, rowY += 17) {
                u16 id = fclPersonaSwapIdPtr[work->stored.top + i];
                u32 color = -1;
                char *name;
                if (i == work->stored.cursor && fclPersonaSwapStoredFlag == 1) {
                    menuDrawPanelBg(0x39, x + 3, rowY, 168, 16, work->stored.blink, 2);
                    color = 0xFF27E072;
                }
                if (id == (u16)fclPersonaSwapPick0[0][1]) {
                    color = 0xFF27E072;
                }
                if ((u32)(id - 1) < 255) {
                    menuDrawAmount((u8)datCharTable[id & 0xFFF].level, 0x31, x + 25, rowY + 2, color);
                    name = datGetName(2, id & 0xFF);
                } else {
                    name = fclPersonaSwapEmptyLabel;
                }
                fontDrawMesStr(name, x + 30, rowY, 14, 14, 0x31, color, -1, 10);
            }
            if (fclPersonaSwapStoredFlag == 1) {
                menuUpdateCursorBlink(&work->stored.blink);
            } else {
                work->stored.blink = 0;
            }
        }

        if ((fclPersonaSwapDrawFlags & 3) == 3 || fclPersonaSwapState == 9 || fclPersonaSwapState == 3) {
            s32 ownerTex[6];
            s32 x, y;
            u32 id;
            s32 rowY;
            const datChar_t *persona;
            memcpy(ownerTex, D_08C0224C, sizeof(ownerTex));
            x = work->partyMove.x >> 16;
            y = work->partyMove.y >> 16;
            if (menuGetBattlePartyStatusSetValueGet() != 0) {
                ownerTex[1] = 28;
            }
            if (fclPersonaSwapStoredFlag == 0) {
                id = fclPersonaSwapCarryIdPtr[work->carry.top + work->carry.cursor];
            } else {
                id = fclPersonaSwapIdPtr[work->stored.top + work->stored.cursor];
            }
            menuDrawFrameDstAlpha(0x3B, x, y, 79, perPartyList.count * 17, 0x44FFFFFF);
            persona = &datCharTable[id & 0xFFF];
            for (i = 0, rowY = y; i < perPartyList.count; i++, rowY += 17) {
                const sysGameRec_t *member = &sysGameWork.member[perPartyList.slot[i]];
                s32 memberId = member->id - 1;
                s32 affinityX;
                if (i + 1 != perPartyList.count) {
                    menuDrawLineDstAlpha(0x3B, x + 1, rowY + 17, x + 79, rowY + 17, 0x44FFFFFF, 0x44FFFFFF);
                }
                menuDrawRect(0x3B, x + 1, rowY + 1, 78, 16, 0xFF03012E, 0xFF03012E, 0xFF03012E, 0xFF03012E);
                drawCmdCreateSprite(ownerTex[memberId] + 0x3A, 0x3A, -1, 0.0f, 0.0f, 78.0f, 16.0f, x + 1, rowY + 1);
                if (id != 0 && id < 256) {
                    s32 index = member->id - 1;
                    s32 affinity = (persona->compat[index >> 1] >> ((index & 1) * 4)) & 15;
                    affinityX = (4 - affinity) * 11;
                } else {
                    affinityX = 0;
                }
                drawCmdCreateSprite(0x6D, 0x3A, -1, affinityX, 0.0f, 11.0f, 11.0f, x + 66, rowY + 3);
            }
        }
        if (work->arrowsShown != 0) {
            menuDrawSpriteGlow(0x68, 0x3B, 0, 16, 24, 24, 272, 213);
            menuDrawSpriteGlow(0x68, 0x3A, 24, 16, 24, 24, 272, 173);
        }
        if (fclPersonaSwapState == 5) {
            shopDrawPicture();
        }
    }

    switch (fclPersonaSwapState) {
    case 0:
    case 3:
        drawButtonPrompt(0x14, 431, 6, 1);
        drawButtonPrompt(0x14, 383, 6, 0);
        break;
    case 1:
    case 2:
        drawButtonPrompt(0x14, 335, 6, 13);
        drawButtonPrompt(0x14, 383, 6, 0);
        drawButtonPrompt(0x14, 431, 6, 1);
        break;
    case 5:
        drawButtonPrompt(0x14, 431, 6, 1);
        if (work->skillHelpShown == 0) {
            drawButtonPrompt(0x14, 383, 6, 12);
        }
        break;
    case 9:
        drawButtonPrompt(0x14, 431, 6, 1);
        drawButtonPrompt(0x14, 383, 6, 0);
        drawButtonPrompt(0x14, 335, 6, 13);
        break;
    }

    if (work->titleShown != 0) {
        s32 frame = work->titleFrame;
        s32 y;
        u32 alpha;
        if (frame < 20) {
            alpha = 255;
            y = (s32)(frame * 12.45f - 225.0f);
        } else {
            s32 fadeFrame = frame - 20;
            s32 percent = (10 - fadeFrame) * 10;
            alpha = (u8)(percent * 255 / 100);
            y = (s32)(fadeFrame * 13.6f + 24.0f);
        }
        drawCmdCreateSpriteDstAlpha(0x69, 0x13, (alpha << 24) | 0xFFFFFF, 0.0f, 0.0f, 480.0f, 225.0f, 0.0f, y);
    }
    if (fclPersonaSwapClearWorkFlagZA != 0 && fclPersonaSwapState == 5) {
        s32 leftX = 356;
        s32 rightX = 454;
        if (fclPersonaSwapClearWorkFlagZC != 0) {
            fclPersonaSwapClearWorkFlagZC = 0;
            leftX = 354;
        }
        if (fclPersonaSwapClearWorkFlagZB != 0) {
            fclPersonaSwapClearWorkFlagZB = 0;
            rightX = 456;
        }
        menuDrawSpriteGlow(0x68, 0x3B, 0, 0, 16, 16, leftX, 24);
        menuDrawSpriteGlow(0x68, 0x3B, 16, 0, 32, 16, rightX, 24);
    }
    menuGaugeAnimStep();
}
#else
INCLUDE_ASM(fclPersonaSwapDraw);
#endif

INCLUDE_DATA(fclPersonaSwapSelectListSrcs);

INCLUDE_ASM(fclPersonaSwapSelectUpdate);
INCLUDE_DATA(lit_JtblPersonaSwapSetPanels_08c02300);

INCLUDE_ASM(fclPersonaSwapSetPanels);
INCLUDE_ASM(fclPersonaSwapSetPanelsArg0);
INCLUDE_DATA(fclPersonaSwapStatusText);
INCLUDE_DATA(D_08CAEC74);
INCLUDE_DATA(fclPersonaReturnStatusText);
INCLUDE_DATA(fclPersonaReturnStatusTextBuf);
INCLUDE_DATA(fclPersonaSwapStatusText_SelectReturnPersona);
INCLUDE_DATA(fclPersonaSwapStatusText_Perusonanosuteetasu);
INCLUDE_DATA(fclPersonaSwapSelectTextBuf);

INCLUDE_ASM(fclPersonaSwapStatusInit);

void fclPersonaSwapSelectInit(void)
{
    fclPersonaSwapSetPanels(11);
    fclPersonaSwapHelpText = fclPersonaSwapSelectText;
    menuMoneyWinSetText(fclPersonaSwapSelectText);
}

INCLUDE_ASM(fclPersonaSwapListInit);
INCLUDE_DATA(fclPersonaSwapListUpdateValueB);
INCLUDE_DATA(fclPersonaSwapHelpText);
INCLUDE_DATA(fclPersonaSwapClearWorkUnread);
INCLUDE_DATA(fclPersonaSwapClearWorkUnreadB);
INCLUDE_DATA(fclPersonaSwapClearWorkFlagR);
INCLUDE_DATA(fclPersonaSwapClearWorkFlagS);
INCLUDE_DATA(fclPersonaSwapClearWorkFlagT);
INCLUDE_DATA(fclPersonaSwapClearWorkFlagU);
INCLUDE_DATA(fclPersonaSwapClearWorkUnreadC);
INCLUDE_DATA(fclPersonaSwapClearWorkUnreadD);
INCLUDE_DATA(fclPersonaSwapClearWorkFlagX);
INCLUDE_DATA(stsPersonaSetup_0);
INCLUDE_DATA(fclPersonaSwapIdBuf);
INCLUDE_DATA(fclPersonaSwapBuildListBuf);
INCLUDE_DATA(fclPersonaSwapIdPtr);
INCLUDE_DATA(fclPersonaSwapCarryIdBuf);
INCLUDE_DATA(fclPersonaSwapBuildListBufB);
INCLUDE_DATA(fclPersonaSwapCarryIdPtr);
INCLUDE_DATA(fclPersonaSwapClearWorkUnreadE);
INCLUDE_DATA(fclPersonaSwapClearWorkUnreadF);
INCLUDE_DATA(fclPersonaSwapInitFlagB);
INCLUDE_DATA(fclPersonaSwapStatusInitFlagB);
INCLUDE_DATA(fclPersonaSwapStartInitUnread);
INCLUDE_DATA(mmpMemberCount);
INCLUDE_DATA(fclPersonaSwapClearWorkFlagZA);
INCLUDE_DATA(fclPersonaSwapClearWorkFlagZB);
INCLUDE_DATA(fclPersonaSwapClearWorkFlagZC);
INCLUDE_DATA(fclPersonaSwapInitValueB);
INCLUDE_DATA(fclPersonaSwapPick0);
INCLUDE_DATA(D_08D17F92);
INCLUDE_DATA(fclPersonaSwapPick1);
INCLUDE_DATA(fclPersonaSwapListBuf);
INCLUDE_DATA(fclPersonaSwapBuildListBufC);
INCLUDE_DATA(fclPersonaSwapStoredFlag);
INCLUDE_DATA(fclPersonaSwapBuildListCountB);
INCLUDE_DATA(fclPersonaSwapDrawFlags);
INCLUDE_DATA(fclPersonaSwapState);
INCLUDE_DATA(fclPersonaSwapPrevState);
INCLUDE_DATA(fclPersonaSwapClearWorkUnreadG);
INCLUDE_DATA(fclPersonaSwapDrawBufB);
INCLUDE_DATA(fclPersonaSwapStatusMove);
INCLUDE_DATA(fclPersonaSwapParamsMove);
INCLUDE_DATA(D_08D182CD);
INCLUDE_DATA(fclPersonaSwapPersonalityMove);
INCLUDE_DATA(D_08D18301);
INCLUDE_DATA(fclPersonaSwapPanelMove);
INCLUDE_DATA(D_08D18335);
INCLUDE_DATA(fclPersonaSwapCarryTop);
INCLUDE_DATA(fclPersonaSwapCarryCursor);
INCLUDE_DATA(fclPersonaSwapCarryLen);
INCLUDE_DATA(fclPersonaSwapDrawFlagC);
INCLUDE_DATA(D_08D183E4);
INCLUDE_DATA(fclPersonaSwapStoredTop);
INCLUDE_DATA(fclPersonaSwapStoredCursor);
INCLUDE_DATA(fclPersonaSwapStoredLen);
INCLUDE_DATA(fclPersonaSwapDrawFlagD);
INCLUDE_DATA(D_08D183FC);
INCLUDE_DATA(fclPersonaSwapDrawValueB);
INCLUDE_DATA(fclPersonaSwapLeftListMove);
INCLUDE_DATA(fclPersonaSwapRightListMove);
INCLUDE_DATA(fclPersonaSwapPartyMove);
INCLUDE_DATA(fclPersonaSwapTitleMove);
INCLUDE_DATA(D_08D1863C);

INCLUDE_ASM(fclPersonaSwapListUpdate);
INCLUDE_ASM(fclPersonaSwapStatusUpdate);
INCLUDE_ASM(stsSetupPersona_1);

void fclPersonaDeleteClearWork(void)
{
    s32 *flag;
    s32 *end;

    fclPersonaDeleteClearWorkUnreadG = 0;
    fclPersonaDeleteHeldList = NULL;
    fclPersonaDeleteStockList = NULL;
    fclPersonaDeleteClearWorkUnreadF = 0;
    fclPersonaDeleteClearWorkUnreadE = 0;
    fclPersonaDeletePrevPressed = 0;
    fclPersonaDeleteNextPressed = 0;
    fclPersonaDeleteStatusReady = 0;
    memset(fldLocation.summonMemberWork, 0, sizeof(fldLocation.summonMemberWork));

    flag = fclPersonaDeleteClearWorkFlagU;
    do {
        *flag = 0;
    } while (++flag != fclPersonaDeleteClearWorkFlagU + 2);

    fclPersonaDeleteClearWorkUnreadD = 0;
    flag = fclPersonaDeleteClearWorkFlagQ;
    end = fclPersonaDeleteClearWorkFlagQ + 2;
    fclPersonaDeleteClearWorkUnreadC = 0;
    fclPersonaDeleteClearWorkFlagR[0] = 0;
    do {
        *flag = 0;
    } while (++flag != end);

    fclPersonaDeleteClearWorkFlagP[0] = 0;
    flag = fclPersonaDeleteClearWorkFlagO;
    do {
        *flag = 0;
    } while (++flag != fclPersonaDeleteClearWorkFlagO + 2);

    fclPersonaDeleteClearWorkUnreadB = 0;
    fclPersonaDeleteClearWorkUnread = 0;
    menuMoveStart(&fclPersonaDeleteTitleMove, -352, 26, 4, 26, 1, 0, 4);
    menuMoveStart(&fclPersonaDeleteCardMove, -352, 124, 4, 124, 1, 0, 4);
    menuMoveStart(&fclPersonaDeleteHelpMove, 4, 272, 4, 213, 1, 0, 4);
    menuMoveStart(&fclPersonaDeleteSkillMove, 480, 168, 306, 168, 1, 0, 4);
    menuMoveStart(&fclPersonaDeleteLeftMove, -259, 125, 4, 125, 1, 0, 4);
    menuMoveStart(&fclPersonaDeleteRightMove, 657, 125, 299, 125, 1, 0, 4);
    menuMoveStart(&fclPersonaDeleteCornerMove, 558, 32, 376, 32, 1, 0, 4);
    shopSetPicture(1, 1, 0);
}

INCLUDE_ASM(fclPersonaDeleteInit);
INCLUDE_DATA(fclPersonaDeleteStateTable);

INCLUDE_ASM(fclPersonaDeleteMain);

char *fclPersonaDeleteOpenInit(void)
{
    fclPersonaDeleteListBuilt.statusShown = 0;
    fclPersonaDeleteListBuilt.heldTop = 0;
    return (char *)sysCallbackAdd(fclPersonaDeleteDraw, 0);
}

s32 fclPersonaDeleteEndInit(void)
{
  fclPersonaDeleteNextState = 7;
  fclPersonaDeleteClearWork();
  return (s32)sysCallbackRemove((void (*)())fclPersonaDeleteDraw);
}

void fclPersonaDeleteStateInitNopId7(void)
{
}

void fclPersonaDeleteStateUpdateNopId1(void)
{
}

void fclPersonaDeleteStateInitNopId2(void)
{
}

void fclPersonaDeleteStateUpdateNopId2(void)
{
}

INCLUDE_ASM(fclPersonaDeleteInitRows);
INCLUDE_DATA(fclPersonaDeleteListSrcs);
INCLUDE_DATA(lit_InitPersonaDeleteBuildList_08c13054);

INCLUDE_ASM(fclPersonaDeleteBuildList);
INCLUDE_DATA(lit_JtblPersonaDeleteSetPanels_08c02350);

INCLUDE_ASM(fclPersonaDeleteSetPanels);
INCLUDE_ASM(fclPersonaDeleteExitInit);
INCLUDE_ASM(fclPersonaDeleteStatusInit);
INCLUDE_ASM(fclPersonaDeleteMesInit);
INCLUDE_ASM(fclPersonaDeleteConfirmInit);
INCLUDE_DATA(lit_JtblPersonaDeleteMesUpdate_08c02378);
INCLUDE_DATA(D_08C0239C);

INCLUDE_ASM(fclPersonaDeleteMesUpdate);
INCLUDE_DATA(fclPersonaDeleteNoneEntry);
INCLUDE_DATA(fclPersonaDeleteListHelp);
INCLUDE_DATA(fclPersonaDeleteStatusHelp);
INCLUDE_DATA(fclPersonaDeleteConfirmHelp);
INCLUDE_DATA(fclPersonaDeleteConfirmHelpBuf);
INCLUDE_DATA(fclPersonaDeleteStatusHelpBuf);
INCLUDE_DATA(fclPersonaDeleteListHelpBuf);
INCLUDE_DATA(fclPersonaDeleteNoneEntry_PersonaStatus);
INCLUDE_DATA(fclPersonaItemTable);

INCLUDE_ASM(fclPersonaDeleteSetupList);
INCLUDE_ASM(fclPersonaDeleteOpenUpdate);
INCLUDE_ASM(fclPersonaDeleteConfirmUpdate);
INCLUDE_DATA(fclPersonaDeleteStatusId);
INCLUDE_DATA(fclPersonaDeleteHelp);
INCLUDE_DATA(fclPersonaDeletePanelIds);
INCLUDE_DATA(fclPersonaNumberBuf);
INCLUDE_DATA(D_08D1864C);
INCLUDE_DATA(fclPersonaDeleteClearWorkUnread);
INCLUDE_DATA(fclPersonaDeleteClearWorkUnreadB);
INCLUDE_DATA(fclPersonaDeleteClearWorkFlagO);
INCLUDE_DATA(fclPersonaDeleteClearWorkFlagP);
INCLUDE_DATA(fclPersonaDeleteClearWorkFlagQ);
INCLUDE_DATA(fclPersonaDeleteClearWorkFlagR);
INCLUDE_DATA(fclPersonaDeleteClearWorkUnreadC);
INCLUDE_DATA(fclPersonaDeleteClearWorkUnreadD);
INCLUDE_DATA(fclPersonaDeleteClearWorkFlagU);
INCLUDE_DATA(stsPersonaSetup_1);
INCLUDE_DATA(fclPersonaDeleteStockListBuf);
INCLUDE_DATA(fclPersonaDeleteBuildListBuf);
INCLUDE_DATA(fclPersonaDeleteStockList);
INCLUDE_DATA(fclPersonaDeleteHeldIdBuf);
INCLUDE_DATA(fclPersonaDeleteBuildListBufB);
INCLUDE_DATA(fclPersonaDeleteHeldList);
INCLUDE_DATA(fclPersonaDeleteConfirmInitUnread);
INCLUDE_DATA(fclPersonaDeleteClearWorkUnreadE);
INCLUDE_DATA(fclPersonaDeleteClearWorkUnreadF);
INCLUDE_DATA(fclPersonaDeleteListShown);
INCLUDE_DATA(fclPersonaDeleteStatusReady);
INCLUDE_DATA(fclPersonaDeleteNextPressed);
INCLUDE_DATA(fclPersonaDeletePrevPressed);
INCLUDE_DATA(fclPersonaDeleteScrStatus);
INCLUDE_DATA(fclPersonaDeleteStatusStep);
INCLUDE_DATA(fclPersonaDeleteRewardId);
INCLUDE_DATA(fclPersonaDeletePickCount);
INCLUDE_DATA(fclPersonaDeletePickFirst);
INCLUDE_DATA(D_08D187AA);

INCLUDE_ASM(fclPersonaDeleteStatusUpdate);

INCLUDE_DATA(fclPersonaCenterTable);
INCLUDE_DATA(D_08C023FC);
INCLUDE_DATA(lit_InitPersonaDeleteDraw_08c02414);
INCLUDE_DATA(lit_InitPersonaDeleteDraw_08c02428);
INCLUDE_DATA(lit_InitPersonaDeleteDraw_08c02448);
INCLUDE_DATA(lit_InitPersonaDeleteDraw_08c02460);
INCLUDE_DATA(lit_JtblPersonaDeleteDraw_08c02468);
INCLUDE_DATA(lit_F256_08c13058);
INCLUDE_DATA(lit_F18_08c1305c);
INCLUDE_DATA(lit_F251_08c13060);
INCLUDE_DATA(lit_F9_08c13064);
INCLUDE_DATA(lit_F8_08c13068);
INCLUDE_DATA(lit_F16_08c1306c);
INCLUDE_DATA(lit_F472_08c13070);
INCLUDE_DATA(lit_F173_08c13074);
INCLUDE_DATA(lit_F96_08c13078);
INCLUDE_DATA(lit_F24_08c1307c);
INCLUDE_DATA(lit_F72_08c13080);
INCLUDE_DATA(lit_F32_08c13084);
INCLUDE_DATA(lit_F80_08c13088);
INCLUDE_DATA(lit_F152_08c1308c);
INCLUDE_DATA(lit_F104_08c13090);
INCLUDE_DATA(lit_F48_08c13094);
INCLUDE_DATA(lit_F64_08c13098);
INCLUDE_DATA(lit_F128_08c1309c);
INCLUDE_DATA(lit_F12_08c130a0);
INCLUDE_DATA(lit_F78_08c130a4);
INCLUDE_DATA(lit_F10_08c130a8);
INCLUDE_DATA(lit_F11_08c130ac);
INCLUDE_DATA(lit_F272_08c130b0);
INCLUDE_DATA(lit_F216_08c130b4);
INCLUDE_DATA(lit_Fm12p45_08c130b8);
INCLUDE_DATA(lit_Fm13p6_08c130bc);
INCLUDE_DATA(lit_F23_08c130c0);
INCLUDE_DATA(lit_F480_08c130c4);
INCLUDE_DATA(lit_F225_08c130c8);

#ifdef NON_MATCHING
/* 1384 real diffs: reordered draw paths, register allocation and branch targets */
void fclPersonaDeleteDraw(void)
{
    fclPersonaDeleteListBuilt_t *list = &fclPersonaDeleteListBuilt;
    s32 state;
    s32 i;

    if (fclPersonaDeleteFlags & 0x200) {
        s32 direction = shopDrawOneTimeListCountB.values[0];
        u32 color;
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

    state = fclPersonaDeleteNextState;
    if (state == 9 || state == 3 || state == 4) {
        u16 noItemText[4] = { 0x0800, 0x0800, 0xFFFF, 0x0800 };
        s32 leftTex = shopGetPictureSlot(12);
        s32 middleTex = shopGetPictureSlot(12);
        s32 rightTex = shopGetPictureSlot(12);
        s32 headRank = shopGetPictureSlot(6);
        s32 headName = shopGetPictureSlot(6);
        s32 headOwner = shopGetPictureSlot(6);
        s32 headLevel = shopGetPictureSlot(6);
        s32 headItem = shopGetPictureSlot(6);
        s32 listBg = shopGetPictureSlot(13);
        s32 masteredTex = shopGetPictureSlot(5);
        s32 rewardTex = shopGetPictureSlot(1);
        s32 ownerTex[6] = { 22, 25, 23, 24, 27, 26 };
        s32 x, y, textY;
        f32 drawX, drawY;
        f32 headingY;
        u16 rectY, glyphY;
        s32 totalCount;
        s32 available;
        u32 carry;

        if (menuGetBattlePartyStatusSetValueGet() != 0) {
            ownerTex[1] = 28;
        }
        y = list->listMove.y >> 16;
        x = list->listMove.x >> 16;
        drawY = y;
        drawX = x;
        drawCmdCreateSprite(leftTex, 0x3A, -1, 0.0f, 0.0f, 256.0f, 18.0f, drawX, drawY);
        drawCmdCreateSprite(rightTex, 0x3A, -1, 251.0f, 0.0f, 9.0f, 18.0f, x + 464, drawY);
        for (i = 0; i < 13; i++) {
            drawCmdCreateSprite(middleTex, 0x3A, -1, 8.0f, 0.0f, 16.0f, 18.0f, x + 256 + i * 16, drawY);
        }
        if (list->stockCount == 0) {
            available = list->heldCount - 1;
        } else {
            available = list->count - 1;
        }
        shopSetCountArrowsDraw(0x39, x + 469, y + 20, 2, 171, list->top - 1, list->cursor, available, 10, 255);
        drawCmdCreateSprite(listBg, 0x3B, 0xE6FFFFFF, 0.0f, 0.0f, 472.0f, 173.0f, drawX, y + 19);
        headingY = y + 1;
        drawCmdCreateSprite(headRank, 0x3A, -1, 96.0f, 0.0f, 24.0f, 16.0f, x + 2, headingY);
        drawCmdCreateSprite(headName, 0x3A, -1, 72.0f, 32.0f, 80.0f, 16.0f, x + 38, headingY);
        drawCmdCreateSprite(headOwner, 0x3A, -1, 152.0f, 32.0f, 32.0f, 16.0f, x + 176, headingY);
        drawCmdCreateSprite(headLevel, 0x3A, -1, 104.0f, 16.0f, 48.0f, 16.0f, x + 232, headingY);
        drawCmdCreateSprite(headItem, 0x3A, -1, 0.0f, 48.0f, 64.0f, 16.0f, x + 363, headingY);
        totalCount = list->heldCount + list->stockCount;
        menuDrawDigits(totalCount, 0x3A, x + 124, y + 3);
        drawCmdCreateSprite(45, 0x39, -1, 128.0f, 0.0f, 8.0f, 12.0f, x + 134, y + 3);
        carry = itemGetPersonaCarryMax();
        menuDrawDigits(carry + itemGetPersonaStockMax(), 0x3A, x + 148, y + 3);

        textY = y + 21;
        rectY = textY;
        glyphY = textY;
        i = 0;
        do {
            u32 persona = list->rows[list->top + i];
            s32 glowY = textY - 1;
            const fclPersonaWork_t *entry;
            s32 color;
            s32 layer;
            s32 rank;
            u16 owner;
            u16 item;
            char *name;
            u32 limits[2];
            s8 rankByte;
            sysGameRec_t *sources[2];

            if (persona == 0xBBBBBBBB) {
                menuDrawLine(0x3A, x + 1, rectY - 1, x + 468, rectY - 1, 0xCA1E1AB9, 0xCA1E1AB9);
                menuDrawLine(0x3A, x + 1, rectY + 16, x + 468, rectY + 16, 0xCA1E1AB9, 0xCA1E1AB9);
                menuDrawRect(0x3B, x + 217, rectY, 78, 16, 0xE6000000, 0xE6000000, 0xE6000000, 0xE6000000);
                fontDrawStrCenter(fclPersonaCenterTable, 238, rectY, 14, 14, 0x37, 0xFF1E1AB9, -1, 36);
                goto nextRow;
            }

            limits[0] = itemGetPersonaCarryMax();
            limits[1] = itemGetPersonaStockMax();
            if (persona == fclPersonaDeleteNoneEntry.entry.id) {
                entry = &fclPersonaDeleteNoneEntry.entry;
            } else {
                const u32 *limit = limits;
                const fclPersonaWork_t (*group)[64] = fclPersonaWork;
                do {
                    u32 count = *limit;
                    if (count != 0) {
                        const fclPersonaWork_t *candidate = *group;
                        u32 j = 0;
                        do {
                            if (candidate->id == persona) {
                                entry = candidate;
                                goto foundEntry;
                            }
                            ++candidate;
                        } while (++j != count);
                    }
                    ++group;
                } while (++limit != limits + 2);
                entry = NULL;
            }
        foundEntry:
            if (entry == NULL || persona == 0 || persona >= 256) {
                menuDrawRect(0x3B, x + 217, rectY, 78, 16, 0xE6020220, 0xE6020220, 0xE6020220, 0xE6020220);
                goto nextRow;
            }

            owner = entry->owner;
            if (owner == 0x35) {
                color = -1;
            } else {
                drawCmdCreateSprite(ownerTex[owner - 0x36] + 58, 0x36, -1, 0.0f, 0.0f, 78.0f, 16.0f, x + 217, textY);
                color = 0xFF4B4B4B;
            }
            if (list->cursor == i) {
                if (color == -1) {
                    color = 0xFF27E072;
                }
                menuDrawPanelBg(0x39, x + 3, textY, 463, 16, list->cursorColor, owner == 0x35 ? 2 : 1);
            }
            layer = 0x3B;
            if (owner == 0x35) {
                rank = 0xE6020220;
            } else {
                rank = 0xFF03012E;
                if (list->cursor == i) {
                    layer = 0x37;
                }
            }
            menuDrawRect(layer, x + 217, rectY, 78, 16, rank, rank, rank, rank);
            menuDrawAmount((u8)datCharTable[persona & 0xFFF].level, 0x31, x + 25, textY + 2, color);
            name = datGetName(2, persona & 0xFF);
            fontDrawMesStr(name, x + 30, glyphY, 14, 14, 0x31, color, -1, 10);

            sources[0] = fclPersonaDeleteListSrcs.records[0];
            sources[1] = fclPersonaDeleteListSrcs.records[1];
            rankByte = sources[entry->value][entry->valueB].statusUnitFlags;
            rank = rankByte & 0xFFF;
            if (rank == 8) {
                s32 iconColor = color;
                if (color != 0xFF27E072) {
                    iconColor = color == 0xFF4B4B4B ? color : 0xFF1E1AB9;
                }
                drawCmdCreateSprite(masteredTex, 0x31, iconColor, 0.0f, 0.0f, 24.0f, 10.0f, x + 181, textY + 3);
            } else {
                menuDrawAmount(rank, 0x31, x + 209, textY + 2, color);
            }
            menuDrawSpriteGlow(rewardTex, 0x31, 0, 0, 15, 17, x + 301, glowY);
            item = fclPersonaItemTable[persona].item;
            if (rank == 8) {
                menuDrawItemName(item, 0x31, x + 324, textY, color);
            } else {
                fontDrawMesStr((char *)noItemText, x + 324, glyphY, 14, 14, 0x31, color, -1, 3);
            }
        nextRow:
            rectY += 17;
            glyphY += 17;
            textY += 17;
        } while (++i != 10);

        list->rowFrame++;
        if (list->rowFrame >= 41) {
            list->rowFrame = 0;
        }
        if (fclPersonaDeleteNextState == 9) {
            menuUpdateCursorBlink(&fclPersonaDeleteCursorAlpha.anim);
        } else if (list->flash) {
            if (menuRunFlashSyncUpdate(&fclPersonaDeleteCursorAlpha, &fclPersonaDeleteCursorFade) == 0) {
                list->flash = 0;
                list->cursorColor = 0;
            }
        }
    }

    if (fclPersonaDeleteListShown != 0) {
        char compatText[5][6] = {
            { 0x09, 0x85, 0x09, 0x42, 0xFF, 0xFF },
            { 0x11, 0x07, 0x01, 0x22, 0xFF, 0xFF },
            { 0x0F, 0x41, 0x0D, 0x4A, 0xFF, 0xFF },
            { 0x05, 0xAB, 0x01, 0x22, 0xFF, 0xFF },
            { 0x09, 0x85, 0x05, 0xAB, 0xFF, 0xFF },
        };
        u32 compatColors[5] = { 0xFFAC47FF, 0xFF00FFFF, 0xFF27E072, 0xFFE0BD00, 0xFF757575 };
        if (fclPersonaDeleteNextState == 9 || fclPersonaDeleteNextState == 3) {
            u32 persona = list->rows[list->top + list->cursor] & 0xFFF;
            for (i = 0; i < perPartyList.count; i++) {
                u32 x, y;
                s32 member;
                s32 grade;
                menuGetPartyStatusPos(i, &x, &y);
                member = sysGameWork.member[perPartyList.slot[i]].id - 1;
                grade = (datCharTable[persona].compat[member >> 1] >> ((member & 1) * 4)) & 0xF;
                drawCmdCreateSprite(0x6D, 0x22, -1, (4 - grade) * 11, 0.0f, 11.0f, 11.0f, (s32)x + 19, (s32)y + 25);
                fontDrawMesStr(compatText[grade], x + 34, y + 22, 14, 14, 0x22, compatColors[grade], -1, 2);
            }
        }
    }
    menuDrawFacilityPartyStatus();

    if (fclPersonaDeleteNextState == 5 && list->statusShown) {
        fclPersonaDeleteDrawBuf_t *draw = &fclPersonaDeleteDrawBuf;
        s32 x, y;
        s32 skillX, skillY;
        stsDrawStatusCard(0x34, draw->title.x >> 16, draw->title.y >> 16, 0, 1);
        stsDrawStatusParams(0, 0x38, draw->card.x >> 16, draw->card.y >> 16);
        stsDrawStatusPersonality(0x38, draw->help.x >> 16, draw->help.y >> 16, 0, 1);
        menuDrawCardFrameArg100(0x3B, draw->title.x >> 16, draw->title.y >> 16, 1);
        x = draw->card.x >> 16;
        y = draw->card.y >> 16;
        menuDrawParamFrameArg100(0x3A, x, y, 1);
        x = draw->help.x >> 16;
        y = draw->help.y >> 16;
        menuDrawPersonalityFrameArg100(0x3B, x, y, 1);
        skillX = draw->skill.x >> 16;
        skillY = draw->skill.y >> 16;
        menuDrawSkillListFrameArg100(0x23, skillX, skillY, 1);
        stsDrawSkillList(0x21, skillX, skillY, 0);
        if (list->skillHelpShown) {
            stsDrawSkillHelp(0x21, 54, 119, -1, 0);
        }
        if ((fclPersonaDeleteFlags & 3) == 3 || fclPersonaDeleteNextState == 9 || fclPersonaDeleteNextState == 3) {
            s32 ownerTex[6] = { 22, 25, 23, 24, 27, 26 };
            s32 x = list->cornerMove.x >> 16;
            s32 y = list->cornerMove.y >> 16;
            u16 persona;
            const datChar_t *data;

            if (menuGetBattlePartyStatusSetValueGet() != 0) {
                ownerTex[1] = 28;
            }
            if (fclPersonaDeleteUseStock) {
                persona = fclPersonaDeleteStockList[list->stockTop + list->stockCursor];
            } else {
                persona = fclPersonaDeleteHeldList[list->heldTop + list->heldCursor];
            }
            data = &datCharTable[persona & 0xFFF];
            for (i = 0; i < perPartyList.count; i++, y += 17) {
                sysGameRec_t *member = &sysGameWork.member[perPartyList.slot[i]];
                s32 id = member->id;
                s32 grade = 0;
                menuDrawRect(0x3B, x, y, 80, 19, 0x44FFFFFF, 0x44FFFFFF, 0x44FFFFFF, 0x44FFFFFF);
                menuDrawRect(0x3B, x + 1, y + 1, 78, 17, 0xFF03012E, 0xFF03012E, 0xFF03012E, 0xFF03012E);
                drawCmdCreateSprite(ownerTex[id - 1] + 58, 0x3A, -1, 0.0f, 0.0f, 78.0f, 16.0f, x + 3, y + 1);
                if (persona < 256) {
                    id = member->id - 1;
                    grade = 4 - ((data->compat[id >> 1] >> ((id & 1) * 4)) & 0xF);
                }
                drawCmdCreateSprite(0x6D, 0x3A, -1, grade * 11, 0.0f, 11.0f, 11.0f, x + 66, y + 3);
            }
        }
        if (list->arrowsShown) {
            drawCmdCreateSprite(0x68, 0x3B, 0xB3FFFFFF, 0.0f, 16.0f, 24.0f, 24.0f, 272.0f, 173.0f);
            drawCmdCreateSprite(0x68, 0x3B, 0xB3FFFFFF, 24.0f, 16.0f, 24.0f, 24.0f, 272.0f, 216.0f);
            if (list->arrowFrame >= 21) {
                drawCmdCreateSprite(0x68, 0x3B, -1, 0.0f, 16.0f, 24.0f, 24.0f, 272.0f, 173.0f);
                drawCmdCreateSprite(0x68, 0x3B, -1, 24.0f, 16.0f, 24.0f, 24.0f, 272.0f, 216.0f);
            }
            if (list->arrowFrame >= 41) {
                list->arrowFrame = 0;
            }
            list->arrowFrame++;
        }
        if (fclPersonaDeleteNextState == 5) {
            shopDrawPicture();
        }
    }

    switch (fclPersonaDeleteNextState) {
    case 9:
        drawButtonPrompt(0x14, 383, 6, 0);
        drawButtonPrompt(0x14, 335, 6, 13);
        drawButtonPrompt(0x14, 431, 6, 1);
        break;
    case 1:
    case 2:
        drawButtonPrompt(0x14, 335, 6, 13);
        drawButtonPrompt(0x14, 431, 6, 1);
        if (fclPersonaDeletePickCount != 0) {
            drawButtonPrompt(0x14, 383, 6, 0);
        } else {
            drawButtonPrompt(0x14, 383, 6, 14);
        }
        break;
    case 5:
        drawButtonPrompt(0x14, 431, 6, 1);
        if (list->skillHelpShown == 0) {
            drawButtonPrompt(0x14, 383, 6, 12);
        }
        break;
    case 0:
    case 3:
        drawButtonPrompt(0x14, 383, 6, 0);
        drawButtonPrompt(0x14, 431, 6, 1);
        break;
    }

    if (list->rewardShown) {
        s32 frame = list->rewardFrame;
        s32 y;
        u32 alpha;
        if (frame < 20) {
            alpha = 255;
            y = frame * -12.45f + 272.0f;
        } else {
            s32 fadeFrame = frame - 20;
            s32 remaining = (10 - fadeFrame) * 10;
            alpha = remaining * 255 / 100;
            y = fadeFrame * -13.6f + 23.0f;
        }
        drawCmdCreateSpriteDstAlpha(0x69, 0x13, (alpha << 24) | 0xFFFFFF, 0.0f, 0.0f, 480.0f, 225.0f, 0.0f, y);
    }
    if (fclPersonaDeleteNextState == 5 && fclPersonaDeleteStatusReady != 0) {
        s32 prevX = 356;
        if (fclPersonaDeletePrevPressed != 0) {
            fclPersonaDeletePrevPressed = 0;
            prevX = 354;
        }
        if (fclPersonaDeleteNextPressed != 0) {
            fclPersonaDeleteNextPressed = 0;
            menuDrawSpriteGlow(0x68, 0x3B, 0, 0, 16, 16, prevX, 24);
            menuDrawSpriteGlow(0x68, 0x3B, 16, 0, 32, 16, 456, 24);
        } else {
            menuDrawSpriteGlow(0x68, 0x3B, 0, 0, 16, 16, prevX, 24);
            menuDrawSpriteGlow(0x68, 0x3B, 16, 0, 32, 16, 454, 24);
        }
    }
    menuGaugeAnimStep();
}
#else
INCLUDE_ASM(fclPersonaDeleteDraw);
#endif

INCLUDE_DATA(fclPersonaDeletePick);
INCLUDE_DATA(fclPersonaWork);
INCLUDE_DATA(fclPersonaDeleteUseStock);
INCLUDE_DATA(fclPersonaCount);
INCLUDE_DATA(fclPersonaDeleteFlags);
INCLUDE_DATA(fclPersonaDeleteNextState);
INCLUDE_DATA(fclPersonaDeleteIndex);
INCLUDE_DATA(fclPersonaDeleteClearWorkUnreadG);
INCLUDE_DATA(fclPersonaDeleteMesStep);
INCLUDE_DATA(fclPersonaDeleteDrawBuf);
INCLUDE_DATA(fclPersonaDeleteTitleMove);
INCLUDE_DATA(fclPersonaDeleteCardMove);
INCLUDE_DATA(D_08D18CC9);
INCLUDE_DATA(fclPersonaDeleteHelpMove);
INCLUDE_DATA(D_08D18CFD);
INCLUDE_DATA(fclPersonaDeleteSkillMove);
INCLUDE_DATA(D_08D18D31);
INCLUDE_DATA(fclPersonaDeleteListBuilt);
INCLUDE_DATA(D_08D18DD4);
INCLUDE_DATA(fclPersonaDeleteHeldCount);
INCLUDE_DATA(fclPersonaDeleteStockCount);
INCLUDE_DATA(fclPersonaDeleteCursorAlpha);
INCLUDE_DATA(fclPersonaDeleteCursorFade);
INCLUDE_DATA(D_08D18E1C);
INCLUDE_DATA(fclPersonaDeleteRows);
INCLUDE_DATA(fclPersonaDeleteLeftMove);
INCLUDE_DATA(fclPersonaDeleteRightMove);
INCLUDE_DATA(fclPersonaDeleteCornerMove);
INCLUDE_DATA(D_08D18F9D);
INCLUDE_DATA(fclPersonaDeleteListMove);
INCLUDE_DATA(D_08D19004);

INCLUDE_ASM(fclPersonaDeleteListUpdate);
INCLUDE_ASM(qstShopMain);

void qstShopStateInitNopId7(void)
{
}

INCLUDE_ASM(qstShopEndUpdate);

void qstShopEndInit(void)
{
    evtPlaceNameSetMode(2);
}

void qstShopOpenInit(void)
{
}

void qstShopStateInitNopId2(void)
{
}

INCLUDE_DATA(qstMsRemoved);

s32 qstGetMsRemoved(void)
{
    return qstMsRemoved;
}

void qstShopNoticeInit(void)
{
    qstFirstQuestBought = 0;
}

void qstSetSelectedQuest(s32 quest)
{
    qstSelectedQuest = quest;
}

INCLUDE_DATA(qstShopHelp);

INCLUDE_ASM(qstShopExitUpdate);
INCLUDE_ASM(qstShopNoMoneyInit);
INCLUDE_ASM(qstShopNoMoneyUpdate);

void qstShopNoMoneyUpdateNop(void)
{
}

INCLUDE_ASM(qstInitClearCount);
INCLUDE_ASM(qstSetRankReg);
INCLUDE_ASM(qstSetResultReg);

void qstSetResult(s32 result)
{
    qstResult = result;
}

void qstPlaySe(void)
{
    sndPlaySe(0, 256);
}

s32 qstGetResult(void)
{
    return qstResult;
}

s32 qstGetSelectedQuest(void)
{
    return qstSelectedQuest;
}

void *qstGetQuestData(void)
{
    return qstQuestData;
}

void shopFacilityInitNopId27(void)
{
}

void shopFacilityUpdateNopId27(void)
{
}

void qstInitSaveHeaders(void)
{
    memset(qstSaveHeaders, 0, 0xC800);
    qstSaveCount[0] = 0;
    qstSaveCount[1] = 0;
    qstMsRemoved = 0;
}

INCLUDE_ASM(qstClearSaveHeaders);
INCLUDE_ASM(qstGetSaveHeader);
INCLUDE_ASM(qstLoadSave);

void qstDrawDialog(void)
{
    menuDialogDraw(32);
}

INCLUDE_DATA(qstMesOk);
INCLUDE_DATA(qstMesMsRemoved);
INCLUDE_DATA(qstShopStateTable);
INCLUDE_DATA(D_08CAF188);

INCLUDE_ASM(qstShowMsRemovedDialog);

s32 qstGetBoughtKind(void)
{
    return qstBoughtKind;
}

INCLUDE_DATA(lit_F136_08c130cc);
INCLUDE_DATA(lit_F112_08c130d0);
INCLUDE_DATA(lit_F56_08c130d4);
INCLUDE_DATA(lit_F16_08c130d8);
INCLUDE_DATA(lit_F128_08c130dc);
INCLUDE_DATA(lit_F64_08c130e0);
INCLUDE_DATA(lit_F104_08c130e4);
INCLUDE_DATA(lit_F32_08c130e8);
INCLUDE_DATA(lit_F80_08c130ec);
INCLUDE_DATA(lit_F208_08c130f0);
INCLUDE_DATA(lit_F152_08c130f4);
INCLUDE_DATA(lit_F192_08c130f8);

#ifdef NON_MATCHING
/* block layout, stack spills, and float/data relocations (689 words differ) */
void qstShopDraw(void)
{
    if (qstLoading[0] != 0)
        return;
    if (qstShopNextState[0] == 2) {
        drawButtonPrompt(20, 383, 6, 0);
        drawButtonPrompt(20, 431, 6, 1);
    }
    if (qstGuideShown != 0) {
        drawButtonPrompt(20, 383, 6, 0);
        drawButtonPrompt(20, 431, 6, 1);
    }
    if (qstShopNextState[0] != 0 && qstListShown != 0) {
        s32 opacity = qstListMove.move.alpha >> 16;
        s32 x = qstListMove.move.x >> 16;
        s32 y = qstListMove.move.y >> 16;
        u32 panel, alpha, white, frame, header, selected, dim;
        s16 bodyY, edgeX;
        f32 spriteY;
        s32 rows;

        if (qstPanelsClosing != 0)
            opacity = 100 - opacity;
        panel = (u32)(opacity * 229 / 100) << 24;
        alpha = (u32)(opacity * 255 / 100) << 24;
        white = alpha | 0xFFFFFF;
        header = panel | 0x3C38D7;
        frame = panel | 0x1E1AB9;
        selected = alpha | 0x27E072;
        dim = alpha | 0x4B4B4B;
        bodyY = y + 19;
        menuDrawRect(60, x, y, 400, 17, header, header, header, header);
        menuDrawFrame(59, x, y, 400, 17, frame);
        menuDrawFrame(59, x, bodyY, 400, 155, frame);
        edgeX = x + 397;
        menuDrawLine(59, edgeX, y + 20, edgeX, y + 174, frame, frame);
        menuDrawRect(60, x, bodyY, 400, 155, panel, panel, panel, panel);
        spriteY = y + 1;
        drawCmdCreateSprite(118, 57, white, 136.0f, 112.0f, 56.0f, 16.0f, x + 121, spriteY);
        drawCmdCreateSprite(118, 57, white, 0.0f, 128.0f, 64.0f, 16.0f, x + 317, spriteY);
        shopSetCountArrowsDraw(60, x + 398, y + 20, 2, 154, qstListTop, qstListCursor,
                               qstListCount - 1, qstListRows, 255);
        rows = qstListRows;
        if (rows > 0) {
            s16 top = qstListTop;
            s32 id = qstListIndex[top];
            if (id != -1 && rows - 1 >= 0) {
                s32 row = 0;
                s16 nameX = x + 9;
                s32 amountX = x + 389;
                s32 rowY = 110;
                do {
                    qstListMove_t *quest = &qstQuests[id];
                    s32 price = quest->price;
                    u32 color = dim;
                    s32 cursorStyle = 1;
                    if (sysGameWork.money >= price) {
                        color = 0xFFFFFFFF;
                        cursorStyle = 2;
                    }
                    if (top == 0 && row == 0 && qstListCount == 53) {
                        color = dim;
                        cursorStyle = 1;
                    }
                    if (row == qstListCursor) {
                        menuDrawPanelBg(59, x + 3, rowY, 392, 16, qstCursorAlpha.anim, cursorStyle);
                        if (color == 0xFFFFFFFF)
                            color = selected;
                    }
                    fontDrawStr((char *)quest->title, nameX, rowY, 14, 14, 58, color, -1, 32);
                    menuDrawAmount(price, 58, amountX, rowY + 2, color);
                    row++;
                    rows = qstListRows;
                    if (row >= rows)
                        break;
                    top = qstListTop;
                    id = qstListIndex[top + row];
                    if (id == -1)
                        break;
                    rowY += 17;
                } while (rows - 1 >= 0);
            }
        }
        if (qstCursorFadeOn != 0) {
            if (menuRunFlashSyncUpdate(&qstCursorAlpha, qstCursorFade) == 0) {
                qstCursorAlpha.anim = 0;
                qstCursorFade[0] = 0;
            }
        } else if (qstShopNextState[0] == 2) {
            menuUpdateCursorBlink(&qstCursorAlpha.anim);
        }
        if (qstCursorFade[0] != 0 && menuRunFlashSyncUpdate(&qstCursorAlpha, qstCursorFade) == 0) {
            qstCursorFade[0] = 0;
            qstCursorAlpha.anim = 0;
        }
    }
    if (qstShopNextState[0] != 0 && qstListShown != 0) {
        s32 opacity = qstDetailMove.alpha >> 16;
        s32 x = qstDetailMove.x >> 16;
        s32 y = qstDetailMove.y >> 16;
        u32 alpha, panel, header, white, description, descFrame, descLabel, levelFrame, levelPanel, levelLabel;
        s32 id;

        if (qstPanelsClosing != 0)
            opacity = 100 - opacity;
        panel = (u32)(opacity * 229 / 100) << 24;
        alpha = (u32)(opacity * 255 / 100) << 24;
        description = alpha | 0x4548A0;
        header = panel | 0x3C38D7;
        white = alpha | 0xFFFFFF;
        descFrame = panel | 0x07084F;
        levelPanel = panel | 0x3B4184;
        levelFrame = panel | 0x292B6C;
        id = qstListIndex[qstListTop + qstListCursor];
        levelLabel = alpha | 0x0A0E2A;
        descLabel = panel | 0x101160;
        if (id != -1) {
            qstListMove_t *quest = &qstQuests[id];
            s16 levelX, titleY, descY, textX;
            s32 spriteY;
            u8 level;

            menuDrawRect(59, x, y, 200, 17, panel, panel, panel, panel);
            menuDrawFrame(57, x, y, 200, 17, panel | 0x1E1AB9);
            spriteY = y + 1;
            levelX = x + 202;
            menuDrawRect(58, x, y, 52, 17, header, header, header, header);
            drawCmdCreateSprite(118, 56, white, 104.0f, 112.0f, 32.0f, 16.0f, x + 9, spriteY);
            textX = x + 56;
            titleY = y + 1;
            fontDrawStr((char *)quest->author, textX, titleY, 14, 14, 57, white, -1, 10);
            level = quest->level;
            menuDrawRect(59, levelX, titleY, 138, 16, panel, panel, panel, panel);
            menuDrawFrame(57, levelX, y, 138, 17, levelFrame);
            menuDrawRect(58, levelX, titleY, 82, 16, levelPanel, levelPanel, levelPanel, levelPanel);
            drawCmdCreateSprite(228, 56, levelLabel, 80.0f, 208.0f, 80.0f, 16.0f, x + 203, spriteY);
            if (level != 0)
                fontDrawNumber(level, 57, level < 10 ? x + 305 : x + 312, spriteY, white);
            else
                fontDrawStr(qstShopStrTable, x + 298, y, 14, 14, 57, white, -1, 2);
            descY = y + 19;
            menuDrawRect(59, x, descY, 340, 34, panel, panel, panel, panel);
            menuDrawFrame(57, x, descY, 340, 34, descFrame);
            menuDrawRect(58, x, descY, 52, 34, descLabel, descLabel, descLabel, descLabel);
            drawCmdCreateSprite(228, 56, description, 152.0f, 192.0f, 56.0f, 16.0f, x - 2, y + 28);
            fontDrawStr((char *)quest->desc, textX, descY + 1, 14, 17, 57, description, -1, 256);
        }
    }
    menuDialogDraw(23);
    if (qstShopFlags & 4) {
        u32 shade;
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
                shade = (u32)(u8)shopDrawOneTimeListCountB.count << 24;
                menuDrawRect(28, 0, 0, 480, 272, shade, shade, shade, shade);
                return;
            }
        }
        shade = (u32)(u8)shopDrawOneTimeListCountB.count << 24;
        menuDrawRect(28, 0, 0, 480, 272, shade, shade, shade, shade);
    }
}
#else
INCLUDE_ASM(qstShopDraw);
#endif

INCLUDE_ASM(qstShopConfirmInit);
INCLUDE_DATA(qstShopListHelp);
INCLUDE_DATA(qstShopExitHelp);

INCLUDE_ASM(qstShopConfirmUpdate);
INCLUDE_ASM(qstShopInit);
INCLUDE_ASM(qstClearSelection);
INCLUDE_ASM(qstCommitSelection);

INCLUDE_DATA(lit_F6p4_08c130fc);

#ifdef NON_MATCHING
/* branch merging, register allocation and float pool (653 words differ, 629/661 words) */
void qstShopNoticeUpdate(void)
{
    s32 page = 0;
    s32 closingPage = 0;
    s32 time = 0;
    f32 shade = 0.0f;
    s32 choice = 1;
    s32 cancel = 0;
    s32 directionHeld = 0;
    s32 blink = 0;
    s32 nextChoice;
    u32 color;

    for (;;) {
        color = (u32)(s32)(shade * 6.4f) << 24;
        menuDrawRect(23, 0, 26, 480, 272, color, color, color, color);
        if (page != 0 && page < 4) {
            menuDrawWaitIcon(21, 446, 159, -1, 0xFF157B35);
        }
        if (page == 0) {
            menuDrawNoticeWindow(22, time++, 20, qstShopNoticeMesPartyStatus,
                                 qstShopNoticeMesItems, qstShopNoticeMesExpAnalyze,
                                 qstShopNoticeMesCarryOver, 0);
            if (time < 20) {
                shade = (f32)time;
                sysWaitFrame(0);
                continue;
            }
            time = 20;
            page = 1;
            shade = (f32)time;
            if (sysPadCheckTrigger(0x4000)) {
                goto closeFromPage;
            }
            goto waitFrame;
        } else if (page == 1) {
            menuDrawNoticeWindow(22, time, 20, qstShopNoticeMesPartyStatus,
                                 qstShopNoticeMesItems, qstShopNoticeMesExpAnalyze,
                                 qstShopNoticeMesCarryOver, 0);
            if (sysPadCheckTrigger(0x2000)) {
                sndPlaySe(0, 0);
                page = 2;
                goto checkCancel;
            }
        } else if (page == 2) {
            menuDrawNoticeWindow(22, time, 20, qstShopNoticeMesNoSave,
                                 qstShopNoticeMesClearTime, qstShopNoticeMesLongTime, NULL, 0);
            if (sysPadCheckTrigger(0x2000)) {
                sndPlaySe(0, 0);
                page = 3;
                goto checkCancel;
            }
        } else if (page == 3) {
            menuDrawNoticeWindow(22, time, 20, qstShopNoticeMesOffensive,
                                 qstShopNoticeMesMayBeUsed, qstShopNoticeMesQuitSystem,
                                 qstShopNoticeMesSelectRetire, 0);
            if (sysPadCheckTrigger(0x2000)) {
                sndPlaySe(0, 0);
                page = 4;
                sysWaitFrame(0);
                continue;
            }
        } else if (page == 4) {
            menuDrawNoticeWindow(22, time, 20, qstShopNoticeMesAgree, NULL, NULL, NULL, 0);
            if (choice == 0) {
                menuDrawPanelBg(22, 210, 135, 60, 19, blink, 2);
                fontDrawStr(qstShopNoticeMesYes, 227, 136, 14, 14, 21, 0xFF27E072, -1, 32);
                fontDrawStr(qstShopNoticeMesNo, 221, 155, 14, 14, 21, -1, -1, 32);
            } else {
                menuDrawPanelBg(22, 210, 154, 60, 19, blink, 2);
                fontDrawStr(qstShopNoticeMesYes, 227, 136, 14, 14, 21, -1, -1, 32);
                fontDrawStr(qstShopNoticeMesNo, 221, 155, 14, 14, 21, 0xFF27E072, -1, 32);
            }
            menuUpdateCursorBlink(&blink);
            if (sysPadCheckTrigger(0x2000)) {
                sndPlaySe(0, 0);
                if (choice == 0) {
                    page = 5;
                    closingPage = 4;
                    cancel = 0;
                    sysWaitFrame(0);
                    continue;
                }
                page = 5;
                closingPage = 4;
                cancel = 1;
                sysWaitFrame(0);
                continue;
            } else if (sysPadCheckTrigger(0x4000)) {
                sndPlaySe(0, 1);
                page = 5;
                closingPage = 4;
                cancel = 1;
                sysWaitFrame(0);
                continue;
            } else if (sysPadCheckRepeat(0x10)) {
                nextChoice = choice - 1;
                if (nextChoice < 0) {
                    nextChoice = directionHeld == 0;
                }
                directionHeld = 1;
                if (nextChoice != choice) {
                    sndPlaySe(0, 2);
                    choice = nextChoice;
                    sysWaitFrame(0);
                    continue;
                }
            } else if (sysPadCheckRepeat(0x40)) {
                nextChoice = choice + 1;
                if (nextChoice >= 2) {
                    nextChoice = 1;
                    if (directionHeld == 0) {
                        /* Wrapping down sounds once here and again when the choice changes. */
                        sndPlaySe(0, 2);
                        nextChoice = 0;
                    }
                }
                directionHeld = 1;
                if (nextChoice != choice) {
                    sndPlaySe(0, 2);
                    choice = nextChoice;
                    sysWaitFrame(0);
                    continue;
                }
            } else if (sysPadCheckRepeat(0x80)) {
                if (choice != 0) {
                    sndPlaySe(0, 2);
                    choice = 0;
                    sysWaitFrame(0);
                    continue;
                }
            } else if (sysPadCheckRepeat(0x20)) {
                if (choice != 1) {
                    sndPlaySe(0, 2);
                    choice = 1;
                    sysWaitFrame(0);
                    continue;
                }
            } else if (!sysPadCheckHeld(0x10) && !sysPadCheckHeld(0x40)) {
                directionHeld = 0;
                sysWaitFrame(0);
                continue;
            }
        } else if (page == 5) {
            if (closingPage == 2) {
                menuDrawNoticeWindow(22, time, 20, qstShopNoticeMesNoSave,
                                     qstShopNoticeMesClearTime, qstShopNoticeMesLongTime, NULL, 1);
            } else if (closingPage >= 3) {
                if (closingPage == 3) {
                    menuDrawNoticeWindow(22, time, 20, qstShopNoticeMesOffensive,
                                         qstShopNoticeMesMayBeUsed, qstShopNoticeMesQuitSystem,
                                         qstShopNoticeMesSelectRetire, 1);
                } else if (closingPage == 4) {
                    menuDrawNoticeWindow(22, time--, 20, qstShopNoticeMesAgree, NULL, NULL, NULL, 1);
                    if (time <= 0) {
                        goto updateShade;
                    }
                    break;
                }
            } else if (closingPage == 1) {
                menuDrawNoticeWindow(22, time, 20, qstShopNoticeMesPartyStatus,
                                     qstShopNoticeMesItems, qstShopNoticeMesExpAnalyze,
                                     qstShopNoticeMesCarryOver, 1);
            }
            if (--time > 0) {
                break;
            }
        updateShade:
            shade = (f32)time;
            sysWaitFrame(0);
            continue;
        }

        if (page == 0) {
            goto waitFrame;
        }
        if (page >= 4) {
            goto waitFrame;
        }
    checkCancel:
        if (sysPadCheckTrigger(0x4000)) {
        closeFromPage:
            sndPlaySe(0, 1);
            closingPage = page;
            cancel = 1;
            page = 5;
            sysWaitFrame(0);
            continue;
        }
    waitFrame:
        sysWaitFrame(0);
    }

    if (cancel != 0) {
        if (cancel == 1) {
            goto abortPurchase;
        }
        return;
    }
    if (qstMsRemoved == 0) {
        s32 mode = qstShopMode;
        if (mode == 0) {
            s32 index = qstListIndex[qstListTop + qstListCursor];
            qstSelectedQuest = qstBuiltinKind[index];
            if (index == 0) {
                qstFirstQuestBought = 1;
            }
        } else {
            qstSelectedQuest = qstListIndex[qstListTop + qstListCursor];
        }
        qstQuestData = NULL;
        if (qstBuiltinCount != 0 && qstBuiltinCount - 1 >= qstListIndex[qstListTop + qstListCursor]) {
            goto charge;
        }
        if (mode == 0) {
            goto charge;
        }
        if ((u32)(mode - 1) < 2 || mode == 3) {
            qstFiles_t *file = qstFiles[qstListIndex[qstListTop + qstListCursor]];
            u32 size = file->valueD;
            qstQuestData = sysMemZalloc(size);
            memcpy(qstQuestData, file, size);
        }
    charge:
        menuCountMoneyDelta(1);
        qstBoughtKind = qstShopMode + 1;
        qstShopNextState[0] = 6;
        return;
    }
abortPurchase:
    menuSetMoneyDelta(0);
    shopSetAltPicMode(0);
    evtMesBoxClose();
    qstShopFlags &= ~4;
    shopDrawOneTimeListValueB[0] = -1;
    shopDrawOneTimeListValueB[2] = 0;
    while (qstSetNpcFlagGet() != 0) {
        sysWaitFrame(0);
    }
    if ((u32)(qstShopMode - 1) < 2) {
        shopClearMoneyWinText();
        qstShopNextState[0] = 0;
        return;
    }
    qstShopHelp = qstShopListHelp;
    menuMoneyWinSetText(qstShopListHelp);
    qstShopNextState[0] = 2;
}
#else
INCLUDE_ASM(qstShopNoticeUpdate);
#endif

void qstCheckMemoryStick(void)
{
    u32 status[4];

    if ((qstSaveCount[0] || qstSaveCount[1]) &&
        (sceIoDevctl(lit_SFatms0_08c16ce0, 0x2425823, NULL, 0, status, 4) < 0 || status[0] != 1))
        qstMsRemoved = 1;
}

INCLUDE_ASM(qstShopCloseInit);
INCLUDE_ASM(qstScanSaves);
INCLUDE_ASM(qstShopOpenUpdate);
INCLUDE_ASM(qstShopCloseUpdate);
INCLUDE_ASM(qstBuyInput);
INCLUDE_ASM(qstShopLoadInit);

INCLUDE_DATA(D_08CAF1A0);
INCLUDE_DATA(qstShopExitHelp_QuestTermsAndAgreement);
INCLUDE_DATA(qstShopListHelpBuf);
INCLUDE_DATA(qstShopText_SelectGenre);
INCLUDE_DATA(qstShopText_SelectMenu);
INCLUDE_DATA(qstShopNoticeMesNo);
INCLUDE_DATA(qstShopNoticeMesYes);
INCLUDE_DATA(qstShopNoticeMesAgree);
INCLUDE_DATA(qstShopNoticeMesSelectRetire);
INCLUDE_DATA(qstShopNoticeMesQuitSystem);
INCLUDE_DATA(qstShopNoticeMesMayBeUsed);
INCLUDE_DATA(D_08CAF2A9);
INCLUDE_DATA(qstShopNoticeMesOffensive);
INCLUDE_DATA(qstShopNoticeMesLongTime);
INCLUDE_DATA(D_08CAF307);
INCLUDE_DATA(qstShopNoticeMesClearTime);
INCLUDE_DATA(qstShopNoticeMesNoSave);
INCLUDE_DATA(qstShopNoticeMesCarryOver);
INCLUDE_DATA(qstShopNoticeMesExpAnalyze);
INCLUDE_DATA(qstShopNoticeMesItems);
INCLUDE_DATA(qstShopNoticeMesPartyStatus);
INCLUDE_DATA(qstShopPersonaThiefDesc);
INCLUDE_DATA(qstShopPersonaThiefAuthor);
INCLUDE_DATA(qstShopPersonaThiefTitle);
INCLUDE_DATA(qstShopCharismaLatterDesc);
INCLUDE_DATA(qstShopCharismaLatterAuthor);
INCLUDE_DATA(qstShopCharismaLatterTitle);
INCLUDE_DATA(qstShopCharismaFormerDesc);
INCLUDE_DATA(qstShopCharismaFormerAuthor);
INCLUDE_DATA(qstShopCharismaFormerTitle);
INCLUDE_DATA(qstShopMesYesNo);
INCLUDE_DATA(D_08CAF59E);
INCLUDE_DATA(qstShopMesAgree);
INCLUDE_DATA(D_08CAF5AE);
INCLUDE_DATA(qstShopStrTable);
INCLUDE_DATA(qstEdatKey);
INCLUDE_DATA(qstGuideTextures);
INCLUDE_DATA(D_08D19048);
INCLUDE_DATA(qstSaveCount);
INCLUDE_DATA(D_08D19060);
INCLUDE_DATA(qstSaveHeaders);
INCLUDE_DATA(D_08D20C77);
INCLUDE_DATA(qstEdatPath);
INCLUDE_DATA(qstQuestData);
INCLUDE_DATA(qstFileCount);
INCLUDE_DATA(qstFileSizes);
INCLUDE_DATA(qstFiles);
INCLUDE_DATA(qstLoading);
INCLUDE_DATA(qstShopLoadInitUnread);
INCLUDE_DATA(qstShopFlag);
INCLUDE_DATA(qstCursorFadeOn);
INCLUDE_DATA(qstCursorFade);
INCLUDE_DATA(qstCursorAlpha);
INCLUDE_DATA(qstListCursor);
INCLUDE_DATA(qstListTop);
INCLUDE_DATA(qstListCount);
INCLUDE_DATA(qstListRows);
INCLUDE_DATA(qstBuiltinCount);
INCLUDE_DATA(qstDetailMove);
INCLUDE_DATA(qstListMove);
INCLUDE_DATA(qstPanelsClosing);
INCLUDE_DATA(qstListShown);
INCLUDE_DATA(qstQuests);
INCLUDE_DATA(D_08D25BB0);
INCLUDE_DATA(qstListIndex);
INCLUDE_DATA(D_08D2681C);
INCLUDE_DATA(qstShopNextState);
INCLUDE_DATA(qstShopState);
INCLUDE_DATA(qstBuiltinKind);
INCLUDE_DATA(qstShopFlags);
INCLUDE_DATA(qstLoadFlags);
INCLUDE_DATA(qstGuideShown);
INCLUDE_DATA(qstFirstQuestBought);
INCLUDE_DATA(qstSelectedQuest);
INCLUDE_DATA(qstResult);
INCLUDE_DATA(qstBoughtKind);
INCLUDE_DATA(qstShopMode);
INCLUDE_DATA(qstScrStatus);
INCLUDE_DATA(lit_F464_08c13100);
INCLUDE_DATA(lit_F232_08c13104);
INCLUDE_DATA(lit_F8_08c13108);
INCLUDE_DATA(lit_F32_08c1310c);
INCLUDE_DATA(qstShopLoadUpdateValueB);
INCLUDE_DATA(D_08C13114);
INCLUDE_DATA(lit_InitShopLoadUpdate_08c13118);
INCLUDE_DATA(lit_InitShopLoadUpdate_08c1311c);
INCLUDE_DATA(lit_InitShopLoadUpdate_08c13120);

#ifdef NON_MATCHING
/* register/scheduling and block layout; literal and pointer tables in a non-data unit (1125 words differ; size 1234 vs 1223) */
void qstShopLoadUpdate(void)
{
    enum { SAVE_BUFFER_SIZE = 0x12C000 };
    qstShopLoadUpdateWork_t load;
    u32 *guideFile;
    void *data;
    u32 size;
    s32 mode = scrGetWorkReg(5) % 600;
    qstShopMode = mode;

    if (mode == 0) {
        goto builtinQuests;
    }
    if (mode == 1) {
        goto loadSave;
    }
    if (mode == 2) {
        goto checkout;
    }
    if (mode == 3) {
        goto loadEdat;
    }
    return;

builtinQuests:
    {
        qstListMove_t *entry;
        qstWaitForNpcClose();
        qstListShown = 1;
        qstListCount = 0;

        entry = qstFindFreeShopEntry(NULL);
        if (entry == NULL) {
            entry = &qstListMove.fallback;
        }
        entry->title = sysMemZalloc(22);
        entry->author = sysMemZalloc(10);
        entry->desc = sysMemZalloc(76);
        memcpy(entry->title, qstShopCharismaFormerTitle, 22);
        memcpy(entry->author, qstShopCharismaFormerAuthor, 10);
        memcpy(entry->desc, qstShopCharismaFormerDesc, 76);
        entry->level = 30;
        entry->price = 1000;
        entry->valueB = 10000;
        entry->value = 0;
        qstBuiltinCount++;
        qstBuiltinKind[qstListCount++] = 0;

        if (sysGameWork.commitSelectionFlag != 0) {
            entry = qstFindFreeShopEntry(NULL);
            if (entry == NULL) {
                entry = &qstListMove.fallback;
            }
            entry->title = sysMemZalloc(22);
            entry->author = sysMemZalloc(10);
            entry->desc = sysMemZalloc(82);
            memcpy(entry->title, qstShopCharismaLatterTitle, 22);
            memcpy(entry->author, qstShopCharismaLatterAuthor, 10);
            memcpy(entry->desc, qstShopCharismaLatterDesc, 82);
            entry->level = 30;
            entry->price = 1000;
            entry->valueB = 10000;
            entry->value = 0;
            qstBuiltinCount++;
            qstBuiltinKind[qstListCount++] = 2;
        }

        entry = qstFindFreeShopEntry(NULL);
        if (entry == NULL) {
            entry = &qstListMove.fallback;
        }
        entry->title = sysMemZalloc(14);
        entry->author = sysMemZalloc(10);
        entry->desc = sysMemZalloc(80);
        memcpy(entry->title, qstShopPersonaThiefTitle, 14);
        memcpy(entry->author, qstShopPersonaThiefAuthor, 10);
        memcpy(entry->desc, qstShopPersonaThiefDesc, 80);
        entry->level = 70;
        entry->price = 1000;
        entry->valueB = 10000;
        qstShopNextState[0] = 1;
        entry->value = 0;
        qstBuiltinCount++;
        qstLoadFlags |= 4;
        qstBuiltinKind[qstListCount++] = 1;
        return;
    }
loadSave:
    {
        ttlQuestNetLoadDataWork_t *saveBuffer;
        saveKind_t kind;
        s32 result;

        if (sysFlags.data[0x402] == 0) {
            s32 i;
            s32 height = 0;
            s32 alpha = 0;
            s32 cancelled = 0;
            s32 accepted = 0;

            qstGuideShown = mode;
            qstShopHelp = D_08CAF1A0;
            menuMoneyWinSetText(qstShopHelp);
            qstWaitForNpcClose();
            fileLoadByIdWait(0x2AF9, &guideFile, &size, 0, 0x51F90);
            for (i = 0; i < 6; i++) {
                qstGuideTextures[i] = drawFindFreePictureSlot();
                drawLoadPictureFile(guideFile, qstGuideTextures[i], i);
            }
            fileFreeBuf(guideFile);
            menuMoneyWinStartClose();

            for (;;) {
                u32 color;
                s32 *textures;
                s32 ready;

                height += 22;
                alpha += 32;
                if (height > 204) {
                    height = 204;
                }
                if (alpha > 255) {
                    alpha = 255;
                }
                ready = (height == 204) & (alpha == 255);
                textures = qstShopLoadUpdateValueB;
                color = ((u32)alpha << 24) | 0xFFFFFF;
                for (;;) {
                    menuDrawVBar(0x18, 8, 32, height);
                    drawCmdCreateSprite(textures[5], 0x17, color, 0.0f, 0.0f, 464.0f, 232.0f, 8.0f, 32.0f);
                    sysWaitFrame(0);
                    if (!ready) {
                        break;
                    }
                    if (sysPadCheckTrigger(0x4000) != 0) {
                        sndPlaySe(0, 1);
                        menuMoneyWinStartMove(3);
                        cancelled = 1;
                        break;
                    }
                    if (sysPadCheckTrigger(0x2000) != 0) {
                        sndPlaySe(0, 0);
                        break;
                    }
                }
                if (ready) {
                    break;
                }
            }

            for (i = 0; i < 6; i++) {
                drawFreePicture(qstGuideTextures[i]);
            }
            if (!cancelled) {
                menuDialogInitYesNo(0);
                accepted = menuDialogRunYesNo(&qstShopMesAgree, &qstShopMesYesNo, 0) == 1;
                menuMoneyWinStartMove(3);
            }
            if (!accepted) {
                qstFreeShopFiles();
                qstGuideShown = 0;
                shopSetMoneyWinBuyText();
                qstShopNextState[0] = 7;
                return;
            }
        } else {
            qstWaitForNpcClose();
        }

        if (sysFlags.data[0x402] == 0) {
            drawFadeOutBlack(16);
            drawFadeWait();
            qstGuideShown = 0;
            shopClearMoneyWinText();
            sysFlags.data[0x402] = 1;
            saveAutoSave(SAVE_KIND_SYSI);
            drawFadeInBlack(16);
            drawFadeWait();
        }

        qstListShown = 0;
        qstLoading[0] = 1;
        saveBuffer = sysMemZalloc(SAVE_BUFFER_SIZE);
        saveSetDataBuf(saveBuffer, SAVE_BUFFER_SIZE);
        kind = qstShopMode == 1 ? SAVE_KIND_QF : SAVE_KIND_FD;
        do {
            sysWaitFrame(0);
            result = saveLoadMain(kind);
        } while (result == 0);

        if (result == 1) {
            s32 index;
            qstListMove_t *entry;
            if (saveBuffer->size == 0) {
                saveBuffer->size = SAVE_BUFFER_SIZE;
            }
            size = saveBuffer->size;
            data = sysMemZalloc(size);
            entry = qstFindFreeShopEntry(&index);
            if (entry == NULL) {
                entry = &qstListMove.fallback;
            }
            memcpy(data, saveBuffer, size);
            qstFileCount++;
            if (index == -1) {
                qstFileSizes[52].overflowFile = data;
            } else {
                qstFiles[index] = data;
            }
            qstListCount = 1;
            qstListTop = 0;
            qstListCursor = 0;
            qstReadShopEntry(entry, &load, data);
            entry->valueB = 0;
            entry->level = load.level;
            entry->value = load.value;
            entry->price = load.price;
            if (entry->value < 0) {
                entry->value = 0;
            }
            if (entry->value >= 3) {
                entry->value = 1;
            }
            if (entry->level >= 100) {
                entry->level = 0;
            }
            if (entry->price < 0) {
                entry->price = 0;
            }
            if (entry->price > 0x18B82000) {
                entry->price = 0x18B82000;
            }
        }
        if (saveBuffer != NULL) {
            sysMemFree(saveBuffer);
        }
        qstLoading[0] = 0;
        if ((u8)result != 1) {
            qstShopNextState[0] = 3;
            return;
        }
        menuSetMoneyDelta(-qstQuests[qstListIndex[qstListTop + qstListCursor]].price);
        if (sysGameWork.money >= qstQuests[qstListIndex[qstListTop + qstListCursor]].price) {
            shopSetCheckoutLabel();
            qstShopNextState[0] = 4;
            return;
        }
        /* Not enough money: use the same exit as mode 2. */
    }
checkout:
    shopSetCheckoutLabel();
    qstShopNextState[0] = 9;
    return;

loadEdat:
    {
        qstListCount = 0;
        data = NULL;
        for (;;) {
            char *message = NULL;
            s32 number;
            s32 found = 0;
            s32 corrupt = 0;
            s32 error = 0;
            s32 i;

            for (number = 1; number <= 15; number++) {
                s32 result;
                sprintf(qstEdatPath, "ms0:/PSP/GAME/NPJH50329/quest%02d.EDAT", number);
                data = NULL;
                result = fileLoadDrmFile(qstEdatPath, qstEdatKey, &data, &size, 0);
                if (result == 1) {
                    ttlQuestNetLoadDataWork_t *file = data;
                    qstListMove_t *entry;
                    s32 index;
                    file->size = size;
                    entry = qstFindFreeShopEntry(&index);
                    if (entry == NULL) {
                        entry = D_08C13114;
                    }
                    if (index == -1) {
                        qstFileSizes[52].overflowFile = data;
                    } else {
                        qstFiles[index] = data;
                    }
                    qstFileCount++;
                    qstListCount++;
                    found++;
                    qstReadShopEntry(entry, &load, file);
                    entry->price = 1000;
                    entry->value = load.value;
                    entry->valueB = 0;
                    entry->level = 0;
                } else {
                    if (data != NULL) {
                        sysMemFree(data);
                        data = NULL;
                    }
                    if (result == -1) {
                        found = 0;
                        error = -1;
                        break;
                    }
                    if (result == -2 && number == 15 && (found | corrupt) == 0) {
                        error = -2;
                        break;
                    }
                    corrupt += result == -3;
                }
            }

            if (corrupt != 0) {
                message = (char *)(found != 0 ? qstMesSomeCorrupt : qstMesAllCorrupt);
            } else if (error == -1) {
                message = (char *)qstMesNoMemoryStick;
            } else if (error == -2) {
                message = (char *)qstMesNoData;
            }
            if (message == NULL) {
                break;
            }
            saveRequestConfirmDialogText(message);
            do {
                sysWaitFrame(0);
            } while (saveConfirmActive != 0);
            if (saveConfirmResult != 1) {
                break;
            }

            for (i = 0; i < 53; i++) {
                qstListMove_t *entry = &qstQuests[i];
                if (entry->title != NULL) {
                    sysMemFree(entry->title);
                    entry->title = NULL;
                }
                if (entry->author != NULL) {
                    sysMemFree(entry->author);
                    entry->author = NULL;
                }
                if (entry->desc != NULL) {
                    sysMemFree(entry->desc);
                    entry->desc = NULL;
                }
            }
            qstFreeShopFiles();
            for (i = 0; i < 53; i++) {
                qstFiles[i] = NULL;
                qstFileSizes[i].size = 0;
            }
            qstListCount = 0;
            for (i = 0; i < 53; i++) {
                qstListIndex[i] = -1;
            }
        }

        if (qstListCount != 0) {
            qstWaitForNpcClose();
            qstShopHelp = qstShopListHelp;
            menuMoneyWinSetText(qstShopListHelp);
            qstLoadFlags |= 4;
            qstShopNextState[0] = 1;
            qstListShown = 1;
        } else {
            qstShopHelp = qstShopExitHelp;
            menuMoneyWinSetText(qstShopExitHelp);
            sysCallbackRemove(qstShopDraw);
            fldLocation.sysGameResetStateValueB[0] = 20;
        }
        return;
    }
}
#else
INCLUDE_ASM(qstShopLoadUpdate);
#endif

INCLUDE_ASM(qstShopExitInit);
