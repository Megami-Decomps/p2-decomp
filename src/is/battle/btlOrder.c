#include "common.h"
#include "battle/btlAttack.h"
#include "battle/btlBgm.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPreload.h"
#include "lib/crt/crt0.h"
#include "section/bss_0001.h"

INCLUDE_ASM(btlFreeBnpEntrySet);
INCLUDE_ASM(btlFreeBnpEntryCalcB);
INCLUDE_ASM(btlFreeBnpEntryGet);
INCLUDE_ASM(btlFreeBnpEntry);
INCLUDE_ASM(btlFreeBnpEntryProc);
INCLUDE_ASM(fileBnpCopyEntry);
INCLUDE_ASM(frmFindModelIndex);
INCLUDE_ASM(itemGetPersonaStockMaxPreNopSet);

void itemGetPersonaStockMaxPreNop(void)
{
}

INCLUDE_ASM(comSpriteLoadEntryProc);
INCLUDE_ASM(itemGetPersonaStockMaxPreNopDraw);
INCLUDE_ASM(itemGetPersonaStockMaxPreNopDrawB);
INCLUDE_ASM(itemGetPersonaStockMaxDraw);
INCLUDE_ASM(itemGetPersonaStockMax);
INCLUDE_ASM(itemGetPersonaCarryMax);
INCLUDE_ASM(itemGetPersonaCarryMaxProc);
INCLUDE_ASM(itemGetPersonaCarryMaxProcB);
INCLUDE_ASM(itemGetPersonaCarryMaxProcC);
INCLUDE_ASM(btlStartAreaPackLoadProc);
INCLUDE_ASM(btlGetSkillPower);
INCLUDE_ASM(btlDrawUnitStatusIcons);
INCLUDE_ASM(emtUpdateMesWindowGetB);
INCLUDE_ASM(btlGetUnitVoiceId);
INCLUDE_ASM(sndRemapBankId);
INCLUDE_ASM(btlClearVoiceQueue);
INCLUDE_ASM(btlUpdateVoiceQueue);
INCLUDE_ASM(btlVoiceQueueAdd);
INCLUDE_ASM(btlPlayUnitSeRandProc);
INCLUDE_ASM(btlDrawSceneWait);
INCLUDE_ASM(btlVoiceQueueAddUpdate);
INCLUDE_ASM(sysModeBattleProc);

#ifdef NON_MATCHING
/* 12 of 10 words differ: nonmatch: float clear loop, 1 register-only, lui order of end pointer */
void btlClearSeqFlags(void)
{
    float *v0;

    v0 = (float *)btlSeqFlags;
    btlSeqFlags[0] = 0;
    while (++v0 != &btlDrawSprObjScaledValueD)
        *v0 = 0.0f;
}
#else
INCLUDE_ASM(btlClearSeqFlags);
#endif

INCLUDE_ASM(btlCheckSeqFlag);
INCLUDE_ASM(btlSetSeqFlag);
INCLUDE_ASM(frmConvertModelClutToBank);
INCLUDE_ASM(btlStoreBnpEntry);
INCLUDE_ASM(btlAddLoadSlot);
INCLUDE_ASM(btlDrawSprObjScaled);
INCLUDE_ASM(btlFreeLoadBufsProc);
INCLUDE_ASM(btlFreeLoadBufs);

s32 btlFreeLoadBufsRet0(void)
{
    return 0;
}

s32 btlDbgMenuRet0Id1(void)
{
    return 0;
}

INCLUDE_ASM(btlAllocWork);
INCLUDE_ASM(btlFreeWork);

void *btlGetWorkMem(void)
{
    return btlWorkMem;
}

void btlGetWorkMemNop(void)
{
}

INCLUDE_ASM(btlGetWorkMemNopGet);

s32 btlGetWorkMemRet0(void)
{
    return 0;
}

void btlGetScratchBufPreNop(s32 a1, s32 a2, s32 a3)
{
}

INCLUDE_ASM(btlGetScratchBufPreNopGet);

void SetDrawArea(void *p, void *rect)
{
}

void btlGetWorkMemNopB(void)
{
}

void SetDrawMove(void *p, void *rect, s32 x, s32 y)
{
}

void SetDrawStp(s32 a1, s32 a2)
{
}

void SetDrawTPage(s32 a1, s32 a2, s32 a3, s32 a4)
{
}

