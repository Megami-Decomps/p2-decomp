#include "common.h"
#include "camp/cmpEquip.h"
#include "camp/cmpPersona.h"
#include "field/fldAutoMap.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/menuPartyStatus.h"
#include "menu/mmpAnalyzeMember.h"
#include "quest/qstScreen.h"
#include "section/bss_0001.h"
#include "status/stsStatus.h"
#include "system/sysMain.h"
#include "title/ttlMessage.h"

INCLUDE_ASM(menuDrawLineDstAlpha);
INCLUDE_ASM(menuDrawLineDstAlphaDraw);
INCLUDE_ASM(menuPlayPressAnim);
INCLUDE_ASM(menuCheckCancel);
INCLUDE_ASM(menuCheckSquare);
INCLUDE_ASM(menuCheckTriangle);
INCLUDE_ASM(menuCheckPadRepeat);

s32 menuGetCursorRepeat()
{
  return menuCursorRepeat;
}

void menuSetCursorRepeat(s32 on)
{
  menuCursorRepeat = on;
}

#ifdef NON_MATCHING
/* 38 of 38 words differ: retail multiplies a3 by 229 with mult (li 0xE5), ours shift-adds; byte extraction order g,b,r; one draft only */
u32 menuGetBlinkColor(menuWin_t *a1, s32 a2, s32 a3)
{
    return ((a3 * 229 / 100) << 24)
        | ((u32)(a2 & 0xFF) * (a1->blink + 20) / 100)
        | (((u32)((a2 >> 8) & 0xFF) * (a1->blink + 20) / 100) << 8)
        | (((u32)((a2 >> 16) & 0xFF) * (a1->blink + 20) / 100) << 16);
}
#else
INCLUDE_ASM(menuGetBlinkColor);
#endif

INCLUDE_ASM(menuGetBlinkColorCalc);
INCLUDE_ASM(menuGetBlinkColorWait);
INCLUDE_ASM(mmpDrawNameFrameWait);

#ifdef NON_MATCHING
/* 3 of 87 words differ: only the float literal relocs (lit_F12/F21/F11 vs .rodata.cst4); code identical */
u32 mmpDrawNameFrame(u32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6)
{
    s32 color = ((a6 * 204 / 100) << 24) | 0xFFFFFF;

    drawCmdCreateSprite(55, a1, color, 0.0f, 0.0f, 12.0f, 21.0f, a2, a3);
    drawCmdCreateSprite(55, a1, color, 12.0f, 0.0f, 12.0f, 21.0f, a2 + a4 - 12, a3);
    drawCmdCreateSpriteRotAt(55, a1, color, 11.0f, 0.0f, mmpDrawNameFrameValueB, 21.0f, a2 + 12, a3, a4 - 24, 21.0f);
    return a1;
}
#else
INCLUDE_ASM(mmpDrawNameFrame);
#endif

#ifdef NON_MATCHING
/* 13 of 21 words differ */
s32 menuDialogDrawBoxDraw(u32 p1, s32 p7, s32 p8)
{
    drawCmdCreateSprite(53, p1, 0xCCFFFFFF, 0.0f, 0.0f, 476.0f, 108.0f, p7, p8);
    return 0;
}
#else
INCLUDE_ASM(menuDialogDrawBoxDraw);
#endif

INCLUDE_ASM(menuDialogDrawBoxDrawB);
INCLUDE_ASM(menuDialogDrawBox);
INCLUDE_ASM(menuDialogDrawText);
INCLUDE_ASM(ttlQuestNetDrawDraw);
INCLUDE_ASM(menuDrawDigitDraw);
INCLUDE_ASM(stsDrawSkillHelpDraw);
INCLUDE_ASM(btlMesFadeDrawDraw);
INCLUDE_ASM(ttlQuestNetDrawDrawB);
INCLUDE_ASM(menuDrawDigitDrawB);
INCLUDE_ASM(menuDrawDigit);
INCLUDE_ASM(menuDrawDigitDrawC);
INCLUDE_ASM(menuDrawDigitChars);
INCLUDE_ASM(menuDrawDigitCharsDraw);
INCLUDE_ASM(menuDrawDigitCharsDrawB);
INCLUDE_ASM(fontDrawNumberDraw);
INCLUDE_ASM(fontDrawNumber);
INCLUDE_ASM(menuMoveStart);
INCLUDE_ASM(menuPanelMoveInit);

