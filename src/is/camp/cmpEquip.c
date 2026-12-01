#include "common.h"
#include "camp/cmpEquip.h"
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
INCLUDE_ASM(cmpEquipMoveUpdate);
INCLUDE_ASM(cmpEquipInitCursor);
INCLUDE_ASM(cmpEquipResetWork);
INCLUDE_ASM(cmpEquipUpdateList);