void btlGetWorkMemNopC(void)
{
}

void btlGetWorkMemNopD(void)
{
}

void btlGetWorkMemNopE(void)
{
}

void btlGetWorkMemNopF(void)
{
}

void SetSprt(s32 a1)
{
}

INCLUDE_ASM(btlGetWorkMemNopFSet);
INCLUDE_ASM(btlDrawEffectNodesSet);
INCLUDE_ASM(btlGetWorkMemNopFSetB);
INCLUDE_ASM(btlGetWorkMemNopFSetC);
INCLUDE_ASM(btlGetScratchBufSet);
INCLUDE_ASM(btlGetScratchBufSetB);
INCLUDE_ASM(btlGetScratchBufSetC);
INCLUDE_ASM(btlGetScratchBufSetD);
INCLUDE_ASM(btlGetScratchBuf);

void btlGetScratchBufNop(void)
{
}

void sndFadePreNop(s32 a1, s32 a2)
{
}

void btlGetScratchBufNopB(s32 a)
{
}

void btlGetScratchBufNopC(s32 a1, void *a2)
{
}

void btlGetScratchBufNopD(s32 a, s32 b)
{
}

void SetDrawOffset(s32 a1, s32 a2)
{
}

s32 DsStatus(void)
{
    return 0;
}

s32 EnterCriticalSection(void)
{
    return 0;
}

void PadStartCom(void)
{
}

void ExitCriticalSection(void)
{
}

void *SetDefDispEnv(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5)
{
    return 0;
}

void *SetDefDrawEnv(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5)
{
    return 0;
}

s32 PCwrite(s32 fd, void *buf, s32 len)
{
    return 0;
}

void PCclose(s32 fd)
{
}

s32 PCinit(void)
{
    return 0;
}

s32 btlGetScratchBufRet0(void)
{
    return 0;
}

void SetTile(void *p)
{
}

void btlGetScratchBufNopE(void)
{
}

INCLUDE_ASM(btlGetScratchBufNopESet);

s32 sndFadePreRetProc(s32 a1, s32 a2)
{
  btlGetBgmStartChannelRun(a1, a2);
  return 0;
}

s32 sndFadePreRet0(void)
{
    return 0;
}

void sndFade(s32 a1, s32 a2, s32 a3)
{
}

void *PutDispEnv(void *env)
{
    return 0;
}

s32 PutDrawEnv(s32 a1)
{
    return 0;
}

void SetDispMask(s32 mask)
{
}

s32 ClearImage(s32 a1, s32 a2, s32 a3, s32 a4)
{
    return 0;
}

void sndFadeNop(void)
{
}

s32 sndFadeRet0(void)
{
    return 0;
}

void btlUpdatePadKeyStatePreNop(void)
{
}

s32 btlUpdatePadKeyStatePreRet0(void)
{
    return 0;
}

void sndFadeNopB(void)
{
}

INCLUDE_ASM(btlUpdatePadKeyState);

s32 btlUpdatePadKeyStateRet0(void)
{
    return 0;
}

s32 sndStopPreRet0(void)
{
    return 0;
}

s32 btlUpdatePadKeyStateRet0B(void)
{
    return 0;
}

void btlUpdatePadKeyStateNop(void)
{
}

s32 btlUpdatePadKeyStateRet0C(void)
{
    return 0;
}

s32 ClearOTagR(s32 a1, s32 a2)
{
    return 0;
}

void DrawOTag(s32 a1)
{
}

void sndStopPreNop(void)
{
}

s32 btlUpdatePadKeyStateRet0D(void)
{
    return 0;
}

s32 btlUpdatePadKeyStateRet0E(void)
{
    return 0;
}

s32 btlUpdatePadKeyStateRet0F(void)
{
    return 0;
}

s32 VSync(s32 a1)
{
    return 0;
}

void sndStop(void)
{
}

s32 sndWait(void)
{
    return 0;
}

s32 sndWaitRet0(void)
{
    return 0;
}

void sndWaitNop(s32 a1)
{
}

void sndFadeOutPreNop(void)
{
}

void sndWaitNopB(void)
{
}

void sndFadeOut(void)
{
}

void sndFadeOutNop(void)
{
}

void btlWaitOneFramePreNop(void)
{
}

void sndFadeOutNopB(void)
{
}

