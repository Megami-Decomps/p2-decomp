#include "common.h"
#include "battle/btlActTurn.h"
#include "battle/btlCamera.h"
#include "battle/btlPreload.h"
#include "section/bss_0001.h"

INCLUDE_ASM(btlActResetTurn);
INCLUDE_ASM(btlSetActTurnFlagProc);

void btlSetActTurnFlag(s32 a1)
{
  btlActTurnFlag = a1;
}

s32 btlCheckEffectSeenArg6(void)
{
    return btlCheckEffectSeen(6);
}

s32 btlGetActTurnFlag()
{
  return btlActTurnFlag;
}

INCLUDE_ASM(btlGetActTurnFlagProc);
INCLUDE_ASM(btlInitUnitWork);

void btlSeqStop(void)
{
    btlUnitWork->flags &= ~1u;
}
