#include "common.h"
#include "battle/btlBgTable22.h"
#include "battle/btlMain.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "camp/cmpEquip.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "debug/dbgHit.h"
#include "debug/dbgMenu.h"
#include "debug/dbgModelMenu.h"
#include "dungeon/cmbMap.h"
#include "facility/fclPersona.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldAutoMap.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "gte/gteMatrix.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/mmpAnalyzeMember.h"
#include "quest/qstDraw.h"
#include "quest/qstEditor.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"
#include "sound/sndControl.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"
#include "title/ttlScreen.h"

typedef struct pkrCardSprite_tag {
    s32 texture;
    s32 u;
    s32 v;
    s32 width;
    s32 height;
} pkrCardSprite_t;
typedef struct bngCardPoint_tag {
    s32 x;
    s32 y;
} bngCardPoint_t;
typedef struct bngCardCenter_tag {
    s16 x;
    s16 y;
} bngCardCenter_t;
static inline __attribute__((always_inline)) void bngDrawMarkedNumber(u32 layer, s32 x, s32 y, s32 number, s32 texture)
{
    if (number >= 10) {
        f32 v = 16.0f;
        f32 w = 14.0f;
        f32 h = 15.0f;
        f32 top = y;
        drawCmdCreateSprite(texture, layer, -1, (number / 10) * 14, v, w, h, x - 4, top);
        drawCmdCreateSprite(texture, layer, -1, (number % 10) * 14, v, w, h, x + 4, top);
    } else if (number > 0) {
        drawCmdCreateSprite(texture, layer, -1, number * 14, 16.0f, 14.0f, 15.0f, x, y);
    } else if (number == 0) {
        drawCmdCreateSprite(texture, layer, -1, 140.0f, 16.0f, 14.0f, 15.0f, x, y);
    }
}

static inline __attribute__((always_inline)) void pkrFreeTextureSlots(s32 *slot, s32 *end)
{
    for (; slot != end; slot++) {
        if (*slot != 0) {
            drawFreePicture(*slot);
            *slot = 0;
        }
    }
}

static inline s32 bngMax(s32 a, s32 b)
{
    return a > b ? a : b;
}
static inline __attribute__((always_inline)) void bngResetEndButtons(bngButtons_t *button)
{
    s32 i;
    s32 alternate = 0;
    s16 delay = 0;
    for (i = 0; i != 6; i++, button++) {
        if (button->state == 0) {
            button->valueB = delay;
            button->value = alternate + 3;
            alternate ^= 1;
            delay -= 2;
        }
    }
}

static inline __attribute__((always_inline)) void bngDrawCardValue(s32 value, u32 layer, const bngCardPoint_t *pos)
{
    s32 digits = 1;
    s32 remaining = value / 10;
    s32 x = pos->x + 90;
    s32 y = pos->y + 4;
    s32 i;

    while (remaining > 0) {
        remaining /= 10;
        digits++;
    }
    for (i = 0; i < digits; i++, x -= 8) {
        s32 texture = casGetTexture(4);
        s32 next = value / 10;
        drawCmdCreateSprite(texture, layer, -1, (value - next * 10) * 6, 16.0f, 6.0f, 11.0f, x, y);
        value = next;
    }
}

static inline void *bngAlloc(size_t size)
{
    return sysMemZalloc(size);
}

static inline void pkrDrawCardRows(u32 layer, s16 x, u16 y, s32 odd, s32 even)
{
    s32 row;
    for (row = 0; row != 96; row++, y++) {
        s32 inset;
        s32 color;
        s16 left, right;
        switch (row) {
        case 0:
        case 95:
            inset = 4;
            break;
        case 1:
        case 94:
            inset = 2;
            break;
        default:
            inset = (u32)(row - 4) >= 88;
            break;
        }
        if (row & 1) {
            right = x - inset + 64;
            left = x + inset;
            color = odd;
        } else {
            right = x - inset + 64;
            left = x + inset;
            color = even;
        }
        menuDrawLine(layer, left, (s16)y, right, (s16)y, color, color);
    }
}
static inline void pkrDrawCardLabel(s32 texture, u32 layer, s32 x, s32 y)
{
    f32 top = y - 4;
    drawCmdCreateSprite(texture, layer, -1, 0.0f, 0.0f, 72.0f, 104.0f, x - 6, top);
    drawFreeAllPicturesProcB(texture, layer, -1U, 3, x - 2, top, 72.0f, 104.0f, 0.0f, 0.0f);
}
static inline void pkrDrawMark(u32 layer, s32 x, s32 y)
{
    f32 left = x + 27;
    f32 top = y + 5;
    drawCmdCreateSprite(pkrTextures[1], layer, -1, 0.0f, 0.0f, 32.0f, 10.0f, left, top);
    drawCmdCreateSpriteDstAlpha(pkrTextures[1], layer, 0xE5FFFFFF, 0.0f, 0.0f, 32.0f, 10.0f, left, top);
}

static inline s32 bngMin(s32 a, s32 b)
{
    return a < b ? a : b;
}
static inline void bngChangeBet(s32 change)
{
    casCoinWork_t *coins = casCoinWork;
    s32 bet = coins->bet + change;
    s32 betDiff = bet - coins->betShown;
    s32 coinValue, coinDiff, frames;

    coins->bet = bet;
    if (betDiff > 0) {
        coins->betDir = 1;
    } else {
        betDiff = -betDiff;
        coins->betDir = -1;
    }
    frames = bngMin(betDiff * 4, 10);
    coinValue = coins->counters - change;
    coinDiff = coinValue - coins->delta;
    coins->betFrames = frames;
    coins->betAccum = 0;
    coins->betDiff = betDiff;
    coins->betRemain = frames;
    coins->counters = coinValue;
    if (coinDiff > 0) {
        coins->coinDir = 1;
    } else {
        coinDiff = -coinDiff;
        coins->coinDir = -1;
    }
    frames = bngMin(coinDiff * 4, 10);
    coins->coinFrames = frames;
    coins->coinAccum = 0;
    coins->coinDiff = coinDiff;
    coins->coinRemain = frames;
}
static inline void bngSetCardBets(bngCard_t *cards, s32 shown)
{
    cards[0].bet = shown;
    cards[1].bet = shown;
    cards[2].bet = shown;
    cards[3].bet = shown;
}
static inline void bngSetBetPrompt(void)
{
    if (bngPrompts->active != 0) {
        bngPrompts->flag = 0;
        bngPrompts->flagB = 1;
    } else if (bngPrompts->value != 0 || bngPrompts->valueB != 1) {
        bngPrompts->value = 0;
        bngPrompts->active = 1;
        bngPrompts->valueB = 1;
    }
}
static inline u16 bngFillReel(bngBallReel_t *reel, bngIdleReelBalls_t *node)
{
    bngIdleReelBalls_t **balls = reel->idleReelBalls;
    bngIdleReelBalls_t **tail = balls;
    u16 count = 0;

    for (; node != NULL; node = node->next) {
        *tail++ = node;
        count++;
    }
    j_memcpy(tail, balls, 11 * sizeof(*balls));
    return count;
}
static inline s32 bngReelNumber(const bngIdleReelBalls_t *ball)
{
    return (ball->numberLow >> 4) + ball->numberHigh;
}
static inline s32 bngActiveBall(bngBallReel_t *reel)
{
    s32 offset = (reel->callFlags + 0x500000) % reel->callValue;
    return bngReelNumber(reel->idleReelBalls[offset >> 20]);
}
static inline void bngSetReelBallList(bngIdleReelBalls_t *head, const u8 *number)
{
    bngIdleReelBalls_t *ball = head + 1;
    u8 value;

    head->numberLow = 0;
    head->numberHigh = 0;
    head->texture = 0;
    head->balls = NULL;
    while ((value = *number++) != 0xFF) {
        ball->numberLow = value * 16;
        ball->numberHigh = value & 0xF0;
        if (value < 11)
            ball->texture = 0x7D83;
        else if (value < 21)
            ball->texture = 0x7D84;
        else if (value < 32)
            ball->texture = 0x7D85;
        else if (value < 48)
            ball->texture = 0x7D80;
        else if (value < 57)
            ball->texture = 0x7D81;
        else if (value < 60)
            ball->texture = 0x7D8A;
        else if (value == 60)
            ball->texture = 0x7D89;
        else
            ball->texture = 0x7D80;
        head->next = ball;
        ball->balls = head;
        ball->next = NULL;
        head = ball++;
    }
}

INCLUDE_DATA(casMesBackToTown);
INCLUDE_DATA(casMesQuestPlay);
INCLUDE_DATA(casMesTheater);

INCLUDE_ASM(casRunModePrompt);

s32 fldPlayEncounterTransitionArg0Arg1(void)
{
    return fldPlayEncounterTransition(0, 1);
}

INCLUDE_ASM(casUpdateWipe);
INCLUDE_ASM(casLoadTextures);
INCLUDE_ASM(casFreeTextures);

s32 casGetTexture(s32 index)
{
    return casTextures[index];
}

INCLUDE_ASM(casDrawWipe);
INCLUDE_DATA(lit_F8_08c1218c);
INCLUDE_DATA(lit_F16_08c12190);

INCLUDE_ASM(casDrawNumber);
INCLUDE_ASM(casDrawBanner);
INCLUDE_DATA(lit_F96_08c12194);
INCLUDE_DATA(lit_F32_08c12198);
INCLUDE_DATA(lit_F40_08c1219c);
INCLUDE_DATA(lit_F8_08c121a0);

INCLUDE_ASM(casDrawCountBox);
INCLUDE_DATA(lit_F96_08c121a4);
INCLUDE_DATA(lit_F32_08c121a8);
INCLUDE_DATA(lit_F40_08c121ac);
INCLUDE_DATA(lit_F72_08c121b0);
INCLUDE_DATA(lit_F8_08c121b4);
INCLUDE_DATA(lit_F80_08c121b8);
INCLUDE_DATA(lit_F16_08c121bc);

INCLUDE_ASM(casDrawRateBox);
INCLUDE_DATA(lit_F96_08c121c0);
INCLUDE_DATA(lit_F32_08c121c4);
INCLUDE_DATA(lit_F80_08c121c8);
INCLUDE_DATA(lit_F144_08c121cc);
INCLUDE_DATA(lit_F8_08c121d0);

INCLUDE_ASM(casDrawCoinBox);
INCLUDE_DATA(lit_F8_08c121d4);
INCLUDE_DATA(lit_F9_08c121d8);
INCLUDE_DATA(lit_F380_08c121dc);

INCLUDE_ASM(casDrawButtonPrompts);
INCLUDE_ASM(casDrawPromptIcon);
INCLUDE_ASM(casDrawPromptIconAt);
INCLUDE_ASM(casResetScreen);
INCLUDE_ASM(bngInitCards);
INCLUDE_ASM(bngSetReelTarget);

void bngDrawCardCell(u32 layer, s32 x, s32 y, s32 number, s32 mode, s32 texture, s32 card, s16 flags, s16 alpha)
{
    u32 bottom[4];
    u32 top[4];
    u32 blinkBottom[4];
    u32 blinkTop[4];
    u32 light, dark;
    s16 left, topEdge;
    u32 tint = (u32)alpha << 24;
    u32 halfTint = (u32)(u8)(alpha / 2) << 24;
    bngBingoAnim_t *anims = bngBingoAnims;

    bottom[0] = 0x7F00FF42;
    bottom[1] = 0x7FE826FF;
    bottom[2] = 0x7FFFFC00;
    bottom[3] = 0x7F00D2FF;
    top[0] = 0x4700FF42;
    top[1] = 0x47E826FF;
    top[2] = 0x47FFFC00;
    top[3] = 0x4700D2FF;
    blinkBottom[0] = tint | 0x00FF42;
    blinkBottom[1] = tint | 0xE826FF;
    blinkBottom[2] = tint | 0xFFFC00;
    blinkBottom[3] = tint | 0x00D2FF;
    blinkTop[0] = halfTint | 0x00FF42;
    blinkTop[1] = halfTint | 0xE826FF;
    blinkTop[2] = halfTint | 0xFFFC00;
    blinkTop[3] = halfTint | 0x00D2FF;

    switch (mode) {
    case 0:
        if (number >= 10) {
            f32 w = 14.0f;
            f32 h = 15.0f;
            f32 spriteY = y;
            drawCmdCreateSprite(texture, layer, -1, (number / 10) * 14, 0.0f, w, h, x - 4, spriteY);
            drawCmdCreateSprite(texture, layer, -1, (number % 10) * 14, 0.0f, w, h, x + 4, spriteY);
        } else if (number > 0) {
            drawCmdCreateSprite(texture, layer, -1, number * 14, 0.0f, 14.0f, 15.0f, x, y);
        } else if (number == 0) {
            drawCmdCreateSprite(texture, layer, -1, 140.0f, 16.0f, 14.0f, 15.0f, x, y);
        }
        topEdge = y - 1;
        left = x - 1;
        dark = (u32)flags << 24;
        menuDrawRect(layer, left, topEdge, 18, 18, dark, dark, dark, dark);
        break;
    case 1:
        bngDrawMarkedNumber(layer, x, y, number, texture);
        light = top[card];
        dark = bottom[card];
        menuDrawRect(layer, x - 3, y - 1, 20, 18, light, dark, light, dark);
        if (anims[card].active) {
            light = blinkTop[card];
            dark = blinkBottom[card];
            menuDrawLineDstAlphaDraw(layer, x - 3, y - 1, 20, 18, light, dark, light, dark);
        }
        break;
    case 2:
        if (number >= 10) {
            f32 spriteY = y - 3;
            f32 tensX = x - 7;
            f32 tens = (number / 10) * 21;
            f32 size = 21.0f;
            f32 v = 32.0f;
            f32 ones;
            f32 onesX;
            u32 color;
            drawCmdCreateSprite(texture, layer, -1, tens, v, size, size, tensX, spriteY);
            ones = (number % 10) * 21;
            onesX = x + 2;
            drawCmdCreateSprite(texture, layer, -1, ones, v, size, size, onesX, spriteY);
            color = tint | 0xFFFFFF;
            drawCmdCreateSpriteDstAlpha(texture, layer, color, tens, v, size, size, tensX, spriteY);
            drawCmdCreateSpriteDstAlpha(texture, layer, color, ones, v, size, size, onesX, spriteY);
        } else if (number > 0) {
            f32 u = number * 21;
            f32 spriteX = x - 3;
            f32 spriteY = y - 3;
            f32 size = 21.0f;
            f32 v = 32.0f;
            drawCmdCreateSprite(texture, layer, -1, u, v, size, size, spriteX, spriteY);
            tint |= 0xFFFFFF;
            drawCmdCreateSpriteDstAlpha(texture, layer, tint, u, v, size, size, spriteX, spriteY);
        }
        return;
    case 3:
        bngDrawMarkedNumber(layer, x, y, number, texture);
        light = top[card];
        dark = bottom[card];
        menuDrawRect(layer, x - 3, y - 1, 20, 18, light, dark, light, dark);
        break;
    }
}

INCLUDE_DATA(lit_InitDrawGroupPanel_08bfcec4);
INCLUDE_DATA(lit_F23_08c121f8);
INCLUDE_DATA(lit_F32_08c121fc);
INCLUDE_DATA(lit_F15_08c12200);
INCLUDE_DATA(lit_F16_08c12204);
INCLUDE_DATA(lit_F8_08c12208);
INCLUDE_DATA(lit_F44_08c1220c);
INCLUDE_DATA(lit_F52_08c12210);
INCLUDE_DATA(lit_F160_08c12214);
INCLUDE_DATA(lit_F152_08c12218);

INCLUDE_ASM(bngDrawGroupPanel);
INCLUDE_DATA(bngPanelsTable);
INCLUDE_DATA(lit_F280_08c1221c);
INCLUDE_DATA(lit_F8_08c12220);
INCLUDE_DATA(lit_F112_08c12224);
INCLUDE_DATA(lit_F168_08c12228);
INCLUDE_DATA(lit_F40_08c1222c);
INCLUDE_DATA(lit_F72_08c12230);
INCLUDE_DATA(lit_F24_08c12234);
INCLUDE_DATA(lit_F208_08c12238);
INCLUDE_DATA(lit_F96_08c1223c);
INCLUDE_DATA(lit_F16_08c12240);
INCLUDE_DATA(lit_F144_08c12244);
INCLUDE_DATA(lit_F128_08c12248);
INCLUDE_DATA(lit_F192_08c1224c);
INCLUDE_DATA(lit_F48_08c12250);
INCLUDE_DATA(lit_F100_08c12254);
INCLUDE_DATA(lit_F18_08c12258);
INCLUDE_DATA(lit_F70_08c1225c);
INCLUDE_DATA(lit_F17_08c12260);
INCLUDE_DATA(lit_F83_08c12264);

INCLUDE_ASM(bngDrawPanels);
INCLUDE_ASM(bngDrawCardFrame);
INCLUDE_DATA(lit_F23_08c12268);
INCLUDE_DATA(lit_F32_08c1226c);
INCLUDE_DATA(lit_F15_08c12270);
INCLUDE_DATA(lit_F16_08c12274);
INCLUDE_DATA(lit_F8_08c12278);
INCLUDE_DATA(lit_F7_08c1227c);
INCLUDE_DATA(lit_F9_08c12280);

INCLUDE_ASM(bngDrawBall);
INCLUDE_DATA(lit_F32_08c12284);
INCLUDE_DATA(lit_F15_08c12288);
INCLUDE_DATA(lit_F16_08c1228c);
INCLUDE_DATA(lit_F8_08c12290);
INCLUDE_DATA(lit_F7_08c12294);
INCLUDE_DATA(lit_F9_08c12298);
INCLUDE_DATA(lit_F27_08c1229c);
INCLUDE_DATA(lit_F23_08c122a0);

INCLUDE_ASM(bngDrawReelBall);
INCLUDE_DATA(bngPanelLayout_0);
INCLUDE_DATA(bngPanelLayout_1);
INCLUDE_DATA(bngPanelLayout_2);

INCLUDE_ASM(bngSetPanelLayout);
INCLUDE_DATA(bngBingoTextY);
INCLUDE_DATA(lit_InitDrawBingoText_08bfd02c);

INCLUDE_ASM(bngDrawBingoText);

INCLUDE_DATA(lit_InitDrawCards_08bfd040);
INCLUDE_DATA(lit_InitDrawCards_08bfd050);
INCLUDE_DATA(lit_InitDrawCards_08bfd060);
INCLUDE_DATA(lit_F16_08c122a4);
INCLUDE_DATA(lit_F6_08c122a8);
INCLUDE_DATA(lit_F11_08c122ac);
INCLUDE_DATA(lit_SGfff_08c122b0);

#ifdef NON_MATCHING
/* literal pools, register allocation and branch layout (611 words differ) */
void bngDrawCards(void)
{
    s32 textures[4] = { bngTextures[5], bngTextures[6], bngTextures[7], bngTextures[8] };
    s32 showPayout[4] = { 0, 0, 0, 0 };
    bngCardCenter_t centers[4] __attribute__((aligned(4))) = { {153, 66}, {153, 204}, {308, 66}, {308, 204} };
    bngCardPoint_t positions[4] = { {111, 9}, {111, 147}, {266, 9}, {266, 147} };
    bngCallWork_t *call = bngCallWork;
    u32 frameLayer = 18;
    u32 digitLayer = 17;
    s32 tick;
    bngCard_t *card;
    bngCardPoint_t *pos;
    s32 *style;
    s32 *texture;
    s32 cardIndex;

    if ((u32)bngState < 6) {
        frameLayer = 16;
        digitLayer = 15;
    }
    tick = (s16)call->owner;
    if (tick > 0) {
        tick = (s16)(tick - 1);
        call->owner = tick;
        if (bngQuickMode == 0) {
            if (btlStreamCheckActive(1) == 0) {
                if ((tick & 31) == 16)
                    sndPlayCasinoSe(0x530B);
            }
        }
    }

    card = bngCards;
    pos = positions;
    style = showPayout;
    do {
        s32 timer = card->timer;
        if (timer > 0) {
            card->timer = --timer;
            if (timer >= 150) {
                s32 acc = card->acc + card->step;
                card->acc = acc;
                if (acc >= 150) {
                    s32 count = acc / 150;
                    s32 consumed;
                    if (count == 0) {
                        count = 1;
                        consumed = 150;
                    } else {
                        consumed = count * 150;
                    }
                    card->shown += count;
                    if (card->shown > 999999)
                        card->shown = 999999;
                    card->acc -= consumed;
                }
                timer = card->timer;
            }
        }
        if (timer != 0)
            goto payout;
        if (card->payout > 0) {
            if (!(bngFrameCount & 64))
                goto payout;
        }
        bngDrawCardValue(card->bet, digitLayer, pos);
        *style = 0;
        goto nextValue;
    payout:
        bngDrawCardValue(card->shown, digitLayer, pos);
        *style = 1;
    nextValue:
        card++;
        pos++;
        style++;
    } while (style != showPayout + 4);

    card = bngCards;
    pos = positions;
    style = showPayout;
    texture = textures;
    if (bngState != 2) {
        s32 visible = ((tick ^ 16) >> 4) & 1;
        s16 called = call->number;
        for (cardIndex = 0; cardIndex != 4; cardIndex++, card++, pos++, style++, texture++) {
            s32 x = pos->x;
            s32 y = pos->y;
            bngCell_t *cell;
            s32 i;

            bngDrawCardFrame(frameLayer, x, y, *style, cardIndex);
            x += 6;
            y += 20;
            cell = card->cells;
            for (i = 0; i != 25; i++, cell++) {
                u16 state = cell->state;
                if (state & 8) {
                    bngDrawCardCell(frameLayer + 1, x + (i % 5) * 19, y + (i / 5) * 19,
                                    cell->number, 3, *texture, cardIndex, cell->flags, card->blink);
                } else if (state & 4) {
                    bngDrawCardCell(frameLayer + 1, x + (i % 5) * 19, y + (i / 5) * 19,
                                    cell->number, 1, *texture, cardIndex, cell->flags, card->blink);
                } else if (state & 2) {
                    s16 number = cell->number;
                    if (number != called || visible) {
                        bngDrawCardCell(frameLayer + 1, x + (i % 5) * 19, y + (i / 5) * 19,
                                        number, 2, *texture, cardIndex, cell->flags, card->blink);
                    }
                } else {
                    bngDrawCardCell(frameLayer + 1, x + (i % 5) * 19, y + (i / 5) * 19,
                                    cell->number, 0, *texture, cardIndex, cell->flags, 0);
                }
            }
            /* Retail tests the advanced cell cursor, past the last drawn cell. */
            if (cell->number != called || visible || (cell->state & 4)) {
                s16 step = card->blinkStep;
                s16 blink = card->blink + step;
                s16 max = card->blinkMax;
                card->blink = blink;
                if (blink > max) {
                    card->blinkStep = -step;
                    card->blink = max;
                } else if (blink < card->blinkMin) {
                    card->blinkStep = -step;
                    card->blink = card->blinkMin;
                }
            }
        }
    } else {
        s32 angle = bngCardPool->angle;
        bngCardSpin_t *spin = bngCardSpin;
        bngCardCenter_t *center = centers;
        s32 reverse = angle < -0x500;
        for (cardIndex = 0; cardIndex != 4; cardIndex++, card++, pos++, style++, texture++, center++) {
            s32 x = pos->x;
            s32 y = pos->y;
            s32 centerX;
            s32 i;
            bngCell_t *cell = card->cells;

            bngDrawCardFrame(frameLayer, x, y, *style, cardIndex);
            centerX = center->x;
            for (i = 0; i < 25; i++, cell++, spin++) {
                if (i == 12) {
                    bngDrawCardCell(frameLayer + 1, x + 44, y + 58,
                                    cell->number, 0, *texture, cardIndex, cell->flags, 0);
                } else {
                    s32 radius = (s16)(spin->radius >> 16);
                    s32 dx = radius * rsin(angle - spin->angle);
                    s32 centerY = center->y;
                    s32 dy;
                    s16 number;
                    radius = (s16)(spin->radius >> 16);
                    dx = centerX + dx / 4096;
                    dy = radius * rcos(angle - spin->angle);
                    dy = centerY + dy / 4096;
                    if (!reverse)
                        spin->radius += spin->radiusSpeed;
                    else
                        spin->radius -= spin->radiusSpeed;
                    number = cell->number;
                    if (number != 0)
                        bngDrawCardCell(digitLayer, dx, dy, number, 0, *texture, cardIndex, cell->flags, 0);
                }
            }
        }
    }
}
#else
INCLUDE_ASM(bngDrawCards);
#endif

