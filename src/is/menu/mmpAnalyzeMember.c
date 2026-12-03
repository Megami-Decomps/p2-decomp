#include "common.h"
#include "battle/btlBgTable22.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/frmForm.h"
#include "camp/cmpEquip.h"
#include "camp/cmpTop.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "contact/comUnitLists.h"
#include "debug/dbgHit.h"
#include "debug/dbgMenu.h"
#include "debug/dbgModelMenu.h"
#include "event/evtScript.h"
#include "facility/fclPersona.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldAutoMap.h"
#include "field/fldChara.h"
#include "field/fldCityMap.h"
#include "field/fldGroup.h"
#include "field/fldQuest.h"
#include "font/fontStrWidth.h"
#include "gte/gteMatrix.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/menuPartyStatus.h"
#include "menu/menuWin.h"
#include "menu/mmpAnalyzeMember.h"
#include "quest/qstEditor.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"
#include "sound/sndControl.h"
#include "status/stsStatus.h"
#include "system/sysBoot.h"
#include "system/sysItemCount.h"
#include "system/sysMain.h"

static inline __attribute__((always_inline)) void mmpMemberDrawArrows(mmpMemberWork_t *work)
{
    if (work->win->state >= 2) {
        if (++work->arrowTimer >= 61) {
            work->arrowTimer = 0;
        }
        menuDrawSideArrow(0x24, 0, 356, 24, work->arrowTimer, work->arrowLeft);
        menuDrawSideArrow(0x24, 1, 454, 24, work->arrowTimer, work->arrowRight);
        work->arrowLeft = 0;
        work->arrowRight = 0;
    }
}

static inline __attribute__((always_inline)) void mmpMemberDrawPicture(mmpMemberWork_t *work)
{
    menuDrawTexture(0x24, work->picture, (s16)(work->pictureMove.x >> 16),
                    (s16)(work->pictureMove.y >> 16),
                    ((u32)(255 * (s16)(work->pictureMove.alpha >> 16) / 100) << 24) | 0xFFFFFF);
}

static inline __attribute__((always_inline)) void mmpMemberDrawCardParams(mmpMemberWork_t *work)
{
    s16 x = (s16)(work->card.x >> 16);
    s16 y = (s16)(work->card.y >> 16);
    s16 alpha = (s16)(work->card.alpha >> 16);
    s32 opacity = 255 * alpha / 100;

    j_menuDrawCardFrame(0x27, x, y, 0, alpha);
    if (work->mode == 1) {
        stsDrawStatusCardFullAlpha(0x22, x, y, 0, 2, opacity);
    } else {
        stsDrawStatusCardFullAlpha(0x22, x, y, 0, 1, opacity);
    }

    {
        s32 paramAlpha = work->param.alpha >> 16;
        s32 paramX = work->param.x >> 16;
        s32 paramY = work->param.y >> 16;
        j_menuDrawParamFrame(0x27, paramX, paramY, 0, paramAlpha);
        stsDrawStatusParamsAlpha(0, 0x27, paramX, paramY, paramAlpha);
    }
}

static inline __attribute__((always_inline)) void mmpMemberDrawPersonalitySkills(mmpMemberWork_t *work)
{
    s16 alpha = (s16)(work->personality.alpha >> 16);
    s16 x = (s16)(work->personality.x >> 16);
    s16 y = (s16)(work->personality.y >> 16);

    j_menuDrawPersonalityFrame(0x27, x, y, 0, alpha);
    stsDrawStatusPersonalityAlpha(0x26, x, y, 0, 1, alpha);
    y = (s16)(work->skillList.y >> 16);
    x = (s16)(work->skillList.x >> 16);
    j_menuDrawSkillListFrame(0x1B, x, y, 0, alpha);
    stsDrawSkillListAlpha(0x17, x, y, 0, alpha);
}

static inline s32 mmpInitWorkTestFlag(u32 flag)
{
    return (sysGameWork.flags[flag >> 5] & (1U << (flag & 31))) != 0;
}

static inline __attribute__((always_inline)) void mmpPartyMoveSetDirections(mmpOppositeDirection_t *pairs)
{
    u16 held = mmpSpotBuf;
    u16 direction = held & 0xF0;
    u16 blocked = 0;
    mmpOppositeDirection_t *pair = pairs;

    memcpy(pairs, lit_InitFuncIs08899a14_08bfb5a4, sizeof(lit_InitFuncIs08899a14_08bfb5a4));
    D_08CEC7FA = direction;
    D_08CEC7F8 = 0;
    do {
        if (direction & pair->held)
            blocked |= pair->blocked;
    } while (++pair != pairs + 4);
    D_08CEC7F8 = blocked;
    if (direction & 0x10) {
        if (direction & 0x40)
            D_08CEC7FA = held & 0xB0;
    }
    if (D_08CEC7FA & 0x20) {
        if (D_08CEC7FA & 0x80)
            D_08CEC7FA &= ~0x80;
    }
}

static inline s32 mmpAnalyzeMoveArcanaCursor(s32 count, s32 previous, s32 direction)
{
    s16 top = mmpAnalyzeBlock.mmpAnalyzeArcanaTop;
    s16 cursor = mmpAnalyzeBlock.mmpAnalyzeArcanaCursor;
    s32 next = top + cursor + direction;
    s16 lastTop = 1;
    s32 lastCursor = count - 1;

    if (count >= 14) {
        lastTop = count - 12;
        lastCursor = 12;
    }
    if (next <= 0) {
        if (mmpAnalyzeBlock.mmpAnalyzeCursorWrap) {
            top = lastTop;
            cursor = lastCursor;
        } else {
            top = 1;
            cursor = 0;
        }
    } else if (next >= count + 1) {
        if (mmpAnalyzeBlock.mmpAnalyzeCursorWrap) {
            top = 1;
            cursor = 0;
        } else {
            top = lastTop;
            cursor = lastCursor;
        }
    } else {
        cursor += direction;
        if (cursor < 0) {
            top += cursor;
            cursor = 0;
        } else if (cursor > lastCursor) {
            top += cursor - lastCursor;
            cursor = lastCursor;
        }
    }
    mmpAnalyzeBlock.mmpAnalyzeArcanaTop = top;
    mmpAnalyzeBlock.mmpAnalyzeArcanaCursor = cursor;
    if (top + cursor != previous) {
        sndPlaySe(0, 2);
        mmpAnalyzeGetEntryRec(mmpAnalyzeBlock.mmpAnalyzeArcanaTop + mmpAnalyzeBlock.mmpAnalyzeArcanaCursor);
        return 1;
    }
    return 0;
}
/* Move the entry cursor by one slot and keep it inside the visible list window. */
static inline s32 mmpAnalyzeMoveEntryCursor(s32 count, s32 direction)
{
    s16 top = mmpAnalyzeBlock.mmpAnalyzeEntryTop;
    s16 cursor = mmpAnalyzeBlock.mmpAnalyzeEntryCursor;
    s32 next = top + cursor + direction;
    s32 lastTop = 0;
    s32 lastCursor = count - 1;

    if (count >= 15) {
        lastTop = count - 14;
        lastCursor = 13;
    }
    if (next < 0) {
        if (mmpAnalyzeBlock.mmpAnalyzeCursorWrap) {
            top = lastTop;
            cursor = lastCursor;
        } else {
            top = 0;
            cursor = 0;
        }
    } else if (next >= count) {
        if (mmpAnalyzeBlock.mmpAnalyzeCursorWrap) {
            top = 0;
            cursor = 0;
        } else {
            top = lastTop;
            cursor = lastCursor;
        }
    } else {
        s32 nextCursor = cursor + direction;
        if (nextCursor < 0) {
            top += nextCursor;
            cursor = 0;
        } else if (nextCursor > lastCursor) {
            top += nextCursor - lastCursor;
            cursor = lastCursor;
        } else {
            cursor = nextCursor;
        }
    }
    mmpAnalyzeBlock.mmpAnalyzeEntryTop = top;
    mmpAnalyzeBlock.mmpAnalyzeEntryCursor = cursor;
    return top + cursor;
}
/* Page jumps clamp at the list ends, regardless of the wrap flag. */
static inline s32 mmpAnalyzePageArcanaCursor(s32 count, s32 step)
{
    s16 top = mmpAnalyzeBlock.mmpAnalyzeArcanaTop;
    s16 cursor = mmpAnalyzeBlock.mmpAnalyzeArcanaCursor;
    s32 next = top + cursor + step;
    s32 lastTop = 1;
    s32 lastCursor = count - 1;

    if (count >= 14) {
        lastTop = count - 12;
        lastCursor = 12;
    }
    if (next <= 0) {
        top = 1;
        cursor = 0;
    } else if (next > count) {
        top = lastTop;
        cursor = lastCursor;
    } else {
        s32 nextCursor = cursor + step;
        if (nextCursor < 0) {
            top += nextCursor;
            cursor = 0;
        } else if (nextCursor > lastCursor) {
            top += nextCursor - lastCursor;
            cursor = lastCursor;
        } else {
            cursor = nextCursor;
        }
    }
    mmpAnalyzeBlock.mmpAnalyzeArcanaTop = top;
    mmpAnalyzeBlock.mmpAnalyzeArcanaCursor = cursor;
    return top + cursor;
}

INCLUDE_ASM(mmpAnalyzeStartMoves);

s32 mmpAnalyzeCheckArcanaFocus(void)
{
    return mmpAnalyzeBlock.mmpAnalyzeArcanaFocus;
}

INCLUDE_ASM(mmpAnalyzeSetMode);

s32 mmpAnalyzeUpdateContractMove(s32 unused)
{
    return menuMoveUpdate(unused, &mmpAnalyzeBlock.mmpAnalyzeContractMove);
}

s32 mmpAnalyzeUpdateListMove(s32 unused)
{
    return menuMoveUpdate(unused, &mmpAnalyzeBlock.mmpAnalyzeListMove);
}

s32 mmpAnalyzeSetListMoveStill(void)
{
    return menuMoveStart(&mmpAnalyzeBlock.mmpAnalyzeListMove, 55, 26, 55, 26, 1, 0, 4);
}

void mmpAnalyzeSetDrawOn(s32 on)
{
    mmpAnalyzeDrawOn = on;
}

void mmpAnalyzeSetWin(s32 win)
{
    mmpAnalyzeBlock.mmpAnalyzeWin = win;
}

s32 mmpAnalyzeGetReturnMode(s32 unused)
{
  return mmpAnalyzeBlock.mmpAnalyzeReturnMode;
}

s32 mmpAnalyzeGetArcanaFocus(s32 unused)
{
    return mmpAnalyzeBlock.mmpAnalyzeArcanaFocus;
}

s32 mmpAnalyzeGetMode(void)
{
    return mmpAnalyzeBlock.mmpAnalyzeMode;
}

INCLUDE_ASM(mmpAnalyzeDrawList);
INCLUDE_ASM(mmpAnalyzeDrawContractFrame);
INCLUDE_ASM(mmpAnalyzeDrawDemonFrames);
INCLUDE_ASM(mmpAnalyzeDrawBattleFrames);
INCLUDE_ASM(mmpAnalyzeDrawPersonaFrames);

s32 mmpAnalyzeUpdateModelBoxMove(s32 unused)
{
    return menuMoveUpdate(unused, &mmpAnalyzeBlock.mmpAnalyzeModelBoxMove);
}

INCLUDE_ASM(mmpAnalyzeUpdateStatusMoves);
INCLUDE_ASM(mmpAnalyzeDrawArcanaList);
INCLUDE_ASM(mmpAnalyzeDrawEntryList);
INCLUDE_ASM(mmpAnalyzeInitPicture);
INCLUDE_ASM(mmpAnalyzeFreePicture);
INCLUDE_ASM(mmpAnalyzeDrawContractList);
INCLUDE_ASM(mmpAnalyzeInitBattle);
INCLUDE_ASM(mmpAnalyzeBattleMain);
INCLUDE_ASM(mmpAnalyzeDrawBattleHelp);
INCLUDE_ASM(mmpAnalyzeWaitMoves);
INCLUDE_ASM(mmpAnalyzeInit);

#ifdef NON_MATCHING
/* 274 of 242 words differ: retest */
void mmpAnalyzeDraw(void)
{
    if (mmpAnalyzeDrawOn == 0) {
        return;
    }
    switch (mmpAnalyzeBlock.mmpAnalyzeMode) {
    case 0:
        mmpAnalyzeDrawList(0);
        mmpAnalyzeDrawArcanaList();
        mmpAnalyzeDrawEntryList(0);
        break;
    case 1:
        mmpAnalyzeDrawList(1);
        mmpAnalyzeDrawArcanaList();
        mmpAnalyzeDrawEntryList(1);
        if (mmpAnalyzeBlock.mmpAnalyzePicture != 0 && mmpAnalyzeBlock.mmpAnalyzePictureDirty == 0 && (mmpAnalyzeBlock.mmpAnalyzeMode == 0 || mmpAnalyzeBlock.mmpAnalyzeListKind != 0)) {
            menuDrawTexture(0x1B, mmpAnalyzeBlock.mmpAnalyzePicture, (s16)(mmpAnalyzeBlock.mmpAnalyzePictureMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzePictureMove.y >> 16), -1);
        }
        break;
    case 2:
        mmpAnalyzeDrawPersonaFrames();
        stsDrawStatusCardFull(0x17, (s16)(mmpAnalyzeBlock.mmpAnalyzeCardMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzeCardMove.y >> 16), 0, 1);
        stsDrawStatusParams(0, 0x17, (s16)(mmpAnalyzeBlock.mmpAnalyzeParamMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzeParamMove.y >> 16));
        stsDrawStatusPersonality(0x17, mmpAnalyzeBlock.mmpAnalyzePersonalityMove.x >> 16, mmpAnalyzeBlock.mmpAnalyzePersonalityMove.y >> 16, 0, 1);
        if (mmpAnalyzeBlock.mmpAnalyzePicture != 0 && mmpAnalyzeBlock.mmpAnalyzePictureDirty == 0 && (mmpAnalyzeBlock.mmpAnalyzeMode == 0 || mmpAnalyzeBlock.mmpAnalyzeListKind != 0)) {
            menuDrawTexture(0x1B, mmpAnalyzeBlock.mmpAnalyzePicture, (s16)(mmpAnalyzeBlock.mmpAnalyzePictureMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzePictureMove.y >> 16), -1);
        }
        if (mmpAnalyzeArrowsOn != 0) {
            menuDrawSideArrow(0x1B, 0, 356, 24, 0, mmpAnalyzeBlock.mmpAnalyzeArrowLeftNudge);
            menuDrawSideArrow(0x1B, 1, 454, 24, 0, mmpAnalyzeBlock.mmpAnalyzeArrowRightNudge);
            mmpAnalyzeBlock.mmpAnalyzeArrowRightNudge = 0;
            mmpAnalyzeBlock.mmpAnalyzeArrowLeftNudge = 0;
        }
        break;
    case 3:
        mmpAnalyzeDrawPersonaFrames();
        stsDrawSkillHelp(9, 54, 119, -1, 0);
        stsDrawStatusCardFull(0x17, (s16)(mmpAnalyzeBlock.mmpAnalyzeCardMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzeCardMove.y >> 16), 0, 1);
        stsDrawStatusParams(0, 0x17, (s16)(mmpAnalyzeBlock.mmpAnalyzeParamMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzeParamMove.y >> 16));
        stsDrawStatusPersonality(0x17, mmpAnalyzeBlock.mmpAnalyzePersonalityMove.x >> 16, mmpAnalyzeBlock.mmpAnalyzePersonalityMove.y >> 16, 0, 1);
        if (mmpAnalyzeBlock.mmpAnalyzePicture != 0 && mmpAnalyzeBlock.mmpAnalyzePictureDirty == 0 && (mmpAnalyzeBlock.mmpAnalyzeMode == 0 || mmpAnalyzeBlock.mmpAnalyzeListKind != 0)) {
            menuDrawTexture(0x1B, mmpAnalyzeBlock.mmpAnalyzePicture, (s16)(mmpAnalyzeBlock.mmpAnalyzePictureMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzePictureMove.y >> 16), -1);
        }
        break;
    case 4:
        mmpAnalyzeDrawContractFrame();
        mmpAnalyzeDrawContractList();
        break;
    case 5:
        mmpAnalyzeDrawContractFrame();
        menuDialogDraw(0x11);
        mmpAnalyzeDrawContractList();
        break;
    case 6:
        mmpAnalyzeDrawDemonFrames();
        stsDrawStatusCardFull(0x17, (s16)(mmpAnalyzeBlock.mmpAnalyzeCardMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzeCardMove.y >> 16), 0, 0);
        stsDrawStatusParams(0, 0x17, (s16)(mmpAnalyzeBlock.mmpAnalyzeParamMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzeParamMove.y >> 16));
        stsDrawStatusPersonality(0x17, mmpAnalyzeBlock.mmpAnalyzePersonalityMove.x >> 16, mmpAnalyzeBlock.mmpAnalyzePersonalityMove.y >> 16, 0, 0);
        if (mmpAnalyzeArrowsOn != 0) {
            menuDrawSideArrow(0x1B, 0, 356, 24, 0, mmpAnalyzeBlock.mmpAnalyzeArrowLeftNudge);
            menuDrawSideArrow(0x1B, 1, 454, 24, 0, mmpAnalyzeBlock.mmpAnalyzeArrowRightNudge);
            mmpAnalyzeBlock.mmpAnalyzeArrowRightNudge = 0;
            mmpAnalyzeBlock.mmpAnalyzeArrowLeftNudge = 0;
        }
        break;
    case 7:
        mmpAnalyzeDrawDemonFrames();
        stsDrawStatusCardFull(0x17, (s16)(mmpAnalyzeBlock.mmpAnalyzeCardMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzeCardMove.y >> 16), 0, 0);
        stsDrawStatusParams(0, 0x17, (s16)(mmpAnalyzeBlock.mmpAnalyzeParamMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzeParamMove.y >> 16));
        stsDrawStatusPersonality(0x17, mmpAnalyzeBlock.mmpAnalyzePersonalityMove.x >> 16, mmpAnalyzeBlock.mmpAnalyzePersonalityMove.y >> 16, 0, 0);
        stsDrawSkillHelp(9, 54, 119, -1, 0);
        break;
    case 8:
        mmpAnalyzeDrawBattleFrames();
        stsDrawStatusCardFull(0x17, (s16)(mmpAnalyzeBlock.mmpAnalyzeCardMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzeCardMove.y >> 16), 0, 0);
        stsDrawStatusParams(0, 0x17, (s16)(mmpAnalyzeBlock.mmpAnalyzeParamMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzeParamMove.y >> 16));
        stsDrawStatusPersonality(0x17, mmpAnalyzeBlock.mmpAnalyzePersonalityMove.x >> 16, mmpAnalyzeBlock.mmpAnalyzePersonalityMove.y >> 16, 0, 0);
        break;
    case 9:
        mmpAnalyzeDrawBattleFrames();
        stsDrawStatusCardFull(0x17, (s16)(mmpAnalyzeBlock.mmpAnalyzeCardMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzeCardMove.y >> 16), 0, 0);
        stsDrawStatusParams(0, 0x17, (s16)(mmpAnalyzeBlock.mmpAnalyzeParamMove.x >> 16), (s16)(mmpAnalyzeBlock.mmpAnalyzeParamMove.y >> 16));
        stsDrawStatusPersonality(0x17, mmpAnalyzeBlock.mmpAnalyzePersonalityMove.x >> 16, mmpAnalyzeBlock.mmpAnalyzePersonalityMove.y >> 16, 0, 0);
        stsDrawSkillHelp(9, 54, 119, -1, 0);
        break;
    }
}
#else
INCLUDE_ASM(mmpAnalyzeDraw);
#endif

