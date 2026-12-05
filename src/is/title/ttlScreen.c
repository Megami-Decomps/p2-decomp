#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "camp/cmpSkill.h"
#include "camp/cmpTop.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "debug/dbgHit.h"
#include "debug/dbgMenu.h"
#include "debug/movTest.h"
#include "effect/efcBufu.h"
#include "effect/efcEclipseMirror.h"
#include "effect/efcGry.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcStagnantAir.h"
#include "effect/efcSummonGuards.h"
#include "facility/fclPersona.h"
#include "field/fldGroup.h"
#include "field/fldQuest.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "lib/libm/libm.h"
#include "menu/menuCommon.h"
#include "menu/menuWin.h"
#include "menu/mmpAnalyzeMember.h"
#include "movie/movPlayer.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "store/storeNet.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"
#include "title/ttlScreen.h"

static inline qstSceneItemWork_t *ttlQuestNetWaitCountdown(qstSceneItemWork_t *work)
{
    while ((s32)--work->count >= 0) {
        sysWaitFrame(0);
        work = btlMoveWork;
    }
    return work;
}

static inline s32 ttlAnalogX(void)
{
    if ((u32)sysPadGetAnalogX() < 128) {
        return ((u32)sysPadGetAnalogX() >> 4) - 7;
    }
    return ((u32)sysPadGetAnalogX() >> 4) - 8;
}
static inline s32 ttlAnalogY(void)
{
    if ((u32)sysPadGetAnalogY() < 128) {
        return ((u32)sysPadGetAnalogY() >> 4) - 7;
    }
    return ((u32)sysPadGetAnalogY() >> 4) - 8;
}
static inline void ttlRunLayers(void)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        if (ttlWork->layerFlags[i] == 1) {
            ttlWork->layerFuncs[i]();
        }
    }
}
static inline void ttlDrawInstallChoice(s32 choice, s32 *blink)
{
    if (choice) {
        menuDrawPanelBg(15, 210, 154, 60, 19, *blink, 2);
        fontDrawStr(sysModeTitleMesYes, 227, 136, 14, 14, 14, -1, -1, 32);
        fontDrawStr(sysModeTitleMesNo, 221, 155, 14, 14, 14, 0xFF27E072, -1, 32);
    } else {
        menuDrawPanelBg(15, 210, 135, 60, 19, *blink, 2);
        fontDrawStr(sysModeTitleMesYes, 227, 136, 14, 14, 14, 0xFF27E072, -1, 32);
        fontDrawStr(sysModeTitleMesNo, 221, 155, 14, 14, 14, -1, -1, 32);
    }
    menuUpdateCursorBlink(blink);
}
static inline s32 ttlUpdateInstallChoice(s32 choice)
{
    if (sysPadCheckRepeat(0x10)) {
        --choice;
        if (choice < 0) {
            choice = 0;
            if (!menuGetCursorRepeat()) {
                sndPlaySe(0, 2);
                choice = 1;
            }
        } else {
            sndPlaySe(0, 2);
        }
    } else if (sysPadCheckRepeat(0x40)) {
        ++choice;
        if (choice >= 2) {
            choice = 1;
            if (!menuGetCursorRepeat()) {
                sndPlaySe(0, 2);
                choice = 0;
            }
        } else {
            sndPlaySe(0, 2);
        }
    } else if (sysPadCheckRepeat(0x80)) {
        if (choice != 0) {
            sndPlaySe(0, 2);
            choice = 0;
        }
    } else if (sysPadCheckRepeat(0x20)) {
        if (choice != 1) {
            sndPlaySe(0, 2);
            choice = 1;
        }
    } else {
        menuUpdateCursorRepeat();
        return choice;
    }
    menuSetCursorRepeat(1);
    return choice;
}
static inline void ttlResetInstallParticles(void)
{
    ttlAddParticleWork_t *particle = ttlWork->particles;
    s32 i;

    for (i = 0; i < 164; i++, particle++) {
        particle->percent = 0.0f;
        particle->scale = 1;
        particle->scaleStep = 100;
    }
}
static inline f32 ttlInstallStep(f32 diff)
{
    if (diff < 4.0f) {
        return 0.2f;
    }
    if (diff < 8.0f) {
        return 0.3f;
    }
    if (diff < 12.0f) {
        return 0.5f;
    }
    return 0.8f;
}
static inline void ttlFollowInstallPath(ttlWork_t *work, f32 *xOut, f32 *yOut)
{
    ttlInstallPath_t path = sysModeTitleInitB;
    s32 index = work->modeTitleCount;
    s32 next = index + 1;
    f32 x = work->savedEmitterX - 2.0f;
    f32 y;
    f32 target;

    work->savedEmitterX = x;
    if (x <= path.points[next].x) {
        work->modeTitleCount = next;
        index = next;
        if (next >= 9) {
            work->modeTitleCount = 0;
            index = 0;
        }
    }
    target = path.points[index + 1].y;
    y = work->emitterY;
    if (target < y) {
        y -= ttlInstallStep(y - target);
        work->emitterY = y;
        if (y < target) {
            y = target;
            work->emitterY = target;
        }
    } else if (y < target) {
        y += ttlInstallStep(target - y);
        work->emitterY = y;
        if (target < y) {
            y = target;
            work->emitterY = target;
        }
    }
    *xOut = x;
    *yOut = y;
}

INCLUDE_DATA(D_08C24B44);
INCLUDE_DATA(sndSema);
INCLUDE_DATA(lit_F270_08c1190c);
INCLUDE_DATA(lit_F0p0174532_08c11910);
INCLUDE_DATA(lit_F128_08c11914);
INCLUDE_DATA(lit_F284_08c11918);
INCLUDE_DATA(lit_F85_08c1191c);
INCLUDE_DATA(lit_F180_08c11920);

INCLUDE_ASM(ttlInitWork);

void ttlSetStepFlag(void)
{
    ttlWork->stepFlagFlag = 1;
}

void ttlAddParticle(s32 a1, s32 a2)
{
    ttlAddParticleWork_t *particles = ttlWork->particles;
    s32 i;

    for (i = 0; i < 164; i++) {
        ttlAddParticleWork_t *p = &particles[i];

        if (p->percent <= 0.0f) {
            p->x = ((f32)a1 + (f32)ttlRandBelow(16)) - 8.0f;
            p->y = ((f32)(a2 + 4) + (f32)ttlRandBelow(8)) - 4.0f;
            p->speedY = 0.32f;
            p->speed = (f32)ttlRandBelow(64) - 32.0f;
            p->accelY = (f32)(ttlRandBelow(160) + 1) / 1000.0f;
            p->fade = (f32)(ttlRandBelow(153) + 102) / 24.0f;
            p->scale = 2500;
            p->scaleStep = ttlRandBelow(120) + 120;
            if ((s32)p->speed) {
                p->speed = p->speed / 45.0f;
            }
            p->percent = 255.0f;
            break;
        }
    }
}

static inline ttlAddParticleWork_t *ttlParticleAt(s32 i, ttlWork_t *work)
{
    return work->particles + i;
}

