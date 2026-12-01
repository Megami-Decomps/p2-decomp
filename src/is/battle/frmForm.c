#include "common.h"
#include "battle/frmForm.h"
#include "lib/crt/crt0.h"
#include "section/bss_0001.h"
#include "system/sysMain.h"

INCLUDE_ASM(frmGetModelWidth);
INCLUDE_ASM(frmGetModelHeight);
INCLUDE_ASM(frmGetModelHeightDraw);
INCLUDE_ASM(frmInitUnitWork);
INCLUDE_ASM(frmInitUnitWorkProc);
INCLUDE_ASM(frmInitUnitWorkProcB);
INCLUDE_ASM(frmInitUnitWorkProcC);
INCLUDE_ASM(frmCreateUnitShadowProc);
INCLUDE_ASM(frmCreateUnitShadowUpdate);
INCLUDE_ASM(frmCreateUnitShadow);

void frmCreateUnitShadowArg0(frmUnit_t *unkWork8E8AF80P4, s32 a2)
{
    frmCreateUnitShadow(unkWork8E8AF80P4, 0);
}

void frmCreateUnitShadowArg1(frmUnit_t *unkWork8E8AF80P4)
{
    frmCreateUnitShadow(unkWork8E8AF80P4, 1);
}

INCLUDE_ASM(frmCreateUnitSpr);
INCLUDE_ASM(btlEcmFreeEventObjsProc);
INCLUDE_ASM(frmGetUnitEnemyKind);
INCLUDE_ASM(frmRollUnitSpeed);
INCLUDE_ASM(frmRollUnitSpeedProc);
INCLUDE_ASM(frmFreeUnitObjs);
INCLUDE_ASM(btlResultWinQuoteCalc);
INCLUDE_ASM(btlActCmdSkillProc);
INCLUDE_ASM(frmUpdateUnitModelSlotSet);
INCLUDE_ASM(frmUpdateUnitModelSlotProc);
INCLUDE_ASM(comUpdateSpriteLoadSet);
INCLUDE_ASM(frmUpdateUnitModelSlot);
INCLUDE_ASM(frmRollUnitSpeedNopCalc);

void frmRollUnitSpeedNop(void)
{
}

INCLUDE_ASM(frmRollUnitSpeedNopProc);
INCLUDE_ASM(frmRollUnitSpeedNopCalcB);
INCLUDE_ASM(frmRollUnitSpeedNopProcB);
INCLUDE_ASM(frmRollUnitSpeedNopProcC);
INCLUDE_ASM(frmGetUnitPosGet);
INCLUDE_ASM(frmGetUnitPosSet);
INCLUDE_ASM(frmGetUnitPosSetB);
INCLUDE_ASM(frmGetUnitPosProc);
INCLUDE_ASM(frmGetUnitPosProcB);
INCLUDE_ASM(frmGetUnitPos);
INCLUDE_ASM(btlActRunTurnCalc);
INCLUDE_ASM(frmGetUnitCellPos);
INCLUDE_ASM(frmResetUnitAnim);
INCLUDE_ASM(btlGetUnitCmdNameProc);
INCLUDE_ASM(btlGetUnitCmdName);
INCLUDE_ASM(frmGetUnitParts);
INCLUDE_ASM(frmGetUnitPartsProc);
INCLUDE_ASM(frmResetUnitListCalc);
INCLUDE_ASM(emtFindFreePosProc);
INCLUDE_ASM(frmResetUnitListCalcB);
INCLUDE_ASM(frmResetUnitListRun);
INCLUDE_ASM(frmResetUnitList);
INCLUDE_ASM(frmSetUnitListEnd);
INCLUDE_ASM(frmSetUnitListEndSet);
INCLUDE_ASM(frmGetSideTableValue);
INCLUDE_ASM(frmCheckUnitCmdAllowed);
INCLUDE_ASM(frmGetUnitModelType);
INCLUDE_ASM(frmCheckPersonaCompat);

void frmSaveUnitCmd(frmCmdArgs_t *args)
{
    frmUnit_t *unit = &frmUnitWork->unit[args->unit];

    unit->cmdPrev = unit->cmd;
    unit->targetPrev = unit->target;
    unit->skillIdPrev = unit->skillId;
}

void frmRestoreUnitCmd(frmCmdArgs_t *args)
{
    frmUnit_t *unit = &frmUnitWork->unit[args->unit];

    unit->cmd = unit->cmdPrev;
    unit->target = unit->targetPrev;
    unit->skillId = unit->skillIdPrev;
}

