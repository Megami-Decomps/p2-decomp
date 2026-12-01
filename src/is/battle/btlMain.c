#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlMain.h"
#include "battle/btlOrder.h"
#include "battle/btlPreload.h"
#include "battle/frmForm.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"

INCLUDE_ASM(datGetEnemyRec);
INCLUDE_ASM(datCopyMemberRec);
INCLUDE_ASM(datGetFlagSkill);
INCLUDE_ASM(datGetItemPersonaBonus);
INCLUDE_ASM(datCalcMemberCombatStats);
INCLUDE_ASM(datCalcPersonaCombatStats);
INCLUDE_ASM(datGetResistId);
INCLUDE_ASM(datSetupUnitStatsFrom);
INCLUDE_ASM(datSetupUnitStats);
INCLUDE_ASM(datSetupPersonaItem);

#ifdef NON_MATCHING
/* 0 of 5 words differ: 1 word, needs datSetupPersonaItem proto fix a4 u8 (proto_fixes.tsv) */
void datSetupPersona(s16 id, sysGameRec_t *persona, u8 keep)
{
    datSetupPersonaItem(id, persona, 0, keep);
}
#else
INCLUDE_ASM(datSetupPersona);
#endif

INCLUDE_ASM(datGetDemonMesName);
INCLUDE_ASM(datGetEnemyName);
INCLUDE_ASM(datGetArcana);
INCLUDE_ASM(datGetPersonaMesName);

u8 * datGetSkillMesName(s16 id) {
    return (u8 *)datSkillMesNames + datSkillMesNames[id + 1];
}

INCLUDE_ASM(datGetItemMesName);
INCLUDE_ASM(datGetItemRec);
INCLUDE_ASM(datAppendMes);
INCLUDE_ASM(datCopyMes);
INCLUDE_ASM(datFormatDigits);
INCLUDE_ASM(datGetMemberLuck);
INCLUDE_ASM(datGetItemTypeMesName);

#ifdef NON_MATCHING
/* 32 of 34 words differ: datArcanaRangeTables is a pointer var (lw %lo), header s32[1]; (char*)tbl[0] used; target merges both returns after loop (a0=0 when not found), tried return-in-loop and break/r */
char *datGetDemonArcanaName(s16 id)
{
    char *p = datArcanaRangeTables;
    u32 v = id & 0x7FFF;
    s32 i = 0;
    s32 r = 0;
    do {
        u32 lo = (u8)*p;
        if (v >= lo) {
            if (v < lo + (u8)p[1]) {
                r = i;
                break;
            }
        }
        i++;
        p += 2;
    } while (i != 35);
    return &datArcanaCodeNames[11 * r];
}
#else
INCLUDE_ASM(datGetDemonArcanaName);
#endif

INCLUDE_ASM(datGetPersonaArcanaName);
INCLUDE_ASM(datAppendMesSpace);
INCLUDE_ASM(btlDrawClearOts);
INCLUDE_ASM(btlDrawSync);
INCLUDE_ASM(btlDrawSetPrimBuf);
INCLUDE_ASM(btlDrawSetPrimBufCalc);
INCLUDE_ASM(btlDrawSetOt);
INCLUDE_ASM(btlDrawClearOt);
INCLUDE_ASM(btlDrawOt);

void btlDrawOtNop(void)
{
}

void btlDrawResetPrimBufPreNop(void)
{
}

INCLUDE_ASM(btlDrawResetPrimBuf);
INCLUDE_ASM(btlDrawInit);
INCLUDE_ASM(btlDrawSwap);
INCLUDE_ASM(btlWaitOneFrameArgWait);
INCLUDE_ASM(btlWaitOneFrameArg0);

void btlDrawSwapNop(void)
{
}

void btlSetDrawOrigin(s16 x, s16 y)
{
    btlDrawOrigin[1] = y;
    btlDrawOrigin[0] = x;
}

void btlSetDrawOriginNop(s32 a1, s32 a2)
{
}

void btlDebugPrint(s32 a1, s32 a2)
{
}

void btlDebugLocate(s32 x, s32 y)
{
}

void btlDebugPrintFlag(s32 on)
{
}

void btlDebugPrintFlagNop(void)
{
}

void btlInitHookWorkPreNop(void)
{
}

void btlDebugPrintFlagNopB(void)
{
}

void btlDebugPrintFlagNopC(void)
{
}

