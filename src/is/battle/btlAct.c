#include "common.h"
#include "battle/btlAct.h"
#include "battle/btlActTurn.h"
#include "battle/btlAttack.h"
#include "battle/btlBgTable22.h"
#include "battle/btlCamera.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEcm.h"
#include "battle/btlEncounter.h"
#include "battle/btlMain.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/btlSprite.h"
#include "battle/btlText.h"
#include "battle/frmForm.h"
#include "contact/comCmd.h"
#include "contact/emtEmotion.h"
#include "debug/dbgMenu.h"
#include "dungeon/cmbMap.h"
#include "effect/efcEclipseMirror.h"
#include "effect/efcField01.h"
#include "effect/efcGry.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcPegasusStrike.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcStagnantAir.h"
#include "effect/efcSummonGuards.h"
#include "event/eflwBranchFunc.h"
#include "facility/fclPersona.h"
#include "field/fldAutoMap.h"
#include "field/fldBg.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "gte/gteMatrix.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/menuWin.h"
#include "menu/mmpAnalyzeMember.h"
#include "quest/qstEditor.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"
#include "shop/shopMain.h"
#include "sound/sndControl.h"
#include "system/sysPartyLeader.h"
#include "title/ttlScreen.h"
#include "system/sysBoot.h"

static inline void btlMuscleDrinkHeal(u8 *skill, s8 user, s8 index)
{
    btlPartyRec_t *target = btlGetUnitRec(frmUnitWork->unit[(u8)index].index);
    s32 amount;
    s16 missing = target->gameRec.hpMax - target->gameRec.hp;

    if (target->gameRec.cmdMaskTableIndex == 1) {
        amount = -1;
    } else {
        amount = missing < 0 ? 0 : missing;
    }
    btlAddActResult(2, skill, user, index, 7, amount);
}

static inline __attribute__((always_inline)) s32 btlCalcAilmentHitCore(s8 index, s8 index2, u8 *skill, s32 kind)
{
    frmUnit_t *units = frmUnitWork->unit;
    s8 attacker = units[index & 0xFF].index;
    s8 target = units[index2 & 0xFF].index;
    s32 result;

    switch (kind) {
    case 1: {
        s16 *id;
        s32 value;
        u8 attackerLuck;
        u8 targetLuck;
        u8 rate;
        u8 resistRate;
        btlStartActionCommands_t *commands;
        btlCmd_t *command;

        for (id = btlAilmentSkillIds; (value = *id) != -1; id++) {
            if (value == btlActSkillId) {
                break;
            }
        }
        if (__builtin_expect(*id != -1, 1)) {
            result = 1;
            break;
        }
        attackerLuck = btlGetUnitLu(attacker);
        targetLuck = btlGetUnitLu(target);
        rate = skill[2];
        resistRate = btlGetResistDamageRate(btlGetResistLevel(0, index, index2, skill[0]));
        result = btlRollAilment(attackerLuck, targetLuck, rate, resistRate);
        if (__builtin_expect(result != 0, 1)) {
            return result;
        }
        if (btlGetResistLevel(0, index, index2, skill[0]) != 6) {
            return 0;
        }
        commands = &btlStartActionPtrD;
        commands->cmd->unit = index2;
        commands->cmd->type = 2;
        command = commands->cmd++;
        command->amount = 0;
        return result;
    }
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
        result = 1;
        break;
    default:
        return 0;
    }
    return result;
}

static inline void btlShouchikubaiRestoreHp(s8 target, s8 attacker, u8 *skill)
{
    btlPartyRec_t *unit = btlGetUnitRec(frmUnitWork->unit[(u8)target].index);
    s16 missing = unit->gameRec.hpMax - unit->gameRec.hp;
    s16 amount = -1;

    if (unit->gameRec.cmdMaskTableIndex != 1) {
        amount = missing > 0 ? missing : 0;
    }
    btlAddActResult(2, skill, attacker, target, 7, amount);
}

static inline void btlSetTargetMarkPosition(setDrawTPageWork_t *sprite, s32 baseX, s32 x, s32 y, const btlTargetMarkPair_t *offset)
{
    sprite->btlMenuDrawTargetMarkValueD = (x + baseX) + (u16)offset->x;
    sprite->btlMenuDrawTargetMarkValueE = y + (u16)offset->y;
}

static inline s32 btlActSetupNearPos(frmCmdArgs_t *calc, frmUnit_t **actor, s32 unit, s32 index, s32 target, s32 dist)
{
    *actor = &frmUnitWork->unit[index];
    calc->unit = unit;
    calc->targetIndex = target;
    calc->approachDist = dist;
    return frmCalcMoveNearPos(calc);
}
static inline void btlActMarkNearPos(frmUnit_t *actor, const s16 *xz)
{
    s16 z = xz[1];
    u16 x = xz[0];
    s32 width = actor->modelWidth;
    actor->enablePos[0] = x;
    actor->enablePos[1] = z;
    frmMarkEnableArea((s16)x, z, width);
}
static inline void btlActSetupNearVector(SVECTOR *vec, const s16 *gridX, const s16 *gridZ)
{
    s32 x = *gridX;
    s32 z = *gridZ;
    s32 scaledZ = z * 8;
    s32 scaledX = x * 8;

    vec->vx = scaledX;
    vec->vz = -scaledZ;
    vec->vy = 0;
}

static inline void btlGatherAlphaBlasterUnits(u8 *units, s32 count, s8 *out)
{
    if (__builtin_expect(count > 0, 0)) {
        u8 *id = units;
        u8 *end = units + count;
        do {
            frmUnit_t *unit = &frmUnitWork->unit[*id];
            if (btlGetUnitRec(unit->index) != (btlPartyRec_t *)1 &&
                (btlGetUnitStatus(unit->index)->flags & 8) && out != NULL) {
                *out++ = *id;
            }
        } while (++id != end);
        if (out == NULL) {
            return;
        }
    }
    *out = -1;
}
static inline void btlApplyAlphaBlaster(const s8 *id)
{
    s8 unitId;

    while ((unitId = *id) != -1) {
        frmUnit_t *unit = &frmUnitWork->unit[(u8)unitId];
        btlPartyRec_t *record = btlGetUnitRec(unit->index);
        btlUnitStatus_t *status = btlGetUnitStatus(unit->index);
        status->timer[3]--;
        btlSeqAddSetUnit(*id);
        btlSeqAddSetAilmentTurns(3, -1);
        if (status->timer[3] <= 0) {
            s32 hp;
            s16 damage;
            status->timer[3] = 8;
            hp = record->gameRec.hp;
            damage = hp >> 1;
            if (hp >= 2) {
                record->gameRec.hp = hp - damage;
                btlSeqAddMoveCameraProc(*id, 0x200);
                btlSeqCmdStartHpChangeProc(damage, 0);
                btlSeqAddWaitEffect(10);
                btlSeqAddWait(6);
                btlSeqAddHpSpRecover(-damage);
            }
            btlSeqAddSetAilmentTurns(3, 8);
        }
        ++id;
    }
}

static inline s32 btlCalcAilmentSkillAttack(u8 *skill, s8 attacker, s8 target)
{
    s32 resist = btlGetResistLevel(2, attacker, target, skill[0]);
    s32 effect = skill[1];
    u8 resistRange = resist - 11;
    s16 ailment;
    s16 type;

    effect &= ~0x80;
    ailment = effect - 1;
    type = resistRange < 2 ? 32 : 13;
    if (ailment != 1) {
        u32 flags = btlGetUnitStatus(frmUnitWork->unit[(u8)target].index)->flags;
        if (flags & 0x800)
            return 1;
        if (flags & 0x80000)
            return 1;
    }
    return btlAddActResult(2, skill, attacker, target, type, (s16)(1U << (ailment & 31)));
}

static inline s32 btlSumActiveEn(s8 *members, s32 count, s32 member)
{
    s32 totalEn = 0;

    if (count > 0) {
        u32 i = 0;
        do {
            frmUnit_t *units = frmUnitWork->unit;
            totalEn += btlGetUnitEn(units[(u8)member].index);
            ++members;
            if (++i == (u32)count)
                break;
            member = *members & 0xFF;
        } while (1);
    }
    return totalEn;
}

static inline s32 btlActSkillUsesNearApproach(s16 spell)
{
    return spell == 0xD2 || spell == 0xDA || spell == 0xDB || spell == 0xE3;
}
static inline void btlActSkillSyncUnitPositions(void)
{
    const char *index;

    for (index = btlActUnits; *index != -1; index++) {
        frmUnit_t *unit = &frmUnitWork->unit[(u8)*index];
        unit->drawPosition.pad = 0;
        unit->drawPosition.vz = -(unit->enableZ * 8);
        unit->drawPosition.vx = unit->enableX * 8;
        unit->drawPosition.vy = 0;
        unit->homePosition = unit->drawPosition;
    }
}

static inline s32 btlSkillMax(s32 a, s32 b)
{
    return a > b ? a : b;
}
static inline s32 btlSkillMin(s32 a, s32 b)
{
    return a < b ? a : b;
}

INCLUDE_ASM(btlInitMenuLayoutsProc);
INCLUDE_ASM(btlInitMenuLayouts);
INCLUDE_ASM(btlActOrderStartShake);
INCLUDE_ASM(btlUpdateActOrderShake);
INCLUDE_ASM(btlMenuApplyLayout);
INCLUDE_ASM(btlDrawActOrderIcon);
INCLUDE_ASM(btlSetCmdEnabledProc);

void btlSetCmdEnabled(s32 a1)
{
    btlCmdEnabled = a1;
}

s32 btlTextWorkLinkIndex(s32 a1)
{
    btlDrawActOrderIconWorkC_t *base = btlTextWorkBase;

    return btlLinkTextWork((u32 *)&base[a1]);
}

s32 btlTextWorkCloseIndex(s32 a1)
{
    btlDrawActOrderIconWorkC_t *base = btlTextWorkBase;

    return btlCloseTextWork((btlTargetNameList_t *)&base[a1]);
}

INCLUDE_DATA(btlDrawActOrderBufC);
INCLUDE_DATA(btlDrawActOrderBufD);

INCLUDE_ASM(btlTextWorkCloseIndexSet);
INCLUDE_DATA(btlMenuTargetMark);

INCLUDE_ASM(btlMenuSetTargetMark);

INCLUDE_DATA(lit_InitFuncIs089394fc_08c0007c);
INCLUDE_DATA(lit_InitFuncIs089394fc_08c0008c);
INCLUDE_DATA(btlMenuDrawTargetMarkInitB);

#ifdef NON_MATCHING
/* base-coordinate extension and phase shift schedule (2 words differ) */
void *btlMenuDrawTargetMark(void *buffer)
{
    typedef union {
        setDrawTPageWork_t sprite;
        u32 words[6];
    } SpritePacket;
    btlTargetMarkOffsets_t offset;
    btlTargetMarkOffsets_t amplitude;
    VECTOR position[4];
    SpritePacket *packet;
    s32 index;
    s32 frame;
    s32 target;
    s32 angle;

    __builtin_memcpy(position, btlMenuDrawTargetMarkInitB, sizeof(position));
    offset = lit_InitFuncIs089394fc_08c0008c;
    amplitude = lit_InitFuncIs089394fc_08c0007c;
    packet = buffer;
    frame = VSync(-1);
    target = btlMenuTargetMark;
    if ((u32)target == (u32)-1) {
        return buffer;
    }
    angle = (u32)frame << 7;
    for (index = 0; index < 4; ++index, ++packet) {
        s16 baseX = target * 58 + 44;
        s16 x, y;
        s32 sine;

        SetSprt(&packet->sprite);
        packet->sprite.btlMenuDrawTargetMarkValue = 0x80;
        packet->sprite.btlMenuDrawTargetMarkValueB = 0x80;
        packet->sprite.btlMenuDrawTargetMarkValueC = 0x80;
        x = position[index].vx;
        sine = rsinRaw(angle);
        y = position[index].vy;
        x += (sine * amplitude.pair[index].x) >> 12;
        sine = rsinRaw(angle);
        y += (sine * amplitude.pair[index].y) >> 12;
        btlSetTargetMarkPosition(&packet->sprite, baseX, x, y + 203, &offset.pair[index]);
    }
    SetDrawTPage(packet, 0, 1, 31);
    return (u8 *)packet + sizeof(u32[2]);
}
#else
INCLUDE_ASM(btlMenuDrawTargetMark);
#endif

INCLUDE_DATA(btlMemberTextWorkTable);
INCLUDE_DATA(btlActOrderStartShakeValueB);
INCLUDE_DATA(D_08C77E28);

void btlLinkMemberTextWorks(void)
{
    s32 count = 0;
    s32 remaining = 6;
    sysGameRec_t *member = fldLocation.btlMemberRecTable;
    s32 i;

    do {
        u32 flags = member->flags;
        --remaining;
        ++member;
        if (flags & 1)
            count += (flags >> 4) & 1;
    } while (remaining != 0);

    for (i = 0; i < count; ++i) {
        u32 index = btlMemberTextWorkTable[i];
        btlDrawActOrderIconWorkC_t *base = btlTextWorkBase;
        btlLinkTextWork((u32 *)&base[index]);
    }
}

INCLUDE_ASM(btlCloseMemberTextWorks);
INCLUDE_DATA(btlDrawActOrderUnitBuf);
INCLUDE_DATA(btlDrawActOrderUnitBufB);
INCLUDE_DATA(btlDrawActOrderUnitValueD);
INCLUDE_DATA(btlDrawActOrderUnitValueE);
INCLUDE_DATA(btlDrawActOrderUnitValueF);
INCLUDE_DATA(btlMenuLayoutIndex);
INCLUDE_DATA(btlMenuLayoutRects);
INCLUDE_DATA(btlDrawActOrderIconBuf);
INCLUDE_DATA(btlDrawActOrderValueB);
INCLUDE_DATA(btlCmdEnabled);

INCLUDE_ASM(btlDrawActOrderUnit);
INCLUDE_DATA(btlDrawActOrderBufE);
INCLUDE_DATA(btlMenuBlinkPhase);
INCLUDE_DATA(btlActOrderShake);
INCLUDE_DATA(btlDrawActOrderUnitBufC);

INCLUDE_ASM(btlDrawActOrder);
INCLUDE_DATA(btlMenuDrawTargetMarkValueB);
INCLUDE_DATA(lit_InitFuncIs0893a61c_08c000e4);
INCLUDE_DATA(btlInitWindowsInitB);
INCLUDE_DATA(lit_InitFuncIs0893a61c_08c00124);
INCLUDE_DATA(lit_InitFuncIs0893a61c_08c00134);
INCLUDE_DATA(lit_STTT_08c0013c);
INCLUDE_DATA(lit_STTT_08c00144);
INCLUDE_DATA(btlResultBannerStep);

INCLUDE_ASM(btlInitWindows);
INCLUDE_DATA(btlInitMenuLayoutsNopProcPtr);
INCLUDE_DATA(btlInitMenuLayoutsNopProcEnd);

INCLUDE_ASM(btlInitMenuLayoutsNopProc);

void btlInitMenuLayoutsNop(void)
{
}

void btlItemMenuBuildListPreNop(void)
{
}

void btlInitMenuLayoutsNopB(void)
{
}

void btlInitMenuLayoutsNopC(void)
{
}

void btlInitMenuLayoutsNopD(void)
{
}

INCLUDE_ASM(btlTextWorkTableInit);
INCLUDE_ASM(btlTextWorkTableInitProc);
INCLUDE_ASM(btlTextSetupTableProcId0);
INCLUDE_ASM(btlTextWorkTableSetPos);
INCLUDE_ASM(sysModeBattleProcD);
INCLUDE_DATA(btlTextSetupTable);

INCLUDE_ASM(btlShowTextWork);
INCLUDE_ASM(btlHideTextWork);
INCLUDE_ASM(btlTextSetupTableProcId1);
INCLUDE_ASM(btlTextSetupTableProcId2);
INCLUDE_DATA(btlMenuToggleTable);

INCLUDE_ASM(btlCloseMenuToggleTextProc);
INCLUDE_ASM(btlMenuToggleInitProc);

#ifdef NON_MATCHING
/* 11 of 12 words differ: error: needs u8 flags at btlMenuToggleWork_t+0x1c (inside pad_18[0xa]); draft omits the flags |= 4 line */
void btlMenuToggleSetRow(s32 a1)
{
    btlMenuToggleWork->value = 14 * a1 + 3;
}
#else
INCLUDE_ASM(btlMenuToggleSetRow);
#endif

void btlCloseMenuToggleText(void)
{
    btlCloseTextWork(btlMenuToggleWork);
}

INCLUDE_ASM(btlCloseMenuToggleTextProcB);
INCLUDE_DATA(btlItemMenuListCount);

INCLUDE_ASM(btlItemMenuBuildList);

void btlCloseMenuToggleSubText(void)
{
    btlCloseTextWork(btlMenuToggleSubWork);
}

INCLUDE_ASM(btlCloseMenuToggleSubTextSet);
INCLUDE_ASM(btlItemCheckMenuUsableGet);
INCLUDE_ASM(btlItemCheckMenuUsableSet);
INCLUDE_ASM(btlItemCheckMenuUsable);
INCLUDE_ASM(btlItemCheckHeld);
INCLUDE_ASM(btlItemCheckHeldProc);
INCLUDE_ASM(btlSetLayoutMemberTextProc);
INCLUDE_DATA(lit_SSym_08c16a0c);
INCLUDE_DATA(lit_SD_08c16a10);

#ifdef NON_MATCHING
/* entry register allocation and initial text call stack argument scheduling (24 aligned differences) */
void btlSetLayoutMemberText(btlMemberTextLayout_t *layout, s32 index, s32 value, s32 x, s32 y, s32 keep)
{
    btlTextWorkUpdateWorkF_t *text = &layout->name;
    btlTextWorkUpdateWorkF_t *valueText;
    if (!keep) {
        text = btlInitTextWorkSetB(0, 0, 0, NULL, x, y, 13, 128, 128, 128, 0, text);
    }
    layout->name.updateFlags |= 5;
    layout->name.text = btlGetMemberListName(btlMemberListNameIds[index]);
    if (value == -1) {
        memcpy(btlSetLayoutMemberTextPtrB->layoutMemberText[index], lit_SSym_08c16a0c, sizeof(lit_SSym_08c16a0c));
    } else {
        sprintf(btlSetLayoutMemberTextPtrB->layoutMemberText[index], lit_SD_08c16a10, value);
    }
    if (!keep) {
        btlInitTextWorkSetB(0, 0, 1, NULL, x, y, 1, 128, 128, 128, 0, text);
    }
    valueText = &layout->value;
    valueText->updateFlags |= 5;
    valueText->text = *(btlSetLayoutMemberTextPtrB->layoutMemberText + index);
}
#else
INCLUDE_ASM(btlSetLayoutMemberText);
#endif

INCLUDE_ASM(btlSetLayoutMemberTextProcB);
INCLUDE_ASM(btlPersonaViewDrawStatProc);
INCLUDE_ASM(btlPersonaViewDrawStat);
INCLUDE_ASM(btlResultLinkExpText);
INCLUDE_ASM(btlResultCloseExpText);
INCLUDE_ASM(btlSetLayoutMemberValues);
INCLUDE_ASM(btlSetLayoutMemberRow);

void btlItemCheckHeldNop(void)
{
}