s32 menuGetSubPanelOn(void)
{
    return menuSubPanelOn;
}

INCLUDE_ASM(menuGetSubPanelOnUpdate);
INCLUDE_ASM(menuGetMoneyShownSet);

s32 menuGetMoneyShown(void)
{
    return menuMoneyShown;
}

s32 menuGetMoneyWinWork()
{
  return menuMoneyWinWork;
}

s32 menuGetMoneyDelta()
{
  return menuMoneyDelta;
}

INCLUDE_ASM(menuMoneyWinStart);

void menuSetMoneyDelta(s32 delta)
{
  menuMoneyDelta = delta;
}

INCLUDE_ASM(menuCheckCanPay);
INCLUDE_ASM(menuApplyMoneyDelta);
INCLUDE_ASM(menuCountMoneyDelta);
INCLUDE_ASM(menuSetSubPanelOn);
INCLUDE_ASM(menuSetBgOn);

s32 menuGetBgOn()
{
  return menuBgOn;
}

void menuClearBarMoves(void)
{
    memset(menuBarMoves, 0, sizeof(menuBarMoves));
}

INCLUDE_ASM(menuClearBarMovesProc);
INCLUDE_ASM(menuClearBarMovesProcB);
INCLUDE_ASM(menuWinUpdateOpenUpdate);
INCLUDE_ASM(menuWinUpdateOpen);
INCLUDE_ASM(drawButtonPromptProc);
INCLUDE_ASM(drawButtonPromptProcB);
INCLUDE_ASM(drawButtonPrompt);
INCLUDE_ASM(menuDrawBarButtonPrompt);
INCLUDE_ASM(menuUpdateListCursor);

s32 menuUpdateListCursorArg1Arg1(u32 *a1, s32 *a2, u32 a3, u32 a4)
{
    return menuUpdateListCursor(a1, a2, a3, a4, 1, 1);
}

INCLUDE_ASM(menuUpdateListCursorArg0Arg1);
INCLUDE_ASM(menuUpdateListCursorArgArgUpdate);
INCLUDE_ASM(btlDrawLabelFrame);
INCLUDE_ASM(btlResultDrawExpBar);
INCLUDE_ASM(menuUpdateCursorBlink);
INCLUDE_ASM(menuAddMesBandCount);

s32 menuMesBandGetAlpha(void)
{
    return menuMesBandCount;
}

INCLUDE_ASM(menuMesBandCheckActive);
INCLUDE_ASM(menuMesBandOpen);
INCLUDE_ASM(menuMesBandCloseGet);
INCLUDE_ASM(menuMesBandCloseGetB);
INCLUDE_ASM(menuMesBandClose);
INCLUDE_ASM(qstSetNpcFlagGet);

void qstSetNpcFlag(s32 a1)
{
    qstNpcFlag = a1;
}

void menuMoneyWinSetSelfFade(void)
{
    menuMoneyWinFlag = 1;
}

s32 menuMoneyWinGetTextDone(void)
{
    return menuMoneyWinTextDone;
}

void menuMoneyWinGetTextDoneNop(void)
{
}

INCLUDE_ASM(menuMoneyWinCheckActive);

void menuMoneyWinSetText(char *text)
{
    menuMoneyWinText = text;
}

char *menuMoneyWinGetText(void)
{
    return menuMoneyWinText;
}

INCLUDE_ASM(menuMoneyWinGetTextProc);

