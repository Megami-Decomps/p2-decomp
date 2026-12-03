#include "common.h"
#include "battle/btlOrder.h"
#include "casino/bngBingo.h"
#include "dungeon/cmbMap.h"
#include "field/mapRoom.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"
#include "title/ttlScreen.h"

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
INCLUDE_ASM(casDrawNumber);
INCLUDE_ASM(casDrawBanner);
INCLUDE_ASM(casDrawCountBox);
INCLUDE_ASM(casDrawRateBox);
INCLUDE_ASM(casDrawCoinBox);
INCLUDE_ASM(casDrawButtonPrompts);
INCLUDE_ASM(casDrawPromptIcon);
INCLUDE_ASM(casDrawPromptIconAt);
INCLUDE_ASM(casResetScreen);
INCLUDE_ASM(bngInitCards);
INCLUDE_ASM(bngSetReelTarget);
INCLUDE_ASM(bngDrawCardCell);
INCLUDE_ASM(bngDrawGroupPanel);
INCLUDE_ASM(bngDrawPanels);
INCLUDE_ASM(bngDrawCardFrame);
INCLUDE_ASM(bngDrawBall);
INCLUDE_ASM(bngDrawReelBall);
INCLUDE_ASM(bngSetPanelLayout);
INCLUDE_ASM(bngDrawBingoText);
INCLUDE_ASM(bngDrawCards);
INCLUDE_ASM(bngUpdateRoundEnd);
INCLUDE_ASM(bngUpdateCall);
INCLUDE_ASM(bngStartRound);
INCLUDE_ASM(bngDrawWindows);
INCLUDE_ASM(bngDraw);
INCLUDE_ASM(bngUpdateGameEnd);
INCLUDE_ASM(bngUpdateGroupSelect);
INCLUDE_ASM(bngMainLoop);
INCLUDE_ASM(bngMain);
INCLUDE_ASM(pkrStepDiscard);
INCLUDE_ASM(pkrInitDiscard);
INCLUDE_ASM(pkrStepCardFlip);
INCLUDE_ASM(pkrInitCardFlip);
INCLUDE_ASM(pkrStepDeal);
INCLUDE_ASM(pkrShuffleDeck);
INCLUDE_ASM(pkrDrawCardFrame);
INCLUDE_ASM(pkrDrawDigits);
INCLUDE_ASM(pkrStartDeal);
INCLUDE_ASM(pkrInitDeal);
INCLUDE_ASM(pkrInitHand);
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
            if (pkrCards[*cursor][0] != 0) {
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
        drawCmdCreateSprite(pkrTextures, 9, -1, 0.0f, 0.0f, 280.0f, 32.0f, banner->x + 100, banner->y);
        drawCmdCreateSprite(pkrTextures, 9, -1, 0.0f, 32.0f, 280.0f, 32.0f, 100 - banner->x, banner->y + 32);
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

INCLUDE_ASM(pkrMain);
INCLUDE_ASM(pkrDrawCard);
INCLUDE_ASM(pkrDraw);