INCLUDE_DATA(btlResultBannerRectTable);
INCLUDE_DATA(btlResultBannerSpeed);
INCLUDE_DATA(btlResultBannerPos);
INCLUDE_DATA(btlPersonaViewRectTable);
INCLUDE_DATA(btlItemTable);
INCLUDE_DATA(btlMemberListNameIds);
INCLUDE_DATA(D_08C77F71);
INCLUDE_DATA(btlResultBannerStartPosTable);
INCLUDE_DATA(btlResultBannerIndex);
INCLUDE_DATA(btlResultBannerWork);
INCLUDE_DATA(btlSeqCmdNextActFlagC);

INCLUDE_ASM(btlResultBannerStart);

void btlNextResultBannerStep(void)
{
    btlResultBannerStep++;
}

s32 btlGetResultBannerStep()
{
  return btlResultBannerStep;
}

INCLUDE_ASM(btlResultBannerUpdate);
INCLUDE_ASM(btlSetItemListLayout);
INCLUDE_ASM(btlSetLayoutMemberName);
INCLUDE_ASM(btlInitWindowsProc);
INCLUDE_DATA(btlResultBannerUpdateNopProcBuf);
INCLUDE_DATA(btlResultBannerUpdateNopProcBufB);
INCLUDE_DATA(lit_SSym_08c16a14);
INCLUDE_DATA(lit_SJp_08c16a18);
INCLUDE_DATA(lit_SJp_08c16a28);
INCLUDE_DATA(lit_SJp_08c16a3c);
INCLUDE_DATA(lit_SJp_08c16a50);
INCLUDE_DATA(lit_SJp_08c16a64);
INCLUDE_DATA(lit_SJp_08c16a78);
INCLUDE_DATA(lit_SSnap_08c16a8c);
INCLUDE_DATA(lit_SDmg_08c16aa0);

INCLUDE_ASM(btlResultBannerUpdateNopProc);

void btlResultBannerUpdateNop(void)
{
}

void btlFusionSetSkillMesPreNop(void)
{
}

void btlResultBannerUpdateNopB(void)
{
}

INCLUDE_DATA(lit_SJp_08c00150);
INCLUDE_DATA(btlResultBannerUpdateNopBProcValue);
INCLUDE_DATA(frmStartTable);

INCLUDE_ASM(btlResultBannerUpdateNopBProc);

void btlResultBannerUpdateNopC(void)
{
}

void btlResultBannerUpdateNopD(void)
{
}

void btlResultBannerUpdateNopE(void)
{
}

void btlResultBannerUpdateNopF(void)
{
}

void btlResultBannerUpdateNopG(void)
{
}

INCLUDE_ASM(btlInitWindowsProcB);

void btlLinkFusionMesText(void)
{
    btlLinkTextWork(btlFusionMesWork);
}

void btlCloseFusionMesText(void)
{
    btlCloseTextWork(btlFusionMesWork);
}

INCLUDE_ASM(btlFusionSetSkillMes);
INCLUDE_DATA(btlFusionShowListLinesBuf);

INCLUDE_ASM(btlFusionShowListLines);
INCLUDE_DATA(btlFusionListLayouts);

INCLUDE_ASM(btlFusionSetListLayout);
INCLUDE_ASM(btlTargetNameListInit);
INCLUDE_ASM(btlSetTargetNames);
INCLUDE_ASM(btlTargetNameListClose);
INCLUDE_ASM(btlGetCharMesName);
INCLUDE_ASM(btlGetUnitName);

char *btlGetMemberListName(s16 id) {
    return (char *)&btlMemberListTable + btlMemberListTable.offsets[id];
}

char *btlSetEscapeMesProc(s16 a1)
{
    return datGetName(22, a1);
}

char * btlGetResultMes(s16 id) {
    return (char *)btlResultMesTable + btlResultMesTable[id + 1];
}

char *btlGetMenuMesProc(s16 a1)
{
    return datGetName(23, a1);
}

char * btlGetMenuMes(s16 id) {
    return (char *)btlMenuMesTable + btlMenuMesTable[id + 1];
}

char *btlGetMesTextProc(s16 a1)
{
    return datGetName(24, a1);
}

INCLUDE_DATA(btlMesTextTable);
INCLUDE_DATA(btlMenuMesTable);
INCLUDE_DATA(btlResultMesTable);
INCLUDE_DATA(D_08C78868);
INCLUDE_DATA(btlCharMesNameTable);
INCLUDE_DATA(D_08C789C4);
INCLUDE_DATA(btlMemberListTable);

char * btlGetMesText(s16 id) {
    return (char *)btlMesTextTable + btlMesTextTable[id + 1];
}

char *btlGetBaseAttackAttrProc(s16 a1)
{
    return datGetName(25, a1);
}

s32 btlGetBaseAttackAttr(s16 index)
{
    return btlAttackAttrTable[index] >> 4;
}

s32 btlActCmdAttackGet(s16 a1)
{
    return btlAttackAttrTable[a1] & 0xF;
}

INCLUDE_ASM(btlCheckSkillHasEffect);
INCLUDE_ASM(btlActReviveUnitsGet);
INCLUDE_ASM(btlGetSkillApproachDist);
INCLUDE_ASM(btlCalcSkillTargetSide);
INCLUDE_ASM(btlGetSkillTargetClass);
INCLUDE_ASM(btlGetSkillTargetType);

s32 btlGetSkillTargetTypeRet2(void)
{
    return 2;
}

INCLUDE_ASM(btlGetEnemyAffinity);

s32 btlGetEnemyAffinityProc(s16 flags)
{
    return datGetEnemyRec(flags & 0x1FF)->affinity;
}

#ifdef NON_MATCHING
/* 1 of 8 words differ: retest */
s32 btlGetEnemyAffinityProcB(s16 flags)
{
    return datGetEnemyRec(flags & 0x1FF)->affinity;
}
#else
INCLUDE_ASM(btlGetEnemyAffinityProcB);
#endif

INCLUDE_DATA(btlAffinityTable);
INCLUDE_DATA(btlSeqCmdTable);
INCLUDE_DATA(btlSeqFirstCmds);
INCLUDE_DATA(btlSeqCmds);

s32 btlGetEnemyAffinityCalc(s16 a1, s16 a2)
{
    s32 n = (a2 & 0x1FF) - 1;

    return btlAffinityTable[4 * ((datCharTable[a1 & 0x1FF].compat[n >> 1] >> (4 * (n & 1))) & 0xF) + 3];
}

INCLUDE_ASM(btlGetPersonaCompatRateCalc);

s32 btlGetPersonaCompatRateGet(s16 a1, s16 a2)
{
    s32 slot = (a2 & 0x1FF) - 1;

    return btlAffinityTable[((datCharTable[a1 & 0x1FF].compat[slot >> 1] >> ((slot & 1) * 4)) & 0xF) * 4];
}

s32 btlGetPersonaCompatRate(s16 a1, s16 a2)
{
    s32 n = (a2 & 0x1FF) - 1;

    return btlAffinityTable[4 * ((datCharTable[a1 & 0x1FF].compat[n >> 1] >> (4 * (n & 1))) & 0xF) + 1];
}

s32 btlGetPersonaCompatRateCalcB(s16 a1, s16 a2)
{
    s32 n = (a2 & 0x1FF) - 1;

    return btlAffinityTable[4 * ((datCharTable[a1 & 0x1FF].compat[n >> 1] >> (4 * (n & 1))) & 0xF) + 2];
}

INCLUDE_ASM(btlSetFlag);
INCLUDE_ASM(btlClearFlag);
INCLUDE_ASM(btlCheckFlag);
INCLUDE_ASM(btlSetDigits);
INCLUDE_ASM(btlSetHexDigits);

void btlSetHexDigitsNop(void)
{
}

INCLUDE_ASM(btlWaitOneFrameArg0_0);
INCLUDE_ASM(btlSetActionList);
INCLUDE_ASM(btlActRunTurnGet);

s32 btlGetActInterrupt(void)
{
    return btlActInterrupt;
}

void btlClearActInterrupt(void)
{
    btlActInterrupt = 0;
}

INCLUDE_ASM(btlGetActiveUnit);
INCLUDE_ASM(btlSeqCmdTableSetId0);
INCLUDE_DATA(btlSeqCmdNextActValueB);
INCLUDE_DATA(btlSeqCmdNextActFlagD);

INCLUDE_ASM(btlSeqCmd_NextAct);
INCLUDE_ASM(btlSeqCmdTableWaitId3);
INCLUDE_ASM(btlSeqCmdTableProcId4);
INCLUDE_ASM(btlSeqCmd_WaitGaugeTasks);
INCLUDE_ASM(btlSeqCmd_SetPhase);
INCLUDE_ASM(btlSeqCmdTableSetId7);
INCLUDE_ASM(btlSeqCmd_SetUnit);
INCLUDE_ASM(btlSeqCmd_SetUnitLinked);
INCLUDE_ASM(btlSeqCmd_ResetUnitAnim);
INCLUDE_ASM(btlSeqCmd_SetUnitAnim);
INCLUDE_ASM(btlSeqCmdTableProcId17);
INCLUDE_ASM(btlSeqCmd_Skill);
INCLUDE_ASM(btlSeqCmdTableProcId23);

s32 btlSeqCmd_Ret1Id24(void)
{
    return 1;
}

INCLUDE_ASM(btlSeqCmdTableProcId25);
INCLUDE_ASM(btlSeqCmd_ReviveUnit);
INCLUDE_ASM(btlSeqCmd_SetUnitDir);
INCLUDE_ASM(btlSeqCmdTableProcId39);
INCLUDE_ASM(btlSeqCmd_SelectQuoteUnit);
INCLUDE_ASM(btlSeqCmdSelectQuoteUnitProc);
INCLUDE_ASM(btlSeqCmdCheckEffectSkipProc);

s32 btlSeqCmd_CheckEffectSkip(void)
{
    btlCheckEffectSkip();
    return 1;
}

s32 btlSeqCmd_Ret1Id35(void)
{
    return 1;
}

INCLUDE_ASM(btlSeqCmdTableSetId45);
INCLUDE_ASM(btlSeqCmd_AddItem);
INCLUDE_ASM(btlSeqCmd_SetUnitPos);
INCLUDE_ASM(btlSeqCmd_FusionEnd);
INCLUDE_ASM(btlEndHalveMoney);
INCLUDE_ASM(btlSeqCmd_ApplyAilment);
INCLUDE_ASM(btlSeqCmd_ClearAilment);
INCLUDE_ASM(btlSeqCmd_SetAilmentTurns);
INCLUDE_ASM(btlSeqCmdTableProcId57);
INCLUDE_ASM(btlSeqCmd_Wait);
INCLUDE_ASM(btlSeqCmd_MoveCamera);
INCLUDE_ASM(btlSeqCmdTableProcId61);
INCLUDE_ASM(btlSeqCmd_WaitEffect);

void btlSeqCmd_WaitEffectNop(void)
{
}

INCLUDE_ASM(btlSeqCmd_LoadUnitVoice);
INCLUDE_ASM(btlSeqCmd_LoadSkillEffect);
INCLUDE_ASM(btlSeqCmdTableInitId69);
INCLUDE_ASM(btlSeqCmdTableProcId70);
INCLUDE_ASM(btlActRunTurnSet);
INCLUDE_ASM(btlActRunTurnSetB);
INCLUDE_ASM(btlActRunTurnGetB);
INCLUDE_ASM(btlUpdateSeqSet);
INCLUDE_ASM(btlActRunTurnGetC);
INCLUDE_ASM(btlSeqCmd_SetEnemyHighlight);

#ifdef NON_MATCHING
/* 11 of 20 words differ: 11 reg-only: btlSeqAdd* family; retail btlUnitWork in a1, cur in a0, addu start,valueC swapped. Tried work local, decl order: no change */
void btlSeqCmdSetEnemyHighlightProc(void)
{
    btlActRecoverHpSpWork_t *cur;
    btlActRecoverHpSpWork_t *start;
    btlUnitWork_t *work;

    work = btlUnitWork;
    cur = work->work8E8B104P14;
    start = work->work8E8B104P14D;
    if ((s32)&cur->index >= (s32)start + work->valueC) {
        work->valueD = (s32)cur;
        cur = start;
        work->work8E8B104P14 = start;
    }
    cur->seqCmdTableIndex = 66;
    cur->seqValue = 0;
    btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 2);
}
#else
INCLUDE_ASM(btlSeqCmdSetEnemyHighlightProc);
#endif

INCLUDE_ASM(btlActRunTurnProc);

#ifdef NON_MATCHING
/* 19 of 20 words differ: nonmatch: base reg a3 vs v0, 10 register-only; sign of btlUnitWork alloc */
btlActRecoverHpSpWork_t *btlActRunTurnProcB(void)
{
  btlUnitWork_t *v0;
  btlActRecoverHpSpWork_t *work8E8B104P14;
  btlActRecoverHpSpWork_t *work8E8B104P14D;
  btlActRecoverHpSpWork_t *result;

  v0 = btlUnitWork;
  work8E8B104P14 = btlUnitWork->work8E8B104P14;
  work8E8B104P14D = btlUnitWork->work8E8B104P14D;
  if ( (s32)&work8E8B104P14->index >= (s32)work8E8B104P14D + btlUnitWork->valueC )
  {
    btlUnitWork->valueD = work8E8B104P14;
    work8E8B104P14 = work8E8B104P14D;
    v0->work8E8B104P14 = work8E8B104P14D;
  }
  *(u16 *)&work8E8B104P14->seqCmdTableIndex = 1;
  result = (btlActRecoverHpSpWork_t *)&btlUnitWork->work8E8B104P14->index;
  btlUnitWork->work8E8B104P14 = result;
  return result;
}
#else
INCLUDE_ASM(btlActRunTurnProcB);
#endif

void btlActPlayEffectProc(s32 a1)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->index >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqCmdTableIndex = 3;
  p->seqValue = 0;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 2);
}

void btlActCmdSkillProcB(void)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->index >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqCmdTableIndex = 4;
  p->seqValue = 0;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 2);
}

void btlActCmdSkillProcC(void)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->index >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqCmdTableIndex = 2;
  p->seqValue = 0;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 2);
}

void btlSeqAddWaitGaugeTasks(void)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->index >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqCmdTableIndex = 5;
  p->seqValue = 0;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 2);
}

#ifdef NON_MATCHING
/* 18 of 22 words differ: char arg seb before sb; retail reloads btlUnitWork at end */
btlActRecoverHpSpWork_t *btlSeqAddSetPhase(char a1)
{
    btlUnitWork_t *unit;
    btlActRecoverHpSpWork_t *work;
    btlActRecoverHpSpWork_t *workD;

    unit = btlUnitWork;
    work = unit->work8E8B104P14;
    workD = unit->work8E8B104P14D;
    if ((s32)&work->mode >= (s32)workD + unit->valueC) {
        unit->valueD = work;
        work = workD;
        unit->work8E8B104P14 = workD;
    }
    work->index = a1;
    work->seqCmdTableIndex = 6;
    work->seqValue = 1;
    work = (btlActRecoverHpSpWork_t *)&unit->work8E8B104P14->mode;
    unit->work8E8B104P14 = work;
    return work;
}
#else
INCLUDE_ASM(btlSeqAddSetPhase);
#endif

#ifdef NON_MATCHING
/* 9 of 23 words differ: 9 of 23 words; store order and reg differ */
void btlActRunTurnProcC(char a1)
{
    btlUnitWork_t *unit;
    btlActRecoverHpSpWork_t *work;
    btlActRecoverHpSpWork_t *workD;

    unit = btlUnitWork;
    work = unit->work8E8B104P14;
    workD = unit->work8E8B104P14D;
    if ((s32)&work->mode >= (s32)workD + unit->valueC) {
        unit->valueD = work;
        work = workD;
        unit->work8E8B104P14 = workD;
    }
    work->index = a1;
    work->seqCmdTableIndex = 7;
    work->seqValue = 1;
    btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 3);
}
#else
INCLUDE_ASM(btlActRunTurnProcC);
#endif

#ifdef NON_MATCHING
/* Register allocation and scheduling differ. */
btlActRecoverHpSpWork_t *btlSeqAddSetUnit(u8 a1)
{
    btlUnitWork_t *unit;
    btlActRecoverHpSpWork_t *work;
    btlActRecoverHpSpWork_t *workD;

    unit = btlUnitWork;
    work = unit->work8E8B104P14;
    workD = unit->work8E8B104P14D;
    if ((s32)&work->mode >= (s32)workD + unit->valueC) {
        unit->valueD = work;
        work = workD;
        unit->work8E8B104P14 = workD;
    }
    work->index = a1;
    work->seqCmdTableIndex = 8;
    work->seqValue = 1;
    work = (btlActRecoverHpSpWork_t *)&unit->work8E8B104P14->mode;
    unit->work8E8B104P14 = work;
    return work;
}
#else
INCLUDE_ASM(btlSeqAddSetUnit);
#endif

void btlSeqAddSetUnitLinked(u8 index)
{
    btlActRecoverHpSpWork_t *p;

    p = btlUnitWork->work8E8B104P14;
    if ((s32)&p->mode >= (s32)((u8 *)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)) {
        btlUnitWork->valueD = p;
        p = btlUnitWork->work8E8B104P14D;
        btlUnitWork->work8E8B104P14 = p;
    }
    p->seqCmdTableIndex = 9;
    p->seqValue = 1;
    p->index = index;
    btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)&btlUnitWork->work8E8B104P14->mode;
}

void btlSeqAddResetUnitAnim(void)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->index >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqCmdTableIndex = 10;
  p->seqValue = 0;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 2);
}

btlActRecoverHpSpWork_t *btlSeqAddSetUnitAnim(signed char anim)
{
    btlActRecoverHpSpWork_t *p = btlUnitWork->work8E8B104P14;
    btlActRecoverHpSpWork_t *next;

    if ((s32)&p->mode >= (s32)((u8 *)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)) {
        btlUnitWork->valueD = p;
        p = btlUnitWork->work8E8B104P14D;
        btlUnitWork->work8E8B104P14 = p;
    }
    p->seqCmdTableIndex = 11;
    p->seqValue = 1;
    p->index = anim;
    next = (btlActRecoverHpSpWork_t *)&btlUnitWork->work8E8B104P14->mode;
    btlUnitWork->work8E8B104P14 = next;
    return next;
}

void btlActCmdSkillProcD(void)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->index >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqCmdTableIndex = 13;
  p->seqValue = 0;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 2);
}

void btlActCmdAttackProc(char a1)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->mode >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqCmdTableIndex = 15;
  p->seqValue = 1;
  p->index = a1;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 3);
}

void btlSeqAddStartEffect(s16 a1)
{
    btlUnitWork_t *unit;
    btlActRecoverHpSpWork_t *work;
    btlActRecoverHpSpWork_t *workD;

    unit = btlUnitWork;
    work = unit->work8E8B104P14;
    if ((s32)&work->skillId >= (s32)((u8 *)unit->work8E8B104P14D + unit->valueC)) {
        workD = unit->work8E8B104P14D;
        unit->valueD = work;
        work = workD;
        unit->work8E8B104P14 = workD;
    }
    work->seqCmdTableIndex = 20;
    work->index = a1;
    work->seqValue = 3;
    work->mode = a1 >> 8;
    work->count = 0;
    btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)&btlUnitWork->work8E8B104P14->skillId;
}

INCLUDE_ASM(btlActStartSkillProc);
INCLUDE_ASM(btlActReviveUnitsProc);

