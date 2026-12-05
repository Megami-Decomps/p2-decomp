#include "common.h"
#include "battle/btlAct.h"
#include "battle/btlActEffect.h"
#include "battle/btlAttack.h"
#include "battle/btlBgTable22.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlFusionCond.h"
#include "battle/btlMain.h"
#include "battle/btlMenuOp.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/btlText.h"
#include "battle/frmForm.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "contact/comCmd.h"
#include "debug/dbgHit.h"
#include "debug/dbgModelMenu.h"
#include "dungeon/cmbMap.h"
#include "effect/efcEclipseMirror.h"
#include "effect/efcOhm.h"
#include "effect/efcRagnarok.h"
#include "effect/efcSealsRaid.h"
#include "event/evtModelList.h"
#include "facility/fclPersona.h"
#include "field/fldBg.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/mmpAnalyzeMember.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysItemCount.h"
#include "title/ttlScreen.h"

static inline void btlItemReserveFromMenu(s32 item)
{
    s32 i = 0;
    s16 *scan = btlItemReserved;
    s16 id = item;

    do {
        if (*scan++ == 0) {
            btlItemReserved[i] = id;
            return;
        }
    } while (++i != sizeof(btlItemReserved) / sizeof(btlItemReserved[0]));
}

static inline __attribute__((always_inline)) s32 btlFusionComboHasDistinctUnits(u8 *units, s32 count)
{
    const u8 *next = units + 1;
    s32 checked = 0;

    for (;;) {
        u8 unit, otherUnit;
        const u8 *other;
        const u8 *last;

        if (++checked == count)
            return 1;
        unit = next[-1];
        otherUnit = *next;
        if (unit == otherUnit || unit == 0xFF || otherUnit == 0xFF)
            return 0;
        other = next;
        last = next + (count - checked - 1);
        while (other != last) {
            otherUnit = *++other;
            if (otherUnit == unit || otherUnit == 0xFF)
                return 0;
        }
        next++;
    }
}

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
INCLUDE_ASM(btlAnalyzeOpenPage);
INCLUDE_ASM(btlAnalyzeCloseSkillPage);
INCLUDE_ASM(btlAnalyzeCloseStatsPage);
INCLUDE_ASM(btlAnalyzeCloseDescPage);
INCLUDE_ASM(btlAnalyzeCloseItemPage);
INCLUDE_ASM(btlAnalyzeHideMarks);
INCLUDE_ASM(btlAnalyzeShowInfo);

#ifdef NON_MATCHING
/* 8 aligned differences: skill-test load scheduling and coordinate temporaries */
void btlAnalyzeOpenSkillPage(u8 unit)
{
    btlPartyRec_t *record = btlGetUnitRec((s8)frmUnitWork->unit[(u8)unit].index);
    const s16 *skill = record->skills;
    btlAnalyzeWork_t *work = btlAnalyzeWork;
    btlAnalyzeOpenSkillPageWork_t *row = work->bufC;
    s32 i = 0;
    s32 count = 6;
    s32 id;
    s32 demon;

    for (; i != count; i++, skill++, row++) {
        s32 x = (i & 1) * 128 + 22;
        s32 y = (i >> 1) * 13 + 22;
        if (*skill == 0) {
            row->flags |= 0x100;
        } else {
            row->valueB = x;
            row->valueC = y;
            row->buf |= 5;
            row->flags &= ~0x100;
            row->skillMesName = datGetSkillMesName(*skill);
        }
    }

    id = record->gameRec.id;
    demon = id & 0x1ff;
    work = btlAnalyzeWork;
    row = work->bufC;
    if (demon >= 224 || !(sysGameWork.demonAnalyzed[demon] & 2)) {
        for (i = 0; i < 6; i++, row++) {
            if (i == 0) {
                row->flags &= ~0x100;
                row->buf |= 5;
                row->skillMesName = btlGetMemberListName(60);
            } else {
                row->flags |= 0x100;
            }
        }
        work = btlAnalyzeWork;
    }
    btlLinkTextWork(work->skillPage);
}
#else
INCLUDE_ASM(btlAnalyzeOpenSkillPage);
#endif

