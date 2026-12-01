#include "common.h"
#include "shop/shopBuy.h"
#include "shop/shopMain.h"
#include "system/sysMain.h"

INCLUDE_ASM(shopClearSellMenuTexts);
INCLUDE_ASM(shopGetEquipStatDelta);
INCLUDE_ASM(shopDrawBuy);

#ifdef NON_MATCHING
/* 1 of 61 words differ: 1 word: the RunState shape (inner update tail reuses the ==6 load, move v0,v1); duplicated returns in source give 51. utlState_t.update arg is a pointer (proto_fixes) */
s32 shopBuyRunState(void)
{
    if (shopBuyCurState != shopBuyState) {
        s32 (*init)(void) = shopBuyStateTable[shopBuyState].init;

        shopBuyCurState = shopBuyState;
        init();
        if (shopBuyCurState == 6) {
            shopReturnToMenu();
            return (s32)sysCallbackRemove(shopDrawBuy);
        }
    }
    return shopBuyStateTable[shopBuyCurState].update(&shopBuyStateBuf[1024 * shopBuyStateBufIndex[0]]);
}
#else
INCLUDE_ASM(shopBuyRunState);
#endif

void shopBuyStartInit(void)
{
}

void shopBuyStartUpdate(void)
{
    shopBuyState = 1;
}

void shopBuyStateInitNopId5(void)
{
}

INCLUDE_ASM(shopBuyResetUpdate);

void shopBuyStateInitNopId6(void)
{
}

INCLUDE_ASM(shopBuyOpenUpdate);
INCLUDE_ASM(shopBuyCloseInit);
INCLUDE_ASM(shopBuyCloseUpdate);

void shopBuyInputInit(void)
{
}

INCLUDE_ASM(shopBuyStartDecide);
INCLUDE_ASM(shopBuyWaitDecide);
INCLUDE_ASM(shopBuyOpenInit);
INCLUDE_ASM(shopBuyInput);
INCLUDE_ASM(shopBuyInit);
