#include "common.h"
#include "battle/btlBgTable22.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "contact/emtEmotion.h"
#include "debug/dbgHit.h"
#include "debug/dbgModelMenu.h"
#include "effect/efcBufu.h"
#include "effect/efcEclipseMirror.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcPegasusStrike.h"
#include "effect/efcRagnarok.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcStagnantAir.h"
#include "effect/efcSummonGuards.h"
#include "facility/fclPersona.h"
#include "field/fldBg.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/mmpAnalyzeMember.h"
#include "quest/qstDraw.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"
#include "title/ttlScreen.h"

typedef struct bjDrawTile_tag {
    s32 texture;
    s32 u, v, w, h;
} bjDrawTile_t;
static inline void bjResetSplitHand(bjEvalHandWork_t *hand)
{
    hand->count = 1;
    hand->label = -1;
    hand->actionCount = 0;
}
static inline s16 bjSplitDistance(s32 target, s32 x)
{
    return target - x;
}

static inline s32 bjCardProjectCoord(s32 pos, s32 origin, s32 pan)
{
    return (s16)(pos - pan + origin);
}

static inline __attribute__((always_inline)) bjStartRoundBuf_t *bjQueueScatterCards(
    bjCardScatter_t *scatter, bjStartRoundBuf_t *entry, bjPlayerB_t *player, s32 hand)
{
    bjCard_t *card = player->cards[hand];
    if ((s16)player->hands[hand].count > 0) {
        s32 i = 0;
        do {
            entry->card = card;
            entry->acceleration = (sysRand() & 0x3f00) + 0x3000;
            entry->spinStep = (sysRand() % 511) - 256;
            i++;
            card++;
            entry++;
            scatter->count++;
        } while (i < (s16)player->hands[hand].count);
    }
    return entry;
}

static inline __attribute__((always_inline)) void bjActionPayouts(bjPlayerB_t *player)
{
    bjEvalHandWork_t *hand = &player->hands[player->nextHandFlags];
    bjPayouts_t *payout = bjPayouts;
    s32 *amount = payout->amounts;
    const s32 *rate;
    s16 bet = hand->bet;
    s32 i;

    if (hand->dealFlag == 0) {
        if (bet < 10) {
            rate = bjPayoutRates;
            i = 0;
        } else {
            *amount++ = -1;
            rate = bjNextHandBuf;
            i = 1;
        }
        do {
            *amount++ = bet * *rate++;
        } while (++i != 8);
        payout->halvedLo = 0;
        payout->value = 0;
        if (player->applyActionFlag != 0)
            payout->halved[6] = 1;
    } else {
        bjCard_t *cards;
        const u8 *halved;

        j_memcpy(payout->halved, bjSplitPayoutInit, sizeof(payout->halved));
        cards = player->cards[player->nextHandFlags];
        if (cards[0].rank == 7 && cards[1].rank == 7)
            payout->halved[2] = 0;
        if (bet < 20) {
            rate = bjPayoutRates;
            i = 0;
        } else {
            *amount++ = -1;
            rate = bjNextHandBuf;
            i = 1;
        }
        halved = &payout->halved[i];
        do {
            s32 multiplier = *rate++;
            if (*halved++ == 0)
                *amount = bet * multiplier;
            else
                *amount = (bet >> 1) * multiplier;
            ++amount;
        } while (++i != 8);
    }
}
static inline __attribute__((always_inline)) void bjActionMoveCards(bjCard_t *card, s16 count)
{
    bjCardMoves_t *moves;
    s16 i;

    if (count > 0) {
        moves = bjCardMoves;
        i = 0;
        do {
            s16 x = card->screenX;
            s16 target = x - 4;
            bjCardMoves_t *move = moves;
            s32 n = 0;
            do {
                if ((s16)move->framesLeft == 0) {
                    s16 distance = target - x;
                    if (distance != 0) {
                        s16 direction = 1;
                        if (distance < 0) {
                            distance = -distance;
                            direction = -1;
                        }
                        move->dist = distance;
                        move->dir = direction;
                        move->accum = 0;
                        move->framesLeft = 16;
                        move->frames = 16;
                        move->main = card;
                    }
                    break;
                }
                ++move;
            } while (++n != 28);
            ++card;
        } while (++i != count);
    }
}

static inline void bjDrawTile(const bjDrawTile_t *tile, s32 color, f32 x, f32 y)
{
    drawCmdCreateSprite(tile->texture, 19, color, tile->u, tile->v, tile->w, tile->h, x, y);
}

INCLUDE_ASM(bjUpdatePayout);
INCLUDE_ASM(bjUpdateCloseWipe);
INCLUDE_ASM(bjCheckStandBasic);
INCLUDE_ASM(bjCheckStandHighCard);
INCLUDE_ASM(bjCheckStandSoft19);

#ifdef NON_MATCHING
/* 320 of 570 positional words differ: pip-loop setup, draw scheduling and saved-register allocation */
void bjDrawCard(bjCard_t *card, u8 shaded, u32 layer)
{
    bjDrawTile_t tiles[] = {
        {bjCardTextures[0], 64, 0, 64, 96},
        {bjCardTextures[0], 0, 0, 64, 96},
        {bjCardTextures[1], 64, 40, 8, 8},
        {bjCardTextures[1], 72, 40, 8, 8},
        {bjCardTextures[1], 80, 40, 8, 8},
        {bjCardTextures[1], 88, 40, 8, 8},
        {bjCardTextures[1], 0, 0, 8, 16},
        {bjCardTextures[1], 0, 16, 8, 16},
        {bjCardTextures[1], 0, 32, 16, 16},
        {bjCardTextures[1], 16, 32, 16, 16},
        {bjCardTextures[1], 32, 32, 16, 16},
        {bjCardTextures[1], 48, 32, 16, 16},
        {bjCardTextures[1], 120, 0, 48, 56},
        {bjCardTextures[2], 0, 0, 48, 80},
        {bjCardTextures[2], 96, 0, 48, 80},
        {bjCardTextures[2], 48, 0, 48, 80},
        {bjCardTextures[2], 144, 0, 48, 80},
    };
    s32 x, y;
    s32 top, left, rank, suit;
    s32 texture, rankU;
    f32 markerX, mirrorX, topF;
    f32 u, v, w, h;
    bjDrawTile_t tile;
    bjCamera_t *camera = bjCamera;

    if (card->dealerFlag) {
        x = bjCardProjectCoord(card->screenX, 240, (u16)camera->high);
        y = bjCardProjectCoord(card->screenY, 136, 0);
    } else {
        x = bjCardProjectCoord(card->screenX, 240, 0);
        y = bjCardProjectCoord(card->screenY, 136, 0);
    }
    if ((u16)(x + 32) >= 545 || y < -48)
        return;
    if (y >= 321)
        return;
    if (card->flip)
        goto drawBack;

    top = y - 48;
    topF = top;
    left = x - 32;
    drawCmdCreateSprite(tiles[0].texture, layer, -1, tiles[0].u, tiles[0].v,
                        tiles[0].w, tiles[0].h, left, topF);
    rank = card->rank;
    if (rank < 11) {
        const s32 *pips = bjPipLayout[rank];
        u16 suitIndex = card->suit;
        s32 index = (s16)suitIndex + 8;

        if ((s16)suitIndex == 0 && rank == 1) {
            pips = bjAcePipLayout;
            index = 12;
        }
        suit = (s16)suitIndex;
        if (rank > 0) {
            const bjPipPosition_t *positions = bjPipPositions;
            s32 i = 0;

            do {
                s32 pip = pips[i];
                const bjPipPosition_t *pos = &positions[pip];

                if (pip != 0) {
                    if (!pos->flipped) {
                        drawCmdCreateSprite(tiles[index].texture, layer, -1, tiles[index].u, tiles[index].v,
                                            tiles[index].w, tiles[index].h, x + pos->x - 32, y + pos->y - 48);
                    } else {
                        drawFreeAllPicturesProcB(tiles[index].texture, layer, -1U, 1, x + pos->x - 32,
                                                y + pos->y - 48, tiles[index].w, tiles[index].h,
                                                tiles[index].u, tiles[index].v);
                    }
                }
                i++;
            } while (i < card->rank);
            suit = card->suit;
        }
    } else {
        tile = tiles[card->suit + 13];
        drawCmdCreateSprite(tile.texture, layer, -1, tile.u, tile.v + rank * 80 - 880,
                            tile.w, tile.h, x - 24, y - 40);
        suit = card->suit;
    }

    tile = tiles[suit + 2];
    w = tile.w;
    h = tile.h;
    markerX = x - 33;
    u = tile.u;
    v = tile.v;
    texture = tile.texture;
    drawCmdCreateSprite(texture, layer, -1, u, v, w, h, markerX, y - 31);
    mirrorX = x + 25;
    drawFreeAllPicturesProcB(texture, layer, -1U, 3, mirrorX, y + 23, w, h, u, v);

    tile = tiles[(card->suit >> 1) + 6];
    rankU = tile.u;
    w = tile.w;
    v = tile.v;
    h = tile.h;
    texture = tile.texture;
    drawCmdCreateSprite(texture, layer, -1, rankU + card->rank * 8 - 8, v, w, h, markerX, topF);
    drawFreeAllPicturesProcB(texture, layer, -1U, 3, mirrorX, y + 32, w, h,
                            rankU + card->rank * 8 - 8, v);

    if (shaded) {
        s16 inset4Left = left + 4;
        s16 inset4Right = left + 60;
        s16 inset2Left, inset2Right, inset1Left, inset1Right;
        s16 row;
        u32 tint = 0x99000000;

        menuDrawRect(layer, left, top + 4, 64, 88, tint, tint, tint, tint);
        menuDrawLine(layer, inset4Left, top, inset4Right, top, tint, tint);
        inset2Left = left + 2;
        row = top + 1;
        inset2Right = left + 62;
        menuDrawLine(layer, inset2Left, row, inset2Right, row, tint, tint);
        inset1Right = left + 63;
        row = top + 2;
        inset1Left = left + 1;
        menuDrawLine(layer, inset1Left, row, inset1Right, row, tint, tint);
        row = top + 3;
        menuDrawLine(layer, inset1Left, row, inset1Right, row, tint, tint);
        row = top + 92;
        menuDrawLine(layer, inset1Left, row, inset1Right, row, tint, tint);
        row = top + 93;
        menuDrawLine(layer, inset1Left, row, inset1Right, row, tint, tint);
        row = top + 94;
        menuDrawLine(layer, inset2Left, row, inset2Right, row, tint, tint);
        row = top + 95;
        menuDrawLine(layer, inset4Left, row, inset4Right, row, tint, tint);
    }
    return;

drawBack:
    drawCmdCreateSprite(tiles[1].texture, layer, -1, tiles[1].u, tiles[1].v,
                        tiles[1].w, tiles[1].h, x - 32, y - 48);
}
#else
INCLUDE_ASM(bjDrawCard);
#endif

INCLUDE_ASM(bjDrawHandLabel);
INCLUDE_ASM(casDrawBetBox);
INCLUDE_ASM(bjGetCpuAction);
INCLUDE_ASM(bjCheckStandSoft18);

