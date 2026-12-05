#include "common.h"
#include "battle/btlAct.h"
#include "battle/btlAttack.h"
#include "battle/btlBg.h"
#include "battle/btlBgTable22.h"
#include "battle/btlMain.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/btlText.h"
#include "battle/frmForm.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "debug/dbgModelMenu.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "facility/fclPersona.h"
#include "field/fldQuest.h"
#include "lib/libc/libc.h"
#include "lib/sceWave/sceWave.h"
#include "menu/menuCommon.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysMain.h"
#include "title/ttlScreen.h"

static inline void btlBgScalePaletteChannel(u32 *result, u32 channel, s32 scale)
{
    s32 value = (s32)(channel * (u32)scale) >> 12;
    s32 clamped = value - 1;

    if (value > 0) {
        *result = (u8)(clamped < 255 ? clamped : 255);
    }
}

static inline __attribute__((always_inline)) s32 btlExpMin(s32 lhs, s32 rhs)
{
    return lhs < rhs ? lhs : rhs;
}
static inline __attribute__((always_inline)) void btlExpCopyBattleStats(sysGameRec_t *member, const sysGameRec_t *unit)
{
    member->battleStats[0] = unit->battleStats[0];
    member->battleStats[1] = unit->battleStats[1];
    member->battleStats[2] = unit->battleStats[2];
    member->battleStats[3] = unit->battleStats[3];
}
static inline __attribute__((always_inline)) void btlExpSetMemberLayout(s32 *layout, const sysGameRec_t *member,
                                                                         const sysGameRec_t *unit, u8 *bonuses,
                                                                         s32 available, s32 total)
{
    s32 i;
    layout[0] = unit->hpMax;
    layout[1] = unit->spMax;
    layout[2] = (s8)member->level;
    layout[3] = (s16)unit->battleStats[0];
    layout[4] = (s16)unit->battleStats[1];
    layout[5] = (s16)unit->battleStats[2];
    layout[6] = (s16)unit->battleStats[3];
    layout[7] = (s8)member->stats[0];
    layout[8] = (s8)member->stats[1];
    layout[9] = (s8)member->stats[2];
    layout[10] = (s8)member->stats[3];
    layout[11] = (s8)member->stats[4];
    layout[12] = available;
    layout[13] = total;
    layout[14] = 0;
    layout[15] = 0;
    for (i = 0; i != 5; i++) {
        layout[14] = i;
        if (bonuses[i] != 0) {
            layout[15] = bonuses[i];
            break;
        }
    }
    if (i == 5)
        layout[14] = i;
}

INCLUDE_ASM(btlSetResultScale);

s32 btlGetResultScale(void)
{
    return btlResultScale;
}

void j_btlUpdateResultFrame(void)
{
    btlUpdateResultFrame();
}

void btlSetResultActive(s32 a1)
{
    btlResultActive = a1;
}

s32 btlGetResultActive(void)
{
    return btlResultActive;
}

INCLUDE_ASM(btlResultShowBanner);
INCLUDE_ASM(btlResultShowBannerDraw);
INCLUDE_ASM(btlCheckPersonaNotOwnedProc);
INCLUDE_ASM(btlCheckPersonaNotOwned);
INCLUDE_ASM(btlRollItemDrop);
INCLUDE_ASM(btlAddTotalExpRecord);
INCLUDE_ASM(btlCalcLevelUp);
INCLUDE_DATA(btlResultCalcLevelUpGainsValueB);

INCLUDE_ASM(btlResultCalcLevelUpGains);
INCLUDE_ASM(btlSkipWinLearnSkillProc);
INCLUDE_ASM(btlResultExpWinResetCount);
INCLUDE_ASM(btlSkipWin_LearnSkill);
INCLUDE_DATA(D_08C0056C);

INCLUDE_ASM(btlSkipWin_RankUp);
INCLUDE_DATA(D_08C00570);