INCLUDE_DATA(bngRoundEndLayout);

INCLUDE_ASM(bngUpdateRoundEnd);

INCLUDE_DATA(bngLineTable);
INCLUDE_DATA(bngGroupSlots);
INCLUDE_DATA(D_08C4BAB8);
INCLUDE_DATA(bngReelOffsetTable);
INCLUDE_DATA(D_08C4BB08);
INCLUDE_DATA(bngRoundTable);

#ifdef NON_MATCHING
/* register allocation, branch layout and scheduling (728 words differ) */
void bngUpdateCall(void)
{
    bngCallWork_t *call = bngCallWork;

    switch (call->drawValue) {
    case 0: {
        s32 number = bngCallOrder[bngCallCount];
        s32 called;
        bngDeadNumbers_t *dead = bngDeadNumbers;
        s16 deadCount = dead->count;
        s16 deadIndex;
        bngCard_t *card;
        s32 remaining;
        s32 cardIndex;
        s32 bingo, reach, newReach, result;
        u32 boardMask;
        s16 shown;
        bngBoardEntry_t *entry;
        bngBallReel_t *reel;
        bngRollingBall_t *rolling;
        bngIdleReelBalls_t *ball, *prev, *next;
        s32 ballIndex, removedNumber;
        u16 count;
        u32 rate;
        bngCell_t *missing = NULL;

        call->number = (s16)number;
        ++bngCallCount;
        if (deadCount > 0) {
            deadIndex = 0;
            if (number == dead->numbers[0])
                goto notOwned;
            while (++deadIndex != deadCount) {
                if (number == dead->numbers[deadIndex])
                    goto notOwned;
            }
        }
        if (bngCallCount < 10) {
            call->owner = 200;
            card = bngCards;
            remaining = 4;
            called = (s16)number;
        } else {
notOwned:
            call->owner = 0;
            card = bngCards;
            remaining = 4;
            called = (s16)number;
        }

        do {
            bngCell_t *cell = card->cells;
            s32 n = 25;
            do {
                if (cell->number == called) {
                    cell->state |= 1;
                    break;
                }
                ++cell;
            } while (--n != 0);
            ++card;
        } while (--remaining != 0);

        card = bngCards;
        bingo = 0;
        newReach = 0;
        reach = 0;
        cardIndex = 0;
        do {
            u32 lines = card->lineMask;
            u32 *lineMask = &card->lineMask;
            u32 *reachMask = &card->reachMask;
            bngCell_t *cells = card->cells;
            s16 (*line)[5] = bngLineTable;
            s32 lineIndex = 0;

            card->reachMask = 0;
            do {
                if (!(lines & 1)) {
                    s16 *slot = *line;
                    s16 *indices = slot;
                    s16 marked = 0;
                    s16 missingNumber = -1;
                    s32 n = 5;
                    do {
                        bngCell_t *cell = &cells[*slot++];
                        if (cell->state & 1) {
                            marked++;
                        } else {
                            missingNumber = cell->number;
                            missing = cell;
                        }
                    } while (--n != 0);

                    switch (marked) {
                    case 5: {
                        bngCard_t *winner = &bngCards[cardIndex];
                        bngCell_t *winCells = winner->cells;
                        bngCalledBalls_t *calledBalls = bngCalledBalls;
                        s32 wins, value, diff, frames;
                        pkrCoinCounter_t *coin;

                        *lineMask |= 1U << lineIndex;
                        n = 5;
                        do {
                            winCells[*indices].state |= 4;
                            if (winCells[*indices].state & 8)
                                winCells[*indices].state = (u16)-9;
                            ++indices;
                        } while (--n != 0);
                        rate = calledBalls->rates[bngCallCount < 4 ? 0 : bngCallCount - 4];
                        if (calledBalls->callBuf == -2)
                            calledBalls->callBuf = rate != (u32)-1 ? rate : 100;
                        if (rate != (u32)-1) {
                            wins = rate * winner->bet;
                        } else {
                            coin = &casCoinWork->entries[3];
                            wins = coin->value / 100;
                            diff = 1000000 - coin->shown;
                            coin->value = 1000000;
                            if (diff > 0) {
                                coin->direction = 1;
                            } else {
                                diff = -diff;
                                coin->direction = -1;
                            }
                            frames = bngMin(diff * 4, 150);
                            coin->frames = frames;
                            coin->accum = 0;
                            coin->diff = diff;
                            coin->remain = frames;
                        }
                        if (sndCheckCasinoSe(0x530D) != 0) {
                            coin = &casCoinWork->entries[2];
                            value = wins + coin->value;
                            diff = value - coin->shown;
                            coin->value = value;
                        } else {
                            sndPlayCasinoSe(0x530D);
                            coin = &casCoinWork->entries[2];
                            value = wins + coin->value;
                            diff = value - coin->shown;
                            coin->value = value;
                        }
                        if (diff > 0) {
                            coin->direction = 1;
                        } else {
                            diff = -diff;
                            coin->direction = -1;
                        }
                        frames = bngMin(diff * 4, 150);
                        coin->frames = frames;
                        coin->accum = 0;
                        coin->diff = diff;
                        coin->remain = frames;
                        bingo = 1;
                        value = wins + winner->payout;
                        winner->step = value - winner->shown;
                        winner->timer = 300;
                        winner->acc = 0;
                        winner->payout = value;
                        bngBingoAnims[cardIndex].active = 1;
                        break;
                    }
                    case 4: {
                        u16 state = missing->state;
                        *reachMask |= 1U << missingNumber;
                        reach = 0x20000;
                        if (!(state & 2)) {
                            missing->state = state | 2;
                            newReach = 0x10000;
                        }
                        break;
                    }
                    }
                }
                ++lineIndex;
                lines >>= 1;
                ++line;
            } while (lineIndex != 12);
            ++cardIndex;
            ++card;
        } while (cardIndex != 4);

        result = newReach | reach | bingo;
        card = bngCards;
        entry = bngNumberBoard;
        boardMask = 0;
        remaining = 4;
        do {
            boardMask |= card->reachMask;
            ++card;
        } while (--remaining != 0);
        boardMask >>= 1;
        remaining = 30;
        do {
            entry->shown = boardMask & 1;
            boardMask >>= 1;
            ++entry;
        } while (--remaining != 0);

        entry = bngNumberBoard;
        shown = 0;
        remaining = 30;
        do {
            if (entry->shown == 1) {
                s16 column = shown % 4;
                s16 x = column * 19 + 15;
                if (entry->target.y == 280) {
                    entry->target.x = x;
                    entry->pos.x = x;
                } else {
                    entry->target.x = column * 19 + 15;
                }
                entry->moving = 1;
                entry->target.y = (shown / 4) * 20 + 160;
                shown++;
            } else {
                entry->target.y = 280;
            }
            ++entry;
        } while (--remaining != 0);

        reel = bngBallReel;
        rolling = bngRollingBall;
        ballIndex = ((reel->callFlags + 0x500000) % reel->callValue) >> 20;
        rolling->y = 124;
        rolling->number = called;
        rolling->x = 229;
        rolling->stepY = -2;
        rolling->speed = 332;
        rolling->accum = 0;
        rolling->callFlag = 1;
        rolling->ball = reel->idleReelBalls[ballIndex]->ballData;
        rolling->spinPhase = 0;
        sndPlayCasinoSe(result & 0x10000 ? 0x530A : 0x5308);

        reel = bngBallReel;
        ballIndex = ((reel->callFlags + 0x500000) % reel->callValue) >> 20;
        ball = reel->idleReelBalls[ballIndex];
        next = ball->next;
        prev = ball->balls;
        removedNumber = bngReelNumber(ball);
        prev->next = next;
        if (next != NULL)
            next->balls = prev;
        count = bngFillReel(reel, bngBallList->next);
        reel->ballCount = count;
        reel->callValue = count << 20;
        if (removedNumber >= (reel->callFlags >> 20)) {
            reel->callCount = 16;
            if (removedNumber < 11)
                bngGroups->count[0]--;
            else
                goto upperGroup;
        } else {
            reel->callFlags -= 0x100000;
            reel->callCount = 16;
            if (removedNumber < 11) {
                bngGroups->count[0]--;
            } else {
upperGroup:
                if (removedNumber < 21)
                    bngGroups->count[1]--;
                else
                    bngGroups->count[2]--;
            }
        }

        if (!(result & 0xFFFF)) {
            card = bngCards;
            remaining = 4;
            do {
                if (card->reachMask != 0) {
                    if (bngCallCount < 10) {
                        if (!btlStreamCheckActive(1)) {
                            sndPlayBgmDefault(0x134, 1);
                            call->drawValue = 1;
                            return;
                        }
                        goto nextCall;
                    }
                    break;
                }
                ++card;
            } while (--remaining != 0);
            sndStopStream(1);
nextCall:
            call->drawValue = 1;
            return;
        }

        sndStopStream(1);
        if (bngQuickMode == 1)
            sndStopCasinoSe(0x5314);
        rate = bngCalledBalls->rates[bngCallCount < 4 ? 0 : bngCallCount - 4];
        if (rate < 100) {
            if ((s32)rate < 40) {
                sndPlayBgmDefault(0x135, 1);
                call->drawValue = 2;
                call->timer = 0;
            } else {
                sndPlayBgmDefault(0x136, 1);
                call->drawValue = 2;
                call->timer = 0;
            }
        } else {
            sndPlayBgmDefault(0x137, 1);
            call->drawValue = 2;
            call->timer = 0;
        }
        return;
    }
    case 1:
        if (bngCallCount < 10) {
            bngBallReel_t *reel;
            bngReelStop_t *stop;
            s32 length, count, number, position;
            bngIdleReelBalls_t **ball;

            if (bngCallCount == 9 && bngCalledBalls->callBuf == -2)
                bngCalledBalls->callBuf = 10;
            reel = bngBallReel;
            stop = bngReelStop;
            length = reel->callValue;
            count = length >> 20;
            number = bngCallOrder[bngCallCount];
            ball = reel->idleReelBalls;
            position = 0;
            if (count > 0) {
                while (bngReelNumber(*ball) != number) {
                    ++ball;
                    if (++position == count)
                        break;
                }
            }
            stop->state = 0;
            stop->pos = 0xC00;
            stop->mask = (2 * length + (position << 20) - 0x1B00000) % length;
            if (bngQuickMode == 0) {
                sndPlayCasinoSe(0x5305);
                bngState = 4;
            } else if (!sndCheckCasinoSe(0x5314)) {
                sndPlayCasinoSe(0x5314);
                bngState = 4;
            } else {
                bngState = 4;
            }
            call->drawValue = 0;
        } else {
            if (bngQuickMode != 0) {
                sndStopCasinoSe(0x5314);
                bngState = 6;
            } else {
                bngState = 6;
            }
            call->drawValue = 0;
        }
        return;
    case 2: {
        s32 quick = bngQuickMode;
        u16 timer = ++call->timer;
        bngCard_t *card;
        s32 i;
        if (!quick) {
            if (timer < 106)
                return;
            card = bngCards;
            for (i = quick; i != 4; ++i, ++card) {
                if (card->reachMask != 0) {
                    if (bngCallCount < 10) {
                        if (!btlStreamCheckActive(1)) {
                            sndPlayBgmDefault(0x134, 1);
                            call->drawValue = 1;
                            call->timer = 0;
                            return;
                        }
                        goto endNormal;
                    }
                    break;
                }
            }
            sndStopStream(1);
endNormal:
            call->drawValue = 1;
            call->timer = 0;
        } else {
            if (timer < 121)
                return;
            card = bngCards;
            for (i = 0; i != 4; ++i, ++card) {
                if (card->reachMask != 0) {
                    if (bngCallCount < 10) {
                        if (!btlStreamCheckActive(1)) {
                            sndPlayBgmDefault(0x134, 1);
                            call->drawValue = 1;
                            call->timer = 0;
                            return;
                        }
                        goto endQuick;
                    }
                    break;
                }
            }
            sndStopStream(1);
endQuick:
            call->drawValue = 1;
            call->timer = 0;
        }
        return;
    }
    }
}
#else
INCLUDE_ASM(bngUpdateCall);
#endif

INCLUDE_ASM(bngStartRound);

INCLUDE_DATA(lit_InitDrawWindows_08bfd188);
INCLUDE_DATA(lit_InitDrawWindows_08bfd1a8);
INCLUDE_DATA(lit_InitDrawWindows_08bfd1ac);
INCLUDE_DATA(lit_JtblDrawWindows_08bfd1c4);
INCLUDE_DATA(lit_F8_08c122b8);
INCLUDE_DATA(lit_F48_08c122bc);
INCLUDE_DATA(lit_F24_08c122c0);
INCLUDE_DATA(lit_F72_08c122c4);
INCLUDE_DATA(lit_F16_08c122c8);
INCLUDE_DATA(lit_F128_08c122cc);
INCLUDE_DATA(lit_F80_08c122d0);
INCLUDE_DATA(lit_F32_08c122d4);
INCLUDE_DATA(lit_F120_08c122d8);
INCLUDE_DATA(lit_F136_08c122dc);
INCLUDE_DATA(lit_F170_08c122e0);
INCLUDE_DATA(lit_F250_08c122e4);
INCLUDE_DATA(lit_F177_08c122e8);
INCLUDE_DATA(lit_F198_08c122ec);
INCLUDE_DATA(lit_F219_08c122f0);
INCLUDE_DATA(lit_F152_08c122f4);
INCLUDE_DATA(lit_F181_08c122f8);
INCLUDE_DATA(lit_F56_08c122fc);
INCLUDE_DATA(lit_F112_08c12300);
INCLUDE_DATA(lit_F40_08c12304);
INCLUDE_DATA(lit_F202_08c12308);
INCLUDE_DATA(lit_F88_08c1230c);
INCLUDE_DATA(lit_F146_08c12310);
INCLUDE_DATA(lit_F168_08c12314);
INCLUDE_DATA(lit_F55_08c12318);
INCLUDE_DATA(lit_F223_08c1231c);
INCLUDE_DATA(lit_F96_08c12320);
INCLUDE_DATA(lit_F200_08c12324);
INCLUDE_DATA(lit_F144_08c12328);
INCLUDE_DATA(lit_F64_08c1232c);
INCLUDE_DATA(lit_F207_08c12330);
INCLUDE_DATA(lit_F142_08c12334);
INCLUDE_DATA(lit_F224_08c12338);

#ifdef NON_MATCHING
/* same-unit texture call CSE, scheduling and literal tables (1308 words differ; 1275/1332 words) */
void bngDrawWindows(void)
{
    bngMenuWindow_t *menu = bngMenuWindow;
    bngInfoWindow_t *info = bngInfoWindow;
    bngBetWindow_t *bet;
    bngCursorBlink_t *blink;
    s16 alpha, step, maxAlpha;
    s32 detail0, detail1, label;
    u32 color;

    if (bngState != 0) {
        if (bngState != 1) {
            if (menu->y == 280)
                goto updateInfo;
            menu->targetY = 280;
        }
    } else {
        if (info->state < 2 && bngMaxBetRequest == 0)
            menu->targetY = 175;
        else
            menu->targetY = 280;
    }
    if (menu->x != menu->targetX || menu->y != menu->targetY || menu->alpha != menu->targetAlpha) {
        if (menu->x > menu->targetX) {
            menu->x -= menu->speed;
            if (menu->x < menu->targetX)
                menu->x = menu->targetX;
        } else if (menu->x < menu->targetX) {
            menu->x += menu->speed;
            if (menu->x > menu->targetX)
                menu->x = menu->targetX;
        }
        if (menu->y > menu->targetY) {
            menu->y -= menu->speed;
            if (menu->y < menu->targetY)
                menu->y = menu->targetY;
        } else if (menu->y < menu->targetY) {
            menu->y += menu->speed;
            if (menu->y > menu->targetY)
                menu->y = menu->targetY;
        }
        if (menu->valueD > menu->valueF) {
            menu->valueD -= menu->speed;
            if (menu->valueD < menu->valueF)
                menu->valueD = menu->valueF;
        } else if (menu->valueD < menu->valueF) {
            menu->valueD += menu->speed;
            if (menu->valueD > menu->valueF)
                menu->valueD = menu->valueF;
        }
        if (menu->valueE > menu->valueG) {
            menu->valueE -= menu->speed;
            if (menu->valueE < menu->valueG)
                menu->valueE = menu->valueG;
        } else if (menu->valueE < menu->valueG) {
            menu->valueE += menu->speed;
            if (menu->valueE > menu->valueG)
                menu->valueE = menu->valueG;
        }
        if (menu->alpha > menu->targetAlpha) {
            menu->alpha -= menu->speed;
            if (menu->alpha < menu->targetAlpha)
                menu->alpha = menu->targetAlpha;
        } else if (menu->alpha < menu->targetAlpha) {
            menu->alpha += menu->speed;
            if (menu->alpha > menu->targetAlpha)
                menu->alpha = menu->targetAlpha;
        }
    }
    {
        s32 x = menu->x;
        s32 y = menu->y;
        s32 frame = casGetTexture(11);
        s32 icon0 = casGetTexture(6);
        s32 icon1 = casGetTexture(6);
        s32 icon2 = casGetTexture(6);
        s32 label0 = casGetTexture(1);
        s32 label1 = casGetTexture(1);
        s32 label2 = casGetTexture(1);
        s32 label3 = casGetTexture(1);
        s32 label4 = casGetTexture(1);
        s32 colors[] = { 0x66C56C07, 0x66DDC207, 0xFFFFFFFF,
                         0xFF30DE02, 0xFFD0FD00, 0xFF33DF02, 0xFFCDFC00 };
        s32 border = 3;
        u16 left = x;
        u16 right = x + 4;
        f32 frameX = x;
        f32 iconX, labelX, endX, textY;
        s16 top, bottom;
        menuDrawRect(16, x + 6, y + 6, 261, 74, colors[0], colors[0], colors[1], colors[1]);
        drawCmdCreateSprite(frame, 16, colors[2], 0.0f, 0.0f, 280.0f, 8.0f, frameX, y);
        drawFreeAllPicturesProcB(frame, 16, colors[2], 1, frameX, y + 78, 280.0f, 8.0f, 0.0f, 0.0f);
        top = y + 8;
        bottom = y + 78;
        do {
            s32 color = colors[border];
            menuDrawLine(16, left, top, left, bottom, color, color);
            menuDrawLine(16, left + 1, top, left + 1, bottom, color, color);
            color = colors[border + 2];
            menuDrawLine(16, right, top, right, bottom, color, color);
            menuDrawLine(16, right + 1, top, right + 1, bottom, color, color);
            right += 263;
            border++;
            left += 271;
        } while (border != 5);
        iconX = x + 25;
        drawCmdCreateSprite(icon0, 16, colors[2], 48.0f, 0.0f, 24.0f, 24.0f, iconX, y + 7);
        drawCmdCreateSprite(icon1, 16, colors[2], 0.0f, 0.0f, 24.0f, 24.0f, iconX, y + 30);
        drawCmdCreateSprite(icon2, 16, colors[2], 72.0f, 0.0f, 24.0f, 24.0f, iconX, y + 53);
        textY = y + 10;
        labelX = x + 54;
        drawCmdCreateSprite(label0, 16, colors[2], 0.0f, 0.0f, 48.0f, 16.0f, labelX, textY);
        drawCmdCreateSprite(label3, 16, colors[2], 128.0f, 0.0f, 48.0f, 16.0f, x + 110, textY);
        endX = x + 164;
        drawCmdCreateSprite(label1, 16, colors[2], 48.0f, 0.0f, 80.0f, 16.0f, endX, textY);
        textY = y + 34;
        drawCmdCreateSprite(label0, 16, colors[2], 0.0f, 0.0f, 48.0f, 16.0f, labelX, textY);
        drawCmdCreateSprite(label4, 16, colors[2], 128.0f, 0.0f, 32.0f, 16.0f, x + 126, textY);
        drawCmdCreateSprite(label1, 16, colors[2], 48.0f, 0.0f, 80.0f, 16.0f, endX, textY);
        drawCmdCreateSprite(label2, 16, colors[2], 0.0f, 16.0f, 120.0f, 16.0f, labelX, y + 58);
    }

updateInfo:
    info = bngInfoWindow;
    switch (info->state) {
    case 0:
        if (bngState == 0)
            info->state = 1;
        break;
    case 1:
        if (bngState == 2)
            info->state = bngState;
        break;
    case 2:
        if (info->x > 336) {
            info->x -= 8;
            if (info->x < 336)
                info->x = 336;
        }
        if (info->count > 386)
            info->count -= 8;
        if (info->y > 237)
            info->y -= 2;
        info->alternateAlpha -= 50;
        info->alpha += 50;
        if (info->alpha > 255) {
            info->alpha = 255;
            info->alternateAlpha = 0;
        }
        goto finishInfoTransition;
    case 3:
        if (info->x < 480) {
            info->x += 8;
            if (info->x > 480)
                info->x = 480;
        }
        if (info->y < 249)
            info->y += 2;
        info->alpha -= 50;
        info->alternateAlpha += 50;
        if (info->alternateAlpha > 255) {
            info->alternateAlpha = 255;
            info->alpha = 0;
        }
finishInfoTransition:
        if (bngState == 3)
            info->state = 4;
        break;
    case 4:
        info->x += 8;
        if (info->y < 238)
            info->count += 8;
        else
            info->y += 4;
        if (info->x > 480)
            info->state = 5;
        break;
    }
    if (bngState == 11) {
        info = bngInfoWindow;
        info->x = 484;
        info->count = 534;
        info->y = 239;
        info->alpha = 255;
        info->alternateAlpha = 0;
        info->state = 0;
    }
    if (info->state >= 2 && info->state != 5) {
        s32 x = info->x;
        s32 count = info->count;
        s32 fade = info->alpha;
        s32 y = info->y;
        s32 frame = casGetTexture(11);
        s32 icon0 = casGetTexture(6);
        s32 icon1 = casGetTexture(6);
        s32 icon2 = casGetTexture(6);
        s32 label0 = casGetTexture(1);
        s32 label1 = casGetTexture(1);
        s32 label2 = casGetTexture(1);
        s32 label3 = casGetTexture(1);
        s32 label4 = casGetTexture(1);
        s32 countIcon = casGetTexture(6);
        s32 countLabel = casGetTexture(1);
        s32 alternateLabel = casGetTexture(1);
        s32 colors[] = { 0x7F404040, 0x66C56C07, 0x66DDC207, 0xFFFFFFFF,
                         0xFF30DE02, 0xFFD0FD00, 0xFF33DF02, 0xFFCDFC00 };
        s32 border = 4;
        u16 left = x;
        u16 right = x + 4;
        s16 rectX = x + 6;
        f32 frameX = x;
        f32 iconX, labelX, endX, countX, countY;
        menuDrawRect(12, rectX, 176, 124, 78, colors[0], colors[0], colors[0], colors[0]);
        menuDrawRect(12, rectX, 176, 124, 78, colors[1], colors[1], colors[2], colors[2]);
        drawCmdCreateSprite(frame, 12, colors[3], 128.0f, 8.0f, 136.0f, 8.0f, frameX, 170.0f);
        drawFreeAllPicturesProcB(frame, 12, colors[3], 1, frameX, 250.0f, 136.0f, 8.0f, 128.0f, 8.0f);
        do {
            s32 color = colors[border];
            menuDrawLine(12, left, 178, left, 252, color, color);
            menuDrawLine(12, left + 1, 178, left + 1, 252, color, color);
            color = colors[border + 2];
            menuDrawLine(12, right, 178, right, 252, color, color);
            menuDrawLine(12, right + 1, 178, right + 1, 252, color, color);
            left += 134;
            border++;
            right += 126;
        } while (border != 6);
        iconX = x + 6;
        drawCmdCreateSprite(icon0, 12, colors[3], 48.0f, 0.0f, 24.0f, 24.0f, iconX, 177.0f);
        drawCmdCreateSprite(icon1, 12, colors[3], 0.0f, 0.0f, 24.0f, 24.0f, iconX, 198.0f);
        drawCmdCreateSprite(icon2, 12, colors[3], 72.0f, 0.0f, 24.0f, 24.0f, iconX, 219.0f);
        labelX = x + 30;
        drawCmdCreateSprite(label0, 12, colors[3], 32.0f, 152.0f, 24.0f, 16.0f, labelX, 181.0f);
        drawCmdCreateSprite(label3, 12, colors[3], 56.0f, 152.0f, 32.0f, 16.0f, x + 56, 181.0f);
        endX = x + 86;
        drawCmdCreateSprite(label1, 12, colors[3], 112.0f, 152.0f, 40.0f, 16.0f, endX, 181.0f);
        drawCmdCreateSprite(label0, 12, colors[3], 32.0f, 152.0f, 24.0f, 16.0f, labelX, 202.0f);
        drawCmdCreateSprite(label4, 12, colors[3], 88.0f, 152.0f, 24.0f, 16.0f, x + 63, 202.0f);
        drawCmdCreateSprite(label1, 12, colors[3], 112.0f, 152.0f, 40.0f, 16.0f, endX, 202.0f);
        countY = y;
        drawCmdCreateSprite(label2, 12, colors[3], 146.0f, 168.0f, 55.0f, 16.0f, labelX, 223.0f);
        drawCmdCreateSprite(countIcon, 12, colors[3], 96.0f, 0.0f, 40.0f, 16.0f, count, countY);
        countX = count + 41;
        drawCmdCreateSprite(countLabel, 12, ((u32)fade << 24) | 0xFFFFFF, 200.0f, 112.0f, 40.0f, 16.0f, countX, countY);
        drawCmdCreateSprite(alternateLabel, 12, ((u32)~fade << 24) | 0xFFFFFF, 168.0f, 112.0f, 32.0f, 16.0f, countX, countY);
    }

    blink = bngCursorBlink;
    bet = bngBetWindow;
    if ((u32)bngState >= 3) {
        bet->targetAlpha = 0;
    } else if (bngState != 1 && bngQuitRequest[0] == 0 && bngMaxBetRequest == 0) {
        s32 y = 128;
        if (casCoinWork->entries[1].value != 0)
            y = 114;
        bet->targetX = 168;
        bet->targetY = y;
        bet->valueG = 0;
        bet->valueH = 0;
        bet->targetAlpha = 0;
    }
    if (bet->x != bet->targetX || bet->y != bet->targetY || bet->alpha != bet->targetAlpha) {
        if (bet->x > bet->targetX) {
            bet->x -= bet->speed;
            if (bet->x < bet->targetX)
                bet->x = bet->targetX;
        } else if (bet->x < bet->targetX) {
            bet->x += bet->speed;
            if (bet->x > bet->targetX)
                bet->x = bet->targetX;
        }
        if (bet->y > bet->targetY) {
            bet->y -= bet->speed;
            if (bet->y < bet->targetY)
                bet->y = bet->targetY;
        } else if (bet->y < bet->targetY) {
            bet->y += bet->speed;
            if (bet->y > bet->targetY)
                bet->y = bet->targetY;
        }
        if (bet->valueE > bet->valueG) {
            bet->valueE -= bet->speed;
            if (bet->valueE < bet->valueG)
                bet->valueE = bet->valueG;
        } else if (bet->valueE < bet->valueG) {
            bet->valueE += bet->speed;
            if (bet->valueE > bet->valueG)
                bet->valueE = bet->valueG;
        }
        if (bet->valueF > bet->valueH) {
            bet->valueF -= bet->speed;
            if (bet->valueF < bet->valueH)
                bet->valueF = bet->valueH;
        } else if (bet->valueF < bet->valueH) {
            bet->valueF += bet->speed;
            if (bet->valueF > bet->valueH)
                bet->valueF = bet->valueH;
        }
        if (bet->alpha > bet->targetAlpha) {
            bet->alpha -= bet->speed;
            if (bet->alpha < bet->targetAlpha)
                bet->alpha = bet->targetAlpha;
        } else if (bet->alpha < bet->targetAlpha) {
            bet->alpha += bet->speed;
            if (bet->alpha > bet->targetAlpha)
                bet->alpha = bet->targetAlpha;
        }
    }

    step = blink->step;
    maxAlpha = blink->maxAlpha;
    alpha = blink->alpha + step;
    blink->alpha = alpha;
    if (alpha > maxAlpha) {
        blink->alpha = maxAlpha;
        blink->step = -step;
    } else if (alpha < blink->minAlpha) {
        blink->alpha = blink->minAlpha;
        blink->step = -step;
    }
    if (bngQuickMode != 0) {
        step = blink->step;
        alpha = blink->alpha + step;
        blink->alpha = alpha;
        if (alpha > maxAlpha) {
            blink->alpha = maxAlpha;
            blink->step = -step;
        } else if (alpha < blink->minAlpha) {
            blink->alpha = blink->minAlpha;
            blink->step = -step;
            info = bngInfoWindow;
            detail0 = casGetTexture(7);
            detail1 = casGetTexture(7);
            label = casGetTexture(7);
            color = ((u32)(u8)blink->alpha << 24) | 0xFFFFFF;
            if ((u32)bngState < 2)
                goto drawBetPrompt;
            goto updateBanner;
        }
    }
    info = bngInfoWindow;
    detail0 = casGetTexture(7);
    detail1 = casGetTexture(7);
    label = casGetTexture(7);
    color = ((u32)(u8)blink->alpha << 24) | 0xFFFFFF;
    if ((u32)bngState < 2) {
    drawBetPrompt:
        if (info->state < 2 && bngMaxBetRequest == 0) {
            drawCmdCreateSprite(label, 12, color, 0.0f, 0.0f, 144.0f, 24.0f, bet->x, bet->y);
            if (bet->targetY != 128) {
                drawCmdCreateSprite(detail0, 12, color, 32.0f, 24.0f, 64.0f, 24.0f, 207.0f, 142.0f);
                drawCmdCreateSprite(detail1, 12, color, 0.0f, 24.0f, 32.0f, 24.0f, 224.0f, 128.0f);
            }
        }
    }

updateBanner:

    if (bngState == 2) {
        if ((bngBannerMove.y >> 16) < -79)
            return;
        menuMoveUpdate(5, &bngBannerMove);
    } else if ((u32)bngState >= 2) {
        if (bngState == 11)
            menuMoveStart(&bngBannerMove, 240, -80, 240, 70, 1, 0, 32);
        else
            menuMoveUpdate(5, &bngBannerMove);
    }
    if ((bngBannerMove.y >> 16) >= -79)
        casDrawBanner(1, bngBannerMove.x >> 16, bngBannerMove.y >> 16);
}
#else
INCLUDE_ASM(bngDrawWindows);
#endif

