#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "casino/bngBingo.h"
#include "debug/dbgHit.h"
#include "debug/dbgMenu.h"
#include "debug/dbgModelMenu.h"
#include "debug/movTest.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/menuPartyStatus.h"
#include "movie/movPlayer.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"

INCLUDE_ASM(movTestInit);
INCLUDE_ASM(movTestDrawProc);
INCLUDE_ASM(movTestDraw);
INCLUDE_ASM(movTestMenuUpdate);
INCLUDE_ASM(movTestSetMovieEntryValue);
INCLUDE_ASM(movTestUpdateBlink);
INCLUDE_ASM(movTestDrawMovieEntry);

#ifdef NON_MATCHING
/* Stacked color store schedules in the call delay slot; compiler-generated float pool (14 differing words, 8 not float relocations). */
void movTestDrawPlayerPanel(s32 x, s32 mode, s32 labelAlpha, s32 panelAlpha)
{
    u32 alpha = (u32)panelAlpha << 24;
    u32 fill = alpha | 0x3C38D7;
    s16 panelX = x;
    u32 textAlpha = (u32)labelAlpha << 24;
    u32 tint;
    f32 height;
    f32 y;
    f32 width;
    s32 *pic;

    menuDrawRect(26, panelX + 107, 38, 368, 16, fill, fill, fill, fill);
    menuDrawFrame(26, panelX + 106, 37, 369, 17, alpha | 0x1E1AB9);
    pic = movTestMoviePictures[20];
    width = 24.0f;
    height = 16.0f;
    y = 38.0f;
    tint = textAlpha | 0x080A75;
    drawCmdCreateSprite(*pic, 26, tint, 0.0f, 0.0f, width, height, x + 109, y);
    if (mode == 0) {
        drawCmdCreateSprite(*movTestMoviePictures[20], 26, tint, width, 0.0f, 56.0f, height, x + 278, y);
    } else if (mode == 1) {
        drawCmdCreateSprite(*movTestMoviePictures[20], 26, tint, width, 0.0f, 56.0f, height, x + 246, y);
    }
    drawCmdCreateSprite(*movTestMoviePictures[20], 26, tint, 80.0f, 0.0f, 32.0f, 16.0f, x + 428, 38.0f);
}
#else
INCLUDE_ASM(movTestDrawPlayerPanel);
#endif

INCLUDE_ASM(movTestDrawScrollBar);
INCLUDE_ASM(movTestMoviePageInit);

s32 movTestMoviePageUpdateMove(s32 a1)
{
    return menuMoveUpdate(5, &movTestMovieListMove);
}

INCLUDE_ASM(movTestFreePictures);
INCLUDE_ASM(movTestInitTrigger);