INCLUDE_ASM(btlSkipWin_StatUp);
INCLUDE_ASM(btlSetResult);
INCLUDE_ASM(btlResultStartExp);
INCLUDE_DATA(btlSkipWinMutateValueB);

INCLUDE_ASM(btlSkipWin_Mutate);
INCLUDE_DATA(btlResultRunBannerCountB);
INCLUDE_DATA(btlResultBannerCount);
INCLUDE_DATA(btlResultActive);
INCLUDE_DATA(btlResultDrawScale);

INCLUDE_ASM(btlResultRunBanner);
INCLUDE_DATA(lit_JtblFuncIs08959224_08c00578);

INCLUDE_ASM(btlResultWinQuote);
INCLUDE_ASM(btlGiveExp);

INCLUDE_DATA(btlGiveExpWork);
INCLUDE_DATA(btlResultGiveExpBuf);
INCLUDE_DATA(btlDigitsWork);
INCLUDE_DATA(btlResultScale);
INCLUDE_DATA(btlSkipWinFuncTable);
INCLUDE_DATA(btlResultGiveExpValueB);
INCLUDE_DATA(btlGiveExpBuf);
INCLUDE_DATA(btlMesBuf);
INCLUDE_DATA(btlResultQuoteShown);
INCLUDE_DATA(btlSkipWinPersona);
INCLUDE_DATA(sysGameRec);
INCLUDE_DATA(btlResultBannerTimer);