#ifdef NON_MATCHING
/* 8 of 25 words differ: store order and reg alloc differ from retail; 8 of 25 words */
void btlSeqAddStartEffectProc(char a1, char a2)
{
    btlUnitWork_t *unit;
    btlActRecoverHpSpWork_t *work;
    btlActRecoverHpSpWork_t *workD;

    unit = btlUnitWork;
    work = unit->work8E8B104P14;
    workD = unit->work8E8B104P14D;
    if ((s32)&work->count >= (s32)workD + unit->valueC) {
        unit->valueD = work;
        work = workD;
        unit->work8E8B104P14 = workD;
    }
    work->mode = a2;
    work->seqCmdTableIndex = 16;
    work->seqValue = 2;
    work->index = a1;
    btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 4);
}
#else
INCLUDE_ASM(btlSeqAddStartEffectProc);
#endif

void btlSeqAddStartEffectProcB(char a1)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->mode >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqCmdTableIndex = 17;
  p->seqValue = 1;
  p->index = a1;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 3);
}

INCLUDE_ASM(btlSeqAddReviveUnitUpdate);

void btlActCmdDefendProc(void)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->index >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqCmdTableIndex = 25;
  p->seqValue = 0;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 2);
}

INCLUDE_ASM(btlActAddAttackSeqProc);
INCLUDE_ASM(btlSeqAddReviveUnitProc);

void btlSeqAddReviveUnitProcB(s32 index)
{
    btlActRecoverHpSpWork_t *p = btlUnitWork->work8E8B104P14;

    if ((s32)&p->mode >= (s32)((u8 *)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)) {
        btlUnitWork->valueD = p;
        p = btlUnitWork->work8E8B104P14D;
        btlUnitWork->work8E8B104P14 = p;
    }
    p->seqCmdTableIndex = 28;
    p->seqValue = 1;
    p->index = index;
    btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)&btlUnitWork->work8E8B104P14->mode;
}

void btlSeqAddReviveUnit(s32 a1)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->mode >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqCmdTableIndex = 29;
  p->seqValue = 1;
  p->index = a1;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 3);
}

void btlSeqAddRemoveUnit(void)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->index >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqCmdTableIndex = 30;
  p->seqValue = 0;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 2);
}

INCLUDE_ASM(btlSeqAddSetUnitDir);

void btlSeqAddWaitUnitSignal(void)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->index >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqCmdTableIndex = 32;
  p->seqValue = 0;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 2);
}

void btlSeqAddWaitUnitAnimEnd(void)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->index >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqCmdTableIndex = 37;
  p->seqValue = 0;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 2);
}

#ifdef NON_MATCHING
/* 8 of 25 words differ: store order and reg alloc differ; 8 of 25 words */
void btlSeqAddAddPersonaRankExp(s16 a1)
{
    btlUnitWork_t *unit;
    btlActRecoverHpSpWork_t *work;
    btlActRecoverHpSpWork_t *workD;

    unit = btlUnitWork;
    work = unit->work8E8B104P14;
    workD = unit->work8E8B104P14D;
    if ((s32)&work->count >= (s32)workD + unit->valueC) {
        unit->valueD = work;
        work = workD;
        unit->work8E8B104P14 = workD;
    }
    work->mode = (u8)(a1 >> 8);
    work->seqCmdTableIndex = 38;
    work->seqValue = 2;
    work->index = a1;
    btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 4);
}
#else
INCLUDE_ASM(btlSeqAddAddPersonaRankExp);
#endif

btlActRecoverHpSpWork_t *btlSeqAddSelectQuoteUnitProc(u8 a1)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->mode >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqCmdTableIndex = 39;
  p->seqValue = 1;
  p->index = a1;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)&btlUnitWork->work8E8B104P14->mode;
  return btlUnitWork->work8E8B104P14;
}

INCLUDE_ASM(btlSeqAddSelectQuoteUnit);
INCLUDE_ASM(btlActCmdSkillProcE);
INCLUDE_ASM(btlSeqAddCheckEffectSkip);

void btlSeqAddCheckEffectSkipProc(void)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->index >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqCmdTableIndex = 35;
  p->seqValue = 0;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 2);
}

#ifdef NON_MATCHING
/* 37 of 25 words differ: nonmatch: 37 vs 25 words, prologue spills; s16 a1 seh ok */
void btlActCmdSkillProcF(s16 a1)
{
  btlUnitWork_t *v1;
  btlActRecoverHpSpWork_t *work8E8B104P14;
  btlActRecoverHpSpWork_t *work8E8B104P14D;

  v1 = btlUnitWork;
  work8E8B104P14 = btlUnitWork->work8E8B104P14;
  work8E8B104P14D = btlUnitWork->work8E8B104P14D;
  if ( (s32)&work8E8B104P14->count >= (s32)work8E8B104P14D + btlUnitWork->valueC )
  {
    btlUnitWork->valueD = work8E8B104P14;
    work8E8B104P14 = work8E8B104P14D;
    v1->work8E8B104P14 = work8E8B104P14D;
  }
  work8E8B104P14->mode = HIBYTE(a1);
  work8E8B104P14->seqCmdTableIndex = 69;
  work8E8B104P14->seqValue = 2;
  work8E8B104P14->index = a1;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 4);
}
#else
INCLUDE_ASM(btlActCmdSkillProcF);
#endif

INCLUDE_ASM(btlActCmdSkillProcG);

void btlSeqAddAddItemProc(u8 a1)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->mode >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqCmdTableIndex = 45;
  p->seqValue = 1;
  p->index = a1;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)&btlUnitWork->work8E8B104P14->mode;
}

#ifdef NON_MATCHING
/* 8 of 26 words differ: gap closed; 8 off: addu valueC/start operand order (family-wide) and retail loads D_08C7932F before the mode store; local temp hoists it to entry */
u8 *btlSeqAddAddItemProcB(s16 a1)
{
    btlUnitWork_t *work = btlUnitWork;
    btlActRecoverHpSpWork_t *cur = work->work8E8B104P14;
    btlActRecoverHpSpWork_t *start = work->work8E8B104P14D;

    if ((s32)&cur->count >= (s32)start + work->valueC) {
        work->valueD = (s32)cur;
        cur = start;
        work->work8E8B104P14 = start;
    }
    cur->mode = a1 >> 8;
    cur->seqCmdTableIndex = D_08C7932F;
    cur->seqValue = 2;
    cur->index = a1;
    work = btlUnitWork;
    work->work8E8B104P14 = (btlActRecoverHpSpWork_t *)&work->work8E8B104P14->count;
    return &work->work8E8B104P14->seqCmdTableIndex;
}
#else
INCLUDE_ASM(btlSeqAddAddItemProcB);
#endif

INCLUDE_ASM(btlSeqAddAddItemProcC);
INCLUDE_ASM(btlSeqAddAddItem);

static inline void btlSeqAddSetUnitPosImpl(s8 index, s8 mode)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->count >= (s32)((u8 *)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC))
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqCmdTableIndex = 48;
  p->seqValue = 2;
  p->index = index;
  p->mode = mode;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)&btlUnitWork->work8E8B104P14->count;
}

void btlSeqAddSetUnitPos(s32 x, s32 z)
{
    btlSeqAddSetUnitPosImpl(x, z);
}

void btlSeqAddSetStatMod(char a1, char a2)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->count >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqCmdTableIndex = 49;
  p->seqValue = 2;
  p->index = a1;
  p->mode = a2;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 4);
}

void btlSeqAddFusionEnd(s16 a1)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->count >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqCmdTableIndex = 50;
  p->seqValue = 2;
  p->index = a1;
  p->mode = (u8)(a1 >> 8);
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 4);
}

INCLUDE_ASM(btlSeqAddSetUnitState);

void btlSeqAddSetFusionSpell(s16 queue)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->count >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqCmdTableIndex = 52;
  p->seqValue = 2;
  p->index = queue;
  p->mode = queue >> 8;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 4);
}

void btlSeqAddHalveMoney(s32 a1)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->mode >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqCmdTableIndex = 53;
  p->seqValue = 1;
  p->index = a1;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 3);
}

#ifdef NON_MATCHING
/* 23 of 24 words differ: char args: ours seb at entry, retail seb only on store path; try u8 (needs header change) */
void btlSeqAddApplyAilment(char a1, char a2)
{
    btlUnitWork_t *unit;
    btlActRecoverHpSpWork_t *work;
    btlActRecoverHpSpWork_t *workD;

    unit = btlUnitWork;
    work = unit->work8E8B104P14;
    workD = unit->work8E8B104P14D;
    if ((s32)&work->count >= (s32)workD + unit->valueC) {
        unit->valueD = work;
        work = workD;
        unit->work8E8B104P14 = workD;
    }
    work->mode = a1;
    work->seqCmdTableIndex = 54;
    work->seqValue = 2;
    work->index = a2;
    btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 4);
}
#else
INCLUDE_ASM(btlSeqAddApplyAilment);
#endif

#ifdef NON_MATCHING
/* 23 of 24 words differ: nonmatch: signed char args, result ptr built from count member */
u8 *btlSeqAddClearAilment(signed char a1, signed char a2)
{
  btlUnitWork_t *v2;
  btlActRecoverHpSpWork_t *work8E8B104P14;
  btlActRecoverHpSpWork_t *work8E8B104P14D;
  u8 *result;

  v2 = btlUnitWork;
  work8E8B104P14 = btlUnitWork->work8E8B104P14;
  work8E8B104P14D = btlUnitWork->work8E8B104P14D;
  if ( (s32)&work8E8B104P14->count >= (s32)work8E8B104P14D + btlUnitWork->valueC )
  {
    btlUnitWork->valueD = work8E8B104P14;
    work8E8B104P14 = work8E8B104P14D;
    v2->work8E8B104P14 = work8E8B104P14D;
  }
  work8E8B104P14->mode = a1;
  work8E8B104P14->seqCmdTableIndex = 55;
  work8E8B104P14->seqValue = 2;
  work8E8B104P14->index = a2;
  result = &btlUnitWork->work8E8B104P14->count;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)result;
  return result;
}
#else
INCLUDE_ASM(btlSeqAddClearAilment);
#endif

INCLUDE_ASM(btlSeqAddSetAilmentTurns);
INCLUDE_ASM(btlActCmdSkillProcH);
INCLUDE_ASM(btlSeqAddSetUnitCmd);
INCLUDE_ASM(btlSeqAddWait);
INCLUDE_ASM(btlSeqAddMoveCamera);
INCLUDE_ASM(btlSeqAddMoveCameraProc);
INCLUDE_ASM(btlSeqAddMoveCameraProcB);
INCLUDE_ASM(btlActAddPersonaExpProc);
INCLUDE_ASM(btlSeqAddFusionCutInProc);
INCLUDE_ASM(btlSeqAddFusionCutIn);
INCLUDE_ASM(btlSeqAddWaitEffect);
INCLUDE_ASM(btlSeqAddLoadUnitVoice);
INCLUDE_ASM(btlSeqAddLoadSkillEffect);
INCLUDE_ASM(btlSeqAddSetEnemyHighlight);

void btlActCmdSkillProcI(void)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->index >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqCmdTableIndex = 14;
  p->seqValue = 0;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 2);
}

void btlActCmdSkillProcJ(void)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->index >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqCmdTableIndex = 12;
  p->seqValue = 0;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 2);
}

INCLUDE_ASM(btlSeqClear);
INCLUDE_ASM(btlSeqCmdTableProcId22);

INCLUDE_DATA(btlSeqBuf);
INCLUDE_DATA(btlSeqCmdTableRunId16Buf);
INCLUDE_DATA(btlSeqEffectTimer);

#ifdef NON_MATCHING
/* Immediate-effect dispatch temporary registers and argument setup order (6 words differ) */
s32 btlSeqCmdTableRunId16(void)
{
    btlVoiceLoadFuncsWork_t work;
    frmUnitWork_t *form = frmUnitWork;
    btlUnitWork_t *battle = btlUnitWork;
    btlActRecoverHpSpWork_t *cmd = battle->work8E8B104P14C;
    frmUnit_t *units = form->unit;
    s32 index = cmd->index;
    s32 mode = cmd->mode;
    frmUnit_t *target = &units[index];
    btlPartyRec_t *rec;
    s32 flags;
    s32 noTarget = -1;
    s16 immediateMode = 1;

    btlGetUnitRec(target->index);
    work.fusionUnits = btlUnitWork->index;
    work.targetIndex = cmd->index;
    work.effectFrame = noTarget;
    rec = btlGetUnitRec(target->index);
    if ((target->unitsFlags & 0x1E) == 2) {
        flags = btlSeqCmdTableRunId16Buf[rec->gameRec.id];
    } else {
        s16 *entry;
        s32 i;

        for (i = 0, entry = btlSeqCmdTableRunId16Value; *entry != -1; ++entry, ++i) {
            if (rec->gameRec.id == *entry) {
                flags = btlSeqBuf[i];
                goto dispatch;
            }
        }
        flags = 0;
    }
dispatch:
    work.effectFlags = flags;
    if (btlCheckEffectSkip() == immediateMode)
        goto immediate;

    switch (mode) {
    case 1:
        sysCheckPartyLeaderProcE(&work);
        break;
    case 0:
immediate:
        work.targetIndex = noTarget;
        work.effectMode = immediateMode;
        sysCheckPartyLeaderProcJ(&work);
        break;
    case 2:
        sysCheckPartyLeaderProcG(&work);
        break;
    }
    if ((frmUnitWork->unit[work.fusionUnits].unitsFlags & 0x1E) == 2)
        btlCheckEffectSkipPreNop();
    return 1;
}
#else
INCLUDE_ASM(btlSeqCmdTableRunId16);
#endif

void btlSeqAddPlayEffect(s16 a1)
{
    btlUnitWork_t *unit;
    btlActRecoverHpSpWork_t *work;
    btlActRecoverHpSpWork_t *workD;

    unit = btlUnitWork;
    work = unit->work8E8B104P14;
    if ((s32)&work->skillId >= (s32)((u8 *)unit->work8E8B104P14D + unit->valueC)) {
        workD = unit->work8E8B104P14D;
        unit->valueD = work;
        work = workD;
        unit->work8E8B104P14 = workD;
    }
    work->seqCmdTableIndex = 21;
    work->index = a1;
    work->seqValue = 3;
    work->mode = a1 >> 8;
    work->count = 0;
    btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)&btlUnitWork->work8E8B104P14->skillId;
}

#ifdef NON_MATCHING
/* 2 of 26 words differ: 2 off: only sb zero,4 and sb a0,2 swapped at the end. Source value, mode, count, index, cmd gives cmd, value, mode, index, count; retail order in source rotates (index first). Tried count first/last, index before count */
void btlSeqAddSkill(s16 a1)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->skillId >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqValue = 3;
  p->mode = (u8)(a1 >> 8);
  p->count = 0;
  p->index = a1;
  p->seqCmdTableIndex = 19;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 5);
}
#else
INCLUDE_ASM(btlSeqAddSkill);
#endif

INCLUDE_ASM(btlSeqAddHpSpRecoverProc);

#ifdef NON_MATCHING
/* 3 aligned diffs: command byte and field-store scheduling */
void btlSeqAddHpSpRecover(s16 amount)
{
    btlActRecoverHpSpWork_t *work = btlUnitWork->work8E8B104P14;
    s32 mode = amount >> 8;

    if ((s32)&work->count >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC) {
        btlUnitWork->valueD = work;
        work = btlUnitWork->work8E8B104P14D;
        btlUnitWork->work8E8B104P14 = work;
    }
    work->mode = mode;
    work->seqCmdTableIndex = btlActRecoverHpSpFlag;
    work->seqValue = 2;
    work->index = amount;
    btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)&btlUnitWork->work8E8B104P14->count;
}
#else
INCLUDE_ASM(btlSeqAddHpSpRecover);
#endif

#ifdef NON_MATCHING
/* 6 of 26 words differ: 6 off: store order around the u8 global load. Retail: load at the join, then mode, cmd, value, index. cmd first in source (rotation idiom) hoists the load above the if (18 off); retail order puts the mode store before the load (7); value, cmd, index, mode: 6 */
void btlActRunSkillProc(s16 a1)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->count >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqValue = 2;
  p->seqCmdTableIndex = btlActRunSkillProcValue;
  p->index = a1;
  p->mode = (u8)(a1 >> 8);
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 4);
}
#else
INCLUDE_ASM(btlActRunSkillProc);
#endif

INCLUDE_ASM(btlSeqAddHpSpCost);
INCLUDE_ASM(btlSeqCmdTableProcId36);
INCLUDE_ASM(btlSeqCmdStartHpChangeProc);

u8 *btlSeqCmdStartHpChangeProcB(s16 a1)
{
    btlUnitWork_t *unit;
    btlActRecoverHpSpWork_t *work;
    btlActRecoverHpSpWork_t *workD;
    u8 *result;

    unit = btlUnitWork;
    work = unit->work8E8B104P14;
    if ((s32)&work->seqBuf >= (s32)((u8 *)unit->work8E8B104P14D + unit->valueC)) {
        workD = unit->work8E8B104P14D;
        unit->valueD = work;
        work = workD;
        unit->work8E8B104P14 = workD;
    }
    work->seqCmdTableIndex = 63;
    work->index = a1;
    work->seqValue = 4;
    work->mode = (u8)(a1 >> 8);
    work->count = 1;
    work->skillId = 0;
    result = &btlUnitWork->work8E8B104P14->seqBuf;
    btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)result;
    return result;
}

u8 *btlSeqCmdStartHpChangeProcC(s16 a1)
{
    btlUnitWork_t *unit;
    btlActRecoverHpSpWork_t *work;
    btlActRecoverHpSpWork_t *workD;
    u8 *result;

    unit = btlUnitWork;
    work = unit->work8E8B104P14;
    if ((s32)&work->seqBuf >= (s32)((u8 *)unit->work8E8B104P14D + unit->valueC)) {
        workD = unit->work8E8B104P14D;
        unit->valueD = work;
        work = workD;
        unit->work8E8B104P14 = workD;
    }
    work->seqCmdTableIndex = 63;
    work->index = a1;
    work->seqValue = 4;
    work->mode = a1 >> 8;
    work->count = 2;
    work->skillId = 0;
    result = &btlUnitWork->work8E8B104P14->seqBuf;
    btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)result;
    return result;
}

#ifdef NON_MATCHING
/* 2 of 28 words differ: 2 off: only sb zero,5 and sb a0,2 swapped at the end, the btlSeqAddSkill problem (zero store and index); source value, mode, count, skillId, index, cmd */
void btlSeqCmdStartHpChangeProcD(s16 a1)
{
  btlActRecoverHpSpWork_t *p;

  p = btlUnitWork->work8E8B104P14;
  if ((s32)&p->seqBuf >= (s32)btlUnitWork->work8E8B104P14D + btlUnitWork->valueC)
  {
    btlUnitWork->valueD = p;
    p = btlUnitWork->work8E8B104P14D;
    btlUnitWork->work8E8B104P14 = p;
  }
  p->seqValue = 4;
  p->mode = (u8)(a1 >> 8);
  p->count = 1;
  p->skillId = 0;
  p->index = a1;
  p->seqCmdTableIndex = 63;
  btlUnitWork->work8E8B104P14 = (btlActRecoverHpSpWork_t *)((char *)btlUnitWork->work8E8B104P14 + 6);
}
#else
INCLUDE_ASM(btlSeqCmdStartHpChangeProcD);
#endif