#ifdef NON_MATCHING
/* jump table requires a data unit; scroll-loop layout and scheduling differ (611 positional words off; 651 vs 677 words) */
void movTestUpdateTrigger(void)
{
    movTestTriggerWork_t *work = &movTestInitTriggerPtrB;
    const ttlMovieEntry_t *movie = &sndTriggerMovieTable[work->selection];
    movTestMovieEntry_t *entry;
    s32 x, y, w, h;
    s32 i, steps, count, step, divisor, selection;

    switch (work->state) {
    case 6:
        menuSetBgOn(1);
        entry = &movTestMovieEntries[work->selection];
        if (entry->state == 1)
            entry->state = 2;
        drawFadeInBlack(16);
        drawFadeWait();
        work->state = 0;
        break;
    case 5:
        if (drawFadeGetState() == 0)
            work->state = 6;
        break;
    case 4:
        if (movPlayIndex(movie->index, work->x, work->y, (s32)work->width, (s32)work->height) == 0) {
            drawFadeWait();
            work->state = 6;
        }
        break;
    case 3:
        w = work->width;
        h = work->height;
        x = 240 - w / 2;
        y = 136 - h / 2;
        work->x = x;
        work->y = y;
        if (movPlayIndex(movie->index, x, y, w, h) != 0) {
            sndTriggerCount++;
            if (sysPadCheckTrigger(0x4000) && sndTriggerCount >= 60 && movCheckBeforeEnd() == 1) {
                sndPlaySe(0, 1);
                movClearAbortReq();
                drawFadeOutBlack(16);
                work->state = 4;
            }
        } else {
            drawFadeOutBlack(16);
            drawFadeWait();
            work->state = 5;
        }
        break;
    case 2:
        drawFadeInBlack(16);
        drawFadeWait();
        work->state = 3;
        break;
    case 1:
        if (movTestMovieScrollPos[0] == 0) {
            drawFadeOutBlack(16);
            drawFadeWait();
            movSetRingbufferBlocks(16, 90);
            movPreparePlay(movie->arg1, movie->arg2, 14, movie->arg3, movie->arg4, movie->width, movie->height);
            work->x = movie->arg3;
            work->y = movie->arg4;
            work->width = movie->width;
            work->height = movie->height;
            sysScaleMovieSize(&movTestPictureW, &movTestPictureH);
            menuSetBgOn(0);
            sndTriggerCount = 0;
            work->state = 2;
        }
        break;
    case 0:
        if (movTestInitFlagD == 0)
            break;
        if (sysPadCheckTrigger(0x2000)) {
            if (movTestMovieEntries[work->selection].state != 0) {
                sndPlaySe(0, 0);
                movTestMovieScrollPos[0] = 1;
                sysSetSysFlag1(sndTriggerTable[work->selection]);
                work->state = 1;
                break;
            }
            sndPlaySe(0, 4);
        }
        if (sysPadCheckRepeat(0x40)) {
            if (!sndTriggerFlag || work->selection != 18)
                sndPlaySe(0, 2);
            selection = work->selection;
            if (selection < 18) {
                sndTriggerMode = movTestTriggerMode;
                if (movTestTriggerMode < 4) {
                    movTestTriggerMode++;
                    movTestMovieListY += 41;
                } else {
                    entry = movTestMovieEntries;
                    do {
                        entry->y -= 41;
                    } while (++entry != movTestMovieEntries + 19);
                }
            }
            selection++;
            work->selection = selection;
            if (selection >= 19) {
                if (!sndTriggerFlag) {
                    movTestMovieListY = 58;
                    work->selection = 0;
                    movTestTriggerMode = 0;
                    entry = movTestMovieEntries;
                    for (y = 72; y != 851; y += 41, entry++)
                        entry->y = y;
                } else {
                    work->selection = 18;
                }
            }
            if (movTestTriggerMode == 4) {
                if (work->selection < 18)
                    movTestInitTriggerValueC = ((s32)((u32)(53 - movTestInitTriggerCountB) << 16) / (19 - work->selection)) >> 16;
            }
            if (sndTriggerMode == 4)
                movTestInitTriggerCountB += movTestInitTriggerValueC;
            if (work->selection == 18)
                goto repeatLast;
            if (work->selection == 0)
                goto repeatFirst;
            sndTriggerFlag = 1;
            break;
        }
        if (sysPadCheckRepeat(0x10)) {
            if (!sndTriggerFlag || work->selection != 0)
                sndPlaySe(0, 2);
            selection = work->selection;
            if (selection > 0) {
                sndTriggerMode = movTestTriggerMode;
                if (movTestTriggerMode > 0) {
                    movTestTriggerMode--;
                    movTestMovieListY -= 41;
                } else {
                    entry = movTestMovieEntries;
                    do {
                        entry->y += 41;
                    } while (++entry != movTestMovieEntries + 19);
                }
            }
            selection--;
            work->selection = selection;
            if (selection < 0) {
                if (!sndTriggerFlag) {
                    movTestMovieListY = 222;
                    work->selection = 18;
                    movTestTriggerMode = 4;
                    entry = &movTestMovieEntries[18];
                    y = 236;
                    for (;;) {
                        entry->y = y;
                        if (entry == movTestMovieEntries)
                            break;
                        y -= 41;
                        entry--;
                    }
                } else {
                    work->selection = 0;
                }
            }
            if (movTestTriggerMode == 0) {
                if (work->selection > 0)
                    movTestInitTriggerValueC = ((s32)((u32)movTestInitTriggerCountB << 16) / (work->selection + 1)) >> 16;
            }
            if (sndTriggerMode == 0)
                movTestInitTriggerCountB -= movTestInitTriggerValueC;
            if (work->selection == 0) {
repeatFirst:
                movTestInitTriggerCountB = 0;
                sndTriggerFlag = 1;
            } else if (work->selection == 18) {
repeatLast:
                movTestInitTriggerCountB = 52;
                sndTriggerFlag = 1;
            } else {
                sndTriggerFlag = 1;
            }
            break;
        }
        if (sysPadCheckRepeatDir(0x20)) {
            if (work->selection != 18)
                sndPlaySe(0, 2);
            work->selection += 5;
            steps = movTestTriggerMode + 1;
            if (work->selection >= 19)
                work->selection = 18;
            sndTriggerMode = movTestTriggerMode;
            if (movTestTriggerMode < 4) {
                sndTriggerMode = 1;
                movTestTriggerMode = 4;
            }
            movTestMovieListY = 222;
            if (steps > 0 && movTestMovieEntries[18].y >= 237) {
                i = 0;
                do {
                    entry = movTestMovieEntries;
                    do {
                        entry->y -= 41;
                    } while (++entry != movTestMovieEntries + 19);
                    ++i;
                } while (i != steps && movTestMovieEntries[18].y >= 237);
            }
            steps = sndTriggerMode;
            if (steps > 0) {
                selection = work->selection;
                divisor = 19 - selection;
                step = movTestInitTriggerValueC;
                count = movTestInitTriggerCountB;
                if (movTestTriggerMode == 4) {
                    if (selection < 18) {
                        i = 0;
                        do {
                            step = ((s32)((u32)(53 - count) << 16) / divisor) >> 16;
                            ++i;
                            count += step;
                        } while (i != steps);
                        goto finishPageDown;
                    }
                }
                i = 0;
                do {
                    ++i;
                    count += step;
                } while (i != steps);
finishPageDown:
                movTestInitTriggerValueC = step;
                movTestInitTriggerCountB = count;
            } else {
                count = movTestInitTriggerCountB;
            }
            if (count >= 53)
                movTestInitTriggerCountB = 52;
            if (work->selection == 18)
                movTestInitTriggerCountB = 52;
            break;
        }
        if (sysPadCheckRepeatDir(0x80)) {
            if (work->selection != 0)
                sndPlaySe(0, 2);
            steps = 5;
            if (movTestTriggerMode > 0)
                steps = 5 - movTestTriggerMode;
            i = work->selection - 5;
            work->selection = i > 0 ? i : 0;
            sndTriggerMode = movTestTriggerMode;
            if (movTestTriggerMode > 0) {
                movTestMovieListY = 58;
                sndTriggerMode = 3;
                movTestTriggerMode = 0;
            }
            if (steps > 0 && movTestMovieEntries[0].y < 72) {
                i = 0;
                do {
                    entry = movTestMovieEntries;
                    do {
                        entry->y += 41;
                    } while (++entry != movTestMovieEntries + 19);
                    ++i;
                } while (i != steps && movTestMovieEntries[0].y < 72);
            }
            steps = 4 - sndTriggerMode;
            if (steps > 0) {
                selection = work->selection;
                divisor = selection + 1;
                step = movTestInitTriggerValueC;
                count = movTestInitTriggerCountB;
                if (movTestTriggerMode == 0) {
                    if (selection > 0) {
                        i = 0;
                        do {
                            step = ((s32)((u32)count << 16) / divisor) >> 16;
                            ++i;
                            count -= step;
                        } while (i != steps);
                        goto finishPageUp;
                    }
                }
                i = 0;
                do {
                    ++i;
                    count -= step;
                } while (i != steps);
finishPageUp:
                movTestInitTriggerValueC = step;
                movTestInitTriggerCountB = count;
            }
            count = movTestInitTriggerCountB;
            movTestInitTriggerCountB = (count < 0) ? 0 : count;
            if (work->selection == 0)
                movTestInitTriggerCountB = 0;
            break;
        }
        if (!sysPadCheckHeld(0x10) && !sysPadCheckHeld(0x40))
            sndTriggerFlag = 0;
        break;
    }
}
#else
INCLUDE_ASM(movTestUpdateTrigger);
#endif

