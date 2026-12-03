#include "common.h"
#include "battle/btlMain.h"
#include "battle/btlPreload.h"
#include "camp/cmpConsumable.h"
#include "camp/cmpSkill.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/menuItem.h"
#include "menu/menuPartyStatus.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysMain.h"

#ifdef NON_MATCHING
static inline s32 cmpSkillTargetKind(s16 skill)
{
    return btlValueWork[skill].skillUsableFlags & 0xF;
}

static inline u8 cmpSkillTargetEligible(s32 kind, u8 member)
{
    switch (kind) {
    case 4:
        if (sysGameWork.member[member].cmdMaskTableIndex == 3)
            return 1;
        break;
    case 8:
        if (sysGameWork.member[member].cmdMaskTableIndex == 7)
            return 1;
        break;
    case 1:
        if (sysGameWork.member[member].hp < sysGameWork.member[member].hpMax)
            return 1;
        break;
    }
    return 0;
}

static inline u8 cmpSkillTargetEligibleInField(s16 skill, s32 kind, u8 member)
{
    u8 valid = cmpSkillTargetEligible(kind, member);

    if (skill == DAT_SKILL_ESTOMA) {
        if (!(sysGameWork.flags[2] & 0x01000000)) {
            if (!(sysGameWork.flags[2] & 0x08000000))
                valid = 1;
        }
    }
    return valid;
}

static inline s32 cmpSkillMoveTarget(s32 slot, s32 original, u32 count, s32 direction, s32 noWrap,
                                    u32 fieldFlagA, u32 fieldFlagB)
{
    u32 steps = 0;
    u8 *party = &perPartyList.slot[slot];
    s16 skill;
    u8 valid;

    /* A held repeat stops at the end of the row instead of wrapping. */
    do {
        if (direction > 0) {
            slot++;
            if ((u32)slot > count - 1) {
                if (noWrap)
                    return original;
                slot = 0;
            }
        } else if (slot == 0) {
            if (noWrap)
                return original;
            slot = count - 1;
        } else {
            slot--;
        }

        skill = cmpSkillGameRecBuf[cmpSkillStatsWork].skill[cmpSkillCount];
        if (noWrap) {
            party += direction;
            valid = cmpSkillTargetEligible(cmpSkillTargetKind(skill), *party);
        } else {
            valid = cmpSkillTargetEligible(cmpSkillTargetKind(skill), perPartyList.slot[slot]);
        }
        if (skill == DAT_SKILL_ESTOMA && !fieldFlagA && !fieldFlagB)
            valid = 1;
        steps++;
    } while (!valid && steps < count);
    return slot;
}

/* The field-flag and repeat cases each expand their own scan in retail. */
static inline s32 cmpSkillSeekTarget(s32 slot, s32 original, u32 count, s32 direction)
{
    u32 flags = sysGameWork.flags[2];
    u32 fieldFlagA = flags & 0x08000000;
    u32 fieldFlagB = (flags >> 24) & 1;
    s32 held = cmpSkillSetupPartyFlagC;

    if (fieldFlagA) {
        if (fieldFlagB) {
            if (!held)
                return cmpSkillMoveTarget(slot, original, count, direction, 0, fieldFlagA, fieldFlagB);
            return cmpSkillMoveTarget(slot, original, count, direction, 1, fieldFlagA, fieldFlagB);
        }
        if (!held)
            return cmpSkillMoveTarget(slot, original, count, direction, 0, fieldFlagA, fieldFlagB);
        return cmpSkillMoveTarget(slot, original, count, direction, 1, fieldFlagA, fieldFlagB);
    }
    if (fieldFlagB) {
        if (!held)
            return cmpSkillMoveTarget(slot, original, count, direction, 0, fieldFlagA, fieldFlagB);
        return cmpSkillMoveTarget(slot, original, count, direction, 1, fieldFlagA, fieldFlagB);
    }
    if (!held)
        return cmpSkillMoveTarget(slot, original, count, direction, 0, fieldFlagA, fieldFlagB);
    return cmpSkillMoveTarget(slot, original, count, direction, 1, fieldFlagA, fieldFlagB);
}

