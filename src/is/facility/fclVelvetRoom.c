#include "common.h"
#include "facility/fclVelvetRoom.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"
#include "shop/shopMain.h"
#include "shop/shopSell.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"

INCLUDE_ASM(casCounterInit);
INCLUDE_ASM(casCounterMain);

void casStartInit(void)
{
}

void casStartUpdate(void)
{
    casNextState = 1;
}

void casExitInit(void)
{
}

INCLUDE_ASM(casExitUpdate);

void casStateInitNopId8(void)
{
}

INCLUDE_ASM(casTradeDecideInit);
INCLUDE_ASM(casDrawDigits);
INCLUDE_ASM(casBuyDecideUpdate);
INCLUDE_ASM(casTradeDecideUpdate);
INCLUDE_ASM(casBuyDecideInit);
INCLUDE_ASM(casPrizeSetupUpdate);
INCLUDE_ASM(casMenuUpdate);
INCLUDE_ASM(casSetPanels);

void casPrizeListInit(void)
{
    casSetPanels(1);
}

void casPrizeSetupInit(void)
{
    casSetPanels(16);
}

INCLUDE_ASM(casMenuInit);
INCLUDE_ASM(casCalcExchangeMax);
INCLUDE_ASM(casCounterDraw);
INCLUDE_ASM(casPrizeListUpdate);
INCLUDE_ASM(casExchangeInput);
INCLUDE_ASM(fclSummonBuildItemList);
INCLUDE_ASM(fclSummonBuildStatItemList);
INCLUDE_ASM(fclSummonDrawLists);
INCLUDE_ASM(fclSummonResetWork);
INCLUDE_ASM(fclSummonInit);

#ifdef NON_MATCHING
/* 6 of 56 words differ: retest */
void fclSummonMain(void)
{
    if (fclSummonState[0] != fclSummonNextState) {
        s32 (*init)(void) = fclSummonStateTable[fclSummonNextState].init;

        fclSummonState[0] = fclSummonNextState;
        init();
        if (fclSummonState[0] == 9) {
            shopReturnToMenu();
            if (fclSummonFlags & 1)
                fldLocation.sysGameResetStateValueB[0] = 14;
            return;
        }
    }
    fclSummonStateTable[fclSummonState[0]].update(0);
}
#else
INCLUDE_ASM(fclSummonMain);
#endif

INCLUDE_ASM(fclSummonStartInit);
INCLUDE_ASM(fclSummonStartUpdate);

void fclSummonExitUpdate(void)
{
  fclSummonNextState = 9;
  fclSummonResetWork();
  sysCallbackRemove((void (*)())fclSummonDraw);
}

void fclSummonStateInitNopId9(void)
{
}

INCLUDE_ASM(fclSummonItemStepUpdate);

void fclSummonItemPickInit(void)
{
}

INCLUDE_ASM(fclSummonStatusUpdate);
INCLUDE_ASM(fclSummonDecideUpdate);
INCLUDE_ASM(fclSummonPersonaListUpdate);
INCLUDE_ASM(fclSummonSetPreview);
INCLUDE_ASM(fclSummonArcanaListUpdate);
INCLUDE_ASM(fclSummonItemPickUpdate);
INCLUDE_ASM(fclSummonSetPanels);
INCLUDE_ASM(fclSummonExitInit);
INCLUDE_ASM(fclSummonDecideInit);
INCLUDE_ASM(fclSummonConfirmUpdate);
INCLUDE_ASM(fclSummonConfirmInit);
INCLUDE_ASM(fclSummonStatusInit);
INCLUDE_ASM(fclSummonItemStepInit);
INCLUDE_ASM(fclSummonPersonaListInit);
INCLUDE_ASM(fclSummonArcanaListInit);
INCLUDE_ASM(fclSummonDraw);
INCLUDE_ASM(mdlInitTable);
INCLUDE_ASM(mdlGetObj);

void mdlSetFlags(s16 index, s32 flags)
{
    mdlTable->objs[0].flagsB |= flags;
}

INCLUDE_ASM(mdlSetObjParam);
INCLUDE_ASM(mdlFindData);

#ifdef NON_MATCHING
/* 13 of 14 words differ: header gap: fclSummonEffectMdlTable_t has no objs array; asm element stride 0x54 at offset 0x54 (header_gaps.tsv) */
void mdlShowObj(s16 index)
{
  mdlTable->objs[index].flagsB |= 6u;
}
#else
INCLUDE_ASM(mdlShowObj);
#endif