#ifdef NON_MATCHING
/* Dispatch/table layout, cursor loops and register allocation (2366 words differ; 47-word size difference) */
s32 mmpAnalyzeMain(void)
{
    s32 direction;
    s32 count;
    s32 previousEntry;
    u16 dialogText[32];
    u8 contractName[64];
    s16 oldCursor;
    s32 arcanaPictureId;
    s32 detailsPictureId;
    s16 releasedSlot;
    s16 rightSlot;
    s16 previousSkillContract;
    s16 leftSlot;
    s16 previousLeftContract;
    s16 previousRightContract;
    s16 previousContract;
    s16 nextSkillContract;
    s16 prevSkillContract;
    s16 lastPersonaCursor;
    s16 lastDemonCursor;
    s16 previousSlotToCheck;
    s16 nextSlotToCheck;
    s32 focusPictureId;
    s32 contractModelId;
    s32 contractHelpModelId;
    s32 oldListMode;
    s32 firstContract;
    s32 arcanaIndex;
    s32 nextPictureTimer;
    s32 contractDetailsWait;
    s32 nextDemonModelId;
    s32 helpModelWait;
    s32 demonModelWait;
    s32 releaseAnswer;
    s32 contractModelWait;
    s32 contractHelpModelWait;
    s32 oldContractMode;
    s32 arcanaCount;
    s32 arcanaCountDown;
    s32 arcanaPageCount;
    s32 pictureChanged;
    s32 result;
    s32 pictureTimer;
    s32 entryIndex;
    u16 contractDetailsId;
    u8 newDemonEntry;
    u8 newPersonaEntry;

    entryIndex = mmpAnalyzeBlock.mmpAnalyzeEntryTop + mmpAnalyzeBlock.mmpAnalyzeEntryCursor;
    arcanaIndex = mmpAnalyzeBlock.mmpAnalyzeArcanaTop + mmpAnalyzeBlock.mmpAnalyzeArcanaCursor;
    menuMoveUpdate(5, &mmpAnalyzeBlock.mmpAnalyzePictureMove);
    if (mmpAnalyzeModelRequest) {
        if (mmpAnalyzeModelId >= 0) {
            mmpAnalyzeModelOn = 0;
            menuMoveStart(&mmpAnalyzeBlock.mmpAnalyzeModelMove, 480, 132, 415, 132, 1, 0, 4);
            mmpAnalyzeLoadEnemy(mmpAnalyzeModelId);
            mmpAnalyzeModelOn = 1;
        } else {
            mmpAnalyzeModelOn = 0;
            mmpAnalyzeModelWait = 0;
        }
        mmpAnalyzeModelRequest = 0;
    }
    if (mmpAnalyzeModelOn == 1) {
        if (mmpAnalyzeModelId > 0) {
            menuMoveUpdate(5, &mmpAnalyzeBlock.mmpAnalyzeModelMove);
        }
    }

    switch (mmpAnalyzeBlock.mmpAnalyzeMode) {
    default:

    case 0:
            if (!mmpAnalyzeBlock.mmpAnalyzeArcanaFocus) {
                if (mmpAnalyzeGetListValue(entryIndex) != mmpAnalyzeModelId) {
                    if (++mmpAnalyzeModelWait >= 31) {
                        mmpAnalyzeModelWait = 0;
                        mmpAnalyzeModelId = mmpAnalyzeGetListValue(entryIndex);
                        mmpAnalyzeModelRequest = 1;
                    }
                }
            }
            if (menuCheckCancel(NULL, 0, 1)) {
                mmpAnalyzeBlock.mmpAnalyzeEntryTop = 0;
                mmpAnalyzeBlock.mmpAnalyzeEntryCursor = 0;
                if (mmpAnalyzeBlock.mmpAnalyzeArcanaFocus) {
                    result = 1;
                    mmpAnalyzeFree();
                } else {
                    result = 0;
                    mmpAnalyzeBlock.mmpAnalyzeArcanaFocus = 1;
                    mmpAnalyzeModelOn = 0;
                }
                goto finishUpdate;
            }
            goto checkContractList;

    case 8:
        result = 1;
        if (menuCheckCancel(NULL, 0, 1) != 0) {
            goto finishUpdate;
        }
        if (menuCheckTriangle(0, 0) == 0) {
            goto updateSkillCursor;
        }
        if (stsGetFirstSkillId(0U) == DAT_SKILL_NULL) {
            goto playDenied;
        }
        sndPlaySe(0, 0);
        stsSetSkillHelpOpen(1);
        result = 0;
        mmpAnalyzeBlock.mmpAnalyzeMode = 7;
        goto finishUpdate;

    case 1:
        if (menuCheckCancel(NULL, 0, 1) == 0) {
            goto checkPersonaConfirm;
        }
        mmpAnalyzeBlock.mmpAnalyzeEntryTop = 0;
        result = 1;
        mmpAnalyzeBlock.mmpAnalyzeEntryCursor = 0;
        if (mmpAnalyzeBlock.mmpAnalyzeArcanaFocus == 0) {
            goto returnToPersonaArcana;
        }
        goto handlePersonaScroll;

    case 9:
        if (menuCheckCancel(NULL, 0, 0) == 0) {
            goto checkStandaloneSkillHelpStart;
        }
        goto closeStandaloneSkillHelp;

    case 7:
        if (mmpAnalyzeBlock.mmpAnalyzeReturnMode != 4) {
            goto checkSkillHelpModel;
        }
        goto checkContractHelpModel;

    case 6:
        menuGaugeAnimStep();
        if (mmpAnalyzeBlock.mmpAnalyzeReturnMode != 4) {
            goto checkDemonModel;
        }
        goto checkContractModel;

    case 5:
        menuStrCat(contractName, mmpReleaseContractPrefix, (u8 *)datGetName(0, sysGameWork.contractIds[mmpAnalyzeBlock.mmpAnalyzeContractCursor] & 0x7FF));
        menuStrCat((u8 *)dialogText, contractName, mmpReleaseContractText);
        releaseAnswer = menuDialogRunYesNo(dialogText, &cmpYesNoText, 0);
        if (releaseAnswer != 1) {
            goto finishReleaseDialog;
        }
        goto releaseContract;

    case 4:
        contractModelId = sysGameWork.contractIds[mmpAnalyzeBlock.mmpAnalyzeContractCursor] & 0x7FF;
        if (contractModelId == mmpAnalyzeModelId) {
            goto checkContractActions;
        }
        if (mmpAnalyzeModelOn != 0) {
            goto checkContractActions;
        }
        contractModelWait = mmpAnalyzeModelWait + 1;
        mmpAnalyzeModelWait = contractModelWait;
        if (contractModelWait < 0x1F) {
            goto checkContractActions;
        }
        mmpAnalyzeModelRequest = 1;
        mmpAnalyzeModelWait = 0;
        mmpAnalyzeModelId = contractModelId;
        goto checkContractActions;

    case 3:
        if (menuCheckCancel(NULL, 0, 0) == 0) {
            goto checkPersonaSkillHelpStart;
        }
        goto closePersonaSkillHelp;

    case 2:
        menuGaugeAnimStep();
        if (menuCheckCancel(NULL, 0, 1) != 0) {
            goto returnToPersonaList;
        }
        if (menuCheckTriangle(0, 0) == 0) {
            goto browsePersonaSkills;
        }
        if (stsGetFirstSkillId(0U) == DAT_SKILL_NULL) {
            goto denyPersonaSkillHelp;
        }
        sndPlaySe(0, 0);
        stsSetSkillHelpOpen(1);
        pictureChanged = 0;
        mmpAnalyzeBlock.mmpAnalyzeMode = 3;
        goto checkPersonaWrap;
    }

finishUpdate:
    pictureTimer = mmpAnalyzeBlock.mmpAnalyzePictureDirty;
updatePictureTimer:
    if (pictureTimer == 0) {
        goto finishMode;
    }
    nextPictureTimer = pictureTimer + 1;
    mmpAnalyzeBlock.mmpAnalyzePictureDirty = nextPictureTimer;
    if (nextPictureTimer >= 0x1F) {
        goto refreshDelayedPicture;
    }
finishMode:
    if (result == 1) {
        goto closePicture;
    }
    return result;
closePicture:
    fldSetPictureDrawMode(0);
    return result;
checkContractList:
    if (!menuCheckTriangle(0, 0)) {
        goto checkDemonConfirm;
    }
    if (!sysGameWork.contractIds[0]) {
        goto playDenied;
    }
    sndPlaySe(0, 0);
    mmpAnalyzeModelId = -1;
    mmpAnalyzeBlock.mmpAnalyzeMode = 4;
    mmpAnalyzeModelWait = 0;
    mmpAnalyzeModelOn = 0;
    mmpAnalyzeStartMoves();
    menuStartSideBarMoveIn();
    if ((sysGameWork.contractIds[0] & 0x7FFF) ||
        (sysGameWork.contractIds[1] & 0x7FFF) ||
        (sysGameWork.contractIds[2] & 0x7FFF)) {
        s32 pass;
        s32 slot;
        for (pass = 0; pass < 2; pass++) {
            for (slot = 0; slot < 2; slot++) {
                if (!sysGameWork.contractIds[slot]) {
                    sysGameWork.contractIds[slot] = sysGameWork.contractIds[slot + 1];
                    sysGameWork.contractIds[slot + 1] = 0;
                }
            }
        }
    }
    mmpAnalyzeBlock.mmpAnalyzeContractCursor = 0;
    for (;;) {
        s32 moving = menuMoveUpdate(5, &mmpAnalyzeBlock.mmpAnalyzeContractMove);
        if ((moving | menuUpdateBarMoves()) == 0)
            break;
        if (menuCheckCancel(NULL, 0, 1)) {
            mmpAnalyzeBlock.mmpAnalyzeMode = 0;
            goto waitContractAbort;
        }
        sysWaitFrame(0);
    }
keepMenuOpen:
    result = 0;
    goto finishUpdate;

handlePersonaScroll:
    if (sysPadCheckRepeat(0x10U) == 0) {
        goto checkPersonaDown;
    }
    arcanaCount = cmpGetAnalyzeEntryCount();
    if (mmpAnalyzeBlock.mmpAnalyzeArcanaFocus == 0) {
        goto movePersonaEntryUp;
    }
    pictureChanged = mmpAnalyzeMoveArcanaCursor(arcanaCount, arcanaIndex, -1);
    mmpAnalyzeBlock.mmpAnalyzeCursorWrap = 0;
    goto queuePersonaPicture;

closeStandaloneSkillHelp:
    sndPlaySe(0, 1);
    stsSetSkillHelpOpen(0);
    result = 0;
    mmpAnalyzeBlock.mmpAnalyzeMode = 8;
    goto finishUpdate;

checkSkillHelpModel:
    if (mmpAnalyzeGetListValue((u8) entryIndex) == mmpAnalyzeModelId) {
        goto checkSkillHelpCancel;
    }
    helpModelWait = mmpAnalyzeModelWait + 1;
    mmpAnalyzeModelWait = helpModelWait;
    if (helpModelWait >= 0x1F) {
        goto requestSkillHelpModel;
    }
checkSkillHelpCancel:
    if (menuCheckCancel(NULL, 0, 0) != 0) {
        goto closeDemonSkillHelp;
    }
    if (sysPadCheckTrigger(0x1000U) == 0) {
        goto updateSkillCursor;
    }
closeDemonSkillHelp:
    sndPlaySe(0, 1);
    stsSetSkillHelpOpen(0);
    mmpAnalyzeBlock.mmpAnalyzeMode = 6;
    menuRunFlashSyncUpdate(&mmpAnalyzeBlock.mmpAnalyzeContractFlashUpdate, &mmpAnalyzeBlock.mmpAnalyzeArcanaFlashFrame);
    result = 0;
    goto finishUpdate;

checkDemonModel:
    if (mmpAnalyzeGetListValue((u8) entryIndex) == mmpAnalyzeModelId) {
        goto checkDemonDetailsCancel;
    }
    demonModelWait = mmpAnalyzeModelWait + 1;
    mmpAnalyzeModelWait = demonModelWait;
    if (demonModelWait >= 0x1F) {
        goto requestDemonModel;
    }
checkDemonDetailsCancel:
    if (menuCheckCancel(NULL, 0, 1) == 0) {
        goto checkDemonSkillHelp;
    }
    mmpAnalyzeBlock.mmpAnalyzeMode = ((u32) mmpAnalyzeBlock.mmpAnalyzeReturnMode >= 0xAU) ? 0 : mmpAnalyzeBlock.mmpAnalyzeReturnMode;
    mmpAnalyzeStartMoves();
    stsResetSkillCursor();
    if (mmpAnalyzeBlock.mmpAnalyzeMode == 0) {
        goto waitDemonList;
    }
    if (mmpAnalyzeBlock.mmpAnalyzeMode == 4) {
        goto waitContractList;
    }
checkSkillWrap:
    result = 0;
    if (sysPadCheckHeld(0x100) != 0) {
        goto finishUpdate;
    }
    if (sysPadCheckHeld(0x200) == 0) {
        goto enableWrap;
    }
    result = 0;
    goto finishUpdate;
enableWrap:
    result = 0;
    mmpAnalyzeBlock.mmpAnalyzeCursorWrap = 1;
    goto finishUpdate;

finishReleaseDialog:
    if (releaseAnswer <= 0) {
        goto keepMenuOpen;
    }
    result = 0;
    if (releaseAnswer >= 4) {
        goto finishUpdate;
    }
    mmpAnalyzeBlock.mmpAnalyzeMode = 4;
    goto finishUpdate;

checkContractActions:
    if (menuCheckCancel(NULL, 0, 1) != 0) {
        goto returnToDemonList;
    }
    if (sysPadCheckTrigger(0x2000U) == 0) {
        goto checkReleasePrompt;
    }
    firstContract = sysGameWork.cancelIds & 0x7FFF;
    if (firstContract != 0) {
        goto countContracts;
    }
    if (sysGameWork.statusBasicBuf & 0x7FFF) {
        goto countContracts;
    }
    result = 0;
    if (!(sysGameWork.analyzeFlags & 0x7FFF)) {
        goto finishUpdate;
    }
countContracts:
    if (((firstContract != 0) + ((sysGameWork.statusBasicBuf & 0x7FFF) != 0) + ((sysGameWork.analyzeFlags & 0x7FFF) != 0)) < 2) {
        goto hideContractArrows;
    }
    mmpAnalyzeArrowsOn = 1;
openContractDetails:
    sndPlaySe(0, 0);
    menuRunFlashSync(&mmpAnalyzeBlock.mmpAnalyzeContractCursorAnim);
    result = 0;
    stsSetupDemon(sysGameWork.contractIds[mmpAnalyzeBlock.mmpAnalyzeContractCursor], 0);
    oldContractMode = mmpAnalyzeBlock.mmpAnalyzeMode;
    mmpAnalyzeBlock.mmpAnalyzeMode = 6;
    mmpAnalyzeBlock.mmpAnalyzeReturnMode = oldContractMode;
    menuGaugeAnimReset();
    mmpAnalyzeStartMoves();
    menuStartSideBarMoveIn();
    mmpAnalyzeWaitMoves();
    pictureTimer = mmpAnalyzeBlock.mmpAnalyzePictureDirty;
    goto updatePictureTimer;

closePersonaSkillHelp:
    sndPlaySe(0, 1);
    stsSetSkillHelpOpen(0);
    result = 0;
    mmpAnalyzeBlock.mmpAnalyzeMode = 2;
    goto finishUpdate;

refreshDelayedPicture:
    menuMoveStart(&mmpAnalyzeBlock.mmpAnalyzePictureMove, 0x1E2, 0x22, 0x178, 0x22, 1, 0, 4);
    if (mmpAnalyzeBlock.mmpAnalyzeArcanaFocus != 0) {
        goto block_115;
    }
    goto chooseDelayedListPicture;
block_115:
    entryIndex = fldLocation.mmpAnalyzeRecBuf[mmpAnalyzeBlock.mmpAnalyzeArcanaTop + mmpAnalyzeBlock.mmpAnalyzeArcanaCursor];
    if (entryIndex < 0x17) {
        goto loadDelayedPicture;
    }
    entryIndex += 0x108;
loadDelayedPicture:
    if (entryIndex == mmpAnalyzeBlock.mmpAnalyzePictureId) {
        goto clearPictureTimer;
    }
    mmpAnalyzeBlock.mmpAnalyzePictureId = entryIndex;
    drawLoadPictureGz(entryIndex, mmpAnalyzeBlock.mmpAnalyzePicture);
clearPictureTimer:
    mmpAnalyzeBlock.mmpAnalyzePictureDirty = 0;
    goto finishMode;
chooseDelayedListPicture:
    if (mmpAnalyzeBlock.mmpAnalyzeListKind == 0) {
        goto loadDelayedPicture;
    }
    entryIndex = mmpAnalyzeGetListValue(mmpAnalyzeBlock.mmpAnalyzeEntryTop + mmpAnalyzeBlock.mmpAnalyzeEntryCursor) + 0x88;
    goto loadDelayedPicture;
playDenied:
    sndPlaySe(0, 4);
    result = 0;
    goto finishUpdate;
checkStandaloneSkillHelpStart:
    if (sysPadCheckTrigger(0x1000U) != 0) {
        goto closeStandaloneSkillHelp;
    }
updateSkillCursor:
    stsUpdateSkillCursor(0U);
    result = 0;
    goto finishUpdate;
returnToPersonaList:
    mmpAnalyzeBlock.mmpAnalyzeMode = 1;
    mmpAnalyzeStartMoves();
    pictureChanged = 0;
    stsResetSkillCursor();
    mmpAnalyzeWaitMoves();
checkPersonaWrap:
    result = 0;
    if (sysPadCheckHeld(0x100) == 0) {
        goto checkPersonaRightHeld;
    }
queuePersonaPicture:
    if (pictureChanged == 0) {
        goto finishUpdate;
    }
    mmpAnalyzeBlock.mmpAnalyzePictureDirty = 1;
    goto finishUpdate;
returnToDemonList:
    mmpAnalyzeBlock.mmpAnalyzeMode = 0;
    mmpAnalyzeModelId = -1;
    mmpAnalyzeModelWait = 0;
    mmpAnalyzeModelOn = 0;
    mmpAnalyzeStartMoves();
    menuMoveStart(&mmpAnalyzeBlock.mmpAnalyzeModelBoxMove, 0x161, 0x1A, 0x161, 0x1A, 0, 0, 4);
    menuStartSideBarMoveIn();
    for (;;) {
        s32 moving = menuMoveUpdate(5, &mmpAnalyzeBlock.mmpAnalyzeListMove);
        if ((moving | menuUpdateBarMoves()) == 0)
            break;
        sysWaitFrame(0);
    }
    result = 0;
    goto finishUpdate;
checkPersonaSkillHelpStart:
    if (sysPadCheckTrigger(0x1000U) != 0) {
        goto closePersonaSkillHelp;
    }
    goto updateSkillCursor;
checkContractHelpModel:
    contractHelpModelId = sysGameWork.contractIds[mmpAnalyzeBlock.mmpAnalyzeContractCursor] & 0x7FFF;
    if (contractHelpModelId == mmpAnalyzeModelId) {
        goto checkSkillHelpCancel;
    }
    contractHelpModelWait = mmpAnalyzeModelWait + 1;
    mmpAnalyzeModelWait = contractHelpModelWait;
    if (contractHelpModelWait < 0x1F) {
        goto checkSkillHelpCancel;
    }
    mmpAnalyzeModelRequest = 1;
    mmpAnalyzeModelId = contractHelpModelId;
    mmpAnalyzeModelWait = 0;
    goto checkSkillHelpCancel;
checkContractModel:
    contractDetailsId = sysGameWork.contractIds[mmpAnalyzeBlock.mmpAnalyzeContractCursor];
    if (contractDetailsId == mmpAnalyzeModelId) {
        goto checkDemonDetailsCancel;
    }
    if (mmpAnalyzeModelOn != 0) {
        goto checkDemonDetailsCancel;
    }
    contractDetailsWait = mmpAnalyzeModelWait + 1;
    mmpAnalyzeModelWait = contractDetailsWait;
    if (contractDetailsWait < 0x1F) {
        goto checkDemonDetailsCancel;
    }
    mmpAnalyzeModelRequest = 1;
    mmpAnalyzeModelWait = 0;
    mmpAnalyzeModelId = (s32) contractDetailsId;
    goto checkDemonDetailsCancel;
checkPersonaRightHeld:
    result = 0;
    if (sysPadCheckHeld(0x200) != 0) {
        goto queuePersonaPicture;
    }
    mmpAnalyzeBlock.mmpAnalyzeCursorWrap = 1;
    goto queuePersonaPicture;
checkPersonaConfirm:
    if (menuCheckConfirm(NULL, 1, 1) == 0) {
        goto continuePersonaBrowse;
    }
    goto confirmPersona;
continuePersonaBrowse:
    result = 0;
    goto handlePersonaScroll;
releaseContract:
    fldGetLocationRun(0, sysGameWork.contractIds[mmpAnalyzeBlock.mmpAnalyzeContractCursor]);
    releasedSlot = mmpAnalyzeBlock.mmpAnalyzeContractCursor;
    if ((sysGameWork.contractIds[releasedSlot] & 0x7FF) <= 0) {
        goto chooseRemainingContract;
    }
closeReleaseDialog:
    mmpAnalyzeBlock.mmpAnalyzeMode = 4;
    result = 0;
    mmpAnalyzeModelId = -1;
    mmpAnalyzeModelWait = 0;
    mmpAnalyzeModelOn = 0;
    goto finishUpdate;
confirmPersona:
    if (mmpAnalyzeCountAnalyzed(mmpAnalyzeBlock.mmpAnalyzeArcanaTop + mmpAnalyzeBlock.mmpAnalyzeArcanaCursor) != 0) {
        goto selectPersonaArcanaOrEntry;
    }
    result = 0;
    goto finishUpdate;
selectPersonaArcanaOrEntry:
    if (mmpAnalyzeBlock.mmpAnalyzeArcanaFocus == 0) {
        goto openPersonaDetails;
    }
    mmpAnalyzeBlock.mmpAnalyzeArcanaFocus = 0;
    menuMoveStart(&mmpAnalyzeBlock.mmpAnalyzePictureMove, 0x1E2, 0x22, 0x178, 0x22, 1, 0, 4);
    if (mmpAnalyzeBlock.mmpAnalyzeArcanaFocus != 0) {
        goto block_161;
    }
    goto chooseFocusListPicture;
block_161:
    focusPictureId = fldLocation.mmpAnalyzeRecBuf[mmpAnalyzeBlock.mmpAnalyzeArcanaTop + mmpAnalyzeBlock.mmpAnalyzeArcanaCursor];
    if (focusPictureId < 0x17) {
        goto block_164;
    }
    focusPictureId += 0x108;
block_164:
    if (focusPictureId == mmpAnalyzeBlock.mmpAnalyzePictureId) {
        goto resetPersonaCursor;
    }
    mmpAnalyzeBlock.mmpAnalyzePictureId = focusPictureId;
    drawLoadPictureGz(focusPictureId, mmpAnalyzeBlock.mmpAnalyzePicture);
resetPersonaCursor:
    mmpAnalyzeBlock.mmpAnalyzeEntryTop = 0;
    result = 0;
    mmpAnalyzeBlock.mmpAnalyzeEntryCursor = 0;
    menuRunFlashSyncUpdate(&mmpAnalyzeBlock.mmpAnalyzeArcanaCursorAnim, &mmpAnalyzeBlock.mmpAnalyzeArcanaFlashFrame);
    goto finishUpdate;
checkDemonConfirm:
    if (menuCheckConfirm(NULL, 1, 1) == 0) {
        goto checkDemonUp;
    }
    result = 0;
    if (mmpAnalyzeCountAnalyzed(mmpAnalyzeBlock.mmpAnalyzeArcanaTop + mmpAnalyzeBlock.mmpAnalyzeArcanaCursor) == 0) {
        goto finishUpdate;
    }
    if (mmpAnalyzeBlock.mmpAnalyzeArcanaFocus != 0) {
        goto selectDemonArcana;
    }
    goto openDemonDetails;
selectDemonArcana:
    mmpAnalyzeBlock.mmpAnalyzeEntryTop = 0;
    result = 0;
    mmpAnalyzeBlock.mmpAnalyzeArcanaFocus = 0;
    mmpAnalyzeBlock.mmpAnalyzeEntryCursor = 0;
    menuRunFlashSyncUpdate(&mmpAnalyzeBlock.mmpAnalyzeArcanaCursorAnim, &mmpAnalyzeBlock.mmpAnalyzeArcanaFlashFrame);
    mmpAnalyzeModelId = entryIndex;
    mmpAnalyzeModelWait = 0;
    mmpAnalyzeModelOn = 0;
    goto finishUpdate;
waitContractAbort:
    mmpAnalyzeModelOn = 0;
    stsResetSkillCursor();
    mmpAnalyzeStartMoves();
    menuMoveStart(&mmpAnalyzeBlock.mmpAnalyzeModelBoxMove, 0x161, 0x1A, 0x161, 0x1A, 0, 0, 4);
    menuStartSideBarMoveIn();
    for (;;) {
        s32 moving = menuMoveUpdate(5, &mmpAnalyzeBlock.mmpAnalyzeListMove);
        if ((moving | menuUpdateBarMoves()) == 0)
            break;
        sysWaitFrame(0);
    }
    result = 0;
    goto finishUpdate;
checkDemonUp:
    if (sysPadCheckRepeat(0x10U) == 0) {
        goto checkDemonDown;
    }
    if (mmpAnalyzeBlock.mmpAnalyzeArcanaFocus != 0) {
        goto moveDemonArcanaUp;
    }
    goto moveDemonEntryUp;
moveDemonArcanaUp:
    mmpAnalyzeMoveArcanaCursor(cmpGetAnalyzeEntryCount(), arcanaIndex, -1);
clearDemonWrap:
    result = 0;
    mmpAnalyzeBlock.mmpAnalyzeCursorWrap = 0;
    goto finishUpdate;
checkPersonaDown:
    if (sysPadCheckRepeat(0x40U) == 0) {
        goto checkPersonaPageUp;
    }
    arcanaCount = cmpGetAnalyzeEntryCount();
    if (mmpAnalyzeBlock.mmpAnalyzeArcanaFocus == 0) {
        goto movePersonaEntryDown;
    }
    pictureChanged = mmpAnalyzeMoveArcanaCursor(arcanaCount, arcanaIndex, 1);
    mmpAnalyzeBlock.mmpAnalyzeCursorWrap = 0;
    goto queuePersonaPicture;
waitDemonList:
    menuMoveStart(&mmpAnalyzeBlock.mmpAnalyzeModelBoxMove, 0x161, 0x1A, 0x161, 0x1A, 0, 0, 4);
    while (menuMoveUpdate(5, &mmpAnalyzeBlock.mmpAnalyzeListMove) != 0)
        sysWaitFrame(0);
    goto checkSkillWrap;
clearPersonaWrap:
    pictureChanged = 0;
    mmpAnalyzeBlock.mmpAnalyzeCursorWrap = 0;
    goto queuePersonaPicture;
checkDemonSkillHelp:
    if (menuCheckTriangle(0, 0) == 0) {
        goto browseDemonSkills;
    }
    if (stsGetFirstSkillId(0U) == DAT_SKILL_NULL) {
        goto denyDemonSkillHelp;
    }
    sndPlaySe(0, 0);
    stsSetSkillHelpOpen(1);
    mmpAnalyzeBlock.mmpAnalyzeMode = 7;
    goto checkSkillWrap;
browsePersonaSkills:
    if (sysPadGetRepeatBits(0x100) != 0)
        direction = -1;
    else if (sysPadGetRepeatBits(0x200) != 0)
        direction = 1;
    else
        goto updatePersonaSkillCursor;
    count = mmpAnalyzeCountAnalyzed(mmpAnalyzeBlock.mmpAnalyzeArcanaTop + mmpAnalyzeBlock.mmpAnalyzeArcanaCursor);
    if (count < 2 || mmpAnalyzeMoveEntryCursor(count, direction) == entryIndex)
        goto keepPersonaPicture;
    sndPlaySe(0, 2);
    mmpAnalyzeModelId = -1;
    newPersonaEntry = mmpAnalyzeBlock.mmpAnalyzeEntryTop + mmpAnalyzeBlock.mmpAnalyzeEntryCursor;
    pictureChanged = 1;
    if (direction < 0)
        mmpAnalyzeBlock.mmpAnalyzeArrowLeftNudge = 1;
    else
        mmpAnalyzeBlock.mmpAnalyzeArrowRightNudge = 1;
    mmpAnalyzeBlock.mmpAnalyzeCursorWrap = 0;
    mmpAnalyzeModelWait = 0;
    stsSetupDemon(mmpAnalyzeGetListValue(newPersonaEntry), 0);
    sysTaskBootNopR(0, 1);
    stsResetSkillCursor();
    menuGaugeAnimReset();
    goto checkPersonaWrap;
checkPersonaPageUp:
    if (sysPadCheckRepeatDir(0x80U) == 0) {
        goto checkPersonaPageDown;
    }
    arcanaPageCount = cmpGetAnalyzeEntryCount();
    if (mmpAnalyzeBlock.mmpAnalyzeArcanaFocus != 0) {
        goto movePersonaPageUp;
    }
    goto selectFirstPersonaEntry;
movePersonaPageUp:
    if (mmpAnalyzePageArcanaCursor(arcanaPageCount, -13) == arcanaIndex)
        goto finishUpdate;
finishPersonaPage:
    sndPlaySe(0, 2);
    mmpAnalyzeGetEntryRec(mmpAnalyzeBlock.mmpAnalyzeArcanaTop + mmpAnalyzeBlock.mmpAnalyzeArcanaCursor);
    mmpAnalyzeBlock.mmpAnalyzePictureDirty = 1;
    goto finishUpdate;
returnToPersonaArcana:
    mmpAnalyzeBlock.mmpAnalyzeArcanaFocus = 1;
    menuMoveStart(&mmpAnalyzeBlock.mmpAnalyzePictureMove, 0x1E2, 0x22, 0x178, 0x22, 1, 0, 4);
    if (mmpAnalyzeBlock.mmpAnalyzeArcanaFocus != 0) {
        goto block_241;
    }
    goto choosePersonaListPicture;
block_241:
    arcanaPictureId = fldLocation.mmpAnalyzeRecBuf[mmpAnalyzeBlock.mmpAnalyzeArcanaTop + mmpAnalyzeBlock.mmpAnalyzeArcanaCursor];
    if (arcanaPictureId < 0x17) {
        goto block_244;
    }
    arcanaPictureId += 0x108;
block_244:
    if (arcanaPictureId == mmpAnalyzeBlock.mmpAnalyzePictureId) {
        goto continuePersonaBrowse;
    }
    mmpAnalyzeBlock.mmpAnalyzePictureId = arcanaPictureId;
    drawLoadPictureGz(arcanaPictureId, mmpAnalyzeBlock.mmpAnalyzePicture);
    result = 0;
    goto handlePersonaScroll;
moveDemonEntryUp:
    direction = -1;
moveDemonEntry:
    count = mmpAnalyzeCountAnalyzed(mmpAnalyzeBlock.mmpAnalyzeArcanaTop + mmpAnalyzeBlock.mmpAnalyzeArcanaCursor);
    previousEntry = mmpAnalyzeBlock.mmpAnalyzeEntryTop + mmpAnalyzeBlock.mmpAnalyzeEntryCursor;
    if (mmpAnalyzeMoveEntryCursor(count, direction) == previousEntry)
        goto clearDemonWrap;
    sndPlaySe(0, 2);
    mmpAnalyzeModelId = -1;
    result = 0;
    mmpAnalyzeModelWait = 0;
    mmpAnalyzeModelOn = 0;
    mmpAnalyzeBlock.mmpAnalyzeCursorWrap = 0;
    goto finishUpdate;
checkReleasePrompt:
    if (menuCheckSquare(0, 0) == 0) {
        goto checkPreviousContract;
    }
    if (sysGameWork.cancelIds & 0x7FFF) {
        goto openReleasePrompt;
    }
    if (sysGameWork.statusBasicBuf & 0x7FFF) {
        goto openReleasePrompt;
    }
    if (sysGameWork.analyzeFlags & 0x7FFF) {
        goto openReleasePrompt;
    }
    result = 0;
    goto finishUpdate;
openReleasePrompt:
    sndPlaySe(0, 0);
    menuRunFlashSync(&mmpAnalyzeBlock.mmpAnalyzeContractCursorAnim);
    mmpAnalyzeBlock.mmpAnalyzeMode = 5;
    result = 0;
    mmpAnalyzeStartMoves();
    goto finishUpdate;
browseDemonSkills:
    if (sysPadGetRepeatBits(0x100) == 0) {
        goto block_266;
    }
    if (mmpAnalyzeArrowsOn == 1) {
        goto selectPreviousSkillEntry;
    }
block_266:
    if (sysPadGetRepeatBits(0x200) == 0) {
        goto block_268;
    }
    if (mmpAnalyzeArrowsOn == 1) {
        goto block_269;
    }
block_268:
    stsUpdateSkillCursor(0U);
    goto checkSkillWrap;
block_269:
    if (mmpAnalyzeBlock.mmpAnalyzeReturnMode == 4) {
        goto block_271;
    }
    goto moveSkillEntryRight;
block_271:
    previousSkillContract = mmpAnalyzeBlock.mmpAnalyzeContractCursor;
    do {
        nextSkillContract = (u16)mmpAnalyzeBlock.mmpAnalyzeContractCursor + 1;
        mmpAnalyzeBlock.mmpAnalyzeContractCursor = nextSkillContract;
        if (nextSkillContract >= 3) {
            if (!mmpAnalyzeBlock.mmpAnalyzeCursorWrap) {
                mmpAnalyzeBlock.mmpAnalyzeContractCursor = previousSkillContract;
                break;
            }
            mmpAnalyzeBlock.mmpAnalyzeContractCursor = 0;
        }
    } while (!(sysGameWork.contractIds[mmpAnalyzeBlock.mmpAnalyzeContractCursor] & 0x7FFF));
    if (previousSkillContract == mmpAnalyzeBlock.mmpAnalyzeContractCursor) {
        goto clearSkillWrap;
    }
    sndPlaySe(0, 2);
    mmpAnalyzeBlock.mmpAnalyzeArrowRightNudge = 1;
    mmpAnalyzeModelId = -1;
    mmpAnalyzeModelWait = 0;
    mmpAnalyzeModelOn = 0;
    stsSetupDemon(sysGameWork.contractIds[mmpAnalyzeBlock.mmpAnalyzeContractCursor] & 0x7FFF, 0U);
    stsResetSkillCursor();
    menuGaugeAnimReset();
clearSkillWrap:
    mmpAnalyzeBlock.mmpAnalyzeCursorWrap = 0;
    goto checkSkillWrap;
checkDemonDown:
    if (sysPadCheckRepeat(0x40U) == 0) {
        goto checkDemonPageUp;
    }
    arcanaCountDown = cmpGetAnalyzeEntryCount();
    if (mmpAnalyzeBlock.mmpAnalyzeArcanaFocus == 0) {
        goto moveDemonEntryDown;
    }
    mmpAnalyzeMoveArcanaCursor(arcanaCountDown, arcanaIndex, 1);
    goto clearDemonWrap;
movePersonaEntryUp:
    direction = -1;
movePersonaEntry:
    count = mmpAnalyzeCountAnalyzed(mmpAnalyzeBlock.mmpAnalyzeArcanaTop + mmpAnalyzeBlock.mmpAnalyzeArcanaCursor);
    if (mmpAnalyzeMoveEntryCursor(count, direction) == entryIndex)
        goto clearPersonaWrap;
    sndPlaySe(0, 2);
    pictureChanged = 1;
    mmpAnalyzeBlock.mmpAnalyzeCursorWrap = 0;
    goto queuePersonaPicture;
denyPersonaSkillHelp:
    sndPlaySe(0, 4);
    pictureChanged = 0;
    goto checkPersonaWrap;
openDemonDetails:
    if (mmpAnalyzeCountAnalyzed(mmpAnalyzeBlock.mmpAnalyzeArcanaTop + mmpAnalyzeBlock.mmpAnalyzeArcanaCursor) < 2) {
        goto hideDemonArrows;
    }
    mmpAnalyzeArrowsOn = 1;
showDemonDetails:
    menuRunFlashSync(&mmpAnalyzeBlock.mmpAnalyzeEntryCursorAnim);
    oldListMode = mmpAnalyzeBlock.mmpAnalyzeMode;
    mmpAnalyzeBlock.mmpAnalyzeMode = 6;
    result = 0;
    mmpAnalyzeBlock.mmpAnalyzeReturnMode = oldListMode;
    stsSetupDemon(mmpAnalyzeGetListValue((u8) entryIndex), 0U);
    sysTaskBootNopR(0, 0);
    menuGaugeAnimReset();
    mmpAnalyzeStartMoves();
    mmpAnalyzeWaitMoves();
    pictureTimer = mmpAnalyzeBlock.mmpAnalyzePictureDirty;
    goto updatePictureTimer;
checkPersonaPageDown:
    if (sysPadCheckRepeatDir(0x20U) == 0)
        goto checkPersonaScrollHeld;
    arcanaPageCount = cmpGetAnalyzeEntryCount();
    if (mmpAnalyzeBlock.mmpAnalyzeArcanaFocus == 0)
        goto selectLastPersonaEntry;
    if (mmpAnalyzePageArcanaCursor(arcanaPageCount, 13) == arcanaIndex)
        goto finishUpdate;
    goto finishPersonaPage;
keepPersonaPicture:
    pictureChanged = 0;
    goto checkPersonaWrap;
requestSkillHelpModel:
    mmpAnalyzeModelRequest = 1;
    mmpAnalyzeModelWait = 0;
    mmpAnalyzeModelId = mmpAnalyzeGetListValue((u8) entryIndex);
    goto checkSkillHelpCancel;
requestDemonModel:
    mmpAnalyzeModelWait = 0;
    nextDemonModelId = mmpAnalyzeGetListValue((u8) entryIndex);
    mmpAnalyzeModelRequest = 1;
    mmpAnalyzeModelId = nextDemonModelId;
    goto checkDemonDetailsCancel;
choosePersonaListPicture:
    /* This path has just restored Arcana focus; a list picture is only used for personas. */
    if (mmpAnalyzeBlock.mmpAnalyzeListKind == 0)
        goto continuePersonaBrowse;
    arcanaPictureId = mmpAnalyzeGetListValue(mmpAnalyzeBlock.mmpAnalyzeEntryTop + mmpAnalyzeBlock.mmpAnalyzeEntryCursor) + 0x88;
    goto block_244;
waitContractList:
    menuMoveStart(&mmpAnalyzeBlock.mmpAnalyzeModelBoxMove, 0x161, 0x1A, 0x161, 0x1A, 0, 0, 4);
    menuStartSideBarMoveIn();
    for (;;) {
        s32 moving = menuMoveUpdate(5, &mmpAnalyzeBlock.mmpAnalyzeContractMove);
        if ((moving | menuUpdateBarMoves()) == 0)
            break;
        sysWaitFrame(0);
    }
    goto checkSkillWrap;
denyDemonSkillHelp:
    sndPlaySe(0, 4);
    goto checkSkillWrap;
checkDemonPageUp:
    if (sysPadCheckRepeatDir(0x80U) == 0) {
        goto checkDemonPageDown;
    }
    if (mmpAnalyzeBlock.mmpAnalyzeArcanaFocus != 0) {
        goto moveDemonPageUp;
    }
    oldCursor = mmpAnalyzeBlock.mmpAnalyzeEntryCursor;
    mmpAnalyzeBlock.mmpAnalyzeEntryCursor = 0;
    if (oldCursor == 0) {
        goto keepMenuOpen;
    }
resetDemonModel:
    sndPlaySe(0, 2);
    result = 0;
    mmpAnalyzeModelId = -1;
    mmpAnalyzeModelWait = 0;
    mmpAnalyzeModelOn = 0;
    goto finishUpdate;
movePersonaEntryDown:
    direction = 1;
    goto movePersonaEntry;
hideContractArrows:
    mmpAnalyzeArrowsOn = 0;
    goto openContractDetails;
updatePersonaSkillCursor:
    stsUpdateSkillCursor(0U);
    pictureChanged = 0;
    goto checkPersonaWrap;
chooseRemainingContract:
    if (releasedSlot == releaseAnswer) {
        goto block_374;
    }
    if (releasedSlot != 2) {
        goto block_372;
    }
    mmpAnalyzeBlock.mmpAnalyzeContractCursor = (s16) releaseAnswer;
    goto closeReleaseDialog;
block_372:
    if (releasedSlot != 0) {
        goto closeReleaseDialog;
    }
block_374:
    mmpAnalyzeBlock.mmpAnalyzeContractCursor = 0;
    goto closeReleaseDialog;
selectFirstPersonaEntry:
    mmpAnalyzeBlock.mmpAnalyzeEntryCursor = 0;
    if (entryIndex == mmpAnalyzeBlock.mmpAnalyzeEntryTop) {
        goto finishUpdate;
    }
    sndPlaySe(0, 2);
schedulePictureRefresh:
    mmpAnalyzeBlock.mmpAnalyzePictureDirty = 1;
    goto finishUpdate;
checkPersonaScrollHeld:
    if (sysPadCheckHeld(0x10) != 0) {
        goto finishUpdate;
    }
    if (sysPadCheckHeld(0x40) != 0) {
        goto finishUpdate;
    }
    mmpAnalyzeBlock.mmpAnalyzeCursorWrap = 1;
    goto finishUpdate;
checkPreviousContract:
    if (sysPadCheckRepeat(0x10U) == 0) {
        goto checkNextContract;
    }
    result = 0;
    if (sysGameWork.cancelIds == 0) {
        goto finishUpdate;
    }
    previousContract = mmpAnalyzeBlock.mmpAnalyzeContractCursor;
    previousSlotToCheck = previousContract - 1;
    do {
        leftSlot = previousSlotToCheck < 0 ? 2 : previousSlotToCheck;
        previousSlotToCheck = leftSlot - 1;
    } while (!(sysGameWork.contractIds[leftSlot] & 0x7FFF));
    mmpAnalyzeBlock.mmpAnalyzeContractCursor = leftSlot;
    if (previousContract != 0) {
        goto block_388;
    }
    if (mmpAnalyzeBlock.mmpAnalyzeCursorWrap != 0) {
        goto block_388;
    }
    mmpAnalyzeBlock.mmpAnalyzeContractCursor = 0;
block_388:
    if (previousContract != mmpAnalyzeBlock.mmpAnalyzeContractCursor) {
        goto block_392;
    }
    result = 0;
    goto finishUpdate;
block_392:
    sndPlaySe(0, 2);
    result = 0;
    mmpAnalyzeModelId = -1;
    mmpAnalyzeModelWait = 0;
    mmpAnalyzeModelOn = 0;
    mmpAnalyzeBlock.mmpAnalyzeCursorWrap = 0;
    goto finishUpdate;
selectPreviousSkillEntry:
    if (mmpAnalyzeBlock.mmpAnalyzeReturnMode == 4) {
        goto block_401;
    }
    goto moveSkillEntryLeft;
block_401:
    previousLeftContract = mmpAnalyzeBlock.mmpAnalyzeContractCursor;
    do {
        prevSkillContract = (u16)mmpAnalyzeBlock.mmpAnalyzeContractCursor - 1;
        mmpAnalyzeBlock.mmpAnalyzeContractCursor = prevSkillContract;
        if (prevSkillContract < 0) {
            if (!mmpAnalyzeBlock.mmpAnalyzeCursorWrap) {
                mmpAnalyzeBlock.mmpAnalyzeContractCursor = previousLeftContract;
                break;
            }
            mmpAnalyzeBlock.mmpAnalyzeContractCursor = 2;
        }
    } while (!(sysGameWork.contractIds[mmpAnalyzeBlock.mmpAnalyzeContractCursor] & 0x7FFF));
    goto block_480;
hideDemonArrows:
    mmpAnalyzeArrowsOn = 0;
    goto showDemonDetails;
openPersonaDetails:
    menuRunFlashSync(&mmpAnalyzeBlock.mmpAnalyzeEntryCursorAnim);
    mmpAnalyzeBlock.mmpAnalyzeReturnMode = mmpAnalyzeBlock.mmpAnalyzeMode;
    mmpAnalyzeBlock.mmpAnalyzeMode = 2;
    stsSetupDemon(mmpAnalyzeGetListValue((u8) entryIndex), 0U);
    sysTaskBootNopR(0, 1);
    menuGaugeAnimReset();
    if (mmpAnalyzeCountAnalyzed(mmpAnalyzeBlock.mmpAnalyzeArcanaTop + mmpAnalyzeBlock.mmpAnalyzeArcanaCursor) < 2) {
        goto hidePersonaArrows;
    }
    mmpAnalyzeArrowsOn = 1;
showPersonaDetails:
    mmpAnalyzeStartMoves();
    mmpAnalyzeWaitMoves();
    menuMoveStart(&mmpAnalyzeBlock.mmpAnalyzePictureMove, 0x1E2, 0x22, 0x178, 0x22, 1, 0, 4);
    if (mmpAnalyzeBlock.mmpAnalyzeArcanaFocus != 0) {
        goto block_416;
    }
    goto chooseDetailsListPicture;
block_416:
    detailsPictureId = fldLocation.mmpAnalyzeRecBuf[mmpAnalyzeBlock.mmpAnalyzeArcanaTop + mmpAnalyzeBlock.mmpAnalyzeArcanaCursor];
    if (detailsPictureId < 0x17) {
        goto block_419;
    }
    detailsPictureId += 0x108;
block_419:
    if (detailsPictureId == mmpAnalyzeBlock.mmpAnalyzePictureId) {
        goto keepMenuOpen;
    }
    mmpAnalyzeBlock.mmpAnalyzePictureId = detailsPictureId;
    drawLoadPictureGz(detailsPictureId, mmpAnalyzeBlock.mmpAnalyzePicture);
    result = 0;
    goto finishUpdate;
checkDemonPageDown:
    if (sysPadCheckRepeatDir(0x20U) == 0) {
        goto checkDemonScrollHeld;
    }
    if (mmpAnalyzeBlock.mmpAnalyzeArcanaFocus != 0) {
        goto moveDemonPageDown;
    }
    goto selectLastDemonEntry;
moveDemonPageDown:
    if (mmpAnalyzePageArcanaCursor(cmpGetAnalyzeEntryCount(), 13) == arcanaIndex)
        goto keepMenuOpen;
finishDemonPage:
    sndPlaySe(0, 2);
    result = 0;
    mmpAnalyzeGetEntryRec(mmpAnalyzeBlock.mmpAnalyzeArcanaTop + mmpAnalyzeBlock.mmpAnalyzeArcanaCursor);
    goto finishUpdate;
moveDemonEntryDown:
    direction = 1;
    goto moveDemonEntry;
selectLastPersonaEntry:
    lastPersonaCursor = mmpAnalyzeCountAnalyzed(mmpAnalyzeBlock.mmpAnalyzeArcanaTop + mmpAnalyzeBlock.mmpAnalyzeArcanaCursor) - 1;
    mmpAnalyzeBlock.mmpAnalyzeEntryCursor = lastPersonaCursor;
    if (entryIndex == (mmpAnalyzeBlock.mmpAnalyzeEntryTop + lastPersonaCursor)) {
        goto finishUpdate;
    }
    sndPlaySe(0, 2);
    goto schedulePictureRefresh;
moveDemonPageUp:
    if (mmpAnalyzePageArcanaCursor(cmpGetAnalyzeEntryCount(), -13) == arcanaIndex)
        goto keepMenuOpen;
    goto finishDemonPage;
moveSkillEntryLeft:
    direction = -1;
moveSkillEntry:
    count = mmpAnalyzeCountAnalyzed(mmpAnalyzeBlock.mmpAnalyzeArcanaTop + mmpAnalyzeBlock.mmpAnalyzeArcanaCursor);
    previousEntry = mmpAnalyzeBlock.mmpAnalyzeEntryTop + mmpAnalyzeBlock.mmpAnalyzeEntryCursor;
    if (mmpAnalyzeMoveEntryCursor(count, direction) == previousEntry)
        goto clearSkillWrap;
    sndPlaySe(0, 2);
    mmpAnalyzeModelId = -1;
    newDemonEntry = mmpAnalyzeBlock.mmpAnalyzeEntryTop + mmpAnalyzeBlock.mmpAnalyzeEntryCursor;
    if (direction < 0)
        mmpAnalyzeBlock.mmpAnalyzeArrowLeftNudge = 1;
    else
        mmpAnalyzeBlock.mmpAnalyzeArrowRightNudge = 1;
    mmpAnalyzeModelWait = 0;
    mmpAnalyzeModelOn = 0;
    stsSetupDemon(mmpAnalyzeGetListValue(newDemonEntry), 0);
    sysTaskBootNopR(0, 0);
    stsResetSkillCursor();
    menuGaugeAnimReset();
    mmpAnalyzeBlock.mmpAnalyzeCursorWrap = 0;
    goto checkSkillWrap;
block_480:
    if (previousLeftContract == mmpAnalyzeBlock.mmpAnalyzeContractCursor) {
        goto clearSkillWrap;
    }
    mmpAnalyzeModelWait = 0;
    mmpAnalyzeModelId = -1;
    mmpAnalyzeModelOn = 0;
    sndPlaySe(0, 2);
    mmpAnalyzeBlock.mmpAnalyzeArrowLeftNudge = 1;
    stsSetupDemon(sysGameWork.contractIds[mmpAnalyzeBlock.mmpAnalyzeContractCursor] & 0x7FFF, 0U);
    stsResetSkillCursor();
    menuGaugeAnimReset();
    mmpAnalyzeBlock.mmpAnalyzeCursorWrap = 0;
    goto checkSkillWrap;
checkNextContract:
    if (sysPadCheckRepeat(0x40U) == 0) {
        goto checkFirstContract;
    }
    result = 0;
    if (sysGameWork.cancelIds == 0) {
        goto finishUpdate;
    }
    previousRightContract = mmpAnalyzeBlock.mmpAnalyzeContractCursor;
    nextSlotToCheck = previousRightContract + 1;
    do {
        rightSlot = nextSlotToCheck >= 3 ? 0 : nextSlotToCheck;
        nextSlotToCheck = rightSlot + 1;
    } while (!(sysGameWork.contractIds[rightSlot] & 0x7FFF));
    mmpAnalyzeBlock.mmpAnalyzeContractCursor = rightSlot;
    if (rightSlot != 0) {
        goto block_490;
    }
    if (mmpAnalyzeBlock.mmpAnalyzeCursorWrap != 0) {
        goto block_490;
    }
    mmpAnalyzeBlock.mmpAnalyzeContractCursor = previousRightContract;
block_490:
    if (previousRightContract != mmpAnalyzeBlock.mmpAnalyzeContractCursor) {
        goto block_392;
    }
    result = 0;
    goto finishUpdate;
chooseDetailsListPicture:
    if (mmpAnalyzeBlock.mmpAnalyzeListKind == 0)
        goto keepMenuOpen;
    detailsPictureId = mmpAnalyzeGetListValue(mmpAnalyzeBlock.mmpAnalyzeEntryTop + mmpAnalyzeBlock.mmpAnalyzeEntryCursor) + 0x88;
    goto block_419;
chooseFocusListPicture:
    if (mmpAnalyzeBlock.mmpAnalyzeListKind == 0)
        goto resetPersonaCursor;
    focusPictureId = mmpAnalyzeGetListValue(mmpAnalyzeBlock.mmpAnalyzeEntryTop + mmpAnalyzeBlock.mmpAnalyzeEntryCursor) + 0x88;
    goto block_164;
moveSkillEntryRight:
    direction = 1;
    goto moveSkillEntry;
selectLastDemonEntry:
    lastDemonCursor = mmpAnalyzeCountAnalyzed(mmpAnalyzeBlock.mmpAnalyzeArcanaTop + mmpAnalyzeBlock.mmpAnalyzeArcanaCursor) - 1;
    oldCursor = mmpAnalyzeBlock.mmpAnalyzeEntryCursor;
    mmpAnalyzeBlock.mmpAnalyzeEntryCursor = lastDemonCursor;
    if (oldCursor != (s16)lastDemonCursor) {
        goto resetDemonModel;
    }
    result = 0;
    goto finishUpdate;
checkDemonScrollHeld:
    result = 0;
    if (sysPadCheckHeld(0x10) != 0) {
        goto finishUpdate;
    }
    if (sysPadCheckHeld(0x40) == 0) {
        goto enableWrap;
    }
    result = 0;
    goto finishUpdate;
hidePersonaArrows:
    mmpAnalyzeArrowsOn = 0;
    goto showPersonaDetails;
checkFirstContract:
    if (sysPadCheckTrigger(0x80U) == 0) {
        goto checkLastContract;
    }
    result = 0;
    if (sysGameWork.cancelIds == 0) {
        goto finishUpdate;
    }
    oldCursor = mmpAnalyzeBlock.mmpAnalyzeContractCursor;
    mmpAnalyzeBlock.mmpAnalyzeContractCursor = 0;
    if (oldCursor == 0) {
        goto finishUpdate;
    }
changeContractSelection:
    sndPlaySe(0, 2);
    result = 0;
    mmpAnalyzeModelId = -1;
    mmpAnalyzeModelWait = 0;
    mmpAnalyzeModelOn = 0;
    goto finishUpdate;
checkLastContract:
    if (sysPadCheckTrigger(0x20U) == 0) {
        goto checkDemonScrollHeld;
    }
    result = 0;
    if (sysGameWork.cancelIds == 0) {
        goto finishUpdate;
    }
    oldCursor = mmpAnalyzeBlock.mmpAnalyzeContractCursor;
    if (sysGameWork.contractIds[2] & 0x7FFF) {
        mmpAnalyzeBlock.mmpAnalyzeContractCursor = 2;
    } else if (sysGameWork.contractIds[1] & 0x7FFF) {
        mmpAnalyzeBlock.mmpAnalyzeContractCursor = 1;
    } else {
        mmpAnalyzeBlock.mmpAnalyzeContractCursor = 0;
    }
    if (oldCursor != mmpAnalyzeBlock.mmpAnalyzeContractCursor) {
        goto changeContractSelection;
    }
    result = 0;
    goto finishUpdate;
}
#else
INCLUDE_ASM(mmpAnalyzeMain);
#endif