void btlDebugPrintFlagNopD(void)
{
}

void btlDebugPrintFlagNopE(void)
{
}

void btlDebugPrintFlagNopF(void)
{
}

INCLUDE_ASM(btlInitHookWork);

void btlInitHookWorkNop(void)
{
}

void btlCheckHookDonePreNop(void)
{
}

INCLUDE_ASM(btlCheckHookDone);

s32 btlGetHookStartTime()
{
  return btlHookStartTime;
}

void btlGetHookStartTimeNop(void)
{
}

void btlSetTaskUpdatePreNop(void)
{
}

void btlGetHookStartTimeNopB(void)
{
}

void btlGetHookStartTimeNopC(void)
{
}

void btlGetHookStartTimeNopD(void)
{
}

INCLUDE_ASM(btlSetTaskUpdate);

void btlResetTaskUpdate(void)
{
    btlHookWork->nop = btlUpdateTaskNop;
}

void btlUpdateHookNop(void)
{
}

void btlUpdateTaskNop(void)
{
}

INCLUDE_ASM(btlGetStageAreaId);
INCLUDE_ASM(btlMakeBossMesNames);

u16 *btlGetBossMes(s16 id) {
    return (u16 *)((char *)btlBossMesTable + btlBossMesTable[id - 159]);
}

INCLUDE_ASM(func_0890289C);
INCLUDE_ASM(btlPlayCharVoice);

void btlPlayCharVoiceNop(void)
{
}

void btlClearMesNamesLoaded(void)
{
    btlMesNamesLoaded = 0;
}

void btlClearMesNamesLoadedNop(void)
{
}

INCLUDE_ASM(btlRotateFormationPos);
INCLUDE_ASM(btlCompareId);
INCLUDE_ASM(btlPlaceFormationUnits);
INCLUDE_ASM(btlSaveMemberFlags);
INCLUDE_ASM(btlInitScreen);
INCLUDE_ASM(btlSetQuoteUnitFirst);

void btlSetQuoteUnitNext(s8 unit)
{
    btlQuoteUnitNext[0] = unit;
}

INCLUDE_ASM(btlSelectQuoteUnit);

s32 btlGetWinQuoteUnit(void)
{
    return btlWinQuoteUnit;
}

INCLUDE_ASM(btlUpdateQuote);
INCLUDE_ASM(btlGetWorkBase);

void btlGetWorkBaseNop(void)
{
}

INCLUDE_ASM(btlPlayEventIntro);

void btlLoadLastCmds(void)
{
    itemGetPersonaCarryMaxProcC();
    frmLoadLastCmds();
}

INCLUDE_ASM(btlSavePartyStats);
INCLUDE_ASM(btlInitPadKeys);
INCLUDE_ASM(btlSetEffectPool);
INCLUDE_ASM(btlResetResultEffectPool);
INCLUDE_ASM(btlSetMesBuffer);
INCLUDE_ASM(btlSetBufferLayout);

s32 btlGetMesBufferIndex(void)
{
    return btlMesBufferIndex;
}

INCLUDE_ASM(btlResetFrameStep);

void btlResetFrameStepNop(void)
{
}

INCLUDE_ASM(btlDrawResetEnv);

void btlSprSetCopyHook(void)
{
    fldCharaSprPool->nop = btlSprCopyPrims;
}

void *btlSprSetCopyHookSet(s8 index)
{
    sprPool_t *result;

    result = (sprPool_t *)((char *)fldCharaSprPool + 92 * index);
    result->obj[0].funcIndex = 0;
    return result;
}

INCLUDE_ASM(btlSprCopyPrims);
INCLUDE_ASM(btlSetStateBit);
INCLUDE_ASM(btlClearStateBit);
INCLUDE_ASM(btlCheckStateBit);

void btlCheckStateBitNop(void)
{
}

INCLUDE_ASM(btlDrawSetFrameWork);

s32 btlGetEffectBase(void)
{
    return (s32)btlGetWorkMem() + 1536000;
}

void btlGetEffectBaseNop(void)
{
}

void btlGetFrameStepPreNop(void)
{
}

INCLUDE_ASM(btlGetFrameStep);

void btlDrawAllocPrim(btlUpdateLightsWork_t **btlWork8E88948P108, s32 index)
{
    btlUpdateLightsWork_t *primBufBuf;

    primBufBuf = btlDrawWork->primBufBuf;
    btlDrawWork->primBufBuf = (btlUpdateLightsWork_t *)((char *)primBufBuf + index);
    *btlWork8E88948P108 = primBufBuf;
}

