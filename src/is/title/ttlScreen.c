#include "common.h"
#include "battle/btlCmdMenu.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "lib/libm/libm.h"
#include "lib/sceGu/sceGuSetCallback2.h"
#include "menu/menuCommon.h"
#include "movie/movPlayer.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"
#include "title/ttlScreen.h"

INCLUDE_ASM(ttlInitWork);

void ttlSetStepFlag(void)
{
    ttlWork->stepFlagFlag = 1;
}

#ifdef NON_MATCHING
/* 59 of 168 words differ: 59 off: float literal relocs (lit_F* vs .rodata.cst4, needs data unit) plus loop head: ours hoists mtc1 zero out of the search loop, retail keeps it per iteration; for/while/goto-found tried; untested goto-loop in tmp/; y before speedY in source fixes store order */
void ttlAddParticle(s32 a1, s32 a2)
{
    ttlAddParticleWork_t *p = ttlWork->particles;
    s32 i;

    for (i = 0; i < 164; i++) {
        if (p->percent <= 0.0f) {
            break;
        }
        p++;
    }
    if (i == 164) {
        return;
    }
    p->x = ((f32)a1 + (f32)ttlRandBelow(16)) - 8.0f;
    p->y = ((f32)(a2 + 4) + (f32)ttlRandBelow(8)) - 4.0f;
    p->speedY = 0.32f;
    p->speed = (f32)ttlRandBelow(64) - 32.0f;
    p->accelY = (f32)(ttlRandBelow(160) + 1) / 1000.0f;
    p->scale = 2500;
    p->fade = (f32)(ttlRandBelow(153) + 102) / 24.0f;
    p->scaleStep = ttlRandBelow(120) + 120;
    if ((s32)p->speed) {
        p->speed = p->speed / 45.0f;
    }
    p->percent = 255.0f;
}
#else
INCLUDE_ASM(ttlAddParticle);
#endif

#ifdef NON_MATCHING
/* 192 of 224 words differ: retest */
void ttlUpdateParticles(void)
{
    f32 inc;
    f32 angle;
    s32 x;
    s32 y;
    s32 dx;
    s32 i;
    f32 off;
    ttlAddParticleWork_t *p;
    f32 alpha;

    ttlWork->animTimer = (s32)((sysGetFrameInterval() ? 2.0f : 1.0f) + (f32)(s32)ttlWork->animTimer);
    if (ttlWork->animTimer >= 24) {
        ttlWork->animTimer = 0;
    }
    inc = sysGetFrameInterval() ? 25.5f : 12.75f;
    if (!ttlWork->particlesFlag) {
        ttlWork->emitterAlpha = inc + ttlWork->emitterAlpha;
        if (ttlWork->emitterAlpha > 255.0f) {
            ttlWork->particlesFlag = 1;
            ttlWork->emitterAlpha = 255.0f;
        }
    }
    sysGetFrameInterval();
    angle = 180.0f;
    if (ttlWork->emitterAngle >= 180.0f) {
        angle = ttlWork->emitterAngle - 0.45f;
    }
    ttlWork->emitterAngle = angle;
    if (!ttlWork->followCursor) {
        angle = ttlWork->emitterAngle * 0.0174532f;
        ttlWork->savedEmitterX = cosf(angle) * 128.0f + 284.0f - 24.0f;
        ttlWork->emitterY = sinf(angle) * -128.0f + 95.0f - 24.0f - 24.0f;
    } else {
        x = (s32)ttlWork->savedEmitterX;
        y = (s32)ttlWork->emitterY;
        if (x < 0) {
            ttlWork->savedEmitterX = 0;
        }
        if (y < 0) {
            ttlWork->emitterY = 0;
        }
        if (x + 48 >= 480) {
            ttlWork->savedEmitterX = 432.0f;
        }
        if (y + 48 >= 272) {
            ttlWork->emitterY = 224.0f;
        }
    }
    dx = (ttlWork->flags & 0x80) ? 6 : -6;
    for (i = 0; i < 164; i++) {
        p = &ttlWork->particles[i];
        if (p->percent > 0.0f) {
            p->x = p->x + p->speed;
            p->y = p->y + p->speedY;
            p->speedY = p->speedY + p->accelY;
            p->scale = p->scale + p->scaleStep;
            if (p->percent < 172.0f && p->scale > 20000) {
                p->scale = 20000;
            }
            alpha = p->percent - p->fade;
            p->percent = alpha;
            if (alpha <= 0.0f) {
                p->percent = 0.0f;
            }
        }
    }
    off = (f32)dx;
    ttlAddParticle((s32)(ttlWork->savedEmitterX + 24.0f + off), (s32)(ttlWork->emitterY + 24.0f + 16.0f));
    if (ttlRandBelow(2) == 1) {
        ttlAddParticle((s32)(off + (ttlWork->savedEmitterX + 24.0f)), (s32)(ttlWork->emitterY + 24.0f + 16.0f));
    }
}
#else
INCLUDE_ASM(ttlUpdateParticles);
#endif