INCLUDE_ASM(movTestDrawMovieList);

#ifdef NON_MATCHING
/* initial cursor and config store scheduling (12 aligned differences) */
void movTestInitBgm(void)
{
    movTestBgmCursor_t *cursor;
    s32 panelY = 57;
    s32 panelX = 109;
    s32 noTrack = -1;
    menuMove_t *list = &movTestBgmListMove;
    menuMove_t *player = &movTestPlayerMove;
    movTestBgm_t *entry;
    s32 y;
    s32 i;

    movTestInitBgmValueE = 103;
    movTestInitBgmCountB = 114;
    cursor = &movTestBgmCursor;
    cursor->panelX = panelX;
    cursor->playing = noTrack;
    cursor->panelY = panelY;
    drawConfigCount = 0;
    movTestNoteFrame = 0;
    movTestInitBgmValueF = 0;
    movTestInitBgmValueD = 0;
    movTestBgmScroll.anim = 0;
    movTestPlayerTextAlpha = 0;
    movTestPlayerAlpha = 0;
    cursor->selection = 0;
    cursor->mode = 0;
    cursor->row = 0;
    movTestInitBgmFlagD[0] = 0;
    cursor->elapsed = 0;
    cursor->prevRow = 0;
    drawConfigFlag[0] = sysGetConfig(1);
    movTestInitBgmFlagC = 0;
    movTestStartSec = 0;
    movTestBgmScrollPos[0] = 0;

    memset(list, 0, sizeof(*list));
    menuMoveStart(list, 374, 0, 0, 0, 1, 0, 8);
    memset(player, 0, sizeof(*player));
    menuMoveStart(player, 0, 32, 0, 0, 1, 0, 8);

    entry = movTestBgmEntries;
    i = 0;
    y = 60;
    do {
        entry->bgm = i + 1;
        entry->state = 2;
        entry->y = y;
        entry->lastTrack = 113;
        entry->row = i;
        entry++;
        y += 17;
    } while (++i != 114);
    sndStopStream(0);
    sndWaitStream(0);
}
#else
INCLUDE_ASM(movTestInitBgm);
#endif

