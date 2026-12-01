#include "common.h"
#include "facility/fclPersona.h"
#include "field/fldAutoMap.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "section/sceStub_text.h"
#include "shop/shopMain.h"
#include "sound/sndControl.h"
#include "system/sysMain.h"

s32 fclPersonaMutateEffectGetParam(fclMutateEffectGetParamWorkB_t *a1, fclMutateEffectGetParamWork_t *a2)
{
    switch (a1->entryId) {
    case 1:
        a2->distSq = (fclPersonaMutateEffectMainValueB[1] << 16) | (u16)fclPersonaMutateEffectMainValueB[0];
        break;
    case 2:
        a2->distSq = (fclPersonaMutateEffectMainFlagB[1] << 16) | (u16)fclPersonaMutateEffectMainFlagB[0];
        break;
    }
    return 0;
}

INCLUDE_ASM(fclPersonaMutateEffectDrawPoints);
INCLUDE_ASM(fclPersonaMutateEffectDrawModel);
INCLUDE_ASM(fclPersonaMutateEffectLoadMesWin);
INCLUDE_ASM(fclPersonaMutateEffectLoadDone);
INCLUDE_ASM(fclPersonaMutateEffectDrawLoad);
INCLUDE_ASM(fclPersonaMutateEffectDrawLoadB);
INCLUDE_ASM(fclPersonaMutateEffectDraw);

void fclPersonaMutateEffectStateInitNopId0(s32 a1)
{
}

INCLUDE_ASM(fclPersonaMutateEffectClearPersona);
INCLUDE_ASM(fclPersonaMutateEffectGotoResetAnime);
INCLUDE_ASM(fclPersonaMutateEffectEnd);
INCLUDE_ASM(fclPersonaMutateEffectLoadPicture);
INCLUDE_ASM(fclPersonaMutateEffectFadeInSprite);
INCLUDE_ASM(fclPersonaMutateEffectStartMes);
INCLUDE_ASM(fclPersonaMutateEffectFadeOut);
INCLUDE_ASM(fclPersonaMutateEffectStartAnime);
INCLUDE_ASM(fclPersonaMutateEffectResetAnime);

#ifdef NON_MATCHING
/* 14 of 13 words differ: retest */
s64 *fclPersonaMutateEffectResetFade(void)
{
    fclPersonaMutateEffectFade1.flag = 1;
    fclPersonaMutateEffectFade1.frames = 64;
    fclPersonaMutateEffectFade1.personaMutateEffectAlphaDown = (s32 *)fclPersonaMutateEffectAlphaDown;
    fclPersonaMutateEffectFadeOutFlag = 0;
    fclPersonaMutateEffectFade1.count = 0;
    return (s64 *)fclPersonaMutateEffectAlphaDown;
}
#else
INCLUDE_ASM(fclPersonaMutateEffectResetFade);
#endif

INCLUDE_ASM(fclPersonaMutateEffectWaitLoad);
INCLUDE_ASM(fclPersonaMutateEffectWaitInput);
INCLUDE_ASM(fclPersonaMutateEffectWaitMes);
INCLUDE_ASM(fclPersonaMutateEffectInit);
INCLUDE_ASM(fclPersonaMutateEffectMain);
INCLUDE_ASM(fclPersonaMutateEffectInitModel);
INCLUDE_ASM(fclPersonaMutateEffectWaitModel);
INCLUDE_ASM(fclPersonaMutateEffectShowSprite);
INCLUDE_ASM(cdsDraw);
INCLUDE_ASM(cdsMain);

void cdsStateInitNopId0(void)
{
}

void cdsStateTableSetId0(void)
{
    cdsBuyInputState = 1;
}

void cdsExitInit(void)
{
}

void cdsExitUpdate(void)
{
    cdsBuyInputState = 7;
    menuSetMoneyDelta(0);
}

void cdsEndInit(void)
{
}

void cdsStateInitNopId1(void)
{
}

INCLUDE_ASM(cdsOpenUpdate);
INCLUDE_ASM(cdsCloseInit);
INCLUDE_ASM(cdsCloseUpdate);

void cdsStateInitNopId2(void)
{
}

INCLUDE_ASM(cdsBuyInputInit);
INCLUDE_ASM(cdsBuyStartDecide);
INCLUDE_ASM(cdsStartBuyScript);
INCLUDE_ASM(cdsBuyWaitDecide);
INCLUDE_ASM(cdsBuyInput);
INCLUDE_ASM(cdsBuyExec);
INCLUDE_ASM(cdsInit);
INCLUDE_ASM(cdsSelectUpdate);
INCLUDE_ASM(cdsPlayDraw);

void cdsPlayMainSet(void)
{
    cdsPlayCurCd = -1;
}

INCLUDE_ASM(cdsPlayMain);

void cdsPlayStateInitNopId0(void)
{
}

void cdsPlayStartUpdate(void)
{
    cdsPlayNextState = 1;
}