void menuMoneyWinGetTextNop(void)
{
}

void evtLoadPicPreNop(void)
{
}

INCLUDE_ASM(evtLoadPic);
INCLUDE_ASM(menuCheckMesPicActiveProc);
INCLUDE_ASM(menuCheckMesPicActive);

void menuMesPicRequestClose()
{
  menuMesPicMode = 2;
}

s32 menuGetMesPicMode()
{
  return menuMesPicMode;
}

INCLUDE_ASM(menuMesPicCheckMoving);

void menuSetMesPicAltMode(s32 a1)
{
    menuMesPicAltMode = a1;
}

void menuGetMesPicModeNop(void)
{
}

void menuLoadMesPicPreNop(void)
{
}

INCLUDE_ASM(menuLoadMesPic);
INCLUDE_ASM(menuLoadMesPicNopDraw);

void menuLoadMesPicNop(void)
{
}

void drawLoadPictureGzPreNop(void)
{
}

INCLUDE_ASM(drawLoadPictureGz);
INCLUDE_ASM(menuDrawTexture);
INCLUDE_ASM(menuDrawTextureProc);
INCLUDE_ASM(menuRunFlashSync);
INCLUDE_ASM(menuRunFlashSyncUpdate);
INCLUDE_ASM(menuDrawParamFrame);

void menuDrawParamFrameArg100(u32 a1, s32 a2, s32 a3, s32 a4)
{
    menuDrawParamFrame(a1, a2, a3, a4, 100);
}

void j_menuDrawParamFrame(u32 a1, s32 a2, s32 a3, s32 a4, s32 a5)
{
    menuDrawParamFrame(a1, a2, a3, a4, a5);
}

INCLUDE_ASM(menuDrawSpriteGlow);
INCLUDE_ASM(menuDrawSideArrow);
INCLUDE_ASM(menuGetStrLen);
INCLUDE_ASM(menuStrCat);
INCLUDE_ASM(menuMoveInit);
INCLUDE_ASM(menuMoveUpdate);
INCLUDE_ASM(menuGetCharName);
INCLUDE_ASM(menuListMove);
INCLUDE_ASM(menuListMovePage);
INCLUDE_ASM(menuUpdateCursorRepeat);

void menuSetStripShown(s32 shown)
{
    menuStripShown = shown;
}

s32 menuGetStripShown(void)
{
    return menuStripShown;
}

INCLUDE_ASM(menuStripRandomize);
INCLUDE_ASM(menuStripUpdate);
INCLUDE_ASM(menuStripStart);
INCLUDE_ASM(menuStripSetX);
INCLUDE_ASM(menuStripCheckDone);

void menuGaugeAnimFinish()
{
  menuGaugeAnim = 99;
}

void menuGaugeAnimReset()
{
  menuGaugeAnim = 0;
}

INCLUDE_ASM(menuGaugeAnimStep);
INCLUDE_ASM(menuDialogInitYesNo);

void menuDialogRequestClose(void)
{
    menuDialogCloseRequest = 1;
}

void menuDialogSetNoDim(void)
{
    menuDialogNoDim = 1;
}

void func_0886E65C(void)
{
    menuDialogDimFull = 1;
}

INCLUDE_ASM(menuDrawNoticeWindow);
INCLUDE_ASM(menuClearSavedCursors);
INCLUDE_ASM(menuGetPartyIndex);
INCLUDE_ASM(menuDrawVBar);
INCLUDE_ASM(menuListMoveWrap);
INCLUDE_ASM(menuListMoveWrapPress);
INCLUDE_ASM(menuListMoveWrapPress2);
INCLUDE_ASM(menuWinOpen);

void menuWinSetUpdate(s32 index, void (*update)(menuWin_t *))
{
    menuWinTable[index].update = update;
}

void menuWinSetDraw(s32 index, void (*draw)(menuWin_t *))
{
    menuWinTable[index].draw = draw;
}

