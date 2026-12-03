#include "common.h"
#include "battle/btlPersona.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "lib/libc/libc.h"
#include "lib/sceGu/sceGuSetCallback2.h"
#include "menu/menuCommon.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"

typedef struct bjDrawTile_tag {
    s32 texture;
    s32 u, v, w, h;
} bjDrawTile_t;
static inline void bjDrawTile(const bjDrawTile_t *tile, s32 color, f32 x, f32 y)
{
    drawCmdCreateSprite(tile->texture, 19, color, tile->u, tile->v, tile->w, tile->h, x, y);
}

INCLUDE_ASM(bjUpdatePayout);
INCLUDE_ASM(bjUpdateCloseWipe);
INCLUDE_ASM(bjCheckStandBasic);
INCLUDE_ASM(bjCheckStandHighCard);
INCLUDE_ASM(bjCheckStandSoft19);
INCLUDE_ASM(bjDrawCard);
INCLUDE_ASM(bjDrawHandLabel);
INCLUDE_ASM(casDrawBetBox);
INCLUDE_ASM(bjGetCpuAction);
INCLUDE_ASM(bjCheckStandSoft18);
INCLUDE_ASM(bjDrawBetPanel);
INCLUDE_ASM(bjInitBets);
INCLUDE_ASM(bjMain);
INCLUDE_ASM(bjSplitDealSecond);
INCLUDE_ASM(bjUpdateQuit);
INCLUDE_ASM(bjUpdateAutoBet);
INCLUDE_ASM(bjEvalHand);
INCLUDE_ASM(bjDrawResultPanel);
INCLUDE_ASM(bjUpdateBetInput);
INCLUDE_ASM(bjSplitDealFirst);
INCLUDE_ASM(bjLayoutHand);
INCLUDE_ASM(bjNextHand);
INCLUDE_ASM(bjUpdateSettle);
INCLUDE_ASM(bjDrawPlayerBox);
INCLUDE_ASM(bjCheckHandState);
INCLUDE_ASM(bjUpdateTurnEnd);
INCLUDE_ASM(bjUpdateHit);
INCLUDE_ASM(bjUpdateSplit);
INCLUDE_ASM(bjUpdateDealer);
INCLUDE_ASM(bjUpdateRoundEnd);