void sndFadeOutNopC(s32 a1, s32 a2)
{
}

s32 PCcreat(char *name, s32 perms)
{
    return 0;
}

void sndFadeOutNopD(s32 a1, s32 a2)
{
}

void sndFadeOutNopE(void)
{
}

void sndFadeOutNopF(void)
{
}

void DrawSync(s32 mode)
{
}

INCLUDE_ASM(sndFadeOutNopFSet);
INCLUDE_ASM(setVector);

s32 sndFadeOutRet0(void)
{
    return 0;
}

s32 btlWaitOneFramePreRet0(s32 a1)
{
    return 0;
}

void SsSetMarkCallback(void)
{
}

s32 sndFadeOutRet0B(void)
{
    return 0;
}

s32 sndFadeOutRet0C(void)
{
    return 0;
}

s32 sndFadeOutRet0D(void)
{
    return 0;
}

s32 sndFadeOutRet0E(void)
{
    return 0;
}

void sndFadeOutNopG(void)
{
}

void sndFadeOutNopH(void)
{
}

void sndFadeOutNopI(void)
{
}

void sndFadeOutNopJ(void)
{
}

void sndFadeOutNopK(void)
{
}

void sndFadeOutNopL(void)
{
}

s32 sndFadeOutRet0F(void)
{
    return 0;
}

void sndFadeOutNopM(void)
{
}

s32 sndFadeOutRet0G(void)
{
    return 0;
}

void sndFadeOutNopN(void)
{
}

s32 sndFadeOutRet0H(void)
{
    return 0;
}

s32 sndFadeOutRet0I(void)
{
    return 0;
}

s32 sndFadeOutRet0J(void)
{
    return 0;
}

s32 sndFadeOutRet0K(void)
{
    return 0;
}

s32 sndFadeOutRet0L(void)
{
    return 0;
}

s32 sndFadeOutRet0M(void)
{
    return 0;
}

void sndFadeOutNopO(void)
{
}

s32 sndFadeOutRet0N(void)
{
    return 0;
}

void sndFadeOutNopP(void)
{
}

void sndFadeOutNopQ(void)
{
}

s32 sndFadeOutRet0O(void)
{
    return 0;
}

s32 sndFadeOutRet0P(void)
{
    return 0;
}

INCLUDE_ASM(btlWaitOneFrame);
INCLUDE_ASM(btlWaitOneFrameSet);
INCLUDE_ASM(btlWaitOneFrameSetB);
INCLUDE_ASM(btlWaitOneFrameSetC);
INCLUDE_ASM(btlWaitOneFrameSetD);
INCLUDE_ASM(btlWaitOneFrameSetE);
INCLUDE_ASM(btlWaitOneFrameSetF);
INCLUDE_ASM(btlWaitOneFrameSetG);
INCLUDE_ASM(btlWaitOneFrameProc);
INCLUDE_ASM(btlDbgMenuRetIdInit);
INCLUDE_ASM(btlDbgMenuRetIdInitB);
INCLUDE_ASM(btlDbgMenuRetIdProc);
INCLUDE_ASM(btlDbgMenuRetIdProcB);
INCLUDE_ASM(btlDbgMenuRetIdProcC);

s32 btlDbgMenuRet0Id5(void)
{
    return 0;
}

INCLUDE_ASM(btlDbgMenuRetIdProcD);
INCLUDE_ASM(gteRotMatrixXf);
INCLUDE_ASM(gteRotMatrixYf);
INCLUDE_ASM(gteRotMatrixZf);
INCLUDE_ASM(gteRotMatrixZfProc);
INCLUDE_ASM(btlCmdMenuResetTarget);
INCLUDE_ASM(btlCmdMenuAttackTargetMove);
INCLUDE_ASM(btlCmdMenuAttackTargetDecide);
INCLUDE_ASM(btlCmdMenuAttackTargetFirst);

void btlCmdMenuMemberDecide(void)
{
  frmUnitWork->unit[(u8)btlCmdMenuWork.order[btlCmdMenuWork.orderPos]].cmd = 3;
  btlSetCmdDecided();
}

#ifdef NON_MATCHING
/* 1 of 34 words differ: if flags&0x10 return -1; return 16 */
s32 btlCheckSkillBlocked(datSkill skillId)
{
    s32 v1 = (s16)skillId;
    if ((sysRequestBattleValueB || btlCheckNoEscapeArea() == 1) && v1 == 78)
        return 16;
    if (btlValueWork[v1].flags & 0x10)
        return -1;
    return 16;
}
#else
INCLUDE_ASM(btlCheckSkillBlocked);
#endif