INCLUDE_ASM(menuWinSetActive);
INCLUDE_ASM(menuWinCheckOpen);
INCLUDE_ASM(menuWinUpdateAll);
INCLUDE_ASM(menuHideSubPanel);
INCLUDE_ASM(menuDialogSetMessageOnly);
INCLUDE_ASM(menuDialogReset);
INCLUDE_ASM(menuDialogRunMessage);
INCLUDE_ASM(menuDrawRect);
INCLUDE_ASM(menuUpdateSidePanels);
INCLUDE_ASM(menuDrawNumberSmall);
INCLUDE_ASM(menuDrawNumber);
INCLUDE_ASM(menuDrawNumberAdd);
INCLUDE_ASM(menuUpdateBarMoves);
INCLUDE_ASM(menuUpdateSubBarMove);
INCLUDE_ASM(menuCheckConfirm);
INCLUDE_ASM(menuDialogRunYesNo);
INCLUDE_ASM(menuDrawBackground);
INCLUDE_ASM(menuDrawWaitIcon);
INCLUDE_ASM(menuDrawSegmentGauge);
INCLUDE_ASM(menuDialogDrawMessage);
INCLUDE_ASM(menuWinCheckDecide);
INCLUDE_ASM(menuWinCheckDecideFlash);

#ifdef NON_MATCHING
/* 145 of 146 words differ: 145 off: shape right (4 lines, a7 tested per call, tail call); retail frame 0x40 keeps x, x16, y, w, x+w in s-regs incl s8 and spills bottom to sp+0, redundant sehs (s16 locals from s32 args?); ours 0x30 */
drawCmd_t *menuDrawFrameLines(u32 a1, s16 a2, s16 a3, s16 a4, s16 a5, s32 a6, s32 a7)
{
    s16 bottom = a3 + a5;

    menuLineRec[0].color = a6;
    menuLineRec[0].x = a2;
    menuLineRec[0].y = bottom + 1;
    menuLineRec[0].z = 0;
    menuLineRec[1].color = a6;
    menuLineRec[1].x = a2;
    menuLineRec[1].y = a3 + 1;
    menuLineRec[1].z = 0;
    if (a7)
        drawCmdCreateLineG2DstAlpha(a1, menuLineRec);
    else
        drawCmdCreateLineG2(a1, menuLineRec);

    menuLineRec[0].color = a6;
    menuLineRec[0].x = a2;
    menuLineRec[0].y = a3;
    menuLineRec[0].z = 0;
    menuLineRec[1].color = a6;
    menuLineRec[1].x = a2 + a4;
    menuLineRec[1].y = a3;
    menuLineRec[1].z = 0;
    if (a7)
        drawCmdCreateLineG2DstAlpha(a1, menuLineRec);
    else
        drawCmdCreateLineG2(a1, menuLineRec);

    menuLineRec[0].color = a6;
    menuLineRec[0].x = a2 + a4;
    menuLineRec[0].y = a3;
    menuLineRec[0].z = 0;
    menuLineRec[1].color = a6;
    menuLineRec[1].x = a2 + a4;
    menuLineRec[1].y = bottom;
    menuLineRec[1].z = 0;
    if (a7)
        drawCmdCreateLineG2DstAlpha(a1, menuLineRec);
    else
        drawCmdCreateLineG2(a1, menuLineRec);

    menuLineRec[0].color = a6;
    menuLineRec[0].x = a2 + a4 + 1;
    menuLineRec[0].y = bottom;
    menuLineRec[0].z = 0;
    menuLineRec[1].color = a6;
    menuLineRec[1].x = a2 + 1;
    menuLineRec[1].y = bottom;
    menuLineRec[1].z = 0;
    if (a7)
        return drawCmdCreateLineG2DstAlpha(a1, menuLineRec);
    return drawCmdCreateLineG2(a1, menuLineRec);
}
#else
INCLUDE_ASM(menuDrawFrameLines);
#endif

