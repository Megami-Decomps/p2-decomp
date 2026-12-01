#include "common.h"
#include "menu/menuCommon.h"
#include "shop/shopFee.h"
#include "shop/shopMain.h"
#include "system/sysMain.h"

#ifdef NON_MATCHING
/* 6 of 51 words differ: 6 words: retail duplicates the update tail and the inner copy reuses the ==7 load (move v0,v1), ours reloads; Hex-Rays early-return form, local cur, cur set in both arms all worse (42-50) */
s32 shopFeeRunState(void)
{
    if (shopFeeCurState != shopFeeState) {
        s32 (*init)(void) = shopFeeStateTable[shopFeeState].init;

        shopFeeCurState = shopFeeState;
        init();
        if (shopFeeCurState == 7) {
            shopReturnToMenu();
            return (s32)sysCallbackRemove((void (*)())shopFeeRunDraw);
        }
    }
    return shopFeeStateTable[shopFeeCurState].update(0);
}
#else
INCLUDE_ASM(shopFeeRunState);
#endif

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
