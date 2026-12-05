#include "common.h"
#include "battle/btlAct.h"
#include "battle/btlActTurn.h"
#include "battle/btlAttack.h"
#include "battle/btlBg.h"
#include "battle/btlBgTable22.h"
#include "battle/btlCamera.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlContactScript.h"
#include "battle/btlEcm.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlEffectPool.h"
#include "battle/btlMain.h"
#include "battle/btlMenuOp.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/btlText.h"
#include "battle/frmForm.h"
#include "casino/bngBingo.h"
#include "contact/comCmd.h"
#include "contact/comScript.h"
#include "contact/emtEmotion.h"
#include "debug/dbgHit.h"
#include "debug/dbgMenu.h"
#include "dungeon/cmbMap.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcFadeEntry.h"
#include "effect/efcHolyArk.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSummonGuards.h"
#include "encount/encRoll.h"
#include "event/evtScript.h"
#include "facility/fclPersona.h"
#include "field/fldMain.h"
#include "field/fldQuest.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/menuPartyStatus.h"
#include "menu/menuWin.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "shop/shopMain.h"
#include "shop/shopSell.h"
#include "sound/sndControl.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"
#include "title/ttlScreen.h"

/* Layout of the mode-specific subarena of btlGetWorkMem(). */
typedef struct btlBattleArena_tag {
    u8 commandData[0x23dc];
    btlDrawWork_t draw;
    u8 drawWorkspace[0x2634 - 0x23dc - sizeof(btlDrawWork_t)];
    sprPool_t sprites;
    u8 spriteStorage[0x8274 - 0x2634 - sizeof(sprPool_t)];
    fldObjShadowTable_t shadows;
    u8 shadowStorage[0x9400 - 0x8274 - sizeof(fldObjShadowTable_t)];
    u32 hooks[11];
    btlTextWork_t text;
    s32 textProc[0x288 / sizeof(s32)];
    btlQueue_t queue;
    btlMenuWork_t menu;
    u8 menuStorage[0x37748 - 0x9884 - sizeof(btlMenuWork_t)];
    u32 windows[(0x3a130 - 0x37748) / sizeof(u32)];
    btlUnitWork_t units;
    efcSys_t effectSystem;
    u8 effectStorage[0x3b60c - 0x3a158 - sizeof(efcSys_t)];
    btlBgWork_t bg;
    u8 bgStorage[0x3e768 - 0x3b60c - sizeof(btlBgWork_t)];
    btlEffectWork_t effects;
    u8 attackEffectStorage[0x408dc - 0x3e768 - sizeof(btlEffectWork_t)];
    btlEcmWork_t ecm;
    u8 ecmStorage[0x41220 - 0x408dc - sizeof(btlEcmWork_t)];
    u8 bgBuffer[0x2000];
    u8 stageStorage[0x6000];
    btlActRecoverHpSpWork_t actRecover[];
} btlBattleArena_t;
enum {
    BTL_ARENA_ALT = 0x1800,
    BTL_ARENA_MAIN = 0x18b800,
    BTL_ARENA_TEXT_IO = 0x120000,
    BTL_ARENA_QUEUE_IO = 0x13a000,
    BTL_ARENA_ECM_IO = 0x148000,
    BTL_ARENA_PRIMITIVES = 0x168000,
    BTL_ARENA_PRIM_SIZE = 0x7800,
};

static inline void btlPlaceFormationStatus(s32 unit, frmCmdArgs_t *status)
{
    if (btlGetUnitRec(frmUnitWork->unit[(u8)unit].index)->gameRec.cmdMaskTableIndex != 0) {
        status->unit = unit;
        status->cmdMaskTableIndex = btlGetUnitRec(frmUnitWork->unit[(u8)unit].index)->gameRec.cmdMaskTableIndex;
        status->mode = 0;
        frmRollUnitSpeedNopProcC(status);
    }
}
static inline void btlUnpackFormationPos(u32 packed, s16 *x, s16 *z, s16 *dir)
{
    *z = packed & 0x3F;
    *x = (packed >> 6) & 0x3F;
    *dir = (packed >> 12) & 3;
}

static inline btlBattleArena_t *btlBattleArenaAt(s32 offset)
{
    return (void *)((u8 *)btlGetWorkMem() + offset);
}
#define BTL_ARENA() \
    (mmpCondInitFlagB[0] == 0 ? btlBattleArenaAt(BTL_ARENA_MAIN) : btlBattleArenaAt(BTL_ARENA_ALT))

INCLUDE_ASM(datGetEnemyRec);
INCLUDE_ASM(datCopyMemberRec);
INCLUDE_ASM(datGetFlagSkill);
INCLUDE_ASM(datGetItemPersonaBonus);
INCLUDE_ASM(datCalcMemberCombatStats);
INCLUDE_ASM(datCalcPersonaCombatStats);
INCLUDE_ASM(datGetResistId);