void ttlUpdateLogoMoves(void)
{
    s32 a;
    s32 b;

    if (ttlWork->logoMovesFlag != 1) {
        a = menuMoveUpdate(5, &ttlWork->move);
        b = menuMoveUpdate(5, &ttlWork->moveB);
        ttlWork->logoTimer++;
        if ((a | b) == 0) {
            ttlWork->logoMovesFlag = 1;
            ttlWork->logoTimer = 20;
        }
    }
}

#ifdef NON_MATCHING
/* 4 of 32 words differ: 4 words off: literal symbol names lit_Fm2/D_08C1198C vs .rodata.cst4, plus first float load; void proto fix */
void ttlUpdateFadeIn(void)
{
    f32 step;
    s32 v;

    if (sysGetFrameInterval()) {
        step = -2.0f;
    } else {
        step = -1.0f;
    }
    if (ttlWork->fadeInFlag != 1) {
        v = (s32)(step + (f32)(s32)ttlWork->fadeAlpha);
        ttlWork->fadeAlpha = v;
        if (v < 0) {
            ttlWork->fadeAlpha = 0;
            ttlWork->fadeInFlag = 1;
            ttlWork->fadeInUpdateFadeInFlag = 1;
        }
    }
}
#else
INCLUDE_ASM(ttlUpdateFadeIn);
#endif

void ttlUpdateItemMoves(void)
{
    s32 busy = 0;
    s32 i;

    if (ttlWork->layerFlags[7] != 1) {
        for (i = 0; i < 6; i++) {
            busy |= menuMoveUpdate(5, &ttlWork->itemMoves[i]);
        }
        if (busy == 0) {
            ttlWork->layerFlags[7] = 1;
            ttlWork->menuReady = 1;
        } else {
            ttlWork->menuReady = 0;
        }
    }
}

#ifdef NON_MATCHING
/* 43 of 57 words differ: nonmatch 43: two ifs (<= 0 sets flag, > 0 updates) matches the asm shape; angle kept in a local; f0/f1 and f20 register choice differs */
void ttlUpdateFlash(void)
{
    f32 step;
    f32 angle;
    f32 rad;
    f32 cur = ttlWork->flashAngle;

    if (cur <= 0.0f) {
        ttlWork->flag = 0;
    }
    if (cur > 0.0f) {
        if (sysGetFrameInterval()) {
            step = 2.0f;
        } else {
            step = 1.0f;
        }
        angle = cur + step * -11.25f;
        rad = angle * 0.017453199f;
        ttlWork->flashAngle = angle;
        ttlWork->flashX = cosf(rad) * 128.0f + 289.0f;
        ttlWork->flashY = sinf(rad) * -128.0f + 135.0f;
    }
}
#else
INCLUDE_ASM(ttlUpdateFlash);
#endif

void ttlUpdateCursorMove(void)
{
    if (ttlWork->itemMovesFlag != 0) {
        if (menuMoveUpdate(5, &ttlWork->moveC) == 0) {
            ttlWork->followCursor = 1;
        }
    }
}