s32 btlSeqCmd_StartHpChange(void)
{
    btlActRecoverHpSpWork_t *p;
    s16 hp;

    p = btlUnitWork->work8E8B104P14C;
    hp = (p->mode << 8) | p->index;
    frmStartHpChange(btlUnitWork->index, hp);
    if ((frmUnitWork->unit[(u8)btlUnitWork->index].unitsFlags & 0x1E) == 2 && hp > 0) {
        btlDrawAllocPrimNopC(hp);
    }
    return 1;
}

s32 btlSeqCmd_AddHpMax(void)
{
    frmUnit_t *unit;
    s16 value;
    btlPartyRec_t *rec;

    unit = &frmUnitWork->unit[(u8)btlUnitWork->index];
    value = (btlUnitWork->work8E8B104P14C->mode << 8) | btlUnitWork->work8E8B104P14C->index;
    rec = btlGetUnitRec(unit->index);
    btlGetUnitStatus(unit->index);
    unit->hpMax += value;
    rec->hpMax += value;
    return 1;
}

INCLUDE_ASM(btlSeqCmdTableProcId2);

s32 btlSeqCmd_Ret1Id12(void)
{
    return 1;
}

INCLUDE_ASM(btlSeqCmd_PlayVoiceLoad);
INCLUDE_DATA(btlSeqCmdEffectColorTable);
INCLUDE_DATA(btlSeqStartEffectColor);
INCLUDE_DATA(btlActRecoverHpSpFlag);
INCLUDE_DATA(btlActRunSkillProcValue);
INCLUDE_DATA(btlActFlag);
INCLUDE_DATA(D_08C7932F);
INCLUDE_DATA(btlSeqCmdTableRunId16Value);
INCLUDE_DATA(btlSeqCmdEffectIdList);
INCLUDE_DATA(btlSeqCmdCount);
INCLUDE_DATA(btlActInterrupt);
INCLUDE_DATA(btlSeqClearUnread);
INCLUDE_DATA(btlSeqCmdBuf);
INCLUDE_DATA(D_08CF6921);
INCLUDE_DATA(btlSeqEffectId);
INCLUDE_DATA(btlSeqCmdFusionActionFlagB);
INCLUDE_DATA(btlVoicePlayedFlag);
INCLUDE_DATA(btlActionBuf);
INCLUDE_DATA(D_08CF6935);

INCLUDE_ASM(btlSeqCmd_StartEffect);
INCLUDE_ASM(btlSeqCmd_PlayEffect);

INCLUDE_DATA(btlSeqCmdTableProcId26Buf);

s32 btlSeqCmdTableProcId26(void)
{
    btlVoiceLoadFuncsWork_t work;
    btlActRecoverHpSpWork_t *cmd = btlUnitWork->work8E8B104P14C;
    frmUnit_t *target = &frmUnitWork->unit[cmd->index];
    frmUnit_t *actor;
    btlPartyRec_t *rec;
    s32 flags;
    s32 direction;
    s32 mode;

    btlGetUnitRec(target->index);
    if (btlCheckEffectSkip() == 1)
        return 1;

    actor = &frmUnitWork->unit[(u8)btlUnitWork->index];
    work.fusionUnits = actor->unit;
    work.targetIndex = cmd->index;
    direction = actor->drawFlags;
    direction += (sysRand() & 1) * 2 + 1;
    work.movePosition = btlSeqCmdTableProcId26Buf[direction & 3];
    rec = btlGetUnitRec(target->index);
    if ((target->unitsFlags & 0x1E) == 2) {
        flags = btlSeqCmdTableRunId16Buf[rec->gameRec.id];
    } else {
        s16 *entry;
        s32 i;
        s16 id;

        for (i = 0, entry = btlSeqCmdTableRunId16Value; (id = *entry) != -1; ++entry, ++i) {
            if (rec->gameRec.id == id) {
                flags = btlSeqBuf[i];
                goto dispatch;
            }
        }
        flags = 0;
    }
dispatch:
    work.fieldFlags = flags;
    work.count = cmd->count;
    mode = cmd->mode;
    switch (mode) {
    case 1:
        btlFreeEncounterResClearFieldBProc(&work);
        return 1;
    case 0:
        btlFreeEncounterResClearFieldProc(&work);
        return 1;
    case 2:
        btlFreeEncounterResClearFieldCProc(&work);
        break;
    }
    return 1;
}

INCLUDE_DATA(lit_JtblFuncIs08942364_08c00168);

INCLUDE_ASM(btlSeqCmdTableRunId27);
INCLUDE_DATA(btlSeqCmdActionBuf);
INCLUDE_DATA(D_08CF6975);

INCLUDE_ASM(btlSeqCmd_KillUnit);
INCLUDE_ASM(btlSeqCmd_RemoveUnit);
INCLUDE_ASM(btlSeqCmd_WaitUnitSignal);
INCLUDE_ASM(btlPlayUnitVoice);

s32 btlSeqCmd_PlayUnitVoice(void)
{
    return btlPlayUnitVoice();
}

s32 btlSeqCmdTableProcId14(void)
{
    return btlPlayUnitVoice() != 0;
}

INCLUDE_ASM(btlSeqCmd_PlayVoiceAnim);
INCLUDE_DATA(lit_InitFuncIs08942b98_08c12abc);

INCLUDE_ASM(btlSeqCmd_FusionAction);
INCLUDE_ASM(btlSeqCmd_WaitUnitAnimEnd);
INCLUDE_ASM(btlSeqCmd_AddPersonaRankExp);

s32 btlSeqCmd_StartSpChange(void)
{
    btlActRecoverHpSpWork_t *p;
    s16 sp;

    p = btlUnitWork->work8E8B104P14C;
    sp = (p->mode << 8) | p->index;
    frmStartSpChange(btlUnitWork->index, sp);
    if ((frmUnitWork->unit[(u8)btlUnitWork->index].unitsFlags & 0x1E) == 2 && sp > 0) {
        btlDrawAllocPrimNopC(sp);
    }
    return 1;
}

INCLUDE_ASM(btlSeqCmd_AddSpMax);
INCLUDE_ASM(btlSeqCmdTableProcId46);
INCLUDE_DATA(lit_JtblSeqCmdSetStatMod_08c00180);

INCLUDE_ASM(btlSeqCmd_SetStatMod);
INCLUDE_ASM(btlSeqCmd_SetUnitState);
INCLUDE_ASM(btlSeqCmd_SetFusionSpell);
INCLUDE_ASM(btlSeqCmd_SetUnitCmd);
INCLUDE_ASM(btlSeqCmdTableUpdateId63);
INCLUDE_ASM(btlSeqCmd_FusionCutIn);
INCLUDE_ASM(btlSeqCmdTableProcId66);

void btlSeqCmd_FusionCutInSetValue(s32 a1)
{
    btlSeqCmd_FusionCutInValue = a1;
}

void btlActSetPostCmdUpdate(s32 v)
{
    btlActPostCmdUpdate = v;
}

void btlActSetTurnResult(s32 v)
{
    btlActTurnResult = v;
}

void btlActResetFreePos(void)
{
    btlActBigUnitCount = 0;
    btlActFreePosFound = 0;
}

INCLUDE_ASM(btlActResetFreePosProc);
INCLUDE_ASM(btlActResetFreePosProcB);

#ifdef NON_MATCHING
static inline void btlActFindWeakestFreePosCandidate(frmUnit_t **candidate, s32 count, frmUnit_t **out)
{
    frmUnit_t *weakest = NULL;
    if (__builtin_expect(count > 0, 0)) {
        s32 hp = 0x0FFFFFFF;
        s32 i = 0;

        do {
            frmUnit_t *current = *candidate++;
            ++i;
            if (btlGetUnitRec(current->index)->gameRec.hp < hp) {
                weakest = current;
                hp = btlGetUnitRec(current->index)->gameRec.hp;
            }
        } while (i != count);
    }
    *out = weakest;
}

/* 27 aligned diffs: saved-register allocation and fallback result scheduling */
s32 btlActResetFreePosProcC(frmUnit_t **out, s32 mode, s8 index, s32 flags)
{
    frmUnit_t *candidates[12];
    frmUnit_t *unit = frmUnitWork->unit;
    s32 nCandidates = 0;
    frmUnit_t **candidate;
    s32 n = 0;

    if (frmUnitWork->count > 0) {
        frmUnit_t **dest = out;
        s32 i = 0;
        u32 source = (u8)index;
        candidate = candidates;

        do {
            s16 sourceId;
            s16 targetId;

            if (!(unit->unitsFlags & 1))
                continue;
            if ((s32)(btlGetUnitRec(unit->index)->gameRec.flags & 0x10000) != flags)
                continue;
            if (mode != -1) {
                if (mode != (unit->unitsFlags & 0x1E))
                    continue;
            }
            nCandidates++;
            if (mode != 2) {
                sourceId = btlGetUnitRec(frmUnitWork->unit[source].index)->gameRec.id;
                targetId = btlGetUnitRec(unit->index)->gameRec.id;
                if (frmRollUnitSpeedNopCalcB(sourceId, targetId) != 1)
                    goto remember;
            }
            *dest = unit;
            n++;
            dest++;
        remember:
            *candidate++ = unit;
        } while (unit++, ++i < frmUnitWork->count);
    }
    if (mode != 4)
        return n;
    if (n != 0)
        return n;
    n++;
    btlActFindWeakestFreePosCandidate(candidates, nCandidates, out);
    return n;
}
#else
INCLUDE_ASM(btlActResetFreePosProcC);
#endif

void btlActResetFreePosNop(void)
{
}

INCLUDE_ASM(btlActUpdateAilmentCmdProc);
INCLUDE_ASM(btlActApplyTurnAilment);
INCLUDE_ASM(btlActFlushQueueProc);
INCLUDE_ASM(btlActFlushQueue);
INCLUDE_ASM(btlActSetKeepOrderProc);

void btlActSetKeepOrder(s32 v)
{
    btlActKeepOrder = v;
}

s32 btlActGetKeepOrder(void)
{
    return btlActKeepOrder;
}

INCLUDE_ASM(btlActInitRun);
INCLUDE_ASM(btlWaitIdle);
INCLUDE_ASM(btlActWaitSeqFull);

void btlActWaitSeq(void)
{
    btlWaitIdle(1);
}

INCLUDE_ASM(btlActKillUnit);
INCLUDE_ASM(btlActSetUnitDown);
INCLUDE_ASM(btlActSetUnitDownClearStatus);
INCLUDE_ASM(btlActSetUnitDownEntry);
INCLUDE_ASM(btlActTurnUnitTo);
INCLUDE_ASM(btlActCheckCharIdRange);
INCLUDE_ASM(btlActSetSkill);
INCLUDE_DATA(btlActForceTarget);
INCLUDE_DATA(btlActKeepOrder);
INCLUDE_DATA(btlActBigUnitCount);

INCLUDE_ASM(btlActStartSkill);
INCLUDE_DATA(btlActCameraTable);

INCLUDE_ASM(btlActFocusCamera);
INCLUDE_ASM(btlActPlayEffect);
INCLUDE_ASM(btlActPlayItemEffect);
INCLUDE_ASM(btlActPaySp);
INCLUDE_ASM(btlActAddPersonaExp);
INCLUDE_ASM(btlActResetUnitPos);
INCLUDE_ASM(btlActGetCastMotion);
INCLUDE_DATA(btlActMotionUnit);

INCLUDE_ASM(btlActGetMotionUnitChar);
INCLUDE_ASM(btlActPlayCastMotion);
INCLUDE_ASM(btlActGetFrontPos);
INCLUDE_ASM(btlActCmdSkipFlash);
INCLUDE_ASM(btlActCmdSkip);
INCLUDE_ASM(btlActCmd_Defend);
INCLUDE_ASM(btlActCmd_None);
INCLUDE_ASM(btlActCmd_Cancel);

void btlActCmd_CancelNop(void)
{
}

s32 btlActCmd_CancelRet0(void)
{
    return 0;
}

INCLUDE_DATA(lit_InitDebugRunActTest_08c001a4);

INCLUDE_ASM(btlDebugRunActTest);

#ifdef NON_MATCHING
/* Unit-list terminator immediate scheduled before two stack address arguments (3 words differ) */
s32 btlActCmd_Attack(btlActCmdSkillWork_t *cmd)
{
    btlPartyRec_t *unit = btlGetUnitRec(cmd->cmdBossIndexValue);
    s32 distance;
    s16 style;
    s16 id;
    s32 kind;
    s8 actor;

    btlSeqAddMoveCameraProc(cmd->unit, 0x100);
    btlSeqAddSetUnit(cmd->index);
    btlSeqAddHpSpRecoverProc(cmd->unit);
    style = cmd->actCmdAttackValue;
    if ((u16)(style - 2) < 2 || style == 5 || style == 6) {
        distance = 8;
    } else {
        distance = 0;
    }
    if ((cmd->cmdBossIndexFlags & 0x1E) == 2) {
        s8 index = cmd->index;
        s32 voice = sysRand() % 4;
        btlSeqAddLoadUnitVoice(index, voice);
        goto checkId;
    }
    kind = unit->id & 0xFFF;
    if ((u16)(kind - 0xA0) < 0x34 || (u16)(kind - 0xD9) < 2) {
        s8 voice = sysRand() % 2;
        cmd->actCmdAttackValueB = voice;
        if ((unit->id & 0x1FF) == 0xC8)
            cmd->actCmdAttackValueB = voice ? 2 : 0;
        btlSeqAddLoadUnitVoice(cmd->index, cmd->actCmdAttackValueB);
checkId:
        id = btlGetUnitRec(cmd->cmdBossIndexValue)->id;
        if (id < 0)
            goto specialDistance;
    } else {
        btlSeqAddLoadUnitVoice(cmd->index, 0);
        id = btlGetUnitRec(cmd->cmdBossIndexValue)->id;
        if (id < 0) {
specialDistance:
            distance = btlActCmdAttackGet(id & 0x7FFF);
        }
    }
    btlActMoveToUnit(cmd->unit, cmd->index, distance, 1);
    btlSeqAddHpSpRecoverProc(cmd->unit);
    btlActCmdAttackProc(btlGetUnitCmdNameProc(cmd->index));
    if (btlGetUnitCmdNameProc(cmd->index) == 0)
        btlSeqAddWaitUnitAnimEnd();
    actor = cmd->unit;
    {
        s8 units[2];
        s8 targets[2];
        btlCmd_t scratch[16];
        btlCmd_t result[16];
        units[0] = cmd->index;
        targets[0] = actor;
        units[1] = -1;
        targets[1] = -1;
        btlStartAction(0x400, units, scratch, targets, result);
        btlActApplyTargets();
        btlActAddAttackSeq(result, cmd->unit, cmd->index);
        btlActRunAttack(result, cmd->unit, cmd->index);
    }
    btlSeqAddSetUnit(cmd->index);
    btlSeqAddResetUnitAnim();
    return 1;
}
#else
INCLUDE_ASM(btlActCmd_Attack);
#endif

void btlActMoveUnitToFreePos(s8 dir, s8 unit)
{
    struct {
        union {
            s32 words[2];
            SVECTOR vec;
        } position;
        union {
            frmCmdArgs_t args;
            frmFindFreePosDirWork_t search;
        } cmd;
    } work;
    s32 actorId = (s32)((u32)unit << 24) >> 24;
    frmUnit_t *actor = &frmUnitWork->unit[actorId & 0xFF];
    s32 persona;

    if (btlActBigUnitCount == 0) {
        frmUnmarkEnableArea(actor->enablePos[0], actor->enablePos[1], actor->modelWidth);
    }
    work.cmd.args.mode = 3;
    work.cmd.args.unit = actorId;
    work.cmd.args.targetIndex = dir;
    frmSetUnitDir(&work.cmd.args);
    work.cmd.args.approachDist = frmGetModelWidth(actor->model) / 8;
    work.cmd.args.cmdMaskTableIndex = actor->drawFlags;
    work.cmd.search.w = actor->enablePos[0];
    work.cmd.search.z = actor->enablePos[1];
    if (btlActBigUnitCount == 0) {
        s32 found = frmFindFreePosDir(&work.cmd.search);
        btlActFreePosFound = found;
        if (found == 1) {
            s32 xy, depth;
            actor->enablePos[0] = work.cmd.search.w;
            actor->enablePos[1] = work.cmd.search.z;
            work.position.vec.vy = 0;
            work.position.vec.vx = work.cmd.search.w * 8;
            work.position.vec.vz = -(work.cmd.search.z * 8);
            btlSeqAddReviveUnitUpdate(&work.position.vec, 384, 0, 0);
            xy = work.position.words[0];
            depth = work.position.words[1];
            actor->pos = xy;
            actor->posZWord = depth;
            actor->homePos = xy;
            actor->homePosZ = depth;
        }
        if (btlActBigUnitCount == 0) {
            frmMarkEnableArea(actor->enablePos[0], actor->enablePos[1], actor->modelWidth);
            btlSeqAddSetUnitPos((s16)actor->enablePos[0], (s16)actor->enablePos[1]);
        }
    }
    frmGetUnitPartsProc(actor->unit);
    frmCopyUnitPosToParts(actor->unit);
    persona = btlGetUnitRec(actor->index)->gameRec.personaChangeOldId & 0x1FF;
    if (persona == 0x110 || persona == 0x128) {
        btlActBigUnitCount++;
    }
}

#ifdef NON_MATCHING
/* Zero-result epilogue placement, loop layout, and saved registers (56 aligned words differ) */
s8 btlActPickRandomUnit(s32 side, s8 unit, s32 flag)
{
    frmUnit_t *candidates[12];
    s32 source = (s32)((u32)unit << 24) >> 24;
    s32 count;
    frmUnit_t *entry;

    if (source != -1) {
        count = btlActResetFreePosProcC(candidates, side, source, flag);
    } else {
        entry = frmUnitWork->unit;
        if (frmUnitWork->count <= 0)
            return 0;
        count = 0;
        if (side != source) {
            s32 i = 0;
            frmUnit_t **out = candidates;
            do {
                if (!(entry->unitsFlags & 1))
                    continue;
                if (flag != (s32)(btlGetUnitRec((s8)entry->index)->gameRec.flags & 0x10000))
                    continue;
                if (side != (entry->unitsFlags & 0x1e))
                    continue;
                *out = entry;
                count++;
                out++;
            } while (entry++, ++i < frmUnitWork->count);
        } else {
            s32 i = 0;
            frmUnit_t **out = candidates;
            do {
                i++;
                if (entry->unitsFlags & 1) {
                    if (flag != (s32)(btlGetUnitRec((s8)entry->index)->gameRec.flags & 0x10000))
                        continue;
                    *out = entry;
                    count++;
                    out++;
                }
            } while (entry++, i < frmUnitWork->count);
        }
    }
    if (count != 0)
        return candidates[sysRand() % count]->unit;
    return 0;
}
#else
INCLUDE_ASM(btlActPickRandomUnit);
#endif

INCLUDE_DATA(btlActTargetPos);
INCLUDE_DATA(btlActFreePosFound);
INCLUDE_DATA(btlActPostCmdUpdate);
INCLUDE_DATA(btlSeqCmd_FusionCutInValue);