#ifdef NON_MATCHING
/* stack placement, scan and input-loop scheduling (766 words differ; 778 vs 792 words) */
void btlResultGiveExp(void)
{
    char *messages[3];
    s16 pos[3][2] __attribute__((aligned(4)));
    btlTextWorkUpdateWorkF_t *text;
    frmCmdArgs_t args;
    u8 units[32];
    u8 *living;
    s32 totalUnits;
    s32 i;
    char *levelUp, *statUp, *pointBonus;

    btlResultLinkExpText();
    text = btlResultGiveExpBuf;
    levelUp = btlGetResultMes(6);
    statUp = btlGetResultMes(11);
    pointBonus = btlGetResultMes(12);
    messages[0] = levelUp;
    messages[1] = statUp;
    messages[2] = pointBonus;
    memcpy(pos, btlResultGiveExpValueB, sizeof(pos));
    for (i = 0; i != 3; i++) {
        text = btlInitTextWorkSetB(0, 0, 0, messages[i], pos[i][0], pos[i][1], 1, 0x80, 0x80, 0x80, 0, text);
    }
    args.skillTargetSide = 2;
    args.flag = 2;
    args.list = units;
    totalUnits = frmGetLivingUnitList(&args);
    btlResultStatWinOpen();

    if (totalUnits <= 0)
        goto finish;
    living = units;
    do {
        btlLevelUpGains_t gains;
        s32 original[5];
        s32 layout[16];
        s8 unitIndex;
        s32 levels, level, exp, used;
        btlPartyRec_t *battle;
        sysGameRec_t *member, *records;
        u8 base[5];
        s32 points;
        s32 selected;
        const u32 *threshold;

        unitIndex = frmUnitWork->unit[*living].index;
        battle = btlGetUnitRec(unitIndex);
        records = fldLocation.btlMemberRecTable;
        member = &records[btlFindMemberSlot(battle->id)];
        if (frmUnitWork->unit[*living].unitsFlags & 0x20)
            continue;
        level = (s8)member->level;
        exp = member->exp;
        if (level >= 99)
            continue;
        levels = 0;
        threshold = &btlLevelExpTable[level + 1];
        do {
            if (exp < (s32)*threshold++)
                break;
            levels++;
        } while (level + levels < 99);
        if (levels == 0)
            continue;

        battle = btlGetUnitRec(frmUnitWork->unit[*living].index);
        records = fldLocation.btlMemberRecTable;
        member = &records[btlFindMemberSlot(battle->id)];
        for (i = 0; i != 5; i++) {
            s8 status;
            s32 stat;
            memset(&btlResultWork->statGains[i], 0, sizeof(btlResultWork->statGains[i]));
            status = member->statusUnitBuf[0];
            stat = status >> 4;
            if (stat != 0)
                btlResultWork->statGains[stat - 1].details[1] = status & 15;
        }
        used = btlResultCalcLevelUpGains(*living, levels, &gains);
        original[0] = (s8)member->stats[0];
        original[1] = (s8)member->stats[1];
        original[2] = (s8)member->stats[2];
        original[3] = (s8)member->stats[3];
        original[4] = (s8)member->stats[4];
        btlSetLayoutMemberValues(original);
        btlResultStatWinStartClose();
        if (member->id != 1 || used >= 495) {
            btlResultSetStatRow(0, member, -1, unitIndex);
            member->level += levels;
            member->stats[0] = btlExpMin((s8)member->stats[0] + gains.points[0] + gains.display[0], 99);
            member->stats[1] = btlExpMin((s8)member->stats[1] + gains.points[1] + gains.display[1], 99);
            member->stats[2] = btlExpMin((s8)member->stats[2] + gains.points[2] + gains.display[2], 99);
            member->stats[3] = btlExpMin((s8)member->stats[3] + gains.points[3] + gains.display[3], 99);
            member->stats[4] = btlExpMin((s8)member->stats[4] + gains.points[4] + gains.display[4], 99);
            btlResultWork->statGains[0].amount = gains.points[0];
            btlResultWork->statGains[1].amount = gains.points[1];
            btlResultWork->statGains[2].amount = gains.points[2];
            btlResultWork->statGains[3].amount = gains.points[3];
            btlResultWork->statGains[4].amount = gains.points[4];
            datSetupUnitStats(member->id, &battle->gameRec, 0);
            btlExpCopyBattleStats(member, &battle->gameRec);
            btlExpSetMemberLayout(layout, member, &battle->gameRec, gains.display, -1, 0);
            btlResultWork->resultGiveExpValueF = layout[14];
            btlResultWork->resultGiveExpValueG = layout[15];
            btlSetLayoutMemberName(member->id, layout);
            btlResultSetStatRow(1, member, -1, unitIndex);
wait_confirm:
            if (!sysPadCheckTrigger(0x2000)) {
                btlUpdateResultFrame();
                goto wait_confirm;
            }
            btlUpdateResultFrame();
            sndPlaySe(0, 3);
        } else {
            char *mes, *out;
            u8 digits[3];
            u8 *digit;
            s32 letters;
            s32 remaining;
            points = btlExpMin(495 - used, gains.points[0]);
            btlResultSetStatRow(0, member, 0, unitIndex);
            mes = btlGetMenuMes(8);
            out = btlGiveExpBuf;
            while (*mes != '3')
                *out++ = *mes++;
            mes++;
            letters = btlSetDigits(points, digits, 3, 0);
            digit = digits;
            while (letters != 0) {
                u8 value = *digit++;
                if (value != 0xFF) {
                    *out++ = value + '0';
                    letters--;
                }
            }
            while (*mes)
                *out++ = *mes++;
            *out = '\0';
            if (((u32)(out - btlGiveExpBuf) & 1) == 0)
                *++out = '\0';
            out[1] = '\0';
            out[2] = 0x10;
            btlShowTextWork(btlGiveExpBuf, 1);
            member->level += levels;
            for (i = 0; i != 5; i++)
                base[i] = btlExpMin(member->stats[i] + gains.display[i] + gains.bonus[i], 99);
            selected = 0;

reset_points:
            btlResultWork->resultGiveExpValue = points;
            for (i = 0; i != 5; i++) {
                gains.points[i] = 0;
                member->stats[i] = base[i];
            }
            datSetupUnitStats(member->id, &battle->gameRec, 0);
            btlExpSetMemberLayout(layout, member, &battle->gameRec, gains.display, points, points);
            btlResultWork->resultGiveExpValueF = layout[14];
            remaining = points;
            btlResultWork->resultGiveExpValueG = layout[15];
            btlSetLayoutMemberName(member->id, layout);
            datSetupUnitStats(member->id, &battle->gameRec, 0);
            btlExpCopyBattleStats(member, &battle->gameRec);

            for (;;) {
                s32 reset;
                s32 delta = 0;
                s32 rest;
                if (sysPadCheckTriggerBits(0x20) && btlResultWork->resultStatWinFlag == 0) {
                    delta = 1;
                    btlPlayPadSeAlt(btlCmdMenuWork.padKeys[5]);
                    btlPlayPadSeAlt(btlCmdMenuWork.padKeys[3]);
                    sndPlaySe(0, 2);
                }
                if (sysPadCheckTriggerBits(0x80) && btlResultWork->resultStatWinFlag == 0) {
                    delta = -1;
                    btlPlayPadSeAlt(btlCmdMenuWork.padKeys[6]);
                    btlPlayPadSeAlt(btlCmdMenuWork.padKeys[2]);
                    sndPlaySe(0, 2);
                }
                rest = remaining - delta;
                if (delta != 0) {
                    if (rest < 0 || rest > points) {
                        goto deny_stat;
                    } else {
                        s32 current = base[selected] + gains.points[selected];
                        s32 adjusted = current + delta;
                        adjusted = adjusted > base[selected] ? adjusted : base[selected];
                        adjusted = btlExpMin(adjusted, 99);
                        if (current == adjusted) {
deny_stat:
                            sndStopSe(0, 2);
                            sndPlaySe(0, 4);
                        } else {
                            gains.points[selected] += delta;
                            btlResultWork->statGains[selected].amount += delta;
                            for (i = 0; i != 5; i++)
                                member->stats[i] = base[i] + gains.points[i];
                            btlResultWork->resultGiveExpValue = rest;
                            datSetupUnitStats(member->id, &battle->gameRec, 0);
                            btlExpCopyBattleStats(member, &battle->gameRec);
                            btlExpSetMemberLayout(layout, member, &battle->gameRec, gains.display, rest, points);
                            btlResultWork->resultGiveExpValueF = layout[14];
                            remaining = rest;
                            btlResultWork->resultGiveExpValueG = layout[15];
                            btlSetLayoutMemberName(member->id, layout);
                        }
                    }
                } else if (btlPadCheckPress(btlCmdMenuWork.padKeys[5]) == 1) {
                    if (remaining != 0) {
                        sndPlaySe(0, 4);
                    } else {
                        sndPlaySe(0, 3);
                        reset = 0;
                        goto end_points;
                    }
                } else if (btlPadCheckPress(btlCmdMenuWork.padKeys[6]) == 1) {
                    sndPlaySe(0, 1);
                    btlResultWork->resultGiveExpValue = points;
                    for (i = 0; i != 5; i++)
                        btlResultWork->statGains[i].amount = 0;
                    reset = 1;
end_points:
                    btlResultSetStatRow(1, member, selected, unitIndex);
                    btlUpdateResultFrame();
                    if (reset)
                        goto reset_points;
                    btlHideTextWork(1);
                    break;
                } else {
                    if (btlPadCheckRepeat(btlCmdMenuWork.padKeys[0]) == 1) {
                        sndPlaySe(0, 2);
                        selected--;
                    }
                    if (btlPadCheckRepeat(btlCmdMenuWork.padKeys[1]) == 1) {
                        sndPlaySe(0, 2);
                        selected++;
                    }
                    if (selected < 0)
                        selected = 4;
                    else if (selected >= 5)
                        selected = 0;
                }
                btlSetLayoutMemberRow(0, selected);
                btlGiveExpWork.rowFlags |= 0x100;
                btlGiveExpWork.rowValueD = 4;
                btlResultSetStatRow(1, member, selected, unitIndex);
                btlUpdateResultFrame();
            }
        }
    } while (++living != units + totalUnits);
finish:
    btlResultCloseExpText();
    btlUpdateResultFrame();
    btlUpdateResultFrame();
    btlUpdateResultFrame();
}
#else
INCLUDE_ASM(btlResultGiveExp);
#endif