INCLUDE_ASM(mmpMemberReset);
INCLUDE_ASM(mmpMemberStartMoves);
INCLUDE_ASM(mmpMemberSetMode);

s32 mmpMemberUpdatePortraitMove(s32 unused)
{
    return menuMoveUpdate(unused, &mmpMemberPortraitMove);
}

s32 mmpMemberUpdateProfileMove(s32 unused)
{
    return menuMoveUpdate(unused, &mmpMemberProfileMove.profile);
}

s32 mmpMemberUpdateSummaryMove(s32 unused)
{
    return menuMoveUpdate(unused, &mmpMemberSummaryMove);
}

void mmpMemberSetWin(menuWin_t *mmpWork8CEC708)
{
    mmpMemberWin = mmpWork8CEC708;
}

void mmpMemberSetWinNop(void)
{
}

void mmpMemberSetDrawOn(s32 on)
{
    mmpMemberDrawOn = on;
}

s32 mmpMemberGetMode(void)
{
    return mmpMemberMode;
}

s32 mmpMemberGetModeRet0(void)
{
    return 0;
}

INCLUDE_ASM(mmpMemberDrawPortrait);
INCLUDE_ASM(mmpMemberDrawLevel);
INCLUDE_ASM(mmpMemberGetHelpText);
INCLUDE_ASM(mmpMemberRestoreCursor);
INCLUDE_ASM(mmpMemberStartStatusMoves);
INCLUDE_ASM(mmpMemberSetCursor);
INCLUDE_ASM(mmpMemberUpdateMoves);
INCLUDE_ASM(mmpMemberWaitMoves);
INCLUDE_ASM(mmpMemberBattleMain);
INCLUDE_ASM(mmpMemberMain);
INCLUDE_ASM(mmpMemberDrawSummary);