#ifdef NON_MATCHING
/* 271 aligned diffs: fusion join, approach/persona block layout, and register allocation */
s32 btlActCmd_Skill(btlActCmdSkillWork_t *cmd)
{
    SVECTOR originalPosition __attribute__((aligned(4)));
    SVECTOR approach __attribute__((aligned(4)));
    frmCmdArgs_t args;
    const char *unit;
    s32 state = cmd->valueD;

    if (state == 2) {
        btlSeqAddSetUnit(cmd->index);
        cmd->valueD = 4;
        btlSeqAddSetUnitState(4);
        return 1;
    }
    if (state == 4)
        goto resume;
    if (state == 1) {
resume:
        btlSeqAddSetUnit(cmd->index);
        cmd->valueD = 4;
        btlSeqAddSetUnitState(4);
        return 1;
    }

    btlSeqAddSetUnit(cmd->index);
    if (cmd->valueD == 3) {
        s16 spell = btlFusionGetQueue(cmd->fusion)->spell;
        s16 effect;
        s16 targetType;

        btlActSkillId = spell;
        btlActEffectId = spell;
        effect = efcGetSkillIndex(spell);
        targetType = btlValueWork[btlActSkillId].castFlags & 0xF;
        btlActEffectId = effect;
        btlActTargetType = targetType;
        btlActTargetUnit[0] = cmd->target;
        btlSeqAddSetUnitState(3);
        btlSeqAddSetFusionSpell(cmd->fusion);
    } else {
        s16 spell = cmd->skillId;
        s16 effect;
        s16 targetType;

        btlActSkillId = spell;
        btlActEffectId = spell;
        effect = efcGetSkillIndex(spell);
        targetType = btlValueWork[btlActSkillId].castFlags & 0xF;
        btlActEffectId = effect;
        btlActTargetType = targetType;
        btlActTargetUnit[0] = cmd->unit;
    }
    btlSeqAddFusionCutIn(0, btlActSkillId);

    state = btlGetSkillKind(btlActSkillId);
    if (state == 2)
        goto approachSkill;
    if (state >= 0 && state <= 3) {
        if ((cmd->cmdBossIndexFlags & 0x1E) == 2 ||
            (btlActCmdSkillProc(cmd->index) == 1 &&
             btlEcmGetBossIndex(btlGetUnitRec((s8)cmd->cmdBossIndexValue)->id) != -1)) {
            u8 index;

            btlActStartSkill(cmd);
            btlSeqAddSetUnit(cmd->index);
            for (unit = btlActUnits; *unit != -1; unit++) {
                frmSetCmdBossIndex(cmd, &args);
                btlActCmdSkillProcF(frmGetUnitModelId(&args));
            }
            btlActCmdSkillProcC();
            btlActPlayCastMotion(cmd);
            btlSeqAddSetUnit(cmd->index);
            btlSeqAddHpSpRecoverProc(btlActTargetUnit[0]);
            btlSeqAddMoveCameraProcB(cmd->index, 0x400, -0x20);
            index = cmd->index;
            btlActCmdSkillProcE(index, 0, btlAddSpriteEffectPreRet0() ? 0 : -1, cmd->skillId);
            if (btlGetSkillKind(btlActSkillId) == 3)
                btlActFocusCamera();
            btlSeqAddWaitUnitSignal();
            btlSeqAddWait(15);
            btlSeqAddLoadSkillEffect(btlActEffectId);
            btlActPlayEffect(cmd, 0);
            if ((cmd->cmdBossIndexFlags & 0x1E) == 2)
                btlActPaySp(&cmd->cmdBossIndexFlags);
            btlActRunSkill(btlGetCmdBuf(1), btlActTargets, btlActUnits);
            if (btlActSkillId != 0x4E) {
                btlActTargetPos.vz = cmd->targetPosition.vz;
                btlActTargetPos.vx = cmd->targetPosition.vx;
                btlActTargetPos.vy = cmd->targetPosition.vy - 32;
                if ((cmd->cmdBossIndexFlags & 0x1E) == 2)
                    btlActAddPersonaExp(cmd);
                btlActCmdSkillProcG(cmd->index);
                if (btlGetSkillKind(btlActSkillId) == 3) {
                    btlSeqAddWait(4);
                    btlSeqAddMoveCameraProc(cmd->index, 0x200);
                    btlSeqAddWait(6);
                    btlActCmdSkillProcB();
                    btlSeqAddWait(2);
                } else {
                    btlActCmdSkillProcB();
                    btlSeqAddWait(2);
                }
            }
            btlActSkillSyncUnitPositions();
            btlSeqAddWait(1);
            btlSeqAddSetUnit(cmd->index);
            if (btlActSkillId != 0x4E)
                btlSeqAddResetUnitAnim();
        } else {
            btlActStartSkill(cmd);
            btlSeqAddLoadUnitVoice(cmd->index, cmd->actCmdAttackValueB);
            btlSeqAddSetUnit(cmd->index);
            btlSeqAddHpSpRecoverProc(btlActTargetUnit[0]);
            btlSeqAddMoveCameraProc(cmd->index, 0x400);
            btlActCmdSkillProcI();
            btlSeqAddSetUnitAnim(cmd->anim);
            btlSeqAddWaitUnitAnimEnd();
            btlSeqAddLoadSkillEffect(btlActEffectId);
            btlActPlayEffect(cmd, 0);
            btlActRunSkill(btlGetCmdBuf(1), btlActTargets, btlActUnits);
            btlSeqAddSetUnit(cmd->index);
            btlSeqAddResetUnitAnim();
        }
    }
    goto finish;

approachSkill:
    {
        if ((cmd->cmdBossIndexFlags & 0x1E) == 2 ||
            (btlActCmdSkillProc(cmd->index) == 1 &&
             btlEcmGetBossIndex(btlGetUnitRec((s8)cmd->cmdBossIndexValue)->id) != -1)) {
            s8 target;
            u8 index;

            btlSeqAddSetUnit(cmd->index);
            btlActStartSkill(cmd);
            btlSeqAddSetUnit(cmd->index);
            args.unit = cmd->index;
            args.targetIndex = (s8)cmd->unit;
            args.mode = 1;
            frmSetUnitDir(&args);
            btlSeqAddSetUnit(cmd->index);
            for (unit = btlActUnits; *unit != -1; unit++) {
                frmSetCmdBossIndex(cmd, &args);
                btlActCmdSkillProcF(frmGetUnitModelId(&args));
            }
            btlActCmdSkillProcC();
            btlActPlayCastMotion(cmd);
            originalPosition = cmd->startPosition;
            if (btlGetSkillApproachDist(btlActSkillId) != 0) {
                frmUnit_t *targetUnit = &frmUnitWork->unit[cmd->unit];
                s32 dir = cmd->dir;
                s32 width = frmGetModelWidth(targetUnit->model);
                const s16 *direction = btlActDirOffsets[(dir + 2) & 3];
                s32 distance = (s16)(width / 2) + btlGetSkillApproachDist(btlActSkillId) * 8;

                approach.vz = targetUnit->homePosition.vz + distance * direction[1];
                approach.vy = targetUnit->homePosition.vy;
                approach.vx = targetUnit->homePosition.vx + distance * direction[0];
                approach.pad = 0;
                cmd->startPosition = approach;
                cmd->targetPosition = approach;
            }
            btlSeqAddSetUnit(cmd->index);
            target = cmd->unit;
            args.unit = cmd->index;
            args.mode = 1;
            args.targetIndex = target;
            frmSetUnitDir(&args);
            btlSeqAddHpSpRecoverProc(target);
            btlSeqAddMoveCameraProcB(cmd->index, 0x400, -0x20);
            index = cmd->index;
            btlActCmdSkillProcE(index, 1, btlAddSpriteEffectPreRet0() ? 0 : -1, cmd->skillId);
            btlSeqAddWaitUnitSignal();
            btlSeqAddWait(15);
            btlSeqAddSetUnitLinked(cmd->index);
            if (btlGetSkillApproachDist(btlActSkillId) != 0) {
                btlSeqAddMoveCamera(&approach, 0x2AA);
                btlSeqAddReviveUnitUpdate(&approach, 0x2AA, 1, 0);
                btlActTargetPos = approach;
                if (btlActSkillUsesNearApproach(btlActSkillId)) {
                    btlActCmdSkillProcH(&frmUnitWork->unit[cmd->unit].homePosition);
                    btlActTargetPos = frmUnitWork->unit[cmd->unit].homePosition;
                }
            }
            btlSeqAddWait(6);
            if (btlCheckSkillHasEffect(btlActEffectId)) {
                btlSeqAddLoadSkillEffect(btlActEffectId);
                btlSeqAddSkill(btlActEffectId);
            }
            if ((cmd->cmdBossIndexFlags & 0x1E) == 2) {
                args.unit = cmd->index;
                btlSeqAddSetUnitAnim(frmGetPersonaSkillRank(&args));
            } else {
                btlSeqAddSetUnitAnim(cmd->anim);
            }
            if (!btlCheckSkillHasEffect(btlActEffectId)) {
                btlSeqAddWaitUnitAnimEnd();
                btlSeqAddLoadSkillEffect(btlActEffectId);
                btlActPlayEffect(cmd, 0);
            } else {
                btlActPlayEffect(cmd, 1);
            }
            cmd->startPosition = originalPosition;
            cmd->targetPosition = originalPosition;
            if ((cmd->cmdBossIndexFlags & 0x1E) == 2)
                btlActPaySp(&cmd->cmdBossIndexFlags);
            btlActRunSkill(btlGetCmdBuf(1), btlActTargets, btlActUnits);
            if ((cmd->cmdBossIndexFlags & 0x1E) == 2)
                btlActAddPersonaExp(cmd);
            btlActCmdSkillProcG(cmd->index);
            btlActSkillSyncUnitPositions();
            btlSeqAddWait(1);
            btlSeqAddSetUnit(cmd->index);
            btlSeqAddResetUnitAnim();
        } else {
            btlActStartSkill(cmd);
            btlSeqAddSetUnit(cmd->index);
            btlSeqAddLoadUnitVoice(cmd->index, cmd->actCmdAttackValueB);
            if (btlCheckSkillHasEffect(btlActEffectId)) {
                btlActCmdSkillProcJ();
                btlSeqAddLoadSkillEffect(btlActEffectId);
            }
            btlSeqAddSetUnit(cmd->index);
            btlSeqAddHpSpRecoverProc(cmd->unit);
            if (btlActSkillUsesNearApproach(btlActSkillId)) {
                btlActMoveNearUnit(cmd->unit, cmd->index, 1, 0, 5);
                approach.vz = -((s16)cmd->valueJ * 8);
                approach.vx = (s16)cmd->valueI * 8;
                approach.vy = 0;
                btlSeqAddMoveCamera(&approach, 0x2AA);
                btlActCmdSkillProcH(&approach);
                btlActMoveNearUnit(cmd->unit, cmd->index, btlGetSkillApproachDist(btlActSkillId) + 1, 0, 6);
            } else {
                s32 distance = btlGetSkillApproachDist(btlActSkillId);
                if (distance != 0)
                    btlActMoveToUnit(cmd->unit, cmd->index, distance, 0);
                approach.vx = (s16)cmd->valueI * 8;
                approach.vz = -((s16)cmd->valueJ * 8);
                approach.vy = 0;
                btlSeqAddMoveCamera(&approach, 0x2AA);
            }
            btlSeqAddHpSpRecoverProc(cmd->unit);
            if (!btlCheckSkillHasEffect(btlActEffectId)) {
                btlActCmdSkillProcI();
                btlSeqAddSetUnitAnim(cmd->anim);
                btlSeqAddWaitUnitAnimEnd();
                btlSeqAddLoadSkillEffect(btlActEffectId);
                btlActPlayEffect(cmd, 0);
            } else {
                btlSeqAddSkill(btlActEffectId);
                btlActCmdSkillProcD();
                btlSeqAddSetUnitAnim(cmd->anim);
                btlActPlayEffect(cmd, 1);
            }
            btlActRunSkill(btlGetCmdBuf(1), btlActTargets, btlActUnits);
            btlSeqAddSetUnit(cmd->index);
            cmd->startPosition.pad = 0;
            cmd->startPosition.vz = -((s16)cmd->valueJ * 8);
            cmd->startPosition.vx = (s16)cmd->valueI * 8;
            cmd->startPosition.vy = 0;
            cmd->targetPosition = cmd->startPosition;
            btlSeqAddWait(1);
            btlSeqAddResetUnitAnim();
        }
    }

finish:
    if (cmd->valueD == 3) {
        btlFusionFinishQueue(btlFusionGetQueue(cmd->fusion));
        if (!btlFusionCheckKnown(btlActSkillId)) {
            btlFusionSetKnown(btlActSkillId);
            btlFusionSetCount(btlActSkillId, 1);
        }
    }
    return 1;
}
#else
INCLUDE_ASM(btlActCmd_Skill);
#endif

INCLUDE_DATA(lit_InitActSetRandomCmd_08c001c0);

INCLUDE_ASM(btlActSetRandomCmd);
INCLUDE_ASM(btlActPickTarget);
INCLUDE_ASM(btlActCheckTarget);
INCLUDE_DATA(lit_JtblActUpdateAilmentCmd_08c001c8);

INCLUDE_ASM(btlActUpdateAilmentCmd);
INCLUDE_ASM(btlActRecheckCmds);

INCLUDE_DATA(btlActCmdTable);
INCLUDE_DATA(btlActSkillMotionTable);
INCLUDE_DATA(btlActDirOffsets);
INCLUDE_DATA(btlDebugActTestRowMax);
INCLUDE_DATA(D_08C79688);

