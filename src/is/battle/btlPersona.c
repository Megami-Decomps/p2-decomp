#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"

INCLUDE_ASM(btlAnalyzeInitLayout);
INCLUDE_ASM(btlAnalyzeHideInfo);
INCLUDE_ASM(btlAnalyzeShowTabs);
INCLUDE_ASM(btlAnalyzeHideTabs);
INCLUDE_ASM(func_0893109C);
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
INCLUDE_ASM(btlPersonaViewHideInfo);
INCLUDE_ASM(btlPersonaViewSetInfoHidden);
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
INCLUDE_ASM(btlPersonaPicLoadCallback);
INCLUDE_ASM(btlPersonaPicRequestLoad);
INCLUDE_ASM(btlDrawResetPrimPtr);
INCLUDE_ASM(btlCmdListCheck_NoFilteredUnits);
INCLUDE_ASM(btlCheckLoadBusy);
INCLUDE_ASM(btlPersonaViewInit);
INCLUDE_ASM(btlPersonaViewCheckIdle);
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
INCLUDE_ASM(btlItemCheckAny);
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
INCLUDE_ASM(btlFusionCondCheckAny);
INCLUDE_ASM(btlFusionUpdateCombo);
INCLUDE_ASM(btlFusionGetComboCount);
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