#ifdef NON_MATCHING
/* Float literal pool relocations in a non-data unit (12 words differ) */
void mmpMemberDraw(void)
{
    mmpMemberWork_t *work = &mmpMemberProfileMove;
    sysGameRec_t *rec;
    char *name;
    u8 buf[256];
    s16 x, y, alpha;
    s32 profileY, nameX;
    u32 color;
    f32 drawY, drawProfileY;

    if (!mmpMemberDrawOn) {
        return;
    }
    switch (work->mode) {
    default:
        if (mmpMemberMoveInDraw) {
            menuMoveUpdate(5, &mmpMemberPortraitMove);
        }
        mmpMemberDrawPortrait();
        alpha = (s16)(work->profile.alpha >> 16);
        y = (s16)(work->profile.y >> 16);
        x = (s16)(work->profile.x >> 16);
        drawY = (f32)y;
        rec = &sysGameWork.member[perPartyList.slot[work->win->cursor]];
        drawCmdCreateSprite(122, 0x27, ((u32)(229 * alpha / 100) << 24) | 0xFFFFFF, 0.0f, 0.0f,
                            376.0f, 119.0f, (f32)x, drawY);
        name = datGetName(18, ((sysGameWork.flags[11] >> 10) & 1) + 2 * rec->id);
        color = ((u32)(255 * alpha / 100) << 24) | 0xFFFFFF;
        fontDrawStr(name, x + 21, y + 40, 14, 19, 0x26, color, -1, 255);
        nameX = x + 266;
        if (rec->id == 1) {
            menuWinResetCursorRepeatProcB(buf);
            fontDrawStrRight((char *)buf, nameX, y, 14, 14, 0x26, color, -1, 255);
        } else {
            fontDrawStrRight(mmpCharNameTable[rec->id - 1], nameX, y, 14, 14, 0x26, color, -1, 255);
        }
        profileY = y + 18;
        drawCmdCreateSprite(117, 0x26, color, 0.0f, 0.0f, 64.0f, 16.0f, (f32)(x + 6), drawY);
        drawProfileY = (f32)profileY;
        drawCmdCreateSprite(118, 0x26, color, 0.0f, 0.0f, 32.0f, 16.0f, (f32)(x + 9), drawProfileY);
        fontDrawStrRight(mmpCharProfileTable[2 * rec->id - 2], x + 98, profileY, 14, 14, 0x26, color, -1, 255);
        drawCmdCreateSprite(118, 0x26, color, 32.0f, 0.0f, 48.0f, 16.0f, (f32)(x + 102), drawProfileY);
        fontDrawStrRight(mmpCharProfileTable[2 * rec->id - 1], x + 202, profileY, 14, 14, 0x26, color, -1, 255);
        break;
    case 2:
        mmpMemberDrawArrows(work);
        mmpMemberDrawPicture(work);
        mmpMemberDrawCardParams(work);
        mmpMemberDrawPersonalitySkills(work);
        return;
    case 3:
        mmpMemberDrawArrows(work);
        mmpMemberDrawPicture(work);
        mmpMemberDrawCardParams(work);
        mmpMemberDrawPersonalitySkills(work);
        stsDrawSkillHelp(0x15, 54, 119, -1, 0);
        return;
    case 1:
        mmpMemberDrawPortrait();
        mmpMemberDrawArrows(work);
        mmpMemberDrawSummary();
        mmpMemberDrawCardParams(work);
        break;
    }
}
#else
INCLUDE_ASM(mmpMemberDraw);
#endif

