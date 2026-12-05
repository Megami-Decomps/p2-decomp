#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPreload.h"
#include "battle/frmForm.h"
#include "casino/bngBingo.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "facility/fclPersona.h"
#include "field/fldQuest.h"
#include "gte/gteMatrix.h"
#include "menu/menuCommon.h"
#include "menu/menuPartyStatus.h"
#include "menu/mmpAnalyzeMember.h"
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

void shopHit2UpdateNop(u8 *a1, u8 *a2)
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

void shopDrawListArrows(u32 layer, s32 x, s32 y, s32 wide)
{
    s32 pic = shopArrowPhase_1;
    s32 rightPic = pic;
    f32 arrowY;
    s32 right;
    s32 up;

    if (pic == 0) {
        rightPic = shopArrowPhase_0[0];
        pic = rightPic;
    }
    up = shopListArrowUp;
    if (up != 0) {
        arrowY = y - 1;
        drawCmdCreateSprite(pic, layer, -1, 0.0f, 0.0f, lit_F16_08c12d00, lit_F14_08c12d04, x - 5, arrowY);
        shopListArrowUp = 0;
    } else {
        arrowY = y - 1;
        drawCmdCreateSprite(pic, layer, -1, 0.0f, 0.0f, lit_F16_08c12d00, lit_F14_08c12d04, x - 3, arrowY);
    }
    right = wide == 0 ? x + 32 : x + 36;
    if (shopListArrowDown) {
        drawCmdCreateSprite(rightPic, layer, -1, lit_F16_08c12d00, 0.0f, lit_F16_08c12d00, lit_F14_08c12d04, right + 1, arrowY);
        shopListArrowDown = 0;
    } else {
        drawCmdCreateSprite(rightPic, layer, -1, lit_F16_08c12d00, 0.0f, lit_F16_08c12d00, lit_F14_08c12d04, right - 1, arrowY);
    }
}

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
        shopRequestMenu();
        shopHit2UpdateFlagB = 0;
        return 147849216;
    }
    return 0;
}
#else
INCLUDE_ASM(shopTalkUpdate);
#endif

INCLUDE_ASM(shopNoItemUpdate);

void shopSetsumeiUpdate()
{
    if (cmbNameFlag == 3) {
        btlWaitOneFrame(0);
        VSync(0);
        shopRequestMenu();
        shopHit2UpdateFlagB = 0;
    }
}

INCLUDE_ASM(shopDrawOneTimeList);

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

#ifdef NON_MATCHING
/* 18 aligned diffs: visible empty call elided; slot store scheduling and callback address reuse */
crtCallback_t *shopBuyOneInit(void)
{
    shopBuyOneStatusFlags_t flags;
    shopOneTimeParty_t *party;
    sysGameRec_t *member;
    s32 i;
    s32 *buf;
    s32 *bufB;
    s32 input = (s32)shopBuyOneInputWork;
    s32 dataOffset = __builtin_offsetof(shopBuyOneInputBank_t, data);

    shopHit2UpdateNop((u8 *)(input + dataOffset),
                      (u8 *)(input + dataOffset + (s32)sizeof(shopBuyOneInputBank_t)));
    shopBuyOneCurState = 9;
    shopOneTimeListId = shopOneTimeListParam;
    member = sysGameWork.member;
    shopBuyOneState = 0;
    shopBuyOneInitUnread = 0;
    flags = lit_InitBuyOneInit_08c01a14;
    party = &shopDrawOneTimeListBufB;
    party->count = 0;
    i = 0;
    do {
        if (member->flags & 0x10) {
            s16 id = member->id;
            u32 flag = flags.flag[id];
            s32 row = party->count;
            party->unitId[row] = id;
            party->partyIndex[row] = i;
            if ((s32)sysGameWork.flags[flag >> 5] & (s32)(1U << (flag & 31))) {
                union {
                    u8 raw;
                    struct {
                        u8 lo : 4;
                        u8 hi : 4;
                    } status;
                } packed;

                packed.raw = member->statusUnitBuf[0];
                party->statusHi[row] = packed.status.hi;
                party->statusLo[row] = packed.status.lo;
            } else {
                party->statusHi[row] = 0;
                party->statusLo[row] = 0;
            }
            party->count++;
        }
        member++;
    } while (++i != 6);

    shopBuyOneInputFlag = 0;
    bufB = shopBuyOneExitUpdateBufB;
    buf = shopBuyOneExitUpdateBuf;
    shopBuyOneExitUpdateFlagE[0] = 1;
    shopBuyOneExitUpdateUnreadB = 0;
    shopBuyOneExitUpdateUnread = 0;
    do {
        *bufB++ = 0;
        *buf++ = 0;
    } while (bufB != shopBuyOneExitUpdateBufB + 6);

    shopBuyOneMember = 0;
    if (shopDrawOneTimeListBufB.count != 0) {
        i = 0;
        if (shopDrawOneTimeListBufB.statusHi[0] != 0) {
            s32 count = shopDrawOneTimeListBufB.count;
            s32 *status = &shopDrawOneTimeListBufB.statusHi[1];
            for (i = 0; ; status++) {
                ++i;
                if (__builtin_expect(count == i, 0))
                    goto draw;
                if (*status == 0)
                    break;
            }
        }
        shopBuyOneMember = i;
        shopBuyOneExitUpdateFlagE[0] = 0;
    }
draw:
    sysCallbackRemove(shopDrawOneTimeList);
    return sysCallbackAdd(shopDrawOneTimeList, 0);
}
#else
INCLUDE_ASM(shopBuyOneInit);
#endif