void btlDrawAllocPrimNop(void)
{
}

INCLUDE_ASM(btlDrawAllocPrimNopGet);

void btlCheckEffectSkipPreNop(void)
{
}

void btlDrawAllocPrimNopB(s32 a1)
{
}

void btlDrawAllocPrimNopC(s32 a1)
{
}

void btlDrawAllocPrimNopD(s32 a1)
{
}

INCLUDE_ASM(btlCheckEffectSkip);

s32 btlCheckEffectSkipStub(void)
{
    return 0;
}

INCLUDE_ASM(btlDrawScene);
INCLUDE_ASM(btlRestoreMemberFlags);
INCLUDE_ASM(btlCheckQuoteShown);
INCLUDE_ASM(btlUpdateFrame);
INCLUDE_ASM(btlWaitFrames);
INCLUDE_ASM(btlStartEcmEvent);
INCLUDE_ASM(btlLoadPartyPersonaModels);
INCLUDE_ASM(btlDebugPlaySkillEffect);
INCLUDE_ASM(btlLoadMesNames);
INCLUDE_ASM(btlUpdateResultFrame);
INCLUDE_ASM(btlSetFormationPositions);
INCLUDE_ASM(btlResetUnitPositions);
INCLUDE_ASM(btlInitFormationPositions);
INCLUDE_ASM(btlInitBattle);
INCLUDE_ASM(btlResetEffectPoolWait);
INCLUDE_ASM(btlResetEffectPool);
INCLUDE_ASM(btlReloadUnitCmds);
INCLUDE_ASM(btlPlayQuote);

void btlPlayEscapeQuote(void)
{
    btlPlayQuote(2);
}

void btlPlayWinQuote(void)
{
    btlPlayQuote(1);
}

INCLUDE_ASM(btlPlayStartQuote);
INCLUDE_ASM(btlPlayIntro);
INCLUDE_ASM(btlPlayDefeat);
INCLUDE_ASM(btlInitEventStart);
INCLUDE_ASM(sysModeBattle);
INCLUDE_ASM(btlGetCmdBuf);
INCLUDE_ASM(btlInitVersionText);
INCLUDE_ASM(btlGetVersionText);

#ifdef NON_MATCHING
/* 8 of 10 words differ: nonmatch: do-while clear loop, lui order of btlFusionList differs (4 register-only) */
void btlFusionClearQueue(void)
{
    s32 *v0;

    v0 = btlFusionQueue;
    do
    {
        *v0 = 0;
        v0 += 14;
    } while (v0 != (s32 *)&btlFusionList);
}
#else
INCLUDE_ASM(btlFusionClearQueue);
#endif

void btlFusionClearQueueNop(void)
{
}

INCLUDE_ASM(btlFusionSetKnown);
INCLUDE_ASM(btlFusionSetCount);
INCLUDE_ASM(btlFusionCheckKnown);
INCLUDE_ASM(btlFusionGetCount);
INCLUDE_ASM(btlFusionCopyFlags);
INCLUDE_ASM(btlFusionDisableFlagCopy);
INCLUDE_ASM(btlFusionEnableFlagCopy);
INCLUDE_ASM(btlFusionAddQueue);
INCLUDE_ASM(btlFusionRemoveQueueBySpell);
INCLUDE_ASM(btlFusionRemoveQueue);

#ifdef NON_MATCHING
/* 6 of 6 words differ: retest */
void btlFusionSetUsed(void)
{
    btlFusionFlagWork.btlFusionFlagMode |= 1;
}
#else
INCLUDE_ASM(btlFusionSetUsed);
#endif

INCLUDE_ASM(btlCheckIdAlias);

s32 btlFusionGetListCount(void)
{
    return btlFusionFlagWork.btlFusionListCount;
}