INCLUDE_ASM(mmpMemberBattleDraw);
INCLUDE_ASM(mmpCondInit);
INCLUDE_ASM(mmpCondMain);
INCLUDE_ASM(mmpCondDraw);
INCLUDE_ASM(mmpFreeMapPictures);

void mmpFreeMapPicturesNop(void)
{
}

void mmpWaitPartyMovePreNop(void)
{
}

void mmpSetPartyMoveMode(s32 a1)
{
    mmpPartyMoveMode = a1;
}

INCLUDE_ASM(mmpWaitPartyMove);
INCLUDE_ASM(mmpSaveSpotResult);
INCLUDE_ASM(mmpLoadMapPicEntry);
INCLUDE_ASM(mmpDrawMapTitle);
INCLUDE_ASM(mmpModeFuncTableProcId12);

void mmpModeFuncTableDrawId9()
{
    sysFlushPendingFrames();
    drawFadeInBlack(16);
    mmpModeState = 19;
}

INCLUDE_ASM(mmpModeDistrictWinOpen);

void mmpFadeSet(s32 a1)
{
}

void mmpFadeInside(s32 a1, s32 a2, s32 a3)
{
}

s32 mmpFadeWait(void)
{
    return 1;
}

s32 mmpRunBranchEvent(void)
{
    s32 result;

    eflwRunBranchEvent();
    drawFadeOutBlack(16);
    do {
        sysWaitFrame(0);
        fileBnpUpdateLoad();
    } while (fileGetBnpBusy());
    do {
        sysWaitFrame(0);
        result = drawFadeGetState();
    } while (result);
    return result;
}

#ifdef NON_MATCHING
/* 45 of 68 words differ: stores at the start schedule in a different order than retail (115a, 1156, money, delta, 1155, 1157, 1158); loops and ins ops match; tried Hex-Rays, reverse and split orders */
void mmpInitInventory(s32 keepOpts)
{
    s32 i;

    sysGameWork.delta = 0;
    sysGameWork.money = 5000;
    fldLocation.field_1158 = 0;
    fldLocation.field_1157 = 0;
    fldLocation.field_1155 = -1;
    fldLocation.field_1156 = -1;
    fldLocation.field_115a = -1;
    for (i = 0; i < 0x384; i++) {
        sysGameWork.itemCount[i] = 0;
    }
    sysAddItemCount(1, 3);
    for (i = 0; i < 140; i++) {
        sysGameWork.cardCount[i] = 0;
    }
    if (!keepOpts) {
        sysGameWork.inventoryFlags = sysGameWork.inventoryFlags & 0xFFFFFFF9 | 6;
    }
    sysGameWork.inventoryInitInventoryValue = 13;
    sysGameWork.inventoryFlags = sysGameWork.inventoryFlags & 0x80000187 | 0x82000;
    sysGameWork.inventoryValue = 8;
    fldLocation.cmpSystemWin = NULL;
}
#else
INCLUDE_ASM(mmpInitInventory);
#endif

INCLUDE_ASM(mmpRestoreLocation);
INCLUDE_ASM(mmpLoadDungeon);
INCLUDE_ASM(mmpInitSpotsProc);

s32 mmpDistrictWinUpdate(menuWin_t *win)
{
    s32 result;
    s32 updated;

    updated = menuWinUpdateOpen(win);
    result = menuUpdateBarMoves();
    if (!(updated | result)) {
        menuWinSetUpdate(win->index, mmpDistrictWinDecide);
        win->input = 1;
        return 1;
    }
    return result;
}

INCLUDE_ASM(mmpGetLocationLabel);
INCLUDE_ASM(mmpDrawDistrictMenu);

#ifdef NON_MATCHING
/* 580 positional words differ (596 vs 584 words); register allocation, unaligned table-copy expansion, and branch scheduling */
void mmpInitSpots(void)
{
    struct {
        mmpSpotUVTable_t uvTable;
        union {
            mmpSpotRect_t rects[20];
            struct {
                mmpSpotExtraArt_t extra;
                mmpSpotDistrictArt_t district;
            };
        };
    } art;
    mmpSpotFile_t *file;
    mmpSpots_t *spots;
    mmpSpotRecs_t *recs;
    mmpSpotDrawRec_t *draw;
    mmpSpotBarsRec_t *bar;
    const mmpSpotRect_t *rect;
    POLY_FT4 *sprite;
    u32 i, count;
    s32 district;
    s16 state;
    u8 cursor, spotCount, recCount;

    cursor = fldLocation.field_1155;
    file = mmpLoadWork.buffers[7][mmpSpecialPicOn];
    if (cursor == 0xFF) {
        district = fldLocation.dbgMmpValue;
        cursor = mmpInitSpotsBufD[district < 6 ? district : 0];
    }
    district = fldLocation.dbgMmpValue;
    spotCount = file->spotCount;
    district = district >= 6 ? 0 : district;
    mmpInitSpotsValueL[0] = spotCount;
    recCount = file->recCount;
    mmpInitSpotsUnreadB[0] = recCount;
    spots = file->spots;
    state = fldLocation.field_1158;
    recs = (mmpSpotRecs_t *)&spots[spotCount];
    mmpInitSpotsUnread[0] = mmpInitSpotsBufC[district];
    mmpCurDistrictSpots = mmpDistrictSpotRecs[district];
    mmpCurSpotRows = (mmpCurSpotRow_t *)&recs[recCount];
    mmpSpotCount = file->count;
    mmpSpotRecs = recs;
    mmpSpots = spots;

    switch (state) {
    case 0: {
        s32 x = spots[cursor].x;
        s32 y = spots[cursor].y;

        mmpInitSpotsValueK.subpixelX = x << 12;
        mmpInitSpotsValueK.moveStep = 0x2000;
        mmpInitSpotsValueK.subpixelY = y << 12;
        mmpSpotResult[0] = 0;
        mmpInitSpotsValueK.currentSpot = cursor;
        mmpInitSpotsValueK.x = x;
        mmpInitSpotsValueK.y = y;
        mmpInitSpotsValueK.previousSpot = 0xFF;
        mmpInitSpotsValueK.moveProgress = 0;
        if (fldLocation.field_115a != -1) {
            mmpSpotDecided[0] = 1;
        }
        break;
    }
    case 1: {
        s32 subX, subY, progress;
        u8 previousSpot, currentSpot, result;

        sysRequestClear();
        subX = sysGameWork.cursorX;
        subY = sysGameWork.cursorY;
        result = sysGameWork.spotResult;
        progress = sysGameWork.listScroll;
        previousSpot = sysGameWork.previousSpotCursor;
        currentSpot = sysGameWork.currentSpotCursor;
        mmpInitSpotsValueK.x = subX >> 12;
        mmpInitSpotsValueK.moveStep = 0x2000;
        mmpSpotResult[0] = result;
        mmpInitSpotsValueK.currentSpot = currentSpot;
        mmpInitSpotsValueK.y = subY >> 12;
        mmpInitSpotsValueK.moveProgress = progress;
        mmpInitSpotsValueK.previousSpot = previousSpot;
        mmpInitSpotsValueK.subpixelX = subX;
        mmpInitSpotsValueK.subpixelY = subY;
        if (result != 3 && result != 0) {
            mmpSpotDecided[0] = state;
        }
        if (sysGameWork.saveSpotResultFlag != 0) {
            fldLocation.dbgMmpValue = sysGameWork.district;
            mmpInitSpotsValueK.currentSpot = 0xFF;
            mmpModeState = 2;
            sysGameWork.saveSpotResultFlag = 0;
            mmpInitSpotsValueK.previousSpot = 0xFF;
        }
        break;
    }
    }

    fldLocation.field_1158 = 0;
    memset(D_08CEC800, 0, sizeof(D_08CEC800));
    for (draw = D_08CEC800; draw != &D_08CEC800[10]; draw++) {
        draw->spot = 0xFF;
    }
    count = mmpInitSpotsValueL[0];
    draw = D_08CEC800;
    spots = mmpSpots;
    for (i = 0; i < count; i++, spots++) {
        if (spots->flags & 0x10) {
            u32 hideFlag = spots->hideFlag + 0x455;

            if (spots->hideFlag == 0 || !(sysGameWork.flags[hideFlag >> 5] & (1U << (hideFlag & 31)))) {
                draw->spot = i;
                draw->x = spots->x - 6;
                draw->sourceSpot = i;
                draw->y = spots->y - 12;
                draw++;
            }
        }
    }

    mmpInitSpotsProc(&mmpSpotSprite_0, &mmpSpotSprite_0, &mmpSpotSpriteInit_0);
    mmpInitSpotsProc(&mmpSpotSprite_1, &mmpSpotSprite_1, &mmpSpotSpriteInit_1);
    mmpInitSpotsProc(&mmpSpotSprite_2, &mmpSpotSprite_2, &mmpSpotSpriteInit_2);
    mmpInitSpotsProc(&mmpSpotSprite_3, &mmpSpotSprite_3, &mmpSpotSpriteInit_3);

    art.district = mmpSpotDefs;
    district = fldLocation.dbgMmpValue;
    district = (district >= 6 ? 0 : (s8)district) & 0xF;
    art.uvTable = lit_InitInitSpots_08bfb4fc;
    art.extra = lit_InitInitSpots_08bfb4ec;
    rect = art.district.rects[district];
    sprite = mmpLoadWork.spotSprites;
    i = 0;
    do {
        s16 x = rect->x;
        s16 y = rect->y;
        s16 right = x + rect->width;
        s16 bottom = y + rect->height;
        u8 u = art.uvTable.uv[i][0];
        u8 v = art.uvTable.uv[i][1];
        u8 endU = u + rect->width;
        u8 endV = v + rect->height;

        sprite->v3 = endV;
        sprite->x3 = right;
        sprite->y3 = bottom;
        sprite->x0 = x;
        sprite->y2 = bottom;
        sprite->x2 = x;
        sprite->u2 = u;
        sprite->u3 = endU;
        sprite->y0 = y;
        sprite->x1 = right;
        sprite->y1 = y;
        sprite->u0 = u;
        sprite->v0 = v;
        sprite->u1 = endU;
        sprite->v1 = v;
        sprite->v2 = endV;
        rect++;
        sprite++;
    } while (++i != 3);

    /* The fourth overlay is only enabled in districts 1 and 2. */
    if (district != 0) {
        s16 x, y, right, bottom;
        u8 u, v;

        rect = &art.rects[district - 1];
        x = rect->x;
        y = rect->y;
        right = x + rect->width;
        bottom = y + rect->height;
        u = rect->width;
        v = rect->height;
        mmpLoadWork.spotSprites[3].v3 = v;
        mmpLoadWork.spotSprites[3].x2 = x;
        mmpLoadWork.spotSprites[3].x3 = right;
        mmpLoadWork.spotSprites[3].y3 = bottom;
        mmpLoadWork.spotSprites[3].u3 = u;
        mmpLoadWork.spotSprites[3].x0 = x;
        mmpLoadWork.spotSprites[3].y0 = y;
        mmpLoadWork.spotSprites[3].x1 = right;
        mmpLoadWork.spotSprites[3].y1 = y;
        mmpLoadWork.spotSprites[3].y2 = bottom;
        mmpLoadWork.spotSprites[3].u0 = 0;
        mmpLoadWork.spotSprites[3].v0 = 0;
        mmpLoadWork.spotSprites[3].u1 = u;
        mmpLoadWork.spotSprites[3].v1 = 0;
        mmpLoadWork.spotSprites[3].u2 = 0;
        mmpLoadWork.spotSprites[3].v2 = v;
    }

    D_08CEC7F4[0] = 0;
    D_08CEC7F4[1] = 0;
    D_08CEC7F4[2] = 0;
    D_08CEC7F4[3] = 0;
    switch (fldLocation.dbgMmpValue) {
    case 1:
        if (sysGameWork.flags[12] & 0x100) {
            goto hideFirst;
        }
        if (sysGameWork.flags[13] & 0x04000000 || sysGameWork.flags[10] & 0x10000) {
            goto hideSecond;
        }
        if (sysGameWork.flags[10] & 0x80000) {
            D_08CEC7F4[3] = 0xFF;
        }
        break;
    case 2:
        if (sysGameWork.flags[12] & 0x100) {
            goto hideFirst;
        }
        if (sysGameWork.flags[14] & 4 || sysGameWork.flags[10] & 0x10000) {
            goto hideSecond;
        }
        if (sysGameWork.flags[10] & 0x400000) {
            D_08CEC7F4[3] = 0xFF;
        }
        break;
    hideFirst:
        D_08CEC7F4[0] = 0xFF;
        break;
    hideSecond:
        D_08CEC7F4[1] = 0xFF;
        break;
    case 3:
        if (sysGameWork.flags[12] & 0x100) {
            D_08CEC7F4[0] = 0xFF;
        }
        if (sysGameWork.flags[9] & 0x20000) {
            D_08CEC7F4[2] = 0xFF;
            D_08CEC7F4[1] = 0xFF;
        }
        break;
    case 4:
        if (sysGameWork.flags[12] & 0x100) {
            D_08CEC7F4[0] = 0xFF;
        }
        if (sysGameWork.flags[10] & 0x10000) {
            D_08CEC7F4[1] = 0xFF;
        }
        if (sysGameWork.flags[9] & 0x20000) {
            D_08CEC7F4[2] = 0xFF;
        }
        break;
    }

    count = mmpSpotCount;
    bar = mmpSpotBars;
    for (i = 0; i < count; i++, bar++) {
        u8 first = i == 0;
        bar->facilityBuf = first;
        bar->buf = first;
    }
    if (fldLocation.field_1156 != 0xFF) {
        u8 visible;

        bar = &mmpSpotBars[fldLocation.field_1156];
        visible = bar->buf;
        fldLocation.field_1156 = 0xFF;
        bar->buf = ~visible;
    }
    menuResetWork();
    menuStartBarMoveIn();
}
#else
INCLUDE_ASM(mmpInitSpots);
#endif

INCLUDE_ASM(mmpInitSpotScriptWork);
INCLUDE_ASM(mmpLoadDistrictEntry);
INCLUDE_ASM(mmpStartLoadDistrict);
INCLUDE_ASM(mmpFreeLoadWork);