void menuDrawFrameDstAlpha(u32 a1, s16 a2, s16 a3, s16 a4, s16 a5, s32 a6)
{
    menuDrawFrameLines(a1, a2, a3, a4, a5, a6, 1);
}

drawCmd_t *menuDrawFrame(u32 a1, s16 a2, s16 a3, s16 a4, s16 a5, s32 a6)
{
    return menuDrawFrameLines(a1, a2, a3, a4, a5, a6, 0);
}

INCLUDE_ASM(menuDrawFrameDraw);
INCLUDE_ASM(menuDrawFilledFrame);
INCLUDE_ASM(menuDrawCardFrame);

void j_menuDrawCardFrame(u32 a1, s32 a2, s32 a3, u32 a4, s32 a5)
{
    menuDrawCardFrame(a1, a2, a3, a4, a5);
}

void menuDrawCardFrameArg100(u32 a1, s32 a2, s32 a3, u32 a4)
{
    menuDrawCardFrame(a1, a2, a3, a4, 100);
}

INCLUDE_ASM(menuDrawPersonalityFrame);

void j_menuDrawPersonalityFrame(u32 a1, s32 a2, s32 a3, s32 a4, s32 a5)
{
    menuDrawPersonalityFrame(a1, a2, a3, a4, a5);
}

void menuDrawPersonalityFrameArg100(u32 a1, s32 a2, s32 a3, s32 a4)
{
    menuDrawPersonalityFrame(a1, a2, a3, a4, 100);
}

INCLUDE_ASM(menuDrawLine);
INCLUDE_ASM(menuWinResetCursorRepeatProc);
INCLUDE_ASM(menuWinResetCursorRepeat);
INCLUDE_ASM(menuWinResetCursorRepeatProcB);
INCLUDE_ASM(ttlDrawLogo);
INCLUDE_ASM(ttlDrawLogoArg1);
INCLUDE_ASM(ttlDrawLogoArg0);
INCLUDE_ASM(btlCmdMenuDrawItemPanel);
INCLUDE_ASM(btlDrawChoicePanel);
INCLUDE_ASM(menuDrawHelpBar);
INCLUDE_ASM(mmpAnalyzeDrawBattleHelpDraw);
INCLUDE_ASM(menuDrawHelpBarArg24);
INCLUDE_ASM(menuDrawHelpBarPlain);
INCLUDE_ASM(menuDrawStripedBox);
INCLUDE_ASM(menuDialogDrawBoxBg);
INCLUDE_ASM(menuDrawBoxBg);
INCLUDE_ASM(menuDrawPanelBg);
INCLUDE_ASM(menuDialogDraw);
INCLUDE_ASM(menuDrawFadeBox);
INCLUDE_ASM(qstPhaseListDrawBar);
INCLUDE_ASM(evtSelectDrawBox);
INCLUDE_ASM(evtSelectDrawList);
INCLUDE_ASM(menuMesBandUpdate);
INCLUDE_ASM(menuDrawSkillListFrame);

void j_menuDrawSkillListFrame(u32 a1, s32 a2, s32 a3, s32 a4, s32 a5)
{
    menuDrawSkillListFrame(a1, a2, a3, a4, a5);
}

void menuDrawSkillListFrameArg100(u32 a1, s32 a2, s32 a3, s32 a4)
{
    menuDrawSkillListFrame(a1, a2, a3, a4, 100);
}

INCLUDE_ASM(menuDrawShadedPanel);
INCLUDE_ASM(menuDrawDigits);
INCLUDE_ASM(menuDrawDigitsColor);
INCLUDE_ASM(menuDrawMoneyDigits);
INCLUDE_ASM(ttlQuestNetDrawDrawC);
INCLUDE_ASM(menuDrawMoneyWindowDraw);
INCLUDE_ASM(menuDrawMoneyWindow);
INCLUDE_ASM(menuDrawMoney);
INCLUDE_ASM(menuDrawPlayTime);