static inline u8 cmpSkillFindTargetInRange(s16 skill, s32 kind, u32 first, u32 limit,
                                           u32 fieldFlagA, u32 fieldFlagB)
{
    const u8 *party = &perPartyList.slot[first];
    u32 i;

    for (i = first; i < limit; i++, party++) {
        u8 valid = cmpSkillTargetEligible(kind, *party);
        if (skill == DAT_SKILL_ESTOMA && !fieldFlagA && !fieldFlagB)
            valid = 1;
        if (valid)
            return i;
    }
    return 0xFF;
}

static inline u8 cmpSkillFindTarget(s16 skill, s32 kind, u32 first, u32 limit)
{
    u32 flags = sysGameWork.flags[2];
    u32 fieldFlagA = flags & 0x08000000;
    u32 fieldFlagB = (flags >> 24) & 1;

    if (fieldFlagA) {
        if (fieldFlagB) {
            if (skill == DAT_SKILL_ESTOMA)
                return cmpSkillFindTargetInRange(DAT_SKILL_ESTOMA, kind, first, limit, fieldFlagA, fieldFlagB);
            return cmpSkillFindTargetInRange(skill, kind, first, limit, fieldFlagA, fieldFlagB);
        }
        if (skill == DAT_SKILL_ESTOMA)
            return cmpSkillFindTargetInRange(DAT_SKILL_ESTOMA, kind, first, limit, fieldFlagA, fieldFlagB);
        return cmpSkillFindTargetInRange(skill, kind, first, limit, fieldFlagA, fieldFlagB);
    }
    if (fieldFlagB) {
        if (skill == DAT_SKILL_ESTOMA)
            return cmpSkillFindTargetInRange(DAT_SKILL_ESTOMA, kind, first, limit, fieldFlagA, fieldFlagB);
        return cmpSkillFindTargetInRange(skill, kind, first, limit, fieldFlagA, fieldFlagB);
    }
    if (skill == DAT_SKILL_ESTOMA)
        return first;
    return cmpSkillFindTargetInRange(skill, kind, first, limit, fieldFlagA, fieldFlagB);
}
#endif

INCLUDE_ASM(comGetItemCatPrefixCalc);
INCLUDE_ASM(menuGetTextColor);

#ifdef NON_MATCHING
/* 21 of 52 words differ: float literal relocs (lit_F16/lit_F80 vs .rodata.cst4) plus branch sense (retail falls through to flags>=9 with -128/16 defaults) and f14 load placement; tried if/else, defaults-then-override, shared size var */
s32 menuDrawStatusIcon(u8 flags, u32 a2, s32 a3, s32 a4)
{
    s32 color = 0;
    s32 col;
    s32 row;
    f32 u;
    f32 v;
    f32 size;

    if (flags) {
        color = menuTextColorTable[flags & 0xF];
        col = -128;
        row = 16;
        if (flags < 9) {
            col = 0;
            row = 0;
        }
        col = col + flags * 16 - 16;
        if (flags == 29) {
            size = 16.0f;
            u = 80.0f;
            v = size;
        } else {
            size = 16.0f;
            u = col;
            v = row;
        }
        drawCmdCreateSprite(58, a2, -1, u, v, size, size, a3, a4);
    }
    return color;
}
#else
INCLUDE_ASM(menuDrawStatusIcon);
#endif

INCLUDE_ASM(menuDrawStatusIconDraw);
INCLUDE_ASM(mmpMemberDrawPortraitDraw);
INCLUDE_ASM(btlDrawActionNameDraw);
INCLUDE_ASM(menuDrawSkillName);
INCLUDE_ASM(fontDrawIconCharDraw);
INCLUDE_ASM(evtMesSetSkillIconText);
INCLUDE_ASM(func_0885A2B4);
INCLUDE_ASM(drawSkillIcon);
INCLUDE_ASM(stsDrawSkillName);