#ifdef NON_MATCHING
/* register allocation and shared cursor/return tails (644 positional words off; 650 words in both) */
s32 mmpModePartyMove(void)
{
    u8 cursorFlags;
    u16 cursorDirection;
    u16 speeds[8] __attribute__((aligned(4)));
    mmpOppositeDirection_t pairs[4] __attribute__((aligned(4)));
    u16 nextDirections[8] __attribute__((aligned(4)));
    mmpSpotBarsRec_t *bar;
    s32 i, count;
    s32 analogX, analogY;
    s32 absX, absY, speed;
    s32 result, location;
    u16 direction;

    if (evtGetPartyMoveState() == 0) {
        evtMesFadeReset();
        menuSetPartyMoveStatusMode(2);
    }
    if (mmpPartyMoveMode == 1) {
        mmpPartyMoveMode = 0;
        menuStartBarMoveIn();
    }

    cursorFlags = 0;
    btlUpdatePadKeyState();
    mmpSpotBuf = 0;
    if (sysPadCheckHeld(0x10))
        mmpSpotBuf |= 0x10;
    if (sysPadCheckHeld(0x40))
        mmpSpotBuf |= 0x40;
    if (sysPadCheckHeld(0x80))
        mmpSpotBuf |= 0x80;
    if (sysPadCheckHeld(0x20))
        mmpSpotBuf |= 0x20;

    if (mmpInitSpotsValueK.currentSpot != 0xFF)
        mmpUpdateSpotCursorSet(mmpInitSpotsValueK.currentSpot, &cursorFlags, &cursorDirection);
    else if (mmpSpotDecided[0] != 0)
        mmpSpotDecided[0] = 0;

    if (!sysPadCheckHeld(0x100)) {
        if (!sysPadCheckHeld(0x200)) {
            if (!sysPadCheckHeld(0x8000))
                goto checkConfirm;
        }
    }
    if (D_08CEC7FA == 0) {
        if (!(cursorFlags & 0x50)) {
            count = mmpSpotCount;
            bar = mmpSpotBars;
            for (i = 0; i < count; i++, bar++)
                bar->facilityBuf = 0xFF;
            goto finishConfirm;
        }
    }
checkConfirm:

    if (!sysPadCheckTrigger(0x2000))
        goto updateMovement;
    result = mmpSpotResult[0];
    switch (result) {
    case 1:
        sndPlaySe(0, 0);
        fldLocation.field_115e = mmpInitSpotsValueK.y;
        fldLocation.field_115c = mmpInitSpotsValueK.x;
        mmpModeState = 10;
        mmpPartyMoveMode = result;
        mmpWaitPartyMove();
        break;
    case 3:
        sndPlaySe(0, 0);
        mmpModeState = 10;
        fldLocation.field_115e = mmpInitSpotsValueK.y;
        fldLocation.field_115c = mmpInitSpotsValueK.x;
        mmpPartyMoveMode = 1;
        mmpWaitPartyMove();
        return menuUpdateBarMoves();
    case 4:
        sndPlaySe(0, 0);
        drawFadeOutBlack(16);
        mmpModeState = 2;
        sndFadeEventBankSe(0x4004, 0, 90);
        break;
    }
finishConfirm:
    return menuUpdateBarMoves();

updateMovement:
    count = mmpSpotCount;
    bar = mmpSpotBars;
    for (i = 0; i < count; i++, bar++)
        bar->facilityBuf = 0;
    sysIncPowerTickDelay();

    if ((u32)sysPadGetAnalogX() < 0x80) {
        analogX = ((u32)sysPadGetAnalogX() >> 4) - 7;
        if ((u32)sysPadGetAnalogY() >= 0x80)
            goto positiveY;
    } else {
        analogX = ((u32)sysPadGetAnalogX() >> 4) - 8;
        if ((u32)sysPadGetAnalogY() >= 0x80) {
positiveY:
            analogY = ((u32)sysPadGetAnalogY() >> 4) - 8;
            if ((u32)(analogX + 1) < 3)
                analogX = 0;
            if ((u32)(analogY + 1) < 3)
                analogY = 0;
            if (sysPadCheckTrigger(0x1000))
                goto openMenu;
            goto checkSpeed;
        }
    }
    analogY = ((u32)sysPadGetAnalogY() >> 4) - 7;
    if ((u32)(analogX + 1) < 3)
        analogX = 0;
    if ((u32)(analogY + 1) < 3)
        analogY = 0;
    if (sysPadCheckTrigger(0x1000))
        goto openMenu;
checkSpeed:
    if (sysPadCheckHeld(0x4000)) {
        mmpInitSpotsValueK.moveStep = 0x4800;
        D_08CEC864 = 0;
    } else if ((analogX | analogY) == 0) {
        mmpInitSpotsValueK.moveStep = 0x2000;
        D_08CEC864 = 2;
    } else {
        absX = analogX > -analogX ? analogX : -analogX;
        absY = analogY > -analogY ? analogY : -analogY;
        speed = absY > absX ? absY : absX;
        memcpy(speeds, lit_InitFuncIs08899a14_08bfb5b4, sizeof(speeds));
        D_08CEC864 = speed >= 4 ? 0 : 2;
        mmpInitSpotsValueK.moveStep = speeds[speed];
    }
    goto moveCursor;
openMenu:
    mmpModeState = 4;
moveCursor:
    mmpMoveCursorSpot(mmpSpotBuf & 0xF0);
    if (mmpInitSpotsValueK.currentSpot == 0xFF)
        goto clearDirections;
    mmpUpdateSpotCursorSet(mmpInitSpotsValueK.currentSpot, &cursorFlags, &cursorDirection);

    if (cursorFlags & 0x40) {
        if (D_08CEC7FC[0] != mmpInitSpotsValueK.currentSpot) {
            bar = &mmpSpotBars[mmpSpots[mmpInitSpotsValueK.currentSpot].spotBarsIndex];
            bar->buf = ~bar->buf;
            mmpPartyMoveSetDirections(pairs);
        }
        D_08CEC7FC[0] = mmpInitSpotsValueK.currentSpot;
    } else if (cursorFlags & 0x10) {
        mmpPartyMoveSetDirections(pairs);
    }

    if (D_08CEC7FA != 0) {
        u16 *next = &nextDirections[7];
retryDirection:
        mmpUpdateSpotCursor((u8)D_08CEC7FA);
        memcpy(nextDirections, mmpInitSpotsValueH, sizeof(nextDirections));
        direction = *next;
        if (!(direction & D_08CEC7F8))
            D_08CEC7FA = direction;

        location = fldLocation.dbgMmpValue;
        if (location < 6) {
            if (location != 0)
                goto adjustByLocation;
        }
        if (mmpInitSpotsValueK.currentSpot == 26) {
            direction = mmpSpotBuf & 0xF0;
            if (direction == 0x40)
                goto faceDown;
            if (direction <= 0x40) {
                if (direction == 0x20 || direction == 0x30 || direction == 0x10)
                    goto faceUp;
            } else if (direction == 0x80 || direction == 0x60 || direction == 0xC0) {
faceDown:
                D_08CEC7FA = 0x40;
            } else if (direction == 0x90) {
faceUp:
                D_08CEC7FA = 0x10;
            }
        }
        if (location >= 6)
            goto nextDirection;
adjustByLocation:
        if (location == 1) {
            if (mmpInitSpotsValueK.currentSpot == 27) {
                direction = mmpSpotBuf & 0xF0;
                if (direction == 0x40)
                    goto faceDownAt27;
                if (direction <= 0x40) {
                    if (direction == 0x20 || direction == 0x30 || direction == 0x10)
                        goto faceUpAt27;
                } else if (direction == 0x80 || direction == 0x60 || direction == 0xC0) {
faceDownAt27:
                    D_08CEC7FA = 0x40;
                } else if (direction == 0x90) {
faceUpAt27:
                    D_08CEC7FA = 0x10;
                }
            }
        } else if (location == 4) {
            if (mmpInitSpotsValueK.currentSpot == 33) {
                direction = mmpSpotBuf & 0xF0;
                if (direction == 0x40)
                    goto faceRight;
                if (direction <= 0x40) {
                    if (direction == 0x20 || direction == 0x30)
                        goto faceRight;
                    if (direction == 0x10)
                        goto faceLeft;
                } else if (direction == 0x60) {
faceRight:
                    D_08CEC7FA = 0x20;
                } else if (direction == 0x80 || direction == 0x90 || direction == 0xC0) {
faceLeft:
                    D_08CEC7FA = 0x80;
                }
            }
        }
nextDirection:
        if (mmpInitSpotsValueK.currentSpot != 0xFF && next != &nextDirections[1]) {
            next -= 2;
            goto retryDirection;
        }
    } else {
        location = fldLocation.dbgMmpValue;
        if (location < 6 && location != 0) {
            mmpUpdateSpotCursor(mmpSpotBuf & 0xF0);
        } else {
            direction = mmpSpotBuf & 0xF0;
            switch (mmpInitSpotsValueK.currentSpot) {
            case 7:
                if (direction == 0x80)
                    goto clearPad;
                break;
            case 8:
            case 9:
                if (direction == 0x20)
                    goto clearPad;
                break;
            case 17:
                if (direction == 0x40)
                    goto clearPad;
                mmpUpdateSpotCursor(mmpSpotBuf & 0xF0);
                goto clearDirections;
            }
            goto updateSpot;
clearPad:
            mmpSpotBuf = 0;
updateSpot:
            mmpUpdateSpotCursor(mmpSpotBuf & 0xF0);
        }
    }
clearDirections:
    D_08CEC7FC[0] = 0xDE;
    D_08CEC7FA = 0;
    return menuUpdateBarMoves();
}
#else
INCLUDE_ASM(mmpModePartyMove);
#endif

INCLUDE_ASM(mmpDistrictMenuInit);
INCLUDE_ASM(mmpDistrictWinDecide);

#ifdef NON_MATCHING
/* Selected-spot control flow, register scheduling and external float pool differ (1227 positional words off, 1334 vs 1362 words). */
void mmpDrawFacilitySelect(void)
{
    mmpFacilityQuad_t mapQuad;
    f32 x, y, w, h;
    f32 hintX;
    f32 resetY;
    s32 pic, i, district, specialSpot, selectedSpot, selectedX, selectedY;
    s32 nameLayer, frame, length, animation, phase;
    u32 color;
    s32 highlighted = 0;
    mmpSpotDrawRec_t *mark;
    mmpSpots_t *spot;
    s32 iconPic;

    if (mmpDistrict != 0) {
        return;
    }
    if (menuGetBgOn() != 0) {
        return;
    }
    drawSetScreenScale(1.3f, 1.1333333f);
    pic = mmpLoadWork.count[0][0];
    w = drawGetPictureWidth(pic);
    h = drawGetPictureHeight(pic);
    mapQuad.pos[0][0] = 0.0f;
    mapQuad.pos[0][1] = 0.0f;
    mapQuad.pos[0][2] = 0.0f;
    mapQuad.pos[1][0] = 480.0f;
    mapQuad.pos[1][1] = 0.0f;
    mapQuad.pos[1][2] = 0.0f;
    mapQuad.pos[2][0] = 0.0f;
    mapQuad.pos[2][1] = 272.0f;
    mapQuad.pos[2][2] = 0.0f;
    mapQuad.pos[3][0] = 480.0f;
    mapQuad.pos[3][1] = 272.0f;
    mapQuad.pos[3][2] = 0.0f;
    drawCmdCreateSpriteScaled(pic, 0x32, -1, mapQuad.flat, w, h, 0.0f, 0.0f);
    if (mmpModeState == 13) {
        menuDrawHelpBarPlain(&mmpFacilityPromptLayout, 0, 0, mmpFacilityPromptText);
        drawButtonPrompt(0x14, 383, 6, 0);
        drawButtonPrompt(0x14, 431, 6, 1);
    } else if (mmpModeState != 14) {
        char *titles[6];

        memcpy(titles, mmpDrawFacilitySelectValueD, sizeof(titles));
        district = fldLocation.dbgMmpValue < 6 ? fldLocation.dbgMmpValue : 0;
        menuDrawHelpBarPlain(mmpFacilityListLayout, 0, 0, titles[district]);
        drawButtonPrompt(0x14, 287, 6, 3);
        drawButtonPrompt(0x14, 335, 6, 2);
        drawButtonPrompt(0x14, 383, 6, 0);
        drawButtonPrompt(0x14, 431, 6, 4);
    }

    y = mmpInitSpotsValueK.y + 16;
    x = mmpInitSpotsValueK.x + 48;
    color = mmpDrawFacilitySelectCalc() != 0 ? 0xFFCE5490 : 0xFFFFA356;
    drawScaleScreenPos(&x, &y);
    drawCmdCreateSprite(0x94, 0x28, color, mmpDrawFacilitySelectCountB[1] * 16, 0.0f, 16.0f, 16.0f, x + 6.0f, y - 16.0f);
    drawCmdCreateSprite(0x95, 0x29, 0x80FFFFFF, 0.0f, 0.0f, 14.0f, 5.0f, x + 6.0f, y - 3.0f);
    if ((D_08CEC864 == 0 && (sysTaskFrameCount & 1) == 0) || (sysTaskFrameCount & 3) == 0) {
        if (++mmpDrawFacilitySelectCountB[1] >= 6) {
            mmpDrawFacilitySelectCountB[1] = 0;
        }
    }

    /* Update the arrow and highlight animation clocks before drawing markers. */
    district = fldLocation.dbgMmpValue < 6 ? fldLocation.dbgMmpValue : 0;
    for (mark = D_08CEC800; mark != D_08CEC800 + 10; mark++) {
        animation = mmpSpotScriptTable[district][mmpSpots[mark->spot].spotBarsIndex].animationKind;
        if (mark->arrowTicks > mmpDrawFacilitySelectBufD[animation]) {
            mark->arrowFrame = mark->arrowFrame >= 5 ? 0 : mark->arrowFrame + 1;
            mark->arrowTicks = 0;
        } else {
            mark->arrowTicks++;
        }
    }
    specialSpot = mmpGetSpotId(0x10);
    if (specialSpot == 0xFF) {
        specialSpot = mmpInitSpotsValueK.currentSpot;
    }
    for (mark = D_08CEC800; mark != D_08CEC800 + 10; mark++) {
        s32 bar = mmpSpots[mark->spot].spotBarsIndex;
        s32 reverse = specialSpot == mark->spot && (mmpGetSelectedSpot(1)->flags & 0x10);

        district = fldLocation.dbgMmpValue < 6 ? fldLocation.dbgMmpValue : 0;
        animation = mmpSpotScriptTable[district][bar].animationKind;
        if (mark->highlightTicks > mmpDrawFacilitySelectBufC[animation]) {
            if (reverse && mark->highlightFrame < 9) {
                if (mark->highlightFrame != 0) {
                    mark->highlightFrame--;
                }
            } else {
                mark->highlightFrame = mark->highlightFrame >= 15 ? 0 : mark->highlightFrame + 1;
            }
            mark->highlightTicks = 0;
        } else {
            mark->highlightTicks++;
        }
    }
    for (mark = D_08CEC800; mark != D_08CEC800 + 10; mark++) {
        if (mark->spot == 0xFF) {
            continue;
        }
        x = mark->x + 54;
        y = mark->y + 28;
        color = 0xFF03E072;
        if (mark->spot == specialSpot && (mmpGetSelectedSpot(1)->flags & 0x10)) {
            color = 0xFF9F4FFF;
            highlighted = 1;
        }
        if (highlighted && D_08CEC7D8 == 0) {
            D_08CEC7D8 = 1;
            sndPlaySe(0, 2);
        }
        drawScaleScreenPos(&x, &y);
        drawCmdCreateSprite(0x94, 0x29, color, mark->arrowFrame * 16, 0.0f, 16.0f, 16.0f, x + 6.0f, y - 16.0f);
        drawCmdCreateSprite(0x95, 0x2A, 0x80FFFFFF, 0.0f, 0.0f, 14.0f, 5.0f, x + 7.0f, y - 3.0f);
    }
    if (!highlighted && (D_08CEC7D8 & 1)) {
        D_08CEC7D8 = 0;
    }

    if (mmpModeState == 20) {
        for (i = 0; i < mmpSpotCount; i++) {
            mmpSpotBars[i].facilityBuf = 0;
        }
    }
    if (mmpModeState != 14) {
        for (i = 1; i < mmpSpotCount; i++) {
            mmpCurSpotRow_t *row;
            const s16 *pos;
            f32 nameX, nameY;

            if (mmpSpotResult[0] != 3 && mmpSpotDecided[0] != 0 && mmpModeState != 11) {
                continue;
            }
            row = &mmpCurSpotRows[i];
            if ((row->params[0] != 0 || row->params[1] != 0) &&
                (mmpSpotBars[i].buf != 0 || mmpSpotBars[i].facilityBuf != 0)) {
                district = fldLocation.dbgMmpValue < 6 ? fldLocation.dbgMmpValue : 0;
                pos = mmpFacilitySelectPosPtrs[district][i - 1];
                nameY = pos[1];
                nameX = pos[0];
                length = fontGetStrWidth(row->name, -1, 11);
                nameLayer = mmpDrawNameFrame(0x21, nameX, nameY, length + 24, 18, 100) - 1;
                fontDrawStr(row->name, (s32)(nameX + 12.0f), (s32)(nameY + 3.0f), 14, 14, nameLayer, -1, -1, 11);
                if (fldLocation.dbgMmpValue == 3 && i == 1) {
                    nameY = mmpDrawFacilitySelectValueE[1];
                    nameX = mmpDrawFacilitySelectValueE[0];
                    length = fontGetStrWidth(mmpOpenAirHallName, -1, 11);
                    nameLayer = mmpDrawNameFrame(nameLayer, nameX, nameY, length + 24, 18, 100) - 1;
                    fontDrawStr(mmpOpenAirHallName, (s32)(nameX + 12.0f), (s32)(nameY + 3.0f), 14, 14, nameLayer, -1, -1, 11);
                }
            }
        }
    }

    iconPic = mmpDrawFacilitySelectValueF[0];
    selectedX = (u16)mmpInitSpotsValueK.x;
    selectedY = (u16)mmpInitSpotsValueK.y;
    spot = mmpGetSelectedSpot(1);
    selectedSpot = mmpGetSpotId(0x10);
    if (mmpSpotBars[1].facilityBuf == 0) {
        if ((spot->flags & 0x20) && mmpInitSpotsValueK.currentSpot != 0xFF) {
            s32 nx = mmpInitSpotsValueK.x;
            s32 ny = mmpInitSpotsValueK.y;

            y = (u16)(ny + (ny > 240 - ny ? -20 : 20) - 11) + 16.0f;
            hintX = (u16)(nx + (nx > 320 - nx ? -24 : 24)) + 48.0f;
            drawScaleScreenPos(&hintX, &y);
            if (mmpModeState != 4 && mmpModeState != 14 && D_08CEC77C.active != 0) {
                frame = D_08CEC77C.frame;
                phase = (s32)((frame < 31 ? frame : 60 - frame) * 3.33f);
                color = ((u32)(phase * 178 / 100 + 76) << 24) | 0xFFFFFF;
                if (p7.pos[2][1] - p7.pos[0][1] >= 16.0f) {
                    drawCmdCreateSprite(0x93, 0x28, 0xCCFFFFFF, 0.0f, 0.0f, 42.0f, 16.0f, p7.pos[0][0], p7.pos[0][1]);
                    drawCmdCreateSpriteDstAlpha(0x93, 0x28, color, 0.0f, 16.0f, 42.0f, 16.0f, p7.pos[0][0], p7.pos[0][1]);
                } else {
                    drawCmdCreateSpriteScaled(0x93, 0x28, 0xCCFFFFFF, p7.flat, 42.0f, 16.0f, 0.0f, 0.0f);
                    drawGetCmdDummySetB(drawCmdCreateSpriteScaled(0x93, 0x28, color, p7.flat, 42.0f, 16.0f, 0.0f, 16.0f));
                }
            }
        } else if ((spot->flags & 0x10) && selectedSpot != 0xFF) {
            if (mmpModeState != 20) {
                s32 flag = spot->hideFlag;
                s32 visible = 1;

                if (flag != 0) {
                    flag += 0x455;
                    visible = (sysGameWork.flags[flag >> 5] & (1U << (flag & 31))) == 0;
                }
                if (mmpModeState != 4 && mmpModeState != 14 && visible) {
                    y = (u16)mmpInitSpotsValueK.y + 16.0f;
                    hintX = (u16)mmpInitSpotsValueK.x + 48.0f;
                    drawScaleScreenPos(&hintX, &y);
                    drawCmdCreateSprite(0xC3, 0x28, -1, 0.0f, 0.0f, 24.0f, 24.0f, hintX + 2.0f, y - 16.0f - 24.0f);
                    drawCmdCreateSprite(0xC4, 0x28, -1, 0.0f, 0.0f, 24.0f, 24.0f, hintX + 2.0f, y - 16.0f - 24.0f);
                }
            }
        } else {
            mmpDistrictSpotEntry_t *entry;

            district = fldLocation.dbgMmpValue < 6 ? fldLocation.dbgMmpValue : 0;
            entry = mmpDistrictSpotTable[district];
            for (i = 0; i < 5; i++) {
                if (entry[i].spot == mmpInitSpotsValueK.currentSpot) {
                    break;
                }
            }
            if (i == 5 || mmpInitSpotsValueK.currentSpot == 0xFF) {
                mmpDrawFacilitySelectFlagB[0] = 0;
            } else {
                u16 flag = entry[i].showFlag;
                if (sysGameWork.flags[flag >> 5] & (1U << (flag & 31))) {
                    mmpDrawFacilitySelectFlagB[0] = 1;
                }
            }
            if (mmpDrawFacilitySelectFlagB[0] != 0) {
                if (mmpModeState != 4 && mmpModeState != 14 && (u8)(mmpInitWorkFlagC[0] - 3) >= 2) {
                    hintX = selectedX + 48.0f;
                    y = selectedY + 16.0f;
                    drawScaleScreenPos(&hintX, &y);
                    drawCmdCreateSprite(iconPic, 0x28, -1, 1.0f, 4.0f, 13.0f, 9.0f, hintX, y);
                    drawCmdCreateSprite(0xC3, 0x28, -1, 0.0f, 0.0f, 24.0f, 24.0f, hintX, y - 16.0f - 24.0f);
                    drawCmdCreateSprite(0xC4, 0x28, -1, 0.0f, 0.0f, 24.0f, 24.0f, hintX, y - 16.0f - 24.0f);
                    if (D_08CEC7D8 == 0) {
                        D_08CEC7D8 = 2;
                        sndPlaySe(0, 2);
                    }
                }
            }
            if (mmpDrawFacilitySelectFlagB[0] == 0 && (D_08CEC7D8 & 2)) {
                D_08CEC7D8 = 0;
            }
        }

        if ((spot->flags & 0x20) && mmpInitSpotsValueK.currentSpot != 0xFF) {
            if (D_08CEC7D8 == 0) {
                D_08CEC7D8 = 4;
                sndPlaySe(0, 2);
            }
            if (D_08CEC77C.active != 0) {
                f32 step;

                D_08CEC77C.frame++;
                if (sysGetFrameInterval() != 0) {
                    D_08CEC77C.frame++;
                    step = 4.0f;
                } else {
                    step = 2.0f;
                }
                p7.pos[0][1] -= step;
                p7.pos[2][1] += step;
                p7.pos[1][1] = (p7.pos[1][1] - step) + step;
                if (p7.pos[2][1] - p7.pos[0][1] >= 16.0f) {
                    p7.pos[2][1] = D_08CEC77C.anchorY + 8;
                    p7.pos[0][1] = D_08CEC77C.anchorY - 8;
                    p7.pos[1][1] = p7.pos[0][1];
                }
                if (D_08CEC77C.frame >= 60) {
                    D_08CEC77C.frame = 0;
                }
            }
        } else {
            s32 left, centerY;

            /* Reset the hint quad to a horizontal line at its next anchor. */
            resetY = mmpInitSpotsValueK.y + 16;
            x = mmpInitSpotsValueK.x + 48;
            drawScaleScreenPos(&x, &resetY);
            D_08CEC77C.active = 1;
            D_08CEC77C.frame = 0;
            left = (s32)(x + 6.0f);
            centerY = (s32)(resetY - 16.0f + 8.0f);
            if (resetY >= 240.0f) {
                centerY -= 21;
                left -= 13;
            } else if (x >= 240.0f) {
                left -= 47;
            } else {
                left += 21;
            }
            if (D_08CEC7D8 & 4) {
                D_08CEC7D8 = 0;
            }
            D_08CEC77C.anchorX = left;
            D_08CEC77C.anchorY = centerY;
            p7.pos[0][0] = left;
            p7.pos[0][1] = centerY;
            p7.pos[1][0] = left + 42;
            p7.pos[1][1] = centerY;
            p7.pos[2][0] = left;
            p7.pos[2][1] = centerY;
            p7.pos[3][0] = left + 42;
            p7.pos[3][1] = centerY;
        }
    }

    if (D_08CEC7F4[0] != 0) {
        y = mmpSpotSprite_0.y0 + 16.0f;
        x = mmpSpotSprite_0.x0 + 48.0f;
        w = drawGetPictureWidth(mmpLoadWork.count[1][0]);
        h = drawGetPictureHeight(mmpLoadWork.count[1][0]);
        drawCmdCreateSprite(mmpLoadWork.count[1][0], 0x31, -1, 0.0f, 0.0f, w, h, x, y);
    }
    if (D_08CEC7F4[1] != 0) {
        y = mmpSpotSprite_1.y0 + 16.0f;
        x = mmpSpotSprite_1.x0 + 48.0f;
        w = drawGetPictureWidth(mmpLoadWork.count[2][0]);
        h = drawGetPictureHeight(mmpLoadWork.count[2][0]);
        drawCmdCreateSprite(mmpLoadWork.count[2][0], 0x32, -1, 0.0f, 0.0f, w, h, x, y);
    }
    if (D_08CEC7F4[2] != 0) {
        y = mmpSpotSprite_2.y0 + 16.0f;
        x = mmpSpotSprite_2.x0 + 48.0f;
        w = drawGetPictureWidth(mmpLoadWork.count[3][0]);
        h = drawGetPictureHeight(mmpLoadWork.count[3][0]);
        drawCmdCreateSprite(mmpLoadWork.count[3][0], 0x32, -1, 0.0f, 0.0f, w, h, x, y);
    }
    if (D_08CEC7F4[3] != 0) {
        const s32 *picture = &mmpLoadWork.count[4][sysTaskFrameCount & 3];
        y = mmpSpotSprite_3.y0 + 16.0f;
        x = mmpSpotSprite_3.x0 + 48.0f;
        w = drawGetPictureWidth(*picture);
        h = drawGetPictureHeight(*picture);
        drawCmdCreateSprite(*picture, 0x32, -1, 0.0f, 0.0f, w, h, x, y);
    }
}
#else
INCLUDE_ASM(mmpDrawFacilitySelect);
#endif