#ifdef NON_MATCHING
/* 452 aligned real diffs (1078 positional incl. literals): frame, draw scheduling and remaining block layout */
void bjDrawBetPanel(s32 unused)
{
    bjResultPanel_t *result = bjResultPanel;
    const s32 *totalPtr = bjBetTotal;
    bjBetPanelAnim_t *anim = bjBetPanelAnim;
    bjPanelScroll_t *scroll = bjPanelScroll;
    s32 total = *totalPtr;
    s16 resultId = result->id;
    s32 slide;
    bjBetEntries_t *entry;
    s32 i;
    s32 panelX;
    s32 headerTexture;
    s32 title2;
    s32 title1;
    s32 title0;
    s32 glyph2;
    s32 glyph1;
    s32 glyph0;
    bjBetPanelColors_t colors;
    s16 edge0;
    s16 edge1;
    f32 glyphX;
    f32 titleX;

    if (resultId != 0) {
        return;
    }
    switch ((s16)anim->state) {
    case 0: {
        s32 speed = anim->speed - 0x8000;
        s16 scrollPos = scroll->pos + 16;
        slide = anim->slide - speed;
        anim->speed = speed;
        anim->slide = slide;
        scroll->pos = scrollPos;
        if (scrollPos > 61) {
            scroll->pos = 61;
        }
        if (speed <= 0) {
            anim->state = 2;
        }
        break;
    }
    case 1: {
        s32 speed = anim->speed + 0x8000;
        slide = anim->slide + speed;
        anim->speed = speed;
        anim->slide = slide;
        if (slide >= 0x1180000) {
            anim->id = 0;
        }
        break;
    }
    default:
        slide = anim->slide;
        break;
    }
    if (anim->state == 2) {
        anim->data += bjStepSize;
    } else {
        anim->data = 0;
    }
    entry = bjBetEntries;
    for (i = 0; i < bjMemberCount; i++, entry++) {
        s16 frames = entry->moveFrames;
        if (frames > 0) {
            s16 distance = entry->betPanelCount + entry->moveDist;
            entry->moveFrames = frames - 1;
            entry->betPanelCount = distance;
            if (distance >= 8) {
                s32 step = distance >> 3;
                u32 consumed = step ? (u32)step : 1;
                if (!step) {
                    step = 1;
                }
                entry->y += step * entry->moveDir;
                entry->betPanelCount -= consumed << 3;
            }
        }
    }

    casDrawBanner(2, 240, 60 - (slide >> 16));
    if (bjState == 0) {
        goto movePanelIn;
    }
    if (bjState == 2 || bjState == 13) {
        goto drawPanel;
    }
    if (bjBetPanelX[0] < 480) {
        bjBetPanelX[0] += 8;
    }
    goto drawPanel;
movePanelIn:
    bjBetPanelX[0] -= 8;
    if (bjBetPanelX[0] < 336) {
        bjBetPanelX[0] = 336;
    }
drawPanel:
    panelX = bjBetPanelX[0];
    headerTexture = casGetTexture(11);
    glyph0 = casGetTexture(6);
    glyph1 = casGetTexture(6);
    glyph2 = casGetTexture(6);
    title0 = casGetTexture(1);
    title1 = casGetTexture(1);
    title2 = casGetTexture(1);

    colors = bjBetPanelTable;
    menuDrawRect(17, panelX + 6, 172, 124, 68, colors.backdrop, colors.backdrop, colors.backdrop, colors.backdrop);
    menuDrawRect(17, panelX + 6, 172, 124, 68, colors.top, colors.top, colors.bottom, colors.bottom);
    drawCmdCreateSprite(headerTexture, 17, colors.texture, 128.0f, 8.0f, 136.0f, 8.0f, panelX, 166.0f);
    drawFreeAllPicturesProcB(headerTexture, 17, colors.texture, 1,
                             panelX, 236.0f, 136.0f, 8.0f, 128.0f, 8.0f);
    edge0 = panelX;
    edge1 = panelX + 4;
    for (i = 0; i != 2; i++) {
        u32 outer = colors.edges[0][i];
        u32 inner;
        menuDrawLine(17, edge0, 174, edge0, 238, outer, outer);
        menuDrawLine(17, edge0 + 1, 174, edge0 + 1, 238, outer, outer);
        inner = colors.edges[1][i];
        menuDrawLine(17, edge1, 174, edge1, 238, inner, inner);
        menuDrawLine(17, edge1 + 1, 174, edge1 + 1, 238, inner, inner);
        edge0 += 134;
        edge1 += 126;
    }
    glyphX = panelX + 6;
    drawCmdCreateSprite(glyph0, 17, colors.texture, 48.0f, 0.0f, 24.0f, 24.0f, glyphX, 173.0f);
    drawCmdCreateSprite(glyph1, 17, colors.texture, 0.0f, 0.0f, 24.0f, 24.0f, glyphX, 194.0f);
    drawCmdCreateSprite(glyph2, 17, colors.texture, 72.0f, 0.0f, 24.0f, 24.0f, glyphX, 215.0f);
    titleX = panelX + 29;
    drawCmdCreateSprite(title0, 17, colors.texture, 0.0f, 32.0f, 96.0f, 16.0f, titleX, 177.0f);
    drawCmdCreateSprite(title1, 17, colors.texture, 96.0f, 32.0f, 88.0f, 16.0f, titleX, 198.0f);
    drawCmdCreateSprite(title2, 17, colors.texture, 120.0f, 16.0f, 72.0f, 16.0f, titleX, 219.0f);

    if (scroll->flag) {
        s16 pos = scroll->pos;
        s16 tableX = pos + 3;
        s32 numberX = pos + 194;
        bjBetCursor_t *cursor;
        u8 input;
        f32 titleY = 108.0f;

        for (i = 0; i != 129; i++) {
            u32 stripe = i & 1 ? 0xFF101010 : 0xFF212121;
            menuDrawLine(17, tableX, i + 121, pos + 269, i + 121, stripe, stripe);
        }
        menuDrawRect(17, pos + 181, 122, 26, 129, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000);
        menuDrawRect(17, tableX, 109, 265, 11, 0x7F000000, 0x7F000000, 0x7F000000, 0x7F000000);
        drawCmdCreateSprite(casGetTexture(10), 17, -1, 0.0f, 160.0f, 272.0f, 144.0f, pos, titleY);
        drawCmdCreateSprite(casGetTexture(1), 17, -1, 216.0f, 32.0f, 24.0f, 16.0f, pos + 11, titleY);
        drawCmdCreateSprite(casGetTexture(1), 17, -1, 184.0f, 32.0f, 32.0f, 16.0f, pos + 82, titleY);
        drawCmdCreateSprite(casGetTexture(1), 17, -1, 216.0f, 48.0f, 24.0f, 16.0f, pos + 182, titleY);
        drawCmdCreateSprite(casGetTexture(1), 17, -1, 192.0f, 16.0f, 32.0f, 16.0f, pos + 220, titleY);
        drawCmdCreateSprite(casGetTexture(1), 17, -1, 80.0f, 64.0f, 48.0f, 16.0f, pos + 116, 232.0f);
        casDrawNumber(total, numberX, 233);

        cursor = bjBetCursor;
        input = cursor->betBetInputFlag;
        if (input != 2) {
            if (input == 1 || (s16)bjBetEntries[cursor->betEntriesIndex].moveFrames > 0) {
                s16 bounds[2][2] = {{51, 127}, {204, 255}};
                u32 arrowColor = ((u32)cursor->arrowAlpha << 24) | 0xFFFFFF;
                u32 cursorColor = ((u32)(u8)cursor->cursorAlpha << 24) | 0xFFFFFF;
                s16 rowY = 0;

                if (input == 1) {
                    s16 srcY = cursor->swapSrcY;
                    rowY = bjBetEntries[(srcY - 130) / 16].y + 123;
                } else {
                    bjBetEntries_t *selected = &bjBetEntries[cursor->betEntriesIndex];
                    if ((s16)selected->moveFrames > 0) {
                        rowY = selected->y + 123;
                    }
                }
                for (i = 0; i != 2; i++) {
                    s16 value = cursor->pulseAlpha[i] + (cursor->pulseUp[i] ? 5 : -5);
                    cursor->pulseAlpha[i] = value;
                    if (value <= bounds[i][0]) {
                        cursor->pulseUp[i] = 1;
                    } else if (value >= bounds[i][1]) {
                        cursor->pulseUp[i] = 0;
                    }
                }
                drawCmdCreateSprite(bjTextures[10], 17, cursorColor, 0.0f, 0.0f, 259.0f, 22.0f, 66.0f, rowY);
                drawCmdCreateSprite(bjTextures[9], 17, cursorColor, 0.0f, 0.0f, 259.0f, 22.0f, 66.0f,
                                    cursor->betEntriesIndex * 21 + 123);
                drawCmdCreateSprite(casGetTexture(5), 16, arrowColor, 0.0f, 32.0f, 160.0f, 32.0f, 85.0f,
                                    cursor->betEntriesIndex * 21 + 118);
            } else {
                s16 selectX = bjPanelScroll->pos;
                drawCmdCreateSprite(bjTexturesWork, 17, -1, 0.0f, 0.0f, 259.0f, 22.0f, selectX + 5,
                                    cursor->betEntriesIndex * 21 + 123);
                switch (cursor->count) {
                case 0:
                    drawCmdCreateSprite(casGetTexture(5), 16, -1, 0.0f, 32.0f, 160.0f, 32.0f, selectX + 24,
                                        cursor->betEntriesIndex * 21 + 118);
                    break;
                case 1:
                    drawCmdCreateSprite(casGetTexture(5), 16, -1, 160.0f, 32.0f, 40.0f, 32.0f, selectX + 174,
                                        cursor->betEntriesIndex * 21 + 118);
                    break;
                case 2:
                    drawCmdCreateSprite(casGetTexture(5), 16, -1, 200.0f, 32.0f, 64.0f, 32.0f, selectX + 205,
                                        cursor->betEntriesIndex * 21 + 118);
                    break;
                }
            }
        }

        entry = bjBetEntries;
        for (i = 0; i < bjMemberCount; i++, entry++) {
            s16 y = entry->y;
            s16 bet = entry->bet;
            s16 row = y + 108;
            s16 frameY = y + 127;
            s16 frameX = pos + 37;
            u8 hasBet = bet;
            u32 border = hasBet ? 0xCCAEAEAE : 0xFF000000;
            casDrawNumber(bet, numberX, row + 19);
            menuDrawRect(17, frameX, frameY, 55, 15, 0x7F000000, 0x7F000000, 0x7F000000, 0x7F000000);
            menuDrawFrame(17, frameX, frameY, 54, 14, border);
            drawCmdCreateSprite(bjTextures[bjFaceTextureIndex[entry->faceTextureIndexIndex]], 17,
                                hasBet ? -1 : 0xCC000000, 0.0f, 0.0f, 50.0f, 16.0f, pos + 40, row + 18);
        }
        entry = bjBetEntries;
        for (i = 0; i < bjMemberCount; i++, entry++) {
            s16 row = entry->y + 108;
            s16 width;
            s16 opacity;
            s32 panelLeft;
            f32 panelWidth;
            f32 lineY;
            u8 manual = entry->manual;

            entry->panelX += manual ? 4 : -4;
            if (!manual) {
                if ((s16)entry->panelX < 0) {
                    entry->panelX = 0;
                }
                opacity = entry->nameAlpha;
                if ((s16)entry->panelX < 43) {
                    opacity += 4;
                    entry->nameAlpha = opacity;
                    if (opacity > 33) {
                        opacity = 33;
                        entry->nameAlpha = opacity;
                    }
                }
            } else {
                if ((s16)entry->panelX > 52) {
                    entry->panelX = 52;
                }
                opacity = entry->nameAlpha;
                if ((s16)entry->panelX >= 10) {
                    opacity -= 4;
                    entry->nameAlpha = opacity;
                    if (opacity < 0) {
                        opacity = 0;
                        entry->nameAlpha = 0;
                    }
                }
            }
            width = entry->panelX;
            panelLeft = pos - width;
            panelWidth = width;
            lineY = row + 21;
            drawCmdCreateSprite(bjTextures[8], 17, 0xFFE88800, 0.0f, 0.0f, panelWidth, 11.0f, panelLeft + 265, lineY);
            drawCmdCreateSprite(bjTextures[8], 17, 0xFF006DE8, panelWidth, 0.0f, 52 - width, 11.0f, pos + 213, lineY);
            if (width > 48) {
                panelWidth = 48.0f;
                panelLeft = pos - 48;
            }
            lineY = row + 22;
            drawCmdCreateSprite(bjTextures[12], 17, -1, 0.0f, 0.0f, panelWidth, 10.0f, panelLeft + 263, lineY);
            drawCmdCreateSprite(bjTextures[13], 17, -1, 33 - opacity, 0.0f, opacity, 10.0f,
                                pos - (width > 10 ? 10 : width) + 223, lineY);
        }
        entry = bjBetEntries;
        for (i = 0; i < bjMemberCount; i++, entry++) {
            u32 nameColor = -1;
            u32 border = 0xFFAEAEAE;
            s16 y = entry->y;
            s16 frameY = y + 125;
            s16 nameRow = y + 108;
            if ((s16)entry->bet == 0) {
                border = 0xFF464646;
                nameColor = 0xFF323232;
            }
            menuDrawRect(17, pos + 94, frameY, 80, 18, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000);
            menuDrawFrame(17, pos + 94, frameY, 79, 17, border);
            drawCmdCreateSprite(casGetTexture(1), 17, -1, i * 16, 64.0f, 16.0f, 16.0f, pos + 13, nameRow + 17);
            fontDrawStrCenter(menuGetCharName(entry->charId), pos + 134, y + 126, 14, 14, 17, nameColor, -1, 10);
        }
    }
}
#else
INCLUDE_ASM(bjDrawBetPanel);
#endif

