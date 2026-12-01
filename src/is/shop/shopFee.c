#include "common.h"
#include "menu/menuCommon.h"
#include "shop/shopFee.h"
#include "shop/shopMain.h"

INCLUDE_ASM(shopFeeRunState);

void shopFeeStateInitNopId0(void)
{
}

INCLUDE_ASM(shopFeeStartUpdate);

void shopFeeExitInit(void)
{
    shopFeeExitInitUnread[0] = 0;
}

INCLUDE_ASM(shopFeeExitUpdate);

void shopFeeStateInitNopId7(void)
{
}

INCLUDE_ASM(shopFeeInputInit);
INCLUDE_ASM(shopFeeInput);
INCLUDE_ASM(shopFeeInputMesInit);
INCLUDE_ASM(shopFeeListMesUpdate);
INCLUDE_ASM(shopFeeStartDecide);
INCLUDE_ASM(shopFeeMain);
INCLUDE_ASM(shopFeeWaitDecide);
INCLUDE_ASM(shopFeeListInput);
INCLUDE_ASM(shopFeeInitList);
INCLUDE_ASM(shopFeeInit);
INCLUDE_ASM(shopFeeDraw);
INCLUDE_ASM(shopFeeRunInit);
INCLUDE_ASM(shopFeeInputMesUpdate);
INCLUDE_ASM(shopFeeListMesInit);
INCLUDE_ASM(shopFeeRunDraw);
INCLUDE_ASM(shopClearMoneyWinText);

void shopSetPurposeHelp(void)
{
    menuMoneyWinSetText(shopPurposeHelp);
}

void shopSetTopicHelp(void)
{
    menuMoneyWinSetText(shopTopicHelp);
}

void shopSetTopicSelectHelp(void)
{
    menuMoneyWinSetText(shopTopicSelectHelp);
}

void shopSetSellTypeHelp(void)
{
    menuMoneyWinSetText(shopSellInputTextTable);
}

void shopSetRedeemTypeHelp(void)
{
    menuMoneyWinSetText(shopRedeemTypeHelp);
}

INCLUDE_ASM(shopSetCheckoutLabel);

void shopSetMoneyWinBuyText(void)
{
    menuMoneyWinSetText(qstBuyInputTable);
}