#ifdef NON_MATCHING
/* 140 of 152 words differ: 142 off: header gaps ttlWork_t.animTimer s32 (signed /6) and .flags s8 (lb, bltz); float literal relocs; frames are two local s32[4] arrays (sp+0, sp+0x10); x/y kept as s32 then cvt at the call; loop uses p = &ttlWork->particles[i] reloaded each iteration, retail has one byte-offset induction var (limit 0x1710), ours still saves 2 more s regs */
void ttlDrawParticles(void)
{
    u32 alpha = ttlWork->emitterAlpha;
    s32 x = ttlWork->savedEmitterX;
    s32 y = ttlWork->emitterY;
    s32 timer = ttlWork->animTimer;
    s32 flags = ttlWork->flags;
    s32 framesA[4] = { 0, 48, 96, 48 };
    s32 framesB[4] = { 144, 192, 240, 192 };
    s32 frame = 0;
    s32 i;
    ttlAddParticleWork_t *p;

    if (timer != 0) {
        frame = timer / 6;
    }
    if (flags & 0x80) {
        frame = framesA[frame];
    } else {
        frame = framesB[frame];
    }
    drawCmdCreateSpriteDstAlpha(ttlWork->particlesValue, 0x14, (alpha << 24) | 0xFFFFFF, (f32)frame, 0.0f, 48.0f,
                                48.0f, (f32)x, (f32)y);
    for (i = 0; i < 164; i++) {
        p = &ttlWork->particles[i];
        if (p->percent / 100.0f <= 1.0f) {
            continue;
        }
        drawCmdCreateSpriteScaledProc(ttlWork->particlesValueB, 0x15, ((u32)p->percent << 24) | 0xFFFFFF, 0.0f, 0.0f,
                                      24.0f, 24.0f, (f32)(s32)p->x, (f32)(s32)p->y, (f32)(p->scale / 100));
    }
}
#else
INCLUDE_ASM(ttlDrawParticles);
#endif