INCLUDE_ASM(btlFusionGetListEntry);
INCLUDE_ASM(btlFusionFindQueue);
INCLUDE_ASM(btlFusionGetQueue);
INCLUDE_ASM(btlFusionFinishQueue);
INCLUDE_ASM(btlFusionCheckMembersReady);
INCLUDE_ASM(btlFusionStartAction);
INCLUDE_ASM(btlFusionGetQueueMembers);
INCLUDE_ASM(btlFusionMakeList);
INCLUDE_ASM(btlFusionAddQueueFromList);
INCLUDE_ASM(btlFusionFindUndoneQueue);
INCLUDE_ASM(btlFusionFindQueueBySpell);
INCLUDE_ASM(btlFusionPruneQueue);
INCLUDE_ASM(btlFusionCancelAllQueue);
INCLUDE_ASM(btlFusionFinishAllQueue);
INCLUDE_ASM(btlFusionUpdateUnitTurn);

void btlSetFirstActUnit(s8 unit)
{
    btlFirstActUnit[0] = unit;
}

INCLUDE_ASM(btlGetFirstActUnit);
INCLUDE_ASM(btlSetFirstActTarget);
INCLUDE_ASM(btlCheckPartyUnit);

s32 btlCheckEnemyUnit(frmUnit_t *unit)
{
    return (unit->unitsFlags & 0x1E) == 4;
}

INCLUDE_ASM(btlCheckPartyOrEnemyUnit);

frmUnit_t **btlGetActOrder(void)
{
    return &btlActOrder;
}

void *btlGetSaveActOrderBuf(void)
{
    return &btlSaveActOrderBuf;
}

s32 btlGetActIndex(void)
{
    return btlActIndex;
}

void btlSetActIndex(s32 index)
{
    btlActIndex = index;
}

INCLUDE_ASM(btlCompareUnitSpeed);
INCLUDE_ASM(btlCompareUnitSlot);

void btlSortUnitsBySpeed(frmUnit_t **list, u32 n)
{
    if (n)
        qsort(list, n, 4u, btlCompareUnitSpeed);
}

void btlSortUnitsBySlot(frmUnit_t **list, u32 n)
{
    if (n)
        qsort(list, n, 4u, btlCompareUnitSlot);
}

INCLUDE_ASM(btlGetPartyUnitsSorted);

void btlSortUnitsByPriority(frmUnit_t **list, u32 n)
{
    if (n)
        qsort(list, n, 4u, btlCompareUnitSlot);
}

INCLUDE_ASM(btlMakeActNodes);
INCLUDE_ASM(btlCopyActNodes);

void btlSetActRotateEnable(s32 value)
{
    btlActRotateEnable = value;
}

s32 btlGetActRotateEnable(void)
{
    return btlActRotateEnable;
}

INCLUDE_ASM(btlAddActOrder);

void btlSetPartyOrderEnable(s32 value)
{
    btlPartyOrderEnable = value;
}

s32 btlGetPartyOrderEnable(void)
{
    return btlPartyOrderEnable;
}

void btlGetPartyOrderEnableNop(void)
{
}

INCLUDE_ASM(btlGetActOrderIds);

frmUnit_t **btlGetActOrderSave(void)
{
    return &btlActOrderSave;
}

INCLUDE_ASM(btlSetActOrderIds);
INCLUDE_ASM(btlPackActOrder);
INCLUDE_ASM(btlSaveActOrder);
INCLUDE_ASM(btlRestoreActOrder);
INCLUDE_ASM(btlCollectActUnits);
INCLUDE_ASM(btlRotateActOrder);
INCLUDE_ASM(btlMakeActOrderBySlot);
INCLUDE_ASM(btlMakeActOrderBySpeed);
INCLUDE_ASM(btlAppendActNode);
INCLUDE_ASM(btlSortPartyActList);
INCLUDE_ASM(btlSortPartyActOrder);
INCLUDE_ASM(btlUpdatePartyOrder);
INCLUDE_ASM(btlResetPartyOrderBySpeed);

s32 btlGetModelOffsetLeft(s16 model, s8 dir)
{
    return frmModelOffsetTable[model & 0xFFF][2 * (dir & 1)] - 128;
}

s32 btlGetModelOffsetTop(s16 model, s8 dir)
{
    return frmModelOffsetTable[model & 0xFFF][2 * (dir & 1) + 1] - 128;
}

s32 btlGetModelOffsetRight(s16 model, s8 dir)
{
    return frmModelOffsetTable[model & 0xFFF][2 * (dir & 1) + 4] - 128;
}

s32 btlGetModelOffsetBottom(s16 model, s8 dir)
{
    return frmModelOffsetTable[model & 0xFFF][2 * (dir & 1) + 5] - 128;
}

INCLUDE_ASM(btlGetModelOffsetParam);