#ifdef NON_MATCHING
/* regalloc and branch scheduling (711 words differ; 38 words shorter) */
void datSetupUnitStatsFrom(s16 flags, sysGameRec_t *unit, sysGameRec_t *members,
                           sysGameRec_t *personas, u8 keep)
{
    if (flags >= 0) {
        sysGameRec_t base;
        sysGameRec_t *saved;
        sysGameRec_t *bonus;
        sysGameRec_t *persona;
        s16 statBonus[7];
        s32 i;
        s32 value;
        s32 count;
        s32 agilityLuck;
        s32 rate;
        s32 original;
        s32 average;
        u8 combinedStat;
        s32 hp;
        s32 sp;
        u8 personaId;
        u8 level;
        u16 memberId;
        s16 maxHp;
        s16 maxSp;
        const s32 *rates;
        u8 agility;
        u8 luck;
        u8 magic;
        u8 hitRate;
        u8 evadeRate;
        s8 endurance;
        u8 *baseStats;
        u8 *savedStats;
        u8 *unitStats;
        u8 *personaStats;
        s16 *stat;
        s16 *equip;
        s16 *skill;

        for (i = 0; i != 6; i++, members++) {
            if (members->id == flags) {
                break;
            }
        }
        /* The second bank supplies permanent HP/SP bonuses. */
        saved = &sysGameWork.member[i];
        bonus = (&sysGameWork.member[7]) + i;
        base = *saved;
        hp = base.hpMax + bonus->hpMax;
        sp = base.spMax + bonus->spMax;
        base.hpMax = hp < 999 ? hp : 999;
        base.spMax = sp < 999 ? sp : 999;
        baseStats = base.stats;
        savedStats = saved->stats;
        for (i = 0; i != 5; i++, baseStats++, savedStats++) {
            value = *savedStats;
            *baseStats = value;
            if (i == 4 && saved->id == 1) {
                if (sysGameWork.flags[31] & 0x80000000) {
                    value *= 2;
                    value = value < 99 ? value : 99;
                }
                if (sysGameWork.flags[32] & 1) {
                    value = value >= 2 ? value >> 1 : 1;
                }
                *baseStats = value;
            }
        }

        personaId = members->persona;
        persona = &personas[(s8)personaId];
        statBonus[0] = 0;
        statBonus[1] = 0;
        statBonus[2] = 0;
        statBonus[3] = 0;
        statBonus[4] = 0;
        /* The last two accumulators are the equipment defense and evade bonuses. */
        statBonus[5] = 0;
        statBonus[6] = 0;
        stat = statBonus;
        {
            u32 n;
            s32 j;
            const itemRec_t *item;
            for (n = 0; n != 5; n++, stat++) {
                for (j = 0, equip = members->equip; j != 5; j++, equip++) {
                    s16 id = *equip;
                    item = &datItemRecs[id];
                    if (id != 0) {
                        *stat += (item->memberParam[n >> 1] >> ((n & 1) * 4)) & 15;
                    }
                }
            }
            for (j = 0, equip = members->equip; j != 5; j++, equip++) {
                s16 id = *equip;
                item = &datItemRecs[id];
                if (id != 0) {
                    stat[0] += item->memberParam[3];
                    stat[1] += item->memberParam[4];
                }
            }
        }
        if (!keep) {
            unit->flags = members->flags;
            unit->level = members->level;
            unit->id = members->id;
            unit->personaChangeOldId = members->personaChangeOldId;
        }
        unit->cmdMaskTableIndex = members->cmdMaskTableIndex;
        unit->persona = (s8)personaId;
        unit->rates[2] = members->rates[2];
        unit->statusUnitBuf[0] = members->statusUnitBuf[0];
        fldLocation.datFlagSkillWork[10] = statBonus[0];
        fldLocation.datFlagSkillWork[11] = statBonus[1];
        fldLocation.datFlagSkillWork[12] = statBonus[2];
        fldLocation.datFlagSkillWork[13] = statBonus[3];
        fldLocation.datFlagSkillWork[14] = statBonus[4];
        baseStats = base.stats;
        unitStats = unit->stats;
        personaStats = persona->stats;
        stat = statBonus;
        /* Record the persona's gains and losses separately for the status display. */
        i = 0;
        original = *baseStats;
        *unitStats = ((original + *personaStats) >> 1) + (u8)*stat;
        average = (original + *personaStats) >> 1;
        for (;;) {
            if (average < original) {
                fldLocation.datFlagSkillWork[i + 5] = original - average;
                fldLocation.mmpMemberWork[i] = average;
                fldLocation.datFlagSkillWork[i] = 0;
            } else if (average > original) {
                fldLocation.datFlagSkillWork[i] = average - original;
                fldLocation.datFlagSkillWork[i + 5] = 0;
                fldLocation.mmpMemberWork[i] = original;
            } else {
                fldLocation.mmpMemberWork[i] = average;
                fldLocation.datFlagSkillWork[i + 5] = 0;
                fldLocation.datFlagSkillWork[i] = 0;
            }
            value = ((s8)members->statusUnitBuf[0] >> 4) & 15;
            if (value != 0 && value == i + 1) {
                *unitStats += members->statusUnitBuf[0] & 15;
                fldLocation.datFlagSkillWork[i + 15] = members->statusUnitBuf[0] & 15;
            }
            combinedStat = *unitStats;
            *unitStats = combinedStat < 100 ? combinedStat : 99;
            ++baseStats;
            ++unitStats;
            ++personaStats;
            ++stat;
            if (++i >= 5) {
                break;
            }
            original = *baseStats;
            *unitStats = ((original + *personaStats) >> 1) + (u8)*stat;
            average = (original + *personaStats) >> 1;
        }

        memberId = members->id;
        level = members->level;
        rates = datMemberHpSpRates[(s16)memberId - 1];
        maxHp = (rates[0] * (s8)level + rates[1] * (s8)members->stats[1]) / 1000;
        unit->hpMax = maxHp;
        hp = maxHp + bonus->hpMax;
        maxHp = hp < 999 ? hp : 999;
        unit->hpMax = maxHp;
        if (!keep) {
            unit->hp = maxHp;
            members->hpMax = maxHp;
            members->hp = maxHp;
        } else {
            unit->hp = members->hp;
        }
        rates = datMemberHpSpRates[(s16)memberId - 1];
        maxSp = (rates[2] * (s8)level + rates[3] * (s8)members->stats[2]) / 1000;
        unit->spMax = maxSp;
        sp = maxSp + bonus->spMax;
        maxSp = sp < 999 ? sp : 999;
        unit->spMax = maxSp;
        if (!keep) {
            unit->sp = maxSp;
            members->spMax = maxSp;
            members->sp = maxSp;
        } else {
            unit->sp = members->sp;
        }

        luck = unit->stats[4];
        agility = unit->stats[3];
        agilityLuck = (s8)agility + ((s8)luck >> 1);
        rate = agilityLuck * members->rateBonus;
        unit->battleStats[0] = (s8)unit->stats[0] * 2 + members->equipPower;
        hitRate = rate < 25600 ? (u8)(rate / 100) : 255;
        rate = ((s8)agility + ((s8)luck >> 1)) * ((s16)members->refreshMemberStatsCount + 100);
        magic = unit->stats[1];
        unit->rates[0] = hitRate;
        unit->battleStats[1] = (s8)magic * 2 + members->equipPowerB;
        evadeRate = rate < 25600 ? (u8)(rate / 100) : 255;
        endurance = unit->stats[2];
        unit->battleStats[2] = endurance * 2 + ((((s8)level + (s8)persona->level) >> 1) * 800) / 1000 + (u16)statBonus[5];
        unit->rates[1] = evadeRate;
        unit->battleStats[3] = (endurance * 2500) / 1000 + ((s8)magic >> 1) + (u16)statBonus[6];

        count = 0;
        for (i = 0, skill = persona->skill; i != 8; i++, skill++) {
            s16 id = *skill;
            if (id != 0) {
                s32 j;
                s16 *known = unit->skill;
                for (j = 0; j < count; j++, known++) {
                    if (*known == id) {
                        break;
                    }
                }
                if (j == count) {
                    unit->skill[j] = id;
                    count = j + 1;
                }
            }
        }
        for (skill = &unit->skill[count]; count < 8; count++, skill++) {
            *skill = 0;
        }
        {
            s16 *out = unit->equip;
            for (i = 0, equip = members->equip; i != 6; i++, equip++, out++) {
                *out = *equip;
            }
        }
    } else {
        s32 enemyId = flags & 0xfff;
        const u8 *stats;
        u8 *out;
        s32 *display;
        s32 stat;
        s32 level;
        s16 hp;
        u8 rate;
        s32 i;
        s16 *skills;
        s32 skillHigh;
        s16 extraSkill;
        const char *entry;
        s32 bit;
        s32 id;

        unit->flags = 9;
        unit->level = datGetEnemyRec(enemyId)->level;
        unit->id = flags | 0x8000;
        unit->personaChangeOldId = (datGetEnemyRec(enemyId)->flags & 0xfff) | 0x8000;
        stats = datGetEnemyRec(enemyId)->stats;
        out = unit->stats;
        for (display = fldLocation.mmpMemberWork; display != fldLocation.mmpMemberWork + 5; display++, stats++, out++) {
            *out = *stats;
            *display = *stats;
        }
        hp = datGetEnemyRec(enemyId)->hp;
        unit->hp = hp;
        unit->hpMax = hp;
        stat = datGetEnemyRec(enemyId)->stats[0];
        level = datGetEnemyRec(enemyId)->level;
        unit->battleStats[0] = ((stat * 2 + level * 2) * 7) / 10;
        stat = datGetEnemyRec(enemyId)->stats[1];
        level = datGetEnemyRec(enemyId)->level;
        unit->battleStats[1] = ((stat * 2 + level * 2) * 8) / 10;
        stat = datGetEnemyRec(enemyId)->stats[3];
        rate = stat + (datGetEnemyRec(enemyId)->stats[4] >> 1);
        unit->rates[0] = rate;
        unit->rates[1] = rate;
        level = datGetEnemyRec(enemyId)->level;
        stat = datGetEnemyRec(enemyId)->stats[2];
        unit->battleStats[2] = ((stat * 2 + (level * 800) / 1000) * 7) / 10;
        stat = (datGetEnemyRec(enemyId)->stats[2] * 2500) / 1000;
        unit->battleStats[3] = ((stat + (datGetEnemyRec(enemyId)->stats[1] >> 1)) * 8) / 10;

        /* Enemy skills have a zero terminator and pack bit 8 in a separate byte. */
        i = 0;
        skills = unit->skill;
        for (;;) {
            skillHigh = datGetEnemyRec(enemyId)->skillHigh;
            if ((((skillHigh >> i) & 1) << 8 | datGetEnemyRec(enemyId)->skill[i]) == 0) {
                break;
            }
            skillHigh = datGetEnemyRec(enemyId)->skillHigh;
            *skills++ = (((skillHigh >> i) & 1) << 8) | datGetEnemyRec(enemyId)->skill[i];
            i++;
        }
        id = unit->id & 0xfff;
        extraSkill = -1;
        for (bit = 16, entry = datFlagSkillTable; (u8)entry[0] != 255; bit++, entry += 3) {
            if (id == (u8)entry[0] && (sysGameWork.flags[bit / 32] & (1u << (bit & 31)))) {
                extraSkill = 0x100 | (u8)entry[2];
                break;
            }
        }
        if (extraSkill != -1) {
            unit->skill[i++] = extraSkill;
        }
        for (skills = &unit->skill[i]; i < 8; i++, skills++) {
            *skills = 0;
        }
        unit->persona = 0;
    }
}
#else
INCLUDE_ASM(datSetupUnitStatsFrom);
#endif

