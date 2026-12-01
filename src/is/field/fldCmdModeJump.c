#include "common.h"
#include "field/fldChara.h"
#include "field/fldCmdModeJump.h"
#include "field/fldGroup.h"

void fldCmdTableProcId78(s32 a1, u8 *a2)
{
  fldCmdTAIKIOFFALLProc(1);
  *a2 = 3;
}

INCLUDE_ASM(fldCmd_TAIKION2);
INCLUDE_ASM(fldCmd_CHARATOUMEI);
INCLUDE_ASM(fldCmd_DUNG);
INCLUDE_ASM(fldCmd_EVENT);
INCLUDE_ASM(fldCmd_Mode3Jump);

void fldCmd_BTLEVT(u32 *a1, u8 *a2)
{
  sysRequestBattle(*a1);
  *a2 = 3;
}

INCLUDE_ASM(fldCmd_SHOPLOAD);
INCLUDE_ASM(fldCmd_SHOP);
INCLUDE_ASM(fldCmd_NENTRY);

void fldCmd_MOVIE(s32 *a1, u8 *a2)
{
    sysRequestMovie(a1[0], a1[1]);
    *a2 = 3;
}
