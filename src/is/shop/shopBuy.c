#include "common.h"
#include "shop/shopBuy.h"

INCLUDE_ASM(shopClearSellMenuTexts);
INCLUDE_ASM(shopGetEquipStatDelta);
INCLUDE_ASM(shopDrawBuy);
INCLUDE_ASM(shopBuyRunState);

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