INCLUDE_ASM(movTestDrawBgmEntry);

#ifdef NON_MATCHING
/* 492 real positional diffs: entry loop layout, register scheduling and note paths; float relocations also differ */
void movTestDrawPlayer(void)
{
    u8 quotedName[64];
    u8 nowPlaying[64];
    u8 withNote[64];
    u32 dim, normal;
    movTestBgmCursor_t *cursor;
    menuMove_t *playerMove;
    char *modeName;
    char *trackText;
    u8 *note;
    s32 i, width, playing, seconds, tenths, hundredths;
    s32 scrollY, scrollHeight;
    s16 listX, y, trackY;
    u32 alpha, footerFrame, selected, modeBg, footerHighlight, white;
    s32 elapsed;
    s32 panelAlpha = movTestPlayerAlpha;
    s32 labelAlpha = movTestPlayerTextAlpha;
    u32 textAlpha;

    alpha = (u32)panelAlpha << 24;
    textAlpha = (u32)labelAlpha << 24;
    white = textAlpha | 0xFFFFFF;
    footerFrame = alpha | 0x07084F;
    selected = textAlpha | 0x27E072;
    normal = textAlpha | 0x1010D8;
    dim = textAlpha | 0x878787;
    modeBg = textAlpha | 0x080A75;
    footerHighlight = alpha | 0x3C38D7;
    cursor = &movTestBgmCursor;
    elapsed = cursor->elapsed;
    movTestDrawPlayerPanel(movTestBgmListMove.x >> 16, 1, labelAlpha, panelAlpha);
    listX = movTestBgmListMove.x >> 16;
    {
        u32 listAlpha = (u32)(u8)movTestPlayerAlpha << 24;
        menuDrawRect(27, listX + 107, 57, 365, 154, listAlpha, listAlpha, listAlpha, listAlpha);
        menuDrawFrame(27, listX + 106, 56, 366, 155, listAlpha | 0x1E1AB9);
    }
    scrollHeight = movTestInitBgmValueE;
    scrollY = movTestInitBgmValueF;
    movTestDrawScrollBar(scrollY, 155, scrollHeight, movTestBgmListMove.x >> 16,
                         movTestPlayerTextAlpha, movTestPlayerAlpha);
    if (movTestMenuState.states[0] == 3) {
        if (movTestMenuState.flagD == 1) {
            menuDrawPanelBg(25, cursor->panelX, cursor->panelY + 17 * cursor->row + 1,
                            361, 16, movTestBgmScroll.anim, 2);
            if (movTestBgmScrollPos[0]) {
                s32 active = menuRunFlashSyncUpdate(&movTestBgmScroll, movTestBgmScrollPos);
                movTestBgmScrollPos[0] = active ? movTestBgmScrollPos[0] : 0;
            } else {
                menuUpdateCursorBlink(&movTestBgmScroll.anim);
            }
        }
    }

    i = 0;
    do {
        if ((u32)movTestBgmEntries[i].row >= 9) {
            continue;
        }
        if (movTestMenuState.states[0] == 3) {
            if ((cursor->selection == i || cursor->playing == i) && movTestMenuState.flagD) {
                movTestDrawBgmEntry(24, i, selected, selected);
                continue;
            }
        }
        movTestDrawBgmEntry(24, i, normal, dim);
    } while (++i != 114);
    movTestUpdateBlink();

    menuDrawRect(26, (movTestBgmListMove.x >> 16) + 107, 219, 100, 18,
                 footerHighlight, footerHighlight, footerHighlight, footerHighlight);
    menuDrawRect(26, (movTestBgmListMove.x >> 16) + 207, 219, 268, 18, alpha, alpha, alpha, alpha);
    menuDrawFrame(26, (movTestBgmListMove.x >> 16) + 106, 218, 369, 19, footerFrame);
    drawCmdCreateSprite(*D_08E9F910[0], 26, modeBg, 112.0f, 0.0f, 72.0f, 16.0f,
                        (movTestBgmListMove.x >> 16) + 121, 220.0f);

    modeName = &movTestModeNames[movTestBgmCursor.mode * 18];
    width = 0;
    {
        const u8 *scan = (const u8 *)modeName;
        do {
            if (*scan++ == 0xFF) {
                width /= 2;
                break;
            }
        } while (++width != 18);
    }
    fontDrawStr(modeName, width * -7 + (movTestBgmListMove.x >> 16) + 341, 221, 14, 14, 24, white, -1, 255);

    playerMove = &movTestPlayerMove;
    menuDrawRect(26, 0, (playerMove->y >> 16) + 246, 480, 4, 0xFF020143, 0xFF1D19B9, 0xFF020143, 0xFF1D19B9);
    y = 250;
    do {
        if (!(y & 1)) {
            menuDrawLine(26, 0, y, (playerMove->y >> 16) + 480, y, 0xCE060525, 0xCE060525);
        } else {
            menuDrawLine(26, 0, y, (playerMove->y >> 16) + 480, y, 0xCE030303, 0xCE030303);
        }
    } while (++y != 326);
    playing = movTestBgmCursor.playing;
    if (playing == -1) {
        trackY = (movTestPlayerMove.y >> 16) + 254;
        trackText = movTestNoTrackText;
        goto drawTrack;
    }
    menuStrCat(quotedName, movTestQuote, &movTestDrawPlayerBufB[playing * 34]);
    menuStrCat(nowPlaying, quotedName, movTestNowPlayingMes);
    trackY = 254;
    switch (movTestNoteFrame) {
    case 0:
        trackText = (char *)nowPlaying;
        goto drawTrack;
    case 1:
        note = movTestNote1;
        break;
    case 2:
        note = movTestNote2;
        break;
    case 3:
        note = movTestNote3;
        break;
    default:
        goto drawTime;
    }
    menuStrCat(withNote, nowPlaying, note);
    trackText = (char *)withNote;
drawTrack:
    fontDrawStr(trackText, 46, trackY, 14, 14, 24, white, -1, 255);

drawTime:
    if (movTestBgmCursor.playing != -1) {
        seconds = elapsed / 1000;
        menuDrawDigit(seconds, 24, 429, (movTestPlayerMove.y >> 16) + 255, white);
        elapsed -= seconds * 1000;
        tenths = elapsed / 100;
        menuDrawDigit(tenths, 24, 437, (movTestPlayerMove.y >> 16) + 255, white);
        menuDrawDigit(11, 24, 443, (movTestPlayerMove.y >> 16) + 255, white);
        elapsed -= tenths * 100;
        hundredths = elapsed / 10;
        menuDrawDigit(hundredths, 24, 450, (movTestPlayerMove.y >> 16) + 255, white);
        menuDrawDigit(elapsed - hundredths * 10, 24, 458, (movTestPlayerMove.y >> 16) + 255, white);
        movTestDrawProc(&movTestPlayerTextAlpha, 255);
        movTestDrawProc(&movTestPlayerAlpha, 204);
    } else {
        menuDrawDigit(14, 24, 429, (movTestPlayerMove.y >> 16) + 255, white);
        menuDrawDigit(14, 24, 437, (movTestPlayerMove.y >> 16) + 255, white);
        menuDrawDigit(11, 24, 443, (movTestPlayerMove.y >> 16) + 255, white);
        menuDrawDigit(14, 24, 450, (movTestPlayerMove.y >> 16) + 255, white);
        menuDrawDigit(14, 24, 458, (movTestPlayerMove.y >> 16) + 255, white);
        movTestDrawProc(&movTestPlayerTextAlpha, 255);
        movTestDrawProc(&movTestPlayerAlpha, 204);
    }
}
#else
INCLUDE_ASM(movTestDrawPlayer);
#endif

