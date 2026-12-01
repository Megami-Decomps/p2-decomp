#include "common.h"
#include "battle/btlAttack.h"
#include "battle/btlOrder.h"
#include "section/bss_0001.h"

INCLUDE_ASM(btlStartAction);
INCLUDE_ASM(btlGetSkillKind);
INCLUDE_ASM(btlCheckSkillAnyTarget);
INCLUDE_ASM(btlCheckEventBattle);

s32 btlCheckEventBattleRet0(void)
{
    return 0;
}

INCLUDE_ASM(btlGetSkillDamageKind);
INCLUDE_ASM(btlGetActDamageKind);
INCLUDE_ASM(btlRollDamage);
INCLUDE_ASM(btlRollRankExp);
INCLUDE_ASM(btlCalcAttackDamage);
INCLUDE_ASM(btlCalcPhysSkillDamage);
INCLUDE_ASM(btlCalcMagicDamage);
INCLUDE_ASM(btlCalcMagicDamageRate);
INCLUDE_ASM(btlRollHit);
INCLUDE_ASM(btlRollCritical);
INCLUDE_ASM(btlRollAilment);
INCLUDE_ASM(btlCalcFixedDamage);
INCLUDE_ASM(btlCheckEscape);
INCLUDE_ASM(btlScaleByRate);
INCLUDE_ASM(btlGetResistKind);
INCLUDE_ASM(btlGetResistDamageRate);
INCLUDE_ASM(btlGetUnitStatus);

void btlSetUseBackupRecs(s32 enable)
{
    btlUseBackupRecs = enable;
}

INCLUDE_ASM(btlGetUnitRec);
INCLUDE_ASM(btlGetPersonaRec);
INCLUDE_ASM(btlGetMemberRec);
INCLUDE_ASM(btlFindMemberSlot);
INCLUDE_ASM(btlBackupUnitRecs);
INCLUDE_ASM(btlInitUnitStatus);
INCLUDE_ASM(btlGetUnitSt);
INCLUDE_ASM(btlGetUnitMa);
INCLUDE_ASM(btlGetUnitEn);
INCLUDE_ASM(btlGetUnitAg);
INCLUDE_ASM(btlGetUnitLu);
INCLUDE_ASM(btlGetUnitAttack);
INCLUDE_ASM(btlGetUnitDefense);
INCLUDE_ASM(btlGetUnitMagicAttack);
INCLUDE_ASM(btlGetUnitMagicDefense);
INCLUDE_ASM(btlGetResistLevel);
INCLUDE_ASM(btlGetMemberAttackAttr);
INCLUDE_ASM(btlGetUnitAttackAttr);
INCLUDE_ASM(btlInitAllUnitStatus);
INCLUDE_ASM(btlFreeBgmBuffer);
INCLUDE_ASM(btlLoadBgm);
INCLUDE_ASM(btlStartBgm);

void btlResumeBgm(void)
{
    btlGetScratchBufNopB(sndFadePreRetProc(btlBgmSlot[0], 0));
}

#ifdef NON_MATCHING
/* 4 of 10 words differ: nonmatch 5: sndStop takes the sndFadePreRetProc result (move a0,v0); header sndStop(void) blocks it (proto_fixes.tsv). Draft once fixed: sndStop(sndFadePreRetProc(btlBgmSlot[0], 0)) */
void btlStopBgm(void)
{
    sndFadePreRetProc(btlBgmSlot[0], 0);
    sndStop();
}
#else
INCLUDE_ASM(btlStopBgm);
#endif

INCLUDE_ASM(btlFadeOutBgm);

s32 btlGetBgmFlag(void)
{
    return btlBgmFlag;
}

INCLUDE_ASM(btlPauseBgm);
INCLUDE_ASM(btlClearBgmFlag);
INCLUDE_ASM(btlSetBgmFlag);

void btlSetPadMoveSe(s32 enable)
{
    btlPadMoveSeEnabled = enable;
}

void btlSetPadSe(s32 enable)
{
    btlPadSeEnabled = enable;
}

INCLUDE_ASM(btlPlayPadSeAlt);
INCLUDE_ASM(btlPadCheck);
INCLUDE_ASM(btlPadClearKey);
INCLUDE_ASM(btlPadGetRepeat);
INCLUDE_ASM(btlGetCursorSlot);
INCLUDE_ASM(btlSetCursorSlot);
INCLUDE_ASM(btlLoadCursorSlot);
INCLUDE_ASM(btlStoreCursorSlot);
INCLUDE_ASM(btlPadCheckPress);
INCLUDE_ASM(btlPadCheckRepeat);
INCLUDE_ASM(btlPadCheckHold);
INCLUDE_ASM(btlPlayPadSe);
INCLUDE_ASM(btlSetUseItem);
INCLUDE_ASM(btlCheckItemConsumed);
INCLUDE_ASM(btlGetUseItemRec);
INCLUDE_ASM(btlGetItemSkill);
INCLUDE_ASM(btlGetItemTargetType);
INCLUDE_ASM(btlGetItemTargetSide);
INCLUDE_ASM(btlInitItemCounts);
INCLUDE_ASM(btlDisableLocalItemCounts);
INCLUDE_ASM(btlEnableLocalItemCounts);
INCLUDE_ASM(btlGetItemCount);
INCLUDE_ASM(btlCheckItemPersona);
INCLUDE_ASM(btlUpdateEquipByFlag);
INCLUDE_ASM(btlAddItemCount);
INCLUDE_ASM(btlInitDrawOrder);
INCLUDE_ASM(btlSetDrawOrder);
INCLUDE_ASM(btlClearDrawOrder);

void btlClearDrawOrderNop(void)
{
}

INCLUDE_ASM(btlInitEffects);
INCLUDE_ASM(btlSetEffectStep);
INCLUDE_ASM(btlFreeEffect);
INCLUDE_ASM(btlAddEffectFunc);
INCLUDE_ASM(btlAllocEffect);
INCLUDE_ASM(btlCountEffects);
INCLUDE_ASM(btlCheckEffectActive);
INCLUDE_ASM(btlScaleEffectColor);
INCLUDE_ASM(btlForEachEffect);
INCLUDE_ASM(btlDrawEffects);
INCLUDE_ASM(btlCheckNoEscapeArea);