s32 mdlCheckActive(void)
{
    btlInitEffectTableWork_t *obj = mdlTable->objs;
    s32 i;

    for (i = 0; i < mdlTable->objCount; i++, obj++) {
        if (obj->flagsB) {
            break;
        }
    }
    return i != mdlTable->objCount;
}

s32 mdlCheckObjActive(s16 index)
{
    return mdlTable->objs[index].flagsB != 0;
}

s32 fclEffectDrawFuncsGetId0(s32 a1, char a2)
{
    return a1 >> (14 - a2);
}

void mdlCheckObjActiveNop(void)
{
}

INCLUDE_ASM(mdlCheckObjActiveNopProc);
INCLUDE_ASM(mdlCalcNodeMatrix);

u32 *mdlCalcNodeMatrixArg0(u32 *a1)
{
    return mdlCalcNodeMatrix(a1, 0);
}

INCLUDE_ASM(mdlCalcNodeMatrixArgInit);
INCLUDE_ASM(mdlCalcNodeMatrixArgProc);
INCLUDE_ASM(mdlCalcNodeMatrixArgUpdate);
INCLUDE_ASM(mdlCalcNodeMatrixArgProcB);
INCLUDE_ASM(mdlCalcNodeMatrixArgBuild);

s32 fclEffectDrawModelTrisProc(s32 a1, u32 *a2, s16 flags, s16 a4, s32 *a5, s32 a6)
{
    return mdlCalcNodeMatrixArgBuild(a1, a2, flags, a4, a5, a6, 0, 1);
}

s32 fclEffectDrawModelTrisProcB(s32 a1, u32 *a2, s16 flags, s16 a4, s32 *a5, s32 a6)
{
    return mdlCalcNodeMatrixArgBuild(a1, a2, flags, a4, a5, a6, 1, 0);
}

s32 fclEffectDrawModelTrisProcC(s32 a1, u32 *a2, s16 flags, s16 a4, s32 *a5, s32 a6)
{
    return mdlCalcNodeMatrixArgBuild(a1, a2, flags, a4, a5, a6, 0, 0);
}

INCLUDE_ASM(fclEffectDrawModelTrisProcD);
INCLUDE_ASM(fclEffectDrawModelTris);
INCLUDE_ASM(mdlCalcNodeMatrixScaledUpdate);
INCLUDE_ASM(mdlCalcNodeMatrixScaled);
INCLUDE_ASM(mdlCalcNodeMatrixScaledBuild);
INCLUDE_ASM(mdlUpdateNodesProc);
INCLUDE_ASM(mdlUpdateNodes);
INCLUDE_ASM(fclEffectDrawModel);
INCLUDE_ASM(fclEffectFreeWork);

void fclEffectFreeWorkNop(void)
{
}

INCLUDE_ASM(fclAllocEffectWork);

s32 fclAllocEffectWorkCalc(void)
{
    s32 count = sysMemWork->recCount;
    btlCalcEffectNodeMatricesWorkB_t *rec = sysMemWork->rec;
    s32 i;

    for (i = 0; i < count; i++, rec++) {
        if (rec->head != NULL) {
            return 1;
        }
    }
    return 0;
}

void func_089F0DB8(s32 index)
{
    btlCalcEffectNodeMatricesWorkB_t *rec = &sysMemWork->rec[index];
    btlEffectNodeMatricesWorkBHead_t *head;

    for (head = rec->head; head != NULL; head = head->head) {
        if (head->value & 2) {
            head->value = 0;
        }
    }
    rec->allocItemFlags = 0;
    rec->head = NULL;
}

void fclAllocEffectWorkSet(s32 index, s16 a2)
{
    sysMemWork->rec[index].scale = a2;
}

INCLUDE_ASM(fclAllocEffectWorkNopSet);
INCLUDE_ASM(fclAllocEffectWorkNopProc);

void fclAllocEffectWorkNop(void)
{
}

INCLUDE_ASM(fclSummonEffectDrawDraw);
INCLUDE_ASM(fclSummonEffectInitModelProc);