INCLUDE_ASM(btlAnalyzeOpenStatsPage);

void btlAnalyzeOpenDescPage(u8 unit)
{
    btlPartyRec_t *record = btlGetUnitRec((s8)frmUnitWork->unit[(u8)unit].index);
    btlAnalyzeWork_t *work = btlAnalyzeWork;
    s32 id = record->gameRec.id;
    s32 demon = id & 0x1ff;
    btlAnalyzeOpenItemPageWork_t *label = &work->descRows[2];
    btlAnalyzeOpenItemPageWork_t *rows = work->descRows;
    btlAnalyzeOpenItemPageWork_t *description;
    btlAnalyzeDescAlt_t *alternate;

    if (demon < 224 && (sysGameWork.demonAnalyzed[demon] & 0x10)) {
        s32 attrs = work->descRows[2].attrs & ~0x100;
        char *name;
        s32 first, second;
        work->descRows[2].attrs = attrs;
        label->flags |= 5;
        name = btlGetMemberListName(100);
        first = work->analyzeOpenDescFlags;
        second = work->analyzeOpenDescFlagsB;
        label->value = name;
        work->analyzeOpenDescFlags = first | 0x100;
        work->analyzeOpenDescFlagsB = second | 0x100;
    } else {
        label->flags |= 5;
        label->value = btlGetMemberListName(60);
        rows[3].attrs |= 0x100;
        rows[4].attrs |= 0x100;
    }

    id = record->gameRec.id;
    demon = id & 0x1ff;
    work = btlAnalyzeWork;
    alternate = &work->descAlt;
    description = &work->descRows[6];
    if (demon < 224 && (sysGameWork.demonAnalyzed[demon] & 0x20)) {
        char *base;
        s32 *offsets;
        s32 altAttrs = work->flags5 | 0x100;
        s32 attrs = work->analyzeHideMarksBuf;
        s32 flags;
        work->flags5 = altAttrs;
        attrs &= ~0x100;
        flags = description->flags;
        work->analyzeHideMarksBuf = attrs;
        description->flags = flags | 5;
        base = (char *)btlAnalyzeGetEffectBase();
        offsets = btlAnalyzeGetEffectBase();
        description->value = base + offsets[(record->gameRec.id & 0x3fff) + 1];
    } else {
        alternate->attrs &= ~0x100;
        description->attrs |= 0x100;
        alternate->flags |= 5;
    }
    btlAnalyzeWork->flags4 |= 0x100;
    btlLinkTextWork(btlAnalyzeWork->descPage);
}

#ifdef NON_MATCHING
/* loop induction, cold label placement, and register allocation (102 words differ) */
void btlAnalyzeOpenItemPage(u8 unit)
{
    char *labels[2];
    s32 revealed[2];
    s32 items[2];
    btlAnalyzeOpenItemPageWork_t *row = btlAnalyzeWork->itemRows;
    btlPartyRec_t *record = btlGetUnitRec((s8)frmUnitWork->unit[unit].index);
    s32 id = record->gameRec.id;
    s32 demon = id & 0x1FF;
    s32 valid = demon < 224;
    s32 i;
    const s32 *known;

    revealed[0] = valid ? sysGameWork.demonAnalyzed[demon] & 4 : 0;
    revealed[1] = valid ? sysGameWork.demonAnalyzed[demon] & 8 : 0;
    {
        s32 first = datGetEnemyRec(id & 0xFFF)->id;
        id = (u16)record->gameRec.id;
        items[0] = first;
        items[1] = datGetEnemyRec(id & 0xFFF)->itemB;
    }
    if (items[0] + items[1] == 0) {
        demon = record->gameRec.id & 0x1FF;
        revealed[0] = revealed[1] = demon < 224 ? sysGameWork.demonAnalyzed[demon] & 2 : 0;
    }

    i = 0;
    known = revealed;
    do {
        s32 item = items[i];
        s16 label;
        s16 itemId;
        btlAnalyzeWork_t *work;
        char *name;

        if (__builtin_expect(*known == 0, 0)) {
            goto hidden;
        }
        label = 0x51;
        itemId = item;
        if (item == 0) {
            goto getLabel;
        }
        work = btlAnalyzeWork;
        name = datGetItemTypeMesName(itemId);
        datCopyMes(work->itemNames[i].glyphs, name);
        work = btlAnalyzeWork;
        name = datGetItemMesName(itemId);
        datAppendMesSpace(work->itemNames[i].text, name);
        labels[i] = btlAnalyzeWork->itemNames[i].text;
    updateRow:
        row->flags |= 5;
        row->value = labels[i];
        row++;
        i++;
        continue;
    hidden:
        label = 0x3C;
        if (item != 0 || !revealed[1 - i]) {
            goto getLabel;
        }
        labels[i] = btlGetMemberListName(0x51);
        goto updateRow;
    getLabel:
        labels[i] = btlGetMemberListName(label);
        goto updateRow;
    } while (++known != revealed + 2);
    btlLinkTextWork(btlAnalyzeWork->itemPage);
}
#else
INCLUDE_ASM(btlAnalyzeOpenItemPage);
#endif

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

