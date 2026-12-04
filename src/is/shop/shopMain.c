#include "common.h"
#include "battle/btlOrder.h"
#include "gte/gteMatrix.h"
#include "menu/menuCommon.h"
#include "menu/menuPartyStatus.h"
#include "section/bss_0001.h"
#include "shop/shopMain.h"
#include "system/sysMain.h"

INCLUDE_ASM(shopCheckInputTable);
INCLUDE_ASM(menuSetMoneyDeltaFromReg);

void menuSetMoneyDeltaFromRegSetValue(s32 a1)
{
    menuSetMoneyDeltaFromRegValue = a1;
}

s32 menuSetMoneyDeltaFromRegGetValue(void)
{
    return menuSetMoneyDeltaFromRegValue;
}

s32 shopGetAltPicMode(void)
{
    return shopAltPicMode;
}

INCLUDE_ASM(shopSetAltPicMode);
INCLUDE_ASM(shopGetMenuFacility);
INCLUDE_ASM(shopCheckNotEquip);

void shopSetReturnMode(s32 a1)
{
    shopReturnMode = a1;
}

s32 shopGetReturnMode(void)
{
    return shopReturnMode;
}

INCLUDE_ASM(shopGetReturnModeCalc);

void shopFacilityInitNopId12(void)
{
}

void shopEndUpdate(void)
{
    fldLocation.sysGameResetStateValueB[0] = 0;
}

void shopSelectInit(void)
{
}

INCLUDE_ASM(shopEndWarpInit);
INCLUDE_ASM(shopEndWarpUpdate);
INCLUDE_ASM(shopSetsumeiInit);
INCLUDE_ASM(shopNoItemInit);
INCLUDE_ASM(shopEndInit);
INCLUDE_ASM(shopHit2Update);
INCLUDE_ASM(shopRefreshPartyStats);

void shopHit2UpdateNop(s32 a1, s32 a2)
{
}

INCLUDE_ASM(shopReturnToMenu);
INCLUDE_ASM(menuPowInt);
INCLUDE_ASM(sysGetMaxMemberLevel);

void sysGetMaxMemberLevelNop(void)
{
}

void shopFeeStateUpdateNopId8(void)
{
}

s32 sysGetMaxMemberLevelRet0(void)
{
    return 0;
}

void shopFacilityUpdateNopId12(void)
{
}

INCLUDE_ASM(shopClearPendingItems);
INCLUDE_ASM(menuDrawAmount);

s32 shopGetPictureSlotGet(s32 a1)
{
    return shopPictureIds[a1];
}

s32 shopGetPictureSlot(s32 a1)
{
    return shopPictureSlots[a1];
}

INCLUDE_ASM(shopFreePictures);
INCLUDE_ASM(shopFacilityMain);
INCLUDE_ASM(shopLoadPicture);
INCLUDE_ASM(shopSetListArrows);
INCLUDE_ASM(shopSetCountArrows);
INCLUDE_ASM(shopSetCountArrowsDraw);
INCLUDE_ASM(shopSetPicture);
INCLUDE_ASM(shopPictureMoveStart);

s32 shopUpdatePictureMove(void)
{
    return menuMoveUpdate(5, &shopPictureMove);
}

INCLUDE_ASM(shopDrawPicture);
INCLUDE_ASM(shopDrawBlinkSprite);
INCLUDE_ASM(shopDrawListArrows);
INCLUDE_ASM(shopDrawCountArrows);
INCLUDE_ASM(shopGetPendingItemCount);
INCLUDE_ASM(shopCheckAddPendingItem);
INCLUDE_ASM(shopCheckItemCountLimit);
INCLUDE_ASM(shopAddPendingItem);
INCLUDE_ASM(shopApplyPendingItems);
INCLUDE_ASM(shopUpdatePicture);
INCLUDE_ASM(shopHit2Init);
INCLUDE_ASM(shopInitWork);
INCLUDE_ASM(shopSelectUpdate);
INCLUDE_ASM(shopTalkInit);

#ifdef NON_MATCHING
/* 17 of 21 words differ: 17 of 21 differ: retail loads cmbNameFlag with lui/lbu before the frame and keeps a1 = 3 for the compare; ours reloads the flag from the address with addiu first. Return of 147849216 vs 0 path not confirmed; not tuned */
s32 shopTalkUpdate(void)
{
    if (cmbNameFlag == 3) {
        btlWaitOneFrame(0);
        VSync(0);
        shopRequestMenu(0);
        shopHit2UpdateFlagB = 0;
        return 147849216;
    }
    return 0;
}
#else
INCLUDE_ASM(shopTalkUpdate);
#endif

INCLUDE_ASM(shopNoItemUpdate);

#ifdef NON_MATCHING
/* 1 of 21 words differ: void: v0 is lui scratch (proto_fixes.tsv) */
void shopSetsumeiUpdate()
{
  if (cmbNameFlag == 3)
  {
    btlWaitOneFrame(0);
    VSync(0);
    shopRequestMenu(0);
    shopHit2UpdateFlagB = 0;
  }
}
#else
INCLUDE_ASM(shopSetsumeiUpdate);
#endif

INCLUDE_ASM(shopDrawOneTimeList);

#ifdef NON_MATCHING
/* 6 of 51 words differ: 6 words, same as shopFeeRunState/fclPersonaStockRunState: retail inner update tail reuses the ==7 load (move v0,v1), ours reloads */
s32 shopBuyOneRunState(void)
{
    if (shopBuyOneCurState != shopBuyOneState) {
        s32 (*init)(void) = shopBuyOneStateTable[shopBuyOneState].init;

        shopBuyOneCurState = shopBuyOneState;
        init();
        if (shopBuyOneCurState == 7) {
            sysCallbackRemove(shopDrawOneTimeList);
            return shopReturnToMenu();
        }
    }
    return shopBuyOneStateTable[shopBuyOneCurState].update(0);
}
#else
INCLUDE_ASM(shopBuyOneRunState);
#endif

INCLUDE_ASM(shopBuyOneStartInit);

void shopBuyOneStartUpdate(void)
{
    shopBuyOneState = 1;
}

void shopBuyOneStateInitNopId6(void)
{
}

INCLUDE_ASM(shopBuyOneExitUpdate);

void shopBuyOneStateInitNopId7(void)
{
}

INCLUDE_ASM(shopBuyOneOpenInit);
INCLUDE_ASM(shopBuyOneOpenUpdate);

void shopBuyOneCloseInit(void)
{
    shopOneTimePanelFlag = 0;
    menuSetFacilityPartyStatusMode(0);
}

void shopBuyOneCloseUpdate(void)
{
    shopBuyOneState = 6;
}

void shopBuyOneMemberInputInit(void)
{
    menuMoneyWinSetText(shopBuyOneInputTable);
}

INCLUDE_ASM(shopBuyOneMemberInput);
INCLUDE_ASM(shopBuyOneInputInit);
INCLUDE_ASM(shopBuyOneInput);
INCLUDE_ASM(shopBuyOneEatInit);
INCLUDE_ASM(shopBuyOneEatUpdate);
INCLUDE_ASM(shopBuyOneInit);