#ifdef NON_MATCHING
/* 2 of 26 words differ: retest */
s32 fclSummonEffectGetParam(fclSummonEffectGetParamWorkB_t *a1, fclSummonEffectGetParamWork_t *a2)
{
    switch (a1->entryId) {
    case 1:
        a2->distSq = (fclSummonEffectMainValueD[1] << 16) | fclSummonEffectMainValueD[0];
        break;
    case 2:
        a2->distSq = (fclSummonEffectMainFlagF[1] << 16) | fclSummonEffectMainFlagF[0];
        break;
    }
    return 0;
}
#else
INCLUDE_ASM(fclSummonEffectGetParam);
#endif

INCLUDE_ASM(fclSummonEffectDrawPoints);
INCLUDE_ASM(fclSummonEffectDrawModel);
INCLUDE_ASM(fclSummonEffectLoadMesWin);
INCLUDE_ASM(fclSummonEffectLoadDone);
INCLUDE_ASM(fclSummonEffectDrawWobble);
INCLUDE_ASM(fclSummonEffectDrawWobbleLoad);
INCLUDE_ASM(fclSummonEffectMainLoad);
INCLUDE_ASM(fclSummonEffectMain);

void fclSummonEffectStateInitNopId0(s32 a1)
{
}

void fclSummonEffectClearPersona(void)
{
    fclSummonDecidedPersona = 0;
}

INCLUDE_ASM(fclSummonEffectStartEndAtex);
INCLUDE_ASM(fclSummonEffectEnd);
INCLUDE_ASM(fclSummonEffectStartAnime);

void fclSummonEffectResetCount(void)
{
    fclSummonEffectEndAtexFlag = 0;
    fclSummonEffectWaitCount = 0;
}

INCLUDE_ASM(fclSummonEffectWaitModel);
INCLUDE_ASM(fclSummonEffectSetCharaAnime);
INCLUDE_ASM(fclSummonEffectFadeInSprite);

void fclSummonEffectStartMes(void)
{
    fclSummonEffectEndAtexFlag = 0;
    fclSummonEffectStepMask |= 0xC0u;
}

INCLUDE_ASM(fclSummonEffectFadeOut);
INCLUDE_ASM(fclSummonEffectStartAtex);
INCLUDE_ASM(fclSummonEffectWaitMes);

#ifdef NON_MATCHING
/* 14 of 13 words differ: retest */
void *fclSummonEffectResetFade(void)
{
  fclSummonEffectFade1.flag = 1;
  fclSummonEffectFade1.frames = 64;
  fclSummonEffectFade1.personaMutateEffectAlphaDown = (s32 *)fclSummonEffectAlphaDown;
  fclSummonEffectFadeOutFlag = 0;
  fclSummonEffectFade1.count = 0;
  return fclSummonEffectAlphaDown;
}
#else
INCLUDE_ASM(fclSummonEffectResetFade);
#endif

INCLUDE_ASM(fclSummonEffectInit);
INCLUDE_ASM(fclSummonEffectDraw);
INCLUDE_ASM(fclSummonEffectInitModel);
INCLUDE_ASM(fclSummonEffectWaitInput);
INCLUDE_ASM(fclSummonEffectWaitAtex);
INCLUDE_ASM(fclPersonaStockSetupPicks);
INCLUDE_ASM(fclPersonaStockDrawPrompts);
INCLUDE_ASM(fclPersonaStockClearWork);
INCLUDE_ASM(fclPersonaStockInit);

#ifdef NON_MATCHING
/* 6 of 47 words differ: nonmatch 6: retail keeps the PrevState value in v1 across the init call in the else path; draft reloads the global. Cluster E00325 siblings not drafted */
s32 fclPersonaStockRunState(void)
{
    s32 (*init)();

    if (fclPersonaStockPrevState != fclPersonaStockState
        && (init = fclPersonaStockStateTable[fclPersonaStockState].init,
            fclPersonaStockPrevState = fclPersonaStockState,
            init(),
            fclPersonaStockPrevState == 7))
    {
        return shopReturnToMenu();
    }
    else
    {
        return fclPersonaStockStateTable[fclPersonaStockPrevState].update(0);
    }
}
#else
INCLUDE_ASM(fclPersonaStockRunState);
#endif

INCLUDE_ASM(fclPersonaStockStartInit);

void fclPersonaStockStartUpdate(void)
{
    fclPersonaStockState = 1;
}

