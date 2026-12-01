#include "common.h"
#include "battle/btlPersona.h"
#include "camp/cmpEquip.h"
#include "camp/cmpPersona.h"
#include "debug/dbgMenu.h"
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
/* 13 of 21 words differ: retest */
s32 menuDialogDrawBoxDraw(u32 p1, s32 p7, s32 p8)
{
    drawCmdCreateSprite(53, p1, 0xCCFFFFFF, 0.0f, 0.0f, lit_F476_08c11c50, lit_F108_08c11c54, p7, p8);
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

#ifdef NON_MATCHING
/* 2 of 17 words differ: retest */
void menuDrawDigit(s32 a1, u32 p1, s16 p7, s16 p8, s32 p2)
{
    drawCmdCreateSprite(45, p1, p2, (float)(8 * a1), 0.0f, 2097152.5f, menuDrawDigitValueB, (float)p7, (float)p8);
}
#else
INCLUDE_ASM(menuDrawDigit);
#endif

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

#ifdef NON_MATCHING
/* 7 of 7 words differ: retest */
s32 *menuSetSubPanelOn(s32 a1)
{
    if (menuSubPanelOn != a1) {
        menuSubPanelOn = a1;
    }
    return &menuBgOn;
}
#else
INCLUDE_ASM(menuSetSubPanelOn);
#endif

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

drawCmd_t *menuDrawBarButtonPrompt(u32 a1, s32 a2, s32 a3, s32 index, s32 a5)
{
    menuPromptSprite_t *spr = drawButtonPromptTable[index];
    s32 x = (s16)(menuBarMoves[0].x >> 16) + a2;
    s32 y = (s16)(menuBarMoves[0].y >> 16) + a3;
    drawCmd_t *cmd;
    s32 i;

    if (a5 == 1) {
        for (i = 0; i != 2; i++, spr++) {
            cmd = drawCmdCreateSprite(spr->tex, a1, -1, spr->u, spr->v, spr->w, spr->h, x + spr->x, y - i);
        }
    } else {
        for (i = 0; i != 2; i++, spr++) {
            cmd = drawCmdCreateSprite(spr->tex, a1, 0xFF878787, spr->u, spr->v, spr->w, spr->h, x + spr->x, y - i);
        }
    }
    return cmd;
}

INCLUDE_ASM(menuUpdateListCursor);

s32 menuUpdateListCursorArg1Arg1(u32 *a1, s32 *a2, u32 a3, u32 a4)
{
    return menuUpdateListCursor(a1, a2, a3, a4, 1, 1);
}

INCLUDE_ASM(menuUpdateListCursorArg0Arg1);
INCLUDE_ASM(menuUpdateListCursorArgArgUpdate);
INCLUDE_ASM(btlDrawLabelFrame);
INCLUDE_ASM(btlResultDrawExpBar);

#ifdef NON_MATCHING
/* 38 of 42 words differ: shape right but loaded *a1 goes to v1 and return needs a move; retail loads v0 and returns it. Tried two forms */
u32 menuUpdateCursorBlink(u32 *a1)
{
    u32 result;
    s32 pos;
    s32 step;
    s32 next;

    result = *a1;
    pos = (u16)*a1;
    if ((u8)(*a1 >> 16) == 0) {
        step = 2;
        if (sysGetFrameInterval() == 0) {
            step = 1;
        }
        next = pos + 4 * step;
        if (pos >= 80 && (next = 0, pos < 160)) {
            result = (pos + 2 * step) | (*a1 & 0xFFFF0000);
        } else {
            result = next | (*a1 & 0xFFFF0000);
        }
        *a1 = result;
    }
    return result;
}
#else
INCLUDE_ASM(menuUpdateCursorBlink);
#endif

INCLUDE_ASM(menuAddMesBandCount);

s32 menuMesBandGetAlpha(void)
{
    return menuMesBandCount;
}

INCLUDE_ASM(menuMesBandCheckActive);
INCLUDE_ASM(menuMesBandOpen);
INCLUDE_ASM(menuMesBandCloseGet);

s32 menuMesBandCloseGetB(void)
{
    return menuMesBandWork[0] == 2;
}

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

#ifdef NON_MATCHING
/* 13 of 15 words differ: retest */
void menuLoadMesPicNopDraw(u32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6)
{
    drawCmdCreateSprite(a2, a1, a5, 0.0, 0.0, 4.9478034e12f, 4.9478034e12f, (float)a3, (float)a4);
}
#else
INCLUDE_ASM(menuLoadMesPicNopDraw);
#endif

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

#ifdef NON_MATCHING
/* 48 of 46 words differ: correct C; gcc makes dst a pointer IV (move t2,a0) where retail keeps dst+j each iter; 48 vs 46 words, pointer locals tried (worse) */
s32 menuStrCat(u8 *dst, u8 *src1, u8 *src2)
{
    s32 i = 0;
    s32 j = 0;
    u8 c;

    while (1) {
        c = src1[i];
        if (c == 255) {
            if (src1[i + 1] == c) {
                break;
            }
            if (src1[i + 1] == 3 && src1[i + 2] == c && src1[i + 3] == c) {
                i += 2;
                continue;
            }
        }
        dst[j] = c;
        i++;
        j++;
    }
    while (1) {
        c = *src2;
        if (c == 255 && src2[1] == c) {
            break;
        }
        dst[j] = c;
        src2++;
        j++;
    }
    dst[j + 1] = -1;
    dst[j] = -1;
    return -1;
}
#else
INCLUDE_ASM(menuStrCat);
#endif

INCLUDE_ASM(menuMoveInit);
INCLUDE_ASM(menuMoveUpdate);
INCLUDE_ASM(menuGetCharName);
INCLUDE_ASM(menuListMove);
INCLUDE_ASM(menuListMovePage);

void menuUpdateCursorRepeat(void)
{
    if (!sysGetPadHeld()) {
        menuCursorRepeat = 0;
    }
}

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

#ifdef NON_MATCHING
/* 5 of 24 words differ: do-while matches shape; lui/addiu order of table and cursor swapped, bnel operands swapped */
void menuWinUpdateAll(void)
{
    menuWin_t *win = menuWinTable;
    menuWin_t *end = (menuWin_t *)&menuWinCursor;

    do {
        if (win->active != 0) {
            if (win->update != NULL) {
                win->update(win);
            }
        }
        win++;
    } while (win != end);
    menuWinUpdateMap();
}
#else
INCLUDE_ASM(menuWinUpdateAll);
#endif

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

#ifdef NON_MATCHING
/* 319 of 363 words differ: full C; needs gap menuBgCells as menuSetBgOnWork_t[510] (header u8[4700]); vertex stores field-wise vs retail word stores, loops unrolled differently */
void menuDrawBackground(void)
{
    GuVertexCV16 vtx[4];
    s32 w;
    s32 h;
    s32 total;
    s32 i;
    s32 pos;
    s32 x;
    s32 y;
    s32 col;
    s32 row;
    menuSetBgOnWork_t *cell;

    if (!menuBgOn) {
        return;
    }
    vtx[0].color = 0xFF080565;
    vtx[1].color = 0xFF000000;
    vtx[2].color = 0xFF080565;
    vtx[3].color = 0xFF000000;
    vtx[0].x = 0; vtx[0].y = 232; vtx[0].z = 0;
    vtx[1].x = 0; vtx[1].y = 40; vtx[1].z = 0;
    vtx[2].x = 480; vtx[2].y = 232; vtx[2].z = 0;
    vtx[3].x = 480; vtx[3].y = 40; vtx[3].z = 0;
    drawCmdCreatePolyG4(0x95, vtx);
    vtx[0].color = 0xFF000000;
    vtx[1].color = 0xFF080565;
    vtx[2].color = 0xFF000000;
    vtx[3].color = 0xFF080565;
    vtx[0].x = 0; vtx[0].y = 272; vtx[0].z = 0;
    vtx[1].x = 0; vtx[1].y = 232; vtx[1].z = 0;
    vtx[2].x = 480; vtx[2].y = 272; vtx[2].z = 0;
    vtx[3].x = 480; vtx[3].y = 232; vtx[3].z = 0;
    drawCmdCreatePolyG4(0x95, vtx);

    drawGetPictureSize(&w, &h, 103);
    total = 5 * w;
    pos = 0;
    for (i = 0; i < 5; i++) {
        x = pos - menuBgScrollA;
        if (x >= 0 || (x = total + pos - menuBgScrollA, menuBgScrollA - pos >= w)) {
            drawCmdCreateSprite(103, 0x94, -1711276033, 0.0f, 0.0f, (float)w, (float)h, (float)x, 195.0f);
        } else {
            drawCmdCreateSprite(103, 0x94, -1711276033, (float)(menuBgScrollA - pos), 0.0f,
                                (float)(w - (menuBgScrollA - pos)), (float)h, 0.0f, 195.0f);
        }
        pos += w;
    }
    vtx[0].color = vtx[1].color = vtx[2].color = vtx[3].color = 0x99000000;
    vtx[0].x = 0; vtx[0].y = 272; vtx[0].z = 0;
    vtx[1].x = 0; vtx[1].y = 222; vtx[1].z = 0;
    vtx[2].x = 480; vtx[2].y = 272; vtx[2].z = 0;
    vtx[3].x = 480; vtx[3].y = 222; vtx[3].z = 0;
    drawCmdCreatePolyG4(0x94, vtx);

    menuBgScrollAFrac += 0.1333f;
    if (menuBgScrollAFrac >= 1.0f) {
        menuBgScrollAFrac -= 1.0f;
        if (++menuBgScrollA >= total) {
            menuBgScrollA -= total;
        }
    }

    cell = menuBgCells;
    for (row = 0; row < 17; row++) {
        y = 15 + row * 16;
        for (col = 0; col < 30; col++) {
            x = col * 16;
            vtx[0].color = menuBgCellColors[cell->index] | (menuBgCellAlpha[cell->alphaIndex] << 24);
            vtx[1].color = vtx[0].color;
            vtx[2].color = vtx[0].color;
            vtx[3].color = vtx[0].color;
            vtx[0].x = x; vtx[0].y = y; vtx[0].z = 0;
            vtx[1].x = x; vtx[1].y = y - 15; vtx[1].z = 0;
            vtx[2].x = x + 15; vtx[2].y = y; vtx[2].z = 0;
            vtx[3].x = x + 15; vtx[3].y = y - 15; vtx[3].z = 0;
            drawCmdCreatePolyG4(0x93, vtx);
            cell->alphaTimer += cell->alphaSpeed;
            if (cell->alphaTimer >= 10.0f) {
                cell->alphaTimer -= 10.0f;
                cell->alphaIndex = (cell->alphaIndex + 1) & 7;
            }
            cell++;
        }
    }

    drawGetPictureSize(&w, &h, 102);
    total = 3 * w;
    pos = 0;
    for (i = 0; i < 3; i++) {
        x = pos - menuBgScrollB;
        if (x >= 0 || (x = total + pos - menuBgScrollB, menuBgScrollB - pos >= w)) {
            drawCmdCreateSprite(102, 0x92, -2130706433, 0.0f, 0.0f, (float)w, (float)h, (float)x, 162.0f);
        } else {
            drawCmdCreateSprite(102, 0x92, -2130706433, (float)(menuBgScrollB - pos), 0.0f,
                                (float)(w - (menuBgScrollB - pos)), (float)h, 0.0f, 162.0f);
        }
        pos += w;
    }
    vtx[0].color = vtx[1].color = vtx[2].color = vtx[3].color = 0x80000000;
    vtx[0].x = 0; vtx[0].y = 272; vtx[0].z = 0;
    vtx[1].x = 0; vtx[1].y = 242; vtx[1].z = 0;
    vtx[2].x = 480; vtx[2].y = 272; vtx[2].z = 0;
    vtx[3].x = 480; vtx[3].y = 242; vtx[3].z = 0;
    drawCmdCreatePolyG4(0x92, vtx);

    menuBgScrollBFrac += 0.4333f;
    if (menuBgScrollBFrac >= 1.0f) {
        menuBgScrollBFrac -= 1.0f;
        menuBgScrollB++;
        if (menuBgScrollB >= total) {
            menuBgScrollB -= total;
        }
    }
}
#else
INCLUDE_ASM(menuDrawBackground);
#endif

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

#ifdef NON_MATCHING
/* 194 of 198 words differ: retest */
void menuDrawMoney(void)
{
    GuVertexCV16 quad[4];
    s32 alpha;
    s32 x;
    s32 y;
    s32 top;
    s32 shade;
    s32 color;

    if (menuMoneyShown == 0) {
        return;
    }
    alpha = D_08E63F96[22];
    y = D_08E63F96[2];
    x = D_08E63F96[0];
    shade = (alpha * 204 / 100) << 24;
    if (menuSubPanelOn == 0) {
        y -= 17;
    }
    color = shade | 0x1010D8;
    top = menuSubPanelOn ? y + 1 : y;
    quad[0].color = shade;
    quad[0].x = x;
    quad[0].y = y + 17;
    quad[0].z = 0;
    quad[1].color = shade;
    quad[1].x = x;
    quad[1].y = top;
    quad[1].z = 0;
    quad[2].color = color;
    quad[2].x = x + 129;
    quad[2].y = y + 17;
    quad[2].z = 0;
    quad[3].color = color;
    quad[3].x = x + 129;
    quad[3].y = top;
    quad[3].z = 0;
    drawCmdCreatePolyG4(0x1B, quad);
    if (menuSubPanelOn == 0) {
        menuLineRec[0].color = color;
        menuLineRec[0].x = x;
        menuLineRec[0].y = y;
        menuLineRec[0].z = 0;
        menuLineRec[1].color = color;
        menuLineRec[1].x = x + 129;
        menuLineRec[1].y = y;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(0x1B, menuLineRec);
    }
    menuLineRec[0].color = color;
    menuLineRec[0].x = x;
    menuLineRec[0].y = y + 17;
    menuLineRec[0].z = 0;
    menuLineRec[1].color = color;
    menuLineRec[1].x = x + 129;
    menuLineRec[1].y = y + 17;
    menuLineRec[1].z = 0;
    drawCmdCreateLineG2(0x1B, menuLineRec);
    drawCmdCreateSprite(49, 0x1B, ((alpha * 255 / 100) << 24) | 0xFFFFFF, 0.0f, 0.0f, 16.0f, 16.0f, x + 2, y + 1);
    menuDrawMoneyDigits(sysGameWork.money, 0x1B, x + 40, y + 3, 0, 0, 0, 0);
}
#else
INCLUDE_ASM(menuDrawMoney);
#endif

#ifdef NON_MATCHING
/* 259 of 301 words differ: 259 off, 272 vs 301 words: retail addresses D_08E63F96 slots off menuSidePanelMoves (s16 view, header gap) and keeps x/y on the stack; hour digit loop is a for with started flag, retail unrolls the skip path differently */
void menuDrawPlayTime(void)
{
    menuLineRec_t quad[4];
    s32 alpha;
    s32 x;
    s32 y;
    s32 shade;
    s32 color;
    s32 white;
    u32 time;
    u32 hours;
    u32 minutes;
    char *digit;
    s32 i;
    s32 started;
    s16 dx;
    f32 dy;

    if (menuSubPanelOn == 0) {
        return;
    }
    alpha = D_08E63F96[48];
    x = D_08E63F96[26];
    y = D_08E63F96[28];
    shade = (alpha * 204 / 100) << 24;
    color = shade | 0x1010D8;
    quad[0].color = shade;
    quad[0].x = x;
    quad[0].y = y + 17;
    quad[0].z = 0;
    quad[1].color = shade;
    quad[1].x = x;
    quad[1].y = y;
    quad[1].z = 0;
    quad[2].color = color;
    quad[2].x = x + 129;
    quad[2].y = y + 17;
    quad[2].z = 0;
    quad[3].color = color;
    quad[3].x = x + 129;
    quad[3].y = y;
    quad[3].z = 0;
    drawCmdCreatePolyG4(0x1B, &quad[0].color);
    white = ((alpha * 255 / 100) << 24) | 0xFFFFFF;
    drawCmdCreateSprite(50, 0x1B, white, 0.0f, 0.0f, 64.0f, 16.0f, x + 3, y + 1);
    time = sysPlayTime;
    hours = time / 216000;
    minutes = time % 216000 / 3600;
    if (hours >= 1000) {
        hours = 999;
        minutes = 59;
    }
    digit = sysSplitDigits(hours) + 2;
    dy = (s16)(y + 3);
    dx = x + 62;
    started = 0;
    for (i = 0; i < 3; i++, dx += 9, digit--) {
        if (*digit != 0 || started || i == 2) {
            drawCmdCreateSprite(45, 0x1B, white, (u8)*digit * 8, 0.0f, 8.0f, 12.0f, dx, dy);
            started = 1;
        }
    }
    if ((u32)sysTaskFrameCount % 60 > 30) {
        drawCmdCreateSprite(45, 0x1B, white, 88.0f, 0.0f, 8.0f, 12.0f, (s16)(x + 89), (s16)(y + 2));
    }
    digit = sysSplitDigits(minutes) + 1;
    dx = x + 99;
    for (i = 2; i != 0; i--, dx += 9, digit--) {
        drawCmdCreateSprite(45, 0x1B, white, (u8)*digit * 8, 0.0f, 8.0f, 12.0f, dx, dy);
    }
    menuLineRec[0].color = color;
    menuLineRec[0].x = x;
    menuLineRec[0].y = y;
    menuLineRec[0].z = 0;
    menuLineRec[1].color = color;
    menuLineRec[1].x = x + 129;
    menuLineRec[1].y = y;
    menuLineRec[1].z = 0;
    drawCmdCreateLineG2(0x1B, &menuLineRec[0].color);
    menuLineRec[0].color = color;
    menuLineRec[0].x = x;
    menuLineRec[0].y = y + 17;
    menuLineRec[0].z = 0;
    menuLineRec[1].color = color;
    menuLineRec[1].x = x + 129;
    menuLineRec[1].y = y + 17;
    menuLineRec[1].z = 0;
    drawCmdCreateLineG2(0x1B, &menuLineRec[0].color);
}
#else
INCLUDE_ASM(menuDrawPlayTime);
#endif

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