INCLUDE_ASM(frmApplyPersonaRankUp);
INCLUDE_ASM(frmCheckUnitSkill);
INCLUDE_ASM(frmGetPersonaSkillRank);
INCLUDE_ASM(frmGetPersonaRankExp);
INCLUDE_ASM(frmFindUnitByPersona);
INCLUDE_ASM(frmGetEnemySkillRank);
INCLUDE_ASM(frmGetEnemySkillParam);
INCLUDE_ASM(frmGetSkillRankBySlot);
INCLUDE_ASM(frmGetPersonaSpCost);
INCLUDE_ASM(frmCheckSpItem);
INCLUDE_ASM(frmCheckUnitSpEnough);
INCLUDE_ASM(frmCheckItemCmd);
INCLUDE_ASM(frmGetDefeatedSide);
INCLUDE_ASM(frmCheckSpecialId);
INCLUDE_ASM(frmCopyUnitPosToParts);
INCLUDE_ASM(frmSetUnitMesId);
INCLUDE_ASM(frmFindUnitByChar);
INCLUDE_ASM(frmSetUnitPos);
INCLUDE_ASM(frmSetCmdBossIndex);
INCLUDE_ASM(frmGetUnitModelId);
INCLUDE_ASM(frmSetUnitMatrix);
INCLUDE_ASM(frmFindPosNearUnit);
INCLUDE_ASM(frmBackupUnits);
INCLUDE_ASM(frmFindLivingUnitByChar);
INCLUDE_ASM(frmSaveLastCmds);
INCLUDE_ASM(frmFindFreePosDir);
INCLUDE_ASM(frmSetUnitStatus);
INCLUDE_ASM(frmSetUnitDefeated);
INCLUDE_ASM(frmCheckUnitSpecial);
INCLUDE_ASM(frmCheckSkillCmd);
INCLUDE_ASM(frmCreateUnit);
INCLUDE_ASM(frmSetUnitDir);
INCLUDE_ASM(frmSetUnitStatusAnim);
INCLUDE_ASM(frmFindNextUnit);
INCLUDE_ASM(frmFindNextUnitAll);
INCLUDE_ASM(frmGetUnitList);
INCLUDE_ASM(frmGetLivingUnitList);
INCLUDE_ASM(frmCheckUnitCmd);
INCLUDE_ASM(frmReviveUnit);
INCLUDE_ASM(frmLoadLastCmds);
INCLUDE_ASM(frmGetUnitListOrLiving);
INCLUDE_ASM(frmResetUnitObjs);
INCLUDE_ASM(frmDrawUnits);
INCLUDE_ASM(frmSetUnitMapCells);
INCLUDE_ASM(frmAddUnit);
INCLUDE_ASM(frmAddUnitArgArgProc);
INCLUDE_ASM(frmAddUnitArg1Arg0);
INCLUDE_ASM(frmAddUnitArg0Arg0);
INCLUDE_ASM(frmAddPersonaRankExp);
INCLUDE_ASM(btlInitPartyWorkProc);
INCLUDE_ASM(btlInitPartyWork);
INCLUDE_ASM(frmSetUnitAnim);
INCLUDE_ASM(frmCompareUnitDistCalc);
INCLUDE_ASM(frmCompareUnitDist);
INCLUDE_ASM(frmResetShadowSlots);
INCLUDE_ASM(frmCreateShadowObj);
INCLUDE_ASM(frmFreeUnitEffectSprs);
INCLUDE_ASM(frmFreeUnitEffectSprsDraw);
INCLUDE_ASM(frmCalcMoveNearPos);

void frmCompareUnitDistNop(void)
{
}

INCLUDE_ASM(frmCompareUnitDistNopProc);
INCLUDE_ASM(frmCompareUnitDistNopRun);
INCLUDE_ASM(btlInitUnits);
INCLUDE_ASM(frmClearEnableMap);
INCLUDE_ASM(frmClearEnableMapGet);
INCLUDE_ASM(frmMarkEnableAreaProc);
INCLUDE_ASM(frmMarkEnableArea);
INCLUDE_ASM(frmUnmarkEnableArea);
INCLUDE_ASM(frmUnmarkEnableAreaProc);
INCLUDE_ASM(frmFindPosNearUnitProc);
INCLUDE_ASM(frmInitEnableMap);
INCLUDE_ASM(frmInitEnableMapProc);
INCLUDE_ASM(frmEnableList);
INCLUDE_ASM(frmEnableListSet);
INCLUDE_ASM(frmEnableListRun);
INCLUDE_ASM(frmFindUnitTask);

void frmFindUnitTaskNop(void)
{
}

void btlSetEscapeFlag(s32 a1, s32 a2, s32 a3)
{
    btlEscapeFlag = a1;
}

