#include "common.h"
#include "camp/cmpConsumable.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"

INCLUDE_ASM(cmpCheckItemUsable);
INCLUDE_ASM(cmpConsumableRunMode);

void cmpConsumablePair2NopId7(void)
{
}

void cmpConsumablePair0NopId13(void)
{
}

void cmpConsumableFuncNopId0(void)
{
}

void cmpConsumableClearMode(void)
{
    cmpConsumableMode = 0;
}

s32 cmpItemListClearInitFlag(void)
{
    s32 result;

    result = cmpItemListInitFlagB;
    cmpItemListInitFlagB = 0;
    return result;
}

s16 *cmpGetConsumableBuf(void)
{
    return &cmpConsumableBuf;
}

#ifdef NON_MATCHING
/* 1 of 6 words differ: retest */
s32 cmpGetConsumableBufGet(u16 index)
{
    return sysGameWork.itemCount[index];
}
#else
INCLUDE_ASM(cmpGetConsumableBufGet);
#endif

INCLUDE_ASM(cmpCheckConsumableUsable);
INCLUDE_ASM(cmpGetConsumableMode);
INCLUDE_ASM(cmpConsumableSelect);

s32 cmpGetConsumableUsed(void)
{
    return cmpConsumableUsed;
}

s32 cmpGetConsumableModeRet1(void)
{
    return 1;
}

INCLUDE_ASM(cmpConsumableBuildList);
INCLUDE_ASM(cmpItemListInitOnce);
INCLUDE_ASM(cmpItemListInit);
INCLUDE_ASM(cmpConsumableUse);
INCLUDE_ASM(cmpConsumableUpdateTarget);
