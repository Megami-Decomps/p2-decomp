#include "common.h"
#include "battle/btlAttack.h"
#include "battle/btlMenu.h"

void btlMenuSetEnd(void)
{
    btlMenuEndValue = 4;
}

INCLUDE_ASM(btlMenuTopResetValue);

void btlMenuToggleSetCursor(void)
{
    btlMenuToggleSetRow(btlMenuToggleValue);
}

INCLUDE_ASM(btlMenuToggleInit);
INCLUDE_ASM(btlMenuToggleEnd);

void btlMenuTopResetCursor()
{
  btlMenuTopValue[0] = 0;
}

void btlSetCmdDecided()
{
  btlCmdDecided = 0;
}

INCLUDE_ASM(btlMenuMemberReset);
INCLUDE_ASM(btlMenuMemberUpdate);
INCLUDE_ASM(btlMenuMemberInit);
INCLUDE_ASM(btlMenuMemberEnd);
INCLUDE_ASM(btlMenuMemberCheckEnd);
INCLUDE_ASM(btlMenuMemberCheckActive);
INCLUDE_ASM(btlMenuCmdMoveCursor);
INCLUDE_ASM(btlMenuCmdInit);
INCLUDE_ASM(btlMenuCmdEnd);
INCLUDE_ASM(btlMenuOrderRestore);

void btlMenuOrderClear(void)
{
    btlMenuOrderCursor[2] = 0;
    btlMenuOrderCursor[1] = 0;
    btlMenuOrderCursor[0] = 0;
}

INCLUDE_ASM(btlMenuOrderInit);

void btlMenuOrderStoreCursor(void)
{
    btlStoreCursorSlot(2, btlMenuOrderCursor[0]);
}

INCLUDE_ASM(btlMenuOrderCancelSwap);
INCLUDE_ASM(btlMenuOrderCheckEnd);
INCLUDE_ASM(btlMenuOrderRestoreDraw);
INCLUDE_ASM(btlMenuOrderUpdate);