#ifdef NON_MATCHING
/* 470 of 570 words differ: nonmatch 472 of 570 words (4 reg-only), size 531 vs 570, frame 64 vs retail 112 (more float call args live); compiles against current headers with fldLocation.sysModeTitleFlagD; switch (i) over layerFlags needs a jump table (data unit); not tuned (over 150 words, more than 30% off) */
void ttlDraw(void)
{
    s32 i;

    if (ttlLoading) {
        return;
    }
    if (menuGetBgOn()) {
        return;
    }
    if (!fldLocation.sysModeTitleFlagD) {
        ttlDrawUnread = 1;
        drawCmdCreateSprite(ttlWork->valueJ, 16, ((s32)ttlWork->bootAlpha << 24) | 0xFFFFFF, 0.0f, 0.0f, 480.0f,
                            272.0f, 0.0f, 0.0f);
        return;
    }
    if (ttlState == 1) {
        drawCmdCreateSprite(ttlWork->valueH, 16, ((s32)ttlWork->firstAlpha << 24) | 0xFFFFFF, 0.0f, 0.0f, 288.0f,
                            80.0f, 96.0f, 96.0f);
        return;
    }
    if (ttlState == 2) {
        drawCmdCreateSprite(ttlWork->valueI, 16, ((s32)ttlWork->secondAlpha << 24) | 0xFFFFFF, 0.0f, 0.0f, 480.0f,
                            272.0f, 0.0f, 0.0f);
        return;
    }
    if (ttlCursor == 7) {
        drawCmdCreateSprite(ttlWork->valueG, 16, ((s32)ttlWork->extraAlpha << 24) | 0xFFFFFF, 0.0f, 0.0f, 480.0f,
                            272.0f, 0.0f, 0.0f);
        return;
    }
    if (ttlMenuHidden) {
        return;
    }
    if (ttlCursor == 6) {
        for (i = 0; i < 3; i++) {
            drawCmdCreateSprite(ttlWork->valueD, 32, -1, ttlDrawBufB[i][0], ttlDrawBufB[i][1], ttlDrawBufB[i][2],
                                ttlDrawBufB[i][3], (s16)(ttlWork->movesB[i].x >> 16), (s16)(ttlWork->movesB[i].y >> 16));
        }
    }
    for (i = 0; i < 8; i++) {
        if (!ttlWork->layerFlags[i]) {
            continue;
        }
        switch (i) {
        case 2:
            ttlDrawParticles();
            break;
        case 3: {
            s32 layer = 32;
            s32 iconLayer = 25;

            if (ttlWork->fadeInFlag) {
                layer = 40;
                iconLayer = 33;
            }
            drawCmdCreateSprite(ttlWork->pictures, layer, -1, 0.0f, 0.0f, 264.0f, 37.0f, (s16)(ttlWork->move.x >> 16),
                                (s16)(ttlWork->move.y >> 16));
            drawCmdCreateSprite(ttlWork->valueB, 35, -1, 0.0f, 0.0f, 264.0f, 10.0f, (s16)(ttlWork->move.x >> 16),
                                ((s16)(ttlWork->move.y >> 16)) + 37);
            drawCmdCreateSprite(ttlWork->value, iconLayer, ((255 * ((s16)(ttlWork->moveB.alpha >> 16)) / 100) << 24) | 0xFFFFFF,
                                0.0f, 0.0f, 60.0f, 60.0f, (s16)(ttlWork->moveB.x >> 16), (s16)(ttlWork->moveB.y >> 16));
            break;
        }
        case 4: {
            s32 color = (255 * ttlWork->fadeAlpha / 100) << 24;
            f32 x;
            s32 alpha;

            menuDrawRect(34, 0, 0, 480, 272, color, color, color, color);
            drawCmdCreateSprite(ttlWork->valueC, 38, -1, 0.0f, 0.0f, 480.0f, 272.0f, 0.0f, 0.0f);
            drawCmdCreateSprite(ttlWork->valueE, 37, -1, 0.0f, 0.0f, 480.0f, 272.0f, 0.0f, 0.0f);
            x = ttlWork->savedEmitterX;
            if (x > 56.0f) {
                alpha = 0;
                if (x <= 224.0f) {
                    alpha = (168.0f - (x - 56.0f)) * 0.3f;
                }
            } else {
                alpha = 50;
            }
            drawCmdCreateSpriteDstAlpha(ttlWork->valueF, 36, ((255 * alpha / 100) << 24) | 0xFFFFFF, 0.0f, 0.0f,
                                        224.0f, 272.0f, 0.0f, 0.0f);
            break;
        }
        case 5: {
            s32 j;

            for (j = 0; j < 6; j++) {
                drawCmdCreateSprite(ttlWork->valueD, 32, -1, ttlDrawBuf[j][0], ttlDrawBuf[j][1], ttlDrawBuf[j][2],
                                    ttlDrawBuf[j][3], (s16)(ttlWork->itemMoves[j].x >> 16), (s16)(ttlWork->itemMoves[j].y >> 16));
            }
            break;
        }
        case 6:
            if (ttlWork->flag) {
                drawCmdCreateSpriteScaledProc(ttlWork->flashPicture, 39, -1, 0.0f, 0.0f, 32.0f, 32.0f,
                                              ttlWork->flashX, ttlWork->flashY, 400.0f);
            }
            break;
        case 7:
            if (ttlWork->itemMovesFlag) {
                menuDrawLine(32, (s16)(ttlWork->moveC.x >> 16), (s16)(ttlWork->moveC.y >> 16), 480, (s16)(ttlWork->moveC.y >> 16),
                             0xFF000000, 0xFF000000);
            }
            break;
        }
    }
    if (ttlMenuReady) {
        s32 help;

        switch (ttlCursor) {
        case 0:
            help = 0;
            break;
        case 1:
            help = 1;
            break;
        case 2:
            help = 2;
            if (sysCheckMusicFlag()) {
                help = 8;
            }
            break;
        case 3:
            help = 4;
            if (!sysCheckMusicFlag()) {
                help = 3;
            }
            break;
        case 4:
            help = 5;
            break;
        case 5:
            help = 6;
            break;
        case 6:
            help = 7;
            break;
        default:
            goto noHelp;
        }
        fontDrawStrRight(ttlHelpTextTable[help], 470, 256, 14, 14, 32, 0xFF000000, -1, 30);
    noHelp:;
    }
    if (ttlWork->menuReady) {
        if (ttlCursor == 6) {
            menuDrawRect(31, 463, ttlSubCursor * 15 + 204, 8, 8, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000);
            menuDrawRect(31, 464, ttlSubCursor * 15 + 205, 6, 6, 0xFF1010D8, 0xFF1010D8, 0xFF1010D8, 0xFF1010D8);
        } else {
            menuDrawRect(31, 463, ttlCursor * 15 + 159, 8, 8, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000);
            menuDrawRect(31, 464, ttlCursor * 15 + 160, 6, 6, 0xFF1010D8, 0xFF1010D8, 0xFF1010D8, 0xFF1010D8);
        }
    }
    if (ttlCursor == 5) {
        menuDialogDraw(16);
    }
}
#else
INCLUDE_ASM(ttlDraw);
#endif