INCLUDE_DATA(bngDrawColors);
INCLUDE_DATA(bngDrawIndexTable);
INCLUDE_DATA(bngDrawInitB);
INCLUDE_DATA(lit_InitDraw_08bfd2e8);
INCLUDE_DATA(lit_InitDraw_08bfd2f8);
INCLUDE_DATA(lit_F480_08c1233c);
INCLUDE_DATA(lit_F272_08c12340);
INCLUDE_DATA(lit_F360_08c12344);
INCLUDE_DATA(lit_F0p017444445_08c12348);
INCLUDE_DATA(lit_F82_08c1234c);
INCLUDE_DATA(lit_F209_08c12350);
INCLUDE_DATA(lit_F385_08c12354);
INCLUDE_DATA(lit_F36_08c12358);
INCLUDE_DATA(lit_F21_08c1235c);
INCLUDE_DATA(lit_F264_08c12360);
INCLUDE_DATA(lit_F96_08c12364);
INCLUDE_DATA(lit_F88_08c12368);
INCLUDE_DATA(lit_F380_08c1236c);
INCLUDE_DATA(lit_F32_08c12370);
INCLUDE_DATA(lit_F24_08c12374);
INCLUDE_DATA(lit_F112_08c12378);
INCLUDE_DATA(lit_F225_08c1237c);
INCLUDE_DATA(lit_F56_08c12380);
INCLUDE_DATA(lit_F407_08c12384);
INCLUDE_DATA(lit_F64_08c12388);
INCLUDE_DATA(lit_F160_08c1238c);
INCLUDE_DATA(lit_F8_08c12390);
INCLUDE_DATA(lit_F16_08c12394);
INCLUDE_DATA(lit_F435_08c12398);
INCLUDE_DATA(lit_F144_08c1239c);
INCLUDE_DATA(lit_F445_08c123a0);
INCLUDE_DATA(lit_F453_08c123a4);
INCLUDE_DATA(lit_F441_08c123a8);
INCLUDE_DATA(lit_F449_08c123ac);
INCLUDE_DATA(lit_F457_08c123b0);
INCLUDE_DATA(lit_F120_08c123b4);
INCLUDE_DATA(lit_F378_08c123b8);
INCLUDE_DATA(lit_F30_08c123bc);
INCLUDE_DATA(lit_F130_08c123c0);
INCLUDE_DATA(lit_F12_08c123c4);
INCLUDE_DATA(lit_F46_08c123c8);
INCLUDE_DATA(lit_F63_08c123cc);
INCLUDE_DATA(lit_F136_08c123d0);
INCLUDE_DATA(lit_F109_08c123d4);
INCLUDE_DATA(lit_F83_08c123d8);
INCLUDE_DATA(lit_F103_08c123dc);
INCLUDE_DATA(lit_F13_08c123e0);
INCLUDE_DATA(lit_F142_08c123e4);
INCLUDE_DATA(lit_F91_08c123e8);
INCLUDE_DATA(lit_F111_08c123ec);
INCLUDE_DATA(lit_F9_08c123f0);
INCLUDE_DATA(lit_F138_08c123f4);
INCLUDE_DATA(lit_F80_08c123f8);
INCLUDE_DATA(lit_F15_08c123fc);
INCLUDE_DATA(lit_F14_08c12400);
INCLUDE_DATA(lit_F23_08c12404);
INCLUDE_DATA(lit_F224_08c12408);
INCLUDE_DATA(lit_F229_08c1240c);
INCLUDE_DATA(lit_F34_08c12410);
INCLUDE_DATA(lit_F256_08c12414);
INCLUDE_DATA(lit_F233_08c12418);
INCLUDE_DATA(lit_F7_08c1241c);
INCLUDE_DATA(lit_F237_08c12420);
INCLUDE_DATA(lit_F235_08c12424);
INCLUDE_DATA(lit_F240_08c12428);

#ifdef NON_MATCHING
/* Repeated casGetTexture calls merge with its C body visible; register allocation and render scheduling differ (1847 words differ; 1729/1852 words; 1807 with opaque getter) */
drawCmd_t *bngDraw(void)
{
    s32 canBet = 0;
    s32 bet = 0;
    s32 i;
    s16 alpha;
    bngRollingBall_t *rolling;
    bngCalledBalls_t *called;
    bngGroupPanel_t *group;
    bngCallWork_t *call;
    s32 calledCount;
    s32 firstHighlight, rowHighlight;
    s32 listTop, listMiddle, listBottom, noRate, rateDigits;
    s32 callTop, callArrow, callFooter, callSingle;
    s32 calledFrame, calledFill, calledLabel;
    u32 reelLayer, reelBackLayer;
    bngReelStop_t *stop;
    bngBallReel_t *reel;
    bngEndWork_t *end;
    s32 callNumber;
    s8 reelRows[12][16] __attribute__((aligned(4)));
    s8 reelGaps[12] __attribute__((aligned(4)));
    s32 reelColors[12];

    if (bngState == 0) {
        if (!*bngQuitRequest) {
            canBet = 1;
            bet = casCoinWork->entries[1].value;
        }
        if (bngMaxBetRequest) {
            canBet = 0;
            bet = 0;
        }
    }
    drawCmdCreateSprite(bngTextures[20], 54, -1, 0, 0, 480.0f, 272.0f, 0, 0);

    if (bngEndWork->drawFlag) {
        if (bngEndWork->value) {
            pkrCardSprite_t tiles[8] = {
                {casGetTexture(8), 120, 0, 40, 32},
                {casGetTexture(8), 120, 32, 40, 32},
                {casGetTexture(8), 160, 0, 40, 32},
                {casGetTexture(8), 160, 32, 40, 32},
                {casGetTexture(8), 200, 0, 40, 32},
                {casGetTexture(8), 200, 32, 40, 32},
                {casGetTexture(8), 240, 0, 40, 32},
                {casGetTexture(8), 240, 32, 40, 32},
            };
            const bngEndTile_t *pos = bngEndTiles->entries;
            const pkrCardSprite_t *tile = tiles;
            for (i = 0; i < 8; i++, pos++, tile++) {
                drawCmdCreateSprite(tile->texture, 12, -1, tile->u, tile->v, tile->width, tile->height,
                                    pos->x, pos->y + (i % 2) * 32);
            }
        } else {
            pkrCardSprite_t tiles[12] = {
                {casGetTexture(13), 400, 64, 40, 32},
                {casGetTexture(13), 400, 96, 40, 32},
                {casGetTexture(13), 320, 0, 40, 32},
                {casGetTexture(13), 320, 32, 40, 32},
                {casGetTexture(13), 40, 64, 40, 32},
                {casGetTexture(13), 40, 96, 40, 32},
                {casGetTexture(13), 360, 128, 40, 32},
                {casGetTexture(13), 360, 160, 40, 32},
                {casGetTexture(13), 400, 64, 40, 64},
                {casGetTexture(13), 320, 0, 40, 64},
                {casGetTexture(13), 40, 64, 40, 64},
                {casGetTexture(13), 360, 128, 40, 64},
            };
            const s32 quadX[4] = {187, 214, 239, 264};
            const s32 pivotX[4] = {55, 28, 3, -22};
            const bngEndTiles_t *banner = bngEndTiles;
            const bngEndTile_t *pos = banner->entries;
            f32 scale = ((s16)banner->scrollX + 720) / 360.0f;
            if (bngEndWork->state != 1) {
                const pkrCardSprite_t *tile = tiles;
                for (i = 0; i < 8; i++, pos++, tile++) {
                    drawCmdCreateSprite(tile->texture, 12, -1, tile->u, tile->v, tile->width, tile->height,
                                        pos->x, pos->y + (i % 2) * 32);
                }
            } else {
                const pkrCardSprite_t *tile = tiles + 8;
                for (i = 0; i < 4; i++, pos += 2, tile++) {
                    s32 y = pos->y;
                    j_drawCmdCreateQuad(tile->texture, 12, -1, quadX[i], y, tile->width, tile->height,
                                        tile->u, tile->v, pivotX[i], y / 2, scale, scale,
                                        (s16)banner->scrollX * 0.017444445f);
                }
            }
        }
    }

    if (bngDropBall->flag) {
        bngDropBall_t *drop = bngDropBall;
        s32 y;
        drop->speedY += 0x10000;
        drop->y += drop->speedY;
        y = drop->y >> 16;
        if (y >= 272) {
            drop->flag = 0;
        } else {
            bngDrawReelBall(12, drop->x >> 16, y, drop->valueG + (drop->ball >> 4), 2, -1, 0);
        }
    }
    rolling = bngRollingBall;
    if (rolling->callFlag) {
        s16 y = rolling->y;
        if (y < -20) {
            bngCalledBalls_t *work;
            bngUpdateRoundEndWork_t *ball;
            s32 index, next;
            rolling->callFlag = 0;
            work = bngCalledBalls;
            index = work->index;
            if (index >= 10) {
                index = 9;
                next = 10;
            } else {
                next = index + 1;
            }
            ball = &work->roundBuf[index];
            j_memcpy(&ball->number, rolling, 8);
            ball->state = 1;
            ball->count = 0x17F0000;
            work->index = next;
            ball->y = -21;
            ball->speedY = 0x80000;
        } else {
            s16 accum = (s16)rolling->accum + rolling->speed;
            s32 spin;
            s16 x;
            s16 bounce;
            if (accum >= 94) {
                s16 steps = accum / 94;
                if (!steps)
                    steps = 1;
                y += steps * rolling->stepY;
                accum -= steps * 94;
            }
            spin = (u32)rolling->spinPhase + 0x2B9310;
            rolling->accum = accum;
            rolling->y = y;
            rolling->spinPhase = spin;
            x = rolling->x;
            bounce = rsin(spin >> 16) >> 5;
            bngDrawBall(12, x, y - bounce, (s16)rolling->number, 1);
        }
    }
    bngDrawBingoText();

    called = bngCalledBalls;
    group = bngGroupPanel;
    call = bngCallWork;
    calledCount = called->index;
    firstHighlight = bngTextures[13];
    rowHighlight = bngTextures[14];
    listTop = casGetTexture(12);
    listMiddle = casGetTexture(12);
    listBottom = casGetTexture(12);
    noRate = casGetTexture(3);
    rateDigits = casGetTexture(3);
    callTop = casGetTexture(5);
    callArrow = casGetTexture(5);
    callFooter = casGetTexture(5);
    callSingle = casGetTexture(5);
    drawCmdCreateSprite(bngTextures[15], 16, -1, 0, 0, 82.0f, 209.0f, 385.0f, 36.0f);
    for (i = 0; i < 10; i++) {
        if ((u32)bngState < 7 && called->highlighted[i] == 1) {
            if (i == bngCallCount - 1 && call->drawValue == 2)
                continue;
            if (i >= 4) {
                drawCmdCreateSpriteDstAlpha(rowHighlight, 16, 0x8CFFFFFF, 0, 0, 82.0f, 21.0f,
                                            385.0f, 36 + i * 21);
            } else {
                s32 y;
                for (y = 36; y != 120; y += 21) {
                    drawCmdCreateSpriteDstAlpha(firstHighlight, 16, 0x8CFFFFFF, 0, 0, 82.0f, 21.0f,
                                                385.0f, y);
                }
            }
        }
    }
    if (call->drawValue == 2) {
        called->highlighted[bngCallCount - 1] = 1;
        if (bngCallCount >= 5) {
            menuDrawRect(16, 385, bngCallCount * 21 + 15, 82, 21, 0xFF2018E0, 0xFF2018E0, 0x002018E0, 0x002018E0);
        } else {
            menuDrawRect(16, 385, 36, 82, 84, 0xFF2018E0, 0xFF2018E0, 0x002018E0, 0x002018E0);
        }
    }
    drawCmdCreateSprite(listTop, 16, -1, 264.0f, 0, 96.0f, 88.0f, 380.0f, 32.0f);
    for (i = 120; i != 225; i += 21)
        drawCmdCreateSprite(listMiddle, 16, -1, 264.0f, 88.0f, 96.0f, 24.0f, 380.0f, i);
    drawCmdCreateSprite(listBottom, 16, -1, 264.0f, 112.0f, 96.0f, 24.0f, 380.0f, 225.0f);

    if (!group->state) {
        const s32 *rate = called->rates;
        s32 y = 101;
        for (i = 0; i < 7; i++, rate++, y += 21) {
            switch (*rate) {
            case 0:
                break;
            case -1:
                drawCmdCreateSprite(noRate, 16, -1, 0, 32.0f, 56.0f, 24.0f, 407.0f, 64.0f);
                break;
            case -2:
                drawCmdCreateSprite(rateDigits, 16, -1, 160.0f, 32.0f, 8.0f, 16.0f, 435.0f, y);
                drawCmdCreateSprite(rateDigits, 16, -1, 144.0f, 32.0f, 8.0f, 16.0f, 445.0f, y);
                break;
            default:
                if (i > 0) {
                    f32 lastX;
                    if (*rate < 100) {
                        drawCmdCreateSprite(rateDigits, 16, -1, 160.0f, 32.0f, 8.0f, 16.0f, 435.0f, y);
                        drawCmdCreateSprite(rateDigits, 16, -1, 64 + *rate / 10 * 8, 32.0f, 8.0f, 16.0f, 445.0f, y);
                        lastX = 453.0f;
                    } else {
                        drawCmdCreateSprite(rateDigits, 16, -1, 160.0f, 32.0f, 8.0f, 16.0f, 435.0f, y);
                        drawCmdCreateSprite(rateDigits, 16, -1, 64 + *rate / 100 * 8, 32.0f, 8.0f, 16.0f, 441.0f, y);
                        drawCmdCreateSprite(rateDigits, 16, -1, 64 + (*rate / 10 % 10) * 8, 32.0f, 8.0f, 16.0f, 449.0f, y);
                        lastX = 457.0f;
                    }
                    drawCmdCreateSprite(rateDigits, 16, -1, 64 + *rate % 10 * 8, 32.0f, 8.0f, 16.0f, lastX, y);
                }
                break;
            }
        }
    }
    if (call->drawValue == 2) {
        if (bngCallCount < 5) {
            drawCmdCreateSprite(callTop, 16, -1, 112.0f, 120.0f, 96.0f, 16.0f, 378.0f, 30.0f);
            drawCmdCreateSpriteRotAt(callArrow, 16, -1, 112.0f, 130.0f, 96.0f, 12.0f, 378.0f, 46.0f, 96.0f, 63.0f);
            drawCmdCreateSprite(callFooter, 16, -1, 112.0f, 136.0f, 96.0f, 16.0f, 378.0f, 109.0f);
        } else {
            drawCmdCreateSprite(callSingle, 16, -1, 112.0f, 120.0f, 96.0f, 32.0f, 378.0f, bngCallCount * 21 + 9);
        }
    }

    {
        bngCalledBalls_t *work = bngCalledBalls;
        bngUpdateRoundEndWork_t *ball = work->roundBuf;
        s32 count = work->index;
        s32 stopped = 0;
        s32 targetY = 35;
        for (i = 0; i < count; i++, ball++, targetY += 21) {
            s32 speed, y;
            switch (ball->state) {
            case 1:
                speed = ball->speedY;
                y = ball->y + speed;
                if (y >= targetY * 65536) {
                    if (speed >= 0x80000)
                        sndPlayCasinoSe(0x5309);
                    speed = -speed;
                    if (speed < -0x30000) {
                        speed = -0x28000;
                    } else {
                        if (speed == 0)
                            ball->state = 0;
                        speed += 0x8000;
                    }
                    ball->y = targetY * 65536;
                    ball->speedY = speed;
                } else {
                    ball->y = y;
                    ball->speedY = speed + 0x8000;
                }
                break;
            case 2:
                speed = ball->speedY + ball->accelY;
                y = ball->y + speed;
                ball->count += ball->speed;
                if (y > 0x1100000)
                    ball->state = 3;
                ball->y = y;
                ball->speedY = speed;
                break;
            case 3:
                if (++stopped >= count)
                    work->index = 0;
                break;
            }
        }
    }
    for (i = 0; i < calledCount; i++) {
        const bngUpdateRoundEndWork_t *ball = &called->roundBuf[i];
        if (ball->state != 3)
            bngDrawBall(15, ball->count >> 16, ball->y >> 16, ball->number, 1);
    }

    calledFrame = bngTextures[16];
    casGetTexture(12);
    casGetTexture(12);
    calledLabel = bngTextures[4];
    calledFill = bngTextures[17];
    for (i = 142; i < 246; i++) {
        s32 color = i & 1 ? 0x8C212121 : 0x8C050505;
        menuDrawLine(15, 13, i, 96, i, color, color);
    }
    drawCmdCreateSprite(calledFill, 15, 0x8CFFFFFF, 0, 0, 83.0f, 103.0f, 13.0f, 142.0f);
    drawCmdCreateSprite(calledFrame, 15, -1, 0, 0, 91.0f, 111.0f, 9.0f, 138.0f);
    if ((u32)bngState < 3) {
        drawCmdCreateSprite(calledLabel, 15, -1, 0, 0, 80.0f, 16.0f, 15.0f, 144.0f);
    } else if ((u32)bngState < 7 || ((u32)bngState >= 10 && !bngGroupReelActive)) {
        drawCmdCreateSprite(calledLabel, 15, -1, 80.0f, 0, 64.0f, 16.0f, 16.0f, 144.0f);
    } else {
        drawCmdCreateSprite(calledLabel, 15, -1, 144.0f, 0, 32.0f, 16.0f, 14.0f, 144.0f);
    }

    {
        bngBoardEntry_t *entry = bngNumberBoard;
        for (i = 0; i < 30; i++, entry++) {
            if (entry->moving) {
                s16 y = entry->y;
                s16 ty = entry->ty;
                if (y != ty) {
                    if (ty < y) {
                        s16 nextY = y - 8;
                        y = ty < nextY ? nextY : ty;
                    } else {
                        s16 nextY = y + 8;
                        y = ty < nextY ? ty : nextY;
                    }
                    entry->y = y;
                }
                if (y == 280) {
                    entry->ty = y;
                    entry->moving = 0;
                    entry->x = 15;
                    entry->y = y;
                    entry->tx = 15;
                } else {
                    s16 x = entry->x;
                    s16 tx = entry->tx;
                    if (x != tx) {
                        if (tx < x) {
                            s16 nextX = x - 6;
                            x = tx < nextX ? nextX : tx;
                        } else {
                            s16 nextX = x + 6;
                            x = tx < nextX ? tx : nextX;
                        }
                        entry->x = x;
                    }
                }
            }
        }
    }
    {
        const bngBoardEntry_t *entry = bngNumberBoard + 30;
        for (i = 0; i < 30; i++) {
            entry--;
            if (entry->moving)
                bngDrawBall(15, entry->x, entry->y, entry->number, 1);
        }
    }

    stop = bngReelStop;
    reel = bngBallReel;
    end = bngEndWork;
    callNumber = bngCallOrder[bngCallCount];
    memcpy(reelGaps, bngDrawInitB, sizeof(reelGaps));
    memcpy(reelRows, bngDrawIndexTable, sizeof(reelRows));
    memcpy(reelColors, bngDrawColors, sizeof(reelColors));
    reelLayer = 16;
    reelBackLayer = 15;
    if ((u32)bngState < 8) {
        reelLayer = 19;
        reelBackLayer = 18;
    }
    drawCmdCreateSprite(bngTextures[19], reelLayer, -1, 0, 0, 23.0f, 224.0f, 229.0f, 24.0f);
    drawCmdCreateSprite(bngTextures[18], reelBackLayer, -1, 0, 0, 34.0f, 256.0f, 224.0f, 8.0f);
    if ((u32)bngState >= 3) {
        s16 pos = reel->callFlags >> 16;
        s32 phase = pos & 15;
        s32 index = pos >> 4;
        s16 y = 240;
        s8 centerGap = reelGaps[5];
        for (i = 0; i < 12; i++) {
            const bngIdleReelBalls_t *ball;
            s32 number;
            s16 ballY;
            s8 gap = reelGaps[i];
            if (i == 5)
                gap = centerGap + reel->callCount;
            y -= gap;
            ballY = y + reelRows[i][phase];
            if (ballY < 12 || (bngState == 11 && i == bngState)) {
                index++;
                continue;
            }
            if (index >= 82)
                index = 0;
            ball = reel->idleReelBalls[index++];
            if (!ball)
                continue;
            number = ball->numberHigh + (ball->numberLow >> 4);
            if ((u16)(number - 1) >= 30)
                continue;
            if (!bngGroupReelActive) {
                s32 outline = (number == callNumber && stop->state == 5) ? 2 : 0;
                s32 flash = bngTextures[2];
                s32 digits = bngTextures[9];
                s32 ballTex = bngTextures[1];
                u32 color = reelColors[i];
                if (outline) {
                    drawCmdCreateSprite(flash, reelLayer, -1, 0, 0, 23.0f, 23.0f, 229.0f, ballY);
                    drawCmdCreateSprite(flash, reelLayer, -1, 0, 0, 23.0f, 23.0f, 229.0f, ballY);
                }
                if (number < 11) {
                    drawCmdCreateSprite(ballTex, reelLayer, color, 32.0f, 0, 15.0f, 15.0f, 233.0f, ballY + 4);
                } else if (number < 20) {
                    drawCmdCreateSprite(ballTex, reelLayer, color, 0, 0, 15.0f, 15.0f, 233.0f, ballY + 4);
                } else {
                    drawCmdCreateSprite(ballTex, reelLayer, color, 16.0f, 0, 15.0f, 15.0f, 233.0f, ballY + 4);
                }
                if (number < 10) {
                    drawCmdCreateSprite(digits, reelLayer, color, number * 7, 8.0f, 7.0f, 9.0f, 237.0f, ballY + 7);
                } else {
                    drawCmdCreateSprite(digits, reelLayer, color, number / 10 * 7, 8.0f, 7.0f, 9.0f, 235.0f, ballY + 7);
                    drawCmdCreateSprite(digits, reelLayer, color, number % 10 * 7, 8.0f, 7.0f, 9.0f, 240.0f, ballY + 7);
                }
            } else {
                s32 mode = 0;
                if (bngState == 9 && i == 5)
                    mode = end->value ? 2 : 1;
                bngDrawReelBall(reelLayer, 229, ballY, number, mode, reelColors[i], (s16)end->alpha);
            }
        }
    }

    bngDrawCards();
    bngDrawPanels();
    if ((bngState == 0 && bngInfoWindow->state < 2) || (u32)bngState >= 7) {
        alpha = bngDimFade->layer + bngDimFade->alphaStep;
        bngDimFade->layer = alpha;
        if ((s16)bngDimFade->targetAlpha < alpha) {
            alpha = (s16)bngDimFade->targetAlpha;
            bngDimFade->layer = alpha;
        }
    } else {
        alpha = bngDimFade->layer - bngDimFade->alphaStep;
        bngDimFade->layer = alpha;
        if (alpha < (s16)bngDimFade->alpha) {
            alpha = (s16)bngDimFade->alpha;
            bngDimFade->layer = alpha;
        }
    }
    if (alpha) {
        u32 color = (u32)alpha << 24;
        menuDrawRect((u32)bngState < 6 ? 16 : 17, 0, 0, 480, 272, color, color, color, color);
    }
    bngDrawWindows();
    bngDrawGroupPanel();
    casDrawRateBox(casCoinWork->entries[3].value, 8, 66);
    casDrawCountBox(casCoinWork->entries[0].value, 8, 35);
    casDrawCoinBox(casCoinWork->entries[2].value, 8, 97);
    if ((u32)bngState >= 2)
        return casDrawButtonPrompts(0, 1, canBet, bet);
    casDrawWipe();
    return casDrawButtonPrompts(0, 1, canBet, bet);
}
#else
INCLUDE_ASM(bngDraw);
#endif