#ifdef NON_MATCHING
/* 50 aligned diffs: quad induction and halfword copy scheduling */
void btlPersonaPicLoad(datPersona personaId)
{
    RECT clear;
    btlPersonaPicLayout_t layout __attribute__((aligned(4)));
    s32 i;
    s32 j;
    btlPersonaPicTexture_t *dst;
    btlPersonaPicImage_t *image;

    btlPersonaPicImagePos[0] = 896;
    btlPersonaPicImagePos[1] = 0;
    btlPersonaPicClutPos[0] = 0;
    btlPersonaPicClutPos[1] = 510;
    sysRandNopE(700, &btlPersonaPicFileTable[personaId & 0x3FFF],
                (s32 (*)(void *, void *))btlPersonaPicLoadCallback);
    while (j_fileGetBnpBusy()) {
        btlUpdateFrame();
    }
    btlWaitFrames(2);

    layout = lit_S4_08c0000c;
    clear.y = layout.images[0].texture.y;
    clear.x = layout.images[0].texture.x;
    clear.w = layout.images[0].screen.w + 1;
    clear.h = layout.images[0].screen.h + 1;
    ClearImage(&clear, 0, 0, 0);

    i = 1;
    image = &layout.images[1];
    do {
        SVECTOR (*current)[4] = &btlPersonaPicQuads[i - 1];
        s32 x = (u16)image->screen.x - 34;
        s32 y, right, bottom;

        (*current)[0].vx = x;
        y = (u16)image->screen.y - 35;
        (*current)[0].vz = 0;
        (*current)[0].vy = y;
        right = image->screen.w + x;
        (*current)[2].vx = x;
        (*current)[1].vx = right;
        (*current)[1].vy = y;
        (*current)[1].vz = 0;
        bottom = image->screen.h + y;
        image++;
        (*current)[3].vx = right;
        (*current)[3].vy = bottom;
        (*current)[2].vy = bottom;
        (*current)[2].vz = 0;
        (*current)[3].vz = 0;
    } while (++i != 3);

    dst = btlPersonaPicTexRect;
    image = layout.images;
    i = 0;
    do {
        SVECTOR *vertex;

        *dst = image->texture;
        vertex = btlPersonaPicQuads[i];
        j = 0;
        do {
            vertex->vx -= 40;
            vertex->vy -= 62;
            vertex++;
        } while (++j != 4);
        dst++;
        image++;
    } while (++i != 2);
    btlPersonaPicTexWords = layout.images[2].texture;
    btlPersonaPicOn = 1;
    btlPersonaPicScale[0] = 4096;
}
#else
INCLUDE_ASM(btlPersonaPicLoad);
#endif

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