INCLUDE_ASM(btlResultUpdateExp);
INCLUDE_ASM(btlResultMain);
INCLUDE_ASM(btlBgInitWorkCalc);
INCLUDE_ASM(btlBgInitWork);
INCLUDE_ASM(btlLoadBgEntrySet);
INCLUDE_ASM(btlLoadBgEntrySetB);

s32 btlLoadBgEntryGet(s32 a1)
{
    return btlBgFileAddrs[a1];
}

s32 btlLoadBgEntry(btlLoadBgEntryWorkC_t *load, btlLoadBgEntryWork_t *entry)
{
    s32 index = load->state - 1;
    s32 result = 0;
    size_t size;

    btlBgFileAddrs[index] = btlStoreBnpEntry(index);
    switch (index) {
    case 1:
        {
            s32 texEntry = btlBgFileAddrs[1];
            entry->valueB = 0x01000100;
            u8 *tex = btlFreeBnpEntryGet(texEntry);
            u16 *clut = btlFreeBnpEntryGet(btlBgFileAddrs[0]);
            char *gim = sysCreateGimAlloc(tex, 128, 128, clut, 256, 1, &size);
            drawLoadPicture(0x106, gim, size);
            sysMemFree(gim);
            btlFreeBnpEntry(btlBgFileAddrs[0]);
            btlFreeBnpEntry(btlBgFileAddrs[1]);
        }
        break;
    case 2:
        entry->workMem = (u8 *)btlGetWorkMem() + 0x185800;
        break;
    case 3:
        if (entry->value == 0) {
            result = 1;
        } else {
            entry->workMem = (u8 *)btlGetWorkMem() + 0x186000;
        }
        break;
    case 4:
        entry->valueB = 0x00F60100;
        break;
    case 5:
        {
            s32 texEntry = btlBgFileAddrs[5];
            entry->valueB = 0x01000380;
            u8 *tex = btlFreeBnpEntryGet(texEntry);
            u16 *clut = btlFreeBnpEntryGet(btlBgFileAddrs[4]);
            char *gim = sysCreateGimAlloc(tex, 128, 256, clut, 256, 1, &size);
            drawLoadPicture(0x110, gim, size);
            sysMemFree(gim);
            btlFreeBnpEntry(btlBgFileAddrs[4]);
            btlFreeBnpEntry(btlBgFileAddrs[5]);
        }
        break;
    case 6:
        entry->valueB = 0x00F80100;
        break;
    case 0:
        entry->valueB = 0x01F80000;
        break;
    case 7:
        entry->valueB = 0x01800100;
        break;
    }
    return result;
}