INCLUDE_DATA(lit_InitUpdateGameEnd_08bfd308);
INCLUDE_DATA(lit_InitUpdateGameEnd_08bfd328);
INCLUDE_DATA(lit_JtblUpdateGameEnd_08bfd348);

#ifdef NON_MATCHING
/* jump table in non-data unit, branch layout and scheduling (665 words differ) */
void bngUpdateGameEnd(void)
{
    bngEndWork_t *work = bngEndWork;
    s32 state = work->state;

    switch ((u8)state) {
    case 3: {
        bngEndTiles_t *tiles = bngEndTiles;
        bngEndTile_t *tile = tiles->entries;
        s32 i;
        s16 timer;
        for (i = 0; i != 8; i++, tile++)
            tile->xFixed += tiles->count * ((i % 2) * 2 - 1);
        timer = work->timer + 1;
        tiles->count += 0x20000;
        work->timer = timer;
        if (timer >= 51) {
            bngBallReel_t *reel;
            bngIdleReelBalls_t *ball;
            bngIdleReelBalls_t *next;
            bngIdleReelBalls_t *prev;
            bngDropBall_t *drop;
            bngGroups_t *groups;
            bngCalledBalls_t *called;
            s32 offset;
            s32 number;
            s32 biggest;
            s32 scale;
            u16 count;
            const s32 *slot;
            s32 *odds;
            s32 *left;
            u32 *rate;
            s32 first, second, third, total;

            j_memset(bngEndWork, 0, sizeof(*work));
            reel = bngBallReel;
            offset = (reel->callFlags + 0x500000) % reel->callValue;
            drop = bngDropBall;
            drop->value = 0xC00;
            drop->x = 0xE50000;
            drop->ballData = reel->idleReelBalls[offset >> 20]->ballData;
            drop->y = 0x7C0000;
            drop->speedY = 0;
            if ((s16)drop->valueB != -32)
                drop->valueB = -32;
            else
                drop->valueB = 32;
            drop->flag = 1;

            reel = bngBallReel;
            offset = (reel->callFlags + 0x500000) % reel->callValue;
            ball = reel->idleReelBalls[offset >> 20];
            next = ball->next;
            prev = ball->balls;
            number = bngReelNumber(ball);
            prev->next = next;
            if (next != NULL)
                next->balls = prev;
            count = bngFillReel(reel, bngBallList->next);
            reel->ballCount = count;
            reel->callValue = count << 20;
            if (number < (reel->callFlags >> 20))
                reel->callFlags -= 0x100000;
            reel->callCount = 16;

            if (number < 11)
                bngGroups->count[0]--;
            else if (number < 21)
                bngGroups->count[1]--;
            else
                bngGroups->count[2]--;
            groups = bngGroups;
            called = bngCalledBalls;
            groups->odds[0] = 0;
            groups->odds[1] = 0;
            groups->odds[2] = 0;
            odds = groups->odds;
            left = groups->count;
            j_memset(called->rates, 0, sizeof(called->rates));
            first = groups->count[0];
            second = groups->count[1];
            third = groups->count[2];
            biggest = bngMax(third, bngMax(first, second));
            if (biggest == first)
                groups->odds[0] = 20;
            if (biggest == second)
                groups->odds[1] = 20;
            if (biggest == third)
                groups->odds[2] = 20;
            scale = biggest * 10 * 65536;
            rate = called->slotRates + 2;
            for (slot = bngGroupSlots; slot != bngGroupSlots + 3; slot++, odds++, left++) {
                s32 value = *odds;
                if (value == 0) {
                    if (*left == 0)
                        value = 0;
                    else
                        value = bngMin((scale / *left) >> 15, 200);
                    *odds = value;
                }
                rate[*slot] = value;
            }
            groups->flag = 1;
            called->indexUnused[0] = 1;
            groups = bngGroups;
            if (casCoinWork->win <= 999999) {
                first = groups->count[0];
                second = groups->count[1];
                third = groups->count[2];
                total = first + second + third;
                if (first != total && second != total && third != total) {
                    *bngRoundPhase = 2;
                    sndPlayCasinoSe(0x530F);
                    bngSetPanelLayout(0);
                    bngState = 7;
                    state = work->state;
                    break;
                }
            }
            {
                bngButtons_t *button = bngButtons;
                for (i = 6; i != 0; i--, button++)
                    button->flag = 0;
                bngResetEndButtons(bngButtons);
            }
            sndPlayCasinoSe(0x5313);
            bngSetPanelLayout(-1);
            bngState = 10;
        }
        state = work->state;
        break;
    }
    case 0:
        if (work->value) {
            pkrCoinCounter_t *win = &casCoinWork->entries[2];
            s32 difference = win->shown;
            s32 frames;
            s16 positions[8][2] __attribute__((aligned(4))) = {
                {178, -158}, {178, -158}, {207, 272}, {207, 272},
                {236, -158}, {236, -158}, {265, 272}, {265, 272}
            };
            bngEndTiles_t *tiles;
            bngEndTile_t *tile;
            s32 i;
            win->value = 0;
            if (-difference > 0) {
                difference = -difference;
                win->direction = 1;
            } else {
                win->direction = -1;
            }
            frames = bngMin(difference * 4, 110);
            win->frames = frames;
            tiles = bngEndTiles;
            win->accum = 0;
            win->diff = difference;
            win->remain = frames;
            tile = tiles->entries;
            for (i = 0; i != 8; i++, tile++) {
                tile->xFixed = positions[i][0] * 65536;
                tile->yFixed = positions[i][1] * 65536;
            }
            tiles->scrollX = 0;
            tiles->count = 0x80000;
            work->timer = 0;
            state = work->state = 5;
        } else {
            s32 odds = bngGroups->odds[bngGroups->group - 1];
            s32 value = casCoinWork->win;
            s32 sum = (odds % 10) * value / 10 + (odds / 10) * value;
            pkrCoinCounter_t *win;
            s32 difference;
            s32 frames;
            s32 positions[8] = {187, 187, 214, 214, 239, 239, 264, 264};
            bngEndTiles_t *tiles;
            bngEndTile_t *tile;
            s32 i;

            sum = bngMin(sum, 1000000);
            sndPlayCasinoSe(0x530D);
            win = &casCoinWork->entries[2];
            win->value = sum;
            difference = sum - win->shown;
            if (difference > 0) {
                win->direction = 1;
            } else {
                difference = -difference;
                win->direction = -1;
            }
            frames = bngMin(difference * 4, 100);
            win->frames = frames;
            tiles = bngEndTiles;
            win->accum = 0;
            win->diff = difference;
            win->remain = frames;
            tile = tiles->entries;
            for (i = 0; i != 8; i++, tile++) {
                tile->yFixed = 0x390000;
                tile->xFixed = positions[i] * 65536;
            }
            tiles->count = 0x20;
            tiles->scrollX = 0;
            tiles->valueD = 0;
            work->alpha = 51;
            work->timer = 0;
            state = work->state = 1;
            work->flag = 0;
        }
        break;
    case 7: {
        bngEndTiles_t *tiles = bngEndTiles;
        bngEndTile_t *tile = tiles->entries;
        s32 i;
        s16 gone = 0;
        for (i = 0; i != 8; i++, tile++) {
            s32 x = tile->xFixed + tiles->count * ((i % 2) * 2 - 1);
            tile->xFixed = x;
            if ((u32)(x + 0x320000) > 0x2120000)
                gone++;
        }
        tiles->count += 0x20000;
        if (gone == 8) {
            j_memset(bngEndWork, 0, sizeof(*work));
            bngSetPanelLayout(-1);
            bngState = 11;
        }
        state = work->state;
        break;
    }
    case 6: {
        s16 timer = work->timer - 1;
        work->timer = timer;
        if (timer <= 0) {
            bngButtons_t *buttons = bngButtons;
            buttons[0].flag = 0;
            buttons[1 + bngGroupSlots[bngGroups->group - 1]].flag = 0;
            bngResetEndButtons(bngButtons);
            if (*bngResultPanelFlag != 0)
                *bngResultPanelFlag = 0;
            state = work->state = 7;
        }
        break;
    }
    case 4:
        break;
    case 5: {
        bngEndTiles_t *tiles;
        bngEndTile_t *tile;
        s32 i;
        s16 done = 0;
        s16 timer;
        work->drawFlag = 1;
        timer = work->timer + 1;
        work->timer = timer;
        if (timer == 15)
            sndPlayCasinoSe(0x530E);
        tiles = bngEndTiles;
        tile = tiles->entries;
        for (i = 0; i != 8; i++, tile++) {
            s32 y = tile->yFixed - tiles->count * (((i / 2) % 2) * 2 - 1);
            tile->yFixed = y;
            if (((i / 2) ^ 1) & 1) {
                if (y > 0x390000) {
                    done++;
                    tile->yFixed = 0x390000;
                }
            } else if (y < 0x390000) {
                done++;
                tile->yFixed = 0x390000;
            }
        }
        if (done == 8) {
            work->state = 6;
            tiles->count = 0;
            work->timer = done;
        }
        state = work->state;
        break;
    }
    case 2: {
        s16 timer = work->timer - 1;
        work->timer = timer;
        if (timer <= 0) {
            work->timer = 0;
            state = work->state = 3;
        }
        break;
    }
    case 1: {
        bngEndTiles_t *tiles;
        s16 scroll;
        work->drawFlag = 1;
        tiles = bngEndTiles;
        scroll = tiles->scrollX - 15;
        tiles->scrollX = scroll;
        if (scroll < -359) {
            sndPlayCasinoSe(0x5312);
            work->timer = 16;
            state = work->state = 2;
        } else {
            state = work->state;
        }
        break;
    }
    }

    if (((state - 1) & 255) < 3) {
        s16 alpha;
        if (work->flag != 0) {
            alpha = work->alpha - 5;
            work->alpha = alpha;
            if (alpha < 51) {
                work->alpha = 51;
                work->flag = 0;
            }
        } else {
            alpha = work->alpha + 5;
            work->alpha = alpha;
            if (alpha >= 128) {
                work->flag = 1;
                work->alpha = 127;
            }
        }
    }
}
#else
INCLUDE_ASM(bngUpdateGameEnd);
#endif

INCLUDE_ASM(bngUpdateGroupSelect);

INCLUDE_DATA(bngCallRateInit);
INCLUDE_DATA(bngGroupStopCurve);
INCLUDE_DATA(bngCallStopCurve);
INCLUDE_DATA(bngMainLoopInitB);
INCLUDE_DATA(bngLoopTable);
INCLUDE_DATA(lit_S66_08bfd3c4);
INCLUDE_DATA(lit_JtblMainLoop_08bfd3f8);
INCLUDE_DATA(lit_JtblMainLoop_08bfd428);
INCLUDE_DATA(lit_JtblMainLoop_08bfd43c);
INCLUDE_DATA(lit_JtblMainLoop_08bfd468);
INCLUDE_DATA(bngSkipArmed);
INCLUDE_DATA(bngGroupReelLaps);
INCLUDE_DATA(bngGroupReelLastPos);
INCLUDE_DATA(bngGroupReelPrevOffset);
INCLUDE_DATA(bngTextures);
INCLUDE_DATA(bngDigitTexture);
INCLUDE_DATA(D_08CEC8C0);
INCLUDE_DATA(bngQuitRequest);
INCLUDE_DATA(bngMaxBetRequest);
INCLUDE_DATA(bngGroupReelActive);
INCLUDE_DATA(bngQuickMode);
INCLUDE_DATA(bngCallCount);
INCLUDE_DATA(bngState);