INCLUDE_ASM(bjInitBets);

#ifdef NON_MATCHING
static inline __attribute__((always_inline)) void *bjAllocZero(size_t size)
{
    return sysMemZalloc(size);
}

static inline __attribute__((always_inline)) void bjFreePictureSlots(s32 *slot, s32 *end)
{
    for (; slot != end; slot++) {
        if (*slot != 0) {
            drawFreePicture(*slot);
            *slot = 0;
        }
    }
}
#endif

#ifdef NON_MATCHING
/* 271 aligned diffs: texture-end relocations, nested-loop allocation and scheduling, and cold camera layout */
void bjMain(void)
{
    u32 *imageFile;
    u32 fileSize;
    bjStateFn states[14];
    s32 *texture;
    s32 i, j;
    sysGameRec_t *member;
    bjPlayer_t *player;
    s16 face;
    s32 count;
    s32 *rate;
    u8 *shuffleTable;
    s32 shuffleOffset, nextOffset;
    u8 shuffleGroup;
    bjShoeCard_t *card;
    bjShoeCard_t *shoe;
    bjShoeCard_t *deck;
    bjShoeCard_t *swap;
    s16 rank, suit;
    s16 oldRank, oldSuit;
    bjCoinWork_t *coins;
    bjCoinCounter_t *counter;
    s32 accum, frames, steps;
    bjDealerHand_t *dealer;
    bjBetCursor_t *cursor;
    bjSeatMarkers_t *markers;
    u16 *seatX;
    s8 *seatShade;
    bjDimRect_t *dim;
    bjCamera_t *camera;
    s32 cameraMask;
    s16 cameraX, targetX;
    s32 speed;
    u8 braking;
    bjCardMoves_t *move;
    bjCard_t *moveCard;
    s16 cardX, remainder, moveFrames;
    u16 framesLeft;
    s32 finished;
    u32 sound;

    sysFlushStart();
    sysReopenPack();
    casResetScreen();
    casLoadTextures();

    bjFreePictureSlots(bjTextures, bjTextures + 21);
    fileLoadByIdWait(0x7D1, &imageFile, &fileSize, 0, 0x30DC0);
    for (i = 0, texture = bjTextures; i != 21; i++, texture++) {
        *texture = drawFindFreePictureSlot();
        drawLoadPictureFile(imageFile, *texture, i);
    }
    fileFreeBuf(imageFile);

    bjFreePictureSlots(bjCardTextures, bjCardTextures + 4);
    fileLoadByIdWait(0x7D2, &imageFile, &fileSize, 0, 0x12B90);
    for (i = 0, texture = bjCardTextures; i != 4; i++, texture++) {
        *texture = drawFindFreePictureSlot();
        drawLoadPictureFile(imageFile, *texture, i);
    }
    fileFreeBuf(imageFile);

    bjFreePictureSlots(bjPortraitTextures, bjPortraitTextures + 21);
    fileLoadByIdWait(0x7D4, &imageFile, &fileSize, 0, 0x1BAC0);
    for (i = 0, texture = bjPortraitTextures; i != 21; i++, texture++) {
        *texture = drawFindFreePictureSlot();
        drawLoadPictureFile(imageFile, *texture, i);
    }
    fileFreeBuf(imageFile);

    bjCoinWork = bjAllocZero(0x70);
    bjPayouts = bjAllocZero(0x28);
    bjBetTotal = bjAllocZero(4);
    bjCamera = bjAllocZero(0x14);
    bjJackpotFlag = bjAllocZero(1);
    bjReshuffleFlag = bjAllocZero(1);
    bjActionMenu = bjAllocZero(8);
    bjHandLabelSlide = bjAllocZero(8);
    bjShoe = bjAllocZero(209 * sizeof(*bjShoe));
    bjPrompts = bjAllocZero(0x48);
    bjPanelScroll = bjAllocZero(0x48);
    bjPlayers = bjAllocZero(5 * sizeof(*bjPlayers));
    bjFirstPlayer = bjAllocZero(4);
    bjLastPlayer = bjAllocZero(4);
    bjInfoPlayer = bjAllocZero(4);
    bjCurPlayer = bjAllocZero(4);
    bjBetEntries = bjAllocZero(0x8C);
    bjDealerHand = bjAllocZero(0x1E8);
    bjBetCursor = bjAllocZero(0x20);
    bjBetPanelAnim = bjAllocZero(0x10);
    bjResultPanel = bjAllocZero(0x10);
    bjDealAnim = bjAllocZero(0x10);
    bjTurnEndWork = bjAllocZero(0xA);
    bjMainValueD = bjAllocZero(0x120);
    bjCardMoves = bjAllocZero(28 * sizeof(*bjCardMoves));
    bjPayoutAnim = bjAllocZero(0x38);
    bjSeatMarkers = bjAllocZero(0x1C);
    bjMainValueC = bjAllocZero(0x5A3);
    bjSeatOrder = bjAllocZero(8);
    bjHandResults = bjAllocZero(0x10);
    bjCardScatter = bjAllocZero(0x528);
    bjBetTargets = bjAllocZero(0x10);
    bjQuitDone = bjAllocZero(4);
    bjDimRect = bjAllocZero(0xE);
    bjInfoGauge = bjAllocZero(4);
    bjDoubleIconFade = bjAllocZero(4);

    casHelpInit(1, 8);
    sndLoadCasinoBank(1);
    sysFlushPendingFrames();
    sysCallbackRemove(bjDraw);
    sysCallbackAdd(bjDraw, 0);

    player = bjPlayers;
    j_memset(player, 0, 5 * sizeof(*player));
    count = 0;
    for (member = sysGameWork.member; member != &sysGameWork.member[6]; member++) {
        if (member->flags & 0x10) {
            face = member->id - 1;
            if (face == 1 && !(sysGameWork.flags[0xB] & 0x80) && (sysGameWork.flags[0xA] & 0x01000000))
                face = 6;
            player->faceTextureIndexIndex = face;
            player->hands = 0;
            player->valueC = -1;
            player->valueF = -1;
            if (face == 0) {
                player->manual = 1;
                player->panelX = 52;
                player->charId = 0;
            } else {
                player->manual = 0;
                player->panelX = 0;
                player->charId = 33;
            }
            player->id = member->id;
            count++;
            player++;
        }
    }
    bjMemberCount = count;

    j_memcpy(bjPayoutRates, bjPayoutRateInit, sizeof(bjPayoutRates));
    if (sysGameWork.flags[0x1B] & 0x200000) {
        for (rate = bjPayoutRates; rate != bjPayoutRates + 8; rate++)
            *rate *= 2;
    }

    shuffleTable = bjMainValueC;
    shuffleOffset = 0;
    shuffleGroup = 0;
    for (i = 0; i != 0x5A1; i++) {
        nextOffset = shuffleOffset + 208;
        *shuffleTable++ = shuffleGroup;
        if (nextOffset >= 0x5A0) {
            nextOffset = shuffleOffset - (0x5A0 - 208);
            shuffleGroup++;
        }
        shuffleOffset = nextOffset;
    }

    deck = bjShoe;
    for (i = 0; i != 4; i++, deck += 52) {
        card = deck;
        for (suit = 0; suit != 4; suit++) {
            for (rank = 1; rank != 14; rank++, card++) {
                card->suit = suit;
                card->rank = rank;
            }
        }
    }

    coins = bjCoinWork;
    coins->betFramesLeft = 0;
    coins->betShown = 0;
    coins->counter.framesLeft = 0;
    coins->counter.shown = 0;
    coins->betTarget = 0;
    coins->counter.target = 0;
    {
        s32 delta = sysGameWork.delta;
        s32 jackpot;
        coins->betsCount = 0;
        coins->coinsShown = delta;
        coins->count = delta;
        jackpot = sysGameWork.jackpot;
        deck->rank = -1;
        coins->percent = jackpot;
        coins->percentShown = jackpot;
        coins->percentFramesLeft = 0;
        deck->suit = -1;
    }
    j_memset(bjPayouts, 0, 0x28);
    shoe = bjShoe;
    *bjBetTotal = 0;
    j = 0;
    do {
        card = shoe;
        do {
            s16 swapRank, swapSuit;
            swap = &shoe[sysRand() % 208];
            oldRank = card->rank;
            oldSuit = card->suit;
            swapRank = swap->rank;
            swapSuit = swap->suit;
            card->suit = swapSuit;
            card->rank = swapRank;
            swap->suit = oldSuit;
            swap->rank = oldRank;
        } while (++card != shoe + 208);
    } while (++j != 3);
    {
        u8 *reshuffle = bjReshuffleFlag;
        bjShoePos = shoe;
        *reshuffle = 0;
    }
    j_memset(bjResultPanel, 0, 0x10);
    dealer = bjDealerHand;
    j_memset(dealer, 0, 0x1E8);
    cursor = bjBetCursor;
    dealer->label = -1;
    j_memset(cursor, 0, 0x18);
    cursor->valueB = 128;
    cursor->value = 136;
    cursor->count = 1;
    bjPrompts->prompt = 0;
    bjPrompts->promptArg = 1;
    bjPrompts->secondChanged = 0;
    bjPrompts->subPromptArg = 2;
    bjPrompts->drawFlag = 0;
    bjPrompts->drawState = j;
    j_memset(bjCamera, 0, 0x14);
    bjInfoPlayer->player = NULL;
    bjCurPlayer->obj = NULL;
    bjFirstPlayer->bjPlayer = NULL;
    *bjLastPlayer = NULL;
    j_memset(bjActionMenu, 0, 8);
    bjActionMenu->targetX = 349;
    bjActionMenu->x = 349;
    *bjJackpotFlag = 0;
    j_memset(bjCardMoves, 0, 28 * sizeof(*bjCardMoves));
    j_memset(bjHandResults, 0, 0x10);

    bjBetPanelAnim->slide = 0x8A0000;
    bjBetPanelAnim->id = 1;
    bjBetPanelAnim->state = 0;
    bjBetPanelAnim->speed = 0xC0000;
    bjBetPanelAnim->data = 0;
    bjPanelScroll->pos = 61;
    if (bjPanelScroll->flag == 0)
        bjPanelScroll->flag = 1;
    markers = bjSeatMarkers;
    player = bjPlayers;
    bjInfoBoxX[0] = -96;
    bjInfoBoxX[1] = 136;
    bjBetPanelX[0] = 336;
    bjInfoBoxX[2] = -96;
    bjInfoBoxX[3] = 136;
    seatX = markers->x;
    seatShade = markers->shade;
    {
        s16 x = 65;
        do {
            *seatX++ = x;
            x -= 11;
        } while (x != 10);
    }
    for (i = 0; i < bjMemberCount; i++, player++, seatShade++)
        *seatShade = player->hands == 0 ? 64 : 128;
    markers->pulseStep = -8;
    markers->arrows = bjPlayerCount >= 2;
    markers->cursorX = markers->x[0] - 1;
    markers->pulseAlpha = 128;
    bjInitBets();
    j_memset(bjCardScatter, 0, 0x528);
    bjHandLabelSlide->flag = 0;
    bjHandLabelSlide->x = -86;
    bjHandLabelSlide->timer = 30;
    bjHandLabelSlide->splitX = 480;
    j_memset(bjInfoGauge, 0, 4);
    bjDoubleIconFade->state = 0;
    bjDoubleIconFade->slot = 0;
    j_memset(bjQuitDone, 0, 4);
    dim = bjDimRect;
    j_memset(dim, 0, 0xE);
    dim->alpha = 60;
    dim->step = 1;
    dim->height = 272;
    dim->width = 480;
    dim->unused = 0;
    dim->x = 0;
    dim->y = 0;
    bjStepSize = 1;
    bjState = 0;
    drawFadeInBlack(64);
    drawFadeWait();

    memcpy(states, bjStateTable, sizeof(states));
    do {
        camera = bjCamera;
        if ((u32)bjState < 5) {
            if (bjStepSize >= 2) {
                camera->settleHigh += 2;
                cameraMask = 1;
            } else {
                camera->settleHigh++;
                cameraMask = 3;
            }
            if (camera->settleHigh < 0 || (cameraMask & bjFrameCount)) {
                goto moveCards;
            }
            if (camera->panBack) {
                goto panBack;
            }
            cameraX = camera->high + 1;
            camera->high = cameraX;
            if (cameraX <= bjPlayerCount * 480 - 480) {
                goto moveCards;
            }
            camera->settleHigh = -600;
            camera->high = bjPlayerCount * 480 - 480;
            camera->panBack = 1;
            goto moveCards;
        panBack:
            cameraX = camera->high - 1;
            camera->high = cameraX;
            if (cameraX < 0) {
                camera->settleHigh = -600;
                camera->high = 0;
                camera->panBack = 0;
            }
        } else {
            cameraX = camera->high;
            targetX = camera->targetX;
            if (cameraX != targetX) {
                braking = camera->flag;
                if (braking) {
                    speed = (s16)(camera->speed - bjStepSize);
                    camera->speed = speed;
                    if (speed <= 0) {
                        speed = 1;
                        camera->speed = speed;
                    }
                } else {
                    speed = bjStepSize + camera->speed;
                    camera->speed = speed;
                    if (camera->dir == 1) {
                        if (cameraX >= camera->brakeX) {
                            braking = 1;
                            camera->flag = 1;
                            speed -= bjStepSize;
                            camera->speed = speed;
                        }
                    } else if (cameraX <= camera->brakeX) {
                        braking = 1;
                        camera->flag = 1;
                        speed -= bjStepSize;
                        camera->speed = speed;
                    }
                }
                cameraX += speed * camera->dir;
                camera->high = cameraX;
                if (braking) {
                    if (camera->dir == 1) {
                        if (cameraX > targetX)
                            camera->high = targetX;
                    } else if (cameraX < targetX) {
                        camera->high = targetX;
                    }
                }
            } else {
                camera->speed = 1;
                camera->moving = 0;
            }
        }

    moveCards:
        move = bjCardMoves;
        for (i = 0; i != 28; i++, move++) {
            framesLeft = move->framesLeft;
            if (framesLeft != 0) {
                moveFrames = move->frames;
                moveCard = move->main;
                remainder = move->accum + move->dist;
                cardX = (s16)((u32)moveCard->x >> 16);
                while (remainder >= moveFrames) {
                    remainder -= moveFrames;
                    cardX += (s16)move->dir;
                }
                moveCard->x = cardX * 65536;
                move->accum = remainder;
                move->framesLeft = framesLeft - 1;
            }
        }

        counter = bjCoinWork->counters;
        for (i = 4; i != 0; i--, counter++) {
            if (counter->framesLeft > 0) {
                if (i == 4 && counter->framesLeft == 1)
                    sndStopCasinoSe(0x510A);
                accum = counter->accum + counter->amount;
                frames = counter->frames;
                counter->framesLeft--;
                counter->accum = accum;
                if (accum >= frames) {
                    steps = accum / frames;
                    if (steps == 0)
                        steps = 1;
                    counter->shown += steps * counter->step;
                    counter->accum = accum - steps * frames;
                }
            }
        }
        finished = states[bjState]();
        sysWaitFrame(0);
        bjFrameCount++;
    } while (!finished);

    sysGameWork.delta = bjCoinWork->count;
    sysGameWork.jackpot = bjCoinWork->percent;
    drawFadeOutBlack(64);
    drawFadeWait();
    casHelpFree();
    sysCallbackRemove(bjDraw);
    for (sound = 0x5100; sound != 0x510B; sound++)
        sndStopCasinoSe(sound);
    sndFreeFieldBank();

    sysMemFree(bjCoinWork);
    sysMemFree(bjPayouts);
    sysMemFree(bjBetTotal);
    sysMemFree(bjCamera);
    sysMemFree(bjJackpotFlag);
    sysMemFree(bjReshuffleFlag);
    sysMemFree(bjActionMenu);
    sysMemFree(bjHandLabelSlide);
    sysMemFree(bjShoe);
    sysMemFree(bjPrompts);
    sysMemFree(bjPanelScroll);
    sysMemFree(bjPlayers);
    sysMemFree(bjFirstPlayer);
    sysMemFree(bjLastPlayer);
    sysMemFree(bjInfoPlayer);
    sysMemFree(bjCurPlayer);
    sysMemFree(bjBetEntries);
    sysMemFree(bjDealerHand);
    sysMemFree(bjBetCursor);
    sysMemFree(bjBetPanelAnim);
    sysMemFree(bjResultPanel);
    sysMemFree(bjDealAnim);
    sysMemFree(bjTurnEndWork);
    sysMemFree(bjMainValueD);
    sysMemFree(bjCardMoves);
    sysMemFree(bjPayoutAnim);
    sysMemFree(bjSeatMarkers);
    sysMemFree(bjMainValueC);
    sysMemFree(bjSeatOrder);
    sysMemFree(bjHandResults);
    sysMemFree(bjCardScatter);
    sysMemFree(bjBetTargets);
    sysMemFree(bjQuitDone);
    sysMemFree(bjDimRect);
    sysMemFree(bjInfoGauge);
    sysMemFree(bjDoubleIconFade);
    casFreeTextures();
    bjFreePictureSlots(bjTextures, bjTextures + 21);
    bjFreePictureSlots(bjCardTextures, bjCardTextures + 4);
    bjFreePictureSlots(bjPortraitTextures, bjPortraitTextures + 21);
}
#else
INCLUDE_ASM(bjMain);
#endif