#ifdef NON_MATCHING
/* Block layout, register allocation and scheduling differ (1004 positional words differ; 1040 vs 1036 words). */
s32 btlActRunTurn(void)
{
    s16 fusionSpell;
    s16 skills[6];
    u8 fusionMembers[8];
    frmCmdArgs_t args;
    u8 remaining[32];
    u8 ids[32];
    frmUnit_t *candidates[10];
    frmUnit_t **order;
    frmUnit_t *entry;
    frmUnit_t *unit;
    s32 pos;
    s32 acted;
    s32 fusion;
    s32 defeated;

    if (btlActTurnResult == 0)
        return 0;

    if (btlActRunTurnGet() == 0 && btlActFusionPause == 1)
        goto fusionPaused;

    if (btlGetActInterrupt() == 2 || (btlActRunning[0] == 0 && menuCheckCancel(NULL, 0, 1) != 0)) {
        if (btlGetActTurnFlag() != 0) {
            sndStopSe(0, 1);
            btlPlayPadSeAlt(sysPadKeyCancel);
        }
    cancel:
        btlCmdHeaderMode = 2;
        if (btlGetActInterrupt() == 1) {
            sndStopSe(0, 1);
            btlPlayPadSeAlt(sysPadKeyCancel);
            return btlActTurnResult;
        }
        if (btlGetActInterrupt() == 2) {
            btlClearActInterrupt();
        } else {
            btlActRunTurnSet();
            btlSetCmdEnabled(0);
            while (btlActRunTurnGet() != 1) {
                if (btlActFlushQueue() == 1)
                    return btlActTurnResult;
                if (btlActRunTurnGetB() == 1 || btlActRunTurnGetC() == 0)
                    goto reset;
                btlUpdateFrame();
            }
            return btlActTurnResult;
        }
    reset:
        btlPhase = 0;
        btlActRunTurnSetB();
        btlSeqClear();
        btlWaitIdle(0);
        btlInitTextWorkRetProc();
        btlBackupUnitRecs();
        btlInitItemCounts();
        btlActFlushQueueProc();
        frmBackupUnits();
        btlFusionCancelAllQueue();
        btlActRecheckCmds();
        for (order = btlGetActOrder(); *order != (frmUnit_t *)-1; order++)
            (*order)->turnState = 0;
        btlActRunning[0] = 1;
        btlActPos = 0;
        btlActKeepOrder = 0;
        btlActTurnResult = 1;
        btlActResetTurnUnread = 0;
        btlActFusionPause = 0;
        if (btlGetActTurnFlag() != 0) {
            btlMakeActOrderBySpeed(0);
            btlSetActTurnFlag(0);
            for (order = btlGetActOrder(); *order != (frmUnit_t *)-1; order++)
                (*order)->turnState = 0;
            btlSortPartyActOrder();
        }
        return 0;
    }

    if (btlActRunTurnCalc() == 1) {
        if (btlActRunTurnGetC() == 0) {
            u8 *id;

            btlWaitIdle(1);
            btlBackupUnitRecs();
            btlInitItemCounts();
            btlActFlushQueueProc();
            frmBackupUnits();
            btlActRecheckCmds();
            btlInitCmdMarks();
            if (btlActKeepOrder == 0) {
                order = btlGetActOrder();
                btlGetActOrderIds(order, btlGetActIndex(), ids);
                btlSetActOrderIds(ids);
                btlSetActIndex(0);
            }
            args.skillTargetSide = -1;
            args.flag = 2;
            args.list = ids;
            frmGetLivingUnitList(&args);
            for (id = ids; *id != 0xFF; id++) {
                unit = &frmUnitWork->unit[*id];
                unit->turnState = 0;
                unit->unitsFlags &= ~0xC0;
                frmSetUnitListEnd();
                frmUnitWork->unit[*id].turnState = 0;
                frmResetUnitList();
            }
            btlActKeepOrder = 0;
            btlActPos = 0;
            btlActRunning[0] = 1;
            btlOrderMenuBuildListArg0(0);
            if (btlActRunTurnGet() == 0 && (btlCheckEffectSeenArg6() != 0 || btlGetActTurnFlag() != 0)) {
                btlPhase = 0;
                btlActTurnResult = 1;
                btlActResetTurnUnread = 0;
                btlActFusionPause = 0;
                if (btlGetActTurnFlag() != 0) {
                    btlMakeActOrderBySpeed(0);
                    btlSetActTurnFlag(0);
                    btlSortPartyActOrder();
                }
                return 0;
            }
        }
        if (btlEffectSkipApply() != 0)
            btlAddFrameCallbacksRun();
    }

    while (btlActRunning[0] == 1) {
        order = btlGetActOrder();
        pos = btlActPos;
        entry = order[pos];
        while (entry != (frmUnit_t *)-1) {
            entry->unitsFlags &= ~0x40;
            if ((entry->turnState & 0xF) != 2)
                break;
            btlActPos = pos + 1;
            if (btlActRunning[0] != 1)
                return btlActTurnResult;
            order = btlGetActOrder();
            pos = btlActPos;
            entry = order[pos];
        }
        if (entry == (frmUnit_t *)-1) {
            btlActRunning[0] = 0;
            break;
        }
        btlSeqAddSetEnemyHighlight(frmUnitWork->unit[(u8)entry->unit].unit);
        frmSetUnitListEnd();
        btlEnableLocalItemCounts();
        btlFusionEnableFlagCopy();
        btlSetUseBackupRecs(1);
        unit = &frmUnitWork->unit[(u8)entry->unit];
        if ((unit->turnState & 0xF) == 2) {
            if ((btlGetUnitRec(unit->index)->flags & 0x10000) && (unit->unitsFlags & 0x1E) == 2) {
                fusion = btlFusionUpdateUnitTurn(unit->unit);
                if (!(fusion & 0x8000)) {
                    btlSeqAddFusionEnd(fusion & 0x3FFF);
                    btlActRunTurnProcB();
                    btlActPos++;
                    goto checkEnd;
                }
            }
            btlActRunTurnProcB();
            btlActPos++;
            goto checkEnd;
        }
        if (unit->unitsFlags & 1) {
            if (!(unit->unitsFlags & 0x20) && (unit->unitsFlags & 0x1E) == 2) {
                if (btlActPos != 0)
                    btlActRunTurnProc();
            }
        }
        if (btlGetUnitRec(unit->index)->flags & 0x10000) {
            btlSeqAddSetUnit((u8)unit->unit);
            btlActForceTarget = 0;
            btlSeqAddWait(3);
            goto finishUnit;
        }
        if ((unit->unitsFlags & 0x1E) != 2)
            btlActDecideEnemyCmd((u8)unit->unit);
        acted = btlActUpdateAilmentCmd(unit);
        if (acted == 1) {
            s8 cmd = unit->cmd;
            btlPartyRec_t *rec;
            btlUnitStatus_t *status;

            args.unit = unit->unit;
            frmCheckSkillCmd(&args);
            if (unit->cmd != cmd)
                btlActPickTarget(unit);
            args.unit = unit->unit;
            if (frmCheckItemCmd(&args) == acted) {
                frmUnit_t *target = frmUnitWork->unit;
                frmUnit_t **out = candidates;
                s32 n = 0;
                s32 i;

                for (i = 0; i < frmUnitWork->count; i++, target++) {
                    if ((target->unitsFlags & 1) && !(btlGetUnitRec(target->index)->flags & 0x10000) && (target->unitsFlags & 0x1E) == 4) {
                        *out++ = target;
                        n++;
                    }
                }
                if (n != 0)
                    unit->target = candidates[sysRand() % n]->unit;
                else
                    unit->target = 0;
            }
            rec = btlGetUnitRec(unit->index);
            status = btlGetUnitStatus(unit->index);
            if ((s8)rec->cmdMaskTableIndex == 3 && unit->cmd == 1) {
                s32 n = 0;
                s32 i;
                s32 roll;
                const s16 *skill = status->actBuf;
                s16 *out = skills;

                for (i = 0; i < 6; i++, skill++) {
                    s16 id = *skill;
                    if (id != 0 && (u16)(id - 0x87) >= 0x11 && (u16)(id - 0xE0) >= 0x10) {
                        *out++ = id;
                        n++;
                    }
                }
                roll = sysRand();
                if (n != 0 && (roll & 0xFF) < 0xAA) {
                    s32 targetSide;
                    frmUnit_t *target;
                    frmUnit_t **targets = candidates;
                    s16 skillId;

                    status->skillId = unit->skillId;
                    skillId = skills[sysRand() % n];
                    unit->skillId = skillId;
                    targetSide = btlCalcSkillTargetSide(unit->unitsFlags & 0x1E, skillId);
                    target = frmUnitWork->unit;
                    n = 0;
                    if (frmUnitWork->count > 0) {
                        if (targetSide != -1) {
                            for (i = 0; i < frmUnitWork->count; i++, target++) {
                                if ((target->unitsFlags & 1) && !(btlGetUnitRec(target->index)->flags & 0x10000) && targetSide == (target->unitsFlags & 0x1E)) {
                                    *targets++ = target;
                                    n++;
                                }
                            }
                        } else {
                            for (i = 0; i < frmUnitWork->count; i++, target++) {
                                if ((target->unitsFlags & 1) && !(btlGetUnitRec(target->index)->flags & 0x10000)) {
                                    *targets++ = target;
                                    n++;
                                }
                            }
                        }
                    }
                    if (n != 0)
                        unit->target = candidates[sysRand() % n]->unit;
                    else
                        unit->target = 0;
                } else {
                    status->skillId = -1;
                }
            }
            if ((unit->unitsFlags & 0x1E) == 2) {
                btlActCheckTarget(unit);
                fusion = btlFusionUpdateUnitTurn(unit->unit);
                if (fusion & 0x8000) {
                    order = btlGetActOrder();
                    if (btlGetActOrderIds(order, btlActPos, remaining) != 0) {
                        if (btlCheckEffectSeenArg6() != 0) {
                            u8 *end = remaining;
                            while (*end != 0xFF)
                                end++;
                            remaining[(end - remaining) - btlActPos] = 0xFF;
                        }
                        if (btlFusionMakeList(remaining) != 0) {
                            u8 *member = fusionMembers;
                            btlFusionGetListEntry(0, &fusionSpell, fusionMembers);
                            if (btlFusionCheckKnown(fusionSpell) == 0) {
                                s16 spell = btlFusionAddQueueFromList(0, unit->target);
                                while (*member != 0xFF) {
                                    btlSeqAddSetUnit(*member);
                                    btlSeqAddSetFusionSpell(spell);
                                    member++;
                                    btlSeqAddSetUnitState(1);
                                }
                            } else if (btlFusionGetCount(fusionSpell) == 0) {
                                s16 spell = btlFusionAddQueueFromList(0, unit->target);
                                while (*member != 0xFF) {
                                    btlSeqAddSetUnit(*member);
                                    btlSeqAddSetFusionSpell(spell);
                                    member++;
                                    btlSeqAddSetUnitState(1);
                                }
                            } else if (btlFusionGetCount(fusionSpell) == 1) {
                                btlActFusionPause = 1;
                                btlActRunning[0] = 0;
                                btlSeqAddSetUnit((u8)unit->unit);
                                goto runCmd;
                            }
                            btlSeqAddSetUnit((u8)unit->unit);
                        }
                    }
                } else if (fusion & 0x4000) {
                    goto endFusion;
                } else {
                    s16 spell = btlFusionFindQueueBySpell(unit->spell)->spell;
                    u8 savedTarget = unit->target;
                    s16 savedSkill = unit->skillId;

                    unit->target = unit->fusionTarget;
                    unit->skillId = spell;
                    btlActCheckTarget(unit);
                    unit->skillId = savedSkill;
                    unit->fusionTarget = unit->target;
                    unit->target = savedTarget;
                }
            }
        } else if ((unit->unitsFlags & 0x1E) == 2) {
            fusion = btlFusionUpdateUnitTurn(unit->unit);
            if (!(fusion & 0x8000))
                goto endFusion;
        }
        goto runCmd;
    endFusion:
        btlSeqAddFusionEnd(fusion & 0x3FFF);
    runCmd:
        if (btlActFusionPause == 0) {
            if (acted == 1) {
                s8 cmd;
                if (unit->fusionFinishQueueState != 2)
                    btlSeqAddWait(20);
                btlActRunTurnSetC();
                cmd = unit->cmd;
                if (cmd == acted) {
                    s8 state = unit->fusionFinishQueueState;
                    if (state != cmd && state != 4 && state != 2)
                        goto consumeItem;
                } else if (cmd == 3 || cmd == 0) {
                consumeItem:
                    btlSeqAddSetUnit((u8)unit->unit);
                    btlSeqAddAddItemProc(3);
                }
                btlActCmdTable[unit->cmd](unit);
                if (btlActPostCmdUpdate == 1) {
                    btlActUpdateAilments(unit->unit);
                    btlActForceTarget = 0;
                }
                btlSeqAddSetUnit((u8)unit->unit);
                btlSeqAddAddItemProc(2);
            } else {
                btlActRunTurnSetC();
                btlSeqAddSetUnit((u8)unit->unit);
                btlSeqAddAddItemProc(2);
                btlSeqAddResetUnitAnim();
                btlActUpdateAilments(unit->unit);
                btlActForceTarget = 0;
            }
            btlActUpdateAilments(unit->unit);
            btlActApplyTurnAilment(unit);
        }
        btlSeqAddSetUnit((u8)unit->unit);
        btlActForceTarget = 0;
        btlSeqAddWait(3);
    finishUnit:
        if (btlActFusionPause == 0) {
            btlActRunTurnProcB();
            btlActPos++;
            btlDrawAllocPrimNopD(unit->unit);
        } else {
            btlActPos++;
            btlDrawAllocPrimNopD(unit->unit);
        }
        if (!(unit->unitsFlags & 0x20)) {
            btlActRunTurnProcC(unit->unit);
            defeated = frmGetDefeatedSide();
            if (defeated == 2)
                goto partyDefeated;
        } else {
            defeated = frmGetDefeatedSide();
            if (defeated == 2)
                goto partyDefeated;
        }
        if (defeated == 4) {
            btlSeqAddSelectQuoteUnit(unit->unit, 0);
            btlSeqAddSetPhase(0);
            btlActRunning[0] = 0;
        }
        goto checkEnd;
    partyDefeated:
        btlSeqAddSelectQuoteUnit(unit->unit, 0);
        btlSeqAddSetPhase(1);
        btlActRunning[0] = 0;
        if (btlGetActOrder()[btlActPos] == (frmUnit_t *)-1)
            goto finishTurn;
        goto cleanup;
    checkEnd:
        if (btlGetActOrder()[btlActPos] == (frmUnit_t *)-1) {
        finishTurn:
            btlActRunTurnProc();
        }
    cleanup:
        frmResetUnitList();
        btlDisableLocalItemCounts();
        btlFusionDisableFlagCopy();
        btlSetUseBackupRecs(0);
    }
    return btlActTurnResult;

fusionPaused:
    while (btlActRunTurnGetC() == 1) {
        if (btlActRunTurnGet() == 1)
            return btlActTurnResult;
        if (btlPadCheckPress(sysPadKeyCancel) == 1)
            goto cancel;
        btlUpdateFrame();
        if (btlActFlushQueue() == 1)
            return btlActTurnResult;
    }
    btlActRunTurnSetB();
    btlSeqClear();
    btlWaitIdle(0);
    btlInitTextWorkRetProc();
    btlBackupUnitRecs();
    btlInitItemCounts();
    frmSetUnitMapCells();
    pos = btlActPos - 1;
    btlActPos = pos > 0 ? pos : 0;
    btlSetActRotateEnable(0);
    btlPhase = 2;
    btlActKeepOrder = 0;
    btlActRunning[0] = 1;
    btlActFusionPause = 0;
    btlActTurnResult = 1;
    btlActResetTurnUnread = 0;
    return 0;
}
#else
INCLUDE_ASM(btlActRunTurn);
#endif

INCLUDE_ASM(btlActCheckEffectPlay);

#ifdef NON_MATCHING
/* 10 aligned diffs: retry-loop increment scheduling and cold dispatch */
void btlActMoveNearUnit(s8 target, s8 unit, s32 dist, s32 anim, s32 flags)
{
    struct {
        s16 grid[2];
        union {
            s32 words[2];
            SVECTOR vec;
        } position;
        frmCmdArgs_t calc;
        frmCmdArgs_t model;
    } work;
    s32 unitIndex = (u8)unit;
    s32 targetIndex = (u8)target;
    s32 attempts = 0;
    s32 dir, found, radius;
    const s32 success = 1;
    frmUnit_t *actor;
    s32 xy, depth;
    u16 x;
    s16 z, gridX;

    dir = btlActSetupNearPos(&work.calc, &actor, unit, unitIndex, target, dist);
    radius = dist;
    if (__builtin_expect((flags & 4) != 0, 0)) {
        goto search;
    }
    while (frmFindPosNearUnit(targetIndex, unitIndex, dir, dist++, work.grid, attempts == 0) != success) {
        ++attempts;
    }

apply:
    if (flags & 1) {
        goto mark;
    }
animate:
    if (!(flags & 2)) {
        return;
    }
    btlActSetupNearVector(&work.position.vec, &work.grid[0], &work.grid[1]);
    work.model.unit = actor->unit;
    btlSeqAddReviveUnitUpdate(&work.position.vec, 128, (u8)frmGetUnitModelType(&work.model), (u8)anim);
    btlSeqAddWaitUnitSignal();
    xy = work.position.words[0];
    depth = work.position.words[1];
    actor->homePos = xy;
    actor->homePosZ = depth;
    actor->pos = xy;
    actor->posZWord = depth;
    frmCopyUnitPosToParts(actor->unit);
    return;

mark:
    frmUnmarkEnableArea(actor->enablePos[0], actor->enablePos[1], actor->modelWidth);
    x = work.grid[0];
    z = work.grid[1];
    actor->enablePos[0] = x;
    gridX = work.grid[0];
    actor->enablePos[1] = z;
    if (gridX == 0x7FFF) {
        goto invalidX;
    }
    if (work.grid[1] == 0x7FFF) {
        for (;;) {
        }
    }
    frmMarkEnableArea((s16)x, z, actor->modelWidth);
    btlSeqAddSetUnitPos(work.grid[0], work.grid[1]);
    goto animate;

invalidX:
    for (;;) {
    }

search:
    do {
        found = frmFindPosNearUnit(targetIndex, unitIndex, dir, radius, work.grid, 0);
        radius = ++dist;
    } while (found != 1);
    goto apply;
}
#else
INCLUDE_ASM(btlActMoveNearUnit);
#endif

INCLUDE_ASM(btlActMoveToUnit);

#ifdef NON_MATCHING
/* Two enable-grid stores are reversed and the scaled coordinates use exchanged registers (9 words). */
void btlActMoveNearUnitAnyDir(s8 target, s8 unit, s32 dist, s32 unused, s32 wait)
{
    struct {
        union {
            s32 word;
            s16 xz[2];
        } grid;
        union {
            s32 words[2];
            SVECTOR vec;
        } position;
        frmCmdArgs_t calc;
    } work;
    s32 dir;
    s32 attempts;
    s32 unitIndex = (u8)unit;
    const s32 success = 1;
    frmUnit_t *actor;
    s32 xy, depth;

    dir = btlActSetupNearPos(&work.calc, &actor, unit, unitIndex, target, dist);
    attempts = 0;

    for (;;) {
        attempts++;
        if (btlCheckEffectSkip() == success) {
            work.grid.word = actor->w;
        }
        if (btlCheckEffectSkip() == success ||
            frmFindPosNearUnit((u8)target, unitIndex, dir, dist, work.grid.xz, 0) == success) {
            btlActMarkNearPos(actor, work.grid.xz);
            btlSeqAddSetUnitPos(work.grid.xz[0], work.grid.xz[1]);
            btlActSetupNearVector(&work.position.vec, &work.grid.xz[0], &work.grid.xz[1]);
            btlSeqAddReviveUnitUpdate(&work.position.vec, 4096, 1, 0);
            if (wait == success) {
                btlSeqAddWaitUnitSignal();
            }
            xy = work.position.words[0];
            depth = work.position.words[1];
            actor->homePos = xy;
            actor->homePosZ = depth;
            actor->pos = xy;
            actor->posZWord = depth;
            return;
        }
        dir = (dir + 1) % 4;
        if (!(attempts & 3)) {
            dist++;
        }
    }
}
#else
INCLUDE_ASM(btlActMoveNearUnitAnyDir);
#endif

INCLUDE_ASM(btlActCheckAilmentHigher);
INCLUDE_ASM(btlActGetLowestBit);
INCLUDE_ASM(btlActGetHpDamage);
INCLUDE_ASM(btlActClampHpDamage);
INCLUDE_ASM(btlActRecoverHpSp);
INCLUDE_ASM(btlActCheckMajorStatus);
INCLUDE_ASM(btlActSetAilment);
INCLUDE_ASM(btlActCheckUnitDead);
INCLUDE_DATA(lit_JtblActReviveUnits_08c001fc);

INCLUDE_ASM(btlActReviveUnits);
INCLUDE_ASM(btlSeqAddEffectWait);
INCLUDE_DATA(lit_JtblFuncIs0894a244_08c0027c);

INCLUDE_ASM(btlActRunAttack);
INCLUDE_DATA(lit_JtblFuncIs0894a7cc_08c002fc);

INCLUDE_ASM(btlActAddAttackSeq);

INCLUDE_DATA(lit_JtblFuncIs0894aaa4_08c0037c);
INCLUDE_DATA(lit_JtblFuncIs0894aaa4_08c00408);