void cdsPlayStateInitNopId8(void)
{
}

INCLUDE_ASM(cdsPlayStateTableProcId8);

void cdsPlayStateInitNopId9(void)
{
}

void cdsPlayStateInitNopId1(void)
{
}

INCLUDE_ASM(cdsPlayOpenUpdate);
INCLUDE_ASM(cdsPlayExitInit);
INCLUDE_ASM(cdsPlayExitUpdate);

void cdsPlayStateInitNopId2(void)
{
}

INCLUDE_ASM(cdsPlayGenreUpdate);

void cdsPlayListInit(void)
{
    menuMoneyWinSetText(cdsPlayListHelp);
}

INCLUDE_ASM(cdsPlayListUpdate);
INCLUDE_ASM(cdsPlayStartCdInit);
INCLUDE_ASM(cdsPlayStartCdUpdate);
INCLUDE_ASM(cdsPlayOpenMesBand);
INCLUDE_ASM(cdsPlayPlayingUpdate);
INCLUDE_ASM(cdsPlayStopCdInit);
INCLUDE_ASM(cdsPlayStopCdUpdate);
INCLUDE_ASM(cdsPlayInit);
INCLUDE_ASM(stsSetupPersona_0);
INCLUDE_ASM(fclPersonaSwapClearWork);
INCLUDE_ASM(fclPersonaSwapInit);

#ifdef NON_MATCHING
/* 6 of 47 words differ: 6 off: retail reuses the prev load from the ==7 compare for the update index (move v0,v1), ours reloads; tried init local, s32 state local with else, duplicated return (worse, 38-45 off) */
s32 fclPersonaSwapMain(void)
{
    s32 (*init)(void);

    if (fclPersonaSwapPrevState != fclPersonaSwapState) {
        init = fclPersonaSwapStateTable[fclPersonaSwapState].init;
        fclPersonaSwapPrevState = fclPersonaSwapState;
        init();
        if (fclPersonaSwapPrevState == 7) {
            return shopReturnToMenu();
        }
    }
    return fclPersonaSwapStateTable[fclPersonaSwapPrevState].update(0);
}
#else
INCLUDE_ASM(fclPersonaSwapMain);
#endif

INCLUDE_ASM(fclPersonaSwapStartInit);

void fclPersonaSwapStartUpdate(void)
{
    fclPersonaSwapState = 1;
}

s32 fclPersonaSwapEnd(void)
{
  fclPersonaSwapState = 7;
  fclPersonaSwapClearWork();
  return (s32)sysCallbackRemove((void (*)())fclPersonaSwapDraw);
}

s32 fclPersonaSwapStateInitId7(void)
{
    return shopRefreshPartyStats();
}

void fclPersonaSwapStateInitNopId9(void)
{
}

void fclPersonaSwapStateUpdateNopId9(void)
{
}

void fclPersonaSwapStateInitNopId3(void)
{
}

void fclPersonaSwapStateUpdateNopId3(void)
{
}

void fclPersonaSwapStateInitNopId4(void)
{
}

void fclPersonaSwapStateUpdateNopId4(void)
{
}

INCLUDE_ASM(fclPersonaSwapBuildList);
INCLUDE_ASM(fclPersonaSwapDraw);
INCLUDE_ASM(fclPersonaSwapSelectUpdate);
INCLUDE_ASM(fclPersonaSwapSetPanels);
INCLUDE_ASM(fclPersonaSwapSetPanelsArg0);
INCLUDE_ASM(fclPersonaSwapStatusInit);

void fclPersonaSwapSelectInit(void)
{
    fclPersonaSwapSetPanels(11);
    fclPersonaSwapHelpText = fclPersonaSwapSelectText;
    menuMoneyWinSetText(fclPersonaSwapSelectText);
}

INCLUDE_ASM(fclPersonaSwapListInit);
INCLUDE_ASM(fclPersonaSwapListUpdate);
INCLUDE_ASM(fclPersonaSwapStatusUpdate);
INCLUDE_ASM(stsSetupPersona_1);
INCLUDE_ASM(fclPersonaDeleteClearWork);
INCLUDE_ASM(fclPersonaDeleteInit);
INCLUDE_ASM(fclPersonaDeleteMain);

char *fclPersonaDeleteOpenInit(void)
{
    fclPersonaDeleteListBuilt[87] = 0;
    fclPersonaDeleteListBuilt[0] = 0;
    return (char *)sysCallbackAdd(fclPersonaDeleteDraw, 0);
}

s32 fclPersonaDeleteEndInit(void)
{
  fclPersonaDeleteNextState = 7;
  fclPersonaDeleteClearWork();
  return (s32)sysCallbackRemove((void (*)())fclPersonaDeleteDraw);
}

void fclPersonaDeleteStateInitNopId7(void)
{
}

void fclPersonaDeleteStateUpdateNopId1(void)
{
}