INCLUDE_ASM(btlSetEscapeFlagRun);
INCLUDE_ASM(frmCheckTaskFunc);
INCLUDE_ASM(frmInitTaskList);
INCLUDE_ASM(frmInitTaskListRun);
INCLUDE_ASM(btlUpdateFrameRun);
INCLUDE_ASM(frmInitTaskListProc);
INCLUDE_ASM(frmUpdateHpChangeRun);
INCLUDE_ASM(frmUpdateHpChangeRunB);
INCLUDE_ASM(frmUpdateHpChangeRunC);
INCLUDE_ASM(frmUpdateHpChange);
INCLUDE_ASM(frmUpdateSpChange);
INCLUDE_ASM(frmUpdateSpChangeProc);
INCLUDE_ASM(frmUpdateSpChangeRun);
INCLUDE_ASM(frmUpdateSpChangeUpdate);
INCLUDE_ASM(frmStartHpChangeLoad);
INCLUDE_ASM(btlPlayEscapeProc);
INCLUDE_ASM(frmStartHpChangeProc);
INCLUDE_ASM(frmStartHpChangeRun);
INCLUDE_ASM(frmStartHpChange);
INCLUDE_ASM(frmStartSpChange);
INCLUDE_ASM(frmStartSpChangeRun);
INCLUDE_ASM(frmInitModelSlotsRun);
INCLUDE_ASM(btlPlayDefeatRun);
INCLUDE_ASM(frmInitModelSlots);

void frmInitModelSlotsNop(void)
{
}

INCLUDE_ASM(frmAllocModelSlot);

s32 frmGetModelSlotData(char index)
{
  return (s32)frmModelSlotWork->slots[index].modelSlotData;
}

INCLUDE_ASM(frmAllocModelSlotData);

s32 frmCreateUnitShadowGet(char index)
{
  return frmModelSlotWork->slots[index].count;
}

INCLUDE_ASM(frmGetModelSlotTexGet);

s32 frmGetModelSlotTex(char index)
{
  return (s32)frmModelSlotWork->slots[index].modelSlotTex;
}

INCLUDE_ASM(frmGetModelSlotTexPos);
INCLUDE_ASM(frmGetModelSlotClutPos);
INCLUDE_ASM(frmCreateUnitSprGet);
INCLUDE_ASM(frmCreateUnitSprGetB);
INCLUDE_ASM(frmGetModelSlot);
INCLUDE_ASM(frmFindAllocModelSlot);
INCLUDE_ASM(frmFindModelSlotByOwner);
INCLUDE_ASM(frmFindFreeModelSlot);
INCLUDE_ASM(frmCountModelSlotsByOwner);
INCLUDE_ASM(frmFindModelSlotByState);
INCLUDE_ASM(frmFindModelSlotByStateCalc);
INCLUDE_ASM(frmFindModelSlotById);
INCLUDE_ASM(sysModeBattleProcB);
INCLUDE_ASM(btlLoadPartyModelsProc);
INCLUDE_ASM(btlLoadPartyModels);

void frmFindModelSlotByIdNop(void)
{
}

INCLUDE_ASM(frmLoadModelCb);

s32 frmGetModelLoaded(s32 a1, s32 a2)
{
    return frmModelLoaded;
}

INCLUDE_ASM(frmLoadModelEntry);
INCLUDE_ASM(btlAllocPersonaModel);
INCLUDE_ASM(btlSetIntroBgmIdLoad);
INCLUDE_ASM(btlSetIntroBgmIdCalc);
INCLUDE_ASM(btlSetIntroBgmIdGet);
INCLUDE_ASM(btlSetIntroBgmId);

void btlFreeEncounterPictures(void)
{
    s32 i;
    u32 *p = btlEncounterPictures;

    for (i = 305; i < 310; i++, p++) {
        *p = 0;
        drawFreePicture(i);
    }
    drawFreePicture(310);
    drawFreePicture(311);
    drawFreePicture(312);
    drawFreePicture(313);
}

INCLUDE_ASM(fclLoadEffectBnpEntry);

void frmClearModelLoadAddr()
{
  frmModelLoadAddr = 0;
}

INCLUDE_ASM(frmSetupModelSlot);
INCLUDE_ASM(btlInitUnitsInit);
INCLUDE_ASM(btlSetupPloadModelSlotProc);
INCLUDE_ASM(btlSetupPloadModelSlot);
INCLUDE_ASM(frmLoadModel);
INCLUDE_ASM(frmLoadPersonaModel);
INCLUDE_ASM(btlFreeEncounterRes);