#ifdef NON_MATCHING
/* 24 words differ: reservation clear register allocation and unit-scan loop branch/layout */
void btlItemMenuInit(void)
{
    frmUnit_t *selected = &frmUnitWork->unit[(u8)btlCmdMenuWork.order[btlCmdMenuWork.orderPos]];
    frmUnit_t *unit;
    s16 *slot, *end;
    s32 i;
    btlItemMenuWork_t *menu;

    btlSetPadMoveSe(0);
    if (selected->cmd == 2 && selected->skillId != 0) {
        btlItemUnitItem = selected->skillId;
        selected->skillId = 0;
    } else {
        btlItemUnitItem = 0;
    }
    btlItemMenuItem = btlItemUnitItem;
    btlItemCursorItem = btlItemUnitItem;
    btlItemMenuBuildList(0);

    end = btlItemReserved + sizeof(btlItemReserved) / sizeof(btlItemReserved[0]);
    slot = btlItemReserved;
    do {
        *slot = 0;
    } while ((u32)++slot != (u32)end);

    unit = frmUnitWork->unit;
    for (i = 0; i < frmUnitWork->count; i++) {
        frmUnit_t *rec = &unit[i];
        u16 flags = rec->unitsFlags;
        s32 item;

        if ((flags & 0x1F) != 3 || (flags & 0x20) || rec->cmd != 2)
            continue;
        item = rec->skillId;
        if (item != 0)
            btlItemReserveFromMenu(item);
    }

    slot = btlItemReserved;
    do {
        s16 item = *slot++;
        if (item != 0)
            sysAddItemCount(item, -1);
    } while ((u32)slot != (u32)end);

    menu = btlItemMenuWork;
    if (menu->list == 0) {
        menu->cursor = -1;
    } else {
        menu->cursor = 0;
    }
    menu->top = 0;
    /* The empty cursor (-1) reads the halfword immediately before the list. */
    btlItemCursorItem = *(const u16 *)((u32)btlItemList + (u32)menu->cursor * sizeof(btlItemList[0]));
}
#else
INCLUDE_ASM(btlItemMenuInit);
#endif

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