void datSetupUnitStats(s16 a1, sysGameRec_t *a2, u8 a3)
{
    datSetupUnitStatsFrom(a1, a2, fldLocation.btlMemberRecTable, fldLocation.btlGameRecs, a3);
}

INCLUDE_ASM(datSetupPersonaItem);

void datSetupPersona(s16 id, sysGameRec_t *persona, u8 keep)
{
    datSetupPersonaItem(id, persona, 0, keep);
}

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

void btlWaitOneFrameArgWait(void)
{
    btlWaitOneFrame(0);
    btlWaitOneFrame(0);
}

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

/* Keep these empty bodies opaque to btlUpdateFrame until the unit can be split. */
#ifdef NON_MATCHING
/* Exact in isolation; GCC drops retail's same-unit calls when it sees the empty body. */
void btlDebugPrint(s32 a1, s32 a2)
{
}
#else
INCLUDE_ASM(btlDebugPrint);
#endif

#ifdef NON_MATCHING
/* Exact in isolation; GCC drops retail's same-unit calls when it sees the empty body. */
void btlDebugLocate(s32 x, s32 y)
{
}
#else
INCLUDE_ASM(btlDebugLocate);
#endif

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

INCLUDE_ASM(datFindBossMesName);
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

#ifdef NON_MATCHING
/* 41 aligned diffs: packed coordinate branches and saved argument assignments */
void btlPlaceFormationUnits(void *pos, s32 first, s32 count, s32 flip, s32 turn, s32 wide, s32 move)
{
    union {
        frmAddUnitWork_t add;
        frmCmdArgs_t cmd;
    } args;
    frmCmdArgs_t status;
    btlPartyRec_t *party = &btlPartyRec[first];
    s32 end = first + count;

    if (first < end) {
        const u32 *widePos = pos;
        s32 limit = end - first;
        s32 i = 0;
        const u16 *shortPos = pos;
        do {
            s32 chr = first + i;
            if (party->gameRec.flags & 1) {
                s16 z, x, dir;
                if (wide) {
                    btlUnpackFormationPos(*widePos, &x, &z, &dir);
                } else {
                    btlUnpackFormationPos(*shortPos, &x, &z, &dir);
                }
                args.add.x = (x & 0x20 ? -0x40 : 0) | x;
                args.add.index = chr;
                args.add.dir = dir;
                if (flip != 0) {
                    args.add.dir = (dir + 2) & 3;
                }
                args.add.z = (z & 0x20 ? -0x40 : 0) | z;
                btlRotateFormationPos((fldLocation.field_1120 + (turn != 0 ? 4 : 0)) & 7,
                                      &args.add.x, &args.add.z, &args.add.dir);
                if (!move) {
                    s32 unit;
                    args.add.modelSlotByStateCalc = frmFindModelSlotByStateCalc((s16)party->gameRec.personaChangeOldId);
                    unit = frmAddUnitArg0Arg0(&args.add);
                    if (!mmpCondInitFlagB[0]) {
                        btlPlaceFormationStatus(unit, &status);
                    }
                } else {
                    s32 unit = frmFindUnitByChar(chr);
                    if (unit != -1) {
                        args.cmd.unit = unit;
                        frmSetUnitPos(&args.cmd);
                    }
                }
                shortPos++;
                widePos++;
            }
            i++;
            party++;
        } while (limit != i);
    }
}
#else
INCLUDE_ASM(btlPlaceFormationUnits);
#endif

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
    fldCharaSprPool->drawFuncs[0] = btlSprCopyPrims;
}