void cmpSkillClearCast(void)
{
    cmpSkillUserId[0] = 0;
    cmpSkillUserId[1] = 0;
    cmpSkillUserId[2] = 0;
}

void cmpSkillClearCastNop(void)
{
}

INCLUDE_ASM(cmpFindPartyMemberSlot);
INCLUDE_ASM(cmpSkillGetMemberId);
INCLUDE_ASM(cmpCheckSkillUsable);

void cmpCheckSkillUsableNop(void)
{
}

INCLUDE_ASM(cmpSkillRunMode);
INCLUDE_ASM(cmpSkillUpdateReturn);

s32 cmpGetSkillMode(void)
{
    return cmpSkillMode[0];
}

void cmpSkillGetCounts(u32 *a1, u32 *a2)
{
    *a1 = cmpSkillCount;
    *a2 = cmpSkillDrawListValueB;
}

INCLUDE_ASM(cmpSkillClearCastFlag);

s32 cmpSkillCheckCastMode(void)
{
    return cmpSkillUpdateCastFlagD == 1;
}

INCLUDE_ASM(cmpSkillInitCursor);
INCLUDE_ASM(cmpSkillDrawList);
INCLUDE_ASM(cmpPlayFlashWipe);
INCLUDE_ASM(cmpSkillSetupParty);
INCLUDE_ASM(cmpSkillUpdateList);
INCLUDE_ASM(cmpSkillUpdateCast);