#ifdef NON_MATCHING
/* switch tables need a data unit; frame layout, loop scheduling and register allocation differ (2003 words differ; size 2038 vs 2018) */
void bngMainLoop(void)
{
    s32 done = 0;
    u8 leftNumbers[22];
    u8 allNumbers[31];
    s32 called[10];
    s16 radius[25];
    s16 angles[25];

    do {
        pkrCoinCounter_t *counter = casCoinWork->entries;
        bngBallReel_t *reel;
        bngCalledBalls_t *calledBalls;
        bngCard_t *cards;
        u32 reelFlags;
        s32 remaining;
        s32 i, j;

        for (remaining = 4; remaining != 0; remaining--, counter++) {
            if (counter->remain > 0) {
                s32 accum = counter->accum + counter->diff;
                s32 frames = counter->frames;
                counter->remain--;
                counter->accum = accum;
                if (accum >= frames) {
                    s32 step = accum / frames;
                    if (step == 0)
                        step = 1;
                    accum -= step * frames;
                    counter->shown += step * counter->direction;
                    counter->accum = accum;
                }
            } else if (remaining == 2) {
                sndStopCasinoSe(0x530D);
            }
        }

        reel = bngBallReel;
        reelFlags = reel->groupSelectFlags;
        if (!(reelFlags & 4)) {
            s32 current, speed, length, next;
            if (reel->callCount != 0)
                reel->callCount--;
            speed = reel->speed;
            current = reel->callFlags;
            length = reel->callValue;
            next = current + (speed < 0 ? speed + length : speed);
            next %= length;
            if (reelFlags & 1) {
                if (next < current)
                    reel->groupSelectFlags = reelFlags | 2;
                else
                    reel->groupSelectFlags = reelFlags & ~2;
            }
            if (reel->pausePos != -1 && next == reel->pausePos) {
                reel->speed = speed;
                reel->pauseTimer = reel->pauseFrames;
                reel->groupSelectFlags |= 4;
                reel->callFlags = next;
            } else {
                reel->speed = speed;
                reel->callFlags = next;
            }
        } else {
            s16 delay = reel->pauseTimer - 1;
            reel->pauseTimer = delay;
            if (delay <= 0)
                reel->groupSelectFlags &= ~4;
        }

        switch (bngState) {
        case 0: {
            s32 wipe = casUpdateWipe(0);
            s32 moving = menuMoveUpdate(5, &bngBannerMove);
            bngGroupReelActive = 0;
            if ((wipe | moving) == 0) {
                bngZallocWork_t *z;
                bngInfoWindow_t *info;
                casHelpUpdate();
                z = bngZallocWork;
                info = bngInfoWindow;
                cards = bngCards;
                if (!bngMaxBetRequest && !bngQuitRequest[0]) {
                    if (sysPadCheckTrigger(0x8000)) {
                        if (z->flag != 0)
                            z->value = 3;
                        if (bngBannerMove.y > 0)
                            menuMoveStart(&bngBannerMove, 240, 70, 240, -80, 1, 0, 32);
                        bngState = 2;
                    } else if (sysPadCheckTrigger(0x100)) {
                        if (casCoinWork->bet < 400) {
                            sndPlaySe(0, 0);
                            bngScreenRect->loopValue = 1;
                            bngQuitRequest[0] = 1;
                        } else {
                            goto invalidBet;
                        }
                    } else if (sysPadCheckTrigger(8)) {
                        if ((u8)(info->state - 2) < 2) {
                            if (info->x < 337) {
                                sndPlaySe(0, 1);
                                info->state = 3;
                            } else if (info->x >= 480) {
                                sndPlaySe(0, 0);
                                info->state = 2;
                            }
                        }
                    } else if (sysPadCheckTrigger(0x2000) && casCoinWork->bet < 400) {
                        if (casCoinWork->counters < 40)
                            goto invalidBet;
                        sndPlayCasinoSe(0x5301);
                        bngChangeBet(40);
                        if (casCoinWork->bet >= 400)
                            goto startRound;
                    } else if (sysPadCheckTrigger(0x1000) && casCoinWork->bet < 400) {
                        if (casCoinWork->counters < 400 - casCoinWork->bet)
                            goto invalidBet;
                        if (bngBannerMove.y > 0)
                            menuMoveStart(&bngBannerMove, 240, 70, 240, -80, 1, 0, 32);
                        sndPlayCasinoSe(0x5303);
                        bngMaxBetRequest = 1;
                    } else if (sysPadCheckTrigger(0x200)) {
                        if (casCoinWork->bet <= 0)
                            goto invalidBet;
startRound:
                        if (bngBannerMove.y > 0)
                            menuMoveStart(&bngBannerMove, 240, 70, 240, -80, 1, 0, 32);
                        bngStartRound();
                    } else if (sysPadCheckTrigger(0x4000)) {
                        if (casCoinWork->bet > 0) {
                            sndPlayCasinoSe(0x5303);
                            bngChangeBet(-40);
                            if (casCoinWork->bet == 0) {
                                bngSetBetPrompt();
                                if (bngPrompts->subActive != 0) {
                                    bngPrompts->subNextValue = 3;
                                    bngPrompts->subNextArg = 2;
                                } else if (bngPrompts->subValue != 3 || bngPrompts->subArg != 2) {
                                    bngPrompts->subArg = 2;
                                    bngPrompts->subActive = 1;
                                    bngPrompts->subValue = 3;
                                }
                            }
                        } else {
invalidBet:
                            sndPlaySe(0, 4);
                        }
                    } else {
                        bngSetCardBets(cards, casCoinWork->betShown >> 2);
                    }
                }
                if (bngQuitRequest[0]) {
                    s32 shown = casCoinWork->betShown >> 2;
                    bngSetCardBets(bngCards, shown);
                    if (casCoinWork->bet > 0) {
                        bngChangeBet(-40);
                    } else if (shown == 0) {
                        bngQuitRequest[0] = 0;
                        bngState = 1;
                    }
                }
            }
            if (bngMaxBetRequest) {
                bngSetCardBets(bngCards, casCoinWork->betShown >> 2);
                if (casCoinWork->bet < 400) {
                    bngChangeBet(40);
                } else {
                    bngMaxBetRequest = 0;
                    bngStartRound();
                }
            }
            break;
        }
        case 1:
            if (casUpdateWipe(1) != 0)
                break;
            /* fallthrough */
        default:
            done = 1;
            break;
        case 2: {
            bngCardPool_t *pool = bngCardPool;
            cards = bngCards;
            switch (pool->state) {
            case 0: {
                bngCardSpin_t *spin = bngCardSpin;
                memcpy(radius, lit_S66_08bfd3c4, sizeof(radius));
                memcpy(angles, bngLoopTable, sizeof(angles));
                for (remaining = 4; remaining != 0; remaining--) {
                    for (i = 0; i < 5; i++) {
                        s16 *r = &radius[i * 5];
                        s16 *a = &angles[i * 5];
                        for (j = 0; j < 5; j++, spin++, r++, a++) {
                            spin->angle = *a;
                            spin->radius = *r * 65536;
                            spin->radiusSpeed = (sysRand() % 5 + 1) * 65536;
                        }
                    }
                }
                pool->state = 1;
                pool->angle = 0;
                pool->angleSpeed = 0;
                sndPlayCasinoSe(0x5300);
                /* fallthrough */
            }
            case 1:
                pool->angleSpeed += 8;
                pool->angle -= pool->angleSpeed;
                if (pool->angle < -0x4FF)
                    pool->state = 2;
                break;
            case 2:
                bngInitCards();
                if (pool->flag != 0) {
                    bngZallocWork->valueD = 0xA0000;
                    bngZallocWork->flag = 1;
                    bngZallocWork->valueC = -0x250000;
                    bngZallocWork->value = 0;
                    bngZallocWork->valueB = 0;
                    pool->flag = 0;
                    bngSetBetPrompt();
                }
                pool->state = 3;
                break;
            case 3:
                pool->angle -= pool->angleSpeed;
                pool->angleSpeed += 8;
                if (pool->angle < -0xFFF)
                    pool->state = 4;
                break;
            case 4:
                pool->state = 0;
                bngState = 0;
                break;
            }
            bngSetCardBets(cards, casCoinWork->betShown >> 2);
            break;
        }
        case 3: {
            bngRoundEnd_t *end = bngRoundEnd;
            u16 count;
            reel = bngBallReel;
            cards = bngCards;
            switch (end->state) {
            case 0:
                count = bngFillReel(reel, bngCallReelBalls->next);
                bngBallReel->groupSelectFlags = 0;
                reel->speed = 0x88000;
                reel->callValue = count << 20;
                reel->ballCount = count;
                bngBallReel->pauseFrames = 0;
                reel->callFlags = 0xC0000;
                bngBallReel->pausePos = -1;
                *bngRoundPhase = 1;
                end->state = 1;
                sndPlayCasinoSe(0x5304);
                break;
            case 1:
                reel->speed -= 0x4000;
                if (reel->speed <= 0) {
                    s32 *order;
                    s32 rounds, reelLength, number, position, balls;
                    count = bngFillReel(reel, bngBallList->next);
                    reel->callValue = count << 20;
                    reel->ballCount = count;
                    reel->callFlags = 0x01A00000;
                    reel->speed = 0;
                    j_memset(bngRoundEnd, 0, sizeof(*bngRoundEnd));
                    order = bngCallOrder;
                    rounds = (sysRand() & 0xF) + 1;
                    for (i = 0; i < rounds; i++) {
                        s32 *entry;
                        for (entry = order; entry != order + 30; entry++) {
                            s32 *other = &order[sysRand() % 30];
                            s32 value = *entry;
                            *entry = *other;
                            *other = value;
                        }
                    }
                    reelLength = bngBallReel->callValue;
                    number = bngCallOrder[bngCallCount];
                    balls = reelLength >> 20;
                    for (position = 0; position < balls; position++) {
                        if (bngReelNumber(bngBallReel->idleReelBalls[position]) == number)
                            break;
                    }
                    bngReelStop->state = 0;
                    bngReelStop->pos = 0xC00;
                    bngReelStop->mask = (2 * reelLength + (position << 20) - 0x1B00000) % reelLength;
                    if (bngQuickMode == 0)
                        sndPlayCasinoSe(0x5305);
                    else if (sndCheckCasinoSe(0x5314) == 0)
                        sndPlayCasinoSe(0x5314);
                    for (remaining = 4; remaining != 0; remaining--, cards++) {
                        cards->blink = 63;
                        cards->blinkMin = 63;
                        cards->blinkMax = 127;
                        cards->blinkStep = 10;
                    }
                    bngState = 4;
                }
                break;
            }
            bngSetCardBets(bngCards, casCoinWork->betShown >> 2);
            break;
        }
        case 4: {
            bngReelStop_t *stop = bngReelStop;
            reel = bngBallReel;
            switch (stop->state) {
            case 0:
                if (bngQuickMode != 0) {
                    stop->state = 10;
                } else {
                    stop->pos += 0x40;
                    reel->speed = (rsin(stop->pos) + 0x1000) << 8;
                    if (stop->pos >= 0x1400) {
                        stop->state = 1;
                        stop->pos = 0x400;
                    }
                }
                break;
            case 1:
                stop->pos += 0x20;
                reel->speed = (rsin(stop->pos) * 0x60 + 0xA0000) * 2;
                if (stop->pos >= 0xC00)
                    stop->state = 2;
                break;
            case 2:
                if ((reel->callFlags & stop->mask) == stop->mask) {
                    sndPlayCasinoSe(0x5306);
                    sndStopCasinoSe(0x5305);
                    stop->state = 3;
                    stop->pos = 0x400;
                }
                break;
            case 3:
                stop->pos += 0x20;
                reel->speed = (rsin(stop->pos) * 0x18 + 0x28000) * 2;
                if (stop->pos >= 0xC00)
                    stop->state = 4;
                break;
            case 4:
                if ((reel->callFlags & 0xF0000) == 0x50000) {
                    if (bngCallOrder[bngCallCount] == bngActiveBall(reel)) {
                        sndStopCasinoSe(0x5306);
                        sndPlayCasinoSe(0x5307);
                        bngHitFlash->cardsBuf = 32;
                        stop->pos = 0;
                        stop->state = 5;
                    }
                }
                break;
            case 5:
                reel->speed = bngCallStopCurve[stop->pos];
                if (++stop->pos >= 23) {
                    stop->state = 0;
                    stop->pos = 0;
                    bngState = 5;
                    reel->callFlags &= ~0xFFFF;
                }
                break;
            case 10:
                stop->pos++;
                reel->speed = 0x100000;
                if (stop->pos >= 0xC2D) {
                    s32 number = bngActiveBall(bngBallReel);
                    if (bngCallOrder[bngCallCount] == number) {
                        stop->pos = 0;
                        bngHitFlash->cardsBuf = 32;
                        stop->state = 0;
                        bngState = 5;
                        reel->callFlags &= ~0xFFFF;
                        reel->speed = 0;
                    }
                }
                break;
            }
            break;
        }
        case 5:
            bngUpdateCall();
            break;
        case 6:
            bngUpdateRoundEnd();
            break;
        case 7:
            bngUpdateGroupSelect();
            break;
        case 8: {
            bngReelStop_t *stop = bngReelStop;
            bngGroups_t *groups = bngGroups;
            s32 pos, start;
            bngGroupReelActive = 1;
            reel = bngBallReel;
            switch (stop->state) {
            case 0:
                pos = stop->pos + 12;
                reel->speed = (rsin(pos) + 0x1000) << 7;
                if (pos >= 0x1400) {
                    pos = 0x40;
                    stop->state = 1;
                }
                stop->pos = pos;
                break;
            case 1:
                pos = stop->pos - 1;
                if (pos <= 0 && reel->callFlags == groups->stopMin) {
                    sndStopCasinoSe(0x5310);
                    sndPlayCasinoSe(0x5319);
                    pos = 0x400;
                    stop->state = 2;
                }
                stop->pos = pos;
                break;
            case 2:
                pos = stop->pos + 0x20;
                if (pos > 0xC00) {
                    pos = 0xC00;
                    bngGroupReelLaps = sysRand() % 3 + 1;
                    reel->callFlags &= ~0xFFFF;
                    stop->state = 3;
                }
                reel->speed = rsin(pos) * 0x78 + 0x88000;
                stop->pos = pos;
                break;
            case 3:
                start = reel->callFlags & ~0xFFFFF;
                if (reel->callFlags == groups->stopMax) {
                    sndStopCasinoSe(0x5319);
                    sndPlayCasinoSe(0x5311);
                    bngGroupReelPrevOffset = 0;
                    stop->pos = 0xC00;
                    stop->state = 4;
                }
                if ((reel->groupSelectFlags & 2) && bngGroupReelLaps > 0) {
                    bngGroupReelLaps--;
                    bngGroupReelLastPos = start;
                }
                if (bngGroupReelLaps == 0 && start != bngGroupReelLastPos)
                    bngGroupReelLaps = -1;
                if (bngGroupReelLaps < 0 && start == groups->start) {
                    reel->callFlags = start;
                    sndStopCasinoSe(0x5311);
                    sndStopCasinoSe(0x5319);
                    sndPlayCasinoSe(0x5307);
                    bngHitFlash->cardsBuf = 32;
                    stop->pos = 0;
                    stop->state = 5;
                    reel->speed = 0;
                }
                break;
            case 4: {
                s32 offset;
                pos = stop->pos + 0x40;
                start = reel->callFlags & ~0xFFFFF;
                offset = (rsin(pos) + 0x1000) * groups->reelEase;
                reel->speed = offset - bngGroupReelPrevOffset + 0x10000;
                bngGroupReelPrevOffset = offset;
                if (pos >= 0x1400) {
                    reel->speed = 0x10000;
                    reel->callFlags &= ~0xFFFF;
                    stop->state = 3;
                }
                if ((reel->groupSelectFlags & 2) && bngGroupReelLaps > 0) {
                    bngGroupReelLaps--;
                    bngGroupReelLastPos = start;
                }
                if (bngGroupReelLaps == 0 && start != bngGroupReelLastPos)
                    bngGroupReelLaps = -1;
                if (bngGroupReelLaps == -1 && start == groups->start) {
                    reel->callFlags = start;
                    sndStopCasinoSe(0x5311);
                    sndStopCasinoSe(0x5319);
                    sndPlayCasinoSe(0x5307);
                    pos = 0;
                    bngHitFlash->cardsBuf = 32;
                    stop->state = 5;
                    reel->speed = 0;
                }
                stop->pos = pos;
                break;
            }
            case 5:
                reel->speed = bngGroupStopCurve[stop->pos];
                if (++stop->pos >= 24) {
                    s32 number;
                    s32 group = 1;
                    stop->state = 0;
                    stop->pos = 0;
                    bngBallReel->groupSelectFlags = 0;
                    number = bngActiveBall(bngBallReel);
                    if (number >= 11)
                        group = number >= 21 ? 3 : 2;
                    bngEndWork->value = groups->group != group;
                    bngState = 9;
                }
                break;
            }
            break;
        }
        case 9:
            bngUpdateGameEnd();
            break;
        case 10: {
            s32 win = casCoinWork->win;
            s32 coins = casCoinWork->counters;
            s32 step = 1;
            if (sysPadCheckHeld(0xF000) == 0)
                bngSkipArmed[0] = 1;
            if (sysPadCheckHeld(0xF000) != 0 && bngSkipArmed[0] != 0) {
                s32 digits;
                for (digits = (win - 1) / 10; digits != 0; digits /= 10)
                    step *= 10;
            }
            win -= step;
            coins = bngMin(coins + step, 9999999);
            casCoinWork->delta = coins;
            casCoinWork->coinRemain = 0;
            casCoinWork->win = win;
            casCoinWork->winRemain = 0;
            casCoinWork->counters = coins;
            casCoinWork->winShown = win;
            if (win <= 0) {
                sndStopCasinoSe(0x5313);
                bngSkipArmed[0] = 0;
                bngState = 11;
            }
            break;
        }
        case 11: {
            bngRoundEnd_t *end = bngRoundEnd;
            u16 count;
            reel = bngBallReel;
            cards = bngCards;
            switch (end->state) {
            case 0: {
                s32 pos;
                j_memset(leftNumbers, 0, sizeof(leftNumbers));
                pos = reel->callFlags & ~0xFFFF;
                for (i = 0; i < 11; i++) {
                    bngIdleReelBalls_t *ball = reel->idleReelBalls[pos >> 20];
                    leftNumbers[i] = (ball->numberLow >> 4) | ball->numberHigh;
                    pos = (pos + 0x100000) % reel->callValue;
                }
                leftNumbers[21] = 0xFF;
                bngSetReelBallList(bngLeftReelBalls, leftNumbers);
                reel = bngBallReel;
                count = bngFillReel(reel, bngLeftReelBalls->next);
                reel->callValue = count << 20;
                reel->speed = 0x90000;
                reel->ballCount = count;
                reel->callFlags = 0;
                end->state = 1;
                break;
            }
            case 1:
                reel->speed -= 0x3000;
                if (reel->speed < 0x10000)
                    reel->speed = 0x10000;
                if (reel->callFlags >= 0xB00000) {
                    bngGroups_t *groups;
                    s32 speed;
                    for (remaining = 4; remaining != 0; remaining--, cards++)
                        j_memset(cards, 0, 0x2A); /* Clear the header and first cell's number. */
                    bngCallWork->drawValue = 0;
                    calledBalls = bngCalledBalls;
                    bngCallWork->number = 0xFFFF;
                    bngCallWork->timer = 0;
                    bngCallWork->owner = 0;
                    j_memset(calledBalls, 0, sizeof(*calledBalls));
                    j_memcpy(calledBalls->rateInit, bngCallRateInit, sizeof(calledBalls->rateInit));
                    groups = bngGroups;
                    j_memset(groups, 0, sizeof(*groups));
                    groups->moving = 1;
                    groups->count[0] = 10;
                    groups->count[1] = 10;
                    groups->count[2] = 10;
                    bngGroupPanel->state = 0;
                    for (i = 0; i < 6; i++) {
                        if (i < 3) {
                            bngGroupPanel->panelX[i] = 20;
                            bngGroupPanel->panelY[i] = 280;
                        } else {
                            bngGroupPanel->panelX[i] = i * 20 + 500;
                            bngGroupPanel->panelY[i] = i * 21 + 56;
                        }
                    }
                    j_memset(bngRollingBall, 0, 0x18);
                    for (i = 1; i != 31; i++)
                        allNumbers[i - 1] = i;
                    allNumbers[30] = 0xFF;
                    bngSetReelBallList(bngBallList, allNumbers);
                    j_memset(bngRoundEnd, 0, sizeof(*bngRoundEnd));
                    j_memset(bngHitFlash, 0, 4);
                    reel = bngBallReel;
                    casCoinWork->bet = 0;
                    speed = bngQuickMode == 0 ? 0x10000 : 0x20000;
                    casCoinWork->betRemain = 0;
                    casCoinWork->betShown = 0;
                    count = bngFillReel(reel, bngIdleReelBalls->next);
                    reel->callValue = count << 20;
                    reel->ballCount = count;
                    reel->callFlags = 0x02A00000;
                    reel->speed = speed;
                    bngBallReel->groupSelectFlags |= 1;
                    bngBallReel->pauseFrames = 120;
                    bngBallReel->pausePos = 0x03300000;
                    bngCallCount = 0;
                    *bngRoundPhase = 0;
                    bngCardPool->flag = 1;
                    bngState = 2;
                }
                break;
            }
            break;
        }
        }

        calledBalls = bngCalledBalls;
        cards = bngCards;
        bngFrameCount++;
        memcpy(called, bngMainLoopInitB, sizeof(called));
        if (bngState != 0 && bngState != 11) {
            if (bngState == 2) {
                for (i = 0; i < 4; i++) {
                    bngCell_t *cell = cards[i].cells;
                    for (j = 0; j < 25; j++, cell++)
                        cell->flags = 0;
                }
                sysWaitFrame(0);
            } else {
                for (i = 0; i < calledBalls->index; i++)
                    called[i] = calledBalls->roundBuf[i].number;
                for (remaining = 4; remaining != 0; remaining--, cards++) {
                    bngCell_t *cell = cards->cells;
                    for (j = 25; j != 0; j--, cell++) {
                        s32 number = cell->number;
                        s32 index;
                        if (number != 0) {
                            for (index = 0; index < 10; index++) {
                                if (called[index] == number)
                                    break;
                            }
                            if (index == 10) {
                                cell->flags = 0xA5;
                                continue;
                            }
                        }
                        cell->flags -= 8;
                        if ((s16)cell->flags < 0)
                            cell->flags = 0;
                    }
                }
                sysWaitFrame(0);
            }
        } else {
            for (remaining = 4; remaining != 0; remaining--, cards++) {
                bngCell_t *cell = cards->cells;
                for (j = 25; j != 0; j--, cell++) {
                    cell->flags -= 8;
                    if ((s16)cell->flags < 0)
                        cell->flags = 0;
                }
            }
            sysWaitFrame(0);
        }
    } while (!done);

    sysGameWork.delta = casCoinWork->counters;
    sysGameWork.jackpot = casCoinWork->percent;
}
#else
INCLUDE_ASM(bngMainLoop);
#endif

INCLUDE_DATA(bngCallReelNumbers);
INCLUDE_DATA(bngSpareReelNumbers);
INCLUDE_DATA(bngIdleReelNumbers);
INCLUDE_DATA(bngMainLayout);
INCLUDE_DATA(bngMainUnread);
INCLUDE_DATA(bngMainBuf);
INCLUDE_DATA(bngMainUnreadB);
INCLUDE_DATA(bngFrameCount);

#ifdef NON_MATCHING
/* register allocation and scheduling; callback constant and split texture end relocs (927 words differ) */
void bngMain(void)
{
    u32 *file;
    u32 fileSize;
    u8 allNumbers[31];
    bngPanel_t panels[6];
    bngCalledBalls_t *called;
    bngGroups_t *groups;
    bngBallReel_t *reel;
    u16 count;
    s32 i;
    s32 j;

    bngMainValueI = bngAlloc(0);
    bngMainValueH = bngAlloc(0x1000);
    bngMainValueJ = bngAlloc(0x1000);
    casCoinWork = bngAlloc(0x70);
    bngCallOrder = bngAlloc(0x78);
    bngCards = bngAlloc(0x300);
    bngCardPool = bngAlloc(0x4C);
    bngCardSpin = bngAlloc(0x4B0);
    bngBallReel = bngAlloc(0x164);
    bngBallList = bngAlloc(0x174);
    bngCallReelBalls = bngAlloc(0x108);
    bngIdleReelBalls = bngAlloc(0x30C);
    bngSpareReelBalls = bngAlloc(0x354);
    bngLeftReelBalls = bngAlloc(0x108);
    bngRoundPhase = bngAlloc(4);
    bngNumberBoard = bngAlloc(0x1E0);
    bngRoundEnd = bngAlloc(4);
    bngReelStop = bngAlloc(0xC);
    bngCallWork = bngAlloc(8);
    bngRollingBall = bngAlloc(0x18);
    bngCalledBalls = bngAlloc(0x16C);
    bngBingoAnims = bngAlloc(0x1F0);
    bngResultPanelFlag = bngAlloc(0x18);
    bngGroups = bngAlloc(0x2C);
    bngButtons = bngAlloc(0xA8);
    bngEndWork = bngAlloc(0xC);
    bngEndTiles = bngAlloc(0x48);
    bngDropBall = bngAlloc(0x1C);
    bngPrompts = bngAlloc(0x48);
    bngHitFlash = bngAlloc(4);
    bngZallocWork = bngAlloc(0xC);
    bngMainValueG = bngAlloc(4);
    bngDeadNumbers = bngAlloc(0xC);
    bngScreenRect = bngAlloc(0xC);
    bngCursorBlink = bngAlloc(8);
    bngDimFade = bngAlloc(8);
    bngMenuWindow = bngAlloc(0x2C);
    bngPanels = bngAlloc(0x108);
    bngBetWindow = bngAlloc(0x2C);
    bngGroupPanel = bngAlloc(0x1A);
    bngInfoWindow = bngAlloc(0xC);

    sysFlushStart();
    sysReopenPack();
    casResetScreen();
    casLoadTextures();
    casHelpInit(3, 10);
    sndLoadCasinoBank(3);
    sysFlushPendingFrames();
    sysCallbackRemove((void (*)())bngDraw);
    sysCallbackAdd((void (*)())bngDraw, 0);
    j_memset(casCoinWork, 0, sizeof(*casCoinWork));
    casCoinWork->entries[2].remain = 0;
    casCoinWork->entries[2].shown = 0;
    casCoinWork->entries[1].remain = 0;
    casCoinWork->entries[1].shown = 0;
    casCoinWork->entries[2].value = 0;
    casCoinWork->entries[1].value = 0;
    casCoinWork->entries[0].remain = 0;
    casCoinWork->entries[0].shown = sysGameWork.delta;
    casCoinWork->entries[0].value = sysGameWork.delta;
    casCoinWork->entries[3].remain = 0;
    casCoinWork->entries[3].value = sysGameWork.jackpot;
    casCoinWork->entries[3].shown = sysGameWork.jackpot;
    {
        s32 *order = bngCallOrder;
        for (i = 1; i <= 30; i++) {
            *order++ = i;
        }
    }
    j_memset(bngCards, 0, sizeof(*bngCards) * 4);
    j_memset(bngCardSpin, 0, 0x4B0);
    j_memset(bngBallReel, 0, sizeof(*bngBallReel));
    {
        s16 *number = bngCardPool->numberList;
        j_memset(bngCardPool, 0, sizeof(*bngCardPool));
        for (i = 0; i < 31; i++) {
            *number++ = i;
        }
    }
    bngRoundPhase[1] = 0xC1;
    bngRoundPhase[0] = 0;
    {
        bngBoardEntry_t *entry = bngNumberBoard;
        for (i = 1; i <= 30; i++, entry++) {
            entry->number = i;
            entry->shown = 0;
            entry->moving = 0;
            entry->x = 15;
            entry->y = 280;
            entry->tx = 15;
            entry->ty = 280;
        }
    }
    j_memset(bngRoundEnd, 0, sizeof(*bngRoundEnd));
    j_memset(bngReelStop, 0, sizeof(*bngReelStop));
    bngCallWork->drawValue = 0;
    called = bngCalledBalls;
    bngCallWork->number = 0xFFFF;
    bngCallWork->timer = 0;
    bngCallWork->owner = 0;
    j_memset(called, 0, sizeof(*called));
    j_memcpy(called->rateInit, bngCallRateInit, sizeof(called->rateInit));
    j_memset(bngEndWork, 0, sizeof(*bngEndWork));
    j_memset(bngDropBall, 0, sizeof(*bngDropBall));
    {
        bngPanel_t *dst = bngPanels;
        const bngPanel_t *src = panels;
        memcpy(panels, bngMainLayout, sizeof(panels));
        for (i = 6; i != 0; i--, src++, dst++) {
            s32 x = src->x;
            s32 y = src->y;
            s32 targetX = src->targetX;
            s32 targetY = src->targetY;
            s32 w = src->w;
            s32 h = src->h;
            s32 tw = src->tw;
            s32 th = src->th;
            s32 speed = src->speed;
            s32 alpha = src->alpha;
            s32 targetAlpha = src->targetAlpha;
            dst->y = y;
            dst->x = x;
            dst->targetX = targetX;
            dst->targetY = targetY;
            dst->w = w;
            dst->h = h;
            dst->tw = tw;
            dst->th = th;
            dst->speed = speed;
            dst->alpha = alpha;
            dst->targetAlpha = targetAlpha;
        }
    }
    groups = bngGroups;
    j_memset(groups, 0, sizeof(*groups));
    groups->moving = 1;
    groups->count[2] = 10;
    groups->count[0] = 10;
    groups->count[1] = 10;
    {
        bngGroupPanel_t *group = bngGroupPanel;
        s16 x;
        s16 y;
        group->state = 0;
        for (i = 0; i < 3; i++) {
            group->panelY[i] = 280;
            group->panelX[i] = 20;
        }
        x = i * 20 + 500;
        y = i * 21 + 56;
        for (; i < 6; i++, x += 20, y += 21) {
            group->panelX[i] = x;
            group->panelY[i] = y;
        }
    }
    j_memset(bngRollingBall, 0, sizeof(*bngRollingBall));
    j_memset(bngHitFlash, 0, 4);
    bngZallocWork->valueD = 0xA0000;
    bngZallocWork->flag = 1;
    bngZallocWork->valueC = -0x250000;
    bngZallocWork->value = 0;
    bngZallocWork->valueB = 0;
    for (i = 0; i < 4; i++) {
        bngBingoAnim_t *anim = &bngBingoAnims[i];
        bngLetter_t *letter = anim->letters;
        s32 y;
        s16 delay;
        j_memset(anim, 0, sizeof(*anim));
        y = (bngBingoTextY[i * 2] - 8) * 0x10000;
        for (j = 0, delay = 1; j < 5; j++, delay += 8, letter++) {
            letter->delay = delay;
            letter->y = y;
            letter->y2 = y - 0x200000;
            letter->unk16 = 0;
        }
    }
    bngSetReelBallList(bngIdleReelBalls, bngIdleReelNumbers);
    bngSetReelBallList(bngSpareReelBalls, bngSpareReelNumbers);
    for (i = 0; i < 30; i++) {
        allNumbers[i] = i + 1;
    }
    allNumbers[30] = 0xFF;
    bngSetReelBallList(bngBallList, allNumbers);
    bngSetReelBallList(bngCallReelBalls, bngCallReelNumbers);
    reel = bngBallReel;
    count = bngFillReel(reel, bngIdleReelBalls->next);
    reel->callValue = count << 20;
    reel->ballCount = count;
    bngBallReel->groupSelectFlags |= 1;
    reel->speed = 0x10000;
    reel->callFlags = 0x2A00000;
    bngBallReel->pauseFrames = 0x78;
    bngBallReel->pausePos = 0x3300000;
    bngFrameCount = 0;
    bngMainUnreadB = 0;
    bngMainUnread = bngMainBuf;
    *bngMainValueG = 0;
    bngQuickMode = 0;
    bngCallCount = 0;
    bngState = 0;
    bngInitCards();
    {
        bngBoardEntry_t *entry = bngNumberBoard;
        for (i = 0; i < 30; i++, entry++) {
            entry->pos = entry->target;
        }
    }
    bngScreenRect->value = 240;
    bngScreenRect->loopValue = -1;
    bngScreenRect->unk8 = 320;
    bngScreenRect->unk0 = 0;
    bngScreenRect->unk4 = 320;
    bngScreenRect->unk6 = 240;
    {
        s32 *texture;
        for (texture = bngTextures; texture != bngTextures + 21; texture++) {
            if (*texture != 0) {
                drawFreePicture(*texture);
                *texture = 0;
            }
        }
    }
    fileLoadByIdWait(0x7D0, &file, &fileSize, 0, 0x46770);
    for (i = 0; i < 21; i++) {
        s32 slot = drawFindFreePictureSlot();
        bngTextures[i] = slot;
        drawLoadPictureFile(file, slot, i);
    }
    fileFreeBuf(file);
    bngDimFade->alphaStep = 4;
    bngMenuWindow->x = 105;
    bngMenuWindow->targetX = 103;
    bngDimFade->targetAlpha = 153;
    bngDimFade->layer = 153;
    bngDimFade->alpha = 0;
    bngMenuWindow->targetAlpha = 255;
    bngMenuWindow->alpha = 255;
    bngMenuWindow->y = 280;
    bngMenuWindow->targetY = 175;
    bngMenuWindow->valueD = 0;
    bngMenuWindow->valueE = 0;
    bngMenuWindow->valueF = 0;
    bngMenuWindow->valueG = 0;
    bngMenuWindow->speed = 6;
    bngInfoWindow->state = 0;
    bngInfoWindow->x = 484;
    bngInfoWindow->y = 239;
    bngBetWindow->y = 128;
    bngInfoWindow->count = 534;
    bngInfoWindow->alternateAlpha = 0;
    bngInfoWindow->alpha = 255;
    bngCursorBlink->step = 8;
    bngBetWindow->targetX = 168;
    bngCursorBlink->minAlpha = 102;
    bngCursorBlink->alpha = 255;
    bngCursorBlink->maxAlpha = 255;
    bngBetWindow->x = 168;
    bngBetWindow->targetY = 114;
    bngBetWindow->targetAlpha = 255;
    bngBetWindow->speed = 6;
    bngBetWindow->valueE = 0;
    bngBetWindow->valueF = 0;
    bngBetWindow->valueG = 0;
    bngBetWindow->valueH = 0;
    bngBetWindow->alpha = 0;
    menuMoveStart(&bngBannerMove, 240, -80, 240, 70, 1, 0, 32);
    drawFadeInBlack(0x40);
    drawFadeWait();
    bngMainLoop();
    drawFadeOutBlack(0x40);
    drawFadeWait();
    for (i = 0x5300; i < 0x531A; i++) {
        sndStopCasinoSe(i);
    }
    sndFreeFieldBank();
    casHelpFree();
    casFreeTextures();
    sysMemFree(bngMainValueI);
    sysMemFree(bngMainValueH);
    sysMemFree(bngMainValueJ);
    sysMemFree(casCoinWork);
    sysMemFree(bngCallOrder);
    sysMemFree(bngCards);
    sysMemFree(bngCardPool);
    sysMemFree(bngCardSpin);
    sysMemFree(bngBallReel);
    sysMemFree(bngBallList);
    sysMemFree(bngCallReelBalls);
    sysMemFree(bngIdleReelBalls);
    sysMemFree(bngSpareReelBalls);
    sysMemFree(bngLeftReelBalls);
    sysMemFree(bngRoundPhase);
    sysMemFree(bngNumberBoard);
    sysMemFree(bngRoundEnd);
    sysMemFree(bngReelStop);
    sysMemFree(bngCallWork);
    sysMemFree(bngRollingBall);
    sysMemFree(bngCalledBalls);
    sysMemFree(bngBingoAnims);
    sysMemFree(bngResultPanelFlag);
    sysMemFree(bngGroups);
    sysMemFree(bngButtons);
    sysMemFree(bngEndWork);
    sysMemFree(bngEndTiles);
    sysMemFree(bngDropBall);
    sysMemFree(bngPrompts);
    sysMemFree(bngHitFlash);
    sysMemFree(bngZallocWork);
    sysMemFree(bngMainValueG);
    sysMemFree(bngDeadNumbers);
    sysMemFree(bngScreenRect);
    sysMemFree(bngCursorBlink);
    sysMemFree(bngDimFade);
    sysMemFree(bngMenuWindow);
    sysMemFree(bngPanels);
    sysMemFree(bngBetWindow);
    sysMemFree(bngGroupPanel);
    sysMemFree(bngInfoWindow);
    {
        s32 *texture;
        for (texture = bngTextures; texture != bngTextures + 21; texture++) {
            if (*texture != 0) {
                drawFreePicture(*texture);
                *texture = 0;
            }
        }
    }
    sysCallbackRemove((void (*)())bngDraw);
}
#else
INCLUDE_ASM(bngMain);
#endif