#ifdef NON_MATCHING
/* Jump tables in an asm-backed data unit, register allocation and scheduling (883 words differ) */
void btlActRunSkill(btlCmd_t *results, const char *targets, const char *units)
{
    const char *lists[2] = { targets, units };
    const char **list = lists;
    const char *target;
    s32 pass = 0;
    s32 dead;
    s32 down = 0;
    s32 hitEffect;
    btlCmd_t *result;
    frmUnit_t *unit;
    u8 unitIndex;
    u32 kind;

nextList:
    target = *list;
    if (*target == -1) {
        goto advanceList;
    }
nextTarget:
    dead = 0;
    hitEffect = 0;
    result = results;
    if ((s8)result->type == -1) {
        goto finishTarget;
    }
checkResult:
    if ((s8)result->unit != *target) {
        goto nextResult;
    }
    if (pass != 0) {
        if (pass != 1 || (s8)result->type >= 0) {
            goto nextResult;
        }
    } else if ((s8)result->type < 0) {
        goto nextResult;
    }
    btlSeqAddSetUnit((u8)*target);
    unitIndex = result->unit;
    unit = &frmUnitWork->unit[unitIndex];
    kind = result->type & 0x3F;
    switch (kind) {
    case 0:
        if (!(unit->unitsFlags & 0x20)) {
            btlSeqAddSetUnit(unitIndex);
            btlSeqAddReviveUnitProc(1);
        }
        btlActRecoverHpSp(0, result->unit, result->amount);
        break;
    case 1:
        if (!(unit->unitsFlags & 0x20)) {
            s32 ailment = 0;
            btlSeqAddSetUnit(unitIndex);
            btlSeqAddReviveUnitProc(0);
            btlSeqAddWaitEffect(5);
            btlGetUnitStatus((s8)frmUnitWork->unit[result->unit].index);
            if (frmUnitWork->unit[(u8)*units].cmd == 1) {
                if (btlGetSkillKind(btlActSkillId) != 2 || btlActSkillId == 0xF5 || btlActSkillId == 0xFA) {
                    ailment = 1;
                }
            }
            btlSeqAddSetUnit(result->unit);
            btlSeqAddClearAilment(*units, ailment);
            btlClearUnitAilment(result->unit, ailment + result->amount);
        }
        break;
    case 2:
        if (btlGetUnitStatus((s8)unit->index)->flags & 0x40000) {
            btlSeqAddSetUnit(result->unit);
            btlSeqAddClearAilment(*units, 2);
            btlClearUnitAilment(result->unit, result->amount);
            btlSeqAddClearAilment(*units, 0x12);
            btlClearUnitAilment(result->unit, result->amount);
        }
        btlSeqAddSetUnit(result->unit);
        btlSeqAddMoveCameraProc((s8)result->unit, 0x200);
        btlSeqAddReviveUnitProc(5);
        if (btlCheckEffectSkip() != 0 || btlCheckEffectSkipStub() != 0) {
            btlSeqAddWait(30);
        } else {
            btlSeqAddWaitEffect(5);
            btlSeqAddWait(12);
        }
        break;
    case 3:
    case 4:
    case 29:
    case 30:
    case 31:
        {
            btlPartyRec_t *record = btlGetUnitRec((s8)unit->index);
            btlUnitStatus_t *status = btlGetUnitStatus((s8)unit->index);
            s32 baseDamage = result->amount;
            s32 damage, delta, statusFlags;
            frmUnit_t *hitUnit;
            btlPartyRec_t *hitRecord;

            if (record->cmdMaskTableIndex == 1) {
                break;
            }
            damage = btlSkillMax(baseDamage, 1);
            btlSeqAddSetUnit(result->unit);
            btlSeqAddMoveCameraProc((s8)result->unit, 0x200);
            hitUnit = &frmUnitWork->unit[result->unit];
            hitRecord = btlGetUnitRec((s8)hitUnit->index);
            if (!(result->type & 0x40)) {
                frmCmdArgs_t args;
                s32 allowed;
                if ((hitUnit->unitsFlags & 0x1E) == 2) {
                    s32 scaled = (baseDamage * 4096) / 8;
                    baseDamage = btlSkillMax((scaled * 6) >> 12, 1);
                }
                args.mode = 1;
                damage = btlSkillMax(baseDamage, 1);
                args.unit = hitUnit->unit;
                args.skillTargetSide = 0;
                allowed = frmCheckUnitCmdAllowed(&args);
                if (allowed == 1) {
                    damage = btlSkillMax(baseDamage, allowed);
                    if (hitUnit->cmd == 3 && (u8)(hitRecord->cmdMaskTableIndex - 4) >= 2) {
                        s32 reduced = baseDamage / 4;
                        damage = reduced > 0 ? btlSkillMax(reduced, allowed) : allowed;
                    }
                }
            }
            delta = -damage;
            statusFlags = status->flags;
            if (delta + hitRecord->hp < 0) {
                delta = -hitRecord->hp;
            }
            if (statusFlags & 0x400) {
                damage = btlSkillMin(btlSkillMax(damage >> 3, 1), record->sp);
                delta = -damage;
            }

            if (kind == 4) {
                btlSeqAddReviveUnitProc(2);
                statusFlags = status->flags;
            } else if (kind == 29) {
                btlSeqAddReviveUnitProc(3);
                statusFlags = status->flags;
            } else if (kind == 30) {
                btlSeqAddReviveUnitProc(4);
                statusFlags = status->flags;
            } else if (kind == 31) {
                btlSeqAddReviveUnitProc(5);
                if (btlCheckEffectSkip() != 0 || btlCheckEffectSkipStub() != 0) {
                    btlSeqAddWait(30);
                } else {
                    btlSeqAddWaitEffect(5);
                    btlSeqAddWait(12);
                }
                statusFlags = status->flags;
            }

            if (statusFlags & 0x400) {
                btlSeqAddHpSpCost((s16)delta);
            } else {
                btlSeqAddHpSpRecover((s16)delta);
            }
            btlSeqCmdStartHpChangeProc((s16)damage, 0);
            if (btlCheckEffectSkip() != 0 || btlCheckEffectSkipStub() != 0) {
                btlSeqAddWait(6);
            } else {
                btlSeqAddWaitEffect(10);
            }
            if (status->flags & 0x400) {
                record->sp += delta;
            } else {
                record->hp += delta;
            }

            if (btlValueWork[btlActSkillId].act == 6 || btlValueWork[btlActSkillId].act == 12) {
                if (btlGetUnitRec((s8)unit->index)->cmdMaskTableIndex == 12) {
                    btlSeqAddAddItemProcC(0);
                    btlGetUnitRec((s8)unit->index)->cmdMaskTableIndex = 0;
                    frmUnitWork->unit[result->unit].statusValue = 0;
                }
            }
            hitEffect = 1;
        }
        break;
    case 7:
    case 9:
        btlActRecoverHpSp(kind == 9, unitIndex, result->amount);
        break;
    case 8:
        {
            btlPartyRec_t *record = btlGetUnitRec((s8)unit->index);
            s16 hp = result->amount;
            btlSeqAddSetUnit(result->unit);
            btlActRunSkillProc(hp);
            unit->hpMax += hp;
            record->hpMax += hp;
        }
        break;
    case 11:
        {
            btlPartyRec_t *record = btlGetUnitRec((s8)unit->index);
            s32 statusIndex = record->cmdMaskTableIndex;
            s32 mask = result->amount;
            s32 bit;
            for (bit = 1; bit != 13; bit++) {
                if (((mask >> bit) & 1) && bit == statusIndex) {
                    s32 order;
                    btlSeqAddSetUnit(result->unit);
                    btlSeqAddAddItemProcC(0);
                    if ((frmUnitWork->unit[result->unit].unitsFlags & 0x1E) == 2) {
                        btlSeqCmdSetEnemyHighlightProc();
                    }
                    btlSeqAddWait(3);
                    record->cmdMaskTableIndex = 0;
                    frmUnitWork->unit[result->unit].statusValue = 0;
                    for (order = btlActPos - 1; order >= 0; order--) {
                        if (btlGetActOrder()[order]->unit == (s8)result->unit) {
                            goto statusRemoved;
                        }
                    }
                    frmUnitWork->unit[result->unit].turnState = 0;
                    btlSeqAddAddItemProc(0);
statusRemoved:
                    if (bit == 1) {
                        goto nextResult;
                    }
                    break;
                }
            }
        }
        break;
    case 13:
        btlActSetAilment(result, (u8)*target, (u8)*units);
        break;
    case 14:
        {
            s32 stat = result->amount >> 8;
            s8 amount = result->amount;
            btlPartyRec_t *record = btlGetUnitRec((s8)unit->index);
            btlUnitStatus_t *status = btlGetUnitStatus((s8)frmUnitWork->unit[result->unit].index);
            if ((u8)stat < 5) {
                s32 original = record->statValues[stat];
                amount = btlSkillMin(original + amount, 99) - original;
            }
            switch (stat) {
            case 0:
                status->stBonus = amount;
                break;
            case 1:
                status->maBonus = amount;
                break;
            case 2:
                status->enBonus = amount;
                break;
            case 3:
                status->agBonus = amount;
                frmRollUnitSpeed(result->unit);
                break;
            case 4:
                status->luBonus = amount;
                break;
            case 5:
                status->mode = amount;
                break;
            case 6:
                status->modeB = amount;
                break;
            case 7:
                status->modeC = amount;
                break;
            case 8:
                status->modeD = amount;
                break;
            }
            btlSeqAddSetUnit(result->unit);
            btlSeqAddSetStatMod((s8)stat, amount);
        }
        break;
    case 15:
        {
            btlUnitStatus_t *status = btlGetUnitStatus((s8)unit->index);
            btlSeqAddSetUnit(result->unit);
            btlSeqAddSetStatMod(5, 1);
            btlSeqAddSetStatMod(6, 1);
            btlSeqAddSetStatMod(7, 1);
            btlSeqAddSetStatMod(8, 1);
            status->modeD = 1;
            status->mode = 1;
            status->modeB = 1;
            status->modeC = 1;
        }
        break;
    case 16:
        {
            frmUnit_t *removed;
            btlSeqAddSetUnit(unitIndex);
            btlSeqAddRemoveUnit();
            removed = &frmUnitWork->unit[result->unit];
            frmUnmarkEnableArea(removed->enableX, removed->enableZ, removed->modelWidth);
            btlGetUnitRec((s8)removed->index)->cmdMaskTableIndex = 1;
            btlGetUnitRec((s8)removed->index)->flags |= 0x10000;
            removed->unitsFlags |= 0x20;
            dead = 1;
        }
        break;
    case 17:
        if (btlActSkillId == 0x4E) {
            frmUnit_t *source = &frmUnitWork->unit[(u8)*units];
            if ((source->unitsFlags & 0x1E) == 2 && source->cmd == 1) {
                btlActPaySp(&source->unitsFlags);
                btlSeqAddWaitGaugeTasks();
                btlSeqAddWait(2);
            }
            btlActSetPostCmdUpdate(0);
        }
        btlSeqAddSetPhase(2);
        return;
    case 20:
        btlSeqAddHalveMoney(result->amount);
        break;
    case 22:
        btlSeqAddSetUnit(unitIndex);
        btlSeqAddApplyAilment(*units, result->amount);
        btlActApplyAilment(*units, result->unit, result->amount);
        if (result->amount == 0xB || result->amount == 0x13) {
            btlSeqAddSetUnit(result->unit);
            btlSeqAddMoveCameraProc((s8)result->unit, 0x200);
            btlSeqAddAddItemProcC(0x1D);
            btlSeqAddWait(30);
        }
        break;
    case 23:
        btlSeqAddSetUnit(unitIndex);
        btlSeqAddClearAilment(*units, result->amount);
        btlClearUnitAilment(result->unit, result->amount);
        break;
    case 32:
        btlActSetAilment(result, (u8)*target, (u8)*units);
        btlSeqAddReviveUnitProc(4);
        break;
    case 33:
        btlSeqCmdStartHpChangeProc(0, 0);
        break;
    case 34:
        btlSeqAddReviveUnitProc(5);
        break;
    default:
        goto checkDead;
    }

    unitIndex = result->unit;
    goto checkDead;
nextResult:
    result++;
    if ((s8)result->type != -1) {
        goto checkResult;
    }
finishTarget:
    if (!dead) {
        if (hitEffect == 1) {
            btlSeqAddStartEffectProcB(*target);
        }
        btlSeqAddSetUnit((u8)*target);
        btlSeqAddResetUnitAnim();
    }
    target++;
    if (*target != -1) {
        goto nextTarget;
    }
advanceList:
    list++;
    pass++;
    if (pass != 2) {
        goto nextList;
    }

    goto waitForEffects;

checkDead:
    if (btlActCheckUnitDead((s8)unitIndex, &dead, &down) == 1) {
        if ((btlGetUnitRec((s8)unit->index)->id & 0x1FF) == 0xBD) {
            goto waitForEffects;
        }
        goto finishTarget;
    }
    goto nextResult;

waitForEffects:
    btlSeqAddWaitEffect(10);
    btlSeqAddWaitGaugeTasks();
}
#else
INCLUDE_ASM(btlActRunSkill);
#endif

INCLUDE_ASM(btlActUseItemSkill);
INCLUDE_ASM(btlActCmd_Item);
INCLUDE_DATA(btlEnemyCmdSkillId);
INCLUDE_DATA(btlActDecideEnemyCmdFlagB);

INCLUDE_ASM(btlEnemyAiTableProcId6);
INCLUDE_ASM(btlEnemyAiTableProcId0);
INCLUDE_ASM(btlEnemyAiTableProcId1);
INCLUDE_ASM(btlActDecideEnemyCmdCalc);
INCLUDE_DATA(btlEnemyTargetTable);
INCLUDE_DATA(btlActPickEnemyTargetTable);
INCLUDE_DATA(btlActDecideEnemyCmdTable);

INCLUDE_ASM(btlActPickEnemyTarget);
INCLUDE_ASM(btlActPickEnemyTargetProc);
INCLUDE_ASM(btlActDecideEnemyCmdProc);
INCLUDE_DATA(btlEnemyAiTable);
INCLUDE_DATA(btlEnemyAiCountTable);

INCLUDE_ASM(btlActDecideEnemyCmd);
INCLUDE_ASM(btlAddStartActionCmdProc);
INCLUDE_ASM(btlActPickEnemyTargetSet);
INCLUDE_ASM(btlAddStartActionCmd);
INCLUDE_ASM(btlGetResistClass);
INCLUDE_ASM(btlCheckUnitInActResults);

s32 btlActStart_Estoma(s32 a1, s32 a2)
{
    return 0;
}

s32 btlActStart_R164(s32 a1, s32 a2, s32 a3)
{
    return 1;
}

s32 btlActStart_R165(s32 a1, s32 a2)
{
    return 1;
}

s32 btlActStart_R165Ret0(void)
{
    return 0;
}

s32 btlActStart_28Mansions(u8 *a1, u8 a2, u8 a3)
{
    return 1;
}

s32 btlActStart_OneOnOne(u8 *a1, u8 a2, u8 a3)
{
    return 0;
}

s32 btlActStart_WheelOfTime(u8 *a1, u8 a2, u8 a3)
{
    return 1;
}

INCLUDE_DATA(btlActItemFuncTable);
INCLUDE_DATA(btlActStartFuncTable);
INCLUDE_DATA(btlResistClassTable);
INCLUDE_DATA(btlAddActResultBufB);

INCLUDE_ASM(btlActRunItemFunc);
INCLUDE_ASM(btlActRunItemFuncRetProc);

s32 btlActRunItemFuncRet0(void)
{
    return 0;
}

INCLUDE_ASM(btlActRunItemFuncRetWait);

s32 btlAilmentApply_Tetrakarn(btlAilmentApplyTableWork_t *a1)
{
    btlAilmentApplyTableTetrakarn_t *tetrakarn;
    s32 turns;

    tetrakarn = a1->tetrakarn;
    tetrakarn->flags |= 1;
    turns = sysRand() % 5 + 4;
    tetrakarn->turns[0] = turns;
    return turns;
}

s32 btlAilmentApply_Makarakarn(btlAilmentApplyTableWork_t *a1)
{
  struct btlAilmentApplyTableTetrakarn_tag *tetrakarn;
  s32 result;

  tetrakarn = a1->tetrakarn;
  tetrakarn->flags |= 2u;
  result = (s32)sysRand() % 5 + 4;
  tetrakarn->turns[1] = result;
  return result;
}

s32 btlAilmentApply_Tetraja(btlAilmentApplyTableWork_t *a1)
{
    btlAilmentApplyTableTetrakarn_t *tetrakarn;
    s32 result;

    tetrakarn = a1->tetrakarn;
    result = tetrakarn->flags | 4;
    tetrakarn->flags = result;
    return result;
}

#ifdef NON_MATCHING
/* 8 of 7 words differ: gap closed (IS struct btlAilmentApplyTableTetrakarn_t); 8 words: retail keeps the work pointer in v0 (returned as &flags), ours puts it in v1 and adds a move */
s32 *btlAilmentApply_AlphaBlaster(btlAilmentApplyTableWork_t *a1)
{
    btlAilmentApplyTableTetrakarn_t *result;
    s32 flags;

    result = a1->tetrakarn;
    flags = result->flags;
    result->turns[3] = 8;
    result->flags = flags | 8;
    return &result->flags;
}
#else
INCLUDE_ASM(btlAilmentApply_AlphaBlaster);
#endif

INCLUDE_ASM(btlAilmentApply_OmegaCluster);
INCLUDE_ASM(btlAilmentApply_Diamai);

void btlAilmentApply_NopId6(s32 a1)
{
}

INCLUDE_ASM(btlAilmentApply_R146);

s32 btlAilmentApply_HolyGrail(btlAilmentApplyTableWork_t *a1)
{
    btlAilmentApplyTableTetrakarn_t *tetrakarn;
    s32 turns;

    tetrakarn = a1->tetrakarn;
    tetrakarn->flags |= 0x200;
    turns = sysRand() % 3 + 2;
    tetrakarn->turns[9] = turns;
    return turns;
}

s32 btlAilmentApply_DespairingDream(btlAilmentApplyTableWork_t *a1)
{
  struct btlAilmentApplyTableTetrakarn_tag *tetrakarn;
  s32 result;

  tetrakarn = a1->tetrakarn;
  tetrakarn->flags |= 0x400u;
  result = (s32)sysRand() % 3 + 2;
  tetrakarn->turns[10] = result;
  return result;
}

INCLUDE_ASM(btlAilmentApply_LonginusCopy);
INCLUDE_ASM(btlAilmentApply_NornsBlink);

s32 btlAilmentApplyTableSetId13(btlAilmentApplyTableWork_t *a1)
{
    btlAilmentApplyTableTetrakarn_t *tetrakarn;
    s32 result;

    tetrakarn = a1->tetrakarn;
    result = tetrakarn->flags | 8192;
    tetrakarn->flags = result;
    return result;
}

s32 btlAilmentApplyTableSetId14(btlAilmentApplyTableWork_t *a1)
{
    btlAilmentApplyTableTetrakarn_t *tetrakarn;
    s32 result;

    tetrakarn = a1->tetrakarn;
    result = tetrakarn->flags | 16384;
    tetrakarn->flags = result;
    return result;
}

s32 btlAilmentApply_MuscleDrink(btlAilmentApplyTableWork_t *a1)
{
    btlAilmentApplyTableTetrakarn_t *tetrakarn;
    s32 result;

    tetrakarn = a1->tetrakarn;
    result = tetrakarn->flags | 32768;
    tetrakarn->flags = result;
    return result;
}

#ifdef NON_MATCHING
/* 7 of 6 words differ: retail loads tetrakarn into v1 and moves it to v0 (result) after the flags load; both draft shapes (result var, direct |=) give v0 load first; tried 2 */
u32 *btlAilmentApplyTableSetId16(btlAilmentApplyTableWork_t *a1)
{
    a1->tetrakarn->flags |= 0x10000u;
    return &a1->tetrakarn->flags;
}
#else
INCLUDE_ASM(btlAilmentApplyTableSetId16);
#endif

#ifdef NON_MATCHING
/* 7 of 6 words differ: nonmatch 3 words: retail keeps the result in v0 (tetrakarn pointer, returned) and schedules the sw in the jr delay slot; the local result variable gets its own register and or/lui order differs */
u32 *btlAilmentApplyTableSetId17(btlAilmentApplyTableWork_t *a1)
{
    u32 *result;

    result = &a1->tetrakarn->flags;
    *result |= 0x20000u;
    return result;
}
#else
INCLUDE_ASM(btlAilmentApplyTableSetId17);
#endif

void btlAilmentApply_NopId18(s32 a1)
{
}

INCLUDE_ASM(btlAilmentApply_HolyLance);
INCLUDE_ASM(btlAilmentApplySetBit);
INCLUDE_DATA(btlAilmentApplyTable);

INCLUDE_ASM(btlActApplyAilment);
INCLUDE_ASM(btlClearUnitAilment);

void btlAilmentTurn_Tetrakarn(s32 a1)
{
}

void btlAilmentTurn_Makarakarn(s32 a1)
{
}

void btlAilmentTurn_Tetraja(s32 a1)
{
}

INCLUDE_ASM(btlAilmentHealTurn);
INCLUDE_ASM(btlAilmentTurn_Diamai);

void btlAilmentTurn_NopId7(s32 a1)
{
}

void btlAilmentTurn_NornsBlink(btlAilmentTurnDiamaiWork_t *a1)
{
    btlAilmentTurnNornsBlinkWork_t *ptr;

    a1->ptr->count--;
    btlSeqAddSetAilmentTurns(12, -1);
    ptr = a1->ptr;
    if (ptr->count <= 0) {
        ptr->flags &= ~0x1000;
        btlSeqAddClearAilment(a1->value, 12);
    }
}

void btlAilmentTurn_NopId13(s32 a1)
{
}

void btlAilmentTurn_NopId14(s32 a1)
{
}

void btlAilmentTurn_MuscleDrink(s32 a1)
{
}

void btlAilmentTurn_NopId16(s32 a1)
{
}

void btlAilmentTurn_NopId17(s32 a1)
{
}

void btlAilmentTurn_NopId18(s32 a1)
{
}

void btlAilmentTurn_HolyLance(s32 a1)
{
}

void btlAilmentTurn_NopId20(s32 a1)
{
}

INCLUDE_DATA(btlAilmentSkillIds);

#ifdef NON_MATCHING
/* 8 aligned diffs: luck and rate register allocation and scheduling */
s32 btlCalcAilmentHit(s32 kind, u8 *skill, s8 index, s8 index2)
{
    return btlCalcAilmentHitCore(index, index2, skill, kind);
}
#else
INCLUDE_ASM(btlCalcAilmentHit);
#endif

INCLUDE_DATA(lit_JtblAddActResult_08c0042c);

INCLUDE_ASM(btlAddActResult);

s32 btlActItem_Ohnusa(u8 *a1, s8 a2, s8 a3)
{
    return btlAddActResult(2, a1, a2, a3, 11, 72);
}

s32 btlActItem_EnergyDrink(u8 *a1, u8 a2, u8 a3)
{
    return btlAddActResult(2, a1, a2, a3, 11, 1296);
}

s32 btlActItem_Tranquilizer(u8 *a1, u8 a2, u8 a3)
{
    return btlAddActResult(2, a1, a2, a3, 11, 516);
}

INCLUDE_DATA(lit_InitActItemSpiritRib_08c004ac);