INCLUDE_ASM(bjSplitDealSecond);
INCLUDE_ASM(bjUpdateQuit);
INCLUDE_ASM(bjUpdateAutoBet);
INCLUDE_ASM(bjEvalHand);

#ifdef NON_MATCHING
/* float literal pool relocations and state/loop scheduling (489 positional words differ; 584 vs 583 words) */
void bjDrawResultPanel(s32 unused)
{
    s32 texture0 = casGetTexture(13);
    s32 texture1 = casGetTexture(13);
    s32 texture2 = casGetTexture(13);
    s32 texture3 = casGetTexture(13);
    s32 texture4 = casGetTexture(13);
    s32 texture5 = casGetTexture(13);
    bjDrawTile_t tiles[] = {
        {texture0, 200, 64, 40, 64},
        {texture1, 160,  0, 40, 64},
        {texture2, 240, 64, 40, 64},
        {texture3, 320, 64, 40, 64},
        {texture4, 440,  0, 40, 64},
        {texture5, 280, 64, 40, 64},
    };
    bjResultPanel_t *panel = bjResultPanel;
    bjPanelScroll_t *scroll = bjPanelScroll;
    u16 state = panel->value;
    bjDrawTile_t *tile;
    bjPlayer_t *player;
    s32 slide;
    s32 i, x;
    s32 panelY, titleY;
    s16 rowBase, rectY;
    u16 row;
    s32 visibleCount;
    f32 titleDrawY;

    switch ((s16)state) {
    case 0: {
        s16 scrollPos = scroll->pos + 16;
        s32 speed = panel->speed - 0x8000;
        slide = panel->slide - speed;
        panel->speed = speed;
        panel->slide = slide;
        scroll->pos = scrollPos;
        if (scrollPos > 61) {
            scroll->pos = 61;
        }
        if (speed <= 0) {
            state = 2;
            panel->value = state;
        } else {
            state = panel->value;
        }
        break;
    }
    case 1: {
        s32 speed = panel->speed + 0x8000;
        slide = panel->slide + speed;
        panel->speed = speed;
        panel->slide = slide;
        if (slide >= 0x1180000) {
            panel->id = 0;
        }
        break;
    }
    default:
        slide = panel->slide;
        break;
    }
    if ((s16)state == 2) {
        s32 data = panel->data + bjStepSize;
        panel->data = data;
        if (data >= bjMemberCount * 8 + 24) {
            panel->value = 3;
            panel->data = 0;
        }
    } else if ((s16)state == 3) {
        s32 data = panel->data + bjStepSize;
        panel->data = data;
        if (data >= 120) {
            panel->value = 4;
            panel->data = 0;
        }
    }
    tile = tiles;
    x = 131;
    do {
        drawCmdCreateSprite(tile->texture, 17, -1, (f32)tile->u, (f32)tile->v,
                            (f32)tile->w, (f32)tile->h, (f32)x, (f32)(36 - (slide >> 16)));
        x += 30;
        ++tile;
        if (x == 311) {
            break;
        }
        slide = panel->slide;
    } while (1);

    panelY = (s16)(panel->slide >> 16);
    titleY = panelY + 108;
    rowBase = titleY;
    row = rowBase + 13;
    for (i = 0; i < 129; ++i, ++row) {
        s32 color = (i & 1) ? 0xFF212121 : 0xFF101010;
        menuDrawLine(17, 87, row, 353, row, color, color);
    }
    rectY = rowBase + 14;
    menuDrawRect(17, 265, rectY, 26, 129, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000);
    titleDrawY = (f32)titleY;
    menuDrawRect(17, 87, rowBase + 1, 265, 11, 0x7F000000, 0x7F000000, 0x7F000000, 0x7F000000);
    menuDrawRect(17, 265, rectY, 26, 109, 0x7F000000, 0x7F000000, 0x7F000000, 0x7F000000);
    menuDrawRect(17, 296, rectY, 56, 127, 0x7F000000, 0x7F000000, 0x7F000000, 0x7F000000);
    drawCmdCreateSprite(casGetTexture(10), 17, -1, 0.0f, 160.0f, 272.0f, 144.0f, 84.0f, titleDrawY);
    drawCmdCreateSprite(casGetTexture(1), 17, -1, 216.0f, 32.0f, 24.0f, 16.0f, 95.0f, titleDrawY);
    drawCmdCreateSprite(casGetTexture(1), 17, -1, 184.0f, 32.0f, 32.0f, 16.0f, 166.0f, titleDrawY);
    drawCmdCreateSprite(casGetTexture(1), 17, -1, 216.0f, 48.0f, 24.0f, 16.0f, 266.0f, titleDrawY);
    drawCmdCreateSprite(casGetTexture(1), 17, -1, 200.0f, 64.0f, 24.0f, 16.0f, 313.0f, titleDrawY);
    drawCmdCreateSprite(casGetTexture(1), 17, -1, 80.0f, 64.0f, 48.0f, 16.0f, 200.0f, (f32)(panelY + 232));

    player = bjPlayers;
    row = rowBase;
    for (i = 0; i < bjMemberCount; ++i, ++player, row += 21) {
        s16 bet = (u16)player->live.hands[0].bet + (u16)player->live.hands[1].bet;
        s16 betY = row + 19;
        s32 frameColor = (bet & 255) ? 0xCCAEAEAE : 0xFF000000;
        s32 faceColor = (bet & 255) ? -1 : 0xCC000000;

        casDrawNumber(bet, 278, (s16)row + 19);
        menuDrawRect(17, 121, betY, 55, 15, 0x7F000000, 0x7F000000, 0x7F000000, 0x7F000000);
        menuDrawFrame(17, 121, betY, 54, 14, frameColor);
        drawCmdCreateSprite(bjTextures[bjFaceTextureIndex[player->live.faceTextureIndexIndex]],
                            17, faceColor, 0.0f, 0.0f, 50.0f, 16.0f, 124.0f, (f32)((s16)row + 18));
    }

    state = panel->value;
    player = bjPlayers;
    visibleCount = panel->data >> 3;
    if ((s16)state >= 3 || visibleCount > bjMemberCount) {
        visibleCount = bjMemberCount;
    }
    if (visibleCount > 0) {
        i = 0;
        row = rowBase;
        do {
            casDrawNumber(player->resultPanelValue + player->resultPanelValueC, 339, (s16)row + 19);
            ++player;
            row += 21;
        } while (++i != visibleCount);
        state = panel->value;
    }
    if ((s16)state >= 3 || panel->data >= bjMemberCount * 8 + 24) {
        casDrawNumber(*bjBetTotal, 339, panelY + 233);
    }

    player = bjPlayers;
    row = rowBase;
    for (i = 0; i < bjMemberCount; ++i, ++player, row += 21) {
        s32 frameColor = 0xFFAEAEAE;
        u32 textColor = 0xFFFFFFFF;
        s16 nameY = row + 17;
        if (player->live.hands[0].bet == 0) {
            frameColor = 0xFF464646;
            textColor = 0xFF323232;
        }
        menuDrawRect(17, 178, nameY, 80, 18, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000);
        menuDrawFrame(17, 178, nameY, 79, 17, frameColor);
        drawCmdCreateSprite(casGetTexture(1), 17, -1, (f32)(i * 16), 64.0f, 16.0f, 16.0f, 97.0f, (f32)((s16)row + 17));
        fontDrawStrCenter(menuGetCharName(player->live.datParty), 218, row + 19, 14, 14, 17, textColor, -1, 10);
    }
}
#else
INCLUDE_ASM(bjDrawResultPanel);
#endif

