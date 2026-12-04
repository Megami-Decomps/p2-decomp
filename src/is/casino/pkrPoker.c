#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlMain.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "debug/dbgHit.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcGry.h"
#include "effect/efcHolyArk.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcStagnantAir.h"
#include "facility/fclPersona.h"
#include "field/fldAutoMap.h"
#include "field/fldGroup.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "menu/menuCommon.h"
#include "menu/mmpAnalyzeMember.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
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
static inline void pkrMainPositionPane(pkrOddsPane_t *pane, s32 x, s32 y)
{
    pane->xFixed = x;
    pane->y = y;
    pane->targetX = x;
    pane->targetY = y;
}

static inline __attribute__((always_inline)) s16 pkrUpdateIdleBanner(pkrIdleBanner_t *idle, pkrOddsPane_t *panel)
{
    s16 bannerY;
    s32 x;
    switch (idle->requestedMode) {
    case 1:
        bannerY = idle->x >> 16;
        break;
    case 2:
        panel->targetY = 272 << 16;
        idle->speed += 0x8000;
        x = idle->x - idle->speed;
        idle->x = x;
        if (x <= -80 * 65536) {
            idle->show = 0;
            if (pkrOddsWindow->panelOpen != 0)
                pkrOddsWindow->panelOpen = 0;
        }
        bannerY = x >> 16;
        break;
    case 0:
        idle->speed -= 0x8000;
        x = idle->x + idle->speed;
        idle->x = x;
        if (idle->speed <= 0)
            idle->requestedMode = 1;
        bannerY = x >> 16;
        break;
    default:
        bannerY = -20;
        break;
    }
    return bannerY;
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

INCLUDE_ASM(pkrStepDiscard);
INCLUDE_ASM(pkrInitDiscard);
INCLUDE_ASM(pkrStepCardFlip);
INCLUDE_ASM(pkrInitCardFlip);
INCLUDE_DATA(lit_InitStepDeal_08bfd588);

#ifdef NON_MATCHING
/* 17 aligned diffs: flip-angle register assignment, loop scheduling and final mask (121 vs 122 words) */
void pkrStepDeal(void)
{
    pkrDealAnim_t *anim = pkrDealAnim;
    s32 positions[5] = { 48 << 16, 128 << 16, 208 << 16, 288 << 16, 368 << 16 };
    u8 *held = pkrHeld;
    pkrCardSlot_t *card;
    s16 flag = anim->flag;

    if (flag == 0) {
        goto slide;
    }
    if (flag == 1) {
        goto flip;
    }
finish:
    return;

slide: {
        s32 *position = positions;
        card = pkrCards;
        do {
            if (!*held++) {
                s32 x = card->draw.xFixed - anim->slideSpeed;
                s32 limit = *position;
                card->draw.xFixed = x;
                if (x < limit) {
                    card->draw.xFixed = limit;
                }
            }
            ++card;
            ++position;
        } while ((void *)card != (void *)pkrState); /* pkrState follows the five card slots. */
        if ((anim->slideSpeed -= 0x6000) > 0) {
            return;
        }
        anim->flag = 1;
        return;
    }

flip: {
        pkrJoker_t *joker = pkrJoker;
        u32 angle = anim->flipAngle;
        u32 i = 4;

        angle += 0x80;
        anim->flipAngle = angle;
        if (__builtin_expect(joker->state == 0, 0)) {
            goto rotate;
        }
        if ((u16)angle == (u16)((s16)joker->slot * 512 + 0x800)) {
            goto sound;
        }
rotate:
        card = pkrCards;
        do {
            u8 keep = *held;
            u32 elapsed = (u16)(angle - ((u32)(s16)i << 9));
            --i;
            ++held;
            if (!keep) {
                s16 rotation = 0x800;
                if (elapsed >= 0x800) {
                    rotation = elapsed <= 0x1000 ? elapsed & 0xFFF : 0;
                }
                card->draw.valueD = rotation;
                angle = anim->flipAngle;
            }
            ++card;
        } while ((s32)i >= 0);
        if ((u16)angle < 0x1800) {
            goto finish;
        }
        *pkrAnimFlags &= ~0x10;
        if (joker->state == 0) {
            goto finish;
        }

mark:
        pkrHeld[5 - (s16)joker->slot] = 1;
        goto finish;

sound:
        sndPlayCasinoSe(0x5002);
        angle = anim->flipAngle;
        goto rotate;
    }
}
#else
INCLUDE_ASM(pkrStepDeal);
#endif

#ifdef NON_MATCHING
/* Joker exchange register allocation, load/store scheduling, and shuffle back-edge operands (18 words differ) */
s32 pkrShuffleDeck(s32 jokerFirst)
{
    pkrDeckEntry_t *deck = pkrDeck;
    s32 pass = 0;
    pkrDeckEntry_t *end = deck + 53;
    pkrDeckEntry_t *entry;
    pkrDeckEntry_t *scan;
    s32 joker;

    pkrDeckNext = deck;
    do {
        entry = deck;
        do {
            s32 j = sysRand() % 53;
            s16 rank;
            s16 suit;
            pkrDeckEntry_t *swap = &deck[j];
            suit = entry->suit;
            rank = entry->rank;
            entry->suit = swap->suit;
            entry->rank = swap->rank;
            ++entry;
            swap->suit = suit;
            swap->rank = rank;
        } while (end != entry);
    } while (++pass != 2);

    scan = pkrDeck;
    joker = 0;
    do {
        if (scan++->suit == 0) {
            break;
        }
    } while (++joker != 53);
    if (jokerFirst) {
        pkrDeckEntry_t *swap = &deck[joker];
        s16 rank;
        s16 suit;
        suit = swap->suit;
        rank = swap->rank;
        swap->suit = deck->suit;
        swap->rank = deck->rank;
        ++pkrDeckNext;
        deck->suit = suit;
        deck->rank = rank;
        joker = 0;
    } else {
        entry = &deck[joker];
        if ((u32)(joker - 5) < 5) {
            s32 j = sysRand() % 5;
            pkrDeckEntry_t *old = entry;
            s16 suit = old->suit;
            s16 rank;
            entry = &deck[j];
            rank = old->rank;
            joker = j;
            old->rank = entry->rank;
            old->suit = entry->suit;
            entry->suit = suit;
            entry->rank = rank;
        }
        entry->rank = pkrRankTable[sysRand() & 255];
    }
    return joker;
}
#else
INCLUDE_ASM(pkrShuffleDeck);
#endif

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
/* 2136 real diffs: switch layout, saved registers, and draw scheduling */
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
                sum -= step * frames;
                counter->shown += step * counter->direction;
                counter->accum = sum;
            }
        } else if (i == 3) {
            sndStopCasinoSe(0x500E);
        } else if (i == 2) {
            sndStopCasinoSe(0x500F);
        }
    }

    odds = pkrOddsWindow;
    {
        u8 open = odds->flag;
        s32 targetY = open != 0 ? 176 * 65536 : 272 * 65536;
        s32 posY;

        odds->targetY = targetY;
        if (open != 0)
            goto moveOdds;
        posY = odds->y;
        if (posY == targetY)
            goto waitFrame;
        goto stepOdds;
moveOdds:
        posY = odds->y;
stepOdds:
        {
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
waitFrame:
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
/* 154 aligned diffs: texture sweep register allocation, clamps and setup/store scheduling */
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
    pkrOddsPane_t *panel;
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
    panel = &odds->panes[1];
    panel->open = 0;
    odds->flag = 0;
    table = fldLocation.casTableNo;
    pkrMainPositionPane(&odds->panes[0], 0x680000, 0x1100000);
    pkrMainPositionPane(panel, 0x6C0000, 0xB00000);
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
    {
        s32 luckLevel = 0;
        if (luck >= 0)
            luckLevel = pkrMin(luck, 7);
        pkrLuckLevel = luckLevel;
    }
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
    coins->entries[0].value = coins->entries[0].shown = sysGameWork.delta;
    coins->entries[3].remain = 0;
    coins->entries[3].shown = coins->entries[3].value = sysGameWork.jackpot;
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
    panel = &odds->panes[1];
    if (panel->open == 0)
        panel->open = 1;
    help = pkrHelpText;
    help->alphaStep = 10;
    panel->targetY = 0xB00000;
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
    i = 5;
    x = 0x1E00000;
    do {
        if (*held++ == 0) {
            u16 cardSuit = entry->suit;
            card->draw.xFixed = x;
            card->draw.value = cardSuit;
            u16 cardRank = entry->rank;
            card->draw.yFixed = 0xA70000;
            card->draw.valueE = 0;
            card->draw.valueB = cardRank;
            card->draw.valueD = 0x800;
            card->valueF = 0;
            if (cardSuit == 0) {
                joker->slot = i;
                joker->state = 1;
            }
        }
        ++card;
        ++entry;
        x += 0x100000;
    } while (--i != 0);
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
/* 1012 real diffs: banner and panel scheduling, later draw-loop layout */
void pkrDraw(void)
{
    pkrIdleBanner_t *idle = pkrIdleBanner;
    pkrOddsPane_t *panel = &pkrOddsWindow->panes[1];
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
    s16 alpha, target, bannerY;

    if (idle->show == 0)
        goto updatePromptBlink;
    {
        s32 panelY, panelTarget;
        s16 top, bottom;
        s32 panelX, drawY, text4, text3, text2, text1, text0, icon1, icon0, frameTexture;
        u16 left, right;
        f32 frameX, iconX, textX, valueX, textY;

        bannerY = pkrUpdateIdleBanner(idle, panel);
        drawCmdCreateSprite(bannerTexture, 9, -1, 0.0f, 0.0f, 168.0f, 40.0f, 156.0f, bannerY);

        panelY = panel->y;
        panelTarget = panel->targetY;
        if (panelY < panelTarget) {
            panelY += idle->speed;
            panel->y = panelY;
            if (panelY >= panelTarget) {
                panelY = panelTarget;
                panel->y = panelY;
            }
        } else if (panelY > panelTarget) {
            panelY -= idle->speed;
            panel->y = panelY;
            if (panelY <= panelTarget) {
                panelY = panelTarget;
                panel->y = panelY;
            }
        }
        drawY = panelY >> 16;
        panelX = panel->x;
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
        menuDrawRect(11, panelX + 6, drawY + 6, 261, 49, colors[1], colors[1], colors[2], colors[2]);
        drawCmdCreateSprite(frameTexture, 11, colors[3], 0.0f, 0.0f, 280.0f, 8.0f, frameX, drawY);
        drawFreeAllPicturesProcB(frameTexture, 11, colors[3], 1, frameX, drawY + 53, 280.0f, 8.0f, 0.0f, 0.0f);
        top = drawY + 8;
        bottom = drawY + 53;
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
        drawCmdCreateSprite(icon0, 11, colors[3], 48.0f, 0.0f, 24.0f, 24.0f, iconX, drawY + 7);
        drawCmdCreateSprite(icon1, 11, colors[3], 0.0f, 0.0f, 24.0f, 24.0f, iconX, drawY + 28);
        textX = panelX + 63;
        textY = drawY + 10;
        drawCmdCreateSprite(text0, 11, colors[3], 0.0f, 0.0f, 48.0f, 16.0f, textX, textY);
        drawCmdCreateSprite(text1, 11, colors[3], 176.0f, 0.0f, 32.0f, 16.0f, panelX + 119, textY);
        valueX = panelX + 159;
        drawCmdCreateSprite(text3, 11, colors[3], 48.0f, 0.0f, 80.0f, 16.0f, valueX, textY);
        textY = drawY + 34;
        drawCmdCreateSprite(text0, 11, colors[3], 0.0f, 0.0f, 48.0f, 16.0f, textX, textY);
        drawCmdCreateSprite(text2, 11, colors[3], 176.0f, 0.0f, 16.0f, 16.0f, panelX + 135, textY);
        drawCmdCreateSprite(text4, 11, colors[3], 48.0f, 0.0f, 64.0f, 16.0f, valueX, textY);
    }

updatePromptBlink:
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