INCLUDE_ASM(ttlInitConfigWin);
INCLUDE_ASM(ttlUpdateConfigWin);
INCLUDE_ASM(ttlDrawConfigWin);
INCLUDE_ASM(ttlDrawInstall);

#ifdef NON_MATCHING
/* 160 of 139 words differ: retest */
void ttlPlayMovie(s32 index)
{
    ttlMovieEntry_t *entry;
    u32 w;
    u32 h;
    f32 x;
    f32 y;

    sysSetImageFlag(index);
    entry = &ttlMovieTable[index];
    w = entry->width;
    h = entry->height;
    sysScaleMovieSize(&w, &h);
    movSetRingbufferBlocks(16, 90);
    x = 240 - w / 2;
    movPreparePlay(entry->arg1, entry->arg2, 14, entry->arg3, entry->arg4, entry->width, entry->height);
    y = 136 - h / 2;
    drawFadeInBlack(16);
    drawFadeWait();
    do {
        sysWaitFrame(0);
        if (!movPlayIndex(entry->index, x, y, w, h)) {
            drawFadeOutBlack(16);
            drawFadeWait();
            return;
        }
    } while (!sysPadCheckTrigger(0x10) && !sysPadCheckTrigger(0x40) && !sysPadCheckTrigger(0x80)
             && !sysPadCheckTrigger(0x20) && !sysPadCheckTrigger(0x2000) && !sysPadCheckTrigger(0x4000)
             && !sysPadCheckTrigger(0x8000) && !sysPadCheckTrigger(0x1000) && !sysPadCheckTrigger(8)
             && !sysPadCheckTrigger(1) && !sysPadCheckTrigger(0x200) && !sysPadCheckTrigger(0x100));
    movClearAbortReq();
    drawFadeOutBlack(16);
    do {
        sysWaitFrame(0);
    } while (movPlayIndex(entry->index, x, y, w, h));
    drawFadeWait();
}
#else
INCLUDE_ASM(ttlPlayMovie);
#endif

void ttlSetReturnFlag(void)
{
    ttlReturnFlag = 1;
}

INCLUDE_ASM(ttlUpdateInstallParticles);
INCLUDE_ASM(sysModeTitle);
INCLUDE_ASM(ttlOpenExtraWin);
INCLUDE_ASM(ttlUpdateExtraWin);

void ttlUpdateExtraWinNop(void)
{
}

INCLUDE_ASM(ttlInitExtraWin);

s32 ttlUpdateExtraWinOpen(menuWin_t *win)
{
    s32 result;
    s32 updated;

    updated = menuWinUpdateOpen(win);
    result = menuUpdateBarMoves();
    if (!(updated | result)) {
        menuWinSetUpdate(win->index, ttlUpdateExtraWinSelect);
        win->input = 1;
        return 1;
    }
    return result;
}

void ttlStartStoreCheck(void)
{
    ttlStoreCheckActive = 1;
    ttlStoreState[0] = 0;
}

INCLUDE_ASM(ttlDrawExtraWin);
INCLUDE_ASM(ttlUpdateStoreCheck);
INCLUDE_ASM(ttlDrawPageHelp);
INCLUDE_ASM(ttlUpdateExtraWinSelect);

void ttlQuestNetStateNopId0(void)
{
}

INCLUDE_ASM(ttlQuestNetInitReceive);

void ttlQuestNetStateNopId2(void)
{
}

INCLUDE_ASM(ttlQuestNetLoadData);
INCLUDE_ASM(ttlQuestNetStateTableWaitId4);

void ttlQuestNetStateNopId12(void)
{
}