INCLUDE_ASM(mmpModeInit);
INCLUDE_ASM(mmpModeLoadDistrict);

#ifdef NON_MATCHING
/* Mode and district dispatch layout, register allocation, and literal or split data relocations (591 words differ; 608 vs 600 words) */
s32 mmpInitWork(s32 arg)
{
    s32 i, j;
    u32 bgm;
    f32 screenX, screenY;
    s32 left, centerY;
    s32 spotX;

    sysFlushStart();
    sysReopenPack();
    btlFreeEncounterRes();
    mmpMemBuf = sysMemZalloc(0x4870);
    mmpMesBuf = sysMemZalloc(0x10000);
    evtWorkAllocMes();
    evtMesClearChars();
    evtMesInit(mmpMesBuf, 0x10000, 0x130, 0x1F0);
    evtMesWinInit(mmpWorkBuf, mmpWinBuf, 2);
    evtInitScriptWork(mmpMemBuf, mmpWorkBuf, 4, mmpScriptPack, 3, 1, 0x140, 0, 0, 0x1F4, 2, 1);
    mmpModeState = 6;
    if (fldLocation.field_1157 < 0)
        mmpSpotDecided[0] = 1;
    else
        mmpSpotDecided[0] = 0;
    D_08CEC864 = 2;
    D_08CEC7FC[0] = -0x22;
    mmpInitWorkUnread = 0;
    D_08CEC7FA = 0;
    mmpInitWorkFlagC[0] = 0;
    mmpSpotParam[0] = 0;
    mmpDrawFacilitySelectFlagB[0] = 0;
    mmpModeResult[0] = 0;
    mmpSpotResult[0] = 0;
    fileBnpStartLoadAlloc(0x1F41, &mmpBnpLoad, -1, NULL);
    fileBnpLoadWait();
    for (i = 0; i != 3; i++) {
        s32 picture = drawFindFreePictureSlot();
        s8 *data;
        u32 size;
        mmpDrawFacilitySelectValueF[i] = picture;
        data = fileBnpGetEntry(i);
        size = fileBnpGetEntrySize(i);
        drawLoadPicture(picture, data, size);
    }
    fileBnpFreeAllEntries();
    sndLoadCommonEventBanks();
    sysWaitFrame(0);

    bgm = (sysGameWork.flags[12] >> 7) & 1;
    if (fldLocation.dbgMmpValue < 6) {
        if (fldLocation.dbgMmpValue == 1) {
            if (!(sysGameWork.flags[13] & 0x04000000) && !(sysGameWork.flags[10] & 0x10000) &&
                (sysGameWork.flags[10] & 0x80000)) {
                sndPlayEventBankSe(0x4004);
                bgm = 1;
            }
        } else if (fldLocation.dbgMmpValue == 2) {
            if (!(sysGameWork.flags[14] & 4) && !(sysGameWork.flags[10] & 0x10000) &&
                (sysGameWork.flags[10] & 0x400000)) {
                sndPlayEventBankSe(0x4004);
                bgm = 1;
            }
        }
    }
    sndPlayBgmDefault(bgm, 0);
    mmpInitSpots();
    screenY = mmpInitSpotsValueK.y + 16;
    screenX = mmpInitSpotsValueK.x + 48;
    drawScaleScreenPos(&screenX, &screenY);
    D_08CEC77C.active = 1;
    spotX = screenX + 6.0f;
    centerY = (screenY - 16.0f) + 8.0f;
    D_08CEC77C.frame = 0;
    if (240.0f <= screenY) {
        centerY -= 21;
        left = spotX - 13;
    } else if (240.0f <= screenX) {
        left = spotX - 47;
    } else {
        left = spotX + 21;
    }
    p7.pos[0][1] = centerY;
    p7.pos[0][0] = left;
    p7.pos[1][0] = left + 42;
    D_08CEC77C.anchorX = left;
    D_08CEC77C.anchorY = centerY;
    p7.pos[2][0] = left;
    p7.pos[3][0] = left + 42;
    p7.pos[3][1] = centerY;
    p7.pos[1][1] = centerY;
    p7.pos[2][1] = centerY;
    D_08CEC7D8 = 0;
    mmpPartyMoveMode = 0;
    sysCallbackAdd(mmpDrawFacilitySelect, 0);
    sysCallbackAdd(mmpDrawMapTitle, 0);

    for (;;) {
        u16 previous = mmpModeState;
        u16 state;
        if (mmpSpotDecided[0] == 0 && mmpLoadWork.count[7][0] != 0) {
            s32 spot;
            mmpSpotResult[0] = 0;
            spot = mmpGetSpotId(16);
            D_08CEC70D = spot;
            if (spot != 0xFF) {
                mmpUpdateSpotCursorSet(spot, D_08CEC70E, mmpSpotParam);
                if (D_08CEC70E[0] & 2)
                    goto blocked;
                if (D_08CEC70E[0] & 8)
                    goto blocked;
                if (D_08CEC70E[0] & 0x10)
                    goto checkHideFlag;
            } else if (mmpInitSpotsValueK.currentSpot != 0xFF) {
                mmpUpdateSpotCursorSet(mmpInitSpotsValueK.currentSpot, D_08CEC70E, mmpSpotParam);
                if (D_08CEC70E[0] & 2) {
                    mmpSpotResult[0] = 2;
                } else if (D_08CEC70E[0] & 4) {
                    s32 district = fldLocation.dbgMmpValue;
                    s32 slot = 0xFF;
                    const mmpDistrictSpotEntry_t *entry;
                    s32 index;
                    u8 currentSpot = mmpInitSpotsValueK.currentSpot;

                    if (district < 6) {
                        entry = mmpDistrictSpotTable[district];
                        for (index = 0; index != 5; index++, entry++) {
                            if (entry->spot == currentSpot)
                                goto foundDistrictSpot;
                        }
                    } else {
                        entry = mmpDistrictSpotTable[0];
                        for (index = 0; index != 5; index++, entry++) {
                            if (entry->spot == currentSpot)
                                goto foundDistrictSpot;
                        }
                    }
                    mmpDrawFacilitySelectFlagB[0] = 0;
                    goto useDistrictSpot;
foundDistrictSpot:
                    if (currentSpot == 0xFF) {
                        mmpDrawFacilitySelectFlagB[0] = 0;
                    } else if (mmpInitWorkTestFlag(mmpDistrictSpotTable[district < 6 ? district : 0][index].showFlag)) {
                        slot = index;
                        mmpDrawFacilitySelectFlagB[0] = 1;
                    }
useDistrictSpot:
                    if (slot != 0xFF) {
                        mmpSpotResult[0] = 3;
                    } else {
                        mmpSpotResult[0] = 2;
                        mmpModeState = 10;
                    }
                    mmpSpotDecided[0] = 1;
                } else if (!(D_08CEC70E[0] & 8)) {
                    if (D_08CEC70E[0] & 0x10) {
                        u16 hideFlag;
checkHideFlag:
                        hideFlag = mmpSpots[D_08CEC70D].hideFlag;
                        if (hideFlag == 0 || !mmpInitWorkTestFlag(hideFlag + 0x455)) {
blocked:
                            mmpSpotResult[0] = 1;
                        }
                    } else if (D_08CEC70E[0] & 0x20) {
                        mmpSpotResult[0] = 4;
                    } else if (D_08CEC70E[0] & 0x40) {
                        mmpSpotResult[0] = 5;
                    }
                }
            }
            D_08CEC70C = mmpSpotResult[0];
        }
        state = mmpModeState;
        if (previous == 6 && state == 10) {
            sysFlushPendingFrames();
            drawFadeInBlack(16);
            drawFadeWait();
            state = mmpModeState;
        }
        if (state == 0)
            break;
        mmpModeFuncTable[state]();
        if (mmpModeResult[0] == 1)
            break;
        if (mmpModeState != 1) {
            sysWaitFrame(0);
        } else if (D_08CEC865[0] == 0) {
            mmpModeState = 6;
        } else if (D_08CEC865[0] == mmpModeState) {
            mmpModeState = 7;
        }
    }

    drawFadeOutBlack(16);
    if (sndFadeEventBankSe(0x4004, 0, 90) != 0) {
        sysWaitFrame(60);
        sndStopSe(0x21, 0);
        sndStopSe(0x22, 0);
        sndStopSe(0x23, 0);
        sndStopSe(0x24, 0);
        sysWaitFrame(0);
    }
    sndStopStream(0);
    evtWorkFreeMes();
    sysMemFree(mmpMemBuf);
    sysMemFree(mmpMesBuf);
    sysCallbackRemove(mmpDrawFacilitySelect);
    sysCallbackRemove(mmpDrawMapTitle);
    for (i = 0; i != 9; i++) {
        s32 *slot = mmpLoadWork.count[i];
        for (j = 0; j != 8; j++, slot++) {
            if (*slot != 0) {
                if (mmpLoadWork.entryKinds[i][j] == 1) {
                    drawFreePicture(*slot);
                    *slot = 0;
                } else if (mmpLoadWork.entryKinds[i][j] == 2) {
                    sysMemFree(mmpLoadWork.buffers[i][j]);
                    *slot = 0;
                }
            }
        }
    }
    for (i = 0; i != 2; i++) {
        if (mmpMapPictures[i] != 0) {
            drawFreePicture(mmpMapPictures[i]);
            mmpMapPictures[i] = 0;
        }
    }
    drawFreeScenePictures();
    menuResetWork();
    sndWaitStream(0);
    drawFadeWait();
    return 0;
}
#else
INCLUDE_ASM(mmpInitWork);
#endif

INCLUDE_ASM(mmpEnterDebug);

void mmpEnter(void)
{
    mmpInitWork(0);
}

INCLUDE_ASM(mmpModeWinInitProcB);
INCLUDE_ASM(mmpGetSpotIconUvSet);
INCLUDE_ASM(mmpGetSpotIconUv);
INCLUDE_ASM(mmpModeStartCampProc);

void mmpModeStartCamp()
{
    mmpSaveSpotResult();
    cmpStart();
    mmpModeState = 14;
}

INCLUDE_ASM(mmpModeWinWait);

void mmpModeFuncTableProcId5()
{
    cmpStart();
    mmpSaveSpotResult();
    mmpModeState = 15;
}

INCLUDE_ASM(mmpModeDistrictMenu);
INCLUDE_ASM(mmpModeDistrictFadeIn);
INCLUDE_ASM(mmpModeFuncTableDrawId16);

void mmpModeFuncTableDrawId7()
{
    sysFlushPendingFrames();
    drawFadeInBlack(16);
    mmpModeState = 17;
}

INCLUDE_ASM(mmpModeWaitFade);
INCLUDE_ASM(mmpStartSpotScript);
INCLUDE_ASM(mmpRunSpotScript);
INCLUDE_ASM(mmpModeWinInitProcC);
INCLUDE_ASM(mmpModeWinInit);