INCLUDE_ASM(movTestBgmPageInit);
INCLUDE_ASM(movTestBgmPageUpdateMoves);
INCLUDE_ASM(movTestSetBgmEntryValue);

#ifdef NON_MATCHING
/* control-flow layout and register scheduling (816 words differ; 851 vs 878 words) */
void movTestBgmUpdate(void)
{
    movTestBgmCursor_t *cursor = &movTestBgmCursor;
    s32 playing, mode, next;

    if (movTestInitFlagD != 0) {
        if (sysPadCheckTrigger(0x2000) && movTestBgmEntries[cursor->selection].state != 0) {
            if (cursor->selection != cursor->playing) {
                sndPlaySe(0, 0);
                movTestInitBgmCountB = 114;
                movTestBgmScrollPos[0] = 1;
                cursor->playing = cursor->selection;
                cursor->elapsed = 0;
                movTestNoteFrame = 0;
                drawConfigCount = 0;
                sndStopStream(0);
                sndWaitStream(0);
                sndPlayBgmDefault(drawConfigBgmTable[drawConfigFlag[0]][cursor->playing], 0);
                movTestInitBgmFlagC = 0;
                movTestStartSec = sysClockGetElapsedSec();
            }
        } else if (sysPadCheckTrigger(0x4000)) {
            sndPlaySe(0, 1);
            if (cursor->playing != -1) {
                sndStopStream(0);
                sndWaitStream(0);
                drawConfigCount = 0;
                cursor->playing = -1;
                cursor->elapsed = 0;
                movTestInitBgmFlagC = 0;
                movTestStartSec = 0;
            }
        } else if (sysPadCheckTrigger(0x1000)) {
            sndPlaySe(0, 0);
            cursor->mode = (cursor->mode + 1) % 3;
            if (cursor->mode == 2)
                movTestInitBgmCountB = 114;
        } else if (sysPadCheckRepeat(0x40)) {
            s32 selected;
            if (movTestInitBgmFlagD[0] == 0 || cursor->selection != 113)
                sndPlaySe(0, 2);
            if (cursor->selection < 113)
                cursor->selection++;
            cursor->prevRow = cursor->row;
            if (cursor->row < 8) {
                cursor->row++;
            } else if (movTestBgmEntries[113].row >= 9) {
                movTestBgm_t *entry = movTestBgmEntries;
                do {
                    s32 row = entry->row - 1;
                    entry->y = row * 17 + 60;
                    entry->row = row;
                    entry++;
                } while (entry != movTestBgmEntries + 114);
            } else if (movTestInitBgmFlagD[0] == 0) {
                movTestBgm_t *entry = movTestBgmEntries;
                s32 row = 0;
                s32 y = 60;
                cursor->row = 0;
                cursor->selection = 0;
                do {
                    entry->row = row++;
                    entry->y = y;
                    entry++;
                    y += 17;
                } while (row != 114);
            }
            selected = cursor->selection;
            if (selected < 113)
                movTestInitBgmValueD = (selected * 0x7D95 - 257192) >> 16;
            if (cursor->prevRow == 8)
                movTestInitBgmValueF = movTestInitBgmValueD;
            if (selected == 113)
                movTestInitBgmValueF = 51;
            else if (selected == 0)
                movTestInitBgmValueF = 0;
            movTestInitBgmFlagD[0] = 1;
        } else if (sysPadCheckRepeat(0x10)) {
            s32 selected;
            if (movTestInitBgmFlagD[0] == 0 || cursor->selection != 0)
                sndPlaySe(0, 2);
            if (cursor->selection > 0)
                cursor->selection--;
            cursor->prevRow = cursor->row;
            if (cursor->row > 0) {
                cursor->row--;
            } else if (movTestBgmEntries[0].row < 0) {
                movTestBgm_t *entry = movTestBgmEntries;
                do {
                    s32 row = entry->row + 1;
                    entry->y = row * 17 + 60;
                    entry->row = row;
                    entry++;
                } while (entry != movTestBgmEntries + 114);
            } else if (movTestInitBgmFlagD[0] == 0) {
                movTestBgm_t *entry = movTestBgmEntries + 114;
                s32 row = 8;
                s32 y = 196;
                cursor->row = 8;
                cursor->selection = 113;
                do {
                    entry--;
                    entry->row = row--;
                    entry->y = y;
                    y -= 17;
                } while (row != -106);
            }
            selected = cursor->selection;
            if (selected > 0)
                movTestInitBgmValueD = (selected * 0x7D95) >> 16;
            if (cursor->prevRow == 0)
                movTestInitBgmValueF = movTestInitBgmValueD;
            if (selected == 113)
                movTestInitBgmValueF = 51;
            else if (selected == 0)
                movTestInitBgmValueF = 0;
            movTestInitBgmFlagD[0] = 1;
        } else if (sysPadCheckRepeatDir(0x20)) {
            s32 selected;
            s32 steps, n;
            if (cursor->selection != 113)
                sndPlaySe(0, 2);
            cursor->selection += 9;
            if (cursor->selection >= 114)
                cursor->selection = 113;
            steps = cursor->row + 1;
            cursor->prevRow = cursor->row;
            cursor->row = 8;
            for (n = 0; n < steps && movTestBgmEntries[113].row >= 9; n++) {
                movTestBgm_t *entry = movTestBgmEntries;
                do {
                    s32 row = entry->row - 1;
                    entry->y = row * 17 + 60;
                    entry->row = row;
                    entry++;
                } while (entry != movTestBgmEntries + 114);
            }
            selected = cursor->selection;
            if (selected < 113)
                movTestInitBgmValueD = (selected * 0x7D95 - 257192) >> 16;
            if (cursor->prevRow == 8)
                movTestInitBgmValueF = movTestInitBgmValueD;
            if (selected == 113)
                movTestInitBgmValueF = 51;
            else if (selected == 0)
                movTestInitBgmValueF = 0;
        } else if (sysPadCheckRepeatDir(0x80)) {
            s32 selected;
            s32 steps = 9;
            s32 n;
            if (cursor->selection != 0)
                sndPlaySe(0, 2);
            selected = cursor->selection - 9;
            cursor->selection = selected > 0 ? selected : 0;
            if (cursor->row > 0)
                steps -= cursor->row;
            cursor->prevRow = cursor->row;
            cursor->row = 0;
            for (n = 0; n < steps && movTestBgmEntries[0].row < 0; n++) {
                movTestBgm_t *entry = movTestBgmEntries;
                do {
                    s32 row = entry->row + 1;
                    entry->y = row * 17 + 60;
                    entry->row = row;
                    entry++;
                } while (entry != movTestBgmEntries + 114);
            }
            selected = cursor->selection;
            if (selected > 0)
                movTestInitBgmValueD = (selected * 0x7D95) >> 16;
            if (cursor->prevRow == 0)
                movTestInitBgmValueF = movTestInitBgmValueD;
            if (selected == 0)
                movTestInitBgmValueF = 0;
            else if (selected == 113)
                movTestInitBgmValueF = 51;
        } else if (!sysPadCheckHeld(0x10) && !sysPadCheckHeld(0x40)) {
            movTestInitBgmFlagD[0] = 0;
        }
    }

    playing = cursor->playing;
    if (playing != -1) {
        s32 seconds, elapsed;
        if (++drawConfigCount < 30) {
            seconds = sysClockGetElapsedSec();
            seconds -= movTestStartSec;
            elapsed = seconds / 60 * 100 + seconds % 60;
            cursor->elapsed = elapsed;
            if (elapsed > 9959)
                goto cap_time;
        } else {
            drawConfigCount = 0;
            movTestNoteFrame = (movTestNoteFrame + 1) % 4;
            seconds = sysClockGetElapsedSec();
            seconds -= movTestStartSec;
            elapsed = seconds / 60 * 100 + seconds % 60;
            cursor->elapsed = elapsed;
            if (elapsed > 9959) {
cap_time:
                cursor->elapsed = 9959;
            }
        }
        playing = cursor->playing;
    }
    if (playing == -1)
        return;
    mode = cursor->mode;
    if (mode != 0 && cursor->elapsed < movTestBgmIds[drawConfigFlag[0]][playing])
        return;

    switch (mode) {
    case 0:
        if (btlStreamCheckActive(0) == 0) {
            sndStopStream(0);
            sndWaitStream(0);
            sndPlayBgmDefault(drawConfigBgmTable[drawConfigFlag[0]][cursor->playing], 0);
        }
        return;
    case 1:
        if (movTestInitBgmFlagC == 0)
            goto stop;
        next = playing;
        do {
            next = (next + 1) % 114;
        } while (movTestBgmEntries[next].state == 0);
        cursor->playing = next;
        sndPlayBgmDefault(drawConfigBgmTable[drawConfigFlag[0]][next], 0);
        goto mark_playing;
    case 2:
        if (movTestInitBgmFlagC == 0)
            goto stop;
        if (++movTestInitBgmCountB >= 114) {
            s32 i, j;
            s32 rejected = 0;
            s32 incomplete = 0;
            movTestInitBgmCountB = 1;
            for (i = 0; i != 114; i++)
                D_08D33D90[i] = -1;
            D_08D33D90[0] = playing;
            i = 1;
            do {
                s32 candidate = (u32)j_rand() % 114;
                for (j = 0; j < i; j++) {
                    if (candidate == D_08D33D90[j])
                        break;
                }
                if (j == i) {
                    D_08D33D90[i++] = candidate;
                    rejected = 0;
                } else if (++rejected >= 100) {
                    i++;
                    incomplete = 1;
                }
            } while (i < 114);
            /* Fill any holes left by the bounded duplicate search. */
            if (incomplete) {
                s32 remaining[114];
                s32 *slot = remaining;
                i = 0;
                do {
                    *slot++ = i++;
                } while (i != 114);
                slot = remaining;
                do {
                    s32 *track = D_08D33D90;
                    do {
                        if (*slot == *track) {
                            *slot = -1;
                            break;
                        }
                        track++;
                    } while (track != D_08D33D90 + 114);
                    slot++;
                } while (slot != remaining + 114);
                slot = remaining;
                do {
                    s32 candidate = *slot;
                    if (candidate != -1) {
                        s32 *track = D_08D33D90;
                        j = 0;
                        do {
                            if (*track++ == -1) {
                                D_08D33D90[j] = candidate;
                                break;
                            }
                            j++;
                        } while (j != 114);
                    }
                    slot++;
                } while (slot != remaining + 114);
            }
        }
        next = D_08D33D90[movTestInitBgmCountB];
        movTestBgmCursor.playing = next;
        sndPlayBgmDefault(drawConfigBgmTable[drawConfigFlag[0]][next], 0);
        break;
    default:
        return;
    }

mark_playing:
    if (movTestBgmEntries[cursor->playing].state == 1)
        movTestBgmEntries[cursor->playing].state = 2;
    cursor->elapsed = 0;
    drawConfigCount = 0;
    movTestNoteFrame = 0;
    movTestStartSec = sysClockGetElapsedSec();
    movTestInitBgmFlagC = 0;
    return;

stop:
    sndStopStream(0);
    sndWaitStream(0);
    movTestInitBgmFlagC = 1;
}
#else
INCLUDE_ASM(movTestBgmUpdate);
#endif

INCLUDE_ASM(dbgAdhocTestInit);
