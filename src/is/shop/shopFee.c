#include "common.h"
#include "shop/shopFee.h"

INCLUDE_ASM(shopFeeRunState);

void shopFeeStateInitNopId0(void)
{
}

INCLUDE_ASM(shopFeeStartUpdate);
INCLUDE_ASM(shopFeeExitInit);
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
INCLUDE_ASM(shopSetPurposeHelp);
INCLUDE_ASM(shopSetTopicHelp);
INCLUDE_ASM(shopSetTopicSelectHelp);
INCLUDE_ASM(shopSetSellTypeHelp);
INCLUDE_ASM(shopSetRedeemTypeHelp);
INCLUDE_ASM(shopSetCheckoutLabel);
INCLUDE_ASM(shopSetMoneyWinBuyText);