#ifdef NON_MATCHING
/* candidate scans, combo loop and register scheduling (583 words differ; 587 vs 574 words) */
s32 btlFusionSetupMembers(s16 spell, s32 apply)
{
    const btlFusionPart_t *recipe = btlFusionSpellTable[spell - 256].part;
    const btlFusionPart_t *part;
    btlFusionCandidate_t *candidate;
    s32 count, candidates;
    s32 i, j;

    btlFusionComboCount[0] = 1;
    i = 0;
    do {
        candidate = btlFusionSlotCands[i].candidates;
        j = 0;
        do {
            candidate->unit = 0xFF;
            candidate->slot = 0xFF;
            candidate++;
        } while (++j != 6);
    } while (++i != 6);
    btlFusionSlotCount = 0;
    part = recipe;
    count = 0;
    do {
        s32 slot;

        if (!part->skill)
            break;
        btlRandPickUnique(NULL, NULL, 0);
        btlRandPickUniqueProc(NULL, NULL, 0);
        btlInitEffectPoolProc(NULL, NULL, 0, 2);
        btlRandPickUniqueProcB(NULL, NULL, 1, 1);
        if (!mmpCondInitFlagB[0])
            btlFusionSetupMembersProc(NULL, NULL, 1);
        btlGetRecBufEntrySet(0, part->skill);
        btlGetRecBufEntrySet(1, part->persona);
        candidates = btlGetRecBufEntryRun(NULL, NULL, 0, btlFusionCheckCandidate);
        if (candidates == 0)
            return 1;
        if (candidates > 0)
            goto fillCandidates;
sortCandidates:
        qsort((char *)btlFusionSlotCands[btlFusionSlotCount].candidates, candidates,
              sizeof(btlFusionCandidate_t), btlFusionCompareUnits);
        count++;
        part++;
        slot = btlFusionSlotCount + 1;
        btlFusionSlotCands[slot].candidates[0].unit = 0xFE;
        btlFusionSlotCount = slot;
    } while (count != 5);

    candidate = btlFusionSlotCands[0].candidates;
    if (candidate->unit != 0xFE) {
        while (candidate->unit != 0xFF) {
            if (candidate->slot == 0xFF) {
                btlFusionMarkCandidate(candidate->unit, 0);
                if (btlFusionAssignSlot(1) == 1)
                    goto assigned;
                btlFusionMarkCandidate(candidate->unit, 0xFF);
            }
            candidate++;
        }
        return 1;
    }
assigned:
    if (apply == 1) {
        s32 others;

        part = recipe;
        if (count > 0) {
            char *member = btlFusionMembers;

            i = 0;
            do {
                frmCmdArgs_t args;
                frmUnit_t *unit = &frmUnitWork->unit[(u8)*member];
                btlPartyRec_t *rec;
                s16 skill;
                s16 selectedSkill = 0;
                s32 targetSkill;
                s16 *known;

                unit->cmd = 1;
                targetSkill = part->skill;
                rec = btlGetUnitRec((s8)frmUnitWork->unit[(u8)unit->unit].index);
                known = &rec->gameRec.skill[7];
                j = 7;
                do {
                    skill = *known;
                    if (skill && btlCheckIdAlias(targetSkill, skill) == 1) {
                        selectedSkill = *known;
                        break;
                    }
                    if (--j == -1)
                        break;
                    known--;
                } while (1);
                unit->skillId = selectedSkill;
                member++;
                args.unit = unit->unit;
                part++;
                unit->target = 0xFF;
                frmCheckUnitCmd(&args);
                unit->order = i;
                i++;
            } while (i != count);
        }
        if (!mmpCondInitFlagB[0])
            sysGameWork.fusion.sel = btlFusionSetGroup(spell, count, btlFusionMembers);
        btlRandPickUnique(NULL, NULL, 0);
        btlRandPickUniqueProc(NULL, NULL, 0);
        btlInitEffectPoolProc(NULL, NULL, 0, 2);
        others = btlGetRecBufEntryRun(NULL, NULL, 0, btlFusionCheckNotMember);
        qsort(btlGetRandBuf(), others, 1, btlFusionCompareOrder);
        if (others > 0) {
            i = 0;
            do {
                frmUnit_t *units = frmUnitWork->unit;
                s32 index = btlGetRandBufGet(i);

                units[index].order = count + i;
            } while (++i != others);
            btlUpdatePartyOrder();
            return 0;
        }
        btlUpdatePartyOrder();
        return 0;
    }

    i = 0;
    for (;;) {
        btlFusionSlotCands_t *row = btlFusionSlotCands;
        u8 unit = 0xFE;

        for (; row->candidates[0].unit != 0xFE; row++) {
            candidate = row->candidates;
            for (; candidate->unit != 0xFF; candidate++) {
                if (candidate->slot == i) {
                    unit = candidate->unit;
                    goto foundUnit;
                }
            }
        }
foundUnit:
        if (unit == 0xFE)
            break;
        btlFusionMembers[i++] = unit;
    }
    btlFusionMembers[i] = -1;
    {
        u8 units[5];
        s32 limits[5];
        btlFusionSlotCands_t *row = btlFusionSlotCands;
        btlFusionCandidate_t *a, *b, *c, *d, *e;
        s32 slots = 0;
        s32 combos = 0;
        s32 ia, ib, ic, id, ie;
        s32 limitA, limitB, limitC, limitD, limitE;
        u8 (*out)[6] = btlFusionCombos;

        limits[0] = btlPersonaPicLoadValueB[0];
        limits[1] = btlPersonaPicLoadValueB[1];
        limits[2] = btlPersonaPicLoadValueB[2];
        limits[3] = btlPersonaPicLoadValueB[3];
        limits[4] = btlPersonaPicLoadValueB[4];
        do {
            if (row->candidates[0].unit == 0xFE)
                break;
            row++;
            limits[slots++] = 5;
        } while (slots != 5);
        limitA = limits[0];
        if (limitA <= 0)
            goto combosDone;
        limitB = limits[1];
        limitC = limits[2];
        limitD = limits[3];
        limitE = limits[4];
        a = btlFusionSlotCands[0].candidates;
        ia = 0;
        do {
            units[0] = a->unit;
            if (limitB <= 0)
                continue;
            b = btlFusionSlotCands[1].candidates;
            ib = 0;
            do {
                units[1] = b->unit;
                if (limitC <= 0)
                    continue;
                c = btlFusionSlotCands[2].candidates;
                ic = 0;
                do {
                    units[2] = c->unit;
                    if (limitD <= 0)
                        continue;
                    d = btlFusionSlotCands[3].candidates;
                    id = 0;
                    do {
                        units[3] = d->unit;
                        if (limitE <= 0)
                            continue;
                        e = btlFusionSlotCands[4].candidates;
                        ie = 0;
                        do {
                            units[4] = e->unit;
                            if (slots > 0) {
                                if (!btlFusionComboHasDistinctUnits(units, slots))
                                    continue;
                                j = 0;
                                do {
                                    (*out)[j] = units[j];
                                } while (++j != slots);
                            }
                            (*out)[slots] = 0xFF;
                            out++;
                            combos++;
                        } while (e++, ++ie != limitE);
                    } while (d++, ++id != limitD);
                } while (c++, ++ic != limitC);
            } while (b++, ++ib != limitB);
        } while (a++, ++ia != limitA);
combosDone:
        btlFusionComboCount[0] = combos;
    }
    return 0;

fillCandidates:
    i = 0;
    do {
        u8 unit = btlGetRandBufGet(i);

        candidate = btlFusionSlotCands[btlFusionSlotCount].candidates;
        while ((u8)(candidate->unit + 2) >= 2)
            candidate++;
        candidate->unit = unit;
        candidate[1].unit = 0xFF;
        i++;
    } while (i != candidates);
    goto sortCandidates;
}
#else
INCLUDE_ASM(btlFusionSetupMembers);
#endif