#ifdef NON_MATCHING
/* 2 of 98 words differ: only diff: &menuWinTable[6] vs retail menuWinCursor (same address, next symbol) */
void menuDrawAll(void)
{
    menuWin_t *win;
    s32 step;

    drawSetCmdFlag(0);
    perBuildPartyList();
    menuDrawBackground();
    menuDrawBattlePartyStatus();
    menuDrawPartyMoveStatus();
    cmpSkillDrawWin();
    cmpDrawItemWin();
    mmpAnalyzeDraw();
    cmpPersonaDrawCard();
    mmpMemberDraw();
    cmpEquipDrawScreen();
    cmpConfigDrawOptions();
    menuDrawPlayTime();
    menuDrawMoney();
    menuDrawAreaInfo();
    fldDrawPlaceName();
    ttlMessageDraw();
    qstDrawHelpBar();
    for (win = menuWinTable; win != &menuWinTable[6]; win++) {
        if (!win->active || !win->draw)
            continue;
        win->draw(win);
        step = sysGetFrameInterval() ? 2 : 1;
        if (win->noBlink)
            win->blink = 0;
        if (win->pressAnimOn)
            continue;
        if (!win->blinkDir) {
            win->blink += step * 4;
            if (win->blink >= 80) {
                win->blinkDir = 1;
                win->blink = 80;
            }
        } else {
            win->blink -= step * 2;
            if (win->blink <= 0) {
                win->blinkDir = 0;
                win->blink = 0;
            }
        }
    }
}
#else
INCLUDE_ASM(menuDrawAll);
#endif

INCLUDE_ASM(menuStripInit);
INCLUDE_ASM(menuStripDraw);
INCLUDE_ASM(menuMesPicUpdateUpdate);
INCLUDE_ASM(menuMesPicUpdateUpdateB);
INCLUDE_ASM(menuMesPicUpdate);
INCLUDE_ASM(cmpTopStartSidePanelsOut);
INCLUDE_ASM(menuMoneyWinStartClose);
INCLUDE_ASM(menuMoneyWinDraw);
INCLUDE_ASM(menuMoneyWinUpdate);
INCLUDE_ASM(menuMoneyWinOpen);
INCLUDE_ASM(shopStartBarMoves);
INCLUDE_ASM(cmpInitSidePanelMoves);
INCLUDE_ASM(mmpModeWinInitProc);
INCLUDE_ASM(menuMoneyWinStartMoveProc);
INCLUDE_ASM(menuMoneyWinStartMove);
INCLUDE_ASM(menuStartBarMoveIn);
INCLUDE_ASM(menuStartBarMoveOut);

#ifdef NON_MATCHING
/* 54 of 57 words differ: 54: body is menuMoveStart (menuCommon) inlined: second base copy (move s0,s1) and 0x320000/frames not folded per path. Needs menuMoveStart as an inline C function in the unit; flat C folds the constants */
void menuStartSideBarMoveOut(void)
{
    menuMove_t *m = &menuBarMoves[1];
    s32 frames;

    m->toX = -0x5E0000;
    m->state = 1;
    m->x = 0;
    m->y = 0;
    m->toY = 0;
    m->wait = 0;
    frames = 4;
    if (sysGetFrameInterval()) {
        frames = 2;
        m->wait /= 2;
    }
    m->value = 80;
    m->alphaTarget = 50;
    m->frames = frames;
    m->alpha = 0;
    m->alphaStep = 0x320000 / frames;
    m->stepX = (m->toX - m->x) / frames;
    m->stepY = (m->toY - m->y) / frames;
}
#else
INCLUDE_ASM(menuStartSideBarMoveOut);
#endif

INCLUDE_ASM(menuStartSideBarMoveIn);
INCLUDE_ASM(cmpTopStartBarsIn);
INCLUDE_ASM(menuMesPicStart);
