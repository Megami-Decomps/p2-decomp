#include "common.h"
#include "battle/btlBgTable22.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "debug/dbgMenu.h"
#include "debug/dbgModelMenu.h"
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

typedef struct bngTileSprite_tag {
    s32 texture;
    s32 u;
    s32 v;
    s32 width;
    s32 height;
} bngTileSprite_t;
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

INCLUDE_DATA_CST4();

/* First X coordinate in the table addressed from bngBingoTextY. */
INCLUDE_DATA(D_08C4BA2C);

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
/* 578 real diffs: register allocation, scheduling, and branch layout; seven data relocation diffs */
void bngDrawCards(void)
{
    bngCardPoint_t positions[4] = { {111, 9}, {111, 147}, {266, 9}, {266, 147} };
    s32 textures[4] = { bngTextures[5], bngTextures[6], bngTextures[7], bngTextures[8] };
    s32 showPayout[4] = { 0, 0, 0, 0 };
    bngCardCenter_t centers[4] __attribute__((aligned(4))) = { {153, 66}, {153, 204}, {308, 66}, {308, 204} };
    bngCallWork_t *call = bngCallWork;
    u32 digitLayer;
    u32 frameLayer;
    s32 tick;
    bngCard_t *card;
    bngCardPoint_t *pos;
    s32 *style;
    s32 *texture;
    s32 cardIndex;

    if ((u32)bngState >= 6) {
        frameLayer = 18;
        digitLayer = 17;
    } else {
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
/* 1098 real diffs: interpolation branch layout and window draw scheduling/register allocation */
void bngDrawWindows(void)
{
    bngMenuWindow_t *menu = bngMenuWindow;
    bngInfoWindow_t *stateInfo = bngInfoWindow;
    bngInfoWindow_t *info;
    bngBetWindow_t *bet;
    bngCursorBlink_t *blink;
    s16 alpha, step, maxAlpha;
    s32 detail0, detail1, label;
    u32 color;
    s32 y, x, targetY, targetX, currentAlpha, targetAlpha;

    if (bngState == 0)
        goto showMenu;
    if (bngState == 1)
        goto keepMenu;
    y = menu->y;
    if (y == 280)
        goto updateInfo;
    x = menu->x;
    targetX = menu->targetX;
    menu->targetY = 280;
checkMenuPosition:
    if (x == targetX) {
        targetY = menu->targetY;
        if (y == targetY && menu->alpha == menu->targetAlpha)
            goto drawMenu;
    } else {
        goto moveMenuX;
    }

moveMenuY:
    currentAlpha = menu->alpha;
    targetAlpha = menu->targetAlpha;
    if (y > targetY) {
        y -= menu->speed;
        menu->y = y;
        if (y < targetY)
            goto clampMenuY;
    } else if (y < targetY) {
        y += menu->speed;
        menu->y = y;
        if (y > targetY)
            goto clampMenuY;
    }
moveMenuValues:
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
    if (currentAlpha > targetAlpha) {
        currentAlpha -= menu->speed;
        menu->alpha = currentAlpha;
        if (currentAlpha < targetAlpha)
            menu->alpha = targetAlpha;
    } else if (currentAlpha < targetAlpha) {
        currentAlpha += menu->speed;
        menu->alpha = currentAlpha;
        if (currentAlpha > targetAlpha)
            menu->alpha = targetAlpha;
    }
drawMenu:
    {
        s32 label4, label3, label2, label1, label0, icon2, icon1, icon0, frame;
        frame = casGetTexture(11);
        icon0 = casGetTexture(6);
        icon1 = casGetTexture(6);
        icon2 = casGetTexture(6);
        label0 = casGetTexture(1);
        label1 = casGetTexture(1);
        label2 = casGetTexture(1);
        label3 = casGetTexture(1);
        label4 = casGetTexture(1);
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
    return;

showMenu:
    if (stateInfo->state < 2) {
        if (bngMaxBetRequest == 0) {
            menu->targetY = 175;
            goto keepMenu;
        }
    }
    menu->targetY = 280;
keepMenu:
    y = menu->y;
    x = menu->x;
    targetX = menu->targetX;
    goto checkMenuPosition;

clampMenuY:
    menu->y = y = targetY;
    goto moveMenuValues;

moveMenuX:
    if (x > targetX) {
        x -= menu->speed;
        menu->x = x;
        if (x < targetX)
            menu->x = x = targetX;
    } else if (x < targetX) {
        x += menu->speed;
        menu->x = x;
        if (x > targetX)
            menu->x = x = targetX;
    }
    targetY = menu->targetY;
    goto moveMenuY;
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
/* 1812 real diffs: saved-register allocation, branch layout, and sprite scheduling */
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
            bngTileSprite_t tiles[8] = {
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
            const bngTileSprite_t *tile = tiles;
            for (i = 0; i < 8; i++, pos++, tile++) {
                drawCmdCreateSprite(tile->texture, 12, -1, tile->u, tile->v, tile->width, tile->height,
                                    pos->x, pos->y + (i % 2) * 32);
            }
        } else {
            bngTileSprite_t tiles[12] = {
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
            s32 quadX[4] = {187, 214, 239, 264};
            s32 pivotX[4] = {55, 28, 3, -22};
            const bngEndTiles_t *banner = bngEndTiles;
            const bngEndTile_t *pos = banner->entries;
            f32 scale = ((s16)banner->scrollX + 720) / 360.0f;
            if (bngEndWork->state != 1) {
                const bngTileSprite_t *tile = tiles;
                for (i = 0; i < 8; i++, pos++, tile++) {
                    drawCmdCreateSprite(tile->texture, 12, -1, tile->u, tile->v, tile->width, tile->height,
                                        pos->x, pos->y + (i % 2) * 32);
                }
            } else {
                const bngTileSprite_t *tile = tiles + 8;
                f32 angleScale = 0.017444445f;
                for (i = 0; i < 4; i++, pos += 2, tile++) {
                    s32 y = pos->y;
                    s32 halfY = y / 2;
                    s32 x = quadX[i];
                    s32 pivot = pivotX[i];
                    f32 angle = (s16)banner->scrollX * angleScale;
                    j_drawCmdCreateQuad(tile->texture, 12, -1, x, y, tile->width, tile->height,
                                        tile->u, tile->v, pivot, halfY, scale, scale, angle);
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