INCLUDE_ASM(fclPersonaStockExitUpdate);

s32 fclPersonaStockStateInitId7(void)
{
    return shopRefreshPartyStats();
}

INCLUDE_ASM(fclPersonaStockListUpdate);
INCLUDE_ASM(fclPersonaStockPickInit);
INCLUDE_ASM(fclPersonaStockPickUpdate);
INCLUDE_ASM(fclPersonaStockMesUpdate);
INCLUDE_ASM(fclPersonaStockStatusUpdate);
INCLUDE_ASM(fclPersonaStockBuildList);
INCLUDE_ASM(fclPersonaStockSwapUpdate);
INCLUDE_ASM(fclPersonaStockSetPanels);
INCLUDE_ASM(fclPersonaStockExitInit);
INCLUDE_ASM(fclPersonaStockStatusInit);
INCLUDE_ASM(fclPersonaStockMesInit);
INCLUDE_ASM(fclPersonaStockDeleteInit);

void fclPersonaStockSwapInit(void)
{
    fclPersonaStockSetPanels(11);
    fclPersonaStockMoneyWinTextPtr = fclPersonaStockMoneyWinText;
    menuMoneyWinSetText(fclPersonaStockMoneyWinText);
}

INCLUDE_ASM(fclPersonaStockListInit);
INCLUDE_ASM(fclPersonaStockDeleteUpdate);
INCLUDE_ASM(fclPersonaStockDraw);
INCLUDE_ASM(fclCardPaintSetPanels);
INCLUDE_ASM(fclCardPaintMain);
INCLUDE_ASM(fclCardPaintStartInit);

void fclCardPaintStartUpdate(void)
{
    fclCardPaintNextState = 1;
}

INCLUDE_ASM(fclCardPaintExitInit);
INCLUDE_ASM(fclCardPaintExitUpdate);

void fclCardPaintStateInitNopId4(void)
{
}

INCLUDE_ASM(fclCardPaintCountInit);
INCLUDE_ASM(fclCardPaintCountUpdate);
INCLUDE_ASM(fclCardPaintDecideInit);
INCLUDE_ASM(fclCardPaintDecideUpdate);
INCLUDE_ASM(fclCardPaintDraw);
INCLUDE_ASM(fclCardPaintInit);
INCLUDE_ASM(fclVelvetAnimeInit);
INCLUDE_ASM(fclVelvetAnimeMain);

void fclVelvetAnimeStateInitNopId0(void)
{
}

INCLUDE_ASM(fclVelvetAnimeStartUpdate);

void fclVelvetAnimeStateInitNopId2(void)
{
}

INCLUDE_ASM(fclVelvetAnimeEndUpdate);
INCLUDE_ASM(fclVelvetAnimeExitInit);
INCLUDE_ASM(fclVelvetAnimePlayInit);
INCLUDE_ASM(fclVelvetAnimePlayUpdate);
INCLUDE_ASM(stsSetupPersona);
INCLUDE_ASM(fclPersonaMutateSetPanels);
INCLUDE_ASM(fclPersonaMutateDraw);
INCLUDE_ASM(fclPersonaMutateClearWork);
INCLUDE_ASM(fclPersonaMutateInit);
INCLUDE_ASM(fclPersonaMutateMain);
INCLUDE_ASM(fclPersonaMutateStartInit);

void fclPersonaMutateStartUpdate(void)
{
    fclPersonaMutateNextState = 1;
}

INCLUDE_ASM(fclPersonaMutateExitInit);

s32 fclPersonaMutateExitUpdate(void)
{
  fclPersonaMutateNextState = 6;
  fclPersonaMutateClearWork();
  return (s32)sysCallbackRemove((void (*)())fclPersonaMutateDraw);
}

void fclPersonaMutateStateInitNopId6(void)
{
}

INCLUDE_ASM(fclPersonaMutateListInit);
INCLUDE_ASM(fclPersonaMutateListUpdate);
INCLUDE_ASM(fclPersonaMutateStatusInit);
INCLUDE_ASM(fclPersonaMutateStatusUpdate);

void fclPersonaMutateStateInitNopId3(void)
{
}

void fclPersonaMutateStateUpdateNopId3(void)
{
}

INCLUDE_ASM(fclPersonaMutateDecideInit);
INCLUDE_ASM(fclPersonaMutateDecideUpdate);
