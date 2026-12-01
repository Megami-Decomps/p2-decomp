#include "common.h"
#include "field/fldCityMap.h"
#include "section/bss_0001.h"

INCLUDE_ASM(fldRequestDungeon);
INCLUDE_ASM(mmpRequestBranchEvent);

void fldCmdSHOPMENUSet(void)
{
    mmpModeResult[0] = 2;
}

INCLUDE_ASM(mmpSetCursorSpot);
INCLUDE_ASM(fldRequestCityMap);
INCLUDE_ASM(mmpSaveCursorSpot);

void fldRequestCityMapNop(s32 a1)
{
}