INCLUDE_ASM(btlBgFreeEffectGet);
INCLUDE_ASM(btlBgFreeEffectInit);
INCLUDE_ASM(btlBgFreeEffectProc);
INCLUDE_ASM(btlBgFreeEffectGetB);
INCLUDE_ASM(btlBgFreeEffect);
INCLUDE_ASM(btlBgFreeEffectProcB);

#ifdef NON_MATCHING
/* Palette scale loop and channel math use different scheduling and registers (61 aligned words differ). */
void btlBgUpdatePalette(void)
{
    union {
        btlBgFreeEffectWorkB_t blocks[64];
        u32 colors[256];
    } *copy = (void *)sysMemZalloc(sizeof(*copy));
    btlBgWork_t *bg = btlBgWork;
    s32 i = 0;
    s32 progress = bg->valueJ + bg->valueK;
    u32 *palette;

    bg->valueJ = progress < 4096 ? progress : 4096;
    progress = btlBgWork->valueJ;
    do {
        bg->paletteScale[i] = bg->paletteBaseScale[i] + ((s32)((u32)bg->paletteScaleAmp[i] * (u32)progress) >> 12);
    } while (++i != 3);

    if (btlBgWork->valueD == 0) {
        memcpy(copy->blocks, btlBgWork->buf, sizeof(copy->blocks));
    } else {
        memcpy(copy->blocks, btlBgWork->bufB, sizeof(copy->blocks));
    }

    palette = (u32 *)drawGetPicturePalette(0x110);
    if (palette != NULL) {
        const u32 *src = copy->colors;
        s32 left = 256;
        do {
            u32 color;
            u32 red = 0;
            u32 green = 0;
            u32 rawRed, rawBlue, rawGreen;
            *palette = 0;
            color = *src++;
            rawRed = (u8)color + 1;
            rawBlue = (color & 0xFF0000) >> 16;
            rawGreen = (color & 0xFF00) >> 8;
            if (color != 0) {
                u32 blue = 0;
                u32 alpha = color >> 24;

                btlBgScalePaletteChannel(&red, rawRed, btlBgWork->scale);
                btlBgScalePaletteChannel(&green, rawGreen + 1, btlBgWork->valueF);
                btlBgScalePaletteChannel(&blue, rawBlue + 1, btlBgWork->valueG);
                *palette = ((red | (green << 8)) | (blue << 16)) | (alpha << 24);
            }
            palette++;
        } while (--left != 0);
    }
    sysMemFree(copy);
}
#else
INCLUDE_ASM(btlBgUpdatePalette);
#endif