static inline __attribute__((always_inline)) void bjSetBetPromptWithStatus(bjPromptState_t *state, s32 changed, s16 mode, s16 arg)
{
    if (changed == 0) {
        if (state->mode != mode || state->arg != arg) {
            state->mode = mode;
            state->arg = arg;
            state->changed = 1;
        }
    } else {
        state->queuedMode = mode;
        state->queuedArg = arg;
    }
}

static inline __attribute__((always_inline)) void bjSetBetPrompt(bjPromptState_t *state, s16 mode, s16 arg)
{
    bjSetBetPromptWithStatus(state, state->changed, mode, arg);
}

#ifdef NON_MATCHING
/* 20 positional words differ: cursor-wrap register assignment and swap/prompt scheduling (size exact) */
s32 bjUpdateBetInput(void)
{
    bjBetPanelAnim_t *panel = bjBetPanelAnim;
    s32 *total = bjBetTotal;
    bjBetEntries_t *entries = bjBetEntries;
    bjBetCursor_t *cursor = bjBetCursor;

    if (casUpdateWipe(0) != 0) {
        return 0;
    }
    if (panel->state == 1) {
        return 0;
    }
    casHelpUpdate();
    if (sysPadCheckTrigger(0x100) && cursor->betBetInputFlag == 0) {
        bjPrompts_t *prompts = bjPrompts;
        bjSetBetPrompt(&prompts->first, 1, 0);
        bjSetBetPrompt(&prompts->second, 3, 2);
        sndPlaySe(0, 0);
        sndStopCasinoSe(0x510A);
        bjState = 2;
        bjCircleLatch = 0;
        bjCrossLatch = 0;
        bjCircleErrorLatch = 0;
        *bjCrossErrorLatch = 0;
        return 0;
    }
    if (sysPadCheckTrigger(0x200) && cursor->betBetInputFlag == 0) {
        if (*total > 0) {
            bjPrompts_t *prompts;
            bjCoinWork_t *coins;
            s32 current, target, wager, amount, frames;
            bjCoinCounter_t *percent;

            sndPlaySe(0, 0);
            prompts = bjPrompts;
            bjSetBetPrompt(&prompts->first, 1, 0);
            bjSetBetPrompt(&prompts->second, 3, 2);
            coins = bjCoinWork;
            percent = &coins->counters[3];
            wager = *total;
            current = percent->target;
            target = wager + current;
            panel->state = 1;
            if (target > 99999999) {
                s32 excess = target - 99999999;
                wager -= excess;
                target = current + wager;
            }
            percent->target = target;
            amount = percent->target - percent->shown;
            if (amount > 0) {
                percent->step = 1;
            } else {
                amount = -amount;
                percent->step = -1;
            }
            percent->amount = amount;
            frames = amount * 4;
            frames = frames < 20 ? frames : 20;
            percent->framesLeft = frames;
            percent->frames = frames;
            percent->accum = 0;
            bjCircleLatch = 0;
            bjCrossLatch = 0;
            bjCircleErrorLatch = 0;
            *bjCrossErrorLatch = 0;
            j_memset(bjCardScatter, 0, 0x528);
            bjActionMenu->targetX = 480;
            bjState = 4;
            return 0;
        }
        sndPlaySe(0, 4);
    }
    if (sysPadCheckTrigger(0x8000) && cursor->betBetInputFlag == 0) {
        if (bjCoinWork->count > 0 || *total > 0) {
            bjPrompts_t *prompts = bjPrompts;
            bjBetTargets_t *targets;
            bjBetEntries_t *entry;
            bjCoinWork_t *coins;
            s32 *availableBet;
            u16 *target;
            s32 limit, available;
            s16 count, remaining;
            s32 i;
            s16 change;

            bjSetBetPrompt(&prompts->first, 1, 0);
            bjSetBetPrompt(&prompts->second, 3, 2);
            targets = bjBetTargets;
            entry = bjBetEntries;
            j_memset(targets, 0, sizeof(*targets));
            availableBet = bjBetTotal;
            coins = bjCoinWork;
            limit = bjMemberCount * 10;
            count = bjMemberCount;
            available = coins->count + *availableBet;
            remaining = limit < available ? limit : available;
            target = targets->targets + count - 1;
            entry = entry + count - 1;
            change = 0;
            for (i = 0; i < bjMemberCount; i++, target--, entry--) {
                s16 bet = remaining / count;
                s16 diff;
                count--;
                *target = bet;
                remaining -= bet;
                diff = bet - entry->bet;
                change += diff > -diff ? diff : -diff;
            }
            if (change >= 9) {
                sndPlayCasinoSe(0x510A);
            } else {
                sndPlaySe(0, 0);
            }
            bjActionMenu->targetX = 480;
            bjState = 3;
            return 0;
        }
        sndPlaySe(0, 4);
    }

    if (!sysPadCheckHeld(0x2000)) {
        bjCircleLatch = 0;
        bjCircleErrorLatch = 0;
    }
    if (!sysPadCheckHeld(0x4000)) {
        bjCrossLatch = 0;
        *bjCrossErrorLatch = 0;
    }
    if (sysPadCheckTriggerBits(0x2000)) {
        switch (cursor->betBetInputFlag) {
        case 0: {
            s32 column = cursor->count;
            if (column == 1) {
                goto circleAddBet;
            }
            if (column == 2) {
                goto circleToggleManual;
            }
            if (column == 0) {
                if (bjCircleLatch != 1) {
                    bjCircleLatch = 1;
                    sndPlaySe(0, 0);
                    if (bjMemberCount >= 2) {
                        bjBetCursor_t *swap = bjBetCursor;
                        s16 column;
                        s16 swapY, nextRow;
                        s32 changed;
                        u16 x;
                        bjPrompts_t *prompts;

                        swap->betInputIndex = swap->betEntriesIndex;
                        column = swap->count;
                        x = bjBetCursorX[column];
                        swap->betInputValueC = column == 0;
                        swapY = swap->betEntriesIndex * 16 + 130;
                        swap->betInputFlag = 1;
                        swap->betPanelFlag = 0;
                        swap->arrowPulseUp = 0;
                        cursor->betBetInputFlag = 1;
                        prompts = bjPrompts;
                        changed = prompts->first.changed;
                        nextRow = (u16)cursor->betEntriesIndex + 1;
                        swap->swapSrcY = swapY;
                        swap->pulseAlpha[0] = 127;
                        swap->pulseAlpha[1] = 255;
                        swap->x = x;
                        cursor->betEntriesIndex = nextRow;
                        bjSetBetPromptWithStatus(&prompts->first, changed, 1, 0);
                        bjSetBetPrompt(&prompts->second, 3, 2);
                    }
                }
            }
            break;

        circleAddBet:
            if (bjCoinWork->count <= 0) {
                if (bjCircleErrorLatch == 0) {
                    sndPlaySe(0, 4);
                }
                bjCircleErrorLatch = 1;
                break;
            }
            {
                s32 bet = (s16)entries[cursor->betEntriesIndex].bet + 1;
                if (bet < 11) {
                    bjCoinWork_t *coins;
                    bjPromptState_t *prompt;
                    bjBetEntries_t *entry;
                    s32 count, changed;
                    sndPlayCasinoSe(0x5100);
                    (*total)++;
                    coins = bjCoinWork;
                    entry = &entries[cursor->betEntriesIndex];
                    prompt = &bjPrompts->second;
                    count = coins->count - 1;
                    changed = prompt->changed;
                    entry->bet = bet;
                    coins->betsCount = 0;
                    coins->count = count;
                    coins->coinsShown = count;
                    bjSetBetPromptWithStatus(prompt, changed, 2, 3);
                    break;
                }
            }
            if (bjCircleErrorLatch == 0) {
                sndPlaySe(0, 4);
            }
            bjCircleErrorLatch = 1;
            break;

        circleToggleManual:
            if (bjCircleLatch != 1) {
                bjCircleLatch = 1;
                sndPlaySe(0, 0);
                entries[cursor->betEntriesIndex].manual ^= 1;
            }
            break;
        }
        case 1:
            if (bjCircleLatch != 1) {
                goto circleSwap;
            }
            break;
        }
    }
    goto afterCircle;

finishCircleSwap:
    cursor->betBetInputFlag = 0;
afterCircle:
    if (sysPadCheckTriggerBits(0x4000)) {
        switch (cursor->betBetInputFlag) {
        case 0: {
            s32 column = cursor->count;
            if ((u32)column == 1) {
                s32 bet;
                bjCoinWork_t *coins;
                s32 count;
                s16 row;
                u8 *errorLatch = bjCrossErrorLatch;
                if (*total <= 0) {
                    goto crossBetError;
                }
                bet = (s16)entries[cursor->betEntriesIndex].bet - 1;
                if (bet < 0) {
                    goto crossBetError;
                }
                sndPlayCasinoSe(0x5100);
                coins = bjCoinWork;
                (*total)--;
                count = coins->count + 1;
                row = cursor->betEntriesIndex;
                coins->betsCount = 0;
                coins->count = count;
                coins->coinsShown = count;
                entries[row].bet = bet;
                if (*total <= 0) {
                    bjSetBetPrompt(&bjPrompts->second, 3, 2);
                }
                goto afterCross;

            crossBetError:
                if (*errorLatch != 0) {
                    *errorLatch = column;
                    goto afterCross;
                }
                sndPlaySe(0, 4);
                *errorLatch = column;
            }
            break;
        }
        case 1:
            if (bjCrossLatch != 1) {
                bjBetCursor_t *current;
                bjPrompts_t *prompts;

                bjCrossLatch = 1;
                sndPlaySe(0, 1);
                current = bjBetCursor;
                current->betInputFlag = 0;
                current->betInputValueC = 0;
                prompts = bjPrompts;
                bjSetBetPrompt(&prompts->first, 0, 1);
                if (*total > 0) {
                    bjSetBetPrompt(&prompts->second, 2, 3);
                }
                cursor->betBetInputFlag = 0;
            }
            break;
        }
    }
afterCross:
    if (sysPadCheckTrigger(0x1000) && cursor->count == 1) {
        if (bjCoinWork->count <= 0 || (s16)entries[cursor->betEntriesIndex].bet >= 10) {
            sndPlaySe(0, 4);
        } else {
            bjBetEntries_t *entry;
            bjCoinWork_t *coins;
            bjPromptState_t *prompt;
            s32 limit, available, add, left, changed;
            s32 bet;

            sndPlayCasinoSe(0x5100);
            entry = &entries[cursor->betEntriesIndex];
            coins = bjCoinWork;
            bet = (s16)entry->bet;
            limit = 10 - bet;
            available = coins->count;
            add = limit < available ? limit : available;
            prompt = &bjPrompts->second;
            *total += add;
            left = coins->count - add;
            changed = prompt->changed;
            entry->bet = bet + add;
            coins->betsCount = 0;
            coins->count = left;
            coins->coinsShown = left;
            bjSetBetPromptWithStatus(prompt, changed, 2, 3);
        }
    }
    if (sysPadCheckTriggerBits(0x80) && cursor->betBetInputFlag == 0) {
        cursor->count += 2;
        sndPlaySe(0, 2);
    }
    if (sysPadCheckTriggerBits(0x20) && cursor->betBetInputFlag == 0) {
        cursor->count++;
        sndPlaySe(0, 2);
    }
    if (sysPadCheckTriggerBits(0x10)) {
        s16 row;
        sndPlaySe(0, 2);
        row = bjMemberCount + cursor->betEntriesIndex - 1;
        cursor->betEntriesIndex = row;
        if (cursor->betBetInputFlag == 1 && cursor->betInputIndex == row % (s16)bjMemberCount) {
            cursor->betEntriesIndex = row + bjMemberCount - 1;
        }
        if (bjCircleErrorLatch != 0) {
            bjCircleErrorLatch = 0;
        }
        if (*bjCrossErrorLatch != 0) {
            *bjCrossErrorLatch = 0;
        }
    }
    if (sysPadCheckTriggerBits(0x40)) {
        s16 oldRow, row;
        sndPlaySe(0, 2);
        oldRow = cursor->betEntriesIndex;
        row = oldRow + 1;
        cursor->betEntriesIndex = row;
        if (cursor->betBetInputFlag == 1 && cursor->betInputIndex == row % (s16)bjMemberCount) {
            cursor->betEntriesIndex = oldRow + 2;
        }
        if (bjCircleErrorLatch != 0) {
            bjCircleErrorLatch = 0;
        }
        if (*bjCrossErrorLatch != 0) {
            *bjCrossErrorLatch = 0;
        }
    }
    cursor->betEntriesIndex %= (s16)bjMemberCount;
    cursor->count %= 3;
    return 0;

circleSwap: {
        bjBetEntries_t *src, *dst;
        bjBetEntries_t *swap[2];
        bjBetEntries_t **it;
        u8 saved[14];
        bjBetCursor_t *current;
        bjPrompts_t *prompts;

        bjCircleLatch = 1;
        sndPlaySe(0, 0);
        dst = &entries[cursor->betEntriesIndex];
        src = &entries[cursor->betInputIndex];
        /* Exchange the data and current Y, leaving the slot destination Y intact. */
        j_memcpy(saved, dst, sizeof(saved));
        j_memcpy(dst, src, sizeof(saved));
        j_memcpy(src, saved, sizeof(saved));
        swap[0] = dst;
        swap[1] = src;
        it = swap;
        do {
            bjBetEntries_t *entry = *it;
            s16 distance = entry->homeY - entry->y;
            if (distance > 0) {
                entry->moveDir = 1;
            } else {
                distance = -distance;
                entry->moveDir = -1;
            }
            entry->moveDist = distance;
            entry->moveFrames = 8;
            entry->betPanelCount = 0;
        } while (++it != swap + 2);
        current = bjBetCursor;
        current->betInputFlag = 0;
        current->betInputValueC = 0;
        prompts = bjPrompts;
        bjSetBetPrompt(&prompts->first, 0, 1);
        if (*total > 0) {
            bjSetBetPrompt(&prompts->second, 2, 3);
        }
        goto finishCircleSwap;
    }
}
#else
INCLUDE_ASM(bjUpdateBetInput);
#endif

