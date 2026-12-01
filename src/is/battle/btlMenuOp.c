#include "common.h"
#include "battle/btlCamera.h"
#include "battle/btlMenuOp.h"
#include "battle/btlText.h"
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

INCLUDE_ASM(btlCheckContactEnabled);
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
