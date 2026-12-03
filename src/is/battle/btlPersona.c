#include "common.h"
#include "battle/btlAct.h"
#include "battle/btlFusionCond.h"
#include "battle/btlMenuOp.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlText.h"
#include "section/bss_0001.h"
#include "title/ttlScreen.h"

/* 0xFE ends the row table; 0xFF ends a candidate list or marks an unused slot. */
static inline __attribute__((always_inline)) void btlFusionMarkCandidate(u8 unit, u8 slot)
{
    btlFusionSlotCands_t *row = btlFusionSlotCands;
    s32 i;

    for (i = 0; row->candidates[0].unit != 0xFE; i++, row++) {
        s32 j;
        for (j = 0; j < 6 && row->candidates[j].unit != 0xFF; j++) {
            if (row->candidates[j].unit == unit) {
                btlFusionSlotCands[i].candidates[j].slot = slot;
            }
        }
    }
}
/* Expand the first nine levels of the backtracking search, then recurse. */
#define BTL_FUSION_ASSIGN_BODY(next)                                       \
    btlFusionCandidate_t *candidates = btlFusionSlotCands[slot].candidates; \
    s32 i;                                                                 \
                                                                           \
    if (candidates[0].unit == 0xFE) {                                       \
        return 1;                                                          \
    }                                                                      \
    for (i = 0; i < 6 && candidates[i].unit != 0xFF; i++) {                  \
        btlFusionCandidate_t *candidate = &candidates[i];                   \
        if (candidate->slot == 0xFF) {                                     \
            btlFusionMarkCandidate(candidate->unit, slot);                 \
            if (next(slot + 1) == 1) {                                     \
                return 1;                                                  \
            }                                                              \
            btlFusionMarkCandidate(candidate->unit, 0xFF);                  \
        }                                                                  \
    }                                                                      \
    return 0;
static inline __attribute__((always_inline)) s32 btlFusionAssignLevel8(s32 slot)
{
    BTL_FUSION_ASSIGN_BODY(btlFusionAssignSlot)
}
static inline __attribute__((always_inline)) s32 btlFusionAssignLevel7(s32 slot)
{
    BTL_FUSION_ASSIGN_BODY(btlFusionAssignLevel8)
}
static inline __attribute__((always_inline)) s32 btlFusionAssignLevel6(s32 slot)
{
    BTL_FUSION_ASSIGN_BODY(btlFusionAssignLevel7)
}
static inline __attribute__((always_inline)) s32 btlFusionAssignLevel5(s32 slot)
{
    BTL_FUSION_ASSIGN_BODY(btlFusionAssignLevel6)
}
static inline __attribute__((always_inline)) s32 btlFusionAssignLevel4(s32 slot)
{
    BTL_FUSION_ASSIGN_BODY(btlFusionAssignLevel5)
}
static inline __attribute__((always_inline)) s32 btlFusionAssignLevel3(s32 slot)
{
    BTL_FUSION_ASSIGN_BODY(btlFusionAssignLevel4)
}
static inline __attribute__((always_inline)) s32 btlFusionAssignLevel2(s32 slot)
{
    BTL_FUSION_ASSIGN_BODY(btlFusionAssignLevel3)
}
static inline __attribute__((always_inline)) s32 btlFusionAssignLevel1(s32 slot)
{
    BTL_FUSION_ASSIGN_BODY(btlFusionAssignLevel2)
}

INCLUDE_ASM(btlAnalyzeInitLayout);

void btlAnalyzeHideInfo(void)
{
    btlCloseTextWork(btlAnalyzeWork);
}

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

#ifdef NON_MATCHING
/* Recursive inlining reconstructed; typed candidate scans and register allocation differ (1075 words differ) */
s32 btlFusionAssignSlot(s32 slot)
{
    BTL_FUSION_ASSIGN_BODY(btlFusionAssignLevel1)
}
#else
INCLUDE_ASM(btlFusionAssignSlot);
#endif
#undef BTL_FUSION_ASSIGN_BODY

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
