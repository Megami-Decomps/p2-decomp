#include "common.h"
#include "field/fldChara.h"
#include "field/fldCmdModeJump.h"
#include "field/fldGroup.h"
#include "title/ttlMessage.h"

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

void fldCmd_SHOPLOAD(s32 a1, u8 *a2)
{
    shopLoadForEvent(a2);
}

void fldCmd_SHOP(s16 *a1, u8 *a2)
{
    fldRequestShop(*a1, a2);
}

s32 fldCmd_NENTRY(s32 a1, u8 *a2)
{
    s32 result;

    result = ttlNameEntryRun();
    *a2 = 3;
    return result;
}

void fldCmd_MOVIE(s32 *a1, u8 *a2)
{
    sysRequestMovie(a1[0], a1[1]);
    *a2 = 3;
}