#ifdef NON_MATCHING
/* hand and dealt-card store scheduling and temporary registers (26 aligned differences) */
void bjSplitDealFirst(bjPlayerB_t *player, bjDealAnim_t *anim)
{
    bjCard_t *splitCard = &player->cards[1][0];
    bjCard_t *secondCard = &player->cards[0][1];
    bjEvalHandWork_t *firstHand = &player->hands[0];
    bjEvalHandWork_t *secondHand = &player->hands[1];
    bjCard_t *firstCards = player->cards[0];
    bjCardMoves_t *move;
    bjShoeCard_t *shoe;
    bjCard_t *card;
    s16 slotX;
    s16 target;
    s32 startX;
    s32 remaining;

    bjResetSplitHand(firstHand);
    bjResetSplitHand(secondHand);
    j_memcpy(splitCard, secondCard, sizeof(*splitCard));
    j_memset(secondCard, 0, sizeof(*secondCard));

    slotX = player->slot * 480;
    move = bjCardMoves;
    target = slotX + 167;
    remaining = 28;
    while (move->framesLeft != 0) {
        ++move;
        if (--remaining == 0) {
            goto deal;
        }
    }
    target = bjSplitDistance(target, splitCard->screenX);
    if (target != 0) {
        s32 direction = 1;
        if (target < 0) {
            target = -target;
            direction = -1;
        }
        move->frames = move->framesLeft = 36;
        move->main = splitCard;
        move->dist = target;
        move->dir = direction;
        move->accum = 0;
    }

deal:
    shoe = bjShoePos;
    startX = (u32)(slotX + 4) << 16;
    if (shoe->suit == -1) {
        bjShoePos = bjShoe;
        *bjReshuffleFlag = 1;
    }
    shoe = bjShoePos;
    card = &firstCards[(s16)player->hands[0].count];
    card->suit = shoe->suit;
    card->roundCount = 0;
    card->rank = shoe->rank;
    card->value14 = 0;
    card->flip = 0;
    card->dealRoundCount = -0x8A8000;
    card->x = startX;
    card->value10 = 0x02000000;
    player->hands[0].count++;
    player->hands[0].label = -1;
    bjShoePos = shoe + 1;
    secondCard->dealerFlag = 1;
    anim->speed = 0xF0000;
    anim->card = secondCard;
}
#else
INCLUDE_ASM(bjSplitDealFirst);
#endif

INCLUDE_ASM(bjLayoutHand);
INCLUDE_ASM(bjNextHand);
INCLUDE_ASM(bjUpdateSettle);
INCLUDE_ASM(bjDrawPlayerBox);
INCLUDE_ASM(bjCheckHandState);
INCLUDE_ASM(bjUpdateTurnEnd);
INCLUDE_ASM(bjUpdateHit);

static inline void bjSetSplitPayoutRow(bjEvalHandWork_t *hand)
{
    s16 row = hand->label - 1;
    u8 payout = 0;
    if ((u16)row < 9)
        payout = (u8)bjHandPayoutRow[row];
    hand->payoutRow = payout;
}

s32 bjUpdateSplit(void)
{
    bjSplitStepFn steps[2];
    bjSplitStepFn second = bjSplitStepTable[1];
    bjSplitStepFn first = bjSplitStepTable[0];
    bjDealAnim_t *anim = bjDealAnim;
    bjPlayerB_t *player = bjCurPlayer->obj;

    steps[1] = second;
    steps[0] = first;
    switch (anim->state) {
    case 0:
        anim->delay = 16;
        anim->state = 1;
        break;
    case 1: {
        s16 delay = anim->delay;
        if (delay > 0) {
            anim->delay = delay - 1;
            return 0;
        }
        j_memset(anim, 0, sizeof(*anim));
        anim->state = 2;
        break;
    }
    case 2:
        steps[anim->mode](player, anim);
        sndPlayCasinoSe(0x5102);
        anim->state = 3;
        /* fall through */
    case 3: {
        bjCard_t *card = anim->card;
        anim->speed -= 0x8000;
        card->dealRoundCount += anim->speed;
        if (anim->speed <= 0) {
            player = bjCurPlayer->obj;
            bjEvalHand(player);
            anim->state = 2;
            if (++anim->mode >= 2) {
                bjEvalHandWork_t *hand = player->hands;
                bjSetSplitPayoutRow(hand);
                bjSetSplitPayoutRow(hand + 1);
                bjCheckHandState();
            }
        }
        break;
    }
    }
    return 0;
}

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

