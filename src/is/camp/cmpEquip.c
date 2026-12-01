#include "common.h"
#include "camp/cmpEquip.h"
#include "camp/cmpStatus.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"

INCLUDE_ASM(cmpEquipInitMoves);
INCLUDE_ASM(cmpEquipSetBuf);

void cmpEquipSetWin(menuWin_t *a1)
{
    cmpEquipWork.win = a1;
}

void cmpEquipSetWinNop(void)
{
}

void cmpSetEquipWinShown(s32 a1)
{
    cmpEquipWinShown = a1;
}

s32 cmpEquipGetBuf()
{
  return cmpEquipWork.buf;
}

INCLUDE_ASM(cmpEquipDrawList);
INCLUDE_ASM(cmpEquipDrawItemList);
INCLUDE_ASM(cmpEquipDrawArrows);
INCLUDE_ASM(cmpEquipDrawScreen);
INCLUDE_ASM(cmpUpdateEquipTopMove);
INCLUDE_ASM(cmpUpdateEquipLeftMove);

s32 cmpEquipMoveUpdate(s32 a1)
{
    return menuMoveUpdate(a1, &cmpEquipWork);
}

s32 cmpEquipInitCursor(void)
{
    if (sysGameWork.cursorReset) {
        cmpEquipWork.win->cursor = 0;
    } else {
        cmpEquipWork.win->cursor = menuGetPartyIndex(cmpEquipSavedMemberId);
        cmpSetStatusMember(cmpEquipWork.win->cursor);
    }
}

INCLUDE_ASM(cmpEquipResetWork);
INCLUDE_ASM(cmpEquipUpdateList);