INCLUDE_ASM(pkrStepDiscard);
INCLUDE_ASM(pkrInitDiscard);
INCLUDE_ASM(pkrStepCardFlip);
INCLUDE_ASM(pkrInitCardFlip);
INCLUDE_DATA(lit_InitStepDeal_08bfd588);

INCLUDE_ASM(pkrStepDeal);
INCLUDE_ASM(pkrShuffleDeck);
INCLUDE_ASM(pkrDrawCardFrame);
INCLUDE_DATA(lit_F8_08c1242c);
INCLUDE_DATA(lit_F16_08c12430);

INCLUDE_ASM(pkrDrawDigits);
INCLUDE_ASM(pkrStartDeal);
INCLUDE_ASM(pkrInitDeal);
INCLUDE_DATA(pkrPayoutTable);

INCLUDE_ASM(pkrInitHand);
INCLUDE_DATA(lit_InitCheckHand_08bfd5c4);
INCLUDE_DATA(pkrCheckHandInitB);
INCLUDE_DATA(lit_InitCheckHand_08bfd648);
INCLUDE_DATA(lit_InitCheckHand_08bfd658);

INCLUDE_ASM(pkrCheckHand);
static inline s32 pkrMin(s32 a, s32 b)
{
    return a < b ? a : b;
}

static inline void pkrAnimateCounter(pkrCoinCounter_t *counter, s32 limit)
{
    s32 diff = counter->value - counter->shown;
    s32 frames;

    if (diff > 0) {
        counter->direction = 1;
    } else {
        diff = -diff;
        counter->direction = -1;
    }
    frames = pkrMin(diff * 4, limit);
    counter->remain = frames;
    counter->diff = diff;
    counter->accum = 0;
    counter->frames = frames;
}

static inline void pkrSetPrompt(s16 id, s16 arg)
{
    pkrPrompts_t *prompts = pkrPrompts;

    if (prompts->flag != 0) {
        prompts->nextPromptId = id;
        prompts->nextPromptArg = arg;
    } else if (prompts->prompt != id || prompts->promptArg != arg) {
        prompts->prompt = id;
        prompts->flag = 1;
        prompts->promptArg = arg;
    }
}

static inline void pkrSetSubPrompt(s16 id, s16 arg)
{
    pkrPrompts_t *prompts = pkrPrompts;

    if (prompts->subSet != 0) {
        prompts->subNextPrompt = id;
        prompts->subNextPromptArg = arg;
    } else if (prompts->state != id || prompts->subPromptArg != arg) {
        prompts->state = id;
        prompts->subSet = 1;
        prompts->subPromptArg = arg;
    }
}

static inline void pkrOpenIdleBanner(void)
{
    pkrIdleBanner_t *banner = pkrIdleBanner;
    pkrOddsWindow_t *odds = pkrOddsWindow;

    banner->x = -90 * 65536;
    banner->speed = 12 * 65536;
    banner->pulseFalling = 0;
    banner->show = 1;
    banner->requestedMode = 0;
    banner->flag = 0;
    banner->mode = 0;
    banner->scroll = 0;
    banner->pulse = 0;
    if (!odds->panelOpen) {
        odds->panelOpen = 1;
    }
    pkrHelpText->alphaStep = 10;
    odds->panelTargetY = 176 * 65536;
    pkrHelpText->layer = 17;
    pkrHelpText->targetAlpha = 60;
}

static inline void pkrRefreshPayouts(void)
{
    s32 basePayouts[10];
    s32 bet;
    s32 i;
    s32 *payouts;

    __builtin_memcpy(basePayouts, pkrPayoutTable, sizeof(basePayouts));
    bet = pkrCoinWork->bet;
    payouts = pkrPayouts;
    for (i = 0; i < 10; i++) {
        if (i == 0 && bet >= 10) {
            payouts[i] = -1;
        } else {
            payouts[i] = bet * basePayouts[i];
        }
    }
}

static inline void pkrChangeBet(s32 amount)
{
    pkrCoinWork_t *coins = pkrCoinWork;
    s32 bet = coins->bet + amount;
    s32 balance = coins->counters - amount;

    coins->counters = balance;
    coins->betShown = bet;
    coins->betRemain = 0;
    coins->delta = balance;
    coins->coinRemain = 0;
    coins->bet = bet;
    pkrRefreshPayouts();
}

static inline void pkrUpdateAnimation(void)
{
    s32 (*funcs[3][2])(void);
    s32 i;
    u8 flags = *pkrAnimFlags;

    __builtin_memcpy(funcs, pkrLoopFuncTable, sizeof(funcs));
    for (i = 0; i < 3; i++, flags >>= 2) {
        s32 state = flags & 3;
        if (state != 0) {
            if (state == 1) {
                funcs[i][0]();
            } else {
                funcs[i][1]();
                funcs[i][0]();
            }
            break;
        }
    }
    pkrCardsReversed = i == 2;
}

INCLUDE_DATA(lit_InitMainLoop_08bfd65c);
INCLUDE_DATA(lit_InitMainLoop_08bfd664);
INCLUDE_DATA(pkrMainLoopInitB);
INCLUDE_DATA(pkrLoopFuncTable);
INCLUDE_DATA(lit_JtblMainLoop_08bfd710);
INCLUDE_DATA(D_08BFD734);
INCLUDE_DATA(pkrSkipArmed);
INCLUDE_DATA(pkrIdleFrames);
INCLUDE_DATA(pkrCrossErrorLatch);
INCLUDE_DATA(lit_F40_08c12434);
INCLUDE_DATA(lit_F32_08c12438);
INCLUDE_DATA(lit_F280_08c1243c);
INCLUDE_DATA(lit_F8_08c12440);
INCLUDE_DATA(lit_F48_08c12444);
INCLUDE_DATA(lit_F24_08c12448);
INCLUDE_DATA(lit_F72_08c1244c);
INCLUDE_DATA(lit_F80_08c12450);
INCLUDE_DATA(lit_F16_08c12454);
INCLUDE_DATA(lit_F96_08c12458);
INCLUDE_DATA(lit_F208_08c1245c);
INCLUDE_DATA(lit_F160_08c12460);

#ifdef NON_MATCHING
/* switch and loop layout, register allocation, scheduling (2143 words differ; 2144/2180 words) */
void pkrMainLoop(void)
{
    s32 done;
    s32 state;
    s32 i;
    pkrCoinWork_t *coins;
    pkrCoinCounter_t *counter;
    pkrOddsWindow_t *odds;

next_frame:
    state = *pkrState;
    if ((u32) state >= 9) {
        done = 1;
        if (casUpdateWipe(1) != 0) {
            goto pending;
        }
    } else {
        goto play;
    }
    goto update;

pending:
    done = 0;
update:
    counter = pkrCoinWork->entries;
    for (i = 4; i != 0; i--, counter++) {
        if (counter->remain > 0) {
            s32 sum = counter->accum + counter->diff;
            s32 frames = counter->frames;
            counter->remain--;
            counter->accum = sum;
            if (sum >= frames) {
                s32 step = sum / frames;
                if (step == 0) {
                    step = 1;
                }
                counter->shown += step * counter->direction;
                counter->accum = sum - step * frames;
            }
        } else if (i == 3) {
            sndStopCasinoSe(0x500E);
        } else if (i == 2) {
            sndStopCasinoSe(0x500F);
        }
    }

    odds = pkrOddsWindow;
    {
        s32 targetY = odds->flag != 0 ? 176 * 65536 : 272 * 65536;
        s32 posY = odds->y;

        odds->targetY = targetY;
        if (odds->flag != 0 || posY != targetY) {
            s16 x;
            s32 y;
            s16 left, right;
            s32 frame, icon0, icon1, text0, text1, text2;
            s32 colors[8];
            const s32 *lineColors;

            if (posY < targetY) {
                posY += 8 * 65536;
                odds->y = posY;
                if (posY >= targetY) {
                    odds->y = posY = targetY;
                }
            } else if (posY > targetY) {
                posY -= 8 * 65536;
                odds->y = posY;
                if (posY <= targetY) {
                    odds->y = posY = targetY;
                }
            }
            x = odds->x;
            y = posY >> 16;
            frame = casGetTexture(11);
            icon0 = casGetTexture(6);
            icon1 = casGetTexture(6);
            text0 = casGetTexture(1);
            text1 = casGetTexture(1);
            text2 = casGetTexture(1);
            __builtin_memcpy(colors, lit_InitMainLoop_08bfd65c, sizeof(colors));
            menuDrawRect(11, x + 6, y + 6, 261, 73, colors[1], colors[1], colors[2], colors[2]);
            drawCmdCreateSprite(frame, 11, colors[3], 0.0f, 0.0f, 280.0f, 8.0f, x, y);
            drawFreeAllPicturesProcB(frame, 11, colors[3], 1, x, y + 77, 280.0f, 8.0f, 0.0f, 0.0f);
            left = x;
            right = x + 4;
            lineColors = &colors[4];
            do {
                s32 color = lineColors[0];
                menuDrawLine(11, left, y + 8, left, y + 77, color, color);
                menuDrawLine(11, left + 1, y + 8, left + 1, y + 77, color, color);
                color = lineColors[2];
                menuDrawLine(11, right, y + 8, right, y + 77, color, color);
                menuDrawLine(11, right + 1, y + 8, right + 1, y + 77, color, color);
                right += 263;
                lineColors++;
                left += 271;
            } while (lineColors != &colors[6]);
            drawCmdCreateSprite(icon0, 11, colors[3], 48.0f, 0.0f, 24.0f, 24.0f, x + 34, y + 7);
            drawCmdCreateSprite(icon1, 11, colors[3], 72.0f, 0.0f, 24.0f, 24.0f, x + 34, y + 46);
            drawCmdCreateSprite(text0, 11, colors[3], 0.0f, 80.0f, 80.0f, 16.0f, x + 63, y + 11);
            drawCmdCreateSprite(text1, 11, colors[3], 0.0f, 96.0f, 208.0f, 16.0f, x + 34, y + 28);
            drawCmdCreateSprite(text2, 11, colors[3], 80.0f, 80.0f, 160.0f, 16.0f, x + 63, y + 50);
        }
    }
    sysWaitFrame(0);
    if (done) {
        goto finish;
    }
    pkrFrameCount++;
    goto next_frame;

play:
    switch (state) {
    case 7: {
        s32 win = pkrCoinWork->win;
        s32 balance = pkrCoinWork->counters;
        s32 chunk = 1;

        if (sysPadCheckHeld(0xF300) == 0) {
            pkrSkipArmed[0] = 1;
        }
        if (sysPadCheckHeld(0xF300) != 0) {
            if (pkrSkipArmed[0] != 0) {
                /* Catch up in powers of ten without skipping the last coin. */
                s32 digits = (win - 1) / 10;
                while (digits != 0) {
                    chunk *= 10;
                    digits /= 10;
                }
            }
        }
        win -= chunk;
        balance = pkrMin(balance + chunk, 9999999);
        coins = pkrCoinWork;
        coins->winShown = win;
        coins->counters = balance;
        coins->winRemain = 0;
        coins->win = win;
        coins->coinRemain = 0;
        coins->delta = balance;
        if (win <= 0) {
            sndStopCasinoSe(0x500D);
            coins = pkrCoinWork;
            coins->bet = 0;
            pkrAnimateCounter(&coins->entries[1], 20);
            pkrInitHand();
            pkrSkipArmed[0] = 0;
            pkrSetPrompt(0, 1);
            pkrSetSubPrompt(3, 4);
            pkrOpenIdleBanner();
            *pkrState = 0;
        }
        break;
    }

    case 0:
        if (casUpdateWipe(0) == 0) {
            casHelpUpdate();
            if (sysPadCheckTrigger(0x100) != 0) {
                if (pkrCoinWork->bet < 10) {
                    pkrSetPrompt(1, 0);
                    pkrSetSubPrompt(3, 2);
                    sndPlaySe(0, 0);
                    pkrScreenRect[1] = 1;
                    *pkrState = 1;
                    pkrCardsReversed = 1;
                    break;
                }
                sndPlaySe(0, 4);
            }
            if (sysPadCheckTriggerBits(0x2000) != 0) {
                if (pkrCoinWork->bet < 10) {
                    pkrIdleBanner->requestedMode = 2;
                    pkrIdleFrames = 0;
                    if (pkrCoinWork->counters <= 0) {
                        sndPlaySe(0, 4);
                    } else {
                        sndPlayCasinoSe(0x500C);
                        pkrChangeBet(1);
                        if (pkrCoinWork->bet == 1) {
                            pkrSetSubPrompt(2, 3);
                        }
                        if (pkrCoinWork->bet >= 10) {
                            pkrStartDeal();
                            pkrCardsReversed = 1;
                            break;
                        }
                    }
                }
            }
            if (sysPadCheckTrigger(0x1000) != 0) {
                s32 bet = pkrCoinWork->bet;
                if (bet < 10) {
                    if (pkrCoinWork->counters >= 10 - bet) {
                        sndPlayCasinoSe(0x500E);
                        coins = pkrCoinWork;
                        coins->counters = coins->bet - 10 + coins->counters;
                        pkrAnimateCounter(&coins->entries[0], 20);
                        coins->bet = 10;
                        pkrAnimateCounter(&coins->entries[1], 20);
                        pkrRefreshPayouts();
                        pkrStartDeal();
                        pkrCardsReversed = 1;
                        break;
                    }
                    sndPlaySe(0, 4);
                }
            }
            if (sysPadCheckTrigger(0x200) != 0) {
                if (pkrCoinWork->bet > 0) {
                    sndPlaySe(0, 0);
                    pkrStartDeal();
                    pkrCardsReversed = 1;
                    break;
                }
                sndPlaySe(0, 4);
            }
            if (sysPadCheckTriggerBits(0x4000) != 0) {
                pkrIdleBanner->requestedMode = 2;
                pkrIdleFrames = 0;
                if (pkrCoinWork->bet > 0) {
                    sndPlayCasinoSe(0x500C);
                    pkrChangeBet(-1);
                    if (pkrCoinWork->bet <= 0) {
                        pkrSetSubPrompt(3, 2);
                    }
                } else if (pkrCrossErrorLatch == 0) {
                    sndPlaySe(0, 4);
                    pkrCrossErrorLatch = 1;
                }
            }
            if (sysPadCheckHeld(0x4000) == 0) {
                pkrCrossErrorLatch = 0;
            }
            if (pkrIdleBanner->show == 0) {
                if ((s16) ++pkrIdleFrames >= 150) {
                    pkrOpenIdleBanner();
                    pkrIdleFrames = 0;
                }
            }
        }
        pkrCardsReversed = 1;
        break;

    case 1:
        if (pkrCoinWork->bet > 0) {
            pkrChangeBet(-1);
        } else {
            *pkrState = 9;
        }
        break;

    case 5: {
        pkrWinBanner_t *banner = pkrWinBanner;
        s32 widths[2];
        s32 lengths[2];
        pkrGlyphCell_t cells[31];
        const s32 *text;
        const s32 *lines[2];
        s32 y;
        s32 split;
        s32 line;

        odds = pkrOddsWindow;
        switch (banner->count) {
        case 0:
            banner->y += banner->speed;
            if (banner->y >= 56) {
                banner->y = 56;
                banner->holdTimer = 200;
                banner->count++;
            }
            break;
        case 1:
            if ((s16) --banner->holdTimer <= 0) {
                banner->speed = 16;
                banner->count++;
                pkrHelpText->alphaStep = 10;
                pkrHelpText->targetAlpha = 60;
                pkrHelpText->layer = 19;
                odds->targetY = 176 * 65536;
            }
            break;
        case 2:
            banner->x += banner->speed;
            if (banner->x >= 380) {
                banner->x = 380;
                banner->count++;
            }
            break;
        }
        if (banner->count == 3 || sysPadCheckTrigger(0xF300) != 0) {
            s32 win;

            odds->targetY = 176 * 65536;
            sndWaitNop(0);
            coins = pkrCoinWork;
            win = coins->win;
            pkrHelpText->alphaStep = 10;
            coins->winRemain = 0;
            coins->winShown = win;
            pkrHelpText->layer = 19;
            pkrHelpText->targetAlpha = 60;
            coins->betRemain = 0;
            coins->betShown = coins->bet;
            if (win > 5000) {
                sndPlayCasinoSe(0x500D);
                *pkrState = 7;
            } else {
                if (!pkrOddsWindow->flag) {
                    pkrOddsWindow->flag = 1;
                }
                *pkrState = 6;
            }
        }

        split = banner->x;
        __builtin_memcpy(cells, pkrMainLoopInitB, sizeof(cells));
        text = &pkrHandText[pkrHandRank->index * 17];
        lines[0] = text;
        /* Each line has a width in pixels and ends at a control code. */
        for (line = 0; line < 2; line++) {
            widths[line] = 0;
            for (i = 0; i < 17 && *text < 0xF0; i++, text++) {
                widths[line] += *text == 0 ? 17 : 31;
            }
            lengths[line] = i;
            if (i != 17) {
                text++;
            }
        }
        lines[1] = lines[0] + lengths[0] + 1;
        y = banner->y;
        if (lengths[1] != 0) {
            y -= 32;
        }
        for (line = 0; line < 2; line++, y += 64) {
            s32 x = (480 - widths[line]) / 2;
            text = lines[line];
            for (i = 0; i < lengths[line]; i++, text++) {
                s32 glyph = *text;
                if (glyph == 0) {
                    x += 17;
                } else if (glyph < 0xF0) {
                    s32 texture = casGetTexture(13);
                    f32 u = cells[glyph].column * 40;
                    s32 v = cells[glyph].row * 64;
                    drawCmdCreateSprite(texture, 10, -1, u, v, 40.0f, 32.0f, x + split, y);
                    drawCmdCreateSprite(casGetTexture(13), 10, -1, u, v + 32, 40.0f, 32.0f, x - split, y + 32);
                    x += 31;
                }
            }
        }
        pkrCardsReversed = 1;
        break;
    }

    case 3: {
        s16 *cursor = pkrCursor;
        u8 *held = pkrHeld;

        if (sysPadCheckTrigger(0x80) != 0) {
            sndPlayCasinoSe(0x5003);
            *cursor = ((u16) *cursor + 4) % 5;
        }
        if (sysPadCheckTrigger(0x20) != 0) {
            sndPlayCasinoSe(0x5003);
            *cursor = ((u16) *cursor + 1) % 5;
        }
        if (sysPadCheckTrigger(0x2000) || sysPadCheckTrigger(0x4000) ||
            sysPadCheckTrigger(0x1000) || sysPadCheckTrigger(0x8000)) {
            if (pkrCards[*cursor].draw.value != 0) {
                held[*cursor] ^= 1;
                if (held[*cursor] != 0) {
                    sndPlayCasinoSe(0x5004);
                } else {
                    sndPlayCasinoSe(0x5005);
                }
            } else {
                sndPlaySe(0, 4);
            }
        }
        if (sysPadCheckTrigger(0x200) != 0) {
            pkrHandRank->index = -1;
            j_memset(pkrHandCards, 0, 5);
            *pkrAnimFlags = 0;
            for (i = 0; i < 5; i++) {
                if (held[i] == 0) {
                    *pkrAnimFlags = 0x33;
                    sndPlayCasinoSe(0x5001);
                    break;
                }
            }
            *pkrState = 4;
        }
        pkrCardsReversed = 1;
        break;
    }

    case 8: {
        pkrLoseBanner_t *banner = pkrLoseBanner;
        switch (banner->count) {
        case 0:
            banner->y += banner->speed;
            if (banner->y >= 57) {
                banner->y = 57;
                banner->holdTimer = 40;
                banner->count++;
            }
            break;
        case 1:
            if ((s16) --banner->holdTimer <= 0) {
                banner->speed = 16;
                banner->count++;
            }
            break;
        case 2:
            banner->x += banner->speed;
            if (banner->x >= 380) {
                banner->count++;
                banner->x = 380;
            }
            break;
        }
        if (banner->count == 3 || sysPadCheckTrigger(0xF300) != 0) {
            coins = pkrCoinWork;
            coins->bet = 0;
            pkrAnimateCounter(&coins->entries[1], 20);
            coins->win = 0;
            pkrAnimateCounter(&coins->entries[2], 20);
            pkrInitHand();
            pkrSetPrompt(0, 1);
            pkrSetSubPrompt(3, 4);
            pkrOpenIdleBanner();
            *pkrState = 0;
        }
        drawCmdCreateSprite(pkrTextures[0], 9, -1, 0.0f, 0.0f, 280.0f, 32.0f, banner->x + 100, banner->y);
        drawCmdCreateSprite(pkrTextures[0], 9, -1, 0.0f, 32.0f, 280.0f, 32.0f, 100 - banner->x, banner->y + 32);
        break;
    }

    case 6:
        if (sysPadCheckTrigger(0x1000) != 0) {
            s32 win;
            s32 rate;

            sndPlayCasinoSe(0x500E);
            coins = pkrCoinWork;
            coins->bet = coins->win;
            pkrAnimateCounter(&coins->entries[1], 60);
            rate = coins->win + coins->percent;
            if (rate > 99999999) {
                win = coins->win - (rate - 99999999);
                rate = coins->percent + win;
            }
            coins->percent = rate;
            pkrAnimateCounter(&coins->entries[3], 60);
            coins->win = 0;
            pkrAnimateCounter(&coins->entries[2], 60);
            pkrInitHand();
            if (pkrOddsWindow->flag != 0) {
                pkrOddsWindow->flag = 0;
            }
            pkrHelpText->alphaStep = 10;
            *pkrState = 2;
            pkrHelpText->targetAlpha = 0;
        }
        if (sysPadCheckTrigger(0x8000) != 0) {
            if (pkrOddsWindow->flag != 0) {
                pkrOddsWindow->flag = 0;
            }
            sndPlayCasinoSe(0x500D);
            *pkrState = 7;
        }
        break;

    case 2:
        pkrUpdateAnimation();
        if (*pkrAnimFlags == 0) {
            pkrCheckHand();
            if (pkrHandRank->index != -1) {
                if (pkrJoker->state == 0) {
                    sndPlayCasinoSe(0x5006);
                }
            }
            pkrSetSubPrompt(4, 2);
            *pkrState = 3;
        }
        break;

    case 4:
        pkrUpdateAnimation();
        if (*pkrAnimFlags == 0) {
            s16 rank;
            pkrCheckHand();
            rank = pkrHandRank->index;
            if (rank == -1) {
                pkrLoseBanner_t *banner = pkrLoseBanner;
                banner->holdTimer = 29;
                banner->count = 0;
                banner->valueB = 0;
                banner->x = 0;
                banner->y = -64;
                banner->speed = 4;
                sndPlayCasinoSe(0x500B);
                pkrHelpText->alphaStep = 10;
                pkrHelpText->layer = 12;
                pkrHelpText->targetAlpha = 60;
                *pkrState = 8;
            } else {
                s32 win = pkrPayouts[rank];
                pkrWinBanner_t *banner = pkrWinBanner;

                if (win == -1) {
                    win = pkrCoinWork->percent / 100;
                }
                banner->valueE = 0;
                banner->count = 0;
                banner->holdTimer = 0;
                if (rank == 0) {
                    if (pkrCoinWork->bet >= 10) {
                        coins = pkrCoinWork;
                        coins->percent = 1000000;
                        pkrAnimateCounter(&coins->entries[3], 180);
                    }
                }
                coins = pkrCoinWork;
                coins->win += win;
                pkrAnimateCounter(&coins->entries[2], 180);
                coins->bet = 0;
                pkrAnimateCounter(&coins->entries[1], 180);
                if (win < 100) {
                    sndPlayCasinoSe(0x5007);
                } else if (win < 1000) {
                    sndPlayCasinoSe(0x5008);
                } else if (win < 5000) {
                    sndPlayCasinoSe(0x5009);
                } else {
                    sndPlayCasinoSe(0x500A);
                }
                banner->y = -64;
                banner->speed = 4;
                banner->buf = 0;
                banner->x = 0;
                sndPlayCasinoSe(0x500F);
                pkrHelpText->alphaStep = 10;
                *pkrState = 5;
                pkrHelpText->layer = 15;
                pkrHelpText->targetAlpha = 60;
            }
        }
        pkrSetSubPrompt(5, 2);
        break;
    }
    goto pending;

finish:
    sysGameWork.delta = pkrCoinWork->counters;
    sysGameWork.jackpot = pkrCoinWork->percent;
}
#else
INCLUDE_ASM(pkrMainLoop);
#endif