#ifdef NON_MATCHING
/* Register allocation, duplicated scroll paths and division literal placement (585 words differ, 582 vs 592 words). */
s32 bjStartRound(void)
{
    bjCardScatter_t *scatter = bjCardScatter;
    bjPanelScroll_t *panel = bjPanelScroll;
    bjFirstPlayer_t *firstPlayer = bjFirstPlayer;
    u8 state;
    s16 panelX;

    if (firstPlayer->bjPlayer == NULL || bjPlayerCount == 0)
        scatter->state = 2;
    state = scatter->state;
    if (state == 1)
        goto scatterCards;
    if (state == 0)
        goto prepareScatter;
    if (state == 2)
        goto resetRound;
    if (state == 3)
        goto finishRound;

scrollPanel:
    panelX = panel->pos;
    if (panelX >= -271)
        goto movePanel;
clearPanel:
    if (bjPanelScroll->flag != 0) {
        bjPanelScroll->flag = 0;
        bjHandLabelSlide->flag = 0;
        return 0;
    }
    goto clearLabel;

movePanel:
    panel->pos = panelX - 16;
clearLabel:
    bjHandLabelSlide->flag = 0;
    return 0;

scatterCards: {
    s32 count = scatter->count;
    bjStartRoundBuf_t *entry = scatter->entries;
    s32 i;
    s16 timer;

    for (i = 0; i < count; i++, entry++) {
        bjCard_t *card = entry->card;
        s32 velocity = entry->velocity + entry->acceleration;
        s16 spin = entry->spinStep;

        entry->velocity = velocity;
        card->roundCount += spin;
        card->dealRoundCount += velocity;
    }
    timer = scatter->timer + 1;
    scatter->timer = timer;
    if (timer < 51)
        goto scrollPanel;
    scatter->state = 2;
    panelX = panel->pos;
    if (panelX < -271)
        goto clearPanel;
    goto movePanel;
}

prepareScatter: {
    bjPlayerB_t *player = firstPlayer->bjPlayer;
    bjStartRoundBuf_t *entry = scatter->entries;
    bjDealerHand_t *dealer;
    bjCard_t *card;
    s32 i;

    for (i = 0; i < bjPlayerCount; i++, player = player->next) {
        entry = bjQueueScatterCards(scatter, entry, player, 0);
        entry = bjQueueScatterCards(scatter, entry, player, 1);
    }
    dealer = bjDealerHand;
    card = dealer->bjCardTable;
    if ((s16)dealer->index > 0) {
        i = 0;
        do {
            entry->card = card;
            entry->acceleration = (sysRand() & 0x3f00) + 0x4000;
            entry->spinStep = (sysRand() % 511) - 256;
            i++;
            card++;
            entry++;
            scatter->count++;
        } while (i < (s16)dealer->index);
    }
    scatter->state = 1;
    panelX = panel->pos;
    if (panelX < -271)
        goto clearPanel;
    goto movePanel;
}

finishRound:
    bjInfoBoxX[4] = 20;
    bjState = 5;
    bjInfoBoxX[2] = 8;
    goto scrollPanel;

resetRound: {
    bjPlayer_t *player = bjPlayers;
    bjDealerHand_t *dealer;
    bjBetEntries_t *bet;
    bjPlayer_t *players;
    bjPlayerB_t *first = NULL;
    bjPlayerB_t *last = NULL;
    bjPlayerB_t **lastPlayer;
    bjPlayerB_t *active;
    bjInfoPlayer_t *infoPlayer;
    bjCurPlayerB_t *currentPlayer;
    bjSeatMarkers_t *seats;
    bjCamera_t *camera;
    u8 *order;
    u16 *x;
    s8 *shade;
    s32 count = 0;
    s32 i;
    s16 pos;

    for (i = 0; i < bjMemberCount; i++, player++) {
        j_memset(player, 0, sizeof(*player));
        player->valueC = -1;
        player->valueF = -1;
    }
    dealer = bjDealerHand;
    j_memset(dealer, 0, sizeof(*dealer));
    dealer->label = -1;
    j_memset(bjCamera, 0, sizeof(*bjCamera));
    bjInfoPlayer->player = NULL;
    bjCurPlayer->obj = NULL;
    bjFirstPlayer->bjPlayer = NULL;
    *bjLastPlayer = NULL;
    j_memset(bjActionMenu, 0, sizeof(*bjActionMenu));
    bjActionMenu->targetX = 480;
    bjActionMenu->x = 480;
    j_memset(bjCardMoves, 0, 28 * sizeof(*bjCardMoves));
    j_memset(bjHandResults->faceExpr, 0, sizeof(bjHandResults->faceExpr));
    j_memset(bjHandResults->s, 0, sizeof(bjHandResults->s));

    bet = bjBetEntries;
    players = bjPlayers;
    for (player = players, i = 0; i < bjMemberCount; i++, player++, bet++) {
        player->manual = bet->manual;
        player->faceTextureIndexIndex = bet->faceTextureIndexIndex;
        player->hands = bet->bet;
        player->id = bet->charId;
        player->roundBet = bet->bet;
        player->panelX = bet->panelX;
        player->roundValueC = bet->betsValue;
        player->charId = bet->nameAlpha;
    }
    order = bjSeatOrder;
    lastPlayer = bjLastPlayer;
    firstPlayer = bjFirstPlayer;
    infoPlayer = bjInfoPlayer;
    currentPlayer = bjCurPlayer;
    for (player = players, i = 0; i < bjMemberCount; i++, player++) {
        bjPlayerB_t *candidate = &player->live;
        candidate->seat = i;
        if (player->hands != 0) {
            count++;
            if (first == NULL)
                first = candidate;
            if (last != NULL)
                last->next = candidate;
            candidate->prev = last;
            last = candidate;
        }
    }
    bjPlayerCount = count;
    first->prev = last;
    last->next = first;
    firstPlayer->bjPlayer = first;
    *lastPlayer = last;
    infoPlayer->player = first;
    currentPlayer->obj = first;

    for (player = players, i = 0; i < bjMemberCount; i++, player++) {
        if (player->hands != 0)
            player->slot = --count;
        else
            player->slot = -1;
    }
    j_memset(order, 0, 5);
    for (active = *lastPlayer, i = 0; i < bjPlayerCount; i++, active = active->prev)
        *order++ = active->faceTextureIndexIndex;

    seats = bjSeatMarkers;
    player = bjPlayers;
    x = seats->x;
    shade = seats->shade;
    pos = 65;
    do {
        *x++ = pos;
        pos -= 11;
    } while (pos != 10);
    for (i = 0; i < bjMemberCount; i++, player++)
        *shade++ = player->hands == 0 ? 64 : 128;
    seats->arrows = bjPlayerCount >= 2;
    seats->pulseStep = -8;
    seats->cursorX = seats->x[0] - 1;
    seats->pulseAlpha = 128;

    camera = bjCamera;
    camera->moving = 0;
    pos = firstPlayer->bjPlayer->slot * 480;
    camera->high = pos;
    camera->targetX = pos;
    bjDealAnim->state = 0;
    bjActionPayouts(firstPlayer->bjPlayer);

    active = bjInfoPlayer->player;
    if (active != NULL) {
        if (active->manual != 0) {
            bjInfoGauge->nameAlpha = 0;
            bjInfoGauge->frameOffset = 0;
        } else {
            bjInfoGauge->nameAlpha = 33;
            bjInfoGauge->frameOffset = 52;
        }
    }
    panelX = panel->pos;
    if (panelX >= -271)
        goto movePanel;
    scatter->state = 3;
    goto scrollPanel;
}
}
#else
INCLUDE_ASM(bjStartRound);
#endif