#ifdef NON_MATCHING
/* Duplicated cursor-scan block layout and register scheduling (2775 words differ; 2688 vs 2815 words). */
void cmpSkillUpdateTarget(void)
{
    s32 previous = cmpSkillPartyBuf[0];
    s32 selected;
    s32 count;
    s16 skill;
    s32 kind;
    u8 start;
    u8 found;
    s32 i;
    cmpSkillEntry_t *entry;
    s32 user;
    s32 persona;
    s32 memberId;
    s32 compatibility;
    s8 cost;
    sysGameRec_t stats;
    cmpSkillCostScale_t scale[5];

    if (!sysPadCheckRepeat(0x20) && !sysPadCheckRepeat(0x200))
        goto checkLeft;
    count = perPartyList.count;
    if (count == 0)
        goto emptyParty;
    selected = cmpSkillSeekTarget(cmpSkillPartyBuf[0], previous, count, 1);

selectTarget:
    cmpSkillPartyBuf[0] = selected;

moved:
    if (selected != previous) {
        sndPlaySe(0, 2);
        selected = cmpSkillPartyBuf[0];
    }
    cmpSkillSetupPartyFlagC = 1;
    menuStripSetX(selected * 88 + 36);
    return;

emptyParty:
    selected = cmpSkillPartyBuf[0];
    goto moved;

checkLeft:
    if (sysPadCheckRepeat(0x80) || sysPadCheckRepeat(0x100)) {
        count = perPartyList.count;
        if (count == 0)
            goto emptyParty;
        selected = cmpSkillSeekTarget(cmpSkillPartyBuf[0], previous, count, -1);
        goto selectTarget;
    }
    if (sysPadCheckTrigger(0x2000)) {
        skill = cmpSkillGameRecBuf[cmpSkillStatsWork].skill[cmpSkillCount];
        switch (cmpSkillTargetKind(skill)) {
        case 4:
            sysGameWork.member[perPartyList.slot[cmpSkillPartyBuf[0]]].cmdMaskTableIndex = 0;
            perBuildPartyListNopCalc(1);
            break;
        case 8:
            sysGameWork.member[perPartyList.slot[cmpSkillPartyBuf[0]]].cmdMaskTableIndex = 0;
            perBuildPartyListNopCalc(2);
            break;
        case 1:
            sndPlaySe(0, 0x102);
            if (cmpSkillGameRecBuf[cmpSkillStatsWork].skill[cmpSkillCount] == DAT_SKILL_DIARAHAN) {
                sysHealParty(999, 0, (u8)cmpSkillPartyBuf[0]);
            } else {
                s32 power;
                u32 random;
                datSetupUnitStats(sysGameWork.member[perPartyList.slot[cmpSkillStatsWork]].id, &stats, 1);
                skill = cmpSkillGameRecBuf[cmpSkillStatsWork].skill[cmpSkillCount];
                power = btlValueWork[skill].skillPower + (s8)stats.stats[2] * 2;
                random = j_rand();
                sysHealParty((power * 256 * (s32)(random % 48 + 208)) >> 16, 0, (u8)cmpSkillPartyBuf[0]);
            }
            break;
        }
        menuUpdatePartyStatusSlideProc(cmpSkillPartyBuf[0], 0);
        sndPlaySe(0, 0x102);
        do {
            for (i = 0; i < perPartyList.count; i++)
                menuDrawPartyStatusSlot(i);
            if (menuGetPartyMoveStatusCalc() == 0)
                break;
            sysWaitFrame(0);
        } while (1);

        user = cmpSkillStatsWork;
        persona = sysGameWork.table[sysGameWork.member[perPartyList.slot[user]].persona].id & 0xFFF;
        cost = datCharTable[persona].cost;
        memcpy(scale, cmpSkillTable, sizeof(scale));
        memberId = sysGameWork.member[perPartyList.slot[user]].id - 1;
        compatibility = (datCharTable[persona].compat[memberId >> 1] >> ((memberId & 1) * 4)) & 0xF;
        if (compatibility == 4)
            cost = -25;
        else
            cost = ((cost * 4096 / scale[compatibility].denominator) * scale[compatibility].numerator) >> 12;
        sysHealParty(0, -cost, (u8)user);

        entry = cmpSkillEntries;
        for (i = 0; i != 8; i++, entry++)
            entry->value = cmpCheckSkillUsable((u16)cmpSkillGameRecBuf[cmpSkillStatsWork].skill[i]);
        if (cmpSkillEntries[cmpSkillCount].value != 1) {
            cmpSkillInitCursorUnread[0] = 3;
            cmpSkillMode[0] = 1;
            menuStripSetX(5);
        }
        skill = cmpSkillGameRecBuf[cmpSkillStatsWork].skill[cmpSkillCount];
        kind = cmpSkillTargetKind(skill);
        if (!cmpSkillTargetEligibleInField(skill, kind, perPartyList.slot[cmpSkillPartyBuf[0]])) {
            /* Search from the current slot to the end, then from the start of the row. */
            start = cmpSkillPartyBuf[0];
            cmpSkillPartyBuf[0] = start;
            found = 0xFF;
            if (start < perPartyList.count)
                found = cmpSkillFindTarget(skill, kind, start, perPartyList.count);
            if (found == 0xFF) {
                cmpSkillPartyBuf[0] = 0;
                if (start != 0) {
                    found = cmpSkillFindTarget(skill, kind, 0, start);
                    cmpSkillPartyBuf[0] = found == 0xFF ? start : found;
                }
            } else {
                cmpSkillPartyBuf[0] = found;
            }
            if (found == 0xFF) {
                cmpSkillMode[0] = 1;
                cmpSkillInitCursorUnread[0] = 3;
                menuStripSetX(5);
            }
        }
        cmpSkillMode[0] = 1;
        cmpSkillInitCursorUnread[0] = 2;
        menuStripSetX(5);
    } else if (sysPadCheckTrigger(0x4000)) {
        sndPlaySe(0, 1);
        cmpSkillMode[0] = 1;
        cmpSkillInitCursorUnread[0] = 2;
        cmpSkillPartyBuf[0] = 0xFF;
        menuStripSetX(5);
    } else if (!sysPadCheckHeld(0x10) && !sysPadCheckHeld(0x40) && !sysPadCheckHeld(0x80) &&
               !sysPadCheckHeld(0x20) && !sysPadCheckHeld(0x100) && !sysPadCheckHeld(0x200)) {
        cmpSkillSetupPartyFlagC = 0;
    }
}
#else
INCLUDE_ASM(cmpSkillUpdateTarget);
#endif

void cmpConsumableClearBuf(void)
{
    memset(cmpConsumableBuf, -1, 0x200);
}
