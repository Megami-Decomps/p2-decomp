#include "common.h"
#include "battle/btlAttack.h"
#include "battle/btlCamera.h"
#include "battle/btlMenuOp.h"
#include "battle/btlText.h"
#include "battle/frmForm.h"
#include "section/bss_0001.h"

INCLUDE_ASM(btlUpdateSeq);

s32 btlCheckInfoBarTimer(void)
{
    return btlInfoBarTimer[0] != 0;
}

void btlCheckInfoBarTimerNop(void)
{
}

INCLUDE_ASM(btlDebugInit);
INCLUDE_ASM(btlDebugUpdate);

void btlDebugUpdateNop(void)
{
}

INCLUDE_ASM(btlGetSkillTargetSide);

s32 btlGetForcedTarget(void)
{
    return -1;
}

s32 btlUnitFilter(u8 unit)
{
    return 0;
}

INCLUDE_ASM(btlCheckFilteredUnits);
INCLUDE_ASM(btlGetCursorMemory);
INCLUDE_ASM(btlSetCursorMemory);
INCLUDE_ASM(btlShowMesWait);
INCLUDE_ASM(btlClearCursorMemory);
INCLUDE_ASM(btlSelectTarget);
INCLUDE_ASM(btlMenuInit);
INCLUDE_ASM(btlMenuUpdate);
INCLUDE_ASM(btlMenuOpen);
INCLUDE_ASM(btlMenuOp_MoveVert);
INCLUDE_ASM(btlMenuOp_MoveHorz);
INCLUDE_ASM(btlMenuOp_CloseOnCheck);
INCLUDE_ASM(btlMenuOp_Back);
INCLUDE_ASM(btlMenuOp_OpenOnKey);
INCLUDE_ASM(btlMenuOp_OpenOnValue);
INCLUDE_ASM(btlMenuOp_CloseOnKey);
INCLUDE_ASM(btlMenuOp_CloseOnValue);
INCLUDE_ASM(btlSetEscapeMes);
INCLUDE_ASM(btlRollEscape);
INCLUDE_ASM(btlStartEscape);

s32 btlCheckEscapeDone(void)
{
    return btlEscapeDone;
}

void btlCheckEscapeDoneNop(void)
{
}

INCLUDE_ASM(btlPlayEscape);
INCLUDE_ASM(btlUpdateEscape);

s16 *btlGetEscapeMes(void)
{
    return &btlEscapeMes;
}

INCLUDE_ASM(btlFusionInitList);
INCLUDE_ASM(btlFusionUpdateList);
INCLUDE_ASM(btlFusionDecideList);
INCLUDE_ASM(btlFusionInitTarget);
INCLUDE_ASM(btlFusionUpdateTarget);
INCLUDE_ASM(btlFusionDecideTarget);
INCLUDE_ASM(btlFusionReleaseGroup);
INCLUDE_ASM(btlFusionReleaseMembers);

void btlResetCmdWindowSel(void)
{
    btlCmdWindowSel = 0;
}

void btlResetCmdWindowSelNop(void)
{
}

INCLUDE_ASM(btlCountPartyFlag);

void btlCountPartyFlagNop(void)
{
}

INCLUDE_ASM(btlRefreshCmdWindowCursor);

void btlRefreshCmdWindowCursorNop(void)
{
}

INCLUDE_ASM(btlCheckPartyCmd);

s32 btlShowMesWaitCb(s32 id)
{
  btlShowMesWait(id);
  return 0;
}

#ifdef NON_MATCHING
/* 51 of 57 words differ: one word short, rest shifted: retail carries the loop-cond frmUnitWork in a0 to the post-loop count (move a0,v0 at entry, move a0,v1 on exit), ours reloads; plus lhu unitsFlags (header s32, gap). Tried work local (regs swap), while form */
s32 btlCheckContactEnabled(void)
{
    frmUnit_t *unit = frmUnitWork->unit;
    frmCmdArgs_t args;
    s32 result;
    s32 i;

    for (i = 0; i < frmUnitWork->count; i++, unit++) {
        if ((unit->unitsFlags & 0x1F) == 3) {
            args.unit = i;
            args.mode = 4;
            args.skillTargetSide = 0;
            if (frmCheckUnitCmdAllowed(&args) == 1) {
                break;
            }
        }
    }
    result = i < frmUnitWork->count;
    if (fldLocation.sysBattleArea != 41 && btlCheckNoEscapeArea() == 1) {
        return 0;
    }
    return result;
}
#else
INCLUDE_ASM(btlCheckContactEnabled);
#endif

INCLUDE_ASM(btlCmdCheck_Contact);
INCLUDE_ASM(btlCmdCheck_Escape);
INCLUDE_ASM(btlCheckEscapeEnabled);

s32 btlCmdCheck_Always(void)
{
    return 1;
}

INCLUDE_ASM(btlInitCmdWindow);

s32 btlShowCmdWindow(void)
{
    return btlLinkTextWork(btlCmdWindow->obj);
}

INCLUDE_ASM(btlSetCmdWindowCursor);
