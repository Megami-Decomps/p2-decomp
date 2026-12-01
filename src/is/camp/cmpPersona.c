#include "common.h"
#include "camp/cmpPersona.h"
#include "camp/cmpStatus.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"

INCLUDE_ASM(cmpPersonaSetCompatText);
INCLUDE_ASM(cmpPersonaInitMoves);
INCLUDE_ASM(btlCmdMenuPersonaInitSet);
INCLUDE_ASM(cmpPersonaWinMoveUpdate);
INCLUDE_ASM(cmpPersonaWaitMoves);

void cmpPersonaSetMenuWin(menuWin_t *mmpWork8CEC10C)
{
  cmpPersonaWork.menuWin = mmpWork8CEC10C;
}

void cmpPersonaSetMenuWinNop(void)
{
}

void cmpSetPersonaWinShown(s32 a1)
{
    cmpPersonaWinShown = a1;
}

s32 cmpGetPersonaField25c()
{
  return cmpPersonaWork.state;
}

INCLUDE_ASM(cmpPersonaDrawCardStats);
INCLUDE_ASM(cmpPersonaDrawCardInfo);

s32 cmpGetPersonaSubMode(void)
{
    return cmpPersonaSubMode;
}

INCLUDE_ASM(cmpPersonaMoveUpdate);
INCLUDE_ASM(cmpPersonaInitModeMoves);
INCLUDE_ASM(cmpPersonaUpdateMove);
INCLUDE_ASM(cmpPersonaSetCursorMember);
INCLUDE_ASM(cmpPersonaGetCursorId);
INCLUDE_ASM(cmpInitSubMenuListParty);

s32 cmpPersonaGetWinCursor(void)
{
    return cmpPersonaWork.menuWin->cursor;
}

void cmpPersonaInitCursor(void)
{
    if (sysGameWork.cursorReset) {
        cmpPersonaWork.menuWin->cursor = 0;
    } else {
        cmpPersonaWork.menuWin->cursor = menuGetPartyIndex(fldLocation.menuIndexWork);
        cmpSetStatusPersona(cmpPersonaWork.menuWin->cursor);
    }
}

INCLUDE_ASM(cmpPersonaInitWork);
INCLUDE_ASM(cmpPersonaUpdateList);
INCLUDE_ASM(cmpPersonaChangeUpdate);
INCLUDE_ASM(cmpPersonaDrawCard);
INCLUDE_ASM(btlCmdMenuDrawPersonaCard);