#ifdef NON_MATCHING
/* block layout, stack allocation, regalloc/scheduling and float pools (1906 positional words differ; 1875 vs 1922 words) */
void bjDraw(void)
{
    s32 colors[10];
    bjDrawTile_t tiles[39];
    bjPlayerB_t *player;
    bjPlayerB_t *info;
    bjHandLabelSlide_t *label;
    bjDealerHand_t *dealer;
    bjPayouts_t *payouts;
    bjPayoutLabelsRec_t *glyphs;
    bjPayoutLabelAlt_t *altGlyphs;
    s32 *payout;
    u8 *halved;
    bjDimRect_t *dim;
    bjActionMenu_t *menu;
    bjSeatMarkers_t *seats;
    bjCurPlayerB_t *cur;
    bjHandResults_t *results;
    bjDrawTile_t *tile;
    bjEvalHandWork_t *hand;
    bjCard_t *cards;
    char *digits;
    u8 *order;
    s32 i, j, x, y;
    s32 show;
    s32 mainCardColor, splitCardColor;
    s32 glyph, u;
    f32 v;
    s32 amount, started, color;
    s32 selectedRow, rowY;
    s32 headerTex, dividerTex, footerTex, selectTex;
    s32 alpha;
    s16 width, height;
    s16 slide, target, pos;
    s32 step;
    s32 infoX, infoY;
    s32 camera;
    s32 count, icon;
    f32 scale, angle;
    f32 boxU, boxV, boxW, boxH, boxX;
    s32 boxTexture;
    s32 centerX, halfW, halfH;
    s16 scroll, crop;
    s32 seat, activeSeat, infoSeat;
    s16 left, right, edge;

    if ((s16)bjBetPanelAnim->id != 0) {
        bjDrawBetPanel(0);
    }
    if ((s16)bjResultPanel->id != 0) {
        bjDrawResultPanel(0);
    }
    label = bjHandLabelSlide;
    show = bjState != 4;
    dealer = bjDealerHand;
    if (label->flag) {
        label->splitX -= 16;
        label->x += 16;
        if (label->x >= 197) {
            label->x = 197;
            label->splitX = 197;
            if (--label->timer < 0) {
                label->timer = 0;
            }
        }
    } else {
        label->splitX += 16;
        label->x -= 16;
        if (label->x < -85) {
            label->timer = 30;
            label->x = -86;
            label->splitX = 480;
        }
    }
    if ((s16)label->splitX < 480) {
        bjDrawHandLabel(label->x, 107, dealer->label, dealer->total, show);
        info = bjInfoPlayer->player;
        if (info) {
            if (!info->applyActionFlag || info->nextHandFlags == 0) {
                bjDrawHandLabel(label->splitX, 136, info->hands[0].label, info->hands[0].total, show);
            } else if (info->nextHandFlags == 1) {
                bjDrawHandLabel(label->splitX, 136, info->hands[1].label, info->hands[1].total, show);
            }
            if (bjInfoPlayer->player != bjCurPlayer->obj) {
                menuDrawRect(20, 197, 136, 87, 27, 0x7F000000, 0x7F000000, 0x7F000000, 0x7F000000);
            }
        }
    }

    player = *bjLastPlayer;
    dealer = bjDealerHand;
    if (player) {
        for (i = 0; i < (s16)dealer->index; i++) {
            bjDrawCard(&dealer->bjCardTable[i], ((u32)bjState < 5) | (bjState == 13), 20);
        }
        for (i = 0; i < bjPlayerCount; i++, player = player->prev) {
            mainCardColor = 1;
            splitCardColor = 1;
            if ((u32)bjState >= 7) {
                if (player == bjCurPlayer->obj) {
                    mainCardColor = player->nextHandFlags;
                    splitCardColor = mainCardColor ^ 1;
                }
            } else if ((u32)bjState >= 5) {
                mainCardColor = 0;
                splitCardColor = 0;
            }
            for (j = 0; j < (s16)player->hands[1].count; j++) {
                bjDrawCard(&player->cards[1][j], splitCardColor, 20);
            }
            for (j = 0; j < (s16)player->hands[0].count; j++) {
                bjDrawCard(&player->cards[0][j], mainCardColor, 20);
            }
        }
    }

    info = bjInfoPlayer->player;
    payouts = bjPayouts;
    headerTex = casGetTexture(12);
    dividerTex = casGetTexture(12);
    footerTex = casGetTexture(12);
    selectTex = casGetTexture(5);
    for (x = 430; x != 472; x++) {
        color = x & 1 ? 0xFF212121 : 0xFF050505;
        menuDrawLine(19, x, 37, x, 140, color, color);
    }
    menuDrawRect(19, 367, 37, 64, 104, 0x73CF8633, 0x73CF8633, 0x27E3CD33, 0x27E3CD33);
    menuDrawRect(19, 367, 37, 64, 104, 0x001F1F1F, 0x001F1F1F, 0xFF1F1F1F, 0xFF1F1F1F);
    selectedRow = 0;
    rowY = 0;
    if (info) {
        selectedRow = info->hands[info->nextHandFlags].payoutRow;
        if (selectedRow != 0 && bjState != 7 && bjState != 9) {
            rowY = (s16)(selectedRow * 13 + 19);
            menuDrawRect(19, 368, selectedRow * 13 + 23, 100, 13, 0xC92018E0, 0xC92018E0, 0x002018E0, 0x002018E0);
        }
    }
    for (payout = payouts->amounts, y = 35; y != 139; payout++, y += 13) {
        amount = *payout;
        if (amount == -1) {
            drawCmdCreateSprite(casGetTexture(3), 19, -1, 0.0f, 16.0f, 24.0f, 16.0f, 442.0f, y);
        } else {
            digits = sysSplitDigits(amount);
            started = 0;
            for (j = 3, x = 431; j >= 0; j--, x += 9) {
                if (started || digits[j] != 0 || j == 0) {
                    drawCmdCreateSprite(casGetTexture(3), 19, -1, (u8)digits[j] * 8 + 88, 16.0f, 8.0f, 9.0f, x, y + 4);
                    started = 1;
                }
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if (i != 7) {
            for (glyphs = bjPayoutLabels[i], x = 367; x != 427; glyphs++, x += 10) {
                glyph = glyphs->anim;
                if (glyph) {
                    u = glyph * 14 - 14;
                    v = 0.0f;
                    if (glyph >= 27) {
                        u = glyph * 14 - 378;
                        v = 15.0f;
                    }
                    drawCmdCreateSprite(casGetTexture(2), 19, -1, u, v, 14.0f, 14.0f, x, i * 13 + 36);
                }
            }
        } else {
            for (altGlyphs = bjPayoutLabelAlt, x = 369; x != 429; altGlyphs++, x += 10) {
                glyph = altGlyphs->anim;
                if (glyph) {
                    u = glyph * 14 - 14;
                    v = 0.0f;
                    if (glyph >= 27) {
                        u = glyph * 14 - 378;
                        v = 15.0f;
                    }
                    drawCmdCreateSprite(casGetTexture(2), 19, -1, u, v, 14.0f, 14.0f, x, 127.0f);
                }
            }
        }
    }
    for (halved = payouts->halved, y = 37; y != 141; halved++, y += 13) {
        if (*halved) {
            menuDrawRect(19, 368, y, 100, 13, 0xB2000000, 0xB2000000, 0xB2000000, 0xB2000000);
        }
    }
    drawCmdCreateSprite(headerTex, 19, -1, 0.0f, 72.0f, 112.0f, 24.0f, 363.0f, 33.0f);
    for (y = 50; y != 128; y += 13) {
        drawCmdCreateSprite(dividerTex, 19, -1, 0.0f, 96.0f, 112.0f, 16.0f, 363.0f, y);
    }
    drawCmdCreateSprite(footerTex, 19, -1, 0.0f, 112.0f, 112.0f, 16.0f, 363.0f, 128.0f);
    if (selectedRow != 0 && bjState != 7 && bjState != 9) {
        drawCmdCreateSprite(selectTex, 19, -1, 64.0f, 0.0f, 111.0f, 22.0f, 362.0f, rowY);
    }

    info = bjInfoPlayer->player;
    if (info && bjState != 4 && (u32)bjState >= 3) {
        i = info->applyActionFlag ? info->nextHandFlags : 0;
        if ((u32)i < 2 && info->hands[i].dealFlag) {
            slide = (s16)bjDoubleIconFade->slot + (bjDoubleIconFade->state ? -4 : 4);
            bjDoubleIconFade->slot = slide;
            if (!bjDoubleIconFade->state) {
                if (slide >= 51) {
                    bjDoubleIconFade->slot = 50;
                    bjDoubleIconFade->state = 1;
                }
            } else if (slide < 0) {
                bjDoubleIconFade->slot = 0;
                bjDoubleIconFade->state = 0;
            }
            color = ((u32)((s16)bjDoubleIconFade->slot * 255 / 100) << 24) | 0xFFFFFF;
            drawCmdCreateSprite(bjTextures[7], 19, -1, 0.0f, 0.0f, 33.0f, 15.0f, 439.0f, 143.0f);
            drawCmdCreateSpriteDstAlpha(bjTextures[7], 19, color, 0.0f, 0.0f, 33.0f, 15.0f, 439.0f, 143.0f);
        } else {
            bjDoubleIconFade->state = 0;
            bjDoubleIconFade->slot = 0;
        }
    }
    dim = bjDimRect;
    dim->step = (u32)bjState < 3 || bjState == 13 ? 2 : -2;
    dim->alpha += dim->step;
    if (dim->alpha >= 61) {
        dim->alpha = 60;
    }
    if (dim->alpha >= 0) {
        color = (u32)(dim->alpha * 255 / 100) << 24;
        menuDrawRect(19, dim->x, dim->y, dim->width, dim->height, color, color, color, color);
    } else {
        dim->alpha = 0;
    }

    tiles[9] = (bjDrawTile_t){casGetTexture(11), 0, 8, 128, 8};
    tiles[10] = (bjDrawTile_t){casGetTexture(6), 0, 0, 24, 24};
    tiles[11] = (bjDrawTile_t){casGetTexture(6), 24, 0, 24, 24};
    tiles[12] = (bjDrawTile_t){casGetTexture(6), 48, 0, 24, 24};
    tiles[13] = (bjDrawTile_t){casGetTexture(6), 72, 0, 24, 24};
    tiles[14] = (bjDrawTile_t){casGetTexture(1), 0, 48, 72, 16};
    tiles[15] = (bjDrawTile_t){casGetTexture(1), 72, 48, 72, 16};
    tiles[16] = (bjDrawTile_t){casGetTexture(1), 144, 48, 72, 16};
    tiles[17] = (bjDrawTile_t){casGetTexture(1), 128, 64, 72, 16};
    memcpy(colors, bjDrawInitB, sizeof(colors));
    player = bjCurPlayer->obj;
    menu = bjActionMenu;
    if (player) {
        slide = menu->x;
        target = menu->targetX;
        if (slide != target) {
            step = (target - slide) >> 3;
            if (!step) {
                step = slide < target ? 1 : -1;
            }
            pos = slide + step;
            if ((step > 0 && pos > target) || (step <= 0 && pos < target)) {
                pos = target;
            }
            menu->x = pos;
        }
        height = menu->height;
        target = 0;
        if (player == bjInfoPlayer->player) {
            switch (player->hands[player->nextHandFlags].actionCount) {
            case 3: target = 81; break;
            case 4: target = 104; break;
            case 2: target = 60; break;
            }
        }
        if (height != target) {
            step = (target - height) >> 2;
            if (!step) {
                step = height < target ? 1 : -1;
            }
            height = menu->flags ? target : height + step;
            menu->height = height;
        }
        if (menu->flags) {
            menu->flags--;
        }
        if (height > 0) {
            y = 260 - height;
            x = menu->x;
            if (height >= 16) {
                menuDrawRect(19, x + 6, y + 6, 112, height - 12, colors[0], colors[0], colors[0], colors[0]);
                menuDrawRect(19, x + 6, y + 6, 112, height - 12, colors[1], colors[1], colors[2], colors[2]);
                tile = &tiles[9];
                boxX = x;
                boxU = tile->u;
                boxV = tile->v;
                boxW = tile->w;
                boxH = tile->h;
                boxTexture = tile->texture;
                drawCmdCreateSprite(boxTexture, 19, colors[3], boxU, boxV, boxW, boxH, boxX, y);
                drawFreeAllPicturesProcB(boxTexture, 19, colors[3], 1, boxX, height + y - 8, boxW, boxH, boxU, boxV);
                left = x;
                right = x + 4;
                edge = right;
                for (i = 0; i < 2; i++) {
                    color = colors[i + 4];
                    menuDrawLine(19, left, y + 8, left, height + y - 8, color, color);
                    menuDrawLine(19, left + 1, y + 8, left + 1, height + y - 8, color, color);
                    color = colors[i + 6];
                    menuDrawLine(19, right, y + 8, edge, height + y - 8, color, color);
                    menuDrawLine(19, right + 1, y + 8, edge + 1, height + y - 8, color, color);
                    left += 121;
                    right += 113;
                    edge += 114;
                }
            }
            if (menu->flags & 3) {
                menuDrawRect(19, x + 6, menu->cursor * 22 + y + 14, 111, 12, colors[8], colors[8], colors[9], colors[9]);
            }
            count = player->hands[player->nextHandFlags].actionCount;
            for (i = 0; i < count; i++) {
                if (y + i * 22 + 7 < 236) {
                    bjDrawTile(&tiles[10 + i], colors[3], x + 10, y + i * 22 + 7);
                    bjDrawTile(&tiles[14 + i], colors[3], x + 39, y + i * 22 + 11);
                }
            }
        }
    }

    tiles[0] = (bjDrawTile_t){casGetTexture(13), 240, 128, 120, 64};
    tiles[1] = (bjDrawTile_t){casGetTexture(8), 0, 0, 120, 64};
    tiles[2] = (bjDrawTile_t){bjTextures[6], 0, 0, 112, 63};
    player = bjFirstPlayer->bjPlayer;
    camera = bjCamera->high;
    if (player && bjState != 4) {
        for (i = 0; i < bjPlayerCount; i++, player = player->next) {
            for (j = 0; j < 2; j++) {
                hand = &player->hands[j];
                cards = player->cards[j];
                icon = hand->actionIcon;
                if (icon) {
                    centerX = cards[0].screenX + ((cards[(s16)hand->count - 1].screenX - cards[0].screenX) >> 1) - camera;
                    if ((u16)(centerX + 304) <= 608) {
                        scale = 1.0f;
                        angle = 0.0f;
                        if (player->nextHandFlags == j) {
                            scale = ((s16)bjPayoutAnim->slide + 720) / 360.0f;
                            angle = (s16)(bjPayoutAnim->slide % 360);
                        }
                        tile = &tiles[icon - 1];
                        halfW = tile->w / 2;
                        halfH = tile->h / 2;
                        j_drawCmdCreateQuad(tile->texture, 20, -1, (s16)(centerX + 240) - halfW,
                                           (s16)(cards[0].screenY + 136) - halfH, tile->w, tile->h,
                                           tile->u, tile->v, halfW, halfH, scale, scale, angle * 0.017444445f);
                    }
                }
            }
        }
    }

    bjDrawPlayerBox(0);
    cur = bjCurPlayer;
    results = bjHandResults;
    tiles[18] = (bjDrawTile_t){bjPortraitTextures[0], 0, 0, 52, 65};
    tiles[19] = (bjDrawTile_t){bjPortraitTextures[1], 0, 0, 52, 65};
    tiles[20] = (bjDrawTile_t){bjPortraitTextures[2], 0, 0, 52, 65};
    tiles[21] = (bjDrawTile_t){bjPortraitTextures[9], 0, 0, 52, 65};
    tiles[22] = (bjDrawTile_t){bjPortraitTextures[10], 0, 0, 52, 65};
    tiles[23] = (bjDrawTile_t){bjPortraitTextures[11], 0, 0, 52, 65};
    tiles[24] = (bjDrawTile_t){bjPortraitTextures[3], 0, 0, 52, 65};
    tiles[25] = (bjDrawTile_t){bjPortraitTextures[4], 0, 0, 52, 65};
    tiles[26] = (bjDrawTile_t){bjPortraitTextures[5], 0, 0, 52, 65};
    tiles[27] = (bjDrawTile_t){bjPortraitTextures[6], 0, 0, 52, 65};
    tiles[28] = (bjDrawTile_t){bjPortraitTextures[7], 0, 0, 52, 65};
    tiles[29] = (bjDrawTile_t){bjPortraitTextures[8], 0, 0, 52, 65};
    tiles[30] = (bjDrawTile_t){bjPortraitTextures[15], 0, 0, 52, 65};
    tiles[31] = (bjDrawTile_t){bjPortraitTextures[16], 0, 0, 52, 65};
    tiles[32] = (bjDrawTile_t){bjPortraitTextures[17], 0, 0, 52, 65};
    tiles[33] = (bjDrawTile_t){bjPortraitTextures[12], 0, 0, 52, 65};
    tiles[34] = (bjDrawTile_t){bjPortraitTextures[13], 0, 0, 52, 65};
    tiles[35] = (bjDrawTile_t){bjPortraitTextures[14], 0, 0, 52, 65};
    tiles[36] = (bjDrawTile_t){bjPortraitTextures[18], 0, 0, 52, 65};
    tiles[37] = (bjDrawTile_t){bjPortraitTextures[19], 0, 0, 52, 65};
    tiles[38] = (bjDrawTile_t){bjPortraitTextures[20], 0, 0, 52, 65};
    if (cur->obj) {
        scroll = (bjCamera->high * 52) / 480;
        order = &bjSeatOrder[scroll / 52];
        crop = scroll % 52;
        infoY = bjInfoBoxX[1] + 18;
        infoX = bjInfoBoxX[0] + 20;
        seat = order[0];
        tile = &tiles[18 + seat * 3 + results->faceExpr[seat]];
        width = tile->w - crop;
        height = tile->h;
        drawCmdCreateSprite(tile->texture, 19, -1, tile->u + crop, tile->v, width, height, infoX, infoY);
        if ((u32)bjState >= 7 && seat != cur->obj->faceTextureIndexIndex) {
            menuDrawRect(19, infoX, infoY, width, height, 0x7F000000, 0x7F000000, 0x7F000000, 0x7F000000);
        }
        if (crop) {
            seat = order[1];
            infoX += 52 - crop;
            tile = &tiles[18 + seat * 3 + results->s[seat]];
            height = tile->h;
            drawCmdCreateSprite(tile->texture, 19, -1, tile->u, tile->v, crop, height, infoX, infoY);
            if ((u32)bjState >= 7 && seat != cur->obj->faceTextureIndexIndex) {
                menuDrawRect(19, infoX, infoY, crop, height, 0x7F000000, 0x7F000000, 0x7F000000, 0x7F000000);
            }
        }
    }

    seats = bjSeatMarkers;
    tiles[3] = (bjDrawTile_t){bjTextures[16], 0, 0, 16, 16};
    tiles[4] = (bjDrawTile_t){bjTextures[16], 16, 0, 16, 16};
    tiles[5] = (bjDrawTile_t){bjTextures[17], 0, 0, 16, 16};
    tiles[6] = (bjDrawTile_t){bjTextures[17], 16, 0, 16, 16};
    tiles[7] = (bjDrawTile_t){bjTextures[15], 0, 0, 10, 13};
    tiles[8] = (bjDrawTile_t){bjTextures[15], 0, 0, 10, 13};
    player = bjCurPlayer->obj;
    info = bjInfoPlayer->player;
    activeSeat = player ? player->seat : -1;
    infoSeat = info ? info->seat : -1;
    infoX = bjInfoBoxX[0];
    infoY = bjInfoBoxX[1];
    if (infoSeat >= 0) {
        slide = seats->cursorX;
        target = seats->x[infoSeat] - 1;
        if (slide != target) {
            step = (target - slide) >> 2;
            if (!step) {
                step = slide < target ? 1 : -1;
            }
            pos = slide + step;
            if ((step > 0 && pos > target) || (step <= 0 && pos < target)) {
                pos = target;
            }
            seats->cursorX = pos;
        }
    }
    alpha = 0;
    if ((u32)bjState >= 7) {
        alpha = (s16)(seats->pulseAlpha + seats->pulseStep);
        if (alpha >= 255) {
            alpha = 255;
            seats->pulseStep = -8;
        } else if (alpha <= 64) {
            alpha = 64;
            seats->pulseStep = 8;
        }
        seats->pulseAlpha = alpha;
    }
    color = ((u32)alpha << 24) | 0xFF54;
    for (i = 0; i < bjMemberCount; i++) {
        x = infoX + seats->x[i];
        if ((u32)bjState >= 7 && i == activeSeat) {
            menuDrawRect(19, x, infoY + 112, 7, 10, color, color, color, color);
        } else {
            s32 shade = seats->shade[i] ? 0xFF78787C : 0xFF242424;
            menuDrawRect(19, x, infoY + 112, 7, 10, shade, shade, shade, shade);
        }
    }
    if (infoSeat >= 0) {
        bjDrawTile(&tiles[7], -1, infoX + (s16)seats->cursorX, infoY + 110);
    }
    if (seats->arrows == 1) {
        i = (u32)bjState < 7 ? 3 : 5;
        bjDrawTile(&tiles[i], -1, infoX + 4, infoY + 108);
        bjDrawTile(&tiles[i + 1], -1, infoX + 72, infoY + 108);
    }

    casDrawCountBox(bjCoinWork->count, 8, 35);
    casDrawRateBox(bjCoinWork->percent, 8, 66);
    bjPrompts->secondChanged = 0;
    bjPrompts->drawFlag = 0;
    casDrawButtonPrompts(0, 1, (bjPrompts->prompt & 1) ^ 1, (bjPrompts->drawState & 1) ^ 1);
    drawCmdCreateSprite(bjTextures[19], 23, -1, 0.0f, 0.0f, 480.0f, 272.0f, 0.0f, 0.0f);
    if (bjState == 0 || bjState == 13) {
        casDrawWipe();
    }
}
#else
INCLUDE_ASM(bjDraw);
#endif

INCLUDE_ASM(bjStartRound);
INCLUDE_ASM(bjUpdateDeal);
INCLUDE_ASM(bjApplyAction);
INCLUDE_ASM(bjUpdateActionInput);