INCLUDE_DATA(pkrRankWeights);
INCLUDE_DATA(pkrCardsReversed);
INCLUDE_DATA(pkrHandText);
INCLUDE_DATA(pkrTableLuck);
INCLUDE_DATA(D_08C4BFAC);
INCLUDE_DATA(pkrLuckLevel);
INCLUDE_DATA(pkrDeckNext);
INCLUDE_DATA(pkrCards);

#ifdef NON_MATCHING
/* register allocation, branch layout and scheduling (617 words differ) */
void pkrMain(void)
{
    u32 *file;
    u32 size;
    s32 i;
    s32 *texture;
    s16 table;
    s32 luck;
    const u8 *weights;
    u8 *rankTable;
    pkrOddsWindow_t *odds;
    pkrPrompts_t *prompts;
    pkrIdleBanner_t *banner;
    pkrHelpText_t *help;
    pkrCoinWork_t *coins;
    pkrDeckEntry_t *entry;
    pkrCardSlot_t *card;
    pkrJoker_t *joker;
    const u8 *held;
    s32 x;
    s16 suit, rank;
    u16 *rect;

    sysFlushStart();
    sysReopenPack();
    casResetScreen();
    casLoadTextures();
    pkrFreeTextureSlots(pkrTextures, pkrTextures + 6);
    fileLoadByIdWait(0x7D6, &file, &size, 0, 0x2BE10);
    for (i = 0, texture = pkrTextures; i != 6; i++, texture++) {
        s32 slot = drawFindFreePictureSlot();
        *texture = slot;
        drawLoadPictureFile(file, slot, i);
    }
    fileFreeBuf(file);
    pkrFreeTextureSlots(pkrCardTextures, pkrCardTextures + 4);
    fileLoadByIdWait(0x7D2, &file, &size, 0, 0x12B90);
    for (i = 0, texture = pkrCardTextures; i != 4; i++, texture++) {
        s32 slot = drawFindFreePictureSlot();
        *texture = slot;
        drawLoadPictureFile(file, slot, i);
    }
    fileFreeBuf(file);

    pkrMainValueH = sysMemZalloc(0x1000);
    pkrMainValueG = sysMemZalloc(0x1000);
    pkrDeck = sysMemZalloc(53 * sizeof(*pkrDeck));
    pkrCoinWork = sysMemZalloc(sizeof(*pkrCoinWork));
    pkrPrompts = sysMemZalloc(sizeof(*pkrPrompts));
    pkrSortedHand = sysMemZalloc(0x28);
    pkrHandCounts = sysMemZalloc(0xC);
    pkrHandRank = sysMemZalloc(2);
    pkrHandCards = sysMemZalloc(6);
    pkrPayouts = sysMemZalloc(0x28);
    pkrHeld = sysMemZalloc(6);
    pkrAnimFlags = sysMemZalloc(2);
    pkrRankTable = sysMemZalloc(0x100);
    pkrDealAnim = sysMemZalloc(8);
    pkrCardMove = sysMemZalloc(0x2C);
    pkrFlipIndex = sysMemZalloc(4);
    pkrCursor = sysMemZalloc(2);
    pkrMainValueF = sysMemZalloc(2);
    pkrWinBanner = sysMemZalloc(0xC4);
    pkrLoseBanner = sysMemZalloc(0x24);
    pkrIdleBanner = sysMemZalloc(0x18);
    pkrOddsWindow = sysMemZalloc(sizeof(*pkrOddsWindow));
    pkrMainValueE = sysMemZalloc(4);
    pkrJoker = sysMemZalloc(4);
    pkrScreenRect = sysMemZalloc(0xC);
    pkrHelpText = sysMemZalloc(8);
    casHelpInit(0, 8);
    sndLoadCasinoBank(0);
    sysFlushPendingFrames();
    sysCallbackRemove(pkrDraw);
    sysCallbackAdd(pkrDraw, 0);
    j_memset(pkrOddsWindow, 0, sizeof(*pkrOddsWindow));
    odds = pkrOddsWindow;
    odds->panelOpen = 0;
    odds->flag = 0;
    table = fldLocation.casTableNo;
    odds->xFixed = 0x680000;
    odds->y = 0x1100000;
    odds->targetX = 0x680000;
    odds->targetY = 0x1100000;
    odds->panelXFixed = 0x6C0000;
    odds->panelY = 0xB00000;
    odds->panelTargetX = 0x6C0000;
    odds->panelTargetY = 0xB00000;
    if (table <= 0) {
        table = 1;
        fldLocation.casTableNo = 1;
    } else if (table >= 11) {
        fldLocation.casTableNo = 10;
        table = fldLocation.casTableNo;
    }
    luck = pkrTableLuck[table - 1];
    if (table == 5) {
        if (sysGameWork.flags[0x1B] & 0x80000)
            luck = 7;
    }
    luck += (datGetMemberLuck(1) - 1) / 20;
    if (luck < 0)
        pkrLuckLevel = 0;
    else
        pkrLuckLevel = bngMin(luck, 7);
    weights = pkrRankWeights + pkrLuckLevel * 9;
    rankTable = pkrRankTable;
    for (i = 0; i != 9; weights++) {
        j_memset(rankTable, ++i, *weights);
        rankTable += *weights;
    }

    j_memset(pkrCoinWork, 0, sizeof(*pkrCoinWork));
    coins = pkrCoinWork;
    entry = pkrDeck;
    coins->entries[1].remain = 0;
    coins->entries[1].shown = 0;
    coins->entries[2].remain = 0;
    coins->entries[2].shown = 0;
    coins->entries[1].value = 0;
    coins->entries[2].value = 0;
    coins->entries[0].remain = 0;
    coins->entries[0].shown = sysGameWork.delta;
    coins->entries[0].value = sysGameWork.delta;
    coins->entries[3].remain = 0;
    coins->entries[3].value = sysGameWork.jackpot;
    coins->entries[3].shown = sysGameWork.jackpot;
    for (suit = 1; suit != 5; suit++, entry += 13) {
        pkrDeckEntry_t *next = entry;
        for (rank = 1; rank != 14; rank++, next++) {
            next->suit = suit;
            next->rank = rank;
        }
    }
    entry->rank = 9;
    entry->suit = 0;
    j_memset(pkrHeld, 0, 5);
    pkrShuffleDeck(0);

    prompts = pkrPrompts;
    banner = pkrIdleBanner;
    odds = pkrOddsWindow;
    banner->x = -0x5A0000;
    prompts->prompt = 0;
    prompts->state = 3;
    prompts->promptArg = 1;
    prompts->nextPromptId = -1;
    prompts->nextPromptArg = -1;
    prompts->subPromptArg = 2;
    prompts->subNextPromptArg = -1;
    prompts->subNextPrompt = -1;
    prompts->subSet = 0;
    prompts->flag = 0;
    banner->speed = 0xC0000;
    banner->pulseFalling = 0;
    banner->show = 1;
    banner->requestedMode = 0;
    banner->flag = 0;
    banner->mode = 0;
    banner->scroll = 0;
    banner->pulse = 0;
    if (odds->panelOpen == 0)
        odds->panelOpen = 1;
    help = pkrHelpText;
    help->alphaStep = 10;
    odds->panelTargetY = 0xB00000;
    help->layer = 17;
    help->targetAlpha = 60;
    *pkrAnimFlags = 0;
    *pkrCursor = 0;
    *pkrMainValueF = 16;
    pkrHandRank->index = -1;
    j_memset(pkrHandCards, 0, 5);
    j_memset(pkrPayouts, 0, 0x28);
    *pkrAnimFlags = 0x30;
    card = pkrCards;
    joker = pkrJoker;
    held = pkrHeld;
    joker->state = 0;
    entry = pkrDeckNext;
    for (i = 5, x = 0x1E00000; i != 0; i--, x += 0x100000, card++, entry++, held++) {
        if (*held == 0) {
            u16 cardSuit = entry->suit;
            card->draw.xFixed = x;
            card->draw.value = cardSuit;
            card->draw.yFixed = 0xA70000;
            card->draw.valueE = 0;
            card->draw.valueB = entry->rank;
            card->draw.valueD = 0x800;
            card->valueF = 0;
            if (cardSuit == 0) {
                joker->slot = i;
                joker->state = 1;
            }
        }
    }
    rect = pkrScreenRect;
    help = pkrHelpText;
    entry = pkrDeck;
    rect[0] = 0;
    rect[1] = -1;
    rect[2] = 320;
    rect[3] = 240;
    rect[4] = 320;
    rect[5] = 240;
    help->layer = 17;
    help->alphaStep = 60;
    help->alpha = 0;
    help->targetAlpha = 60;
    pkrFrameCount = 0;
    pkrDeckNext = entry;
    *pkrState = 0;
    drawFadeInBlack(64);
    drawFadeWait();
    pkrMainLoop();
    drawFadeOutBlack(64);
    drawFadeWait();
    casHelpFree();
    sysCallbackRemove(pkrDraw);
    for (i = 0x5000; i != 0x5010; i++)
        sndStopCasinoSe(i);
    sndFreeFieldBank();

    sysMemFree(pkrMainValueH);
    sysMemFree(pkrMainValueG);
    sysMemFree(pkrDeck);
    sysMemFree(pkrCoinWork);
    sysMemFree(pkrPrompts);
    sysMemFree(pkrSortedHand);
    sysMemFree(pkrHandCounts);
    sysMemFree(pkrHandRank);
    sysMemFree(pkrHandCards);
    sysMemFree(pkrPayouts);
    sysMemFree(pkrHeld);
    sysMemFree(pkrAnimFlags);
    sysMemFree(pkrRankTable);
    sysMemFree(pkrDealAnim);
    sysMemFree(pkrCardMove);
    sysMemFree(pkrFlipIndex);
    sysMemFree(pkrCursor);
    sysMemFree(pkrMainValueF);
    sysMemFree(pkrWinBanner);
    sysMemFree(pkrLoseBanner);
    sysMemFree(pkrIdleBanner);
    sysMemFree(pkrOddsWindow);
    sysMemFree(pkrMainValueE);
    sysMemFree(pkrJoker);
    sysMemFree(pkrScreenRect);
    sysMemFree(pkrHelpText);
    casFreeTextures();
    pkrFreeTextureSlots(pkrTextures, pkrTextures + 6);
    pkrFreeTextureSlots(pkrCardTextures, pkrCardTextures + 4);
}
#else
INCLUDE_ASM(pkrMain);
#endif

INCLUDE_DATA(pkrPipPositions);
INCLUDE_DATA(pkrPipLayout);
INCLUDE_DATA(pkrAcePipLayout);
INCLUDE_DATA(lit_F64_08c12464);
INCLUDE_DATA(lit_F96_08c12468);
INCLUDE_DATA(lit_F32_08c1246c);
INCLUDE_DATA(lit_F10_08c12470);
INCLUDE_DATA(lit_F72_08c12474);
INCLUDE_DATA(lit_F104_08c12478);

#ifdef NON_MATCHING
/* Register allocation and merged render paths (1794 words differ; 1801/1892 words) */
void pkrDrawCard(pkrDrawCardWork_t *card, u32 layer, u8 second, u8 third, s32 decorate)
{
    pkrCardSprite_t sprites[] = {
        {pkrCardTextures[0], 64, 0, 64, 96},
        {pkrCardTextures[0], 0, 0, 64, 96},
        {pkrCardTextures[1], 64, 40, 8, 8},
        {pkrCardTextures[1], 72, 40, 8, 8},
        {pkrCardTextures[1], 80, 40, 8, 8},
        {pkrCardTextures[1], 88, 40, 8, 8},
        {pkrCardTextures[1], 0, 0, 8, 16},
        {pkrCardTextures[1], 0, 16, 8, 16},
        {pkrCardTextures[1], 0, 32, 16, 16},
        {pkrCardTextures[1], 16, 32, 16, 16},
        {pkrCardTextures[1], 32, 32, 16, 16},
        {pkrCardTextures[1], 48, 32, 16, 16},
        {pkrCardTextures[1], 120, 0, 48, 56},
        {pkrCardTextures[2], 0, 0, 48, 80},
        {pkrCardTextures[2], 96, 0, 48, 80},
        {pkrCardTextures[2], 48, 0, 48, 80},
        {pkrCardTextures[2], 144, 0, 48, 80},
        {pkrCardTextures[3], 0, 0, 64, 96},
        {pkrCardTextures[1], 0, 48, 7, 15},
    };
    s32 x = card->w;
    s32 y = card->valueC;
    s32 plain;
    s32 onlySecond, onlyThird, both, neither;
    s32 label, frameLeft;
    u32 frameRight;
    s32 shaded;
    f32 left, top;
    pkrCardSprite_t sprite;

    if ((u16)(x + 64) >= 545 || y < -96)
        return;
    if (y >= 273)
        return;

    if (card->valueD != 0) {
        drawCmdCreateSprite(sprites[1].texture, layer, -1, 0.0f, 0.0f, 64.0f, 96.0f, x, y);
        return;
    }

    left = x;
    top = y;
    drawCmdCreateSprite(sprites[0].texture, layer, -1, 64.0f, 0.0f, 64.0f, 96.0f, left, top);
    if (pkrState[0] != 3)
        decorate = 0;
    if (card->value != 0) {
        s32 value = card->value;
        s32 rank = card->valueB;
        f32 u, v, width, height, markerX, mirroredX;
        s32 texture;
        if (rank < 11) {
            const s32 *pips = pkrPipLayout[rank];
            s32 index = value + 7;
            if (card->valueAndRank == 0x10001) {
                pips = pkrAcePipLayout;
                index = 12;
            }
            if (rank > 0) {
                s32 i = 0;
                sprite = sprites[index];
                do {
                    s32 pip = *pips;
                    const pkrPipPosition_t *pos = &pkrPipPositions[pip];
                    if (pip != 0) {
                        if (!pos->flipped) {
                            drawCmdCreateSprite(sprite.texture, layer, -1, sprite.u, sprite.v,
                                                sprite.width, sprite.height, x + pos->x, y + pos->y);
                        } else {
                            drawFreeAllPicturesProcB(sprite.texture, layer, -1U, 1, x + pos->x, y + pos->y,
                                                    sprite.width, sprite.height, sprite.u, sprite.v);
                        }
                    }
                    ++i;
                    ++pips;
                } while (i < card->valueB);
                value = card->value;
            }
        } else {
            sprite = sprites[value + 12];
            drawCmdCreateSprite(sprite.texture, layer, -1, sprite.u, sprite.v + rank * 80 - 880,
                                sprite.width, sprite.height, x + 8, y + 8);
            value = card->value;
        }

        sprite = sprites[value + 1];
        height = sprite.height;
        width = sprite.width;
        markerX = x - 1;
        u = sprite.u;
        v = sprite.v;
        texture = sprite.texture;
        drawCmdCreateSprite(texture, layer, -1, u, v, width, height, markerX, y + 17);
        mirroredX = x + 57;
        drawFreeAllPicturesProcB(texture, layer, -1U, 3, mirroredX, y + 71, width, height, u, v);

        sprite = sprites[((card->value - 1) >> 1) + 6];
        height = sprite.height;
        width = sprite.width;
        v = sprite.v;
        texture = sprite.texture;
        drawCmdCreateSprite(texture, layer, -1, sprite.u + card->valueB * 8 - 8, v, width, height, markerX, top);
        drawFreeAllPicturesProcB(texture, layer, -1U, 3, mirroredX, y + 80,
                                width, height, sprite.u + card->valueB * 8 - 8, v);

        onlyThird = third & (second == 0);
        plain = decorate == 0;
        if (plain & onlyThird) {
            pkrDrawCardRows(layer, x, y, 0x3D23260E, 0x3D43481A);
            frameLeft = 0x9B0000FF;
            frameRight = 0x9BFF009C;
            goto drawFrame;
        }
        onlySecond = (third == 0) & second;
        both = third & second;
        if (plain & onlySecond) {
            pkrDrawCardFrame(layer, x, y, 0x66000000, 0x66000000, 0);
            drawCmdCreateSprite(pkrTextures[3], layer, -1, 0.0f, 0.0f, 64.0f, 96.0f, left, top);
            pkrDrawMark(layer, x, y);
            return;
        }
        if (plain & both) {
            pkrDrawCardRows(layer, x, y, 0x3D23260E, 0x3D43481A);
            frameLeft = 0x9B0000FF;
            frameRight = 0x9BFF009C;
            shaded = 1;
            goto frameAndMark;
        }
        neither = (third | second) == 0;
        if (decorate & neither) {
            pkrDrawCardRows(layer, x, y, 0x3F23260E, 0x3F43481A);
            pkrDrawCardFrame(layer, x, y, 0x192B35E5, 0x191FF2FF, 0);
            pkrDrawCardFrame(layer, x, y, 0xC42B35E5, 0xC41FF2FF, 1);
            pkrDrawCardLabel(pkrHeldTexture, layer, x, y);
            return;
        }
        if (decorate & onlyThird) {
            pkrDrawCardRows(layer, x, y, 0x3D23260E, 0x3D43481A);
            pkrDrawCardFrame(layer, x, y, 0x330000FF, 0x33FF009C, 0);
            pkrDrawCardFrame(layer, x, y, 0xB22B35E5, 0xB21FF2FF, 1);
            pkrDrawCardLabel(pkrScoreTexture, layer, x, y);
            return;
        }
        if (decorate & onlySecond) {
            pkrDrawCardRows(layer, x, y, 0x3F23260E, 0x3F43481A);
            pkrDrawCardFrame(layer, x, y, 0x192B35E5, 0x191FF2FF, 0);
            pkrDrawCardFrame(layer, x, y, 0xC42B35E5, 0xC41FF2FF, 1);
            pkrDrawCardFrame(layer, x, y, 0, 0, 0);
            drawCmdCreateSprite(pkrTextures[3], layer, -1, 0.0f, 0.0f, 64.0f, 96.0f, left, top);
            pkrDrawMark(layer, x, y);
            label = pkrTextures[2];
            goto finishLabel;
        }
        if (decorate & both) {
            pkrDrawCardRows(layer, x, y, 0x3D23260E, 0x3D43481A);
            pkrDrawCardFrame(layer, x, y, 0x330000FF, 0x33FF009C, 0);
            pkrDrawCardFrame(layer, x, y, 0xB22B35E5, 0xB21FF2FF, 1);
            pkrDrawCardFrame(layer, x, y, 0, 0, 0);
            drawCmdCreateSprite(pkrTextures[3], layer, -1, 0.0f, 0.0f, 64.0f, 96.0f, left, top);
            pkrDrawMark(layer, x, y);
            label = pkrTextures[4];
            goto finishLabel;
        }
        return;
    }

    sprite = sprites[17];
    drawCmdCreateSprite(sprite.texture, layer, -1, sprite.u, sprite.v, sprite.width, sprite.height, left, top);
    sprite = sprites[18];
    drawCmdCreateSprite(sprite.texture, layer, -1, sprite.u + card->valueB * 7, sprite.v,
                        sprite.width, sprite.height, x + 49, y + 66);

    onlyThird = third & (second == 0);
    plain = decorate == 0;
    if (plain & onlyThird) {
        pkrDrawCardRows(layer, x, y, 0x3D23260E, 0x3D43481A);
        frameLeft = 0x4C0000FF;
        frameRight = 0x4CFF009C;
        goto drawFrame;
    }
    onlySecond = (third == 0) & second;
    if (plain & onlySecond) {
        frameLeft = 0x99000000;
        frameRight = 0x2D000000;
        shaded = 0;
        goto frameAndMark;
    }
    both = third & second;
    if (plain & both) {
        pkrDrawCardRows(layer, x, y, 0x3D23260E, 0x3D43481A);
        pkrDrawCardFrame(layer, x, y, 0x330000FF, 0x33FF009C, 1);
        pkrDrawCardFrame(layer, x, y, 0, 0, 0);
        drawCmdCreateSprite(pkrTextures[3], layer, -1, 0.0f, 0.0f, 64.0f, 96.0f, left, top);
        pkrDrawMark(layer, x, y);
        return;
    }
    neither = (third | second) == 0;
    if (decorate & neither) {
        pkrDrawCardRows(layer, x, y, 0x3F23260E, 0x3F43481A);
        pkrDrawCardFrame(layer, x, y, 0x192B35E5, 0x191FF2FF, 0);
        pkrDrawCardFrame(layer, x, y, 0xC42B35E5, 0xC41FF2FF, 1);
        pkrDrawCardLabel(pkrHeldTexture, layer, x, y);
        return;
    }
    if (decorate & onlyThird) {
        pkrDrawCardRows(layer, x, y, 0x3D23260E, 0x3D43481A);
        pkrDrawCardFrame(layer, x, y, 0x330000FF, 0x33FF009C, 0);
        pkrDrawCardFrame(layer, x, y, 0xB22B35E5, 0xB21FF2FF, 1);
        pkrDrawCardLabel(pkrScoreTexture, layer, x, y);
        return;
    }
    if (decorate & onlySecond) {
        pkrDrawCardRows(layer, x, y, 0x3F23260E, 0x3F43481A);
        pkrDrawCardFrame(layer, x, y, 0x7F2B35E5, 0x7F1FF2FF, 1);
        pkrDrawCardFrame(layer, x, y, 0, 0, 0);
        drawCmdCreateSprite(pkrTextures[3], layer, -1, 0.0f, 0.0f, 64.0f, 96.0f, left, top);
        pkrDrawMark(layer, x, y);
        label = pkrTextures[2];
        goto finishLabel;
    }
    if (decorate & both) {
        pkrDrawCardRows(layer, x, y, 0x3D23260E, 0x3D43481A);
        pkrDrawCardFrame(layer, x, y, 0x4C0000FF, 0x4CFF009C, 1);
        pkrDrawCardFrame(layer, x, y, 0x662B35E5, 0x661FF2FF, 1);
        pkrDrawCardFrame(layer, x, y, 0, 0, 0);
        drawCmdCreateSprite(pkrTextures[3], layer, -1, 0.0f, 0.0f, 64.0f, 96.0f, left, top);
        pkrDrawMark(layer, x, y);
        label = pkrTextures[4];
        goto finishLabel;
    }
    return;

frameAndMark:
    pkrDrawCardFrame(layer, x, y, frameLeft, frameRight, shaded);
    pkrDrawCardFrame(layer, x, y, 0, 0, 0);
    drawCmdCreateSprite(pkrTextures[3], layer, -1, 0.0f, 0.0f, 64.0f, 96.0f, left, top);
    pkrDrawMark(layer, x, y);
    return;

drawFrame:
    pkrDrawCardFrame(layer, x, y, frameLeft, frameRight, 1);
    return;

finishLabel:
    pkrDrawCardLabel(label, layer, x, y);
}
#else
INCLUDE_ASM(pkrDrawCard);
#endif

