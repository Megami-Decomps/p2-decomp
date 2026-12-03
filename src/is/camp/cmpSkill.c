#include "common.h"
#include "battle/btlBgTable22.h"
#include "battle/btlMain.h"
#include "battle/btlOrder.h"
#include "battle/btlPreload.h"
#include "camp/cmpConsumable.h"
#include "camp/cmpSkill.h"
#include "casino/bngBingo.h"
#include "debug/dbgModelMenu.h"
#include "facility/fclPersona.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldQuest.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/menuItem.h"
#include "menu/menuPartyStatus.h"
#include "menu/mmpAnalyzeMember.h"
#include "quest/qstDraw.h"
#include "quest/qstEditor.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"
#include "sound/sndControl.h"
#include "system/sysMain.h"

#ifdef NON_MATCHING
static inline __attribute__((always_inline)) u8 cmpSkillCastTargetEligible(s32 kind, const u8 *slot)
{
    switch (kind) {
    case 4:
        if (sysGameWork.member[*slot].cmdMaskTableIndex == 3)
            return 1;
        break;
    case 8:
        if (sysGameWork.member[*slot].cmdMaskTableIndex == 7)
            return 1;
        break;
    case 1:
        if (sysGameWork.member[*slot].hp < sysGameWork.member[*slot].hpMax)
            return 1;
        break;
    }
    return 0;
}