INCLUDE_ASM(btlCheckSkillUsable);
INCLUDE_ASM(func_088ED988);
INCLUDE_ASM(btlSaveSkillCursor);
INCLUDE_ASM(func_088EDA7C);
INCLUDE_ASM(btlCmdMenuSkillTargetMove);
INCLUDE_ASM(btlCmdMenuSkillTargetDecide);
INCLUDE_ASM(btlSelectSkillTarget);
INCLUDE_ASM(btlCheckSkillSpMsg);
INCLUDE_ASM(btlCheckSkillSlot);
INCLUDE_ASM(btlUpdateSkillCursor);
INCLUDE_ASM(btlRestoreUnitOrder);
INCLUDE_ASM(btlApplyUnitOrder);
INCLUDE_ASM(btlOrderMenuSaveOrder);
INCLUDE_ASM(btlOrderMenuGetCursor);

void btlOrderMenuSetCursor(s32 cursor)
{
    btlOrderMenuCursor[0] = cursor;
}

INCLUDE_ASM(btlOrderMenuCancelSwap);
INCLUDE_ASM(btlOrderMenuInit);
INCLUDE_ASM(btlOrderMenuStoreCursor);

#ifdef NON_MATCHING
/* 14 of 25 words differ: target addresses btlOrderMenuCount as 8(&btlOrderMenuCursor); header has separate externs so gcc uses two lui; layout/def order issue */
s32 btlOrderMenuCheckEnd(void)
{
    if (btlOrderMenuSwapSel != -1 || btlOrderMenuCursor[2] - 1 != btlOrderMenuCursor[0])
        return 0;
    btlMenuSetEnd();
    return 1;
}
#else
INCLUDE_ASM(btlOrderMenuCheckEnd);
#endif

s32 btlOrderMenuGetSwapSel(void)
{
    return btlOrderMenuSwapSel;
}

INCLUDE_ASM(btlOrderMenuCheckChanged);
INCLUDE_ASM(btlOrderMenuUpdate);
INCLUDE_ASM(btlOrderMenuApply);
INCLUDE_ASM(btlFormationMenuUpdate);
INCLUDE_ASM(btlResultExpWinOpen);
INCLUDE_ASM(btlResultExpWinClose);
INCLUDE_ASM(btlResultInit);

s32 menuStartBarMoveInIfMovedThunk(void)
{
    return menuStartBarMoveInIfMoved();
}

INCLUDE_ASM(btlResultFree);
INCLUDE_ASM(btlResultExpWinUpdateWait);
INCLUDE_ASM(btlResultExpWinUpdateClose);
INCLUDE_ASM(btlResultCalcExpBar);
INCLUDE_ASM(btlResultSetupExpBars);
INCLUDE_ASM(btlResultCountExp);
INCLUDE_ASM(btlResultUpdateLevelUp);
INCLUDE_ASM(btlResultExpWinUpdateCount);
INCLUDE_ASM(btlResultExpWinUpdateOpen);
INCLUDE_ASM(btlResultExpWinDraw);
INCLUDE_ASM(btlResultStatWinOpen);
INCLUDE_ASM(btlResultFinish);
INCLUDE_ASM(btlResultStatWinInit);
INCLUDE_ASM(btlResultStatWinStartClose);
INCLUDE_ASM(btlResultStatWinUpdateOpen);
INCLUDE_ASM(btlResultStatWinUpdateIdle);
INCLUDE_ASM(btlResultDrawValue);
INCLUDE_ASM(btlResultSetStatRow);
INCLUDE_ASM(btlResultDrawStatBar);
INCLUDE_ASM(btlResultStatWinDraw);
INCLUDE_ASM(btlFusionCutInUpdateChars);
INCLUDE_ASM(btlFusionCutInUpdate);
INCLUDE_ASM(btlFusionCutInInit);
INCLUDE_ASM(btlFusionCutInSetChars);
INCLUDE_ASM(btlFusionPlayCutIn);
INCLUDE_ASM(btlFusionCutInDraw);
INCLUDE_ASM(btlOrderMenuStart);
INCLUDE_ASM(btlOrderMenuSaveAndStart);
INCLUDE_ASM(btlSetPartySlotParam);
INCLUDE_ASM(btlSetPartyHighlight);
INCLUDE_ASM(btlSetEnemyHighlight);
INCLUDE_ASM(btlClearEnemyHighlight);
INCLUDE_ASM(btlOrderMenuDrawList);
INCLUDE_ASM(btlClearCmdMenuPersonaWorkProc);
INCLUDE_ASM(btlSavePartyStatsRun);