INCLUDE_DATA(pkrOddsLabels);
INCLUDE_DATA(pkrPromptTable);
INCLUDE_DATA(lit_InitDraw_08bfd7c0);
INCLUDE_DATA(lit_InitDraw_08bfd7e0);
INCLUDE_DATA(pkrDrawBuf);
INCLUDE_DATA(pkrState);
INCLUDE_DATA(pkrFrameCount);
INCLUDE_DATA(pkrHelpText);
INCLUDE_DATA(pkrScreenRect);
INCLUDE_DATA(pkrJoker);
INCLUDE_DATA(pkrMainValueE);
INCLUDE_DATA(pkrOddsWindow);
INCLUDE_DATA(pkrIdleBanner);
INCLUDE_DATA(pkrLoseBanner);
INCLUDE_DATA(pkrWinBanner);
INCLUDE_DATA(pkrMainValueF);
INCLUDE_DATA(pkrCursor);
INCLUDE_DATA(pkrFlipIndex);
INCLUDE_DATA(pkrCardMove);
INCLUDE_DATA(pkrDealAnim);
INCLUDE_DATA(pkrRankTable);
INCLUDE_DATA(pkrAnimFlags);
INCLUDE_DATA(pkrHeld);
INCLUDE_DATA(pkrPayouts);
INCLUDE_DATA(pkrHandCards);
INCLUDE_DATA(pkrHandRank);
INCLUDE_DATA(pkrHandCounts);
INCLUDE_DATA(pkrSortedHand);
INCLUDE_DATA(pkrPrompts);
INCLUDE_DATA(pkrCoinWork);
INCLUDE_DATA(pkrDeck);
INCLUDE_DATA(pkrMainValueG);
INCLUDE_DATA(pkrMainValueH);
INCLUDE_DATA(pkrCardTextures);
INCLUDE_DATA(D_08CECAFC);
INCLUDE_DATA(pkrTextures);
INCLUDE_DATA(D_08CECB0C);
INCLUDE_DATA(pkrHeldTexture);
INCLUDE_DATA(D_08CECB14);
INCLUDE_DATA(pkrScoreTexture);
INCLUDE_DATA(pkrTableTexture);
INCLUDE_DATA(lit_F168_08c1247c);
INCLUDE_DATA(lit_F40_08c12480);
INCLUDE_DATA(lit_F156_08c12484);
INCLUDE_DATA(lit_F280_08c12488);
INCLUDE_DATA(lit_F8_08c1248c);
INCLUDE_DATA(lit_F48_08c12490);
INCLUDE_DATA(lit_F24_08c12494);
INCLUDE_DATA(lit_F16_08c12498);
INCLUDE_DATA(lit_F176_08c1249c);
INCLUDE_DATA(lit_F32_08c124a0);
INCLUDE_DATA(lit_F80_08c124a4);
INCLUDE_DATA(lit_F64_08c124a8);
INCLUDE_DATA(lit_F144_08c124ac);
INCLUDE_DATA(lit_F224_08c124b0);
INCLUDE_DATA(lit_F128_08c124b4);
INCLUDE_DATA(lit_F96_08c124b8);
INCLUDE_DATA(lit_F56_08c124bc);
INCLUDE_DATA(lit_F211_08c124c0);
INCLUDE_DATA(lit_F142_08c124c4);
INCLUDE_DATA(lit_F480_08c124c8);
INCLUDE_DATA(lit_F272_08c124cc);
INCLUDE_DATA(lit_F97_08c124d0);
INCLUDE_DATA(lit_F268_08c124d4);
INCLUDE_DATA(lit_F22_08c124d8);
INCLUDE_DATA(lit_F104_08c124dc);
INCLUDE_DATA(lit_F15_08c124e0);
INCLUDE_DATA(lit_F14_08c124e4);
INCLUDE_DATA(lit_F302_08c124e8);
INCLUDE_DATA(lit_F9_08c124ec);
INCLUDE_DATA(lit_F264_08c124f0);
INCLUDE_DATA(lit_F108_08c124f4);
INCLUDE_DATA(lit_F18_08c124f8);
INCLUDE_DATA(lit_F152_08c124fc);
INCLUDE_DATA(lit_F139_08c12500);

#ifdef NON_MATCHING
/* same-unit texture call CSE, scheduling and literal tables (1202 words differ; 1205/1196 words) */
void pkrDraw(void)
{
    pkrIdleBanner_t *idle = pkrIdleBanner;
    pkrOddsWindow_t *window = pkrOddsWindow;
    s32 bannerTexture = casGetTexture(9);
    pkrPrompts_t *prompts;
    const u32 *mainButtons, *subButtons;
    s32 frame, wideFrame, title;
    s32 shown, i, x, y;
    s32 *payouts;
    pkrHandRank_t *rank;
    pkrCardSlot_t *cards;
    u8 *handCards, *held;
    s32 direction, cursor;
    pkrHelpText_t *help;
    s16 alpha, target;

    if (idle->show != 0) {
        s32 bannerY = -20;
        s32 panelY, panelTarget;
        s16 top, bottom;
        s32 panelX, frameTexture, icon0, icon1, text0, text1, text2, text3, text4;
        u16 left, right;
        f32 frameX, iconX, textX, valueX, textY;

        if (idle->requestedMode == 1) {
            bannerY = idle->x >> 16;
        } else if (idle->requestedMode == 2) {
            window->panelTargetY = 272 << 16;
            idle->speed += 0x8000;
            idle->x -= idle->speed;
            bannerY = idle->x >> 16;
            if (idle->x <= -80 * 65536) {
                idle->show = 0;
                if (pkrOddsWindow->panelOpen != 0)
                    pkrOddsWindow->panelOpen = 0;
            }
        } else if (idle->requestedMode == 0) {
            idle->speed -= 0x8000;
            idle->x += idle->speed;
            bannerY = idle->x >> 16;
            if (idle->speed <= 0)
                idle->requestedMode = 1;
        }
        drawCmdCreateSprite(bannerTexture, 9, -1, 0.0f, 0.0f, 168.0f, 40.0f, 156.0f, bannerY);

        panelY = window->panelY;
        panelTarget = window->panelTargetY;
        if (panelY < panelTarget) {
            panelY += idle->speed;
            window->panelY = panelY;
            if (panelY >= panelTarget) {
                panelY = panelTarget;
                window->panelY = panelY;
            }
        } else if (panelY > panelTarget) {
            panelY -= idle->speed;
            window->panelY = panelY;
            if (panelY <= panelTarget) {
                panelY = panelTarget;
                window->panelY = panelY;
            }
        }
        y = panelY >> 16;
        panelX = window->panelX;
        frameTexture = casGetTexture(11);
        icon0 = casGetTexture(6);
        icon1 = casGetTexture(6);
        text0 = casGetTexture(1);
        text1 = casGetTexture(1);
        text2 = casGetTexture(1);
        text3 = casGetTexture(1);
        text4 = casGetTexture(1);
        s32 colors[] = { 0x7F404040, 0x66C56C07, 0x66DDC207, 0xFFFFFFFF,
                         0xFF30DE02, 0xFFD0FD00, 0xFF33DF02, 0xFFCDFC00 };
        left = panelX;
        right = panelX + 4;
        frameX = panelX;
        menuDrawRect(11, panelX + 6, y + 6, 261, 49, colors[1], colors[1], colors[2], colors[2]);
        drawCmdCreateSprite(frameTexture, 11, colors[3], 0.0f, 0.0f, 280.0f, 8.0f, frameX, y);
        drawFreeAllPicturesProcB(frameTexture, 11, colors[3], 1, frameX, y + 53, 280.0f, 8.0f, 0.0f, 0.0f);
        top = y + 8;
        bottom = y + 53;
        for (i = 4; i != 6; i++) {
            s32 color = colors[i];
            menuDrawLine(11, left, top, left, bottom, color, color);
            menuDrawLine(11, left + 1, top, left + 1, bottom, color, color);
            color = colors[i + 2];
            menuDrawLine(11, right, top, right, bottom, color, color);
            menuDrawLine(11, right + 1, top, right + 1, bottom, color, color);
            right += 263;
            left += 271;
        }
        iconX = panelX + 34;
        drawCmdCreateSprite(icon0, 11, colors[3], 48.0f, 0.0f, 24.0f, 24.0f, iconX, y + 7);
        drawCmdCreateSprite(icon1, 11, colors[3], 0.0f, 0.0f, 24.0f, 24.0f, iconX, y + 28);
        textX = panelX + 63;
        textY = y + 10;
        drawCmdCreateSprite(text0, 11, colors[3], 0.0f, 0.0f, 48.0f, 16.0f, textX, textY);
        drawCmdCreateSprite(text1, 11, colors[3], 176.0f, 0.0f, 32.0f, 16.0f, panelX + 119, textY);
        valueX = panelX + 159;
        drawCmdCreateSprite(text3, 11, colors[3], 48.0f, 0.0f, 80.0f, 16.0f, valueX, textY);
        textY = y + 34;
        drawCmdCreateSprite(text0, 11, colors[3], 0.0f, 0.0f, 48.0f, 16.0f, textX, textY);
        drawCmdCreateSprite(text2, 11, colors[3], 176.0f, 0.0f, 16.0f, 16.0f, panelX + 135, textY);
        drawCmdCreateSprite(text4, 11, colors[3], 48.0f, 0.0f, 64.0f, 16.0f, valueX, textY);
    }

    if ((u32)pkrState[0] < 2 || idle->pulse != 0) {
        s16 pulse;
        s16 scroll;
        s32 flag;
        s32 texture, detail0, detail1;
        u32 color;
        if (pkrState[0] == 2) {
            pulse = (s16)idle->pulse - 4;
            idle->pulse = pulse;
            if (pulse < 0) {
                pulse = 0;
                idle->pulse = 0;
            }
        } else {
            pulse = idle->pulse + (idle->pulseFalling ? -4 : 4);
            idle->pulse = pulse;
            if (idle->pulseFalling != 0) {
                if (pulse < 40) {
                    pulse = 40;
                    idle->pulse = 40;
                    idle->pulseFalling = 0;
                }
            } else if (pulse >= 100) {
                pulse = 100;
                idle->pulseFalling = 1;
                idle->pulse = 100;
            }
        }
        if (pkrState[0] != 1 && pkrState[0] != 9) {
            if (pkrCoinWork->entries[1].value == 0)
                idle->flag = 0;
            else if (pkrCoinWork->entries[1].value == 1)
                idle->flag = 1;
        }
        flag = idle->flag;
        idle = pkrIdleBanner;
        texture = casGetTexture(7);
        detail0 = casGetTexture(7);
        detail1 = casGetTexture(7);
        idle->mode = flag == 0 ? 2 : 1;
        color = ((u32)(pulse * 255 / 100) << 24) | 0xFFFFFF;
        if (pkrState[0] == 2)
            idle->mode = 0;
        scroll = idle->scroll;
        if (idle->mode == 1) {
            scroll -= 4;
            idle->scroll = scroll;
            if (scroll < -14) {
                scroll = -14;
                idle->scroll = scroll;
                idle->mode = 0;
            }
        } else if (idle->mode == 2) {
            scroll += 4;
            idle->scroll = scroll;
            if (scroll > 0) {
                scroll = 0;
                idle->scroll = 0;
                idle->mode = 0;
            }
        }
        drawCmdCreateSprite(texture, 9, color, 0.0f, 0.0f, 144.0f, 24.0f, 168.0f, scroll + 128);
        if (flag != 0 && idle->mode == 0) {
            drawCmdCreateSprite(detail0, 9, color, 0.0f, 24.0f, 32.0f, 24.0f, 224.0f, 128.0f);
            drawCmdCreateSprite(detail1, 9, color, 96.0f, 24.0f, 56.0f, 24.0f, 211.0f, 142.0f);
        }
    }

    prompts = pkrPrompts;
    prompts->flag = 0;
    if (prompts->nextPromptId != -1 && prompts->nextPromptId != prompts->prompt) {
        prompts->prompt = prompts->nextPromptId;
        prompts->promptArg = prompts->nextPromptArg;
        prompts->nextPromptId = -1;
    }
    mainButtons = pkrPromptTable[prompts->prompt];
    if (prompts->subNextPrompt != -1 && prompts->subNextPrompt != prompts->state) {
        prompts->state = prompts->subNextPrompt;
        prompts->subNextPrompt = -1;
        prompts->subPromptArg = prompts->subNextPromptArg;
    }
    subButtons = pkrPromptTable[prompts->state];
    casDrawButtonPrompts(mainButtons[0], subButtons[0], mainButtons[1], subButtons[1]);
    drawCmdCreateSprite(pkrTableTexture, 21, -1, 0.0f, 0.0f, 480.0f, 272.0f, 0.0f, 0.0f);
    casDrawBetBox(pkrCoinWork->entries[1].value, 8, 97);
    casDrawCountBox(pkrCoinWork->entries[0].value, 8, 35);
    shown = pkrMin(pkrCoinWork->entries[2].shown, 999999);
    frame = casGetTexture(10);
    wideFrame = casGetTexture(10);
    title = casGetTexture(0);
    /* The wider frame is selected against a value one above the display cap. */
    if (shown == 1000000) {
        menuDrawRect(13, 11, 129, 89, 27, 0xCC000000, 0xCC000000, 0xCC000000, 0xCC000000);
        menuDrawRect(13, 11, 129, 89, 8, 0xFF686868, 0xFF686868, 0x5C000000, 0x5C000000);
        drawCmdCreateSprite(wideFrame, 13, -1, 96.0f, 32.0f, 80.0f, 32.0f, 8.0f, 128.0f);
        pkrDrawDigits(shown, 87, 139, 13);
    } else {
        menuDrawRect(13, 11, 129, 71, 27, 0xCC000000, 0xCC000000, 0xCC000000, 0xCC000000);
        menuDrawRect(13, 11, 129, 71, 8, 0xFF686868, 0xFF686868, 0x5C000000, 0x5C000000);
        drawCmdCreateSprite(frame, 13, -1, 96.0f, 0.0f, 80.0f, 32.0f, 8.0f, 128.0f);
        pkrDrawDigits(shown, 69, 139, 13);
    }
    drawCmdCreateSprite(title, 13, -1, 144.0f, 0.0f, 32.0f, 8.0f, 16.0f, 128.0f);
    casDrawRateBox(pkrCoinWork->entries[3].value, 8, 66);

    payouts = pkrPayouts;
    rank = pkrHandRank;
    s32 oddsColors[] = { 0xFF050505, 0xFF212121, 0x8CE3CD33, 0x8CCF8633,
                         0x001F1F1F, 0xFF1F1F1F, 0xFF2018E0, 0x002018E0 };
    for (i = 81; i != 260; i++) {
        s32 color = oddsColors[i & 1];
        menuDrawLine(18, i + 108, 22, i + 108, 151, color, color);
    }
    menuDrawRect(18, 113, 22, 173, 130, oddsColors[2], oddsColors[2], oddsColors[3], oddsColors[3]);
    menuDrawRect(18, 113, 22, 173, 130, oddsColors[4], oddsColors[4], oddsColors[5], oddsColors[5]);
    if (rank->index != -1 && (pkrState[0] != 3 || (pkrFrameCount & 0x20))) {
        s32 row = rank->index * 13;
        menuDrawRect(18, 112, row + 21, 256, 14, oddsColors[6], oddsColors[6], oddsColors[7], oddsColors[7]);
        drawCmdCreateSprite(casGetTexture(5), 15, -1, 0.0f, 97.0f, 268.0f, 22.0f, 104.0f, (s16)(row + 18) - 1);
    }
    {
        const pkrOddsLabels_t (*labels)[16] = pkrOddsLabels;
        for (y = 20; y != 150; y += 13, labels++, payouts++) {
            const pkrOddsLabels_t *glyph = *labels;
            for (x = 118; x != 278; x += 10, glyph++) {
                s32 index = glyph->anim;
                if (index != 0) {
                    f32 v = 0.0f;
                    s32 u = index * 14 - 14;
                    if (index >= 27) {
                        u = index * 14 - 378;
                        v = 15.0f;
                    }
                    drawCmdCreateSprite(casGetTexture(2), 18, -1, u, v, 14.0f, 14.0f, x, y + 2);
                }
            }
            if (*payouts == -1) {
                drawCmdCreateSprite(casGetTexture(3), 16, -1, 24.0f, 16.0f, 64.0f, 16.0f, 302.0f, y);
            } else {
                char *digits = sysSplitDigits(*payouts);
                s32 digitX = 284;
                s32 started = 0;
                for (i = 8; i >= 0; i--, digitX += 9) {
                    if (started || digits[i] != 0 || i == 0) {
                        s32 digitTexture = casGetTexture(3);
                        drawCmdCreateSprite(digitTexture, 16, -1, (u8)digits[i] * 8 + 88,
                                            16.0f, 8.0f, 9.0f, digitX, y + 4);
                        started = 1;
                    }
                }
            }
        }
    }
    drawCmdCreateSprite(casGetTexture(12), 16, -1, 0.0f, 128.0f, 264.0f, 24.0f, 108.0f, 18.0f);
    for (y = 35; y != 139; y += 13)
        drawCmdCreateSprite(casGetTexture(12), 16, -1, 0.0f, 152.0f, 264.0f, 24.0f, 108.0f, y);
    drawCmdCreateSprite(casGetTexture(12), 16, -1, 0.0f, 176.0f, 264.0f, 16.0f, 108.0f, 139.0f);

    if (pkrCardsReversed != 0) {
        cards = &pkrCards[4];
        handCards = pkrHandCards + 4;
        direction = -1;
    } else {
        cards = pkrCards;
        handCards = pkrHandCards;
        direction = 1;
    }
    if (pkrCardsReversed != 0) {
        cursor = 4 - *pkrCursor;
        held = pkrHeld + 4;
    } else {
        cursor = *pkrCursor;
        held = pkrHeld;
    }
    for (i = 0; ; cards += direction, handCards += direction, held += direction) {
        u8 flag = *handCards;
        if (flag != 0 && pkrState[0] == 5 && pkrWinBanner->count < 2)
            pkrDrawCard(&cards->draw, 14, *held, flag, i == cursor);
        else
            pkrDrawCard(&cards->draw, 20, *held, flag, i == cursor);
        if (++i == 5)
            break;
    }

    help = pkrHelpText;
    alpha = help->alpha;
    target = help->targetAlpha;
    if (alpha < target) {
        alpha += help->alphaStep;
        help->alpha = alpha;
        if (alpha >= target) {
            alpha = target;
            help->alpha = alpha;
        }
    } else if (alpha > target) {
        alpha -= help->alphaStep;
        help->alpha = alpha;
        if (alpha <= target) {
            alpha = target;
            help->alpha = alpha;
        }
    }
    if (alpha > 0) {
        u32 color = (u32)(alpha * 255 / 100) << 24;
        menuDrawRect((s16)help->layer, 0, 0, 480, 272, color, color, color, color);
    }
    if (pkrState[0] == 0 || pkrState[0] == 9)
        casDrawWipe();
}
#else
INCLUDE_ASM(pkrDraw);
#endif