void btlSprSetCopyHookSet(s8 index)
{
    fldCharaSprPool->obj[index].funcIndex = 0;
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

void btlUpdateFrame(void)
{
    btlDrawWork_t *draw;

    btlUpdateQuote();
    btlCameraUpdate();
    btlDrawFadeEntries((btlDrawFadeEntriesWork_t *)btlDrawWork->primBufBuf, btlDrawWork->flags);
    btlUpdateFrameProcB(&btlDrawMatrix);
    btlUpdateFrameRun();
    btlUpdateSeq();
    if (!(btlEcmWork->flags & 1)) {
        if (btlEcmCheckRunning() == 0) {
            comUpdateFrame();
        }
    }
    fileBnpUpdateLoad();
    if (!(btlEcmWork->flags & 1)) {
        if (btlEcmCheckRunning() == 0) {
            btlUpdateFrameProcC(btlDrawWork->flags);
        }
    }
    btlUpdateFrameProcB(&btlDrawMatrix);
    btlUpdateFrameProcB(&btlDrawMatrix);
    draw = btlDrawWork;
    btlUpdateEffects(&draw->primBufBuf, draw->flags, draw->frameValues[0], draw->frameValues[1], 0);
    btlUpdateFrameProcB(&btlDrawMatrix);
    if (btlBgInitNopIdGetB() != 0) {
        btlUpdateFrameProc(&btlDrawMatrix);
    } else {
        btlUpdateFrameProcB(&btlDrawMatrix);
    }
    btlUpdateFrameProcB(&btlDrawMatrix);
    draw = btlDrawWork;
    btlUpdateFrameDraw(draw->primBufBuf, draw->frameValues[draw->flags], draw->sceneBufs[draw->flags]);
    if (btlEcmCheckRunning() == 1) {
        btlEcmUpdate(btlDrawWork->flags);
    }
    if (D_08E8AF78 & 1) {
        btlDebugLocate(0, 186);
        btlDebugPrint(78, 8);
    }
    btlQueueUpdate();
    menuWinUpdateAll();
    btlInfoBarShowNop();
    btlDrawSwap();
    evtMesUpdateTexts();
    evtMesWinUpdate(0);
    btlDrawResetPrimBuf();
}

INCLUDE_ASM(btlWaitFrames);
INCLUDE_ASM(btlStartEcmEvent);

#ifdef NON_MATCHING
/* Load-success and polling blocks are laid out differently; initial cursor registers and the zero-table relocation differ (36 positional words; 2 shorter). */
void btlLoadPartyPersonaModels(void)
{
    s16 ids[5] = { 0, 0, 0, 0, 0 };
    fldLocation_t *location = &fldLocation;
    sysGameRec_t *member = location->btlMemberRecTable;
    s32 memberIndex = 0;
    s16 *write = ids;
    s32 i, frames;
    u32 state;
    s16 *id;

    do {
        if (member->flags & 1) {
            if (member->flags & 0x10) {
                s32 unitIndex;
                *write++ = location->btlGameRecs[member->persona].personaChangeOldId;
                unitIndex = frmFindUnitByPersona(member->persona);
                frmGetModelSlot(frmUnitWork->unit[(u8)unitIndex].modelSlot);
            }
        }
        ++member;
    } while (++memberIndex != 6);
    qsort((char *)ids, 5, sizeof(ids[0]), btlCompareId);

    i = 0;
    state = 0;
    frames = -1;
    do {
        switch (state) {
        case 0:
            if (j_fileGetBnpBusy()) {
                state = 0;
                break;
            }
            id = &ids[i];
            state = 1;
            if (*id == 0) {
                frames = 1;
                break;
            }
            if (__builtin_expect(btlSetupPloadModelSlot(*id | 0x4000, -1, -1) >= 0, 0))
                goto loadModel;
            state = 2;
            do {
                btlLoadPartyPersonaModelsWork_t *slot = frmGetModelSlot(frmFindModelSlotByOwner(13));
                ++i;
                slot->state = state;
                slot->flags = 0;
            } while (i < 5);
            state = 0;
            break;
        case 1:
            if (frames == -1)
                goto waitModel;
            if (--frames == 0) {
                ++i;
                state = 0;
            }
            break;
        }
    update:
        btlUpdateFrame();
    } while (i < 5);
    return;

loadModel:
    state = 1;
    frmLoadModel(*id | 0x4000, 0);
    frames = -1;
    goto update;

waitModel:
    {
        s8 updateFlag = btlQueueUpdateFlagB[0];
        if ((u32)updateFlag == state) {
            state = 1;
            frames = -1;
            goto update;
        }
        state = 1;
        if (__builtin_expect(j_fileGetBnpBusy() != 0, 0)) {
            frames = -1;
            goto update;
        }
        {
            s16 persona = ids[i++];
            state = 0;
            btlAllocPersonaModel(persona | 0x4000);
        }
    }
    goto update;
}
#else
INCLUDE_ASM(btlLoadPartyPersonaModels);
#endif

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

#ifdef NON_MATCHING
/* arena branch layout and literal/jump table codegen (1349 words differ, 55 fewer) */
void sysModeBattle(void)
{
    btlBattleArena_t *arena;
    btlBattleArena_t *clearEnd;
    btlBattleArena_t *clearBase;
    btlBgWork_t *bg;
    u8 *bgBuffer;
    btlUnitWork_t *units;
    btlActRecoverHpSpWork_t *actRecover;
    btlDrawWork_t *draw;
    u8 *stage;
    s32 frames;
    s32 flag;
    s32 questChunk;
    s32 soundOn;
    u32 cameraTarget[4];

    sysCallbackAdd(itemGetPersonaStockMaxPreNop, 0);
    mmpCondInitFlagB[0] = 0;
    btlClearCmdMenuPersonaWork();
    btlClearVoiceQueue();
    btlClearTargetInfoRects();
    comPselWinReset();
    btlResultFlags[0] = 0;
    btlWinQuoteUnit = -1;
    btlQuoteWork[0] = 0;
    btlStartTime = ttlQuestNetRequestFromRet0(-1);
    btlInitVersionText();
    btlBgColor = 0xff;
    sysFlushStart();

init_battle:
    arena = BTL_ARENA();
    clearEnd = BTL_ARENA();
    clearBase = BTL_ARENA();
    j_memset(arena, 0, (u8 *)clearEnd - (u8 *)clearBase + __builtin_offsetof(btlBattleArena_t, stageStorage));
    j_memset(&btlCmdMenuWork, 0, sizeof(btlCmdMenuWork));
    btlCmdMenuWork.padKeys[0] = 2;
    btlCmdMenuWork.padKeys[1] = 3;
    btlCmdMenuWork.padKeys[2] = 4;
    btlCmdMenuWork.padKeys[3] = 5;
    btlCmdMenuWork.padKeys[4] = 8;
    btlCmdMenuWork.padKeys[5] = 6;
    btlCmdMenuWork.padKeys[6] = 7;
    btlCmdMenuWork.padKeys[7] = 15;
    btlCmdMenuWork.padKeys[8] = 14;
    btlCmdMenuWork.padKeys[9] = 10;
    btlCmdMenuWork.padKeys[10] = 12;
    btlCmdMenuWork.padKeys[11] = 11;
    btlCmdMenuWork.padKeys[12] = 13;
    btlDrawInit(&BTL_ARENA()->draw, btlBgColor);
    btlDrawSetPrimBuf((s32)btlGetWorkMem() + BTL_ARENA_PRIMITIVES, BTL_ARENA_PRIM_SIZE);
    btlDrawSetOt(2, lit_InitModeBattle_08c12a84, 4);
    btlDrawSetOt(4, lit_InitModeBattle_08c12a88, 256);
    btlDrawSetOt(6, lit_InitModeBattle_08c12a8c, 71);
    if ((u8)(fldLocation.encGroupUnits[1] - 1) >= 39 && (u32)(fldLocation.sysModePrev + 2) >= 2) {
        btlInitScreen();
    }
    btlDrawSync();
    if (mmpCondInitFlagB[0] == 0) {
        btlInitHookWork(btlBattleArenaAt(BTL_ARENA_MAIN)->hooks);
    } else {
        btlInitHookWork(btlBattleArenaAt(BTL_ARENA_ALT)->hooks);
    }
    if (mmpCondInitFlagB[0] == 0) {
        arena = btlBattleArenaAt(BTL_ARENA_MAIN);
        sysModeBattleProcC(arena->textProc, (s32)btlGetWorkMem() + BTL_ARENA_TEXT_IO, 52);
    } else {
        arena = btlBattleArenaAt(BTL_ARENA_ALT);
        sysModeBattleProcC(arena->textProc, (s32)btlGetWorkMem() + BTL_ARENA_TEXT_IO, 52);
    }
    if (mmpCondInitFlagB[0] == 0) {
        arena = btlBattleArenaAt(BTL_ARENA_MAIN);
        btlQueueInit(&arena->queue, (s32)btlGetWorkMem() + BTL_ARENA_QUEUE_IO);
    } else {
        arena = btlBattleArenaAt(BTL_ARENA_ALT);
        btlQueueInit(&arena->queue, (s32)btlGetWorkMem() + BTL_ARENA_QUEUE_IO);
    }
    if (mmpCondInitFlagB[0] == 0) {
        arena = btlBattleArenaAt(BTL_ARENA_MAIN);
        sprPoolInit(&arena->sprites, 256, (void *)btlDrawWork->frameValue, btlDrawWork->modeBattleValue);
        sprSetDrawMode(1);
    } else {
        arena = btlBattleArenaAt(BTL_ARENA_ALT);
        sprPoolInit(&arena->sprites, 256, (void *)btlDrawWork->frameValue, btlDrawWork->modeBattleValue);
        sprSetDrawMode(1);
    }
    if (mmpCondInitFlagB[0] == 0) {
        arena = btlBattleArenaAt(BTL_ARENA_MAIN);
        fldObjShadowsInit(&arena->shadows, 16, btlDrawWork->sceneBuf + 8, btlDrawWork->modeBattleValueB + 8);
    } else {
        arena = btlBattleArenaAt(BTL_ARENA_ALT);
        fldObjShadowsInit(&arena->shadows, 16, btlDrawWork->sceneBuf + 8, btlDrawWork->modeBattleValueB + 8);
    }
    if (mmpCondInitFlagB[0] == 0) {
        arena = btlBattleArenaAt(BTL_ARENA_MAIN);
        btlInitTextWork(&arena->text, btlDrawWork->mesSize + 8, btlDrawWork->mesBufferValue + 8, 2);
        menuInitBattlePartyStatus();
    } else {
        arena = btlBattleArenaAt(BTL_ARENA_ALT);
        btlInitTextWork(&arena->text, btlDrawWork->mesSize + 8, btlDrawWork->mesBufferValue + 8, 2);
        menuInitBattlePartyStatus();
    }
    if (mmpCondInitFlagB[0] == 0) {
        arena = btlBattleArenaAt(BTL_ARENA_MAIN);
        stage = (u8 *)btlGetWorkMem() + BTL_ARENA_ECM_IO;
        btlEcmInit(&arena->ecm, stage, btlDrawWork->mesWorkBuf, 2);
        btlEcmClearVars();
    } else {
        arena = btlBattleArenaAt(BTL_ARENA_ALT);
        stage = (u8 *)btlGetWorkMem() + BTL_ARENA_ECM_IO;
        btlEcmInit(&arena->ecm, stage, btlDrawWork->mesWorkBuf, 2);
        btlEcmClearVars();
    }
    bg = &BTL_ARENA()->bg;
    bgBuffer = BTL_ARENA()->bgBuffer;
    btlBgInitWork(bg, (s32)bgBuffer);
    btlInitEffectPool(lit_InitModeBattle_08c12a90);
    draw = btlDrawWork;
    btlCmdMenuWork.drawMatrix[0] = draw->matrix;
    btlCmdMenuWork.drawMatrix[1] = draw->modeBattleValueC;
    btlCmdMenuWork.drawMatrix[2] = draw->valueM;
    btlCmdMenuWork.drawMatrix[3] = draw->modeBattleValueD;
    btlCmdMenuWork.drawMatrix[4] = draw->valueO;
    btlCmdMenuWork.drawMatrix[5] = draw->modeBattleValueE;
    btlCmdMenuWork.drawMatrix[6] = draw->modeBattleValueF;
    btlCmdMenuWork.drawMatrix[7] = draw->modeBattleValueG;
    btlEcmWork->battleId = fldLocation.encGroupUnits[1];
    if ((u32)(fldLocation.sysModePrev + 2) < 2) {
        btlEcmWork->flags |= (s8)0x80;
    }
    if (fldLocation.encGroupUnits[1] == 0) {
        btlCmdMenuWork.phase = 0;
        btlInitBattle();
    } else {
        btlEcmCheckTriggers(0);
        if (btlEcmCheckStartTrigger()) {
            btlInitEventStart();
            btlCmdMenuWork.phase = 5;
            stage = btlEcmGetStageId();
            btlLoadBg(stage, btlEcmGetStageId());
        } else {
            btlCmdMenuWork.phase = 0;
            btlInitBattle();
        }
        fldLocation.encResultFlag = 0;
    }
    btlSetMesBuffer(0);
    SetDispMask(1);
    btlDrawWork->frameFunc = btlDrawSetFrameWork;
    btlActResetTurn();
    units = &BTL_ARENA()->units;
    actRecover = BTL_ARENA()->actRecover;
    btlInitUnitWork(units, actRecover, 0x1800);
    btlMenuInit(&BTL_ARENA()->menu);
    if (mmpCondInitFlagB[0] == 0) {
        btlInitWindows(btlBattleArenaAt(BTL_ARENA_MAIN)->windows);
    } else {
        btlInitWindows(btlBattleArenaAt(BTL_ARENA_ALT)->windows);
    }
    if (mmpCondInitFlagB[0] == 0) {
        arena = btlBattleArenaAt(BTL_ARENA_MAIN);
        btlEffectInit(&arena->effectSystem, (s32)&btlDataMem->table, 11, (s32)lit_InitModeBattle_08c12a88, 8);
    } else {
        arena = btlBattleArenaAt(BTL_ARENA_ALT);
        btlEffectInit(&arena->effectSystem, (s32)&btlDataMem->table, 11, (s32)lit_InitModeBattle_08c12a88, 8);
    }
    btlInitEffects(&BTL_ARENA()->effects);
    btlCameraInit(0);
    btlClearLights(0);
    btlDrawResetPrimBuf();
    sysModeBattleInitB(lit_InitModeBattle_08c12a94);
    sysModeBattleSet(0, btlDrawWork->mesSize, btlDrawWork->mesBufferValue);
    sysModeBattleSet(1, btlDrawWork->frameValue, btlDrawWork->frameValueB);
    sysModeBattleSet(2, btlDrawWork->mesSize, btlDrawWork->mesBufferValue);
    btlDrawWork->sprObj = 2;
    sprObjSetAnimPreNopCalc(2);
    btlSetEffectStep(2);
    if (btlCmdMenuWork.phase == 5) {
        btlPlayEventIntro();
    } else {
        btlPlayIntro();
    }
    btlSetBufferLayout(0);
    if (fldLocation.encResultFlag == 2) {
        btlMakeActOrderBySlot(2);
        btlSetActTurnFlag(1);
        btlGetActTurnFlagProc();
        sysModeBattleProcD(160, 120, btlGetResultMes(0), 1, -1);
        btlShowTextWork(btlGetResultMes(0), 0);
        for (frames = 60; frames != 0; frames--) {
            btlUpdateFrame();
        }
        btlHideTextWork(0);
        btlCmdMenuWork.phase = 1;
    }
    btlResultSetKind(1);
    btlLoadMesNames();
    do {
        btlUpdateFrame();
    } while (btlQuoteWork[0] != 0);
    btlEffectSkipStart();
    btlModeRunning = 1;

    while (btlModeRunning == 1) {
        if (btlResultCheckEnd() == 1) {
            if (btlCmdMenuWork.phase == 3) {
                comInitNop();
                do {
                    btlUpdateFrame();
                } while (j_fileGetBnpBusy() != 0);
            }
            btlCmdMenuWork.phase = 9;
        }
        if (btlEcmCheckTriggers(1) == 1) {
            btlStartEcmEvent(btlEcmWork->eventIndex);
        }
        switch (btlCmdMenuWork.phase) {
        case 0:
            btlItemReserveInit();
            if (mmpCondInitFlagB[0]) {
                btlInitMenuLayouts((s32)btlBattleArenaAt(BTL_ARENA_ALT)->windows);
                btlOrderMenuRebuild();
                btlCmdMenuOpenTop();
                menuSetPartyStatusShown(2);
                menuPartyPanelsStartMoveIn();
                frmGetUnitPosProc(1);
            } else {
                btlInitMenuLayouts((s32)btlBattleArenaAt(BTL_ARENA_MAIN)->windows);
                btlOrderMenuRebuild();
                btlCmdMenuOpenTop();
                menuSetPartyStatusShown(2);
                menuPartyPanelsStartMoveIn();
                frmGetUnitPosProc(1);
            }
            if (btlLoadTime == 0) {
                btlLoadTime = ttlQuestNetRequestFromRet0(-1) - btlStartTime;
            }
            while (sysModeBattleGet() != 0) {
                btlUpdateFrame();
            }
            break;
        case 1:
            btlCmdHeaderMode = 1;
            frmBackupUnits();
            btlBackupUnitRecs();
            btlInitItemCounts();
            btlFusionCopyFlags();
            btlSortPartyActOrder();
            while (btlCameraCheckBusy() == 1) {
                btlUpdateFrame();
            }
            while (j_fileGetBnpBusy() != 0) {
                btlUpdateFrame();
            }
            btlMesNamesLoaded = 0;
            btlInitEffectPools(btlDrawAllocPrim);
            frmGetUnitPosProc(0);
            btlHideTextWork(1);
            btlCmdWindowClose();
            for (frames = 4; frames != 0; frames--) {
                btlUpdateFrame();
            }
            btlSetBufferLayout(1);
            btlResetEffectPoolWait();
            if (btlCheckEffectSeen(1) != 0) {
                memcpy(cameraTarget, lit_InitModeBattle_08bffaf0, sizeof(cameraTarget));
                btlAddFrameCallbacksRun();
                while (sysModeBattleGetB() == 0) {
                    btlUpdateFrame();
                }
                btlResetUnitPositions();
                btlCameraMoveTo(cameraTarget, 4096);
                btlAddFrameCallbacks();
                while (sysModeBattleGetC() == 0) {
                    btlUpdateFrame();
                }
                btlRemoveFrameCallbacks();
            }
            sysModeBattleProcB();
            btlSetCmdEnabled(1);
            btlPadKeyState[btlCmdMenuWork.padKeys[6]] = 0;
            while (btlActRunTurn() != 0) {
                if (btlResultCheckEnd() == 1) {
                    btlCmdMenuWork.phase = 9;
                    break;
                }
                if (sysModeBattleGetC() != 0) {
                    btlUpdateFrame();
                } else {
                    memcpy(cameraTarget, lit_InitModeBattle_08bffae0, sizeof(cameraTarget));
                    btlAddFrameCallbacksRun();
                    while (sysModeBattleGetB() == 0) {
                        sysWaitFrame(0);
                    }
                    btlResetUnitPositions();
                    btlCameraMoveTo(cameraTarget, 4096);
                    btlUpdateFrame();
                    btlAddFrameCallbacks();
                    while (sysModeBattleGetC() == 0) {
                        sysWaitFrame(0);
                    }
                    btlRemoveFrameCallbacks();
                }
            }
            if (btlCmdMenuWork.phase != 9) {
                while (btlCountEffects() != 0) {
                    btlUpdateFrame();
                }
                btlUpdateFrame();
                btlSetBufferLayout(0);
                sysModeBattleProcB();
                btlSetEffectPoolTableNopSet();
                btlFusionPruneQueue();
                btlRotateActOrder();
                btlSetEffectBufsSetB();
                while (j_fileGetBnpBusy() != 0) {
                    btlUpdateFrame();
                }
                btlSetCmdEnabled(0);
            }
            break;
        case 2:
            btlFusionListOpenWin();
            while (menuGetWin(0)->active != 0) {
                btlUpdateFrame();
            }
            break;
        case 3:
            btlRunContactScript();
            break;
        case 5:
            while (btlEcmCheckRunning() == 1) {
                btlUpdateFrame();
            }
            btlCmdMenuWork.phase = 10;
            break;
        case 6:
            btlCmdMenuWork.phase = 0;
            btlHideTextWork(1);
            btlCmdWindowClose();
            btlCloseMemberTextWorks();
            btlCmdMenuHidePanels();
            while (menuUpdatePartyStatusSlide(5) != 0) {
                sysWaitFrame(0);
            }
            while (btlEcmCheckRunning() == 1) {
                btlUpdateFrame();
            }
            if (btlEcmWork->flags & 8) {
                btlCmdMenuWork.phase = 7;
            }
            if (btlCmdMenuWork.phase != 0) {
                btlEcmFreeEventObjs();
                sysModeBattleProc();
                btlLoadPartyPersonaModels();
            } else {
                draw = btlDrawWork;
                draw->base = (s32)btlGetWorkMem() + BTL_ARENA_PRIMITIVES;
                draw = btlDrawWork;
                draw->size = BTL_ARENA_PRIM_SIZE;
                draw->primBufBuf = (btlUpdateLightsWork_t *)(draw->base + draw->flags * BTL_ARENA_PRIM_SIZE);
                btlEcmFreeEventObjs();
                sysModeBattleProc();
                btlLoadPartyPersonaModels();
                j_comAddScriptLoadEntry();
                btlUpdateFrame();
                btlMesNamesLoaded = 0;
                if (mmpCondInitFlagB[0]) {
                    btlMenuInit(&btlBattleArenaAt(BTL_ARENA_ALT)->menu);
                } else {
                    btlMenuInit(&btlBattleArenaAt(BTL_ARENA_MAIN)->menu);
                }
            }
            break;
        case 7:
            btlEffectSkipStop();
            btlFusionFinishAllQueue();
            if (fldLocation.encGroupUnits[1] == 49) {
                btlCmdMenuWork.skipWinQuote = 1;
            }
            if (!btlCmdMenuWork.skipWinQuote) {
                btlQuoteVoiceChar = 0;
                btlQuoteVoiceId = 0;
                btlPlayQuote(1);
                do {
                    btlUpdateFrame();
                } while (btlQuoteWork[0] != 0 || (btlQuoteVoiceChar != 0 && sndCheckVoice(btlQuoteVoiceChar, btlQuoteVoiceId)));
            }
            btlResultMain();
            btlEcmEnablePartyTrigger();
            btlCmdMenuWork.phase = 10;
            break;
        case 8:
            btlResultStopTimer();
            btlPlayDefeat();
            btlCmdMenuWork.phase = 10;
            if (fldLocation.sndEventSoundOn == 1) {
                fldLocation.sndEventSoundOn = 0;
                fldFreeStartEvent();
            }
            fldLocation.eflwEventId = 214;
            fldLocation.sysModePrev = 1;
            btlGameOver = 1;
            break;
        case 9:
            btlHideTextWork(1);
            btlCmdWindowClose();
            btlCloseMemberTextWorks();
            btlSetCmdWindowCursorNopCRun();
            btlModeRunning = 0;
            break;
        case 10:
            btlEcmRequestEndEvent();
            switch (fldLocation.sysModePrev) {
            case 0:
                soundOn = fldLocation.sndEventSoundOn;
                if (soundOn == 1) {
                    if (fldLocation.field_23c0 == soundOn) {
                        fldRestoreReturnLocation();
                        fldLocation.field_23e4 = soundOn;
                    }
                    if (fldLocation.sndEventSoundOn == soundOn && fldLocation.field_23c0 == 0) {
                        fldLocation.field_23e4 = 2;
                    }
                }
                fldLocation.sysModeTransFunc = btlExitLoadMap;
                fldLocation.sysModeTransId = 0x31a;
                fldLocation.sysModeRequest = 0;
                break;
            case 1:
                if (fldLocation.sndEventSoundOn == 1 && fldLocation.field_23c0 == 1 && !fldCheckQuestBattleChunk()) {
                    sysReturnToField();
                    fldLocation.field_23e4 = 1;
                }
                fldLocation.sysModeTransFunc = btlExitLoadMap;
                fldLocation.sysModeRequest = 1;
                fldLocation.sysModeTransId = 0x31a;
                break;
            case 2:
                fldLocation.sysModeTransId = -1;
                fldLocation.sysModePrev = -1;
                break;
            case 4:
                fldLocation.sysModeTransId = -1;
                fldLocation.sysModeRequest = 4;
                break;
            }
            btlModeRunning = 0;
            if (fldLocation.sndEventSoundOn == 1 && fldLocation.field_23c0 == 1) {
                questChunk = fldCheckQuestBattleChunk();
                if (questChunk > 0) {
                    fldLocation.field_23e4 = 0;
                    fldLocation.field_23c0 = 0;
                    fldInitPlayerPos(questChunk);
                }
            }
            break;
        case 11:
            fldLocation.encCount = 0;
            if (fldLocation.encAreaSetIndex == -1) {
                while (!encCheckStep(0x200)) {
                    btlDebugLocate(106, 100);
                    btlDebugPrint(108, 9);
                    btlUpdateFrame();
                }
            }
            while (!btlPadCheckPress(btlCmdMenuWork.padKeys[5])) {
                btlDebugLocate(106, 100);
                btlDebugPrint(108, 9);
                btlUpdateFrame();
            }
            fldLocation.sysModeTransId = -1;
            fldLocation.sysModePrev = -1;
            /* fall through */
        case 12:
            btlModeRunning = 0;
            sysFlushStart();
            goto init_battle;
        case 13:
            fldLocation.sysModeTransId = -1;
            fldLocation.sysModeRequest = -2;
            btlModeRunning = 0;
            break;
        case 14:
            fldLocation.sysModeTransFunc = btlExitLoadMap;
            fldLocation.sysModeTransId = 0x31a;
            fldLocation.sysModeRequest = 0;
            btlModeRunning = 0;
            break;
        case 16:
            btlUpdateEscape();
            break;
        }
        if (btlCmdMenuWork.phase != 10) {
            btlUpdateFrame();
        }
    }

    btlResultClearTimerFlag();
    if ((u8)(fldLocation.encGroupUnits[1] - 1) >= 39) {
        if ((u32)(fldLocation.sysModePrev + 2) < 2 || fldLocation.sysModePrev == 4) {
            btlStopBgm();
            btlWaitOneFrame(0);
            btlWaitOneFrame(0);
            btlDrawResetEnv();
        } else {
            if (modeBattleWork[3] != 0) {
                goto save_party;
            }
            if (!btlGetResultActive()) {
                btlCmdWindowClose();
                btlCloseMemberTextWorks();
                btlHideTextWork(1);
                btlWaitOneFrame(0);
                btlWaitOneFrame(0);
                btlDrawResetEnv();
            }
            if (btlGameOver == 1) {
                btlFadeOutBgm(60);
                j_btlUpdateResultFrame();
            }
        }
    }
    if ((u8)(fldLocation.encGroupUnits[1] - 1) >= 3) {
    save_party:
        btlSavePartyStats();
    }
    fldLocation.encGroupUnits[1] = 0;
    modeBattleWork[4] = 0;
    for (flag = 0x42a; flag != 0x430; flag++) {
        btlSetFlag(flag);
    }
    btlRemoveFrameCallbacks();
    sndStopStreamFade(0);
    if (btlCmdMenuPersonaWork != NULL) {
        btlCmdMenuPersonaWork->valueF = 0xc0;
    }
    menuPartyPanelsStartMoveOut();
    drawFadeOutBlack(16);
    drawFadeWait();
    sndWaitStream(0);
    btlPerMoveStop();
    btlInfoBarHide();
    btlEffectSkipStop();
    btlRemoveWaitIcon();
    sysCallbackRemove(itemGetPersonaStockMaxPreNop);
    sysCallbackRemove(btlDrawScene);
    menuSetPartyStatusShown(0);
    sysModeBattleInit();
    btlFreeLoadBufs();
    btlQueueFree();
    btlFreeWork();
    drawFreeScenePictures();
}
#else
INCLUDE_ASM(sysModeBattle);
#endif

INCLUDE_ASM(btlGetCmdBuf);
INCLUDE_ASM(btlInitVersionText);
INCLUDE_ASM(btlGetVersionText);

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

void btlFusionClearQueueNop(void)
{
}

INCLUDE_ASM(btlFusionSetKnown);
INCLUDE_ASM(btlFusionSetCount);
INCLUDE_ASM(btlFusionCheckKnown);
INCLUDE_ASM(btlFusionGetCount);
INCLUDE_ASM(btlFusionCopyFlags);

void btlFusionDisableFlagCopy(void)
{
    btlFusionFlagWork.btlFusionFlagMode &= ~2u;
}

void btlFusionEnableFlagCopy(void)
{
    btlFusionFlagWork.btlFusionFlagMode |= 2u;
}

INCLUDE_ASM(btlFusionAddQueue);
INCLUDE_ASM(btlFusionRemoveQueueBySpell);
INCLUDE_ASM(btlFusionRemoveQueue);

void btlFusionSetUsed(void)
{
    btlFusionFlagWork.btlFusionFlagMode |= 1;
}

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

s32 btlCheckPartyUnit(frmUnit_t *unit)
{
    return (unit->unitsFlags & 0x1E) == 2;
}

s32 btlCheckEnemyUnit(frmUnit_t *unit)
{
    return (unit->unitsFlags & 0x1E) == 4;
}

INCLUDE_ASM(btlCheckPartyOrEnemyUnit);

frmUnit_t **btlGetActOrder(void)
{
    return btlActOrder;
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

#ifdef NON_MATCHING
/* 15 aligned edits: saved index/eligibility registers, loop increment schedule, and cold-block order */
s32 btlCollectActUnits(s32 index, frmUnit_t **out, s32 mode)
{
    typedef s32 (*UnitCheck)(frmUnit_t *);
    UnitCheck checks[3];
    s32 count;
    s8 first;
    frmUnit_t *unit;

    __builtin_memcpy(checks, btlCheckPartyTable, sizeof(checks));
    first = btlFirstActUnit[0];
    if (first != -1) {
        frmUnit_t *priority = &frmUnitWork->unit[(u8)first];
        out[0] = priority;
        count = 1;
        priority->target = btlFirstActTarget | 0x80;
    } else {
        count = 0;
    }
    unit = frmUnitWork->unit;
    if (frmUnitWork->count > 0) {
        s32 checkOffset = index * (s32)sizeof(checks[0]);
        UnitCheck *check = (UnitCheck *)(checkOffset + (s32)checks);
        frmUnit_t **cursor = out + count;
        s32 i;
        for (i = 0; i < frmUnitWork->count; i++, unit++) {
            s32 eligible;
            if (!(unit->unitsFlags & 1)) {
                continue;
            }
            eligible = (*check)(unit);
            if (eligible != 1) {
                continue;
            }
            first = btlFirstActUnit[0];
            if (first != -1 && unit == &frmUnitWork->unit[(u8)first]) {
                continue;
            }
            if (mode != 0) {
                if (mode != eligible) {
                    continue;
                }
                *cursor = unit;
                return count + 1;
            }
            if (index == 2 && (sysRand() & 1)) {
                continue;
            }
            *cursor = unit;
            ++count;
            ++cursor;
        }
    }
    btlFirstActUnit[0] = -1;
    return count;
}
#else
INCLUDE_ASM(btlCollectActUnits);
#endif

#ifdef NON_MATCHING
/* inlined memcpy block placement, register allocation, and scheduling (141 words differ) */
void btlRotateActOrder(void)
{
    union {
        frmUnit_t *units[11];
        u8 bytes[sizeof(btlActOrder)];
    } saved;
    frmUnit_t **src;
    frmUnit_t **dst;
    frmUnit_t **order;
    frmUnit_t *unit;
    s32 index;
    s32 i;
    s32 partyIndex;
    s8 *entry;

    if (btlActRotateEnable != 1) {
        btlActRotateEnable = 1;
        return;
    }

    btlPackActOrder();
    order = btlActOrder;
    memcpy(saved.bytes, order, sizeof(saved));
    index = btlActIndex;
    src = &saved.units[index];
    dst = order;
    while ((unit = *src) != (frmUnit_t *)-1) {
        *dst++ = unit;
        src++;
    }
    if (index != 0) {
        src = saved.units;
        i = 0;
        if (index > 0) {
            do {
                *dst++ = *src++;
            } while (index != ++i);
        }
        *dst = (frmUnit_t *)-1;
    }

    unit = *order;
    btlActIndex = 0;
    partyIndex = 0;
    if (unit != (frmUnit_t *)-1) {
        src = order;
        do {
            if ((unit->unitsFlags & 0x1E) == 2) {
                unit->order = partyIndex;
                btlCmdMenuWork.order[partyIndex] = (*src)->unit;
                partyIndex++;
            }
            unit = *++src;
        } while (unit != (frmUnit_t *)-1);
        if (partyIndex >= 5) {
            goto copyOrder;
        }
    }
    entry = &btlCmdMenuWork.order[partyIndex];
    do {
        *entry++ = -1;
    } while (++partyIndex != 5);
copyOrder:
    memcpy(btlCmdMenuWork.orderPrev, btlCmdMenuWork.order, sizeof(btlCmdMenuWork.order));
    btlActRotateEnable = 1;
}
#else
INCLUDE_ASM(btlRotateActOrder);
#endif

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

s32 btlGetModelOffsetRight(s16 model, s16 dir)
{
    return frmModelOffsetTable[model & 0xFFF][2 * (dir & 1) + 4] - 128;
}

s32 btlGetModelOffsetBottom(s16 model, s16 dir)
{
    return frmModelOffsetTable[model & 0xFFF][2 * (dir & 1) + 5] - 128;
}

INCLUDE_ASM(btlGetModelOffsetParam);
