#include "common.h"
#include "battle/btlAct.h"
#include "battle/btlFusionCond.h"
#include "battle/btlMenuOp.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlText.h"
#include "section/bss_0001.h"
#include "title/ttlScreen.h"

INCLUDE_ASM(btlAnalyzeInitLayout);

void btlAnalyzeHideInfo(void)
{
    btlCloseTextWork(btlAnalyzeWork);
}

INCLUDE_ASM(btlAnalyzeShowTabs);
INCLUDE_ASM(btlAnalyzeHideTabs);
INCLUDE_ASM(btlAnalyzeOpenPage);
INCLUDE_ASM(btlAnalyzeCloseSkillPage);
INCLUDE_ASM(btlAnalyzeCloseStatsPage);
INCLUDE_ASM(btlAnalyzeCloseDescPage);
INCLUDE_ASM(btlAnalyzeCloseItemPage);
INCLUDE_ASM(btlAnalyzeHideMarks);
INCLUDE_ASM(btlAnalyzeShowInfo);
INCLUDE_ASM(btlAnalyzeOpenSkillPage);
INCLUDE_ASM(btlAnalyzeOpenStatsPage);
INCLUDE_ASM(btlAnalyzeOpenDescPage);
INCLUDE_ASM(btlAnalyzeOpenItemPage);
INCLUDE_ASM(btlPersonaViewInitLayout);
INCLUDE_ASM(btlPersonaViewShowInfo);
INCLUDE_ASM(btlPersonaViewSetSpCost);

void btlPersonaViewHideInfo(void)
{
    btlCloseTextWork(btlPersonaViewWork);
}

void btlPersonaViewSetInfoHidden(void)
{
    btlPersonaViewWork->flags |= 0x100u;
}

INCLUDE_ASM(btlPersonaViewShowStats);
INCLUDE_ASM(btlPersonaViewHideStats);
INCLUDE_ASM(btlPersonaViewShowParams);
INCLUDE_ASM(btlPersonaViewHideParams);
INCLUDE_ASM(btlPersonaViewShowEquip);
INCLUDE_ASM(btlPersonaViewHideEquip);
INCLUDE_ASM(btlPersonaViewShowExp);
INCLUDE_ASM(btlPersonaViewHideExp);
INCLUDE_ASM(btlPersonaViewShowFrame);
INCLUDE_ASM(btlPersonaViewHideFrame);
INCLUDE_ASM(btlPersonaViewShowPanel);
INCLUDE_ASM(btlPersonaViewHidePanel);
INCLUDE_ASM(btlPersonaViewHideHpSp);
INCLUDE_ASM(btlPersonaViewShowSkillFrame);
INCLUDE_ASM(btlPersonaViewHideSkillFrame);
INCLUDE_ASM(btlPersonaViewSetCursorRow);
INCLUDE_ASM(btlPersonaViewShowSkills);
INCLUDE_ASM(btlPersonaViewHideSkills);
INCLUDE_ASM(btlPersonaViewShowDesc);
INCLUDE_ASM(btlPersonaViewHideDesc);

void btlPersonaViewHideDescNop(s32 persona)
{
}

INCLUDE_ASM(btlPersonaViewHideDetail);
INCLUDE_ASM(btlPersonaViewSetDetailHidden);
INCLUDE_ASM(btlPersonaViewShowHpSp);
INCLUDE_ASM(btlOptionInitLayout);
INCLUDE_ASM(btlOptionShow);
INCLUDE_ASM(btlOptionSetRow);
INCLUDE_ASM(btlOptionHide);

s32 btlPersonaPicLoadCallback(btlPersonaPicLoadCallbackWorkB_t *a1, btlPersonaPicLoadCallbackWork_t *a2)
{
    switch (a1->value) {
    case 1:
        a2->state = (btlPersonaPicImagePos[1] << 16) | (u16)btlPersonaPicImagePos[0];
        break;
    case 2:
        a2->state = (btlPersonaPicClutPos[1] << 16) | (u16)btlPersonaPicClutPos[0];
        break;
    }
    return 0;
}

INCLUDE_ASM(btlPersonaPicRequestLoad);
INCLUDE_ASM(btlDrawResetPrimPtr);

