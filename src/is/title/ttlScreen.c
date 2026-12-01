#include "common.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"
#include "system/sysMain.h"
#include "title/ttlScreen.h"

INCLUDE_ASM(ttlInitWork);
INCLUDE_ASM(ttlSetStepFlag);
INCLUDE_ASM(ttlAddParticle);
INCLUDE_ASM(ttlUpdateParticles);
INCLUDE_ASM(ttlUpdateLogoMoves);
INCLUDE_ASM(ttlUpdateFadeIn);
INCLUDE_ASM(ttlUpdateItemMoves);
INCLUDE_ASM(ttlUpdateFlash);
INCLUDE_ASM(ttlUpdateCursorMove);
INCLUDE_ASM(ttlDrawParticles);
INCLUDE_ASM(ttlDraw);
INCLUDE_ASM(ttlInitConfigWin);
INCLUDE_ASM(ttlUpdateConfigWin);
INCLUDE_ASM(ttlDrawConfigWin);
INCLUDE_ASM(ttlDrawInstall);
INCLUDE_ASM(ttlPlayMovie);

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

void *j_memset(evtQuakeWork_t *s, s32 c, size_t n)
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