INCLUDE_ASM(ttlQuestNetStateTableSetId13);
INCLUDE_ASM(ttlQuestNetReceive);

void menuDialogSetMessageNoDim(void)
{
    menuDialogSetMessageOnly();
    menuDialogSetNoDim();
}

INCLUDE_ASM(ttlQuestNetConfirmDone);

void ttlQuestNetStateTableSetId22(void)
{
    btlMoveWork->questNetFlagB = 0;
}

INCLUDE_ASM(ttlQuestNetSaveData);

void ttlQuestNetStateTableProcId26(void)
{
    menuDialogInitYesNo(1);
    menuDialogSetNoDim();
}

INCLUDE_ASM(ttlQuestNetStateTableSetId29);

void menuDialogSetMessageNoDim_0(void)
{
    menuDialogSetMessageOnly();
    menuDialogSetNoDim();
}

INCLUDE_ASM(ttlQuestNetStateTableProcId32);

void ttlQuestNetStateNopId33(void)
{
}

INCLUDE_ASM(ttlQuestNetDraw);
INCLUDE_ASM(ttlQuestNetStopTransfer);

void ttlQuestNetStateId28(void)
{
    ttlQuestNetStopTransfer();
}

void ttlQuestNetStateId24(void)
{
    ttlQuestNetStopTransfer();
}

INCLUDE_ASM(ttlQuestNetStateIdProc);
INCLUDE_ASM(ttlQuestNetStateTableProcId6);
INCLUDE_ASM(ttlQuestNetStateTableInitId20);
INCLUDE_ASM(ttlQuestNetStateTableSetId25);
INCLUDE_ASM(ttlQuestNetPlayerNotFound);
INCLUDE_ASM(ttlQuestNetError);
INCLUDE_ASM(ttlQuestNetSelect);
INCLUDE_ASM(ttlQuestNetNicknameNotice);
INCLUDE_ASM(ttlQuestNetStateTableDrawId21);
INCLUDE_ASM(ttlQuestNetSearch);
INCLUDE_ASM(ttlQuestNetPlayerFound);
INCLUDE_ASM(ttlQuestNetSend);
INCLUDE_ASM(ttlQuestNetInit);
INCLUDE_ASM(ttlQuestNetWaitSearch);
INCLUDE_ASM(ttlQuestNetRequestFrom);
INCLUDE_ASM(ttlQuestNetWaitSend);
INCLUDE_ASM(ttlQuestNetWaitReceive);

void *j_memset(void *s, s32 c, size_t n)
{
    return memset(s, c, n);
}

void *j_memcpy(void *a1, const void *a2, size_t a3)
{
    return memcpy(a1, a2, a3);
}

s32 ttlQuestNetRequestFromRet0(s32 a1)
{
    return 0;
}

void ttlQuestNetRequestFromNop(void)
{
}

void sysRandPreNop(void)
{
}

INCLUDE_ASM(sysRandSeeded);
INCLUDE_ASM(sysRandSeededRun);
INCLUDE_ASM(sysRandSeededProc);
INCLUDE_ASM(sysRandProc);
INCLUDE_ASM(sysRandProcB);

#ifdef NON_MATCHING
/* 20 of 16 words differ: s32 per header; u32 breaks signed % callers */
s32 sysRand(void)
{
  u32 hi;
  u32 v0;

  v0 = 711800410;
  if ( sysRandSeed )
  {
    hi = (u32)(41 * sysRandSeed) >> 16;
    v0 = hi | ((41 * sysRandSeed + hi) << 16);
  }
  sysRandSeed = v0;
  return v0 >> 1;
}
#else
INCLUDE_ASM(sysRand);
#endif

INCLUDE_ASM(btlResultStopTimerProc);
INCLUDE_ASM(sysRandProcC);
INCLUDE_ASM(btlResultStartTimerProc);

s32 j_fileGetBnpBusy(void)
{
    return fileGetBnpBusy();
}

void sysRandNop(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5)
{
}

void sysRandNopB(void)
{
}

void sysRandNopC(void)
{
}

void sysRandNopD(void)
{
}

void sysRandNopE(s32 a1, s32 a2, s32 a3)
{
}

INCLUDE_ASM(comUpdateLoadQueueProc);