INCLUDE_ASM(btlActItem_SpiritRib);
INCLUDE_ASM(btlActItem_Soma);

s32 btlActItem_MiracleSoda(u8 *a1, s8 a2, s8 a3)
{
  btlAddActResult(2, a1, a2, a3, 11, 1920);
  return 0;
}

INCLUDE_DATA(lit_InitFuncIs0894d7b0_08c004b4);
INCLUDE_DATA(lit_InitFuncIs0894d7b0_08c004b8);

#ifdef NON_MATCHING
/* Different percentage loop layout, stack frame and register allocation (104 aligned words). */
void btlActCalcItemEffect(u8 *skill, s8 user, s8 index, s32 mode)
{
    struct {
        union {
            u32 word;
            s16 value[2];
        } kinds, amounts;
        const s16 *itemAmounts[2];
    } effect;
    itemRec_t *item = datGetItemRec((u16)btlActSkillId & 0x7FF);
    btlPartyRec_t *unit;
    s32 i, offset;

    {
        u8 slot = index;
        frmUnit_t *target = &frmUnitWork->unit[slot];
        effect.kinds.word = lit_InitFuncIs0894d7b0_08c004b8;
        effect.amounts.word = lit_InitFuncIs0894d7b0_08c004b4;
        effect.itemAmounts[0] = &item->statAdd0;
        effect.itemAmounts[1] = &item->statAdd2;
        unit = btlGetUnitRec(target->index);
    }
    if (mode == 0) {
        goto direct;
    }
    if (mode == 1) {
        goto scaled;
    }
apply:
    offset = 0;
    do {
        s16 *amounts = (s16 *)((u8 *)effect.amounts.value + offset);
        s16 *kinds = (s16 *)((u8 *)effect.kinds.value + offset);
        s16 amount = *amounts;
        offset += sizeof(s16);
        if (amount != 0) {
            btlAddActResult(2, skill, user, index, *kinds, amount);
        }
    } while (offset != sizeof(effect.kinds.value));
    return;

direct:
    {
        const s16 **source = effect.itemAmounts;
        const s16 *value = *source;
        s16 *amount = effect.amounts.value;
        for (;;) {
            source++;
            *amount++ = *value;
            if (source == effect.itemAmounts + 2) {
                goto apply;
            }
            value = *source;
        }
    }
scaled:
    i = 0;
    do {
        s16 amount = *effect.itemAmounts[i];
        s32 product;
        if (amount == 0) {
            continue;
        }
        if (i == 0) {
            product = unit->gameRec.hpMax * amount;
        } else {
            product = unit->gameRec.spMax * amount;
        }
        {
            s16 restored = product / 100;
            effect.amounts.value[i] = restored < 1 ? 1 : restored;
        }
    } while (++i < 2);
    goto apply;
}
#else
INCLUDE_ASM(btlActCalcItemEffect);
#endif

INCLUDE_ASM(btlActUseItemProc);
INCLUDE_ASM(btlActUseItemProcB);
INCLUDE_ASM(btlActUseItem);
INCLUDE_ASM(btlActStart_WheelOfFortune);
INCLUDE_DATA(lit_JtblActStartNornsBlink_08c004bc);

INCLUDE_ASM(btlActStart_NornsBlink);

s32 btlActStart_PanaceasBlessing(u8 *a1, s8 a2, s8 a3)
{
    btlAddActResult(2, a1, a2, a3, 11, -3);
    return 1;
}

s32 btlActStart_Mediamai(u8 *a1, signed char a2, signed char a3)
{
  btlAddActResult(2, a1, a2, a3, 22, 7);
  return 1;
}

s32 btlActStart_Diamai(u8 *a1, s8 a2, s8 a3)
{
    btlAddActResult(2, a1, a2, a3, 22, 5);
    return 1;
}

INCLUDE_ASM(btlActStartDiamaiProc);
INCLUDE_ASM(btlActStart_Armageddon);
INCLUDE_ASM(btlActStart_DeathsRoulette);
INCLUDE_ASM(btlActStart_HighEndCrusher);
INCLUDE_ASM(btlActStart_LowEndBreaker);
INCLUDE_ASM(btlActStart_AllOne);
INCLUDE_ASM(btlActStart_Trimurti);
INCLUDE_ASM(btlActStart_DevilsReels);
INCLUDE_ASM(btlActStart_Ohm);
INCLUDE_ASM(btlActStart_LonginusCopy);
INCLUDE_ASM(btlActStart_Megaton);
INCLUDE_ASM(btlActStart_Kamikaze);
INCLUDE_ASM(btlActStart_PowerSlash);
INCLUDE_ASM(btlActStart_Pralaya);
INCLUDE_ASM(btlActStart_DespairingDream);
INCLUDE_ASM(btlActStart_HolyGrail);
INCLUDE_ASM(btlActStart_Prophecy);
INCLUDE_ASM(btlActStart_HulaOfMisfortune);

s32 btlActStart_R146(u8 *a1, signed char a2, signed char a3)
{
  btlAddActResult(2, a1, a2, a3, 22, 8);
  return 0;
}

INCLUDE_ASM(btlActStart_Escape);

s32 btlActStart_R144(u8 *a1, u8 a2, u8 a3)
{
    return 0;
}

INCLUDE_ASM(btlActStart_R142);

INCLUDE_DATA(btlActRandomAilmentTable);

s32 btlActStart_Mephistopheles(u8 *a1, s8 a2, s8 a3)
{
    s32 r;

    r = sysRand();
    btlAddActResult(2, a1, a2, a3, 13, 1 << btlActRandomAilmentTable[r % 7]);
    return 1;
}

INCLUDE_ASM(btlActStart_OmegaCluster);
INCLUDE_ASM(btlActStart_Hieroglyphein);
INCLUDE_DATA(btlAlphaBlasterResult);

INCLUDE_ASM(btlActStart_AlphaBlaster);
INCLUDE_ASM(btlActStart_Trafuri);
INCLUDE_ASM(btlActStart_Diarahan);
INCLUDE_ASM(btlActStart_Makarakarn);
INCLUDE_ASM(btlActStart_Tetrakarn);
INCLUDE_ASM(btlActStart_Tetraja);
INCLUDE_ASM(btlActStart_Dekaja);
INCLUDE_ASM(btlActStart_Sukukaja);
INCLUDE_ASM(btlActStart_Samakaja);
INCLUDE_ASM(btlActStart_Makakaja);
INCLUDE_ASM(btlActStart_Rakukaja);
INCLUDE_ASM(btlActStart_Tarukaja);
INCLUDE_ASM(btlCalcEnSkillAttack);
INCLUDE_ASM(btlCalcEnSkillAttackProc);
INCLUDE_ASM(btlCalcMagicSkillAttack);

s32 btlActStart_R154(u8 *a1, u8 a2, u8 a3)
{
    return 0;
}

s32 btlActStart_R156(s32 a1, s32 a2)
{
    return 0;
}

s32 btlActStart_R163(u8 *a1, u8 a2, u8 a3)
{
    return 0;
}

INCLUDE_ASM(btlActApplyTargets);
INCLUDE_ASM(btlActStart_BraveDance);

s32 btlActStart_DarkGrandCross(u8 *a1, s8 a2, s8 a3)
{
    s32 r;

    r = sysRand();
    btlAddActResult(2, a1, a2, a3, 13, 1 << btlActRandomAilmentTable[r % 7]);
    return 1;
}

void btlAilmentTurn_R146(btlAilmentTurnDiamaiWork_t *a1)
{
    btlAilmentTurnNornsBlinkWork_t *ptr;

    a1->ptr->r146Turns--;
    btlSeqAddSetAilmentTurns(8, -1);
    ptr = a1->ptr;
    if (ptr->r146Turns <= 0) {
        ptr->flags &= ~0x100;
        btlSeqAddClearAilment(a1->value, 8);
    }
}

void btlAilmentTurn_HolyGrail(btlAilmentTurnDiamaiWork_t *a1)
{
    btlAilmentTurnNornsBlinkWork_t *ptr;

    a1->ptr->holyGrailTurns--;
    btlSeqAddSetAilmentTurns(9, -1);
    ptr = a1->ptr;
    if (ptr->holyGrailTurns <= 0) {
        ptr->flags &= ~0x200;
        btlSeqAddClearAilment(a1->value, 9);
    }
}

INCLUDE_ASM(btlAilmentTurn_DespairingDream);
INCLUDE_ASM(btlAilmentTurn_LonginusCopy);
INCLUDE_ASM(btlCalcPhysSkillAttack);
INCLUDE_DATA(btlNormalAttackSkillId);

INCLUDE_ASM(btlCalcNormalAttack);

s32 btlCalcSkillAttack(s32 kind, u8 *skill, s8 attacker, s8 target)
{
    s32 result = 0;
    s32 attackerIndex = attacker;
    s32 targetIndex = target;

    switch (kind) {
    case 1:
        result = btlCalcAilmentSkillAttack(skill, attacker, target);
        break;
    case 0:
        return btlCalcMagicSkillAttack(skill, attackerIndex, targetIndex);
    case 5:
        return btlActUseItem(skill, attackerIndex, targetIndex);
    case 4:
        return btlCalcNormalAttack(skill, attackerIndex, targetIndex);
    case 3:
        return btlCalcEnSkillAttack(skill, attackerIndex, targetIndex);
    case 2:
        return btlCalcPhysSkillAttack(skill, attackerIndex, targetIndex);
    }
    return result;
}

#ifdef NON_MATCHING
/* Resistance argument widths, summation-loop layout and register allocation differ (141 positional words differ; 143 vs 142 words). */
s32 btlActCalcSkillDamage(s32 scale, u8 *skill, s8 attacker, s8 target)
{
    s32 totalEn = 0;
    s32 count = 0;
    s32 resist = btlGetResistLevel(2, attacker, target, skill[0]);
    s8 *members = btlStartActionPtrC.members;
    s32 member = *members & 0xFF;
    s8 *scan = members;
    s16 type;
    u8 rate;
    s32 damage;
    s32 result;
    u8 *ailment;

    if ((s8)member != -1) {
        do {
            count++;
        } while (*++scan != -1);
        totalEn = btlSumActiveEn(members, count, member);
    }

    if (resist == 6) {
        type = 31;
    } else {
        type = ((u8)(resist - 11) < 2) ? 30 : 3;
    }
    rate = btlGetResistDamageRate(resist);
    damage = (totalEn / count) * scale;
    damage = damage > 1 ? damage : 1;
    result = btlAddActResult(2, skill, attacker, target, type, btlRollDamage(damage, rate));
    if (result != 1)
        return 1;
    if (frmCheckUnitSpecial(target) == result && ((btlValueWork[btlActSkillId].castFlags >> 4) & 2))
        return 1;
    ailment = &skill[3];
    if (*ailment == 0)
        return 1;
    if (btlCalcAilmentHit(btlGetActDamageKind((btlGetActDamageKindWork_t *)ailment), ailment, attacker, target) == 1)
        btlCalcSkillAttack(btlGetActDamageKind((btlGetActDamageKindWork_t *)ailment), ailment, attacker, target);
    return 1;
}
#else
INCLUDE_ASM(btlActCalcSkillDamage);
#endif

s32 btlActStart_LastQuake(u8 *a1, s8 a2, s8 a3)
{
    return btlActCalcSkillDamage(12, a1, a2, a3);
}

s32 btlActStart_BlazingBurst(u8 *a1, s8 a2, s8 a3)
{
    return btlActCalcSkillDamage(8, a1, a2, a3);
}

INCLUDE_ASM(btlActStart_MegaBlaze);
INCLUDE_ASM(btlActStart_IceCrush);
INCLUDE_DATA(btlStitiUnitOrder);
INCLUDE_DATA(D_08C79B8E);

INCLUDE_ASM(btlActStart_Stiti);
INCLUDE_ASM(btlActStart_Happy7);

s32 btlActItem_MuscleDrink(u8 *skill, s8 user, s8 index)
{
    s16 original = -1;
    frmUnit_t *unit = &frmUnitWork->unit[(u8)index];
    btlPartyRec_t *target = btlGetUnitRec(unit->index);
    btlUnitStatus_t *status = btlGetUnitStatus(unit->index);

    if (!(status->flags & 0x8000)) {
        s16 oldMax = target->gameRec.hpMax;
        s32 scaled = oldMax * 120 / 100;
        s32 newMax = scaled < 999 ? scaled : 999;
        s16 gain = newMax - oldMax;

        if (oldMax != newMax) {
            target->gameRec.hpMax = oldMax + gain;
            btlAddActResult(2, skill, user, index, 8, gain);
            btlAddActResult(0, skill, user, index, 22, 15);
            original = oldMax;
            status->flags |= 0x80;
        }
    }
    btlMuscleDrinkHeal(skill, user, index);
    if (original != -1) {
        target->gameRec.hpMax = original;
    }
    return 0;
}

INCLUDE_ASM(btlAilmentApply_Mediamai);

#ifdef NON_MATCHING
/* Saved-register allocation, SetUnit load signedness, and filter exit layout differ (37 words). */
void btlAilmentTurn_AlphaBlaster(s32 unused)
{
    frmCmdArgs_t args;
    s8 affected[32];
    u8 units[32];
    s32 count;

    args.unit = -1;
    args.flag = 2;
    args.skillTargetSide = -1;
    args.list = units;
    count = frmGetLivingUnitList(&args);
    btlGatherAlphaBlasterUnits(units, count, affected);
    btlApplyAlphaBlaster(affected);
}
#else
INCLUDE_ASM(btlAilmentTurn_AlphaBlaster);
#endif

INCLUDE_ASM(btlAilmentTurn_OmegaCluster);
INCLUDE_DATA(btlAilmentTurnTable);

INCLUDE_ASM(btlActUpdateAilments);
INCLUDE_ASM(btlAilmentTurn_Mediamai);
INCLUDE_DATA(btlActStartR150ValueB);

INCLUDE_ASM(btlActStart_R150);
INCLUDE_ASM(btlActStart_R149);
INCLUDE_ASM(btlActStart_Suristi);
INCLUDE_ASM(btlActStart_Recarmdra);
INCLUDE_ASM(btlActStart_HellishWar);
INCLUDE_ASM(btlActHitFiveRandomTargets);
INCLUDE_ASM(btlActCalcSkillAilment);
INCLUDE_DATA(btlBloodyHoneymoonPairs);

INCLUDE_ASM(btlActStart_BloodyHoneymoon);
INCLUDE_ASM(btlActStart_BinalStrike);
INCLUDE_ASM(btlActRandomAilment);
INCLUDE_ASM(btlActStart_Master18);

s32 btlActStart_Frenzy(u8 *a1, char a2, char a3)
{
    s32 r;

    r = sysRand();
    btlActRandomAilment(r % 3 + 6, a1, a2, a3, 1);
    return 0;
}

s32 btlActStart_SwiftStrike(u8 *a1, char a2, char a3)
{
    s32 r;

    r = sysRand();
    btlActRandomAilment(r % 3 + 5, a1, a2, a3, 1);
    return 0;
}

INCLUDE_ASM(btlActStart_VrilBlitz);

s32 btlActStart_Shouchikubai(u8 *skill, u8 index, u8 index2)
{
    s8 target = index2;
    s8 attacker = index;
    s32 roll = sysRand() % 4;
    s32 ranks[4] = { 1, 2, 2, 3 };

    switch (roll) {
    case 0:
        btlActCalcSkillAilment(btlShouchikubaiData_0, attacker, target);
        break;
    case 1:
    case 2:
        btlActCalcSkillAilment(btlShouchikubaiData_1, attacker, target);
        break;
    case 3:
        btlShouchikubaiRestoreHp(target, attacker, skill);
        btlAddActResult(2, skill, attacker, target, 11, -5);
        break;
    }
    btlAddActResult(2, skill, attacker, target, 5, ranks[roll]);
    return 1;
}

INCLUDE_DATA(btlCrossFortuneAilmentBits);

INCLUDE_ASM(btlActStart_CrossFortune);
INCLUDE_ASM(btlActStartCrossFortuneProc);
INCLUDE_ASM(btlActStart_Recarm);
INCLUDE_ASM(btlActStart_Samarecarm);
INCLUDE_ASM(btlActStartSamarecarmProc);
INCLUDE_ASM(btlActHitTarget);

#ifdef NON_MATCHING
/* 55 of 54 words differ: retest */
s32 btlActStart_ReminiscenceWave(u8 *act, s8 index, s8 index2)
{
    btlCalcSkillAttack(btlGetActDamageKind(act), act, index, index2);
    if (btlGetUnitRec(frmUnitWork->unit[(u8)index2].index)->id == 2 && btlCalcAilmentHit(1, act, index, index2) == 1) {
        btlAddActResult(0, act, index, index2, 13, 256);
    }
    return 1;
}
#else
INCLUDE_ASM(btlActStart_ReminiscenceWave);
#endif

INCLUDE_ASM(btlActStart_DelusionChanneling);
INCLUDE_ASM(btlActStart_LifeDrain);
INCLUDE_ASM(btlActStart_ExplosiveGetaway);
INCLUDE_ASM(btlActStart_HolyLance);
INCLUDE_ASM(btlActStart_SealsRaid);
INCLUDE_ASM(btlActHitRandomTargets);

#ifdef NON_MATCHING
/* 6 aligned diffs: second attacker byte extension and exchanged count/index saved registers */
s32 btlActStart_DeathSpirit(u8 *skill, u8 index)
{
    btlGetActDamageKindWork_t effects[4];
    frmCmdArgs_t args;
    u8 units[32];
    s8 attacker = index;
    u8 param = skill[2];
    u8 *unit = units;
    s32 count, targetCount;
    s8 *targets;
    s8 *scan;

    effects[0].id = 6;
    effects[0].value = 1;
    effects[0].param = param;
    effects[1].id = 7;
    effects[1].value = 1;
    effects[1].param = param;
    effects[2].id = 8;
    effects[2].value = 1;
    effects[2].param = param;
    effects[3].id = 9;
    effects[3].value = 1;
    effects[3].param = param;
    args.unit = *btlStartActionPtrC.members;
    args.flag = 2;
    args.skillTargetSide = -1;
    args.list = unit;
    count = frmGetLivingUnitList(&args);
    if (count > 0) {
        u8 *end = unit + count;
        do {
            frmUnit_t *pool = frmUnitWork->unit;
            frmUnit_t *candidate = &pool[*unit];
            frmUnit_t *member = &pool[(u8)*btlStartActionPtrC.members];
            s8 target;

            if ((candidate->unitsFlags & 0x1E) != (member->unitsFlags & 0x1E)) {
                continue;
            }
            if (btlGetUnitStatus(candidate->index)->modeD != 1) {
                continue;
            }
            target = *unit;
            btlAddActResult(2, skill, target, target, 0x8E, 0x802);
        } while (end != ++unit);
    }

    targets = btlStartActionPtrC.targets;
    scan = targets;
    for (targetCount = 0; *scan != -1; targetCount++, scan++) {
    }
    if (targetCount > 0) {
        s32 i = 0;
        do {
            btlGetActDamageKindWork_t *effect = &effects[sysRand() & 3];
            s8 target = *targets;
            s32 kind = btlGetActDamageKind(effect);

            btlCalcSkillAttack(kind, (u8 *)effect, attacker, target);
            targets++;
        } while (targetCount != ++i);
    }
    return 0;
}
#else
INCLUDE_ASM(btlActStart_DeathSpirit);
#endif

INCLUDE_ASM(btlActStart_Ragnarok);