INCLUDE_ASM(btlFusionCheckCastable);
INCLUDE_ASM(btlFusionApplyMembers);
INCLUDE_ASM(btlFusionCondUpdatePreview);
INCLUDE_ASM(btlFusionCondUpdateTactics);
INCLUDE_ASM(btlFusionCheckCandidate);

s32 *btlAnalyzeGetEffectBase(void)
{
    return (s32 *)((u8 *)btlGetWorkMem() + 1536000);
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

void btlPersonaChangeInit(void)
{
    s8 actor = btlCmdMenuWork.order[btlCmdMenuWork.orderPos];
    sysGameRec_t *persona = fldLocation.btlGameRecs;
    sysGameRec_t *members = fldLocation.btlMemberRecTable;
    s32 i = 0;
    sysGameRec_t *personas;
    btlPartyRec_t *unit;
    s16 id;

    btlPersonaChangeCount = 0;
    do {
        if (persona->flags & 1) {
            sysGameRec_t *member = members;
            s32 left = 6;

            do {
                u32 flags = member->flags;
                if ((flags & 1) && !(flags & 0x10) && (u32)member->persona == (u32)i) {
                    if (member->id != -1)
                        goto next;
                    break;
                }
                member++;
            } while (--left != 0);
            btlPersonaChangeCount++;
        }
    next:
        persona++;
    } while (++i != 20);

    btlPersonaChangeStock.maxIndex = btlPersonaChangeCount - 1;
    if (btlPersonaChangeStock.index == -1) {
        s32 selected = btlGetCursorMemory(2);

        btlPersonaChangeStock.index = selected;
        if (selected > btlPersonaChangeStock.maxIndex) {
            btlPersonaChangeStock.index = btlPersonaChangeStock.maxIndex;
            btlSetCursorMemory(2, btlPersonaChangeStock.maxIndex);
        }
    }
    btlPersonaChangeStock.scroll = 0;
    personas = fldLocation.btlGameRecs;
    unit = btlGetUnitRec(frmUnitWork->unit[(u8)actor].index);
    id = personas[unit->gameRec.persona].personaChangeOldId;
    btlPersonaChangeNewId = id;
    btlPersonaChangeOldId = id;
}

INCLUDE_ASM(btlPersonaChangeShowStock);
INCLUDE_ASM(btlPersonaChangeApply);