void ttlUpdateParticles(void)
{
    f32 inc;
    ttlWork_t *work;
    f32 maxAlpha;
    f32 angle;
    s32 x;
    s32 y;
    s32 dx;
    s32 i;

    ttlWork->animTimer = (s32)((sysGetFrameInterval() ? 2.0f : 1.0f) + (f32)(s32)ttlWork->animTimer);
    if (ttlWork->animTimer >= 24) {
        ttlWork->animTimer = 0;
    }
    inc = sysGetFrameInterval() ? 25.5f : 12.75f;
    if (!ttlWork->particlesFlag) {
        maxAlpha = 255.0f;
        ttlWork->emitterAlpha = inc + ttlWork->emitterAlpha;
        if (maxAlpha < ttlWork->emitterAlpha) {
            ttlWork->emitterAlpha = maxAlpha;
            ttlWork->particlesFlag = 1;
        }
    }
    sysGetFrameInterval();
    work = ttlWork;
    if (work->emitterAngle < 180.0f) {
        work->emitterAngle = 180.0f;
    } else {
        work->emitterAngle -= 0.45f;
    }
    if (!work->followCursor) {
        angle = work->emitterAngle;
        angle *= 0.0174532f;
        work->savedEmitterX = cosf(angle) * 128.0f + 284.0f - 24.0f;
        work->emitterY = sinf(angle) * -128.0f + 95.0f - 24.0f - 24.0f;
    } else {
        x = (s32)work->savedEmitterX;
        y = (s32)work->emitterY;
        if (x < 0) {
            work->savedEmitterX = 0;
        }
        if (y < 0) {
            work->emitterY = 0;
        }
        if (x + 48 >= 480) {
            work->savedEmitterX = 432.0f;
        }
        if (y + 48 >= 272) {
            work->emitterY = 224.0f;
        }
    }
    dx = (work->flags & 0x80) ? 6 : -6;
    for (i = 0; i < 164; i++) {
        ttlAddParticleWork_t *p = ttlParticleAt(i, work);
        f32 alpha;

        if (p->percent <= 0.0f) {
            continue;
        }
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
    ttlAddParticle((s32)((work->savedEmitterX + 24.0f) + (f32)dx), (s32)(work->emitterY + 24.0f + 16.0f));
    if (ttlRandBelow(2) == 1) {
        ttlWork_t *next = ttlWork;
        f32 emitX = next->savedEmitterX + 24.0f;
        f32 emitY = next->emitterY + 24.0f;
        ttlAddParticle((s32)((f32)dx + emitX), (s32)(emitY + 16.0f));
    }
}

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

INCLUDE_DATA(lit_F2_08c11990);
INCLUDE_DATA(lit_F1_08c11994);
INCLUDE_DATA(lit_Fm11p25_08c11998);
INCLUDE_DATA(lit_F0p0174532_08c1199c);
INCLUDE_DATA(lit_F128_08c119a0);
INCLUDE_DATA(lit_F289_08c119a4);
INCLUDE_DATA(lit_Fm128_08c119a8);
INCLUDE_DATA(lit_F135_08c119ac);

#ifdef NON_MATCHING
/* 36 real diffs: reloading the angle after the interval call matches the test registers, but GCC folds the two step multiplications into its literal loads and shifts the remaining schedule */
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
        step = 1.0f;
        if (sysGetFrameInterval()) {
            step = 2.0f;
        }
        angle = ttlWork->flashAngle + step * -11.25f;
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

INCLUDE_DATA(lit_InitDrawParticles_08bf54e0);
INCLUDE_DATA(lit_InitDrawParticles_08bf54f0);
INCLUDE_DATA(lit_F2147483600_08c119b0);
INCLUDE_DATA(lit_F48_08c119b4);
INCLUDE_DATA(lit_F100_08c119b8);
INCLUDE_DATA(lit_F1_08c119bc);
INCLUDE_DATA(lit_F24_08c119c0);

#ifdef NON_MATCHING
/* 64 real diffs: particle draw-loop scheduling and float register allocation; emitter path recovered */
void ttlDrawParticles(void)
{
    ttlWork_t *work = ttlWork;
    s32 x = work->savedEmitterX;
    s32 y = work->emitterY;
    u32 alpha = work->emitterAlpha;
    s32 timer = work->animTimer;
    s8 flags = work->flags;
    s32 framesA[4] = { 0, 48, 96, 48 };
    s32 framesB[4] = { 144, 192, 240, 192 };
    s32 frame = 0;
    s32 i;

    if (timer != 0) {
        frame = timer / 6;
    }
    if (flags < 0) {
        goto firstFrames;
    }
    frame = framesB[frame];

drawEmitter:
    drawCmdCreateSpriteDstAlpha(work->particlesValue, 0x14, (alpha << 24) | 0xFFFFFF, (f32)frame, 0.0f, 48.0f,
                                48.0f, (f32)x, (f32)y);
    i = 0;
    do {
        ttlWork_t *current = ttlWork;
        ttlAddParticleWork_t *particle = ttlParticleAt(i, current);
        f32 percent = particle->percent;
        f32 px, py;
        s32 picture;
        u32 particleAlpha;
        if (percent / 100.0f <= 1.0f) {
            continue;
        }
        px = (s32)particle->x;
        py = (s32)particle->y;
        picture = current->particlesValueB;
        particleAlpha = percent;
        drawCmdCreateSpriteScaledProc(picture, 0x15, (particleAlpha << 24) | 0xFFFFFF, 0.0f, 0.0f,
                                      24.0f, 24.0f, px, py, (f32)(particle->scale / 100));
    } while (++i != 164);
    return;

firstFrames:
    frame = framesA[frame];
    goto drawEmitter;
}
#else
INCLUDE_ASM(ttlDrawParticles);
#endif

INCLUDE_DATA(ttlDrawBuf);
INCLUDE_DATA(ttlDrawBufB);
INCLUDE_DATA(ttlHelpTextTable);

void ttlDraw(void)
{
    u32 i;

    if (ttlLoading) {
        return;
    }
    if (menuGetBgOn()) {
        return;
    }
    if (!fldLocation.sysModeTitleFlagD) {
        s32 picture = ttlWork->valueJ;
        u32 color = ((u32)(s32)ttlWork->bootAlpha << 24) | 0xFFFFFF;
        ttlDrawUnread = 1;
        drawCmdCreateSprite(picture, 16, color, 0.0f, 0.0f, 480.0f, 272.0f, 0.0f, 0.0f);
        return;
    }
    if (ttlState == 1) {
        drawCmdCreateSprite(ttlWork->valueH, 16, ((u32)(s32)ttlWork->firstAlpha << 24) | 0xFFFFFF, 0.0f, 0.0f, 288.0f,
                            80.0f, 96.0f, 96.0f);
        return;
    }
    if (ttlState == 2) {
        drawCmdCreateSprite(ttlWork->valueI, 16, ((u32)(s32)ttlWork->secondAlpha << 24) | 0xFFFFFF, 0.0f, 0.0f, 480.0f,
                            272.0f, 0.0f, 0.0f);
        return;
    }
    if (ttlCursor == 7) {
        drawCmdCreateSprite(ttlWork->valueG, 16, ((u32)(s32)ttlWork->extraAlpha << 24) | 0xFFFFFF, 0.0f, 0.0f, 480.0f,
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
            s32 layer, iconLayer;
            f32 width = 264.0f;

            if (ttlWork->fadeInFlag == 0) {
                layer = 32;
                iconLayer = 25;
            } else {
                layer = 40;
                iconLayer = 33;
            }
            drawCmdCreateSprite(ttlWork->pictures, layer, -1, 0.0f, 0.0f, width, 37.0f, (s16)(ttlWork->move.x >> 16),
                                (s16)(ttlWork->move.y >> 16));
            drawCmdCreateSprite(ttlWork->valueB, 35, -1, 0.0f, 0.0f, width, 10.0f, (s16)(ttlWork->move.x >> 16),
                                ((s16)(ttlWork->move.y >> 16)) + 37);
            drawCmdCreateSprite(ttlWork->value, iconLayer,
                                ((u32)(255 * (s16)(ttlWork->moveB.alpha >> 16) / 100) << 24) | 0xFFFFFF,
                                0.0f, 0.0f, 60.0f, 60.0f, (s16)(ttlWork->moveB.x >> 16), (s16)(ttlWork->moveB.y >> 16));
            break;
        }
        case 4: {
            u32 color = (u32)(255 * ttlWork->fadeAlpha / 100) << 24;
            f32 x, width, height;
            s32 alpha;

            menuDrawRect(34, 0, 0, 480, 272, color, color, color, color);
            width = 480.0f;
            height = 272.0f;
            drawCmdCreateSprite(ttlWork->valueC, 38, -1, 0.0f, 0.0f, width, height, 0.0f, 0.0f);
            drawCmdCreateSprite(ttlWork->valueE, 37, -1, 0.0f, 0.0f, width, height, 0.0f, 0.0f);
            x = ttlWork->savedEmitterX;
            alpha = 50;
            if (!(x <= 56.0f)) {
                if (!(x <= 224.0f)) {
                    alpha = 0;
                } else {
                    alpha = (168.0f - (x - 56.0f)) * 0.3f;
                }
            }
            alpha = ((u32)alpha << 8) - alpha;
            color = ((u32)(alpha / 100) << 24) | 0xFFFFFF;
            drawCmdCreateSpriteDstAlpha(ttlWork->valueF, 36, color, 0.0f, 0.0f, 224.0f, 272.0f, 0.0f, 0.0f);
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
        ttlHelpTextTable_t helpText = ttlHelpTextTable;
        s32 help = -1;
        switch (ttlCursor) {
        case 0:
            help = 0;
            break;
        case 1:
            help = 1;
            break;
        case 2:
            help = sysCheckMusicFlag() != 1 ? 2 : 8;
            break;
        case 3:
            help = 3;
            if (sysCheckMusicFlag() == 1) {
                help = 4;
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
            break;
        }
        if (help >= 0) {
            fontDrawStrRight(helpText.text[help], 470, 256, 14, 14, 32, 0xFF000000, -1, 30);
        }
    }
    if (ttlWork->menuReady) {
        if (ttlCursor == 6) {
            menuDrawRect(31, 463, ttlSubCursor * 15 + 204, 8, 8, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000);
            menuDrawRect(31, 464, ttlSubCursor * 15 + 205, 6, 6, 0xFF1010D8, 0xFF1010D8, 0xFF1010D8, 0xFF1010D8);
        } else {
            s32 y = ttlCursor * 15 + 159;
            menuDrawRect(31, 463, y, 8, 8, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000);
            y = ttlCursor * 15 + 160;
            menuDrawRect(31, 464, y, 6, 6, 0xFF1010D8, 0xFF1010D8, 0xFF1010D8, 0xFF1010D8);
        }
    }
    if (ttlCursor == 5) {
        menuDialogDraw(16);
    }
}

INCLUDE_ASM(ttlInitConfigWin);
INCLUDE_ASM(ttlUpdateConfigWin);
INCLUDE_DATA(ttlConfigHelpTable);

INCLUDE_ASM(ttlDrawConfigWin);
INCLUDE_DATA(lit_F480_08c11a00);
INCLUDE_DATA(lit_F272_08c11a04);
INCLUDE_DATA(lit_F136_08c11a08);
INCLUDE_DATA(lit_F8_08c11a0c);
INCLUDE_DATA(lit_F12_08c11a10);
INCLUDE_DATA(lit_F434_08c11a14);
INCLUDE_DATA(lit_F116_08c11a18);
INCLUDE_DATA(lit_F30_08c11a1c);
INCLUDE_DATA(lit_F3p33_08c11a20);
INCLUDE_DATA(lit_F60_08c11a24);
INCLUDE_DATA(lit_F14_08c11a28);
INCLUDE_DATA(lit_F129_08c11a2c);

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

void ttlUpdateInstallParticles(void)
{
    f32 step = sysGetFrameInterval() ? 2.0f : 1.0f;
    ttlWork_t *work = ttlWork;
    s32 dx;
    s32 i;

    work->animTimer = (s32)(step + (f32)work->animTimer);
    if (work->animTimer >= 24) {
        work->animTimer = 0;
    }
    dx = work->flags < 0 ? 6 : -6;
    for (i = 0; i < 164; i++) {
        ttlAddParticleWork_t *p = ttlParticleAt(i, work);
        f32 alpha;

        if (p->percent <= 0.0f) {
            continue;
        }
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
    ttlAddParticle((s32)((work->savedEmitterX + 24.0f) + (f32)dx), (s32)(work->emitterY + 24.0f + 16.0f));
    if (ttlRandBelow(2) == 1) {
        ttlWork_t *next = ttlWork;
        f32 emitX = next->savedEmitterX + 24.0f;
        f32 emitY = next->emitterY + 24.0f;
        ttlAddParticle((s32)((f32)dx + emitX), (s32)(emitY + 16.0f));
    }
}

INCLUDE_DATA(ttlHelpText_CreateReceiveQuests);
INCLUDE_DATA(ttlHelpText_SelectBattleDifficulty);
INCLUDE_DATA(ttlHelpText_SaveInstallData);
INCLUDE_DATA(ttlHelpText_ChangeSettings);
INCLUDE_DATA(ttlHelpText_WatchMoviesSounds);
INCLUDE_DATA(ttlHelpText_WatchMovies);
INCLUDE_DATA(ttlHelpText_ReceiveQuests);
INCLUDE_DATA(ttlHelpText_StartFromSaveData);
INCLUDE_DATA(ttlHelpText_StartNewGame);
INCLUDE_DATA(sysModeTitleMesOverwrite);
INCLUDE_DATA(D_08C24FC3);
INCLUDE_DATA(sysModeTitleMesInstallExists);
INCLUDE_DATA(sysModeTitleMesNo);
INCLUDE_DATA(sysModeTitleMesYes);
INCLUDE_DATA(sysModeTitleMesInstallConfirm);
INCLUDE_DATA(sysModeTitleMesInstallSpace);
INCLUDE_DATA(sysModeTitleMesWarnEnd);
INCLUDE_DATA(D_08C25071);
INCLUDE_DATA(sysModeTitleMesPowerWarn);
INCLUDE_DATA(sysModeTitleMesStickWarn);
INCLUDE_DATA(sysModeTitleMesInstallTime);
INCLUDE_DATA(sysModeTitleMesLoadTime);
INCLUDE_DATA(sysModeTitleMesInstallUmd);
INCLUDE_DATA(sysModeTitleMesInstallBenefit);
INCLUDE_DATA(D_08C2519D);
INCLUDE_DATA(sysModeTitleMesInstallPrompt);
INCLUDE_DATA(ttlInstallCancelTable);
INCLUDE_DATA(ttlExtraText_ReceiveQuest);
INCLUDE_DATA(ttlExtraText_DistributeQuest);
INCLUDE_DATA(ttlExtraText_Nettowaaku);
INCLUDE_DATA(ttlExtraText_CreateQuest);
INCLUDE_DATA(sysModeTitleInitB);
INCLUDE_DATA(sysModeTitleBuf);
INCLUDE_DATA(lit_JtblModeTitle_08bf55e4);
INCLUDE_DATA(lit_JtblModeTitle_08bf5600);
INCLUDE_DATA(ttlSavedEmitterY);
INCLUDE_DATA(ttlSavedEmitterX);
INCLUDE_DATA(ttlInstallCancel);
INCLUDE_DATA(sysModeTitleUnread);
INCLUDE_DATA(ttlInstallActive);
INCLUDE_DATA(ttlSavedConfig);
INCLUDE_DATA(ttlDrawUnread);
INCLUDE_DATA(ttlSubCursorHeld);
INCLUDE_DATA(ttlCursorHeld);
INCLUDE_DATA(ttlIdleTimer);
INCLUDE_DATA(ttlMenuReady);
INCLUDE_DATA(ttlMenuHidden);
INCLUDE_DATA(ttlSubItemCount);
INCLUDE_DATA(ttlSubCursor);
INCLUDE_DATA(ttlLoading);
INCLUDE_DATA(ttlItemCount);
INCLUDE_DATA(ttlCursor);
INCLUDE_DATA(ttlState);
INCLUDE_DATA(ttlWork);
INCLUDE_DATA(ttlReturnFlag);
INCLUDE_DATA(lit_F17_08c11a44);
INCLUDE_DATA(lit_F255_08c11a48);
INCLUDE_DATA(lit_F2_08c11a4c);
INCLUDE_DATA(lit_F1_08c11a50);
INCLUDE_DATA(lit_F0p32_08c11a54);
INCLUDE_DATA(lit_F24_08c11a58);
INCLUDE_DATA(lit_F10_08c11a5c);
INCLUDE_DATA(lit_F4p25_08c11a60);
INCLUDE_DATA(lit_F2p833_08c11a64);
INCLUDE_DATA(lit_F6p4_08c11a68);
INCLUDE_DATA(lit_F547_08c11a6c);
INCLUDE_DATA(lit_F16_08c11a70);
INCLUDE_DATA(lit_F4_08c11a74);
INCLUDE_DATA(lit_F0p2_08c11a78);
INCLUDE_DATA(lit_F8_08c11a7c);
INCLUDE_DATA(lit_F0p3_08c11a80);
INCLUDE_DATA(lit_F12_08c11a84);
INCLUDE_DATA(lit_F0p5_08c11a88);
INCLUDE_DATA(lit_F0p8_08c11a8c);
INCLUDE_DATA(lit_F440_08c11a90);
INCLUDE_DATA(lit_Fm66_08c11a94);
INCLUDE_DATA(lit_F252_08c11a98);
INCLUDE_DATA(lit_InitModeTitle_08c11a9c);

#ifdef NON_MATCHING
/* Two jump tables and float pools need a data unit; block layout/regalloc/scheduling differ (2692 positional words off; 2728 vs 2729 words). */
void sysModeTitle(void)
{
    u32 *pictureFile;
    union {
        u32 pictureFileSize;
        s32 installBlink;
    } local;
    ttlWork_t *work;
    s32 i = 0xF2;
    s32 y;
    s32 dx;
    s32 dy;
    f32 speed;
    s32 oldCursor;
    s32 changed;
    s32 active;

    sndStopStream(0);
    drawFadeOutBlack(16);
    drawFadeWait();
    drawFreeScenePictures();
    sndFreeBanks();
freePicture:
    drawFreePicture(i++);
    if (i != 0x113) {
        goto freePicture;
    }
    drawFreePicture(0xF1);
    drawFreePicture(0x120);
    drawFreePicture(0x121);
    drawFreePicture(0x122);
    drawFreePicture(0x123);
    drawFreePicture(0x124);
    drawFreePicture(0x125);
    drawFreePicture(0x126);
    drawFreePicture(0x127);
    drawFreePicture(0x128);
    drawFreePicture(0x129);
    drawFreePicture(0x12A);
    drawFreePicture(0x12B);
    drawFreePicture(0x12C);
    drawFreePicture(0x12D);
    drawFreePicture(0x12E);
    drawFreePicture(0x12F);
    drawFreePicture(0x130);
    drawFreePicture(0x131);
    drawFreePicture(0x132);
    drawFreePicture(0x133);
    drawFreePicture(0x134);
    drawFreePicture(0x135);
    drawFreePicture(0x13A);
    drawFreePicture(0x13B);
    drawFreePicture(0x13C);
    drawFreePicture(0x13D);
    drawFreePicture(0x136);
    drawFreePicture(0x137);
    drawFreePicture(0x138);
    drawFreePicture(0x139);
    qstFreePictureTex();
    work = (ttlWork_t *)sysMemZalloc(sizeof(*work));
    ttlItemCount = 6;
    ttlSubItemCount = 3;
    ttlMenuHidden = 1;
    ttlState = 0;
    ttlLoading = 0;
    ttlCursor = 1;
    ttlMenuReady = 0;
    ttlDrawUnread = 0;
    work->modeTitleFlagB = 0;
    ttlSavedConfig[9] = sysGameWork.subCursor;
    ttlSavedConfig[0] = sysGameWork.mesMode;
    ttlWork = work;
    ttlSavedConfig[1] = sysGameWork.savedConfig;
    ttlSavedConfig[2] = sysGameWork.bgmVolume;
    ttlSavedConfig[3] = sysGameWork.seVolume;
    ttlSavedConfig[4] = sysGameWork.streamVolume;
    ttlSavedConfig[5] = sysGameWork.cursorReset;
    ttlSavedConfig[6] = sysGameWork.skipCutIn;
    ttlSavedConfig[7] = sysGameWork.cameraInvert;
    ttlSavedConfig[8] = sysGameWork.menuState;
    ttlIdleTimer = 0;
    ttlCursorHeld = 0;
    ttlSubCursorHeld = 0;
    ttlSavedConfig[10] = sysGameWork.installed;
    sysRequestClear();
    qstInitSaveHeaders();
    sysSetPadFlag(1);
    sysFlushStart();
    fileLoadByIdWait(0x2AF8, &pictureFile, &local.pictureFileSize, 0, 0x1428B0);
    i = 0;
    do {
        s32 slot;

        work = ttlWork;
        slot = drawFindFreePictureSlot();
        work->pictureSlots[i] = slot;
        drawLoadPictureFile(pictureFile, ttlWork->pictureSlots[i], i++);
    } while (i != 16);
    fileFreeBuf(pictureFile);
    sysFlushPendingFrames();
    menuResetWork();
    fileClearPackErrorReq();
    sysCallbackAdd(ttlDraw, 0);
    sndWaitStream(0);

nextFrame:
    sysWaitFrame(0);
    if (ttlReturnFlag == 1 && fldLocation.sysModeTitleFlagD) {
        ttlState = 5;
        ttlReturnFlag = 0;
    } else if (!fldLocation.sysModeTitleFlagD) {
        ttlReturnFlag = 0;
        drawFadeInBlack(16);
        drawFadeWait();
        ttlDrawUnread = 1;
        ttlWork->bootAlpha = 0.0f;
        for (i = 0; i != 15; i++) {
            ttlWork->bootAlpha += 17.0f;
            if (ttlWork->bootAlpha > 255.0f) {
                ttlWork->bootAlpha = 255.0f;
            }
            sysWaitFrame(0);
        }
        for (i = 0; i != 900; i++) {
            if (sysPadCheckTrigger(0x2000) || sysPadCheckTrigger(0x4000) || sysPadCheckTrigger(8)) {
                break;
            }
            sysWaitFrame(0);
        }
        for (i = 0; i != 15; i++) {
            ttlWork->bootAlpha -= 17.0f;
            if (ttlWork->bootAlpha < 0.0f) {
                ttlWork->bootAlpha = 0.0f;
            }
            sysWaitFrame(0);
        }
        drawFadeOutBlack(16);
        drawFadeWait();
        fldLocation.sysModeTitleFlagD = 1;
        ttlDrawUnread = 0;
    }

    /* Run the opening logos and movies before enabling the interactive menu. */
    switch (ttlState) {
    case 0:
        drawFadeInBlack(16);
        drawFadeWait();
        ttlState = 1;
        break;
    case 1:
        ttlWork->firstAlpha = 0.0f;
        for (i = 0; i != 15; i++) {
            ttlWork->firstAlpha += 17.0f;
            if (ttlWork->firstAlpha > 255.0f) {
                ttlWork->firstAlpha = 255.0f;
            }
            sysWaitFrame(0);
        }
        for (i = 0; i != 60; i++) {
            sysWaitFrame(0);
        }
        for (i = 0; i != 15; i++) {
            ttlWork->firstAlpha -= 17.0f;
            if (ttlWork->firstAlpha < 0.0f) {
                ttlWork->firstAlpha = 0.0f;
            }
            sysWaitFrame(0);
        }
        ttlState = 2;
        break;
    case 2:
        ttlWork->secondAlpha = 0.0f;
        for (i = 0; i != 15; i++) {
            ttlWork->secondAlpha += 17.0f;
            if (ttlWork->secondAlpha > 255.0f) {
                ttlWork->secondAlpha = 255.0f;
            }
            sysWaitFrame(0);
        }
        for (i = 0; i != 60; i++) {
            if (sysPadCheckTrigger(0x2000) || sysPadCheckTrigger(0x4000) ||
                sysPadCheckTrigger(0x8000) || sysPadCheckTrigger(0x1000)) {
                break;
            }
            sysWaitFrame(0);
        }
        for (i = 0; i != 15; i++) {
            ttlWork->secondAlpha -= 17.0f;
            if (ttlWork->secondAlpha < 0.0f) {
                ttlWork->secondAlpha = 0.0f;
            }
            sysWaitFrame(0);
        }
        ttlState = ttlWork->modeTitleFlagB ? 4 : 3;
        break;
    case 3:
        ttlPlayMovie(19);
        ttlWork->modeTitleFlagB = 1;
        goto openTitle;
    case 4:
        ttlPlayMovie(0);
        ttlWork->modeTitleFlagB = 0;
        /* fall through */
    case 5:
    openTitle:
        ttlInitWork();
        ttlState = 6;
        ttlMenuHidden = 0;
        ttlMenuReady = 0;
        sndPlayBgmDefault(2, 0);
        drawFadeInBlack(16);
        drawFadeWait();
        break;
    case 6:
        if (!ttlMenuReady &&
            (sysPadCheckTrigger(0x2000) || sysPadCheckTrigger(0x4000) || sysPadCheckTrigger(0x8000) ||
             sysPadCheckTrigger(0x1000) || sysPadCheckTrigger(0x100) || sysPadCheckTrigger(0x200) ||
             sysPadCheckTrigger(8))) {
            drawFadeOutBlack(32);
            drawFadeWait();
            while (!ttlWork->followCursor) {
                ttlRunLayers();
            }
            drawFadeInBlack(32);
            drawFadeWait();
        }
        ttlRunLayers();
        break;
    }

    if (!ttlWork->followCursor) {
        goto nextFrame;
    }
    ttlMenuReady = 1;
    dx = ttlAnalogX();
    dy = ttlAnalogY();
    if ((u32)(dx + 2) < 5) {
        dx = 0;
    }
    if ((u32)(dy + 2) < 5) {
        dy = 0;
    }
    oldCursor = ttlCursor;
    speed = sysGetFrameInterval() ? 2.0f : 1.0f;
    work = ttlWork;
    work->emitterY += speed * ((f32)dy * 0.32f);
    work->savedEmitterX += speed * ((f32)dx * 0.32f);
    work->flags = dx ? dx : work->flags;
    if (dx | dy) {
        work->modeTitleFlag = 1;
    }
    changed = 0;
    active = 0;
    if (work->modeTitleFlag) {
        if ((s16)(work->moveC.x >> 16) <= work->savedEmitterX + 24.0f + 10.0f) {
            y = work->emitterY + 24.0f + 10.0f;
            for (i = 0; i != 6; i++) {
                s32 top = (s16)(work->itemMoves[i].y >> 16);
                if (top < y && y < top + 12) {
                    if (ttlCursor != i) {
                        sndPlaySe(0, 2);
                        changed = 1;
                        ttlCursor = i;
                    }
                    break;
                }
            }
        }
        active = 1;
        ttlWork->modeTitleFlag = 0;
    }
    if (sysPadCheckTriggerBits(0x10)) {
        ttlCursor--;
        if (ttlCursor < 0) {
            ttlCursor = ttlCursorHeld ? 0 : ttlItemCount - 1;
        }
        if (oldCursor != ttlCursor) {
            sndPlaySe(0, 2);
            changed = 1;
        }
        active = 1;
        ttlCursorHeld = 1;
    } else if (sysPadCheckTriggerBits(0x40)) {
        ttlCursor++;
        if (ttlCursor > ttlItemCount - 1) {
            ttlCursor = ttlCursorHeld ? ttlItemCount - 1 : 0;
        }
        if (oldCursor != ttlCursor) {
            sndPlaySe(0, 2);
            changed = 1;
        }
        active = 1;
        ttlCursorHeld = 1;
    } else if (sysPadCheckTriggerBits(0x80)) {
        if (ttlCursor != 0) {
            sndPlaySe(0, 2);
            changed = 1;
            ttlCursor = 0;
        }
        active = 1;
        ttlCursorHeld = 1;
    } else if (sysPadCheckTriggerBits(0x20)) {
        if (ttlCursor != ttlItemCount - 1) {
            sndPlaySe(0, 2);
            changed = 1;
            ttlCursor = ttlItemCount - 1;
        }
        active = 1;
        ttlCursorHeld = 1;
    } else if (!sysPadCheckHeld(0x10) && !sysPadCheckHeld(0x40) && !sysPadCheckHeld(0x80)) {
        ttlCursorHeld = sysPadCheckHeld(0x20) ? ttlCursorHeld : 0;
    }
    if (changed) {
        y = 169 + ttlCursor * 15;
        menuMoveStart(&ttlWork->moveC, 480, y, 350, y, 1, 0, 15);
    }
    ttlIdleTimer = active ? 0 : ttlIdleTimer + 1;
    if (sysPadCheckTrigger(0x2000) && ttlWork->menuReady == 1) {
        ttlIdleTimer = 0;
        sndPlaySe(0, 0);
        goto selectItem;
    }
    if (sysPadCheckTrigger(0x4000) || sysPadCheckTrigger(0x1000) || sysPadCheckTrigger(0x8000) || sysPadCheckTrigger(8)) {
        ttlIdleTimer = 0;
    } else {
        sysPadCheckTrigger(1);
    }
    if (ttlIdleTimer <= (sysGetFrameInterval() ? 450 : 900)) {
        goto nextFrame;
    }
    ttlIdleTimer = 0;
    sysCallbackAdd(ttlWork->layerFuncs[2], 0);
    sysCallbackAdd(ttlWork->layerFuncs[7], 0);
    sndStopStream(0);
    drawFadeOutBlack(16);
    drawFadeWait();
    ttlMenuHidden = 1;
    sndWaitStream(0);
    sysCallbackRemove(ttlWork->layerFuncs[2]);
    sysCallbackRemove(ttlWork->layerFuncs[7]);
    ttlState = 0;
    ttlLoading = 0;
    ttlCursor = 1;
    menuResetWork();
    ttlWork->followCursor = 0;
    ttlWork->layerFlags[7] = 0;
    ttlWork->firstAlpha = 0.0f;
    ttlMenuReady = 0;
    goto nextFrame;

selectItem:
    switch (ttlCursor) {
    case 0:
        goto subMenu;
    case 1:
        goto loadGame;
    case 2:
        drawFadeOutBlack(16);
        drawFadeWait();
        sysSetPadFlag(0);
        sndStopStream(0);
        sndWaitStream(0);
        sndPlayBgmDefault(5, 0);
        sysCallbackRemove(ttlDraw);
        ttlOpenExtraWin();
        do {
            sysWaitFrame(0);
        } while (ttlUpdateExtraWin());
        sysCallbackAdd(ttlDraw, 0);
        sndStopStream(0);
        sndWaitStream(0);
        sndPlayBgmDefault(2, 0);
        break;
    case 3:
        drawFadeOutBlack(16);
        drawFadeWait();
        sysSetPadFlag(0);
        sysCallbackRemove(ttlDraw);
        movTestInit();
        dbgMenuActive.active = 1;
        do {
            sysWaitFrame(0);
        } while (movTestMenuUpdate());
        sysCallbackAdd(ttlDraw, 0);
        sndPlayBgmDefault(2, 0);
        break;
    case 4:
        drawFadeOutBlack(16);
        drawFadeWait();
        sysSetPadFlag(0);
        menuStartBarMoveIn();
        menuSetBgOn(1);
        menuWinOpen(0, ttlInitConfigWin, ttlUpdateConfigWin, ttlDrawConfigWin);
        drawFadeInBlack(16);
        drawFadeWait();
        do {
            sysWaitFrame(0);
            menuWinUpdateAll();
        } while (menuGetWin(0)->active);
        menuSetBgOn(0);
        break;
    case 5:
        goto install;
    default:
        goto nextFrame;
    }
    sysSetPadFlag(1);
    drawFadeInBlack(16);
    drawFadeWait();
    goto nextFrame;

loadGame:
    {
        s32 keepConfig;
        s32 cursor = 0;
        s32 result;

        drawFadeOutBlack(16);
        drawFadeWait();
        keepConfig = ttlSavedConfig[9] != sysGameWork.subCursor ||
            ttlSavedConfig[8] != sysGameWork.menuState ||
            ttlSavedConfig[7] != sysGameWork.cameraInvert ||
            ttlSavedConfig[6] != sysGameWork.skipCutIn ||
            ttlSavedConfig[5] != sysGameWork.cursorReset ||
            ttlSavedConfig[4] != sysGameWork.streamVolume ||
            ttlSavedConfig[3] != sysGameWork.seVolume ||
            ttlSavedConfig[2] != sysGameWork.bgmVolume ||
            ttlSavedConfig[1] != sysGameWork.savedConfig ||
            ttlSavedConfig[0] != sysGameWork.mesMode;
        if (ttlSavedConfig[10] != sysGameWork.installed) {
            keepConfig = 1;
        }
        if (keepConfig) {
            ttlSavedConfig[10] = sysGameWork.installed;
            ttlSavedConfig[0] = sysGameWork.mesMode;
            ttlSavedConfig[1] = sysGameWork.savedConfig;
            ttlSavedConfig[2] = sysGameWork.bgmVolume;
            ttlSavedConfig[3] = sysGameWork.seVolume;
            ttlSavedConfig[4] = sysGameWork.streamVolume;
            ttlSavedConfig[5] = sysGameWork.cursorReset;
            ttlSavedConfig[6] = sysGameWork.skipCutIn;
            ttlSavedConfig[7] = sysGameWork.cameraInvert;
            ttlSavedConfig[8] = sysGameWork.menuState;
            ttlSavedConfig[9] = sysGameWork.subCursor;
        }
        ttlLoading = 1;
        do {
            sysWaitFrame(0);
            result = saveLoadMain(SAVE_KIND_GAME);
        } while (result == 0);
        if (result != 1) {
            ttlLoading = 0;
            drawFadeInBlack(16);
            drawFadeWait();
            goto nextFrame;
        }
        drawFadeOutBlack(16);
        drawFadeWait();
        sysCallbackRemove(ttlDraw);
        sysMemFree(ttlWork);
        drawFreeScenePictures();
        sysSetPadFlag(0);
        sysSetPadFlag(0);
        sndStopStream(0);
        sndWaitStream(0);
        fldLocation.sysModeRequest = -4;
        if (keepConfig) {
            cursor = fldLocation.cmpConfigSavedCursor;
            sysGameWork.installed = ttlSavedConfig[10];
            sysGameWork.mesMode = ttlSavedConfig[0];
            sysGameWork.savedConfig = ttlSavedConfig[1];
            sysGameWork.bgmVolume = ttlSavedConfig[2];
            sysGameWork.seVolume = ttlSavedConfig[3];
            sysGameWork.streamVolume = ttlSavedConfig[4];
            sysGameWork.cursorReset = ttlSavedConfig[5];
            sysGameWork.skipCutIn = ttlSavedConfig[6];
            sysGameWork.cameraInvert = ttlSavedConfig[7];
            sysGameWork.menuState = ttlSavedConfig[8];
            sysGameWork.subCursor = ttlSavedConfig[9];
        }
        menuClearSavedCursors();
        fldLocation.cmpConfigSavedCursor = cursor;
        cmpSkillClearCast();
        sysSetPadFlag(0);
        return;
    }

subMenu:
    /* Slide in the new-game choices while the frame callbacks keep drawing. */
    ttlWork->menuReady = 0;
    for (i = 0, y = 202; i != 3; i++, y += 15) {
        menuMoveStart(&ttlWork->movesB[i], 482, y, 470 - ttlDrawBufB[i][2], y, 1, i * 2, 8);
    }
    ttlSubCursor = 1;
    ttlCursor = 6;
    sysCallbackAdd(ttlWork->layerFuncs[2], 0);
    sysCallbackAdd(ttlWork->layerFuncs[7], 0);
    y = 214 + ttlSubCursor * 15;
    ttlWork->layerFlags[5] = 0;
    ttlWork->layerFlags[7] = 0;
    menuMoveStart(&ttlWork->moveC, 480, y, 350, y, 1, 0, 15);
    for (;;) {
        s32 moving = 0;
        for (i = 0; i != 3; i++) {
            moving |= menuMoveUpdate(5, &ttlWork->movesB[i]);
        }
        if (!moving) {
            break;
        }
        ttlWork->menuReady = 0;
        sysWaitFrame(0);
    }
    ttlWork->layerFlags[7] = 1;
    ttlWork->menuReady = 1;
    for (;;) {
        dx = ttlAnalogX();
        dy = ttlAnalogY();
        if ((u32)(dx + 2) < 5) {
            dx = 0;
        }
        if ((u32)(dy + 2) < 5) {
            dy = 0;
        }
        oldCursor = ttlSubCursor;
        speed = sysGetFrameInterval() ? 2.0f : 1.0f;
        work = ttlWork;
        work->emitterY += speed * ((f32)dy * 0.32f);
        work->savedEmitterX += speed * ((f32)dx * 0.32f);
        work->flags = dx ? dx : work->flags;
        if (dx | dy) {
            work->modeTitleFlag = 1;
        }
        changed = 0;
        if (work->modeTitleFlag) {
            if ((s16)(work->moveC.x >> 16) <= work->savedEmitterX + 24.0f + 10.0f) {
                y = work->emitterY + 24.0f + 10.0f;
                for (i = 0; i != 3; i++) {
                    s32 top = (s16)(work->movesB[i].y >> 16);
                    if (top < y && y < top + 12) {
                        if (ttlSubCursor != i) {
                            sndPlaySe(0, 2);
                            changed = 1;
                            ttlSubCursor = i;
                        }
                        break;
                    }
                }
            }
            ttlWork->modeTitleFlag = 0;
        }
        if (sysPadCheckTriggerBits(0x10)) {
            ttlSubCursor--;
            if (ttlSubCursor < 0) {
                ttlSubCursor = ttlSubCursorHeld ? 0 : ttlSubItemCount - 1;
            }
            if (oldCursor != ttlSubCursor) {
                sndPlaySe(0, 2);
                changed = 1;
            }
            ttlSubCursorHeld = 1;
        } else if (sysPadCheckTriggerBits(0x40)) {
            ttlSubCursor++;
            if (ttlSubCursor > ttlSubItemCount - 1) {
                ttlSubCursor = ttlSubCursorHeld ? ttlSubItemCount - 1 : 0;
            }
            if (oldCursor != ttlSubCursor) {
                sndPlaySe(0, 2);
                changed = 1;
            }
            ttlSubCursorHeld = 1;
        } else if (sysPadCheckTriggerBits(0x80)) {
            if (ttlSubCursor != 0) {
                sndPlaySe(0, 2);
                changed = 1;
                ttlSubCursor = 0;
            }
            ttlSubCursorHeld = 1;
        } else if (sysPadCheckTriggerBits(0x20)) {
            if (ttlSubCursor != ttlSubItemCount - 1) {
                sndPlaySe(0, 2);
                changed = 1;
                ttlSubCursor = ttlSubItemCount - 1;
            }
            ttlSubCursorHeld = 1;
        } else if (!sysPadCheckHeld(0x10) && !sysPadCheckHeld(0x40) && !sysPadCheckHeld(0x80)) {
            ttlSubCursorHeld = sysPadCheckHeld(0x20) ? ttlSubCursorHeld : 0;
        }
        if (changed) {
            y = 214 + ttlSubCursor * 15;
            menuMoveStart(&ttlWork->moveC, 480, y, 350, y, 1, 0, 15);
        }
        if (sysPadCheckTrigger(0x2000)) {
            sndPlaySe(0, 0);
            active = 1;
            break;
        }
        if (sysPadCheckTrigger(0x4000)) {
            sndPlaySe(0, 1);
            ttlCursor = 0;
            for (i = 0, y = 157; i != 6; i++, y += 15) {
                menuMoveStart(&ttlWork->itemMoves[i], 482, y, 470 - ttlDrawBuf[i][2], y, 1, i * 2, 8);
            }
            y = 169 + ttlCursor * 15;
            menuMoveStart(&ttlWork->moveC, 480, y, 350, y, 1, 0, 15);
            ttlWork->layerFlags[5] = 1;
            ttlWork->menuReady = 0;
            ttlWork->layerFlags[7] = 0;
            active = 0;
            break;
        }
        sysWaitFrame(0);
    }
    sysCallbackRemove(ttlWork->layerFuncs[2]);
    sysCallbackRemove(ttlWork->layerFuncs[7]);
    if (!active) {
        goto nextFrame;
    }
    drawFadeOutBlack(16);
    drawFadeWait();
    sysSetPadFlag(0);
    ttlWork->extraAlpha = 0.0f;
    ttlCursor = 7;
    drawFadeInBlack(16);
    drawFadeWait();
    for (i = 0; i != 60; i++) {
        ttlWork->extraAlpha += 4.25f;
        if (ttlWork->extraAlpha > 255.0f) {
            ttlWork->extraAlpha = 255.0f;
        }
        sysWaitFrame(0);
    }
    for (i = 0; i != 120; i++) {
        sysWaitFrame(0);
    }
    for (i = 0; i != 90; i++) {
        ttlWork->extraAlpha -= 2.833f;
        if (ttlWork->extraAlpha < 0.0f) {
            ttlWork->extraAlpha = 0.0f;
        }
        sysWaitFrame(0);
    }
    drawFadeOutBlack(16);
    drawFadeWait();
    sysCallbackRemove(ttlDraw);
    sysMemFree(ttlWork);
    drawFreeScenePictures();
    sysSetPadFlag(0);
    memset(&fldLocation, 0, sizeof(fldLocation));
    sysGameResetState(0);
    sysGameWork.subCursor = ttlSubCursor;
    fldLocation.field_115e = 120;
    sysPlayTime = 0;
    fldLocation.sysModeRequest = 1;
    fldLocation.sysModeTransFunc = mmpRunBranchEvent;
    fldLocation.eflwBranchIndex = 8;
    fldLocation.sysModeTransId = 723;
    fldLocation.eflwEventId = -1;
    fldLocation.field_115c = 160;
    sysSetPadFlag(0);
    return;

install:
    {
        s32 accepted = 0;
        s32 state = 0;
        s32 frames = 0;
        s32 choice = 1;
        s32 showWait = 1;
        f32 shade = 0.0f;

        sysCallbackAdd(ttlWork->layerFuncs[2], 0);
        sysCallbackAdd(ttlWork->layerFuncs[7], 0);
        local.installBlink = 0;
        for (;;) {
            s32 tint = (u32)(s32)(shade * 6.4f) << 24;
            menuDrawRect(16, 0, 0, 480, 272, tint, tint, tint, tint);
            if (state != 0 && state != 4 && showWait) {
                menuDrawWaitIcon(14, 446, 159, -1, 0xFF157B35);
            }
            if (state == 0) {
                menuDrawNoticeWindow(15, frames++, 20, sysModeTitleMesInstallPrompt, sysModeTitleMesInstallBenefit,
                                     sysModeTitleMesInstallUmd, sysModeTitleMesLoadTime, 0);
                if (frames >= 20) {
                    frames = 20;
                    state = 1;
                }
            } else if (state == 1) {
                menuDrawNoticeWindow(15, frames, 20, sysModeTitleMesInstallPrompt, sysModeTitleMesInstallBenefit,
                                     sysModeTitleMesInstallUmd, sysModeTitleMesLoadTime, 0);
                if (sysPadCheckTrigger(0x2000)) {
                    sndPlaySe(0, 0);
                    state = 2;
                }
            } else if (state == 2) {
                menuDrawNoticeWindow(15, frames, 20, sysModeTitleMesInstallTime, sysModeTitleMesStickWarn,
                                     sysModeTitleMesPowerWarn, sysModeTitleMesWarnEnd, 0);
                if (sysPadCheckTrigger(0x2000)) {
                    sndPlaySe(0, 0);
                    menuSetCursorRepeat(1);
                    state = 3;
                    showWait = 0;
                }
            } else if (state == 3) {
                menuDrawNoticeWindow(15, frames, 20, sysModeTitleMesInstallSpace, sysModeTitleMesInstallConfirm, NULL, NULL, 0);
                ttlDrawInstallChoice(choice, &local.installBlink);
                if (sysPadCheckTrigger(0x2000)) {
                    sndPlaySe(0, 0);
                    if (choice) {
                        state = 6;
                    } else if (cpkCheckReopenPackThunk()) {
                        menuSetCursorRepeat(1);
                        state = 4;
                        choice = 1;
                    } else {
                        accepted = 1;
                        state = 6;
                    }
                } else if (sysPadCheckTrigger(0x4000)) {
                    sndPlaySe(0, 1);
                    state = 6;
                } else {
                    choice = ttlUpdateInstallChoice(choice);
                }
            } else if (state == 4) {
                menuDrawNoticeWindow(15, frames, 20, sysModeTitleMesInstallExists, sysModeTitleMesOverwrite, NULL, NULL, 0);
                ttlDrawInstallChoice(choice, &local.installBlink);
                if (sysPadCheckTrigger(0x2000)) {
                    sndPlaySe(0, 0);
                    state = 5;
                    if (!choice) {
                        accepted = 1;
                    }
                } else if (sysPadCheckTrigger(0x4000)) {
                    sndPlaySe(0, 1);
                    state = 5;
                } else {
                    choice = ttlUpdateInstallChoice(choice);
                }
            } else if (state == 5) {
                menuDrawNoticeWindow(16, frames--, 20, sysModeTitleMesInstallSpace, NULL, NULL, NULL, 1);
                if (frames > 0) {
                    break;
                }
            } else if (state == 6) {
                if (--frames > 0) {
                    break;
                }
            }
            shade = frames;
            sysWaitFrame(0);
        }
        sysCallbackRemove(ttlWork->layerFuncs[2]);
        sysCallbackRemove(ttlWork->layerFuncs[7]);
        if (!accepted) {
            goto nextFrame;
        }
    }
    drawFadeOutBlack(16);
    drawFadeWait();
    sysCallbackRemove(ttlDraw);
    ttlInstallActive = 0;
    saveClearInstallCancel();
    sysCallbackAdd(ttlDrawInstall, 0);
    sysCallbackAdd(ttlUpdateInstallParticles, 0);
    ttlSavedEmitterX = ttlWork->savedEmitterX;
    ttlSavedEmitterY = ttlWork->emitterY;
    ttlWork->savedEmitterX = 547.0f;
    ttlWork->emitterY = 16.0f;
    ttlResetInstallParticles();
    drawFadeInBlack(16);
    drawFadeWait();
    sysModeTitleUnread = 0;
    ttlInstallActive = 0;
    sndStopStream(0);
    sndWaitStream(0);
    fileWaitUmdReady();
    menuDialogInitYesNo(0);
    saveStartInstall();
    /* The emitter enters along the demo path, then responds to the stick. */
    for (;;) {
        f32 x;
        f32 posY;

        sysWaitFrame(0);
        ttlInstallActive = 1;
        saveInstallMsgUpdate();
        if (!saveGetUtilityState()) {
            break;
        }
        work = ttlWork;
        if (!work->followCursor) {
            ttlFollowInstallPath(work, &x, &posY);
            if (x < 440.0f) {
                work->followCursor = 1;
            }
        } else {
            dx = ttlAnalogX();
            dy = ttlAnalogY();
            if ((u32)(dx + 2) < 5) {
                dx = 0;
            }
            if ((u32)(dy + 2) < 5) {
                dy = 0;
            }
            if (dx | dy) {
                ttlWork->modeTitleFlagC = 1;
            } else {
                ttlWork->flags = -1;
                ttlWork->modeTitleFlagC = 0;
            }
            work = ttlWork;
            x = work->savedEmitterX + (f32)dx * 0.32f;
            posY = work->emitterY + (f32)dy * 0.32f;
            work->savedEmitterX = x;
            work->emitterY = posY;
            work->flags = dx ? dx : work->flags;
            if (!work->modeTitleFlagC) {
                ttlFollowInstallPath(work, &x, &posY);
            }
            if ((s32)x < -66) {
                work->savedEmitterX = 547.0f;
            }
            if ((s32)posY - 16 < 0) {
                work->emitterY = 16.0f;
            }
            if ((s32)x >= 548) {
                work->savedEmitterX = -66.0f;
            }
            if ((s32)posY + 20 >= 272) {
                work->emitterY = 252.0f;
            }
        }
    }
    drawFadeOutBlack(16);
    drawFadeWait();
    ttlWork->savedEmitterX = ttlSavedEmitterX;
    ttlWork->emitterY = ttlSavedEmitterY;
    ttlResetInstallParticles();
    sysCallbackRemove(ttlUpdateInstallParticles);
    sysCallbackRemove(ttlDrawInstall);
    sysCallbackAdd(ttlDraw, 0);
    sndPlayBgmDefault(2, 0);
    drawFadeInBlack(16);
    drawFadeWait();
    goto nextFrame;
}
#else
INCLUDE_ASM(sysModeTitle);
#endif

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

INCLUDE_DATA(ttlExtraMesUnknown);
INCLUDE_DATA(ttlQuestNetHelp_Receive);
INCLUDE_DATA(ttlQuestNetHelp_Distribute);
INCLUDE_DATA(ttlQuestNetHelp_Connect);
INCLUDE_DATA(ttlQuestNetHelp_CreateEdit);
INCLUDE_DATA(ttlExtraTextTable);
INCLUDE_DATA(ttlQuestNetHelpTable);

void ttlDrawExtraWin(menuWin_t *win)
{
    struct {
        ttlExtraTextTable_t text;
        ttlQuestNetHelpTable_t help;
    } labels;
    char *help;
    s32 cursor, count;

    if (!win->shown)
        return;

    cursor = win->cursor;
    labels.help.encoded = ttlQuestNetHelpTable.encoded;
    help = labels.help.items[cursor];
    if (!sysCheckMusicFlag() && win->cursor == 0)
        help = labels.help.items[4];
    menuDrawHelpBarPlain(ttlExtraHelpLabel, 0, 0, help);
    drawButtonPrompt(20, 383, 6, 0);
    drawButtonPrompt(20, 431, 6, 1);
    count = win->state;
    labels.text.encoded = ttlExtraTextTable.encoded;
    if (count > 0) {
        s32 i = 0;
        do {
            s32 disabled = win->itemDisabled[i];
            s32 unfocused = i ^ win->cursor;
            s32 style = (unfocused == 0) ? 2 : 1;
            s16 x = win->itemCurrentX[i] >> 16;
            s16 y = win->itemCurrentY[i] >> 16;

            if (disabled)
                style = (unfocused == 0) ? -1 : 0;
            if (disabled == 1) {
                ttlDrawLogoArg0(win, style, 26, x, y, 90, 16, ttlExtraMesUnknown, 2, 0, win->itemAlphaList[i] >> 16);
            } else {
                ttlDrawLogoArg0(win, style, 26, x, y, 90, 16, labels.text.items[i], 2, 0, win->itemAlphaList[i] >> 16);
            }
        } while (++i < win->state);
    }
    menuStripDraw();
}

INCLUDE_ASM(ttlUpdateStoreCheck);
INCLUDE_DATA(ttlMesQuestToolTerms);

INCLUDE_ASM(ttlDrawPageHelp);
INCLUDE_DATA(ttlMesYesNo);
INCLUDE_DATA(D_08C25322);
INCLUDE_DATA(ttlMesQuestToolAgree);
INCLUDE_DATA(D_08C25332);
INCLUDE_DATA(lit_JtblUpdateExtraWinSelect_08bf563c);
INCLUDE_DATA(ttlPageTex);
INCLUDE_DATA(D_08CE4B5C);
INCLUDE_DATA(ttlStoreState);
INCLUDE_DATA(ttlExtraSelect);
INCLUDE_DATA(lit_F464_08c11aa0);
INCLUDE_DATA(lit_F232_08c11aa4);
INCLUDE_DATA(lit_F8_08c11aa8);
INCLUDE_DATA(lit_F32_08c11aac);

INCLUDE_ASM(ttlUpdateExtraWinSelect);

void ttlQuestNetStateNopId0(void)
{
}

INCLUDE_DATA(btlReceiveWork);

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

INCLUDE_DATA(ttlQuestRoomNames);
INCLUDE_DATA(lit_JtblQuestNetDraw_08bf569c);

#ifdef NON_MATCHING
/* jump table in a non-data unit; register allocation and block scheduling (600 words differ; size 623 vs 615) */
void ttlQuestNetDraw(void)
{
    qstSceneItemWork_t *work;
    u8 *help;
    char *roomNames[8];
    s32 i, drawStrip, send;
    u32 fade;

    menuDialogDraw(8);
    work = btlMoveWork;
    help = ttlQuestNetDrawBufB;
    send = work->questNetFlag == 0;
    if (ttlQuestNetTransferActive == 0) {
        goto inactiveHelp;
    }
    help = ttlQuestNetDrawBuf;
drawHelp:
    menuDrawHelpBarPlain(ttlQuestNetLayout, 0, 0, (char *)help);

    fade = btlMoveWork->fadeAlpha;
    if (fade != 0) {
        u32 color = fade << 24;
        s8 direction;
        s32 alpha;
        menuDrawRect(0x10, 0, 24, 480, 272, color, color, color, color);
        work = btlMoveWork;
        direction = work->fadeDir;
        if (direction < 0) {
            alpha = work->fadeAlpha - 15;
            work->fadeAlpha = alpha;
            if (alpha < 0) {
                work->fadeDir = 0;
                work->fadeAlpha = 0;
            }
        } else if (direction > 0) {
            alpha = work->fadeAlpha + 15;
            work->fadeAlpha = alpha;
            if (alpha >= 128) {
                work->fadeDir = 0;
                work->fadeAlpha = 128;
            }
        }
    }

    work = btlMoveWork;
    roomNames[0] = ttlQuestRoomNames[0];
    roomNames[1] = ttlQuestRoomNames[1];
    roomNames[2] = ttlQuestRoomNames[2];
    roomNames[3] = ttlQuestRoomNames[3];
    roomNames[4] = ttlQuestRoomNames[4];
    roomNames[5] = ttlQuestRoomNames[5];
    roomNames[6] = ttlQuestRoomNames[6];
    roomNames[7] = ttlQuestRoomNames[7];
    drawStrip = 0;
    if (work->questNetState >= 2) {
        i = 0;
        do {
            menuMove_t *move;
            s16 x, y;
            s32 opacity;
            u8 alpha;
            u32 color;

            work = btlMoveWork;
            move = &work->roomMoves[i];
            opacity = move->alpha >> 16;
            x = move->x >> 16;
            y = move->y >> 16;
            if (work->questNetState == 10 && work->questNetValueB != 0) {
                opacity = 100 - opacity;
                alpha = (u32)(opacity * 255) / 100;
                color = ((u32)alpha << 24) | 0x1010D8;
                if (work->gameNo == i) {
                    goto drawSelectedRoom;
                }
            } else {
                alpha = (u32)(opacity * 255) / 100;
                color = ((u32)alpha << 24) | 0x1010D8;
                if (work->gameNo == i) {
drawSelectedRoom:
                    color = ((u32)alpha << 24) | 0x27E072;
                    menuDrawFadeBox(0x14, x, y, 90, 16, opacity, work->cursorBlink, 2);
                    fontDrawMesStr(roomNames[i], x + 4, y, 15, 14, 0x13, color, -1, 0x10);
                    goto nextRoom;
                }
            }
            menuDrawFadeBox(0x14, x, y, 90, 16, opacity, work->cursorBlink, 3);
            fontDrawMesStr(roomNames[i], x + 4, y, 15, 14, 0x13, color, -1, 0x10);
nextRoom:
            i++;
        } while (i != 8);
        drawStrip = 1;
        menuUpdateCursorBlink(&btlMoveWork->cursorBlink);
        work = btlMoveWork;
    }

    if (work->questNetState == 10 && work->questNetFlagB != 0) {
        s32 opacity = work->detailMove.alpha >> 16;
        s32 x = work->detailMove.x >> 16;
        s32 y = work->detailMove.y >> 16;
        u32 panelAlpha = (u32)(opacity * 229 / 100) << 24;
        u32 panelColor = panelAlpha | 0x3C38D7;
        u32 textColor = ((u32)(opacity * 255 / 100) << 24) | 0xFFFFFF;
        u32 frameColor = panelAlpha | 0x1E1AB9;
        s16 rowY, labelX, placeY, levelY;

        menuDrawRect(0x1F, x, y, 381, 18, panelColor, panelColor, panelColor, panelColor);
        menuDrawFrame(0x1E, x, y, 381, 18, frameColor);
        labelX = x + 6;
        fontDrawStr((char *)btlTextBuf.title, labelX, y + 2, 14, 14, 0x1D, textColor, -1, 0x20);
        rowY = y + 20;
        menuDrawRect(0x1F, x, rowY, 381, 18, panelColor, panelColor, panelColor, panelColor);
        menuDrawFrame(0x1E, x, rowY, 381, 18, frameColor);
        fontDrawStr((char *)btlTextBuf.author, labelX, rowY + 2, 14, 14, 0x1D, textColor, -1, 0x20);
        rowY = y + 40;
        menuDrawFrame(0x1E, x, rowY, 381, 89, frameColor);
        menuDrawRect(0x1F, x, rowY, 381, 89, panelAlpha, panelAlpha, panelAlpha, panelAlpha);
        fontDrawStr((char *)btlTextBuf.desc, labelX, rowY + 19, 14, 14, 0x1D, textColor, -1, 0x100);
        rowY = y + 131;
        menuDrawFrame(0x1E, x, rowY, 381, 89, frameColor);
        menuDrawRect(0x1F, x, rowY, 381, 89, panelColor, panelColor, panelColor, panelColor);
        placeY = y + 133;
        fontDrawStr(sysTaskBootMesPlace, labelX, placeY, 14, 14, 0x1D, textColor, -1, 0x20);
        fontDrawStr(ttlQuestNetText_PlayFee, labelX, placeY + 17, 14, 14, 0x1D, textColor, -1, 0x20);
        levelY = placeY + 34;
        fontDrawStr(sysTaskBootMesMaxEnemyLevel, labelX, levelY, 14, 14, 0x1D, textColor, -1, 0x20);
        if (btlTextBuf.value == 0) {
            fontDrawStr(sysTaskBootMesStHermelin, x + 76, placeY, 14, 14, 0x1D, textColor, -1, 0x20);
        } else {
            fontDrawStr(sysTaskBootMesKarukozaka, x + 104, placeY, 14, 14, 0x1D, textColor, -1, 0x20);
        }
        ttlQuestNetDrawDrawC(btlTextBuf.price, 0x1D, x + 90, y + 152, textColor, 0, 0);
        if (btlTextBuf.level == 0) {
            fontDrawStr(ttlQuestNetText_None, x + 162, levelY, 14, 14, 0x1D, textColor, -1, 2);
        } else {
            fontDrawNumber(btlTextBuf.level, 0x1D, x + 162, y + 167, textColor);
        }
    }
    if (drawStrip != 0) {
        menuStripDraw();
    }
    work = btlMoveWork;
    if (work->receiveState != 0) {
        s32 finished = work->receiveState == 3;
        if (work->questNetReceiveFlag != 0) {
            ttlQuestNetDrawDraw(8, work->count, 8, work->message, work->questNetTextCancel, 0, 0, finished);
            work = btlMoveWork;
            if (work->questNetSearchState != work->questNetState) {
                return;
            }
            goto drawCallback;
        }
        ttlQuestNetDrawDrawB(8, work->count, 8, work->message, work->questNetTextCancel, 0, 0, finished);
        work = btlMoveWork;
    }
    if (work->questNetSearchState == work->questNetState) {
drawCallback:
        if (work->callback != NULL) {
            work->callback();
        }
    }
    return;

inactiveHelp:
    switch (work->questNetSearchState) {
    case 10:
        help = ttlQuestNetText_CheckReceived;
        drawButtonPrompt(0x14, 431, 6, 0);
        break;
    case 9:
        drawButtonPrompt(0x14, 431, 6, 0);
        break;
    case 8:
        help = ttlQuestNetText_GettingData;
        drawButtonPrompt(0x14, 431, 6, 1);
        break;
    case 7:
        help = ttlQuestNetText_SendingData;
        drawButtonPrompt(0x14, 431, 6, 1);
        break;
    case 5:
    case 6:
        help = send ? ttlQuestNetText_CheckReceiver : ttlQuestNetText_CheckSender;
        drawButtonPrompt(0x14, 431, 6, 0);
        break;
    case 4:
        help = ttlQuestNetText_Waiting;
        drawButtonPrompt(0x14, 431, 6, 1);
        break;
    case 2:
        help = send ? ttlQuestNetText_SelectSendRoom : ttlQuestNetText_SelectRecvRoom;
        /* fall through */
    case 3:
        drawButtonPrompt(0x14, 383, 6, 0);
        drawButtonPrompt(0x14, 431, 6, 1);
        break;
    }
    goto drawHelp;
}
#else
INCLUDE_ASM(ttlQuestNetDraw);
#endif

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
INCLUDE_DATA(btlCatBuf);
INCLUDE_DATA(btlCatWork);
INCLUDE_DATA(D_08CE4D8E);
INCLUDE_DATA(ttlQuestNetTransferActive);
INCLUDE_DATA(ttlQuestNetBusy);
INCLUDE_DATA(btlTextBuf);
INCLUDE_DATA(D_08CE4F88);
INCLUDE_DATA(ttlNetStateWorkSize);
INCLUDE_DATA(D_08CE4F90);
INCLUDE_DATA(btlMoveWork);

INCLUDE_ASM(ttlQuestNetPlayerFound);
INCLUDE_ASM(ttlQuestNetSend);
INCLUDE_DATA(ttlQuestNetStateTable);
INCLUDE_DATA(D_08C253DC);
INCLUDE_DATA(menuDialogNoTable);
INCLUDE_DATA(D_08C253E6);
INCLUDE_DATA(adhocMesError);
INCLUDE_DATA(D_08C253EE);
INCLUDE_DATA(ttlQuestNetYesNoText);
INCLUDE_DATA(D_08C25406);
INCLUDE_DATA(ttlQuestNetText_PlayerNotFound);
INCLUDE_DATA(D_08C25416);
INCLUDE_DATA(ttlQuestNetText_ReceiveDone);
INCLUDE_DATA(D_08C2544E);
INCLUDE_DATA(ttlQuestNetText_SendDone);
INCLUDE_DATA(ttlQuestNetText_Cancel);
INCLUDE_DATA(ttlQuestNetText_Receiving);
INCLUDE_DATA(ttlQuestNetText_Sending);

#ifdef NON_MATCHING
/* 20 real aligned diffs: state-loop branch layout and scheduling */
void ttlQuestNetInit(s32 receive)
{
    qstSceneItemWork_t *work;
    u32 previous;

    btlMoveWork = sysMemZalloc(sizeof(*btlMoveWork));
    if (adhocDisconnectRet1(0x12C000) == 0) {
        work = btlMoveWork;
        work->questNetState = work->questNetSearchState = 16;
    } else {
        s32 y, delay;
        u32 offset;
        work = btlMoveWork;
        work->noLoad = 0;
        work->questNetFlagB = 0;
        work->questNetSearchState = 0;
        work->questNetState = 0;
        work->callback = NULL;
        if (receive != 0) {
            work->questNetFlag = 0;
        } else {
            work->questNetFlag = 1;
        }
        work->gameNo = 0;
        menuStartBarMoveIn();
        offset = 0;
        y = 33;
        delay = 0;
        do {
            u8 *rooms = (u8 *)&btlMoveWork->roomMoves;
            menuMoveStart((menuMove_t *)(offset + rooms), -96, y, 8, y, 1, delay, 8);
            y += 20;
            delay += 2;
        } while ((offset += sizeof(menuMove_t)) != sizeof(btlMoveWork->roomMoves));
        menuMoveStart(&btlMoveWork->detailMove, 485, 44, 51, 44, 1, 0, 8);
        sysCallbackRemove(ttlQuestNetDraw);
        sysCallbackAdd(ttlQuestNetDraw, 0);
        sysCallbackRemove(ttlQuestNetStateIdProc);
        sysCallbackAdd(ttlQuestNetStateIdProc, 0);
        sysWaitFrame(0);
        ttlQuestNetBusy = 0;
        ttlQuestNetTransferActive = 0;
    }
    menuStripInit(0);
    work = btlMoveWork;
    do {
        u32 state;
        state = work->questNetState;
        previous = work->questNetSearchState;
        if (previous != state) {
            ttlQuestNetStateTable[2 * state]();
            work = btlMoveWork;
            work->questNetSearchState = work->questNetState;
            ttlQuestNetStateTable[2 * work->questNetSearchState + 1]();
        } else {
            ttlQuestNetStateTable[2 * state + 1]();
        }
        sysWaitFrame(0);
        work = btlMoveWork;
    } while (previous != 16);
    sysMemFree(btlMoveWork);
    sysMemFree(btlReceiveWork);
    adhocDisconnectNop();
    sysCallbackRemove(ttlQuestNetDraw);
    sysCallbackRemove(ttlQuestNetStateIdProc);
    menuStripStart(0);
    drawFadeOutBlack(16);
    drawFadeWait();
}
#else
INCLUDE_ASM(ttlQuestNetInit);
#endif

#ifdef NON_MATCHING
/* 22 aligned differences: work pointer and receive-state register allocation, cancellation tail */
void ttlQuestNetWaitSearch(void)
{
    qstSceneItemWork_t *work;
    u32 cancelled = 13;
    u32 pending = 2;
    u32 finishing = 3;

    for (;;) {
        if (sysPadCheckTrigger(0x4000) && !btlMoveWork->questNetFlag && adhocGetTransferState() == finishing) {
            sndPlaySe(0, 1);
            work = btlMoveWork;
            if (work->receiveState == pending)
                work->receiveState = finishing;
            work = ttlQuestNetWaitCountdown(work);
            work->questNetState = cancelled;
            goto clearReceive;
        }
        adhocUpdateTransfer();
        if (adhocGetTransferState() == 0) {
            work = btlMoveWork;
            if (work->questNetFlag) {
                work->questNetState = cancelled;
                return;
            }
            if (work->receiveState == pending)
                work->receiveState = finishing;
            work = ttlQuestNetWaitCountdown(work);
            work->questNetState = cancelled;
            goto clearReceive;
        }
        {
            s32 state = adhocGetTransferState();
            work = btlMoveWork;
            if (state == 10)
                goto found;
        }
        if (adhocGetTransferState() == 6) {
            work = btlMoveWork;
            goto found;
        }
        sysWaitFrame(0);
    }

found:
    if (!work->questNetFlag) {
        if (work->receiveState == pending)
            work->receiveState = finishing;
        work = ttlQuestNetWaitCountdown(work);
        work->count = 0;
        work->receiveState = 0;
        work->message = NULL;
        work->questNetTextCancel = NULL;
        work->questNetReceiveFlag = 0;
        work = btlMoveWork;
    }
    work->questNetState = 5;
    return;

clearReceive:
    work->receiveState = 0;
    work->message = NULL;
    work->questNetTextCancel = NULL;
    work->questNetReceiveFlag = 0;
    work->count = 0;
}
#else
INCLUDE_ASM(ttlQuestNetWaitSearch);
#endif

INCLUDE_DATA(ttlQuestNetText_RequestFrom);
INCLUDE_DATA(ttlQuestNetPlayerFoundBufB);
INCLUDE_DATA(ttlQuestNetText_PlayerFound);
INCLUDE_DATA(ttlQuestNetText_Searching);
INCLUDE_DATA(ttlQuestNetText_NicknameNotice);
INCLUDE_DATA(D_08C2559A);
INCLUDE_DATA(ttlQuestRoomName_Room08);
INCLUDE_DATA(ttlQuestRoomName_Room07);
INCLUDE_DATA(ttlQuestRoomName_Room06);
INCLUDE_DATA(ttlQuestRoomName_Room05);
INCLUDE_DATA(ttlQuestRoomName_Room04);
INCLUDE_DATA(ttlQuestRoomName_Room03);
INCLUDE_DATA(ttlQuestRoomName_Room02);
INCLUDE_DATA(ttlQuestRoomName_Room01);
INCLUDE_DATA(ttlQuestNetDrawBuf);
INCLUDE_DATA(ttlQuestNetText_SelectRecvRoom);
INCLUDE_DATA(ttlQuestNetText_CheckReceived);
INCLUDE_DATA(ttlQuestNetText_SendingData);
INCLUDE_DATA(ttlQuestNetText_GettingData);
INCLUDE_DATA(ttlQuestNetText_CheckSender);
INCLUDE_DATA(ttlQuestNetText_CheckReceiver);
INCLUDE_DATA(ttlQuestNetText_Waiting);
INCLUDE_DATA(ttlQuestNetText_SelectSendRoom);
INCLUDE_DATA(ttlQuestNetDrawBufB);
INCLUDE_DATA(ttlQuestNetText_None);
INCLUDE_DATA(sysTaskBootMesMaxEnemyLevel);
INCLUDE_DATA(D_08C2571D);
INCLUDE_DATA(ttlQuestNetText_PlayFee);
INCLUDE_DATA(sysTaskBootMesPlace);
INCLUDE_DATA(D_08C2573F);
INCLUDE_DATA(sysTaskBootMesKarukozaka);
INCLUDE_DATA(D_08C25747);
INCLUDE_DATA(sysTaskBootMesStHermelin);
INCLUDE_DATA(D_08C25751);

INCLUDE_ASM(ttlQuestNetRequestFrom);
INCLUDE_ASM(ttlQuestNetWaitSend);
INCLUDE_ASM(ttlQuestNetWaitReceive);

void j_memset(void *s, s32 c, size_t n)
{
    memset(s, c, n);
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

INCLUDE_DATA(btlResultStopTimerProcPtr);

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

void sysRandNopE(s32 archiveId, const u32 *file, s32 (*callback)(void *, void *))
{
}

INCLUDE_ASM(comUpdateLoadQueueProc);
