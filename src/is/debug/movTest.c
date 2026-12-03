#include "common.h"
#include "battle/btlOrder.h"
#include "casino/bngBingo.h"
#include "debug/dbgHit.h"
#include "debug/dbgMenu.h"
#include "debug/dbgModelMenu.h"
#include "debug/movTest.h"
#include "facility/fclPersona.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldAutoMap.h"
#include "menu/menuCommon.h"
#include "movie/movPlayer.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"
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
INCLUDE_ASM(movTestDrawPlayerPanel);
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
INCLUDE_ASM(movTestInitBgm);
INCLUDE_ASM(movTestDrawBgmEntry);
INCLUDE_ASM(movTestDrawPlayer);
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