#ifdef NON_MATCHING
/* Panel loop scheduling, shared address calculations and literal pools (545 positional words differ, 541/567 words) */
void mmpDrawWin(void)
{
    s32 i, j, row, textWidth, displayed;
    s16 lineX, lineY;
    s32 spotCount;
    u32 dimColor = (u32)(u8)mmpWinWork->dimAlpha << 24;
    f32 textCenter, iconSize, detailSize, yBias;
    char *spotName;
    const mmpSpotBarsRec_t *bar;
    mmpSpecialPicWork_t *source, *pic;
    s32 *rightPicture, *leftPicture;
    u32 firstUv;
    s32 frameStep;
    mmpWinWork_t *work;

    menuDrawRect(49, 0, 0, 480, 272, dimColor, dimColor, dimColor, dimColor);
    menuStripDraw();
    spotCount = mmpSpotCount;
    work = mmpWinWork;
    row = 1;
    if (spotCount >= 2 && mmpSpotBars[1].buf == 0) {
        bar = &mmpSpotBars[2];
        do {
            row++;
            if (row == spotCount) {
                break;
            }
        } while (!(bar++)->buf);
    }
    spotName = mmpCurSpotRows[row].name;
    textCenter = (f32)(work->count + 82);
    textWidth = fontGetStrWidth(spotName, -1, 11);
    mmpDrawNameFrame(30, mmpWinWork->count, 28, 164, 21, 100);
    fontDrawStr(spotName, (s16)(s32)(textCenter - (f32)(textWidth / 2)), 31,
                14, 14, 29, 0xFFFFFFFF, -1, 11);
    lineX = mmpWinWork->lineX;
    lineY = mmpWinWork->lineY;
    menuDrawLineDstAlpha(30, lineX - 1, lineY, lineX + 386, lineY, 0xFF1010FF, 0xFF1010FF);

    iconSize = 16.0f;
    detailSize = 18.0f;
    yBias = 1.0f;
    firstUv = mmpSpotIconUvTable.words[0];  /* First two icon coordinates are cached across panels. */
    rightPicture = mmpLoadWork.count[5];
    leftPicture = mmpLoadWork.count[6];
    displayed = 0;
    source = mmpSpecialPicWork;
    for (i = 0; i != 7; i++, source++, rightPicture++, leftPicture++) {
        s32 style, height, alpha, titleX, titleY;
        s16 titleHeight;
        char *title;
        f32 x, y;
        s32 picture;

        if (mmpSpotTable[fldLocation.dbgMmpValue][i].hideFlag == 0 || source->frame == 0 || source->hidden == 1) {
            continue;
        }
        if (D_08CEC868[0] != 0) {
            goto unselected;
        }
        if (D_08CEC86D[0] == 0) {
            style = 2;
            if (D_08CEC870[0] == displayed) {
                goto drawPanel;
            }
        }
    unselected:
        style = 1;
    drawPanel:
        pic = &mmpSpecialPicWork[displayed];
        height = pic->frame * 11;
        x = pic->left[0][0].x;
        y = pic->left[0][0].y;
        menuDrawLineDstAlphaDraw(30, (s16)(s32)x, (s16)(s32)(y + 23.0f - (f32)(height / 2)),
                                 188, height + 4, 0x7F4B4B4B, 0x7F4B4B4B, 0x7F4B4B4B, 0x7F4B4B4B);
        if (style == 2) {
            menuDrawLineDstAlphaDraw(30, (s32)pic->left[0][0].x - 2, (s32)pic->left[0][0].y - 1,
                                     192, 52, 0xCC27E072, 0xCC27E072, 0xCC27E072, 0xCC27E072);
        }
        for (j = 0; j != 3; j++) {
            const mmpSpotLink_t *link = &mmpSpotTable[fldLocation.dbgMmpValue][i].mmpSpotLinkTable[j];
            s16 facility = link->facility;
            s32 flag, icon;
            mmpSpotIconUvTable_t uv;
            f32 u, v;

            if (facility == 0) {
                continue;
            }
            flag = link->showFlag;
            icon = (u8)facility;
            if (flag != -1 && !(sysGameWork.flags[flag / 32] & (1U << (flag & 31)))) {
                continue;
            }
            uv.words[1] = mmpSpotIconUvTable.words[1];
            uv.words[2] = mmpSpotIconUvTable.words[2];
            uv.words[3] = mmpSpotIconUvTable.words[3];
            uv.words[4] = mmpSpotIconUvTable.words[4];
            uv.words[0] = firstUv;
            if (icon == 0) {
                continue;
            }
            u = uv.uv[icon - 1].u;
            v = uv.uv[icon - 1].v;
            drawCmdCreateSpriteScaled(10, 28, -1, pic->leftDetailsFlat[j], iconSize, iconSize, 0.0f, 0.0f);
            drawCmdCreateSpriteScaled(9, 27, -1, pic->leftDetailsFlat[j], iconSize, iconSize, u, v);
            if (pic->frame < 4) {
                drawCmdCreateSpriteScaled(11, 29, 0x7FFFFFFF, pic->rightDetailsFlat[j], detailSize, detailSize, 0.0f, 0.0f);
            } else {
                drawCmdCreateSprite(11, 29, 0x7FFFFFFF, 0.0f, 0.0f, detailSize, detailSize,
                                    pic->rightDetails[j][0].x, pic->rightDetails[j][0].y - yBias);
            }
        }

        picture = *leftPicture;
        if (source->frame >= 4) {
            drawCmdCreateSprite(picture, 28, -1, 0.0f, 0.0f, 60.0f, 22.0f,
                                pic->left[1][0].x, pic->left[1][0].y - yBias);
        } else {
            drawCmdCreateSpriteScaled(picture, 28, -1, pic->leftFlat[1], 60.0f, 22.0f, 0.0f, 0.0f);
        }
        drawCmdCreateSpriteScaled(*rightPicture, 27, -1, pic->rightFlat, 38.0f, 28.0f, 0.0f, 0.0f);
        work = mmpWinWork;
        alpha = (s16)(work->win.itemTargetX[displayed] >> 16) - (s16)(work->win.itemCurrentX[displayed] >> 16);
        if (alpha < 51) {
            alpha = 100 - alpha * 2;
        }
        titleX = (s32)pic->left[0][0].x;
        titleY = (s32)(pic->left[0][0].y + 32.0f);
        titleHeight = (s32)((f32)pic->frame * 4.5f);
        title = &mmpFacilityNames[fldLocation.dbgMmpValue][i * 26];
        displayed++;
        ttlDrawLogoArg1(&work->win, style, 26, titleX, titleY, 188, titleHeight, title, 3, 2, alpha);
    }

    frameStep = sysGetFrameInterval();
    work = mmpWinWork;
    if (frameStep == 0) {
        frameStep = 1;
    } else {
        frameStep = 2;
    }
    if (work->win.pressAnimOn == 0) {
        s32 blink = work->win.blink;
        if (work->win.blinkDir == 0) {
            blink += frameStep * 4;
            work->win.blink = blink;
            if (blink >= 80) {
                work->win.blink = 80;
                work->win.blinkDir = 1;
            }
        } else {
            blink -= frameStep * 2;
            work->win.blink = blink;
            if (blink <= 0) {
                work->win.blink = 0;
                work->win.blinkDir = 0;
            }
        }
    }
}
#else
INCLUDE_ASM(mmpDrawWin);
#endif

#ifdef NON_MATCHING
/* float literal pool and animation branch layout/regalloc (574 positional words off; 632 vs 642 words) */
void mmpModeFuncTableRunId13(void)
{
    const mmpSpot_t *spot;
    mmpSpecialPicWork_t *pic;
    s32 i, j, frame, finished, alpha;
    s16 lineY;
    s32 selection;
    u8 area, spotResult, savedSelection;
    f32 y, left, right, leftDetail, rightDetail;
    f32 leftRadius, rightRadius, detailRadius;
    f32 leftTop, leftBottom, rightTop, rightBottom;
    f32 leftDetailTop, leftDetailBottom, rightDetailTop, rightDetailBottom;

    if (menuUpdateBarMoves() != 0)
        return;
    menuMesPicUpdateUpdate();

    if ((s8)(D_08CEC86D[0] | D_08CEC869[0] | D_08CEC86A[0] | D_08CEC868[0]) == 0) {
        if ((sysGameWork.flags[24] & 0x100) || fldLocation.dbgMmpValue != 1) {
            if (sysPadCheckTrigger(0x4000))
                goto cancel;
            if (sysPadCheckRepeat(0x20)) {
                D_08CEC870[0] = mmpModeFuncTableRunId13BufC[fldLocation.dbgMmpValue][D_08CEC870[0]].right;
                sndPlaySe(0, 2);
            } else if (sysPadCheckRepeat(0x80)) {
                D_08CEC870[0] = mmpModeFuncTableRunId13BufC[fldLocation.dbgMmpValue][D_08CEC870[0]].left;
                sndPlaySe(0, 2);
            } else if (sysPadCheckRepeat(0x10)) {
                D_08CEC870[0] = mmpModeFuncTableRunId13BufC[fldLocation.dbgMmpValue][D_08CEC870[0]].up;
                sndPlaySe(0, 2);
            } else if (sysPadCheckRepeat(0x40)) {
                D_08CEC870[0] = mmpModeFuncTableRunId13BufC[fldLocation.dbgMmpValue][D_08CEC870[0]].down;
                sndPlaySe(0, 2);
            } else if (sysPadCheckTrigger(0x2000)) {
                goto confirm;
            }
        } else {
            if (sysPadCheckTrigger(0x4000)) {
cancel:
                sndPlaySe(0, 1);
                D_08CEC86D[0] = 1;
                D_08CEC86A[0] = 1;
                D_08CEC869[0] = 1;
                D_08CEC868[0] = 1;
                mmpModeWinInitProc(351, 481, 43);
            } else if (sysPadCheckRepeat(0x20)) {
                D_08CEC870[0] = mmpModeFuncTableRunId13BufD[D_08CEC870[0]].right;
                sndPlaySe(0, 2);
            } else if (sysPadCheckRepeat(0x80)) {
                D_08CEC870[0] = mmpModeFuncTableRunId13BufD[D_08CEC870[0]].left;
                sndPlaySe(0, 2);
            } else if (sysPadCheckRepeat(0x10)) {
                D_08CEC870[0] = mmpModeFuncTableRunId13BufD[D_08CEC870[0]].up;
                sndPlaySe(0, 2);
            } else if (sysPadCheckRepeat(0x40)) {
                D_08CEC870[0] = mmpModeFuncTableRunId13BufD[D_08CEC870[0]].down;
                sndPlaySe(0, 2);
            } else if (sysPadCheckTrigger(0x2000)) {
confirm:
                selection = D_08CEC870[0];
                if (!(sysGameWork.flags[24] & 0x100) && fldLocation.dbgMmpValue == 1)
                    selection = (selection == 5) ? 6 : selection;
                sndPlaySe(0, 0);
                menuPlayPressAnim(&mmpWinWork->win);
                area = fldLocation.dbgMmpValue;
                spotResult = mmpModeFuncTableRunId13BufB[area];
                savedSelection = D_08CEC870[0] | 0x80;
                sysGameWork.saveSpotResultValue = spotResult;
                fldLocation.field_115e = mmpInitSpotsValueK.y;
                sysGameWork.restoreLocationValue = savedSelection;
                sysGameWork.currentSpotCursor = mmpInitSpotsValueK.currentSpot;
                fldLocation.field_115c = mmpInitSpotsValueK.x;
                fldLocation.field_1157 = savedSelection;
                sysGameWork.mapArea = area;
                fldLocation.field_1155 = mmpInitSpotsValueK.currentSpot;
                fldLocation.field_1156 = spotResult;
                mmpRequestBranchEvent(mmpModeFuncTableRunId13Buf[area * 7 + selection]);
                sysMemFree(mmpWinWork);
                sysCallbackRemove(mmpDrawWin);
                menuStripStart(0);
                menuGetMoneyShownSet(3);
            }
        }
    }

    if (D_08CEC86A[0] != 0)
        goto updateAlpha;
    if (D_08CEC869[0] == 0 && D_08CEC86D[0] == 0 && D_08CEC868[0] == -1) {
        D_08CEC86D[0] = -1;
        spot = mmpSpotTable[fldLocation.dbgMmpValue];
        D_08CEC868[0] = 0;
        for (i = 0; i < 7; i++, spot++) {
            if (spot->hideFlag != 0) {
                mmpSpecialPicWork[i].frame = 1;
                break;
            }
        }
    }

updateLine:
    if (D_08CEC869[0] != 0) {
        if (D_08CEC869[0] > 0) {
            lineY = mmpWinWork->lineY + 61;
            mmpWinWork->count -= 41;
            mmpWinWork->lineY = lineY;
            if (lineY >= 272)
                D_08CEC869[0] = 0;
        } else {
            frame = mmpWinWork->count + 41;
            mmpWinWork->lineX += 99;
            mmpWinWork->count = frame;
            if (frame >= 10) {
                mmpWinWork->count = 10;
                mmpWinWork->lineX = 10;
                D_08CEC869[0] = 0;
            }
        }
    }

    if (D_08CEC86D[0] == 0)
        goto finish;
    if (D_08CEC86D[0] >= 0) {
        pic = mmpSpecialPicWork;
        do {
            pic->left[0][0].y += 61.0f;
            pic->left[0][1].y += 61.0f;
            pic->left[0][2].y += 61.0f;
            pic->left[0][3].y += 61.0f;
            pic->left[1][0].y += 61.0f;
            pic->left[1][1].y += 61.0f;
            pic->left[1][2].y += 61.0f;
            pic->left[1][3].y += 61.0f;
            for (j = 0; j != 3; j++) {
                pic->leftDetails[j][0].y += 61.0f;
                pic->leftDetails[j][1].y += 61.0f;
                pic->leftDetails[j][2].y += 61.0f;
                pic->leftDetails[j][3].y += 61.0f;
                pic->rightDetails[j][0].y += 61.0f;
                pic->rightDetails[j][1].y += 61.0f;
                pic->rightDetails[j][2].y += 61.0f;
                pic->rightDetails[j][3].y += 61.0f;
            }
            pic->right[0].y += 61.0f;
            pic->right[1].y += 61.0f;
            pic->right[2].y += 61.0f;
            pic->right[3].y += 61.0f;
        } while (++pic != mmpSpecialPicWork + 7);
        if (mmpSpecialPicWork[0].left[0][0].y > 272.0f) {
            D_08CEC86D[0] = 0;
            D_08CEC86B = 1;
            menuGetMoneyShownSet(0);
        }
    } else {
        spot = mmpSpotTable[fldLocation.dbgMmpValue];
        pic = mmpSpecialPicWork;
        finished = 0;
        for (i = 0; i != 7; i++, pic++, spot++) {
            if (spot->hideFlag == 0) {
                finished += 4;
                continue;
            }
            frame = pic->frame;
            if (frame == 4) {
                finished += 4;
                continue;
            }
            if (frame == 0)
                break;
            pic->frame = ++frame;
            if (frame == 4) {
                frame = pic->frame;
                pic[1].frame = 1;
            }

            y = ((pic->left[0][0].y + 23.0f) - (f32)((frame * 11) / 2)) - 2.0f;
            left = y + 5.0f + 11.0f;
            right = y + 3.0f + 14.0f;
            y += 8.0f;
            rightDetail = y + 9.0f;
            leftDetail = y + 8.0f;
            leftRadius = (f32)((frame * 5) / 2);
            rightRadius = (f32)((frame * 7) / 2);
            detailRadius = (f32)((frame * 4) >> 1);
            leftBottom = leftRadius + left;
            rightBottom = rightRadius + right;
            leftTop = left - leftRadius;
            rightTop = right - rightRadius;
            rightDetailBottom = rightDetail + detailRadius;
            leftDetailBottom = leftDetail + detailRadius;
            rightDetailTop = rightDetail - detailRadius;
            leftDetailTop = leftDetail - detailRadius;

            pic->left[1][0].y = leftTop;
            pic->left[1][2].y = leftBottom;
            pic->right[0].y = rightTop;
            pic->right[2].y = rightBottom;
            pic->left[1][1].y = leftTop;
            pic->left[1][3].y = leftBottom;
            pic->right[1].y = rightTop;
            pic->right[3].y = rightBottom;
            for (j = 0; j != 3; j++) {
                pic->leftDetails[j][2].y = leftDetailBottom;
                pic->leftDetails[j][1].y = leftDetailTop;
                pic->leftDetails[j][0].y = leftDetailTop;
                pic->leftDetails[j][3].y = leftDetailBottom;
                pic->rightDetails[j][2].y = rightDetailBottom;
                pic->rightDetails[j][1].y = rightDetailTop;
                pic->rightDetails[j][0].y = rightDetailTop;
                pic->rightDetails[j][3].y = rightDetailBottom;
            }
        }
        if (finished == 28)
            D_08CEC86D[0] = 0;
    }

finish:
    if (D_08CEC86B != 0) {
        mmpModeResult[0] = 0;
        sysMemFree(mmpWinWork);
        sysCallbackRemove(mmpDrawWin);
        mmpModeState = 11;
        menuStartSideBarMoveIn();
    }
    return;

updateAlpha:
    if (D_08CEC86A[0] > 0) {
        alpha = mmpWinWork->dimAlpha - 31;
        mmpWinWork->dimAlpha = alpha;
        if (alpha <= 0) {
            mmpWinWork->dimAlpha = 0;
            D_08CEC86A[0] = 0;
        }
    } else {
        alpha = mmpWinWork->dimAlpha + 31;
        mmpWinWork->dimAlpha = alpha;
        if (alpha >= 127) {
            mmpWinWork->dimAlpha = 127;
            D_08CEC86A[0] = 0;
        }
    }
    goto updateLine;
}
#else
INCLUDE_ASM(mmpModeFuncTableRunId13);
#endif

INCLUDE_ASM(mmpGetSpotIdCalc);
INCLUDE_ASM(mmpGetSpotId);
INCLUDE_ASM(mmpUpdateSpotCursorSet);
INCLUDE_ASM(mmpUpdateSpotCursor);
INCLUDE_ASM(mmpGetSelectedSpot);
INCLUDE_ASM(mmpMoveCursorSpot);

#ifdef NON_MATCHING
/* 15 of 18 words differ: 15 of 18: asm also branches on sum < 0 (bltz) and stores the clamp value there; pc only has the > max test */
s32 sysAddMoney(s32 a1)
{
  s32 v1;
  s32 v2;
  v1 = sysGameWork.money + a1;
  v2 = sysGameWork.money + a1 <= 999999999;
  if (!v2)
  {
    sysGameWork.money = 999999999;
    return 1;
  }
  sysGameWork.money = v1;
  return 1;
}
#else
INCLUDE_ASM(sysAddMoney);
#endif

#ifdef NON_MATCHING
/* 1 of 18 words differ: nonmatch: 1 word, compare and branch order */
s32 sysAddCoin(s32 n)
{
  s32 v1;
  s32 v3;

  v1 = sysGameWork.delta + n;
  v3 = 1;
  if ( (s32)(sysGameWork.delta + n) > 9999999 )
  {
    sysGameWork.delta = 9999999;
    return v3;
  }
  v3 = -1;
  if ( v1 < 0 )
    return v3;
  sysGameWork.delta = v1;
  return 0;
}
#else
INCLUDE_ASM(sysAddCoin);
#endif