void func_088F5878(void)
{
}

INCLUDE_ASM(btlClearCmdMenuPersonaWorkProcB);
INCLUDE_ASM(btlClearCmdMenuPersonaWorkProcC);
INCLUDE_ASM(frmReviveUnitCalc);

void btlClearCmdMenuPersonaWork(void)
{
    btlCmdMenuPersonaWork = 0;
}

INCLUDE_ASM(btlOrderMenuDraw);
INCLUDE_ASM(func_088F66B4);
INCLUDE_ASM(func_088F66BC);
INCLUDE_ASM(btlOrderMenuBuildList);
INCLUDE_ASM(btlOrderMenuBuildListArg0);
INCLUDE_ASM(btlOrderMenuBuildListArg1);
INCLUDE_ASM(btlOrderMenuRebuild);
INCLUDE_ASM(btlOrderMenuUpdateIntroProc);
INCLUDE_ASM(btlOrderMenuUpdateIntro);
INCLUDE_ASM(btlOrderMenuIntroStartRun);
INCLUDE_ASM(cmpOrderUpdateRun);
INCLUDE_ASM(btlOrderMenuIntroStart);
INCLUDE_ASM(btlOrderMenuInitWork);
INCLUDE_ASM(btlCmdMenuRestoreSkillCursor);
INCLUDE_ASM(btlCmdMenuSkillDrawList);
INCLUDE_ASM(btlSetSkillCursor);
INCLUDE_ASM(btlCmdMenuMemberSlideOutProcB);
INCLUDE_ASM(btlSetSkillCursorInit);
INCLUDE_ASM(btlCmdMenuMemberCloseProc);
INCLUDE_ASM(btlDrawConditionList);
INCLUDE_ASM(btlCmdMenuAnalyzeAllocBuf);
INCLUDE_ASM(btlCmdMenuAnalyzeFreeBuf);
INCLUDE_ASM(btlOrderMenuAdjustSprYGet);
INCLUDE_ASM(btlOrderMenuAdjustSprY);

void btlOrderMenuSetRecWork(frmUnit_t *unkWork8E8AF80P4)
{
  btlOrderMenuRecWork = (btlOrderMenuRec_t *)unkWork8E8AF80P4;
}

INCLUDE_ASM(func_088F898C);
INCLUDE_ASM(btlCheckOrderUnitSpecial);
INCLUDE_ASM(stsCheckUnitValid);
INCLUDE_ASM(btlFusionCondCreate);
INCLUDE_ASM(btlFusionCondInitWinProc);
INCLUDE_ASM(btlFusionCondInitWin);
INCLUDE_ASM(btlFusionCondReset);
INCLUDE_ASM(btlFusionCondWorkFree);
INCLUDE_ASM(btlFusionCondDraw);
INCLUDE_ASM(btlFusionCondResetLayoutProc);
INCLUDE_ASM(btlFusionCondResetLayout);
INCLUDE_ASM(mmpCondInitInit);
INCLUDE_ASM(btlFusionDrawCond);
INCLUDE_ASM(func_088FA5D4);
INCLUDE_ASM(func_088FA5DC);
INCLUDE_ASM(btlFusionFindGroup);
INCLUDE_ASM(func_088FA66C);
INCLUDE_ASM(btlFusionRestoreGroups);
INCLUDE_ASM(btlGetFusionWorkGet);
INCLUDE_ASM(btlGetFusionWorkGetB);
INCLUDE_ASM(btlGetFusionWork);
INCLUDE_ASM(btlFormationSwapDown);
INCLUDE_ASM(btlFormationSwapUp);
INCLUDE_ASM(btlFormationMoveUp);
INCLUDE_ASM(btlFormationMoveDown);
INCLUDE_ASM(btlFusionCheckAnyReady);
INCLUDE_ASM(btlFusionSetGroup);
INCLUDE_ASM(btlFusionSetGroupProc);
INCLUDE_ASM(btlOrderHelpDrawFusionCond);
INCLUDE_ASM(btlFusionBuildOrder);
INCLUDE_ASM(btlFusionBuildOrderProc);
INCLUDE_ASM(btlFusionOrderStart);