static inline __attribute__((always_inline)) void cmpSkillScanCastTargets(
    s32 kind, u32 count, s16 skill, u32 fieldFlagA, u32 fieldFlagB)
{
    u32 i = 0;
    const u8 *slot = perPartyList.slot;

    do {
        u8 valid = cmpSkillCastTargetEligible(kind, slot);
        if (skill == DAT_SKILL_ESTOMA && !fieldFlagA && !fieldFlagB)
            valid = 1;
        if (valid) {
            cmpSkillPartyBuf[0] = i;
            return;
        }
        i++;
        slot++;
    } while (i < count);
    cmpSkillPartyBuf[0] = 0;
}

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
/* 14 real positional diffs: width literal load is scheduled after the UV conversions and shared by the special-icon path; 2 float relocation diffs */
s32 menuDrawStatusIcon(u8 flags, u32 a2, s32 a3, s32 a4)
{
    s32 color = 0;
    s32 col;
    s32 row;
    f32 u, v, size;

    if (flags) {
        color = menuTextColorTable[flags & 0xF];
        if (flags >= 9) {
            col = -128;
            row = 16;
        } else {
            col = 0;
            row = 0;
        }
        col = col + flags * 16 - 16;
        if (flags != 29) {
            u = col;
            size = 16.0f;
            v = row;
        } else {
            v = 16.0f;
            u = 80.0f;
            size = v;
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

#ifdef NON_MATCHING
/* Register allocation, branch scheduling, and float literal relocations (1218 words differ; 20 words shorter). */
void cmpSkillUpdateCast(void)
{
    s32 previous = cmpSkillCount;
    s32 selected;
    const s16 *slot;
    s32 i;
    s16 skill;
    u16 result;
    btlValueWorkRec_t *cast;
    u8 castType;
    u32 count;
    u32 flags;
    u32 fieldFlagB;
    s32 kind;
    s32 estoma;
    s32 cost;
    s32 compat;
    s32 character;
    s32 power;
    s32 user;
    u32 random;
    u16 persona;
    cmpSkillCostScale_t scale[5];
    sysGameRec_t stats;

    if (cmpSkillUpdateCastFlagD != 1) {
        if (sysPadCheckRepeat(0x10)) {
            if ((u32)cmpSkillCount >= 2)
                cmpSkillCount -= 2;
            else
                cmpSkillCount += 6;

            i = cmpSkillCount;
            if (cmpSkillGameRecBuf[cmpSkillStatsWork].skill[i] == 0) {
                slot = &cmpSkillGameRecBuf[cmpSkillStatsWork].skill[i];
                do {
                    i -= 2;
                    slot -= 2;
                } while (*slot == 0);
                cmpSkillCount = i;
            }
            selected = cmpSkillCount;
            if (cmpSkillSetupPartyFlagC) {
                selected = (u32)previous < 2 ? previous : cmpSkillCount;
                cmpSkillCount = selected;
            }
            goto moved;
        }
        if (sysPadCheckRepeat(0x40)) {
            if ((u32)cmpSkillCount >= 6)
                cmpSkillCount -= 6;
            else
                cmpSkillCount += 2;
            if (cmpSkillGameRecBuf[cmpSkillStatsWork].skill[cmpSkillCount] == 0)
                cmpSkillCount &= 1;
            if (cmpSkillSetupPartyFlagC)
                cmpSkillCount = (u32)cmpSkillCount < 2 ? previous : cmpSkillCount;
            selected = cmpSkillCount;
            goto moved;
        }
        if (sysPadCheckRepeat(0x80)) {
            if ((cmpSkillCount & 1) == 0)
                cmpSkillCount++;
            else
                cmpSkillCount--;
            i = cmpSkillCount;
            if (cmpSkillGameRecBuf[cmpSkillStatsWork].skill[i] == 0) {
                slot = &cmpSkillGameRecBuf[cmpSkillStatsWork].skill[i];
                while (i != 1) {
                    i -= 2;
                    slot -= 2;
                    if (*slot != 0)
                        goto foundRight;
                }
                i = 0;
foundRight:
                cmpSkillCount = i;
            }
            if (cmpSkillSetupPartyFlagC)
                cmpSkillCount = (cmpSkillCount & 1) ? previous : cmpSkillCount;
            selected = cmpSkillCount;
            goto moved;
        }
        if (sysPadCheckRepeat(0x20)) {
            if (cmpSkillCount & 1)
                cmpSkillCount--;
            else
                cmpSkillCount++;
            i = cmpSkillCount;
            if (cmpSkillGameRecBuf[cmpSkillStatsWork].skill[i] == 0) {
                slot = &cmpSkillGameRecBuf[cmpSkillStatsWork].skill[i];
                while (i != 1) {
                    i -= 2;
                    slot -= 2;
                    if (*slot != 0)
                        goto foundLeft;
                }
                i = 0;
foundLeft:
                cmpSkillCount = i;
            }
            if (cmpSkillSetupPartyFlagC)
                cmpSkillCount = ((cmpSkillCount ^ 1) & 1) ? previous : cmpSkillCount;
            selected = cmpSkillCount;
            goto moved;
        }
        if (sysPadCheckTrigger(0x2000)) {
            result = cmpSkillEntries[cmpSkillCount].value;
            cmpSkillSetupPartyFlagC = 0;
            switch (result) {
            case 1:
                sndPlaySe(0, 0);
                skill = cmpSkillGameRecBuf[cmpSkillStatsWork].skill[cmpSkillCount];
                cast = &btlValueWork[skill];
                castType = cast->castFlags;
                cmpSkillUpdateCastFlagF = result;
                if (castType == 0) {
                    count = perPartyList.count;
                    cmpSkillPartyBuf[0] = 0;
                    if (count != 0) {
                        kind = cast->skillUsableFlags & 0xF;
                        flags = sysGameWork.flags[2];
                        fieldFlagB = (flags >> 24) & 1;
                        /* Estoma needs no recipient when neither field flag is set. */
                        if (flags & 0x08000000) {
                            if (fieldFlagB) {
                                if (skill != DAT_SKILL_ESTOMA)
                                    cmpSkillScanCastTargets(kind, count, skill, 1, 1);
                                else
                                    cmpSkillScanCastTargets(kind, count, DAT_SKILL_ESTOMA, 1, 1);
                            } else {
                                if (skill != DAT_SKILL_ESTOMA)
                                    cmpSkillScanCastTargets(kind, count, skill, 1, 0);
                                else
                                    cmpSkillScanCastTargets(kind, count, DAT_SKILL_ESTOMA, 1, 0);
                            }
                        } else if (fieldFlagB) {
                            if (skill != DAT_SKILL_ESTOMA)
                                cmpSkillScanCastTargets(kind, count, skill, 0, 1);
                            else
                                cmpSkillScanCastTargets(kind, count, DAT_SKILL_ESTOMA, 0, 1);
                        } else if (skill != DAT_SKILL_ESTOMA) {
                            cmpSkillScanCastTargets(kind, count, skill, 0, 0);
                        } else {
                            cmpSkillPartyBuf[0] = 0;
                        }
                    } else {
                        cmpSkillPartyBuf[0] = 0;
                    }
                    cmpSkillMode[0] = 2;
                    cmpSkillInitCursorUnread[0] = 4;
                    goto checkSelection;
                }
                if (castType == result) {
                    cmpSkillUpdateCastFlagD = result;
                    cmpSkillUpdateCastFlagE = result;
                    return;
                }
                goto checkSelection;
            case 2:
                sndPlaySe(0, 4);
                cmpSkillUpdateReturnUnread[0] = 1;
                cmpSkillMode[0] = 3;
                goto checkSelection;
            case 3:
                sndPlaySe(0, 4);
                cmpSkillUpdateReturnUnread[0] = 3;
                cmpSkillMode[0] = 3;
                goto checkSelection;
            case 4:
                sndPlaySe(0, 4);
                cmpSkillUpdateReturnUnread[0] = 2;
                cmpSkillMode[0] = 3;
                goto checkSelection;
            default:
                goto checkSelection;
            }
        }
        if (sysPadCheckTrigger(0x4000)) {
            cmpSkillSetupPartyFlagC = 0;
            sndPlaySe(0, 1);
            cmpSkillCastSkill = cmpSkillGameRecBuf[cmpSkillStatsWork].skill[cmpSkillCount];
            cmpSkillInitCursorUnread[0] = 2;
            cmpSkillMode[0] = 0;
        } else if (!sysPadCheckHeld(0x10) && !sysPadCheckHeld(0x40) &&
                   !sysPadCheckHeld(0x80) && !sysPadCheckHeld(0x20)) {
            cmpSkillSetupPartyFlagC = 0;
        }
        return;
    }

    if (sysPadCheckTrigger(0x2000)) {
        menuSetPartyStatusMember(0xFF);
        skill = cmpSkillGameRecBuf[cmpSkillStatsWork].skill[cmpSkillCount];
        switch (skill) {
        case DAT_SKILL_ESTOMA:
            estoma = 1;
            sysGameWork.flags[2] |= 0x01000000;
            break;
        case DAT_SKILL_MEDIARAHAN:
            sysHealParty(999, 0, 0xFF);
            estoma = 0;
            break;
        default:
            datSetupUnitStats(sysGameWork.member[perPartyList.slot[cmpSkillStatsWork]].id, &stats, 1);
            skill = cmpSkillGameRecBuf[cmpSkillStatsWork].skill[cmpSkillCount];
            power = btlValueWork[skill].skillPower + (s8)stats.stats[2] * 2;
            estoma = 0;
            random = j_rand();
            sysHealParty((power * 256 * (s32)(random % 48 + 208)) >> 16, 0, 0xFF);
            break;
        }

        user = cmpSkillStatsWork;
        persona = sysGameWork.table[sysGameWork.member[perPartyList.slot[user]].persona].id & 0xFFF;
        power = datCharTable[persona].cost;
        memcpy(scale, cmpSkillTable, sizeof(scale));
        character = sysGameWork.member[perPartyList.slot[user]].id - 1;
        compat = (datCharTable[persona].compat[character >> 1] >> ((character & 1) * 4)) & 0xF;
        power *= 4096;
        cost = 231;
        if (compat != 4)
            cost = ((power / scale[compat].denominator * scale[compat].numerator) >> 12) & 0xFF;
        sysHealParty(0, -cost, user);

        if (estoma != 1) {
            for (i = 0; i < (s32)perPartyList.count; i++)
                menuUpdatePartyStatusSlideProc(i, 0);
            sndPlaySe(0, 0x102);
            for (;;) {
                for (i = 0; i < (s32)perPartyList.count; i++)
                    menuDrawPartyStatusSlot(i);
                if (!menuGetPartyMoveStatusCalc())
                    break;
                sysWaitFrame(0);
            }
        } else {
            cmpSkillWipeWork[9] = 480.0f;
            cmpSkillWipeWork[1] = 136.0f;
            cmpSkillWipeWork[2] = 0.0f;
            cmpSkillWipeWork[5] = 0.0f;
            cmpSkillWipeWork[8] = 0.0f;
            cmpSkillWipeWork[11] = 0.0f;
            cmpSkillWipeWork[3] = 480.0f;
            cmpSkillWipeWork[6] = 0.0f;
            cmpSkillWipeWork[10] = 136.0f;
            cmpSkillWipeWork[7] = 136.0f;
            cmpSkillWipeWork[4] = 136.0f;
            cmpSkillWipeWork[0] = 0.0f;
            sndPlaySe(0, 0x104);
            i = 0;
            do {
                cmpSkillWipeWork[1] -= 38.75f;
                cmpSkillWipeWork[4] -= 38.75f;
                cmpSkillWipeWork[7] += 38.75f;
                cmpSkillWipeWork[10] += 38.75f;
                drawGetCmdDummySetB(drawCmdCreateSpriteScaled(0x6A, 0xC,
                    ((u32)(s32)((f32)i * 25.5f) << 24) | 0x27FE72,
                    cmpSkillWipeWork, 480.0f, 155.0f, 0.0f, 0.0f));
                sysWaitFrame(0);
            } while (++i != 10);
            i = 0;
            do {
                cmpSkillWipeWork[1] += 12.917f;
                cmpSkillWipeWork[4] += 12.917f;
                cmpSkillWipeWork[7] -= 12.917f;
                cmpSkillWipeWork[10] -= 12.917f;
                drawGetCmdDummySetB(drawCmdCreateSpriteScaled(0x6A, 0xC,
                    ((u32)(s32)(255.0f - (f32)i * 8.5f) << 24) | 0x27FE72,
                    cmpSkillWipeWork, 480.0f, 155.0f, 0.0f, 0.0f));
                sysWaitFrame(0);
            } while (++i != 30);
        }
        goto checkSelection;
    }
    if (sysPadCheckTrigger(0x4000)) {
        sndPlaySe(0, 1);
        goto clearCast;
    }
    return;

moved:
    cmpSkillSetupPartyFlagC = 1;
    if (selected != previous) {
        sndPlaySe(0, 2);
        selected = cmpSkillCount;
    }
    if (cmpSkillEntries[selected].value == 1)
        cmpSkillDrawListValueB = 2;
    else
        cmpSkillDrawListValueB = 1;
    return;

checkSelection:
    if (cmpSkillEntries[cmpSkillCount].value == 1)
        return;
clearCast:
    cmpSkillUpdateCastFlagD = 0;
    cmpSkillUpdateCastFlagE = 0;
    menuSetPartyStatusMember(0xFF);
}
#else
INCLUDE_ASM(cmpSkillUpdateCast);
#endif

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