s32 btlCmdListCheck_NoFilteredUnits()
{
  return btlCheckFilteredUnits() != 1;
}

s32 btlCheckLoadBusy(void)
{
    return j_fileGetBnpBusy() != 0;
}

INCLUDE_ASM(btlPersonaViewInit);

s32 btlPersonaViewCheckIdle(void)
{
    return btlPersonaViewState == 1;
}

INCLUDE_ASM(btlPersonaViewEnd);
INCLUDE_ASM(btlPersonaPicToggle);
INCLUDE_ASM(btlPersonaViewUpdate);
INCLUDE_ASM(btlCheckFilteredUnitsMes);
INCLUDE_ASM(btlPersonaPicLoad);
INCLUDE_ASM(btlItemReserveAdd);
INCLUDE_ASM(btlItemReserveRemove);
INCLUDE_ASM(btlItemReserveRestore);
INCLUDE_ASM(btlItemReserveInit);
INCLUDE_ASM(btlItemListUpdate);

s32 btlItemCheckAny(void)
{
    return btlItemCheckHeld() == 1;
}

INCLUDE_ASM(btlItemCheckUsable);
INCLUDE_ASM(btlItemSelectTarget);
INCLUDE_ASM(btlItemGetCursorItem);
INCLUDE_ASM(btlItemReserveCollect);
INCLUDE_ASM(btlItemMenuEnd);
INCLUDE_ASM(btlItemTargetEnd);
INCLUDE_ASM(btlItemMenuInit);

void btlItemMenuInitNop(void)
{
}

INCLUDE_ASM(btlFusionCondInitList);
INCLUDE_ASM(btlFusionCondCheckTop);
INCLUDE_ASM(btlFusionCondEnd);

s32 btlFusionCondCheckAny(void)
{
    return btlCheckAnyFusionSpellKnown() == 1;
}

INCLUDE_ASM(btlFusionUpdateCombo);

s32 btlFusionGetComboCount(void)
{
    return btlFusionComboCount[0];
}

INCLUDE_ASM(btlFusionCompareUnits);
INCLUDE_ASM(btlFusionCheckNotMember);
INCLUDE_ASM(btlFusionFindMemberSkill);
INCLUDE_ASM(btlFusionCompareOrder);
INCLUDE_ASM(btlFusionCondUpdateBattle);
INCLUDE_ASM(btlFusionAssignSlot);
INCLUDE_ASM(btlFusionBuildCombos);
INCLUDE_ASM(btlFusionSetupMembers);
INCLUDE_ASM(btlFusionCheckCastable);
INCLUDE_ASM(btlFusionApplyMembers);
INCLUDE_ASM(btlFusionCondUpdatePreview);
INCLUDE_ASM(btlFusionCondUpdateTactics);
INCLUDE_ASM(btlFusionCheckCandidate);

s32 btlAnalyzeGetEffectBase(void)
{
    return (s32)btlGetWorkMem() + 1536000;
}

INCLUDE_ASM(btlAnalyzeUpdateUnit);
INCLUDE_ASM(btlAnalyzeEnd);
INCLUDE_ASM(btlAnalyzeUpdatePage);
INCLUDE_ASM(btlAnalyzeOpenPages);
INCLUDE_ASM(btlAnalyzeResume);

void btlAnalyzeSetUnit(s32 unit)
{
    btlAnalyzeUnit = unit;
}

INCLUDE_ASM(btlAnalyzeStart);
INCLUDE_ASM(btlFindPartyByStock);
INCLUDE_ASM(btlFindMemberByStock);
INCLUDE_ASM(btlPersonaChangeEnd);

void btlPersonaChangeEndNop(void)
{
}

s32 j_btlDrawResetPrimPtr(void)
{
    return btlDrawResetPrimPtr();
}

INCLUDE_ASM(btlPersonaViewRedraw);
INCLUDE_ASM(btlPersonaGetFreeStock);
INCLUDE_ASM(btlPersonaChangeInit);
INCLUDE_ASM(btlPersonaChangeShowStock);
INCLUDE_ASM(btlPersonaChangeApply);