void btlFusionOrderStartNop(void)
{
}

void sprObjCreatePreNop(void)
{
}

void btlFusionOrderStartNopB(void)
{
}

void btlFusionOrderStartNopC(void)
{
}

void btlFusionOrderStartNopD(void)
{
}

void btlFusionOrderStartNopE(void)
{
}

INCLUDE_ASM(btlVoiceIdPairsProcId62);
INCLUDE_ASM(btlFusionOrderStartNopEProc);
INCLUDE_ASM(sprObjCreate);
INCLUDE_ASM(sprObjFree);
INCLUDE_ASM(sprObjFuncTableSetId1);
INCLUDE_ASM(sprObjFuncTableSetId2);
INCLUDE_ASM(sprObjFuncTableSetId4);
INCLUDE_ASM(sprObjFuncTableProcId9);

void sprSetDrawMode(s32 a1, s32 a2, s32 a3)
{
    sprDrawMode = a1;
}

INCLUDE_ASM(btlDrawSceneProc);
INCLUDE_ASM(sprGetDefaultAnim);
INCLUDE_ASM(btlDrawSprObj);
INCLUDE_ASM(sprObjSetAnimPreNopDraw);

void sprObjSetAnimPreNop(void)
{
}

INCLUDE_ASM(sprObjSetAnimPreNopCalc);
INCLUDE_ASM(sprObjSetAnimPreNopSet);
INCLUDE_ASM(sprObjSetAnimPreNopSetB);
INCLUDE_ASM(sprObjSetAnimCalc);
INCLUDE_ASM(sprObjSetAnim);
INCLUDE_ASM(sprPoolUpdateObjs);
INCLUDE_ASM(sprObjFuncTableUpdateId0);
INCLUDE_ASM(sprObjFuncTableProcId3);

#ifdef NON_MATCHING
/* 16 of 16 words differ: gap closed (fade, sprObjCreateState); 17/16: retail seh into v1, bltz, li v0 K used for both sb and return; tried member -=, s16 local if/else both orders, shared state var */
s32 sprObjFuncTableProcId8(sprObjFuncTableWorkH_t *a1)
{
    sprObj_t *obj = a1->obj;
    s16 fade = obj->fade - 0x400;
    s32 state;

    obj->fade = fade;
    if (fade < 0) {
        state = 3;
        obj->flags = (obj->flags & ~6) | 4;
    } else {
        state = 1;
    }
    obj->sprObjCreateState = state;
    return state;
}
#else
INCLUDE_ASM(sprObjFuncTableProcId8);
#endif

INCLUDE_ASM(sprPoolInitProc);
INCLUDE_ASM(sprPoolInit);
INCLUDE_ASM(btlDrawSprObjs);
INCLUDE_ASM(btlDrawSprObjsProc);
INCLUDE_ASM(sprObjFuncTableUpdateId6);
INCLUDE_ASM(sprObjFuncTableUpdateId10);
INCLUDE_ASM(sprObjFuncTableInitId11);
INCLUDE_ASM(sprObjFuncTableUpdateId12);
INCLUDE_ASM(sprObjFuncTableUpdateId13);
INCLUDE_ASM(sprObjFuncTableUpdateId14);
INCLUDE_ASM(sprObjFuncTableProcId15);
INCLUDE_ASM(utlPoolInit);
INCLUDE_ASM(utlPoolAlloc);
INCLUDE_ASM(utlPoolUpdate);
INCLUDE_ASM(utlPoolCount);
INCLUDE_ASM(fldObjShadowsInit);
INCLUDE_ASM(fldObjShadowAdd);
INCLUDE_ASM(fldObjShadowSetFlags);
INCLUDE_ASM(fldObjShadowClearFlags);
INCLUDE_ASM(fldObjShadowReset);
INCLUDE_ASM(fldObjShadowSetParam);
INCLUDE_ASM(cmbUpdateSpritesSet);
INCLUDE_ASM(fldObjShadowSetPosSet);
INCLUDE_ASM(fldObjShadowSetPos);