INCLUDE_ASM(btlResultMainNopProc);

void btlResultMainNop(void)
{
}

void btlBgInitNopId1(void)
{
}

INCLUDE_ASM(btlBgInitNopIdCalc);
INCLUDE_ASM(btlBgInitNopIdGet);
INCLUDE_ASM(btlBgInitNopIdSet);
INCLUDE_ASM(btlBgInitNopIdSetB);
INCLUDE_ASM(btlBgInitNopIdGetB);
INCLUDE_ASM(btlBgDrawWaveWait);
INCLUDE_DATA(btlBgDrawWaveValueB);

INCLUDE_ASM(btlBgDrawWave);
INCLUDE_ASM(drawCmdDrawClutTex);
INCLUDE_ASM(drawCmdDrawClutTexBlend);
INCLUDE_ASM(btlBgLoadEntry);
INCLUDE_DATA(btlLoadBgValueE);
INCLUDE_DATA(btlBgFileAddrs);
INCLUDE_DATA(D_08CF6A84);
INCLUDE_DATA(btlBgLoaded);
INCLUDE_DATA(btlBgEffectRec);

INCLUDE_ASM(btlBgLoadEntrySet);
INCLUDE_ASM(btlBgLoadEntryUpdate);
INCLUDE_ASM(btlBgInitDefaultProc);
INCLUDE_ASM(btlBgInitDefault);
INCLUDE_ASM(btlBgInitEffect);
INCLUDE_ASM(btlDrawBgProc);
INCLUDE_ASM(btlDrawBg);
INCLUDE_DATA(btlBgBnpEntries);
INCLUDE_DATA(btlBgPackedEntries);
INCLUDE_DATA(drawCmdTable);
INCLUDE_DATA(btlLoadBgValueD);
INCLUDE_DATA(btlBgTable);
INCLUDE_DATA(btlBgEffectHandle);
INCLUDE_DATA(btlBgIndexTable);

INCLUDE_ASM(btlLoadBg);

void btlBgDrawNopId0(void)
{
}

void btlBgDrawNopId1(void)
{
}

void btlBgDrawNopId2(void)
{
}

void drawCmdDrawClutTexBlendNop(void)
{
}

void btlBgDrawNopId3(void)
{
}

void btlBgDrawNopId4(void)
{
}

INCLUDE_ASM(btlBgTableDrawId5);