#ifdef NON_MATCHING
/* jump table in non-data unit; branch scheduling and register allocation (518 positional words differ, 583 vs 580 words) */
s32 bjUpdateDeal(void)
{
    bjDealAnim_t *deal = bjDealAnim;
    bjInfoPlayer_t *info = bjInfoPlayer;
    bjDealerHand_t *dealer = bjDealerHand;
    bjPlayerB_t *player = info->player;
    bjCamera_t *camera = bjCamera;
    bjShoeCard_t *shoe;
    bjCard_t *card;
    bjCard_t *cards;
    s32 speed;
    s16 count;

    switch (deal->state) {
    case 2: {
        s16 distance = camera->high - camera->targetX;
        s16 absolute = distance > -distance ? distance : -distance;
        if (absolute < 240) {
            deal->state = 0;
        }
        break;
    }
    case 0:
        count = player->hands[0].count;
        if (count >= 2) {
            bjHandLabelSlide->flag = 1;
            bjActionMenu->targetX = 349;
            deal->state = 0;
            bjCheckHandState();
            break;
        } else {
            s32 x = (u32)(count * 8 - 4) << 16;

            shoe = bjShoePos;
            if (shoe->suit == -1) {
                bjShoePos = bjShoe;
                *bjReshuffleFlag = 1;
                count = player->hands[0].count;
                shoe = bjShoePos;
            }
            cards = player->cards[0];
            card = &cards[count];
            card->suit = shoe->suit;
            card->roundCount = 0;
            card->rank = shoe->rank;
            card->value14 = 0;
            card->flip = 0;
            card->x = x;
            count = player->hands[0].count + 1;
            card->dealRoundCount = -0x8A8000;
            card->value10 = 0x02000000;
            player->hands[0].count = count;
            player->hands[0].label = 0xFF;
            bjShoePos = shoe + 1;
            cards[count - 1].dealerFlag = 0;
            sndPlayCasinoSe(0x5102);
            speed = 0xF0000;
            deal->speed = speed;
            deal->state = 1;
            goto movePlayerCard;
        }
    case 1:
        speed = deal->speed;
        cards = player->cards[0];
    movePlayerCard:
        count = player->hands[0].count;
        speed -= 0x8000;
        deal->speed = speed;
        card = &cards[count - 1];
        card->dealRoundCount += speed;
        if (deal->speed <= 0) {
            bjEvalHandWork_t *hand;
            s32 x;
            s16 row;
            u8 payoutRow = 0;

            card->dealerFlag = 1;
            x = (player->slot * 60 + count) * 8 - 12;
            card->x = (u32)x << 16;
            bjEvalHand(player);
            hand = &player->hands[0];
            row = hand->label - 1;
            if ((u16)row < 9) {
                payoutRow = (u8)bjHandPayoutRow[row];
            }
            hand->payoutRow = payoutRow;
            camera = bjCamera;
            if (*bjLastPlayer != info->player) {
                bjPlayerB_t *next = player->next;
                s16 current = camera->high;
                s16 target = next->slot * 480;
                s16 direction;
                s16 distance;

                info->player = next;
                distance = target - current;
                camera->moving = 1;
                camera->flag = 0;
                direction = current < target ? 1 : -1;
                player = info->player;
                camera->targetX = target;
                camera->dir = direction;
                camera->brakeX = current + (distance >> 1) - direction;
                bjActionPayouts(player);
                deal->state = 2;
            } else {
                deal->state = 3;
            }
        }
        break;
    case 3: {
        s16 flip;
        s32 x;

        shoe = bjShoePos;
        count = dealer->index;
        flip = count == 0 ? 0 : 0x800;
        x = (u32)(count * 8 - 4) << 16;
        if (shoe->suit == -1) {
            bjShoePos = bjShoe;
            *bjReshuffleFlag = 1;
            count = dealer->index;
            shoe = bjShoePos;
        }
        cards = dealer->bjCardTable;
        card = &cards[count];
        card->suit = shoe->suit;
        card->flip = flip;
        card->rank = shoe->rank;
        card->roundCount = 0;
        card->value14 = 0;
        bjShoePos = shoe + 1;
        count = dealer->index + 1;
        dealer->index = count;
        dealer->label = 0xFFFF;
        cards[count - 1].dealerFlag = 0;
        card->dealRoundCount = -0xD90000;
        card->x = x;
        card->value10 = 0x02000000;
        if ((s16)dealer->index == 1) {
            sndPlayCasinoSe(0x5102);
            speed = 0xC0000;
            deal->speed = speed;
            deal->state = 4;
        } else {
            sndPlayCasinoSe(0x5104);
            speed = 0xC0000;
            deal->speed = speed;
            deal->state = 4;
        }
        goto moveDealerCard;
    }
    case 4:
        speed = deal->speed;
        cards = dealer->bjCardTable;
    moveDealerCard:
        count = dealer->index;
        speed -= 0x8000;
        deal->speed = speed;
        card = &cards[count - 1];
        card->dealRoundCount += speed;
        if (deal->speed <= 0) {
            s32 total = 0;
            s32 aces = 0;
            s32 i;
            s16 mask = 0;
            bjPlayerB_t *next;
            s16 current, target, distance, direction;

            dealer = bjDealerHand;
            count = dealer->index;
            cards = dealer->bjCardTable;
            if (count > 0) {
                card = cards;
                i = 0;
                do {
                    s32 rank = card->rank;
                    s32 value = 10;

                    if (rank < 11) {
                        value = rank;
                        if (rank == 1) {
                            aces++;
                            value = 11;
                        }
                    }
                    total += value;
                    card++;
                } while (++i != count);
                if (aces != 0 && total >= 22) {
                    i = 0;
                    do {
                        total -= 10;
                        if (i == aces - 1) {
                            break;
                        }
                        i++;
                    } while (total >= 22);
                }
                total = total < 22 ? total : 22;
            }
            dealer->total = total;
            if (count > 0) {
                i = 0;
                do {
                    mask |= 1U << ((cards->rank - 1) & 31);
                    cards++;
                } while (++i != count);
            }
            dealer->rankMask = mask;
            if (count < 2) {
                dealer->label = 0xFFFF;
            } else if (count == 2 && dealer->bjCardTable[1].flip != 0) {
                dealer->label = 11;
            } else if ((s16)dealer->total == 22) {
                dealer->label = 0;
            } else if (count == 2 && (s16)dealer->total == 21) {
                dealer->label = 9;
            } else {
                dealer->label = 10;
            }

            next = player->next;
            camera = bjCamera;
            current = camera->high;
            target = next->slot * 480;
            info->player = next;
            camera->moving = 1;
            distance = target - current;
            camera->flag = 0;
            direction = current < target ? 1 : -1;
            camera->targetX = target;
            camera->dir = direction;
            camera->brakeX = current + (distance >> 1) - direction;
            if (bjPlayerCount >= 2) {
                sndPlayCasinoSe(0x5103);
            }
            bjActionPayouts(info->player);
            deal->state = 2;
        }
        break;
    }
    return 0;
}
#else
INCLUDE_ASM(bjUpdateDeal);
#endif

#ifdef NON_MATCHING
/* register allocation, branch layout and scheduling (685 words differ) */
void bjApplyAction(s32 action, bjPlayerB_t *player)
{
    bjDealAnim_t *deal;
    bjActionMenu_t *menu;
    bjEvalHandWork_t *hand;
    s16 handIndex;
    s16 count;
    bjCard_t *cards;
    bjCard_t *card;
    bjShoeCard_t *shoe;
    s32 startX;
    s16 bet;
    bjCoinWork_t *coins;
    s32 target, diff, frames, jackpot;
    const s16 *offsets;

    if (action == 1)
        goto stand;
    if (action == 0)
        goto hit;
    if (action == 2)
        goto doubleBet;
    if (action != 3)
        return;
    player->applyActionFlag = 1;
    goto split;

hit:
    menu = bjActionMenu;
    menu->flags = 0x10;
    menu->cursor = 0;
    handIndex = player->nextHandFlags;
    hand = &player->hands[handIndex];
    count = hand->count;
    if (handIndex == 0) {
        shoe = bjShoePos;
        startX = (player->slot * 480 + bjApplyActionBufB[count - 1]) * 65536;
        deal = bjDealAnim;
        if (shoe->suit == -1)
            goto reshuffle;
    } else {
        shoe = bjShoePos;
        startX = (player->slot * 480 + bjApplyActionBuf[count - 1]) * 65536;
        deal = bjDealAnim;
        if (shoe->suit == -1) {
reshuffle:
            bjShoePos = bjShoe;
            *bjReshuffleFlag = 1;
            shoe = bjShoePos;
        }
    }
    cards = player->cards[handIndex];
    card = &cards[(s16)hand->count];
    card->suit = shoe->suit;
    card->roundCount = 0;
    card->rank = shoe->rank;
    card->value14 = 0;
    card->flip = 0;
    card->dealRoundCount = (s32)0xFFAC8000;
    card->x = startX;
    card->value10 = 0x02000000;
    hand->count++;
    hand->label = -1;
    bjShoePos = shoe + 1;
    cards[count].dealerFlag = 1;
    bjActionMoveCards(cards, count);
    deal->card = &cards[count];
    goto startDeal;
stand:
    handIndex = player->nextHandFlags;
    hand = &player->hands[handIndex];
    if (hand->label != 8) {
        bjTurnEndWork_t *end;
        sndPlayCasinoSe(0x5106);
        end = bjTurnEndWork;
        end->phase = 0;
        end->flag = 0;
        end->cursor = 1;
        bjState = 9;
        end->timer = 0;
    } else {
        bjPayoutAnim_t *payout = bjPayoutAnim;
        cards = player->cards[handIndex];
        payout->firstCard = &cards[0].x;
        payout->count = 60;
        payout->lastCard = &cards[(s16)hand->count - 1].x;
        payout->r = 64;
        payout->scale = 256;
        payout->valueF = 0;
        payout->rotX = 0;
        payout->rotY = 0;
        payout->rotZ = 0;
        payout->slide = 0;
        payout->a = 231;
        payout->b = 127;
        payout->g = 192;
        payout->sIndex = player->faceTextureIndexIndex;
        payout->timer = 16;
        payout->flag = 0;
        payout->final = 0;
        payout->result = 1;
        payout->hand = hand;
        payout->shake = 1;
        payout->cards = cards;
        bjState = 12;
    }
    return;
split:
    bet = player->hands[0].bet;
    coins = bjCoinWork;
    target = coins->counters[0].target - bet;
    diff = target - coins->counters[0].shown;
    coins->counters[0].target = target;
    if (diff > 0) {
        coins->counters[0].step = 1;
    } else {
        diff = -diff;
        coins->counters[0].step = -1;
    }
    jackpot = coins->counters[3].target;
    target = jackpot + bet;
    frames = diff * 4;
    frames = frames < 20 ? frames : 20;
    coins->counters[0].frames = frames;
    coins->counters[0].amount = diff;
    coins->counters[0].framesLeft = frames;
    coins->counters[0].accum = 0;
    if (target > 99999999)
        target = jackpot + (bet - (target - 99999999));
    diff = target - coins->counters[3].shown;
    coins->counters[3].target = target;
    if (diff > 0) {
        coins->counters[3].step = 1;
    } else {
        diff = -diff;
        coins->counters[3].step = -1;
    }
    frames = diff * 4;
    frames = frames < 20 ? frames : 20;
    coins->counters[3].frames = frames;
    coins->counters[3].accum = 0;
    coins->counters[3].amount = diff;
    coins->counters[3].framesLeft = frames;
    player->hands[1].bet = bet;
    bjActionPayouts(player);
    menu = bjActionMenu;
    menu->flags = 0x10;
    menu->cursor = 3;
    bjDealAnim->state = 0;
    sndPlayCasinoSe(0x5102);
    bjState = 6;
    return;
doubleBet:
    player->hands[player->nextHandFlags].dealFlag = 1;
    handIndex = player->nextHandFlags;
    hand = &player->hands[handIndex];
    bet = hand->bet;
    coins = bjCoinWork;
    target = coins->counters[0].target - bet;
    diff = target - coins->counters[0].shown;
    coins->counters[0].target = target;
    if (diff > 0) {
        coins->counters[0].step = 1;
    } else {
        diff = -diff;
        coins->counters[0].step = -1;
    }
    jackpot = coins->counters[3].target;
    target = jackpot + bet;
    frames = diff * 4;
    frames = frames < 20 ? frames : 20;
    coins->counters[0].frames = frames;
    coins->counters[0].amount = diff;
    coins->counters[0].framesLeft = frames;
    coins->counters[0].accum = 0;
    if (target > 99999999)
        target = jackpot + (bet - (target - 99999999));
    diff = target - coins->counters[3].shown;
    coins->counters[3].target = target;
    if (diff > 0) {
        coins->counters[3].step = 1;
    } else {
        diff = -diff;
        coins->counters[3].step = -1;
    }
    hand->bet += bet;
    frames = diff * 4;
    frames = frames < 20 ? frames : 20;
    coins->counters[3].frames = frames;
    coins->counters[3].accum = 0;
    coins->counters[3].amount = diff;
    coins->counters[3].framesLeft = frames;
    bjActionPayouts(player);
    menu = bjActionMenu;
    menu->cursor = 2;
    menu->flags = 0x10;
    handIndex = player->nextHandFlags;
    hand = &player->hands[handIndex];
    count = hand->count;
    offsets = handIndex == 0 ? bjApplyActionBufB : bjApplyActionBuf;
    shoe = bjShoePos;
    startX = (player->slot * 480 + offsets[count - 1]) * 65536;
    deal = bjDealAnim;
    if (shoe->suit == -1) {
        bjShoePos = bjShoe;
        *bjReshuffleFlag = 1;
        shoe = bjShoePos;
    }
    cards = player->cards[handIndex];
    card = &cards[(s16)hand->count];
    card->suit = shoe->suit;
    card->roundCount = 0;
    card->rank = shoe->rank;
    card->value14 = 0;
    card->flip = 0;
    card->dealRoundCount = (s32)0xFFAC8000;
    card->x = startX;
    card->value10 = 0x02000000;
    hand->count++;
    hand->label = -1;
    bjShoePos = shoe + 1;
    cards[count].dealerFlag = 1;
    bjActionMoveCards(cards, count);
    deal->card = &cards[count];
startDeal:
    deal->speed = 0xD0000;
    deal->state = 0;
    sndPlayCasinoSe(0x5102);
    bjState = 8;
    return;
}
#else
INCLUDE_ASM(bjApplyAction);
#endif

INCLUDE_ASM(bjUpdateActionInput);
