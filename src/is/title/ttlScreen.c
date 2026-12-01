#include "common.h"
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

INCLUDE_ASM(ttlAddParticle);
INCLUDE_ASM(ttlUpdateParticles);

void ttlUpdateLogoMoves()
{
    s32 a;
    s32 b;

    if (ttlWork->logoMovesFlag != 1) {
        a = menuMoveUpdate(5, (menuMove_t *)&ttlWork->move);
        b = menuMoveUpdate(5, (menuMove_t *)&ttlWork->moveB);
        ttlWork->logoTimer++;
        if ((a | b) == 0) {
            ttlWork->logoMovesFlag = 1;
            ttlWork->logoTimer = 20;
        }
    }
}

#ifdef NON_MATCHING
/* 4 of 32 words differ: 4 words off: literal symbol names lit_Fm2/D_08C1198C vs .rodata.cst4, plus first float load; void proto fix */
void ttlUpdateFadeIn()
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

INCLUDE_ASM(ttlUpdateItemMoves);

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

void ttlUpdateCursorMove()
{
    if (ttlWork->itemMovesFlag != 0) {
        if (menuMoveUpdate(5, (menuMove_t *)&ttlWork->moveC) == 0) {
            ttlWork->followCursor = 1;
        }
    }
}

INCLUDE_ASM(ttlDrawParticles);
INCLUDE_ASM(ttlDraw);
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
/* 20 of 16 words differ: nonmatch: 2 register-only (lw base reg), 20 vs 16 words */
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