void fclPersonaDeleteStateInitNopId2(void)
{
}

void fclPersonaDeleteStateUpdateNopId2(void)
{
}

INCLUDE_ASM(fclPersonaDeleteInitRows);
INCLUDE_ASM(fclPersonaDeleteBuildList);
INCLUDE_ASM(fclPersonaDeleteSetPanels);
INCLUDE_ASM(fclPersonaDeleteExitInit);
INCLUDE_ASM(fclPersonaDeleteStatusInit);
INCLUDE_ASM(fclPersonaDeleteMesInit);
INCLUDE_ASM(fclPersonaDeleteConfirmInit);
INCLUDE_ASM(fclPersonaDeleteMesUpdate);
INCLUDE_ASM(fclPersonaDeleteSetupList);
INCLUDE_ASM(fclPersonaDeleteOpenUpdate);
INCLUDE_ASM(fclPersonaDeleteConfirmUpdate);
INCLUDE_ASM(fclPersonaDeleteStatusUpdate);
INCLUDE_ASM(fclPersonaDeleteDraw);
INCLUDE_ASM(fclPersonaDeleteListUpdate);
INCLUDE_ASM(qstShopMain);

void qstShopStateInitNopId7(void)
{
}

INCLUDE_ASM(qstShopEndUpdate);

void qstShopEndInit(void)
{
    evtPlaceNameSetMode(2);
}

void qstShopOpenInit(void)
{
}

void qstShopStateInitNopId2(void)
{
}

s32 qstGetMsRemoved(void)
{
    return qstMsRemoved;
}

void qstShopNoticeInit(void)
{
    qstFirstQuestBought = 0;
}

void qstSetSelectedQuest(s32 quest)
{
    qstSelectedQuest = quest;
}

INCLUDE_ASM(qstShopExitUpdate);
INCLUDE_ASM(qstShopNoMoneyInit);
INCLUDE_ASM(qstShopNoMoneyUpdate);

void qstShopNoMoneyUpdateNop(void)
{
}

INCLUDE_ASM(qstInitClearCount);
INCLUDE_ASM(qstSetRankReg);
INCLUDE_ASM(qstSetResultReg);

void qstSetResult(s32 result)
{
    qstResult = result;
}

void qstPlaySe(void)
{
    sndPlaySe(0, 256);
}

s32 qstGetResult(void)
{
    return qstResult;
}

s32 qstGetSelectedQuest(void)
{
    return qstSelectedQuest;
}

void *qstGetQuestData(void)
{
    return qstQuestData;
}

void shopFacilityInitNopId27(void)
{
}

void shopFacilityUpdateNopId27(void)
{
}

#ifdef NON_MATCHING
/* 5 of 16 words differ: stores [1],[0],msRemoved; ours schedules msRemoved store before [0] */
void qstInitSaveHeaders(void)
{
    memset(qstSaveHeaders, 0, 0xC800);
    qstSaveCount[0] = qstSaveCount[1] = 0;
    qstMsRemoved = 0;
}
#else
INCLUDE_ASM(qstInitSaveHeaders);
#endif

INCLUDE_ASM(qstClearSaveHeaders);
INCLUDE_ASM(qstGetSaveHeader);
INCLUDE_ASM(qstLoadSave);

void qstDrawDialog(void)
{
    menuDialogDraw(32);
}

INCLUDE_ASM(qstShowMsRemovedDialog);

s32 qstGetBoughtKind(void)
{
    return qstBoughtKind;
}

INCLUDE_ASM(qstShopDraw);
INCLUDE_ASM(qstShopConfirmInit);
INCLUDE_ASM(qstShopConfirmUpdate);
INCLUDE_ASM(qstShopInit);
INCLUDE_ASM(qstClearSelection);
INCLUDE_ASM(qstCommitSelection);
INCLUDE_ASM(qstShopNoticeUpdate);

#ifdef NON_MATCHING
/* 2 of 30 words differ: only diff: string literal fatms0: in .rodata.str1.4 vs retail lit_SFatms0_08c16ce0 (data unit) */
void qstCheckMemoryStick(void)
{
    u32 status[4];

    if ((qstSaveCount[0] || qstSaveCount[1]) &&
        (sceIoDevctl("fatms0:", 0x2425823, NULL, 0, status, 4) < 0 || status[0] != 1))
        qstMsRemoved = 1;
}
#else
INCLUDE_ASM(qstCheckMemoryStick);
#endif

INCLUDE_ASM(qstShopCloseInit);
INCLUDE_ASM(qstScanSaves);
INCLUDE_ASM(qstShopOpenUpdate);
INCLUDE_ASM(qstShopCloseUpdate);
INCLUDE_ASM(qstBuyInput);
INCLUDE_ASM(qstShopLoadInit);
INCLUDE_ASM(qstShopLoadUpdate);
INCLUDE_ASM(qstShopExitInit);
