#include "common.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/frmForm.h"
#include "contact/comCmd.h"
#include "contact/comUnitLists.h"
#include "field/fldQuest.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"
#include "shop/shopMain.h"

static inline void comInitUnitListArgs(frmCmdArgs_t *args, s8 slot, s16 mode, s16 kind)
{
    args->unit = slot;
    args->cmdMaskTableIndex = kind;
    args->mode = mode;
}

INCLUDE_ASM(comBuildUnitLists);
INCLUDE_ASM(comCompareUnitListMaxCalc);
INCLUDE_ASM(comCompareUnitListMax);
INCLUDE_ASM(comResetUnitObjs);
INCLUDE_ASM(comCmdSTTSCHGProcB);
INCLUDE_ASM(comGetUnitCmdList);
INCLUDE_ASM(comRollEnemyItemDrop);
INCLUDE_ASM(comCheckUnitSelectable);
INCLUDE_ASM(comCheckUnitStatus);
INCLUDE_ASM(comStartUnitHpChange);
INCLUDE_ASM(comStartUnitHpChangeProc);

s32 btlEcmSetUnitStatusAnim(void)
{
    return frmSetUnitStatusAnim();
}

INCLUDE_ASM(btlEcmSetUnitStatusAnimProc);
INCLUDE_ASM(btlEcmSetUnitStatusAnimRetSet);

s32 btlEcmSetUnitStatusAnimRet0(void)
{
    return 0;
}

void btlEcmSetUnitStatusAnimNop(void)
{
}

INCLUDE_ASM(comGetTargetUnits);
INCLUDE_ASM(comInitUnitLists);

#ifdef NON_MATCHING
/* 31 aligned differences: saved index registers and split shadow-release epilogue */
void comInitUnitListsProc(s8 index)
{
    union {
        frmCmdArgs_t cmd;
        btlPlaceFormationUnitsWork_t pos;
    } args;
    s32 indexWord = index;
    frmUnit_t *unit = &frmUnitWork->unit[(u8)indexWord];
    u16 flags = unit->unitsFlags;
    btlPartyRec_t *record = &btlPartyRec[(s8)unit->index];
    s32 mode = record->gameRec.cmdMaskTableIndex;
    u16 unitId = record->gameRec.id;
    s8 shadowIndex;
    s8 listIndex;
    u32 modeFlag;

    if (!(flags & 1) || (flags & 0x20) || mode == 1) {
        return;
    }
    modeFlag = 1U << ((u32)mode & 31);
    if (__builtin_expect((u8)mode < 16, 0)) {
        goto applyMode;
    }
    shadowIndex = (s8)indexWord;
useShadowIndex:
    listIndex = shadowIndex;
updateShadow:
    if (__builtin_expect(gwGetMoneyCalc(unitId) != 0, 1)) {
        comInitUnitListArgs(&args.cmd, listIndex, 1, 13);
        frmGetUnitPosSet(&args.pos);
        frmCreateShadowObj(shadowIndex);
        return;
    }
    comInitUnitListArgs(&args.cmd, listIndex, 2, 13);
    frmGetUnitPosSetB(&args.pos);
    frmFreeUnitEffectSprs(shadowIndex);
    return;

applyMode:
    listIndex = (s8)indexWord;
    if (modeFlag & 0xE4C1) {
        goto initializeSpeed;
    }
    shadowIndex = (s8)indexWord;
    if (!(modeFlag & 0x1B36)) {
        goto useShadowIndex;
    }
    listIndex = (s8)indexWord;
    args.cmd.mode = 1;
    args.cmd.unit = listIndex;
    args.cmd.cmdMaskTableIndex = mode;
    if (args.cmd.cmdMaskTableIndex == 13) {
        goto markPosition;
    }
    frmRollUnitSpeedNopProcC(&args.cmd);
    shadowIndex = listIndex;
    goto updateShadow;

initializeSpeed:
    comInitUnitListArgs(&args.cmd, listIndex, 1, 0);
    shadowIndex = listIndex;
    frmRollUnitSpeedNopProcC(&args.cmd);
    if (comCheckTargetListed(unitId)) {
        args.cmd.cmdMaskTableIndex = 14;
        args.cmd.mode = 1;
        args.cmd.unit = listIndex;
        frmRollUnitSpeedNopProcC(&args.cmd);
    }
    goto updateShadow;

markPosition:
    frmGetUnitPosSet(&args.pos);
    frmCreateShadowObj(listIndex);
    shadowIndex = listIndex;
    goto updateShadow;
}
#else
INCLUDE_ASM(comInitUnitListsProc);
#endif

INCLUDE_ASM(comCmdICONRESETProc);
INCLUDE_ASM(comGetUnitName);
INCLUDE_ASM(comGetArcana);
INCLUDE_ASM(gwGetDemonArcanaName);
INCLUDE_ASM(gwCheckItemCountMax);
INCLUDE_ASM(gwGetItemCount);
INCLUDE_ASM(gwAddItem);
INCLUDE_ASM(gwGetItemMesName);
INCLUDE_ASM(gwCheckMoneyMax);

s32 gwGetMoney()
{
  return sysGameWork.money;
}

INCLUDE_ASM(comAddMoney);
INCLUDE_ASM(comCmdMXCNTJMPGet);
INCLUDE_ASM(gwGetMoneyCalc);
INCLUDE_ASM(fldGetLocationRun);
INCLUDE_ASM(fldGetLocation);

s32 fldGetLocationCalc(const void *a, const void *b)
{
    u32 v2 = *(const u16 *)a;
    u32 v3 = *(const u16 *)b;

    if (v2 < v3) {
        return 1;
    }
    if (v2 > v3) {
        return -1;
    }
    return 0;
}

INCLUDE_ASM(comAddCancelId);
