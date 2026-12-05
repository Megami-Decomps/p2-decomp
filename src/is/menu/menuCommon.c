#include "common.h"
#include "battle/btlBgTable22.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "camp/cmpEquip.h"
#include "camp/cmpPersona.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "contact/emtEmotion.h"
#include "debug/dbgHit.h"
#include "debug/dbgMenu.h"
#include "debug/dbgModelMenu.h"
#include "effect/efcBufu.h"
#include "effect/efcEclipseMirror.h"
#include "effect/efcGry.h"
#include "effect/efcOhm.h"
#include "effect/efcPegasusStrike.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSummonGuards.h"
#include "event/eflwBranchFunc.h"
#include "event/evtModel.h"
#include "event/evtScript.h"
#include "facility/fclPersona.h"
#include "field/fldAutoMap.h"
#include "field/fldGroup.h"
#include "field/fldQuest.h"
#include "lib/libc/libc.h"
#include "lib/sceGzip/sceGzip.h"
#include "menu/menuCommon.h"
#include "menu/menuPartyStatus.h"
#include "menu/mmpAnalyzeMember.h"
#include "quest/qstDraw.h"
#include "quest/qstScreen.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "status/stsStatus.h"
#include "system/sysMain.h"
#include "title/ttlMessage.h"
#include "system/sysBoot.h"

static inline void menuDialogDrawMessageDim(u32 layer, u32 color, s16 top, s16 bottom, GuVertexCV16 *v)
{
    v[0].color = color;
    v[1].color = color;
    v[2].color = color;
    v[3].color = color;
    v[0].x = 0;
    v[0].y = bottom;
    v[0].z = 0;
    v[1].x = 0;
    v[1].y = top;
    v[1].z = 0;
    v[2].x = 480;
    v[2].y = bottom;
    v[2].z = 0;
    v[3].x = 480;
    v[3].y = top;
    v[3].z = 0;
    drawCmdCreatePolyG4(layer + 2, v);
}

static inline s32 menuUpdateSidePanelMove(menuMove_t *move, s32 standalone)
{
    s32 state = move->state;

    if ((u32)state != 1)
        return 0;
    if (__builtin_expect(move->wait != 0, 0))
        goto waiting;
    if (__builtin_expect(move->frames != 0, 1)) {
        if (standalone) {
            s32 alpha = move->alpha - move->alphaStep;
            s32 y = move->y + move->stepY;

            move->x += move->stepX;
            move->frames--;
            move->y = y;
            move->alpha = alpha;
        } else {
            s32 x = move->x;
            s32 y = move->y;
            s32 alpha = move->alpha;

            x += move->stepX;
            y += move->stepY;
            alpha -= move->alphaStep;
            move->frames--;
            move->x = x;
            move->y = y;
            move->alpha = alpha;
        }
        return 1;
    }
    s32 x = move->toX;
    s32 y = move->toY;

    move->alpha = 0;
    move->x = x;
    move->y = y;
    move->state = 0;
    return 1;

waiting:
    move->wait--;
    return 1;
}

static inline drawCmd_t *menuDrawFrameEdge(u32 layer, s16 x0, s16 y0, s16 x1, s16 y1, u32 color, s32 dstAlpha)
{
    menuLineRec[0].color = color;
    menuLineRec[0].x = x0;
    menuLineRec[0].y = y0;
    menuLineRec[0].z = 0;
    menuLineRec[1].color = color;
    menuLineRec[1].x = x1;
    menuLineRec[1].y = y1;
    menuLineRec[1].z = 0;
    if (dstAlpha)
        return drawCmdCreateLineG2DstAlpha(layer, menuLineRec);
    return drawCmdCreateLineG2(layer, menuLineRec);
}

static inline s32 menuDrawPlayTimePanel(s32 alpha, s32 top, s32 left)
{
    GuVertexCV16 quad[4];
    s16 right = left + 129;
    s32 shade = (u32)alpha << 24;
    s32 color = shade | 0x1010D8;
    s16 bottom = top + 17;

    quad[1].color = shade;
    quad[0].color = shade;
    quad[2].color = color;
    quad[3].color = color;
    quad[0].x = left;
    quad[0].y = bottom;
    quad[0].z = 0;
    quad[1].x = left;
    quad[1].y = top;
    quad[1].z = 0;
    quad[2].x = right;
    quad[2].y = bottom;
    quad[2].z = 0;
    quad[3].x = right;
    quad[3].y = top;
    quad[3].z = 0;
    drawCmdCreatePolyG4(0x1B, quad);
    return color;
}

static inline void menuDialogSetBgQuad(GuVertexCV16 *v, s16 left, s16 top, s16 right, s16 bottom, u32 color)
{
    v[0].color = color;
    v[1].color = color;
    v[2].color = color;
    v[3].color = color;
    v[0].x = left;
    v[0].y = bottom;
    v[0].z = 0;
    v[1].x = left;
    v[1].y = top;
    v[1].z = 0;
    v[2].x = right;
    v[2].y = bottom;
    v[2].z = 0;
    v[3].x = right;
    v[3].y = top;
    v[3].z = 0;
}

static inline __attribute__((always_inline)) void menuDialogSplitLines(const u16 *text, u16 *first, u16 *second)
{
    s32 i = 0;
    s32 next = 0;
    s32 onSecondLine = 0;
    u16 *line = first;

    do {
        u16 code = text[i];
        if (code == 0x3FF && !onSecondLine) {
            line[i] = 0xFFFF;
            onSecondLine = 1;
            line = second;
            continue;
        }
        if (onSecondLine) {
            line[next++] = code;
        } else {
            line[i] = code;
        }
        if (code == 0xFFFF) {
            break;
        }
    } while (++i != 128);
}

static inline __attribute__((always_inline)) void menuCardFrameFill(GuVertexCV16 *v, u32 layer,
        s16 left, s16 right, s16 top, s16 bottom, u32 color)
{
    v[2].x = right;
    v[3].x = right;
    v[0].x = left;
    v[0].color = color;
    v[1].color = color;
    v[2].color = color;
    v[3].color = color;
    v[0].y = bottom;
    v[0].z = 0;
    v[1].x = left;
    v[1].y = top;
    v[1].z = 0;
    v[2].y = bottom;
    v[2].z = 0;
    v[3].y = top;
    v[3].z = 0;
    drawCmdCreatePolyG4(layer, v);
}

static inline s32 UpdateBarMove(menuMove_t *m)
{
    if (m->state != 1) {
        return 0;
    }
    if (m->wait) {
        m->wait--;
    } else if (m->frames) {
        m->frames--;
        m->x += m->stepX;
        m->y += m->stepY;
        m->alpha += m->alphaStep;
        if (m->alpha >= m->alphaTarget << 16) {
            m->alpha = m->alphaTarget << 16;
        }
    } else {
        m->x = m->toX;
        m->y = m->toY;
        m->alpha = m->alphaTarget << 16;
        m->state = 0;
    }
    return 1;
}

INCLUDE_DATA(menuLineRec);

INCLUDE_ASM(menuDrawLineDstAlpha);

#ifdef NON_MATCHING
/* 6 real diffs: narrowing and coordinate store scheduling */
void menuDrawLineDstAlphaDraw(u32 index, s16 a2, s16 a3, s16 a4, s16 a5, u32 a6, s32 a7, s32 a8, s32 a9)
{
    GuVertexCV16 v[4];
    s16 x1 = a2 + a4;
    s16 y1 = a3 + a5;

    v[0].color = a6;
    v[1].color = a7;
    v[2].color = a8;
    v[3].color = a9;
    v[0].x = a2;
    v[0].y = y1;
    v[0].z = 0;
    v[1].y = a3;
    v[1].z = 0;
    v[2].x = x1;
    v[2].y = y1;
    v[2].z = 0;
    v[3].x = x1;
    v[3].y = a3;
    v[3].z = 0;
    v[1].x = a2;
    drawCmdAllocLayer(index, v);
}
#else
INCLUDE_ASM(menuDrawLineDstAlphaDraw);
#endif

INCLUDE_ASM(menuPlayPressAnim);
INCLUDE_ASM(menuCheckCancel);
INCLUDE_ASM(menuCheckSquare);
INCLUDE_ASM(menuCheckTriangle);
INCLUDE_ASM(menuCheckPadRepeat);

s32 menuGetCursorRepeat()
{
  return fldLocation.menuCursorRepeat;
}

void menuSetCursorRepeat(s32 on)
{
  fldLocation.menuCursorRepeat = on;
}

#ifdef NON_MATCHING
/* 37 of 38 words differ: retail multiplies a3 by 229 with mult (li 0xE5), ours shift-adds; byte extraction order g,b,r; one draft only */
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

u32 mmpDrawNameFrame(u32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6)
{
    s32 color = ((a6 * 204 / 100) << 24) | 0xFFFFFF;

    drawCmdCreateSprite(55, a1, color, 0.0f, 0.0f, 12.0f, 21.0f, a2, a3);
    drawCmdCreateSprite(55, a1, color, 12.0f, 0.0f, 12.0f, 21.0f, a2 + a4 - 12, a3);
    drawCmdCreateSpriteRotAt(55, a1, color, 11.0f, 0.0f, mmpDrawNameFrameValueB, 21.0f, a2 + 12, a3, a4 - 24, 21.0f);
    return a1;
}

INCLUDE_DATA(mmpDrawNameFrameValueB);

s32 menuDialogDrawBoxDraw(u32 layer, s32 x, s32 y)
{
    drawCmdCreateSprite(53, layer, 0xCCFFFFFF, 0.0f, 0.0f, 476.0f, 108.0f, x, y);
    return 0;
}

INCLUDE_DATA(lit_F476_08c11c58);
INCLUDE_DATA(lit_F71_08c11c5c);

INCLUDE_ASM(menuDialogDrawBoxDrawB);

#ifdef NON_MATCHING
/* register allocation, branch scheduling and generated literal pools (559 words differ, 660/641 words) */
s32 menuDialogDrawBox(u32 layer, s32 frame, s32 duration, u16 *text, u16 *text2,
                       s32 textX, s32 text2X, s32 darkText, s32 fixedSize,
                       s32 choices, s32 charWidth, s32 charHeight, s32 centered)
{
    struct {
        s32 id;
        s32 width;
        s32 height;
    } pictures[2] = { { 53, 464, 108 }, { 54, 464, 71 } };
    u16 mainLine[128] __attribute__((aligned(4)));
    u16 choiceLine[128] __attribute__((aligned(4)));
    u16 mainSecond[128] __attribute__((aligned(4)));
    u16 choiceSecond[128] __attribute__((aligned(4)));
    f32 quad[12];
    s32 pictureIndex;
    s32 halfHeight;
    s32 boxAlpha;
    s32 textAlpha;
    s32 spacing;
    s32 zoom;
    s32 textY;
    s32 textColor;
    f32 top;
    f32 bottom;

    memcpy(mainLine, menuDialogDrawBoxInitH, sizeof(mainLine));
    memcpy(choiceLine, menuDialogDrawBoxInitG, sizeof(choiceLine));
    memcpy(mainSecond, menuDialogDrawBoxInitF, sizeof(mainSecond));
    memcpy(choiceSecond, menuDialogDrawBoxInitE, sizeof(choiceSecond));

    if (duration != 0) {
        duration /= 2;
    }
    pictureIndex = darkText == 0;
    if (frame >= duration) {
        halfHeight = pictures[pictureIndex].height / 2;
        boxAlpha = 204;
        textAlpha = 255;
        zoom = 100;
        spacing = 19;
    } else {
        s32 alphaStep = 20400 / duration;
        s32 spacingStep = 1900 / duration;
        s32 heightStep = ((pictures[pictureIndex].height / 2) * 100) / duration;
        s32 textAlphaStep = 25500 / duration;
        s32 zoomStep = 10000 / duration;
        boxAlpha = (frame * alphaStep) / 100;
        spacing = (frame * spacingStep) / 100;
        halfHeight = (frame * heightStep) / 100;
        textAlpha = (frame * textAlphaStep) / 100;
        zoom = (frame * zoomStep) / 100;
    }
    if (fixedSize != 0) {
        zoom = 100;
        spacing = 19;
        halfHeight = pictures[pictureIndex].height / 2;
    }

    top = (f32)(126 - halfHeight);
    bottom = (f32)(126 + halfHeight);
    quad[0] = 8.0f;
    quad[3] = 472.0f;
    quad[1] = top;
    quad[7] = bottom;
    quad[6] = 8.0f;
    quad[9] = 472.0f;
    quad[4] = top;
    quad[10] = bottom;
    /* The dialog is a screen-space quad; give all four vertices zero depth. */
    quad[2] = quad[5] = quad[8] = quad[11] = 0.0f;
    drawCmdCreateSpriteScaled(pictures[pictureIndex].id, layer,
                              ((u32)(u8)boxAlpha << 24) | 0xFFFFFF, quad,
                              (f32)pictures[pictureIndex].width,
                              (f32)pictures[pictureIndex].height, 0.0f, 0.0f);

    if (text != NULL) {
        menuDialogSplitLines(text, mainLine, mainSecond);
    }
    if (text2 != NULL) {
        menuDialogSplitLines(text2, choiceLine, choiceSecond);
    }
    textColor = (u32)textAlpha << 24;
    textY = (s32)(quad[1] + (f32)(zoom / 10));
    if (darkText == 0) {
        textColor |= 0xFFFFFF;
    }
    if (choices != 0) {
        s16 choiceY = textY + spacing * 3 - 3;
        s32 yesColor;
        s32 noColor;

        if (mainLine[0] != 0xFFFF) {
            s16 y = textY;
            textY += spacing;
            fontDrawIconStrCenter((char *)mainLine, 240, y, charWidth, charHeight,
                                  layer, textColor, -1, 255, 100, zoom);
        }
        if (mainSecond[0] != 0xFFFF) {
            fontDrawIconStrCenter((char *)mainSecond, 240, textY, charWidth, charHeight,
                                  layer, textColor, -1, 255, 100, zoom);
        }
        if (menuDialogState != 2) {
            yesColor = -1;
            noColor = -1;
        } else if (menuDialogSelect == 0) {
            yesColor = 0xFF27E072;
            noColor = -1;
        } else {
            yesColor = -1;
            noColor = menuDialogSelect == 1 ? 0xFF27E072 : -1;
        }
        if (choiceLine[0] != 0xFFFF) {
            s16 y = choiceY;
            choiceY += spacing;
            fontDrawIconStr((char *)choiceLine, 227, y, charWidth, charHeight,
                            layer - 2, yesColor, -1, 255, 100, zoom);
        }
        if (choiceSecond[0] != 0xFFFF) {
            fontDrawIconStr((char *)choiceSecond, 221, choiceY, charWidth, charHeight,
                            layer - 2, noColor, -1, 255, 100, zoom);
        }
    } else {
        if (mainLine[0] != 0xFFFF) {
            if (centered == 0) {
                s16 y = textY;
                textY += spacing;
                fontDrawIconStr((char *)mainLine, textX + 40, y, charWidth, charHeight,
                                layer, textColor, -1, 255, 100, zoom);
            } else {
                s16 y = textY;
                textY += spacing;
                fontDrawIconStrCenter((char *)mainLine, 240, y, charWidth, charHeight,
                                      layer, textColor, -1, 255, 100, zoom);
            }
        }
        if (mainSecond[0] != 0xFFFF) {
            if (centered == 0) {
                s16 y = textY;
                textY += spacing;
                fontDrawIconStr((char *)mainSecond, textX + 40, y, charWidth, charHeight,
                                layer, textColor, -1, 255, 100, zoom);
            } else {
                s16 y = textY;
                textY += spacing;
                fontDrawIconStrCenter((char *)mainSecond, 240, y, charWidth, charHeight,
                                      layer, textColor, -1, 255, 100, zoom);
            }
        }
        if (choiceLine[0] != 0xFFFF) {
            if (centered == 0) {
                s16 y = textY;
                textY += spacing;
                fontDrawIconStr((char *)choiceLine, text2X + 40, y, charWidth, charHeight,
                                layer, textColor, -1, 255, 100, zoom);
            } else {
                s16 y = textY;
                textY += spacing;
                fontDrawIconStrCenter((char *)choiceLine, 240, y, charWidth, charHeight,
                                      layer, textColor, -1, 255, 100, zoom);
            }
        }
        if (choiceSecond[0] != 0xFFFF) {
            if (centered != 0) {
                fontDrawIconStrCenter((char *)choiceSecond, 240, textY, charWidth, charHeight,
                                      layer, textColor, -1, 255, 100, zoom);
                return boxAlpha;
            }
            fontDrawIconStr((char *)choiceSecond, text2X + 40, textY, charWidth, charHeight,
                            layer, textColor, -1, 255, 100, zoom);
        }
    }
    return boxAlpha;
}
#else
INCLUDE_DATA(menuDialogDrawBoxInitE);
INCLUDE_DATA(menuDialogDrawBoxInitF);
INCLUDE_DATA(menuDialogDrawBoxInitG);
INCLUDE_DATA(menuDialogDrawBoxInitH);
INCLUDE_DATA(lit_InitFuncIs08869b80_08bf9f70);
INCLUDE_DATA(lit_F8_08c11c60);
INCLUDE_DATA(lit_F472_08c11c64);

INCLUDE_ASM(menuDialogDrawBox);
#endif

INCLUDE_DATA(menuDialogDrawTextInitE);
INCLUDE_DATA(menuDialogDrawTextInitF);
INCLUDE_DATA(menuDialogDrawTextInitG);
INCLUDE_DATA(menuDialogDrawTextInitH);
INCLUDE_DATA(lit_InitFuncIs0886a584_08bfa388);
INCLUDE_DATA(lit_F8_08c11c68);
INCLUDE_DATA(lit_F472_08c11c6c);

INCLUDE_ASM(menuDialogDrawText);
INCLUDE_ASM(ttlQuestNetDrawDraw);
INCLUDE_ASM(menuDrawDigitDraw);
INCLUDE_ASM(stsDrawSkillHelpDraw);
INCLUDE_ASM(btlMesFadeDrawDraw);
INCLUDE_ASM(ttlQuestNetDrawDrawB);
INCLUDE_ASM(menuDrawDigitDrawB);

void menuDrawDigit(s32 a1, u32 p1, s16 p7, s16 p8, s32 p2)
{
    drawCmdCreateSprite(45, p1, p2, (float)(8 * a1), 0.0f, 8.0f, menuDrawDigitValueB, (float)p7, (float)p8);
}

INCLUDE_DATA(menuDrawDigitValueB);
INCLUDE_DATA(D_08C11C78);

INCLUDE_ASM(menuDrawDigitDrawC);
INCLUDE_DATA(lit_F8_08c11c80);
INCLUDE_DATA(lit_F12_08c11c84);

INCLUDE_ASM(menuDrawDigitChars);
INCLUDE_DATA(lit_F8_08c11c88);
INCLUDE_DATA(lit_F12_08c11c8c);

INCLUDE_ASM(menuDrawDigitCharsDraw);
INCLUDE_DATA(lit_F8_08c11c90);
INCLUDE_DATA(lit_F16_08c11c94);

INCLUDE_ASM(menuDrawDigitCharsDrawB);
INCLUDE_DATA(lit_F8_08c11c98);
INCLUDE_DATA(lit_F16_08c11c9c);

INCLUDE_ASM(fontDrawNumberDraw);
INCLUDE_DATA(lit_InitDrawNumber_08bfa3a0);
INCLUDE_DATA(fontDrawNumberValueB);

INCLUDE_ASM(fontDrawNumber);

#ifdef NON_MATCHING
/* 4 aligned diffs: two quotient stores precede the subsequent divide guards */
void menuMoveStart(menuMove_t *move, s32 x, s32 y, s32 toX, s32 toY, s32 state, s32 wait, s32 frames)
{
    s32 dx;
    s32 dy;
    s32 alphaStep;

    move->y = y << 16;
    move->x = x << 16;
    move->toX = toX << 16;
    move->toY = toY << 16;
    move->state = state;
    move->wait = wait;
    if (sysGetFrameInterval()) {
        frames /= 2;
        move->wait /= 2;
    }
    dx = move->toX - move->x;
    dy = move->toY - move->y;
    move->value = 80;
    move->alphaTarget = 50;
    move->frames = frames;
    move->alpha = 0;
    alphaStep = 3276800 / frames;
    move->stepX = dx / frames;
    move->stepY = dy / frames;
    move->alphaStep = alphaStep;
}
#else
INCLUDE_ASM(menuMoveStart);
#endif

INCLUDE_ASM(menuPanelMoveInit);

s32 menuGetSubPanelOn(void)
{
    return menuBgWork.menuSubPanelOn;
}

INCLUDE_ASM(menuGetSubPanelOnUpdate);

void menuGetMoneyShownSet(s32 a1)
{
    if (menuBgWork.menuMoneyShown != a1)
        menuBgWork.menuMoneyShown = a1;
}

s32 menuGetMoneyShown(void)
{
    return menuBgWork.menuMoneyShown;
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
INCLUDE_DATA(lit_InitCountMoneyDelta_08c11ca0);

INCLUDE_ASM(menuCountMoneyDelta);

#ifdef NON_MATCHING
/* 7 of 7 words differ: retest */
s32 *menuSetSubPanelOn(s32 a1)
{
    if (menuBgWork.menuSubPanelOn != a1) {
        menuBgWork.menuSubPanelOn = a1;
    }
    return &menuBgWork.menuBgOn;
}
#else
INCLUDE_ASM(menuSetSubPanelOn);
#endif

#ifdef NON_MATCHING
/* 43 of 58 words differ: end pointer rematerialized as lui+addiu(8160) instead of s4+8160; tried idx loops, row ptr, end local */
void menuSetBgOn(s32 on)
{
    menuSetBgOnWork_t *row;
    menuSetBgOnWork_t *cell;
    menuSetBgOnWork_t *end;
    s32 col;

    if (menuBgWork.menuBgOn == on) {
        return;
    }
    menuBgWork.menuBgOn = on;
    if (on) {
        row = menuBgCells;
        cell = row;
        end = row + 17 * 30;
        do {
            for (col = 0; col < 30; col++) {
                cell->index = rand() & 7;
                cell->alphaSpeed = menuBgAlphaTable[rand() & 3];
                cell->alphaTimer = 0.0f;
                cell->alphaIndex = rand() & 7;
                cell++;
            }
            row += 30;
            cell = row;
        } while (row != end);
        menuBgScrollAFrac = 0.0f;
        menuBgScrollA = 0;
        menuBgScrollBFrac = 0.0f;
        menuBgScrollB = 0;
    }
}
#else
INCLUDE_ASM(menuSetBgOn);
#endif

s32 menuGetBgOn()
{
  return menuBgWork.menuBgOn;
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

void drawButtonPrompt(u32 p1, s32 a2, s32 a3, s32 index)
{
    s32 i;
    s32 x = (s16)(menuBarMoves[0].x >> 16) + a2;
    s32 y = (s16)(menuBarMoves[0].y >> 16) + a3;
    menuPromptSprite_t *spr = drawButtonPromptTable[index];

    for (i = 0; i != 2; i++, spr++) {
        drawCmdCreateSprite(spr->tex, p1, -1, spr->u, spr->v, spr->w, spr->h, x + spr->x, y - i);
    }
}

void menuDrawBarButtonPrompt(u32 a1, s32 a2, s32 a3, s32 index, s32 a5)
{
    menuPromptSprite_t *spr = drawButtonPromptTable[index];
    s32 x = (s16)(menuBarMoves[0].x >> 16) + a2;
    s32 y = (s16)(menuBarMoves[0].y >> 16) + a3;
    s32 i;

    if (a5 == 1) {
        for (i = 0; i != 2; i++, spr++) {
            drawCmdCreateSprite(spr->tex, a1, -1, spr->u, spr->v, spr->w, spr->h, x + spr->x, y - i);
        }
    } else {
        for (i = 0; i != 2; i++, spr++) {
            drawCmdCreateSprite(spr->tex, a1, 0xFF878787, spr->u, spr->v, spr->w, spr->h, x + spr->x, y - i);
        }
    }
}

INCLUDE_ASM(menuUpdateListCursor);

s32 menuUpdateListCursorArg1Arg1(u32 *a1, s32 *a2, u32 a3, u32 a4)
{
    return menuUpdateListCursor(a1, a2, a3, a4, 1, 1);
}

INCLUDE_ASM(menuUpdateListCursorArg0Arg1);
INCLUDE_ASM(menuUpdateListCursorArgArgUpdate);
INCLUDE_DATA(lit_F16_08c11ca4);

INCLUDE_ASM(btlDrawLabelFrame);
INCLUDE_DATA(lit_F16_08c11ca8);

INCLUDE_ASM(btlResultDrawExpBar);

#ifdef NON_MATCHING
/* 38 of 42 words differ: param s32 * per header; v0/v1 return register shape */
u32 menuUpdateCursorBlink(s32 *a1)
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

#ifdef NON_MATCHING
/* 15 of 16 words differ: retest */
s32 menuAddMesBandCount(s32 delta)
{
    s32 n;
    s32 result;

    n = menuMesBandWork[3] + delta;
    result = n < 100;
    menuMesBandWork[3] = n;
    if (delta < 0) {
        if (n <= 0) {
            menuMesBandWork[3] = 0;
        }
    } else {
        s32 below = result != 0;
        result = 100;
        if (!below) {
            menuMesBandWork[3] = 100;
        }
    }
    return result;
}
#else
INCLUDE_ASM(menuAddMesBandCount);
#endif

s32 menuMesBandGetAlpha(void)
{
    return menuMesBandCount;
}

s32 menuMesBandCheckActive(void)
{
    return sysCallbackCheck(menuMesBandUpdate);
}

#ifdef NON_MATCHING
/* 2 aligned diffs: callback and work address setup order */
void menuMesBandOpen(void)
{
    if (!sysCallbackCheck(menuMesBandUpdate)) {
        menuMesBandWork[0] = 1;
        menuMesBandWork[2] = 272;
        menuMesBandWork[4] = 0;
        menuMesBandWork[1] = 0;
        menuMesBandWork[3] = 0;
        sysCallbackAdd(menuMesBandUpdate, 0);
    }
}
#else
INCLUDE_ASM(menuMesBandOpen);
#endif

s32 menuMesBandCloseGet(void)
{
    return menuMesBandWork[0] == 1;
}

s32 menuMesBandCloseGetB(void)
{
    return menuMesBandWork[0] == 2;
}

void menuMesBandClose(s32 immediate)
{
    if (sysCallbackCheck(menuMesBandUpdate) && !immediate) {
        menuMesBandWork[0] = 3;
    } else {
        sysCallbackRemove(menuMesBandUpdate);
        memset(menuMesBandWork, 0, sizeof(menuMesBandWork));
    }
}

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

s32 menuMoneyWinCheckActive(void)
{
    return sysCallbackCheck(menuMoneyWinDraw);
}

void menuMoneyWinSetText(char *text)
{
    menuMoneyWinText = text;
}

char *menuMoneyWinGetText(void)
{
    return menuMoneyWinText;
}

INCLUDE_DATA(lit_F100_08c11cac);
INCLUDE_DATA(lit_F2147483600_08c11cb0);

INCLUDE_ASM(menuMoneyWinGetTextProc);

void menuMoneyWinGetTextNop(void)
{
}

void evtLoadPicPreNop(void)
{
}

void evtLoadPic(s32 a1, s32 index)
{
    char *buf;
    u32 size;
    u32 *file;

    buf = sysMemZalloc(0x9800);
    if (a1 != 0) {
        fileLoadByIdWait(0x10, &file, &size, evtPicOffsetTable[2 * a1 - 2], evtPicOffsetTable[2 * a1 - 1] - evtPicOffsetTable[2 * a1 - 2]);
        drawLoadPicture(index, (const char *)buf, sceGzipDecompress(buf, 0x9800, (u8 *)file, NULL));
        sysMemFree(buf);
        fileFreeBuf(file);
    }
}

void menuCheckMesPicActiveProc(u32 p0, s32 p1, s32 p2, s32 p3, u32 p4, s32 p5)
{
    drawFreeAllPicturesProcB(p1, p0, p4, p5, (float)p2, (float)p3, 192.0f, 192.0f, 0.0f, 0.0f);
}

s32 menuCheckMesPicActive(void)
{
    return menuMesPicWork > 0;
}

void menuMesPicRequestClose()
{
  menuMesPicMode = 2;
}

s32 menuGetMesPicMode()
{
  return menuMesPicMode;
}

INCLUDE_ASM(menuMesPicCheckMoving);

INCLUDE_DATA(menuMesPicAltMode);
INCLUDE_DATA(menuMoneyWinFlag);
INCLUDE_DATA(menuMesPicMode);
INCLUDE_DATA(menuMesPicUpdateValueB);
INCLUDE_DATA(menuMesPicWork);
INCLUDE_DATA(D_08CE91C0);
INCLUDE_DATA(menuMoneyWinState);
INCLUDE_DATA(menuMoneyWinSlot);
INCLUDE_DATA(menuMoneyWinText);
INCLUDE_DATA(D_08CE9204);
INCLUDE_DATA(menuMoneyWinTextDone);
INCLUDE_DATA(menuMesBandWork);
INCLUDE_DATA(menuMesBandCount);
INCLUDE_DATA(qstNpcFlag);
INCLUDE_DATA(menuBgScrollB);
INCLUDE_DATA(menuBgScrollBFrac);
INCLUDE_DATA(menuBgScrollA);
INCLUDE_DATA(menuBgScrollAFrac);
INCLUDE_DATA(menuBgCells);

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

INCLUDE_DATA(lit_F129_08c11cb8);
INCLUDE_DATA(lit_F73_08c11cbc);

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
INCLUDE_DATA(lit_F80_08c11cc0);
INCLUDE_DATA(lit_F120_08c11cc4);

INCLUDE_ASM(menuDrawTexture);
INCLUDE_ASM(menuDrawTextureProc);
INCLUDE_ASM(menuRunFlashSync);

s32 menuRunFlashSyncUpdate(stsDrawSkillHelpWork_t *a1, s32 *a2)
{
    s32 n = *a2;
    s32 ret = 1;

    if (n < 5) {
        a1->anim = (a1->anim & 0xFFFF) | ((10 * n + 10) << 16);
        n = *a2;
    } else if (n >= 10) {
        if (n >= 15) {
            ret = 0;
        } else {
            a1->anim = (a1->anim & 0xFFFF) | ((-10 * n + 140) << 16);
            n = *a2;
        }
    }
    *a2 = n + 1;
    return ret;
}

INCLUDE_DATA(menuDrawParamFrameInitB);

drawCmd_t *menuDrawParamFrame(u32 layer, s32 x, s32 y, s32 mode, s32 opacity)
{
    menuParamFrameTiles_t tiles = menuDrawParamFrameInitB;
    menuParamFrameTile_t *tile;
    drawCmd_t *sprite;
    s32 leftY;
    s32 rightY;
    f32 columnX;
    u32 trim;

    drawCmdCreateSprite(126, layer, ((u32)(opacity * 229 / 100) << 24) | 0xFFFFFF,
                        0.0f, 0.0f, 272.0f, 86.0f, (f32)x, (f32)y);

    rightY = y + 1;
    trim = ((u32)(opacity * 255 / 100) << 24) | 0xA0E2A;
    columnX = (f32)(x + 1);
    leftY = rightY;
    tile = tiles.tile;
    do {
        drawCmdCreateSprite(tile->image, layer - 4, trim, (f32)tile->u, (f32)tile->v,
                            (f32)tile->w, (f32)tile->h, columnX, (f32)leftY);
        leftY += 17;
    } while (++tile != tiles.tile + 5);

    columnX = (f32)(x + 184);
    do {
        sprite = drawCmdCreateSprite(tile->image, layer - 1, trim, (f32)tile->u, (f32)tile->v,
                                     (f32)tile->w, (f32)tile->h, columnX, (f32)rightY);
        rightY += 17;
    } while (++tile != tiles.tile + 9);
    return sprite;
}

void menuDrawParamFrameArg100(u32 a1, s32 a2, s32 a3, s32 a4)
{
    menuDrawParamFrame(a1, a2, a3, a4, 100);
}

void j_menuDrawParamFrame(u32 a1, s32 a2, s32 a3, s32 a4, s32 a5)
{
    menuDrawParamFrame(a1, a2, a3, a4, a5);
}

drawCmd_t *menuDrawSpriteGlow(s32 image, u32 layer, s32 u, s32 v, s32 w, s32 h, s32 x, s32 y)
{
    f32 phase;
    f32 fu, fv, fw, fh, fx, fy;
    s32 opacity;

    if (sysGetFrameInterval() != 0) {
        phase = 2.0f * (f32)((u32)sysTaskFrameCount % 30);
    } else {
        phase = (f32)((u32)sysTaskFrameCount % 60);
    }
    if (phase <= 20.0f) {
        opacity = (s32)(5.0f * phase) * 204 / 100;
    } else {
        opacity = (s32)((60.0f - phase) * 2.5f) * 204 / 100;
    }

    fu = (f32)u;
    fv = (f32)v;
    fw = (f32)w;
    fh = (f32)h;
    fx = (f32)x;
    fy = (f32)y;
    drawCmdCreateSpriteDstAlpha(image, layer, 0xFFFFFFFF, fu, fv, fw, fh, fx, fy);
    return drawCmdCreateSpriteDstAlpha(image, layer, ((u32)opacity << 24) | 0xFFFFFF, fu, fv, fw, fh, fx, fy);
}

INCLUDE_DATA(menuSideArrowSprites);

INCLUDE_ASM(menuDrawSideArrow);

s32 menuGetStrLen(u8 *str)
{
    s32 len;

    len = 0;
    while (str[0] != 0xFF || str[1] != 0xFF) {
        str += 2;
        len += 2;
    }
    return len;
}

#ifdef NON_MATCHING
/* 48 of 46 words differ: correct C; gcc makes dst a pointer IV (move t2,a0) where retail keeps dst+j each iter; 48 vs 46 words, pointer locals tried (worse) */
void menuStrCat(u8 *dst, u8 *src1, u8 *src2)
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
}
#else
INCLUDE_ASM(menuStrCat);
#endif

INCLUDE_ASM(menuMoveInit);

s32 menuMoveUpdate(s32 unused, menuMove_t *move)
{
    s32 state;
    s32 ret;
    s32 frames;
    s32 wait;
    s32 alpha;
    s32 target;
    s32 x;
    s32 y;

    state = move->state;
    if (state == 1) {
        wait = move->wait;
        if (wait != 0) {
            move->wait = wait - 1;
            return 1;
        }
        frames = move->frames;
        if (frames == 0) {
            move->x = move->toX;
            move->y = move->toY;
            move->state = 2;
            move->alpha = (u32)move->alphaTarget << 16;
            move->frames = 4;
            move->alphaTarget = 100;
            move->alphaStep = (s32)((u32)(move->alphaTarget - (move->alpha >> 16)) << 16) / move->frames;
            return 1;
        }
        alpha = move->alpha + move->alphaStep;
        target = move->alphaTarget << 16;
        x = move->x + move->stepX;
        y = move->y + move->stepY;
        move->frames = frames - 1;
        ret = 1;
        move->x = x;
        move->y = y;
        move->alpha = alpha;
        if (alpha < target) {
            return ret;
        }
        move->alpha = target;
        return 1;
    }
    ret = 0;
    if (state != 2) {
        return ret;
    }
    frames = move->frames;
    if (frames == 0) {
        target = move->alphaTarget;
        move->state = 0;
        move->alpha = target << 16;
    } else {
        move->alpha += move->alphaStep;
        move->frames = frames - 1;
    }
    return 1;
}

INCLUDE_ASM(menuGetCharName);
INCLUDE_ASM(menuListMove);
INCLUDE_ASM(menuListMovePage);

void menuUpdateCursorRepeat(void)
{
    if (!sysGetPadHeld()) {
        fldLocation.menuCursorRepeat = 0;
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
  fldLocation.menuGaugeAnim = 99;
}

void menuGaugeAnimReset()
{
  fldLocation.menuGaugeAnim = 0;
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

void cmpSetDialogDimFull(void)
{
    menuDialogDimFull = 1;
}

INCLUDE_DATA(lit_F8_08c11ce0);
INCLUDE_DATA(lit_F472_08c11ce4);
INCLUDE_DATA(lit_F464_08c11ce8);
INCLUDE_DATA(lit_F108_08c11cec);
INCLUDE_DATA(lit_F1p01em43_08c11cf0);
INCLUDE_DATA(lit_F2p52em43_08c11cf4);
INCLUDE_DATA(lit_SN_08c11cf8);

INCLUDE_ASM(menuDrawNoticeWindow);
INCLUDE_ASM(menuClearSavedCursors);
INCLUDE_ASM(menuGetPartyIndex);
INCLUDE_DATA(lit_F464_08c11cfc);
INCLUDE_DATA(lit_F24_08c11d00);
INCLUDE_DATA(lit_F23_08c11d04);
INCLUDE_DATA(lit_F84_08c11d08);

INCLUDE_ASM(menuDrawVBar);
INCLUDE_ASM(menuListMoveWrap);

#ifdef NON_MATCHING
/* 19 aligned diffs: branch delay slots and repeat flag return tails */
s32 menuListMoveWrapPress(s32 visible, s32 total, s16 *cursor, s16 *scroll, s32 down)
{
    s32 moved = 0;
    s32 previous;
    s16 row, offset;

    if (total < 2)
        goto done;
    previous = *(const u16 *)cursor;
    switch (down) {
    default:
        row = previous + 1;
        *cursor = row;
        if (row >= total) {
            s32 held = fldLocation.menuCursorRepeat;
            if (!held) {
                moved = 1;
                *cursor = 0;
                fldLocation.menuCursorRepeat = 1;
                *scroll = 0;
                goto done;
            }
            *cursor = total - 1;
            moved = 0;
            break;
        }
        moved = 1;
        if (row < visible)
            break;
        row = visible - 1;
        *cursor = row;
        if (visible >= total)
            break;
        offset = *scroll;
        if (row + offset + 1 < total) {
            *scroll = offset + 1;
            break;
        }
        moved = 0;
        if (fldLocation.menuCursorRepeat)
            break;
        moved = 1;
        *scroll = 0;
        fldLocation.menuCursorRepeat = 1;
        *cursor = 0;
        goto done;
    case 0:
        offset = *scroll;
        if (offset <= 0)
            goto previousRow;
        if (previous == 0) {
            *scroll = offset - 1;
            moved = 1;
            break;
        }
previousRow:
        row = previous - 1;
        *cursor = row;
        if (row >= 0) {
            moved = 1;
            break;
        }
        if (total < visible) {
            if (fldLocation.menuCursorRepeat)
                goto clampUp;
            *cursor = total - 1;
            moved = 1;
            *scroll = 0;
        } else {
            if (fldLocation.menuCursorRepeat)
                goto clampUp;
            row = visible - 1;
            *cursor = row;
            moved = 1;
            *scroll = total - row - 1;
        }
        break;
    }
repeat:
    fldLocation.menuCursorRepeat = 1;
done:
    return moved;

clampUp:
    *cursor = 0;
    moved = 0;
    goto repeat;
}
#else
INCLUDE_ASM(menuListMoveWrapPress);
#endif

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

void menuWinUpdateAll(void)
{
    menuWin_t *end = &menuWinTable[6];
    menuWin_t *win = menuWinTable;

    do {
        if (win->active != 0) {
            if (win->update != NULL) {
                win->update(win);
            }
        }
        win++;
    } while (end != win);
    menuWinUpdateMap();
}

INCLUDE_ASM(menuHideSubPanel);
INCLUDE_ASM(menuDialogSetMessageOnly);
INCLUDE_ASM(menuDialogReset);

#ifdef NON_MATCHING
/* 42 aligned diffs: frame-wait argument scheduling, saved registers, and duplicated reset stores */
s32 menuDialogRunMessage(u16 *text, s32 keep)
{
    s32 result, timer;

    menuDialogState = 1;
    menuDialogText = text;
    timer = menuDialogTimer + 1;
    menuDialogTimer = timer;
    if (timer < 20) {
        do {
            sysWaitFrame(0);
            timer = menuDialogTimer + 1;
            menuDialogTimer = timer;
        } while (timer < 20);
    }
    menuDialogTimer = 20;
    menuDialogState = 2;

poll:
    switch (sysPadCheckTrigger(0x4000)) {
    case 0:
        goto checkConfirm;
    default:
        sndPlaySe(0, 1);
        result = 3;
        break;
    }
close:
    menuDialogState = 3;
    timer = menuDialogTimer - 4;
    menuDialogTimer = timer;
    if (timer >= 0) {
        do {
            sysWaitFrame(0);
            timer = menuDialogTimer - 4;
            menuDialogTimer = timer;
        } while (timer >= 0);
    }
    menuDialogTimer = 0;
    switch (keep) {
    case 0:
        goto keepSelection;
    default:
        menuDialogTimer = 0;
        menuDialogState = 0;
        menuDialogText = NULL;
        menuDialogText2 = NULL;
        menuDialogPressAnim = 0;
        menuDialogPressCount = 0;
        menuDialogMessageOnly = 0;
        menuDialogSelect = 0;
        menuDialogDimFull = 0;
        menuDialogCloseRequest = 0;
        return result;
    }

checkConfirm:
    if (__builtin_expect(sysPadCheckTrigger(0x2000) != 0, 0))
        goto confirm;
    sysWaitFrame(0);
    goto poll;

keepSelection:
    menuDialogSelect = 1;
    menuDialogTimer = 0;
    menuDialogState = 0;
    menuDialogText = NULL;
    menuDialogText2 = NULL;
    menuDialogPressAnim = 0;
    menuDialogPressCount = 0;
    menuDialogMessageOnly = 0;
    menuDialogDimFull = 0;
    menuDialogCloseRequest = 0;
    return result;

confirm:
    sndPlaySe(0, 0);
    result = 1;
    goto close;
}
#else
INCLUDE_ASM(menuDialogRunMessage);
#endif

void menuDrawRect(u32 a1, s16 a2, s16 a3, s16 a4, s16 a5, s32 a6, s32 a7, s32 a8, s32 a9)
{
    GuVertexCV16 v[4];
    s32 bottom = (s16)(a5 + a3);
    s32 right = (s16)(a4 + a2);

    v[0].color = a6;
    v[1].color = a7;
    v[2].color = a8;
    v[3].color = a9;
    v[0].x = a2;
    v[0].y = bottom;
    v[0].z = 0;
    v[1].x = a2;
    v[1].y = a3;
    v[1].z = 0;
    v[2].x = right;
    v[2].y = bottom;
    v[2].z = 0;
    v[3].x = right;
    v[3].y = a3;
    v[3].z = 0;
    drawCmdCreatePolyG4(a1, v);
}

#ifdef NON_MATCHING
/* 23 real aligned diffs: one-panel scheduling and outlined wait blocks */
s32 menuUpdateSidePanels(void)
{
    if (menuBgWork.menuSubPanelOn) {
        s32 primary = menuUpdateSidePanelMove(&menuSidePanelMoves[0], 0);
        s32 secondary = menuUpdateSidePanelMove(&menuSidePanelMoves[1], 0);

        if (__builtin_expect((primary | secondary) != 0, 0))
            goto moving;
    } else if (menuUpdateSidePanelMove(&menuSidePanelMoves[0], 1)) {
        goto moving;
    }
    return 0;
moving:
    return 1;
}
#else
INCLUDE_ASM(menuUpdateSidePanels);
#endif

INCLUDE_DATA(lit_F8_08c11d0c);
INCLUDE_DATA(lit_F16_08c11d10);

INCLUDE_ASM(menuDrawNumberSmall);
INCLUDE_DATA(lit_F8_08c11d14);
INCLUDE_DATA(lit_F16_08c11d18);

INCLUDE_ASM(menuDrawNumber);
INCLUDE_DATA(lit_F8_08c11d1c);
INCLUDE_DATA(lit_F12_08c11d20);

INCLUDE_ASM(menuDrawNumberAdd);

#ifdef NON_MATCHING
/* 79 of 94 words differ: inline per-bar helper called twice gets closest (79 off, 2 reg-only); target block layout differs, wait path out of line */
s32 menuUpdateBarMoves(void)
{
    s32 a = UpdateBarMove(&menuBarMoves[0]);
    s32 b = UpdateBarMove(&menuBarMoves[1]);

    return a | b;
}
#else
INCLUDE_ASM(menuUpdateBarMoves);
#endif

INCLUDE_ASM(menuUpdateSubBarMove);
INCLUDE_ASM(menuCheckConfirm);
INCLUDE_ASM(menuDialogRunYesNo);

INCLUDE_DATA(lit_F195_08c11d24);
INCLUDE_DATA(lit_F0p1333_08c11d28);
INCLUDE_DATA(lit_F1_08c11d2c);
INCLUDE_DATA(lit_F10_08c11d30);
INCLUDE_DATA(lit_F162_08c11d34);
INCLUDE_DATA(lit_F0p4333_08c11d38);

#ifdef NON_MATCHING
/* 177 real diffs: scrolling tile argument setup, grid scheduling, and register allocation */
void menuDrawBackground(void)
{
    GuVertexCV16 vtx[4];
    s32 w;
    s32 h;
    s32 total;
    s32 i;
    s32 pos;
    s32 x;
    s32 clipped;
    s32 visible;
    s32 scroll;
    s32 clippedWidth;
    f32 frac;
    u16 rowY;
    u16 topY;
    s32 colX;
    s16 leftX;
    s16 rightX;
    u32 cellColor;
    menuSetBgOnWork_t *row;
    menuSetBgOnWork_t *cell;

    if (!menuBgWork.menuBgOn) {
        return;
    }
    w = 0;
    h = 0;
    pos = 0;
    i = 0;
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
tileLoopA:
    scroll = menuBgScrollA;
    x = pos - scroll;
    clipped = -x;
    visible = clipped < w;
    if (x < 0) {
        goto wrapA;
    }
wholeA:
    drawCmdCreateSprite(103, 0x94, 0x99FFFFFF, 0.0f, 0.0f, (f32)w, (f32)h, (f32)x, 195.0f);
nextA:
    ++i;
    pos += w;
    if (i != 5) {
        goto tileLoopA;
    }
    vtx[0].color = 0x99000000;
    vtx[1].color = 0x99000000;
    vtx[2].color = 0x99000000;
    vtx[3].color = 0x99000000;
    vtx[0].x = 0; vtx[0].z = 0;
    vtx[1].x = 0; vtx[1].y = 222; vtx[1].z = 0;
    vtx[2].x = 480; vtx[2].z = 0;
    vtx[3].x = 480; vtx[3].y = 222; vtx[3].z = 0;
    vtx[2].y = vtx[0].y = 272;
    drawCmdCreatePolyG4(0x94, vtx);

    frac = menuBgScrollAFrac + 0.1333f;
    menuBgScrollAFrac = frac;
    if (frac >= 1.0f) {
        s32 next = menuBgScrollA + 1;
        menuBgScrollAFrac = frac - 1.0f;
        menuBgScrollA = next;
        if (next >= total) {
            menuBgScrollA = next - total;
        }
    }

    row = menuBgCells;
    rowY = 15;
    do {
        topY = rowY - 15;
        colX = 0;
        cell = row;
        do {
            leftX = colX;
            cellColor = menuBgCellColors[cell->index] | (menuBgCellAlpha[cell->alphaIndex] << 24);
            rightX = leftX + 15;
            vtx[3].color = cellColor;
            colX += 16;
            vtx[1].x = leftX;
            vtx[3].x = rightX;
            vtx[0].color = cellColor;
            vtx[1].color = cellColor;
            vtx[2].color = cellColor;
            vtx[0].x = leftX; vtx[0].y = rowY; vtx[0].z = 0;
            vtx[1].y = topY; vtx[1].z = 0;
            vtx[2].x = rightX; vtx[2].y = rowY; vtx[2].z = 0;
            vtx[3].y = topY; vtx[3].z = 0;
            drawCmdCreatePolyG4(0x93, vtx);
            frac = cell->alphaTimer + cell->alphaSpeed;
            cell->alphaTimer = frac;
            if (frac >= 10.0f) {
                cell->alphaTimer = frac - 10.0f;
                cell->alphaIndex = (cell->alphaIndex + 1) & 7;
            }
            ++cell;
        } while (colX != 480);
        rowY += 16;
        row += 30;
    } while (rowY != 287);

    drawGetPictureSize(&w, &h, 102);
    pos = 0;
    i = 3;
    total = 3 * w;
tileLoopB:
    scroll = menuBgScrollB;
    x = pos - scroll;
    clipped = -x;
    visible = clipped < w;
    if (x < 0) {
        goto wrapB;
    }
wholeB:
    drawCmdCreateSprite(102, 0x92, 0x80FFFFFF, 0.0f, 0.0f, (f32)w, (f32)h, (f32)x, 162.0f);
nextB:
    --i;
    pos += w;
    if (i != 0) {
        goto tileLoopB;
    }
    vtx[0].color = 0x80000000;
    vtx[1].color = 0x80000000;
    vtx[2].color = 0x80000000;
    vtx[3].color = 0x80000000;
    vtx[0].x = 0; vtx[0].y = 272; vtx[0].z = 0;
    vtx[1].x = 0; vtx[1].y = 242; vtx[1].z = 0;
    vtx[2].x = 480; vtx[2].y = 272; vtx[2].z = 0;
    vtx[3].x = 480; vtx[3].y = 242; vtx[3].z = 0;
    drawCmdCreatePolyG4(0x92, vtx);

    frac = menuBgScrollBFrac + 0.4333f;
    menuBgScrollBFrac = frac;
    if (frac >= 1.0f) {
        s32 next = menuBgScrollB + 1;
        menuBgScrollBFrac = frac - 1.0f;
        menuBgScrollB = next;
        if (next >= total) {
            menuBgScrollB = next - total;
        }
    }

    return;

wrapA:
    x = (total + pos) - scroll;
    clippedWidth = w - clipped;
    if (!visible) {
        goto wholeA;
    }
    drawCmdCreateSprite(103, 0x94, 0x99FFFFFF, (f32)clipped, 0.0f,
                        (f32)clippedWidth, (f32)h, 0.0f, 195.0f);
    goto nextA;

wrapB:
    x = (total + pos) - scroll;
    clippedWidth = w - clipped;
    if (!visible) {
        goto wholeB;
    }
    drawCmdCreateSprite(102, 0x92, 0x80FFFFFF, (f32)clipped, 0.0f,
                        (f32)clippedWidth, (f32)h, 0.0f, 162.0f);
    goto nextB;
}
#else
INCLUDE_ASM(menuDrawBackground);
#endif

INCLUDE_DATA(menuWaitIconOfsX);
INCLUDE_DATA(menuWaitIconOfsY);

s32 menuDrawWaitIcon(u32 layer, s32 x, s32 y, u32 colorOn, u32 colorOff)
{
    menuWaitIconOffsets_t ofsX;
    menuWaitIconOffsets_t ofsY;
    GuVertexCV16 v[4];
    u32 frame;
    s32 i;
    s32 px;
    s32 py;
    u32 color;

    frame = (sysTaskFrameCount >> 3) & 3;
    ofsX = menuWaitIconOfsY;
    ofsY = menuWaitIconOfsX;

    for (i = 0; i < 4; i++) {
        px = 4 * ofsX.cell[i] + x;
        py = 4 * ofsY.cell[i] + y;
        color = colorOff;
        if (frame == i) {
            color = colorOn;
        }
        v[0].color = color;
        v[1].color = color;
        v[2].color = color;
        v[3].color = color;
        v[0].x = px;
        v[0].y = py + 3;
        v[0].z = 0;
        v[1].x = px;
        v[1].y = py;
        v[1].z = 0;
        v[2].x = px + 3;
        v[2].y = py + 3;
        v[2].z = 0;
        v[3].x = px + 3;
        v[3].y = py;
        v[3].z = 0;
        drawCmdCreatePolyG4(layer, v);
    }
    return sysTaskFrameCount;
}

INCLUDE_DATA(menuGaugeOrder);
INCLUDE_DATA(lit_F5_08c11d3c);
INCLUDE_DATA(lit_F14_08c11d40);
INCLUDE_DATA(lit_F8_08c11d44);
INCLUDE_DATA(lit_F1_08c11d48);
INCLUDE_DATA(lit_F13_08c11d4c);
INCLUDE_DATA(lit_F16_08c11d50);

INCLUDE_ASM(menuDrawSegmentGauge);

#ifdef NON_MATCHING
/* two dispatch register assignments (6 aligned differences) */
void menuDialogDrawMessage(u32 layer)
{
    s32 state = menuDialogState;
    s32 timer;
    u32 color;
    GuVertexCV16 v[4];

    if (state == 0) {
        return;
    }
    timer = menuDialogTimer;
    color = (u32)((s32)((u32)timer << 6) / 10) << 24;
    if (state == 1) {
        goto drawOpening;
    }
    if (state == 2) {
        goto drawWaiting;
    }
    menuDialogNoDim = 0;

dim:
    if (menuDialogNoDim) {
        return;
    }
    if (menuDialogDimFull) {
        menuDialogDrawMessageDim(layer, color, 0, 272, v);
    } else {
        menuDialogDrawMessageDim(layer, color, 26, 298, v);
    }
    return;

drawWaiting:
    menuDialogDrawText(layer, timer, 10, menuDialogText, 0, 0, 1, 0, 14, 14, 1);
    menuDrawWaitIcon(layer - 2, 446, 159, 0xFFFFFFFF, 0xFF157B35);
    goto dim;

drawOpening:
    menuDialogDrawText(layer, timer, 10, menuDialogText, 0, 0, 1, 0, 14, 14, 1);
    goto dim;
}
#else
INCLUDE_ASM(menuDialogDrawMessage);
#endif

INCLUDE_ASM(menuWinCheckDecide);

s32 menuWinCheckDecideFlash(menuWin_t *win, s32 animate, s32 playSound, s32 flash, menuWinCheckDecideFlashWork_t *work)
{
    if (!sysPadCheckTrigger(0x2000)) {
        return 0;
    }
    if (win == NULL) {
        sndPlaySe(0, 0);
        return 1;
    }
    if (win->disabled[win->cursor] != 0) {
        if (playSound) {
            sndPlaySe(0, 4);
        }
        return 0;
    }
    if (playSound) {
        sndPlaySe(0, 0);
    }
    if (!animate) {
        return 1;
    }
    if (flash) {
        s32 amount = 0;
        s32 i = 0;
        win->pressAnimOn = 1;
        win->pressAnim = 50;
        do {
            sysWaitFrame(0);
            amount += 10;
            win->pressAnim += 10;
            work->anim = (u16)work->anim | ((u32)amount << 16);
        } while (amount < 50);
        do {
            sysWaitFrame(0);
            amount -= 10;
            win->pressAnim -= 20;
            ++i;
            work->anim = (u16)work->anim | ((u32)amount << 16);
        } while (i != 5);
    } else {
        s32 i = 5;
        win->pressAnimOn = 1;
        win->pressAnim = 50;
        do {
            sysWaitFrame(0);
            --i;
            win->pressAnim += 10;
        } while (i != 0);
        i = 5;
        do {
            sysWaitFrame(0);
            --i;
            win->pressAnim -= 20;
        } while (i != 0);
    }
    win->pressAnim = 0;
    win->pressAnimOn = 0;
    return 1;
}

drawCmd_t *menuDrawFrameLines(u32 layer, s16 x, s16 y, s16 width, s16 height, s32 color, s32 dstAlpha)
{
    s16 bottom = y + height;
    s16 right;

    menuDrawFrameEdge(layer, x, bottom + 1, x, y + 1, color, dstAlpha);
    right = x + width;
    menuDrawFrameEdge(layer, x, y, right, y, color, dstAlpha);
    menuDrawFrameEdge(layer, right, y, right, bottom, color, dstAlpha);
    return menuDrawFrameEdge(layer, right + 1, bottom, x + 1, bottom, color, dstAlpha);
}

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

INCLUDE_DATA(menuAffinityGlyphs);
INCLUDE_DATA(lit_F72_08c11d54);
INCLUDE_DATA(lit_F112_08c11d58);
INCLUDE_DATA(lit_F32_08c11d5c);
INCLUDE_DATA(lit_F16_08c11d60);
INCLUDE_DATA(lit_F48_08c11d64);
INCLUDE_DATA(lit_F96_08c11d68);
INCLUDE_DATA(lit_F192_08c11d6c);
INCLUDE_DATA(lit_F160_08c11d70);
INCLUDE_DATA(lit_F128_08c11d74);
INCLUDE_DATA(lit_F176_08c11d78);
INCLUDE_DATA(lit_F40_08c11d7c);
INCLUDE_DATA(lit_F80_08c11d80);
INCLUDE_DATA(lit_F64_08c11d84);
INCLUDE_DATA(lit_F88_08c11d88);
INCLUDE_DATA(lit_F152_08c11d8c);
INCLUDE_DATA(lit_F348_08c11d90);
INCLUDE_DATA(lit_F36_08c11d94);

#ifdef NON_MATCHING
/* float literal pools in non-data unit; register allocation and scheduling (924 words differ; 894 vs 933 words) */
s32 menuDrawCardFrame(u32 layer, s32 x, s32 y, u32 mode, s32 opacity)
{
    GuVertexCV16 v[4];
    char *glyphs[23];
    u32 panelAlpha = (u32)(opacity * 229 / 100) << 24;
    u32 whiteAlpha = (u32)(opacity * 255 / 100) << 24;
    u32 summaryFill = panelAlpha | 0x101160;
    u32 summaryOutline = whiteAlpha | 0x07084e;
    u32 spriteColor = whiteAlpha | 0xffffff;
    u32 summaryText = whiteAlpha | 0x4548a0;
    u32 tabFill;
    u32 outline;
    u32 outlineLayer;
    u32 titleLayer;
    u32 affinitiesLayer;
    u32 affinityText;
    u32 spellText;
    s16 frameX, frameY;
    s16 firstLeft;
    s16 firstSplit;
    s16 top;
    s16 topBottom;
    s16 right;
    s16 mid, midTop, midBottom;
    s16 lower, lowerTop, lowerBottom;
    s16 textY;
    u16 textX;
    char **glyph;
    s32 nextTextX;
    f32 topY;
    f32 midY;
    f32 lowerY;
    f32 titleX;

    memcpy(glyphs, menuAffinityGlyphs, sizeof(glyphs));
    frameX = x;
    frameY = y;
    firstLeft = frameX + 1;
    top = frameY + 1;
    firstSplit = firstLeft + 0x33;
    topBottom = top + 0x10;
    tabFill = panelAlpha | 0x3c38d7;
    outlineLayer = layer - 1;

    menuCardFrameFill(v, layer, firstLeft, firstSplit, top, topBottom, tabFill);
    menuCardFrameFill(v, layer, frameX + 0x34, frameX + 0xc8, top, topBottom, panelAlpha);
    outline = panelAlpha | 0x1e1ab9;
    menuDrawFrameLines(outlineLayer, frameX, frameY, 0xc8, 0x11, outline, 0);
    titleLayer = layer - 2;
    topY = (f32)(y + 1);
    if (mode != 2) {
        drawCmdCreateSprite(0x76, titleLayer, spriteColor, 0.0f, 16.0f, 48.0f, 16.0f, (f32)(x + 1), topY);
        titleX = (f32)(x + 0xa);
    } else {
        titleX = (f32)(x + 0xa);
        drawCmdCreateSprite(0x76, titleLayer, spriteColor, 72.0f, 112.0f, 32.0f, 16.0f, titleX, topY);
    }

    right = x + 0xca;
    lower = y + 0x26;
    lowerTop = lower + 1;
    menuCardFrameFill(v, layer, right + 1, right + 0x34, top, topBottom, tabFill);
    menuCardFrameFill(v, layer, right + 0x34, right + 0x91, top, topBottom, panelAlpha);
    menuDrawFrameLines(outlineLayer, right, frameY, 0x91, 0x11, outline, 0);
    drawCmdCreateSprite(0x76, titleLayer, spriteColor, 48.0f, 16.0f, 48.0f, 16.0f, (f32)(x + 0xcb), topY);

    mid = y + 0x13;
    midTop = mid + 1;
    midBottom = midTop + 0x10;
    menuCardFrameFill(v, layer, firstLeft, firstSplit, midTop, midBottom, tabFill);
    menuCardFrameFill(v, layer, firstSplit, firstSplit + 0x20, midTop, midBottom, panelAlpha);
    menuDrawFrameLines(outlineLayer, frameX, mid, 0x54, 0x11, outline, 0);
    midY = (f32)(y + 0x14);
    drawCmdCreateSprite(0x76, titleLayer, spriteColor, 96.0f, 16.0f, 32.0f, 16.0f, (f32)(x + 9), midY);

    lowerBottom = lowerTop + 0x10;
    menuCardFrameFill(v, layer, firstLeft, firstSplit, lowerTop, lowerBottom, tabFill);
    menuCardFrameFill(v, layer, firstSplit, firstSplit + 0x20, lowerTop, lowerBottom, panelAlpha);
    menuDrawFrameLines(outlineLayer, frameX, lower, 0x54, 0x11, outline, 0);
    lowerY = (f32)(y + 0x27);
    drawCmdCreateSprite(0x76, titleLayer, spriteColor, 192.0f, 16.0f, 32.0f, 16.0f, titleX, lowerY);

    if (mode < 2) {
        s16 center = x + 0x56;
        s16 centerLeft = center + 1;
        s16 centerSplit = centerLeft + 0x33;
        s16 centerTabEnd = centerSplit + 0x20;
        s16 farRight = x + 0xac;
        s16 wideSplit = farRight + 0x68;
        s16 wideTextEnd = wideSplit + 0x32;

        menuCardFrameFill(v, layer, centerLeft, centerSplit, midTop, midBottom, tabFill);
        menuCardFrameFill(v, layer, centerSplit, centerTabEnd, midTop, midBottom, panelAlpha);
        menuCardFrameFill(v, layer, centerTabEnd, centerTabEnd + 0xb2, midTop, midBottom, tabFill);
        menuDrawFrameLines(outlineLayer, center, mid, 0x105, 0x11, outline, 0);
        drawCmdCreateSprite(0x76, titleLayer, spriteColor, 160.0f, 16.0f, 32.0f, 16.0f, (f32)(x + 0x60), midY);
        drawCmdCreateSprite(0x76, titleLayer, spriteColor, 128.0f, 16.0f, 32.0f, 16.0f, (f32)(x + 0xb3), midY);

        menuCardFrameFill(v, layer, centerLeft, centerSplit, lowerTop, lowerBottom, tabFill);
        menuCardFrameFill(v, layer, centerSplit, centerTabEnd, lowerTop, lowerBottom, panelAlpha);
        menuDrawFrameLines(outlineLayer, center, lower, 0x54, 0x11, outline, 0);
        drawCmdCreateSprite(0x76, titleLayer, spriteColor, 176.0f, 0.0f, 40.0f, 16.0f, (f32)(x + 0x5c), lowerY);

        menuCardFrameFill(v, layer, farRight + 1, wideSplit, lowerTop, lowerBottom, tabFill);
        menuCardFrameFill(v, layer, wideSplit, wideTextEnd, lowerTop, lowerBottom, panelAlpha);
        menuCardFrameFill(v, layer, wideTextEnd, wideTextEnd + 0x16, lowerTop, lowerBottom, tabFill);
        menuDrawFrameLines(outlineLayer, farRight, lower, 0xaf, 0x11, outline, 0);
        drawCmdCreateSprite(0x76, titleLayer, spriteColor, 80.0f, 0.0f, 96.0f, 16.0f, (f32)(x + 0xb0), lowerY);
    } else if (mode == 2) {
        s16 summary = x + 0x56;
        s16 summarySplit = summary + 0x5f;
        s16 summaryBottom = mid + 0x24;

        menuCardFrameFill(v, layer, summary, summarySplit, mid, summaryBottom, summaryFill);
        menuCardFrameFill(v, layer, summarySplit, summarySplit + 0xa6, mid, summaryBottom, panelAlpha);
        menuDrawFrameLines(outlineLayer, summary, mid, 0x105, 0x24, summaryOutline, 0);
        drawCmdCreateSprite(0x78, titleLayer, summaryText, 64.0f, 0.0f, 88.0f, 16.0f, (f32)(x + 0x59), (f32)(y + 0x15));
        drawCmdCreateSprite(0x78, titleLayer, summaryText, 152.0f, 0.0f, 64.0f, 16.0f, (f32)(x + 0x66), (f32)lower);
    }

    affinitiesLayer = layer - 3;
    drawCmdCreateSprite(0x7d, affinitiesLayer, spriteColor, 0.0f, 0.0f, 348.0f, 36.0f, (f32)x, (f32)(y + 0x3b));
    textY = y + 0x3d;
    affinityText = whiteAlpha | 0x06074f;
    textX = x + 4;
    glyph = glyphs;
    do {
        fontDrawStr(*glyph++, textX, textY, 14, 14, affinitiesLayer, affinityText, -1, 255);
        textX += 20;
    } while (glyph != glyphs + 5);
    spellText = whiteAlpha | 0x393a72;
    textX = x + 0x6b;
    do {
        fontDrawStr(*glyph++, textX, textY, 14, 14, affinitiesLayer, spellText, -1, 255);
        textX += 20;
    } while (glyph != glyphs + 9);
    textX = x + 0xbe;
    do {
        fontDrawStr(*glyph++, textX, textY, 14, 14, affinitiesLayer, affinityText, -1, 255);
        nextTextX = textX + 20;
        textX = nextTextX;
    } while (glyph != glyphs + 17);
    return nextTextX;
}
#else
INCLUDE_ASM(menuDrawCardFrame);
#endif

void j_menuDrawCardFrame(u32 a1, s32 a2, s32 a3, u32 a4, s32 a5)
{
    menuDrawCardFrame(a1, a2, a3, a4, a5);
}

void menuDrawCardFrameArg100(u32 a1, s32 a2, s32 a3, u32 a4)
{
    menuDrawCardFrame(a1, a2, a3, a4, 100);
}

INCLUDE_DATA(lit_F32_08c11d98);
INCLUDE_DATA(lit_F16_08c11d9c);

INCLUDE_ASM(menuDrawPersonalityFrame);

void j_menuDrawPersonalityFrame(u32 a1, s32 a2, s32 a3, s32 a4, s32 a5)
{
    menuDrawPersonalityFrame(a1, a2, a3, a4, a5);
}

void menuDrawPersonalityFrameArg100(u32 a1, s32 a2, s32 a3, s32 a4)
{
    menuDrawPersonalityFrame(a1, a2, a3, a4, 100);
}

drawCmd_t *menuDrawLine(u32 a1, s16 a2, s16 a3, s16 a4, s16 a5, s32 a6, s32 a7)
{
    menuLineRec[0].x = a2;
    menuLineRec[0].color = a6;
    menuLineRec[0].y = a3;
    menuLineRec[1].color = a7;
    menuLineRec[1].x = a4;
    menuLineRec[1].y = a5;
    menuLineRec[0].z = 0;
    menuLineRec[1].z = 0;
    return drawCmdCreateLineG2(a1, menuLineRec);
}

INCLUDE_ASM(menuWinResetCursorRepeatProc);
INCLUDE_ASM(menuWinResetCursorRepeat);
INCLUDE_DATA(lit_InitFuncIs08872f18_08bfa6c8);

INCLUDE_ASM(menuWinResetCursorRepeatProcB);

#ifdef NON_MATCHING
/* Block layout and register scheduling (638 words differ) */
u32 ttlDrawLogo(menuWin_t *win, s32 style, u32 layer, s32 x, s32 y, s32 width,
                s32 height, char *text, s32 textX, s32 textY, s32 opacity, s32 mode)
{
    s32 shade = (opacity * 229) / 100;
    u32 lineAlpha = (u32)shade << 24;
    u32 darkColors[4] = {
        lineAlpha | 0x161616, lineAlpha | 0x1B1B1B,
        lineAlpha | 0x06064A, lineAlpha | 0x070858
    };
    u32 darkEnd = lineAlpha | 1;
    GuVertexCV16 quad[4];
    u32 edgeLayer;
    u32 tintLeft, tintRight;
    s32 tintRows;

    if (style == 2)
        goto flatFill;
    if (style == -1)
        goto flatFill;
    if (mode == 1)
        goto flashFill;
    if (mode == 0)
        goto darkFill;
    goto tintFill;

flatFill:
    {
        s32 fillHeight = mode ? height - 2 : height;
        s16 left = x;
        s16 top = y;
        s16 right = left + width;
        s16 bottom = top + fillHeight;
        u32 color = (u32)((opacity * 255) / 100) << 24;

        quad[3].color = color;
        quad[0].color = color;
        quad[1].color = color;
        quad[2].color = color;
        quad[2].y = bottom;
        quad[3].x = right;
        quad[3].y = top;
        quad[0].x = left;
        quad[0].y = bottom;
        quad[0].z = 0;
        quad[1].x = left;
        quad[1].y = top;
        quad[1].z = 0;
        quad[2].x = right;
        quad[2].z = 0;
        quad[3].z = 0;
        drawCmdCreatePolyG4(layer--, quad);
        if (style == -1)
            style = mode ? 0 : 3;

        if (win->noBlink == 0 && fillHeight > 0) {
            u32 *colors = ttlStepTable[style];
            s32 intensity = win->blink + 20;
            s32 i = 0;
            u16 lineY = top;
            do {
                u32 rgb;
                u32 red, green, blue;
                if (i & 1)
                    rgb = colors[1];
                else
                    rgb = colors[0];
                i++;
                menuLineRec[1].y = lineY;
                menuLineRec[0].y = lineY;
                menuLineRec[0].x = left;
                menuLineRec[0].z = 0;
                menuLineRec[1].x = right;
                menuLineRec[1].z = 0;
                green = (u32)(intensity * ((rgb >> 8) & 0xFF)) / 100;
                red = (u32)(intensity * (rgb & 0xFF)) / 100;
                blue = (u32)(intensity * ((rgb >> 16) & 0xFF)) / 100;
                color = lineAlpha | (red | (green << 8) | (blue << 16));
                menuLineRec[1].color = color;
                menuLineRec[0].color = color;
                drawCmdCreateLineG2(layer, menuLineRec);
                lineY++;
            } while (i != fillHeight);
        }
        goto drawEdges;
    }

darkFill:
    {
        if (height > 0) {
            s32 i = 0;
            s16 left = x;
            s16 right = left + width;
            u16 lineY = y;
            do {
                menuLineRec[0].color = darkColors[style * 2 + (i & 1)];
                i++;
                menuLineRec[1].y = lineY;
                menuLineRec[0].x = left;
                menuLineRec[0].y = lineY;
                menuLineRec[0].z = 0;
                menuLineRec[1].color = darkEnd;
                menuLineRec[1].x = right;
                menuLineRec[1].z = 0;
                drawCmdCreateLineG2(layer, menuLineRec);
                lineY++;
            } while (i != height);
        }
        goto drawEdges;
    }

flashFill:
    {
        s16 top = y - 1;
        s16 bottom = top + height;
        s16 left = x;
        s16 right = left + width;
        u32 leftColor = ttlFlashColorTable[style * 2] | 0xB3000000;
        u32 rightColor = ttlFlashColorTable[style * 2 + 1] | 0xB3000000;
        quad[1].color = leftColor;
        quad[3].color = rightColor;
        quad[2].y = bottom;
        quad[3].x = right;
        quad[3].y = top;
        quad[0].color = leftColor;
        quad[2].color = rightColor;
        quad[0].x = left;
        quad[0].y = bottom;
        quad[0].z = 0;
        quad[1].x = left;
        quad[1].y = top;
        quad[1].z = 0;
        quad[2].x = right;
        quad[2].z = 0;
        quad[3].z = 0;
        drawCmdCreatePolyG4(layer--, quad);
    }

tintFill:
    tintRight = ttlTintColorTable[style][1] | 0x4C000000;
    tintLeft = ttlTintColorTable[style][0] | 0x4C000000;
    tintRows = height / 2;
    if (tintRows > 0)
        goto drawTintRows;

drawEdges:
    edgeLayer = layer - 1;
    if (mode == 0) {
        s16 left = x;
        s16 right = left + width;
        s16 top = (s16)y - 1;
        s16 bottom;
        u32 alpha = (u32)((opacity * 255) / 100) << 24;
        u32 leftColor = alpha | ttlLogoPosTable[style][0];
        u32 rightColor = alpha | ttlLogoPosTable[style][1];

        menuLineRec[0].color = leftColor;
        menuLineRec[0].x = left;
        menuLineRec[0].y = top;
        menuLineRec[0].z = 0;
        menuLineRec[1].color = rightColor;
        menuLineRec[1].x = right;
        menuLineRec[1].y = top;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(edgeLayer, menuLineRec);

        bottom = (s16)y + height;
        menuLineRec[0].x = left;
        menuLineRec[0].y = bottom;
        menuLineRec[1].y = bottom;
        menuLineRec[0].color = leftColor;
        menuLineRec[0].z = 0;
        menuLineRec[1].color = rightColor;
        menuLineRec[1].x = right;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(edgeLayer, menuLineRec);

        menuLineRec[1].color = leftColor;
        menuLineRec[1].x = left - 1;
        menuLineRec[0].x = left - 1;
        menuLineRec[0].y = top;
        menuLineRec[0].z = 0;
        menuLineRec[1].y = bottom + 1;
        menuLineRec[1].z = 0;
        menuLineRec[0].color = leftColor;
        drawCmdCreateLineG2(edgeLayer, menuLineRec);

        menuLineRec[0].color = rightColor;
        menuLineRec[0].y = top;
        menuLineRec[1].color = rightColor;
        menuLineRec[1].x = right;
        menuLineRec[1].y = bottom + 1;
        menuLineRec[0].x = right;
        menuLineRec[0].z = 0;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(edgeLayer, menuLineRec);
        edgeLayer = layer - 2;
    } else if (style == 2) {
        s16 left = x;
        s16 right = left + width;
        s16 top = (s16)y - 1;
        s16 bottom;
        u32 alpha = (u32)((opacity * 255) / 100) << 24;
        u32 leftColor = alpha | ttlLogoPosTable[2][0];
        u32 rightColor = alpha | ttlLogoPosTable[2][1];

        menuLineRec[0].color = leftColor;
        menuLineRec[1].x = right;
        menuLineRec[0].x = left;
        menuLineRec[0].y = top;
        menuLineRec[0].z = 0;
        menuLineRec[1].color = rightColor;
        menuLineRec[1].y = top;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(edgeLayer, menuLineRec);

        bottom = (s16)y + height;
        menuLineRec[0].color = leftColor;
        menuLineRec[1].x = right;
        menuLineRec[1].y = bottom - 2;
        menuLineRec[0].x = left;
        menuLineRec[0].y = bottom - 2;
        menuLineRec[0].z = 0;
        menuLineRec[1].color = rightColor;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(edgeLayer, menuLineRec);

        menuLineRec[1].color = leftColor;
        menuLineRec[1].x = left;
        menuLineRec[0].x = left;
        menuLineRec[0].y = top;
        menuLineRec[0].z = 0;
        menuLineRec[1].y = bottom - 1;
        menuLineRec[1].z = 0;
        menuLineRec[0].color = leftColor;
        drawCmdCreateLineG2(edgeLayer, menuLineRec);

        menuLineRec[0].color = rightColor;
        menuLineRec[0].y = top;
        menuLineRec[1].color = rightColor;
        menuLineRec[1].x = right - 1;
        menuLineRec[1].y = bottom - 1;
        menuLineRec[0].x = right - 1;
        menuLineRec[0].z = 0;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(edgeLayer, menuLineRec);
        edgeLayer = layer - 2;
    }

    if (text != NULL) {
        u32 alpha = (u32)((opacity * 255) / 100) << 24;
        if (mode != 0) {
            u32 color = alpha | ttlColorTable[style];
            if (height != 1800) {
                fontDrawIconStr(text, x + textX, y + textY - 2, 14, 14,
                                edgeLayer, color, -1, 255, 100, (height * 100) / 18);
            } else {
                fontDrawStr(text, x + textX, y + textY - 2, 14, 14,
                            edgeLayer, color, -1, 24);
            }
        } else {
            fontDrawStr(text, x + textX, y + textY, 14, 14,
                        edgeLayer--, alpha | ttlLogoColors[style], -1, 255);
        }
    }

    if (style == 2 && win->pressAnimOn != 0) {
        u32 color = ((u32)((win->pressAnim * 255) / 100) << 24) | 0x27E072;
        s16 left = x;
        s16 right = left + width;
        s16 top = y;
        s16 bottom = top + height;
        quad[3].color = color;
        quad[2].y = bottom;
        quad[3].x = right;
        quad[3].y = top;
        quad[0].color = color;
        quad[1].color = color;
        quad[2].color = color;
        quad[0].x = left;
        quad[0].y = bottom;
        quad[0].z = 0;
        quad[1].x = left;
        quad[1].y = top;
        quad[1].z = 0;
        quad[2].x = right;
        quad[2].z = 0;
        quad[3].z = 0;
        drawCmdAllocLayer(edgeLayer--, quad);
    }
    return edgeLayer;

drawTintRows:
    {
        s32 i = 0;
        s16 left = x;
        s16 right = left + width;
        u16 lineY = y - 1;
        do {
            menuLineRec[0].color = tintLeft;
            i++;
            menuLineRec[1].y = lineY;
            menuLineRec[0].x = left;
            menuLineRec[0].y = lineY;
            menuLineRec[0].z = 0;
            menuLineRec[1].color = tintRight;
            menuLineRec[1].x = right;
            menuLineRec[1].z = 0;
            drawCmdCreateLineG2(layer, menuLineRec);
            lineY += 2;
        } while (i != tintRows);
        goto drawEdges;
    }
}
#else
INCLUDE_DATA(ttlLogoColors);

INCLUDE_ASM(ttlDrawLogo);
#endif

INCLUDE_ASM(ttlDrawLogoArg1);
INCLUDE_ASM(ttlDrawLogoArg0);

#ifdef NON_MATCHING
/* branch layout, scheduling and register allocation (648 words differ, 633/652 words) */
s32 btlCmdMenuDrawItemPanel(menuWin_t *win, s32 style, u32 layer, s32 x, s32 y,
                           s32 width, s32 height, char *text, s32 textX, s32 textY,
                           s32 opacity, s32 blinkStyle)
{
    GuVertexCV16 capLeft[4];
    GuVertexCV16 capPlain[4];
    GuVertexCV16 capRight[4];
    GuVertexCV16 quad[4];
    GuVertexCV16 capSelected[4];
    u32 textAlpha;
    u32 fill;
    u32 overlay;
    u32 edge;
    u32 textLayer;
    u32 overlayLayer;
    s32 selected;
    s16 left;
    s16 top;
    s16 capX;

    if (style != 2 && style != 4) {
        s32 fillPct = opacity * 191 / 100;
        s32 scaled = opacity * 255;
        if (style == 3) {
            fillPct = scaled / 100;
        }
        fill = ((u32)fillPct << 24) | btlCmdMenuDrawItemPanelBufB[style][0];
        textAlpha = (u32)(scaled / 100) << 24;
    } else {
        s32 blink;
        textAlpha = (u32)(opacity * 255 / 100) << 24;
        fill = textAlpha | btlCmdMenuDrawItemPanelBufB[1][0];
        if (blinkStyle != 0) {
            blink = opacity * (((win->blink * 50 / 80) * 255) / 100) / 100;
        } else {
            blink = opacity * ((win->blink * 255 + 5100) / 100) / 100;
        }
        if (style == 2) {
            if (win->pressAnimOn != 0) {
                blink = win->pressAnim * 255 / 100;
            }
        }
        overlay = ((u32)blink << 24) | btlCmdMenuDrawItemPanelBufB[style][1];
    }
    selected = (style == 2) | (style == 4);
    edge = (btlPanelFillColors[style * 2] & 0xFFFFFF) | textAlpha;

    if (selected) {
        memcpy(capSelected, btlCmdMenuDrawItemPanelInitH, sizeof(capSelected));
        top = y;
        textLayer = layer - 2;
        left = x;
        overlayLayer = layer - 3;
        capSelected[1].y += top;
        capSelected[2].x += left;
        capSelected[2].y += top;
        capSelected[0].x += left;
        capSelected[0].y += top;
        capSelected[1].x += left;
        capSelected[3].x += left;
        capSelected[3].y += top;
        capSelected[0].color = fill;
        capSelected[1].color = fill;
        capSelected[2].color = fill;
        capSelected[3].color = fill;
        drawCmdCreatePolyG4(textLayer, capSelected);
        capSelected[0].color = overlay;
        capSelected[1].color = overlay;
        capSelected[2].color = overlay;
        capSelected[3].color = overlay;
        drawCmdAllocLayer(overlayLayer, capSelected);

        memcpy(capLeft, btlCmdMenuDrawItemPanelInitG, sizeof(capLeft));
        capLeft[3].x += left;
        capLeft[0].x += left;
        capLeft[0].y += top;
        capLeft[1].x += left;
        capLeft[1].y += top;
        capLeft[2].x += left;
        capLeft[2].y += top;
        capLeft[3].y += top;
        capLeft[0].color = fill;
        capLeft[1].color = fill;
        capLeft[2].color = fill;
        capLeft[3].color = fill;
        drawCmdCreatePolyG4(textLayer, capLeft);
        capLeft[0].color = overlay;
        capLeft[1].color = overlay;
        capLeft[2].color = overlay;
        capLeft[3].color = overlay;
        drawCmdAllocLayer(overlayLayer, capLeft);
    } else {
        memcpy(capPlain, btlCmdMenuDrawItemPanelInitF, sizeof(capPlain));
        top = y;
        left = x;
        capPlain[0].x += left;
        textLayer = layer - 2;
        capPlain[0].y += top;
        capPlain[1].x += left;
        capPlain[1].y += top;
        capPlain[2].x += left;
        capPlain[2].y += top;
        capPlain[3].x += left;
        capPlain[3].y += top;
        capPlain[0].color = fill;
        capPlain[1].color = fill;
        capPlain[2].color = fill;
        capPlain[3].color = fill;
        drawCmdCreatePolyG4(layer, capPlain);
    }

    memcpy(capRight, btlCmdMenuDrawItemPanelInitE, sizeof(capRight));
    capX = width + left;
    capRight[0].x = capX + capRight[0].x - 8;
    capRight[0].y += top;
    capRight[1].x = capX + capRight[1].x - 8;
    capRight[1].y += top;
    capRight[2].x = capX + capRight[2].x - 8;
    capRight[2].y += top;
    capRight[3].x = capX + capRight[3].x - 8;
    capRight[3].y += top;
    capRight[0].color = fill;
    capRight[1].color = fill;
    capRight[2].color = fill;
    capRight[3].color = fill;
    drawCmdCreatePolyG4(layer, capRight);

    if (!selected) {
        s16 x0 = left + 8;
        s16 x1 = width - 16 + x0;
        s16 bottom = height + top;
        quad[3].color = fill;
        quad[2].y = bottom;
        quad[3].x = x1;
        quad[3].y = top;
        quad[0].color = fill;
        quad[1].color = fill;
        quad[2].color = fill;
        quad[0].x = x0;
        quad[0].y = bottom;
        quad[0].z = 0;
        quad[1].x = x0;
        quad[1].y = top;
        quad[1].z = 0;
        quad[2].x = x1;
        quad[2].z = 0;
        quad[3].z = 0;
        drawCmdCreatePolyG4(layer, quad);
    } else {
        s16 x0;
        s16 x1;
        s16 bottom;
        s16 lowerEdge;
        s16 edgeLeft;
        s16 edgeRight;
        s16 badgeX;
        s16 badgeY;
        s16 badgeInnerL;
        s16 badgeInnerR;
        s16 badgeRight;
        s16 badgeMiddle;
        s16 badgeBottom;

        overlayLayer = layer - 3;
        x0 = left + 8;
        capRight[0].color = overlay;
        capRight[1].color = overlay;
        x1 = width - 16 + x0;
        capRight[2].color = overlay;
        capRight[3].color = overlay;
        drawCmdAllocLayer(overlayLayer, capRight);
        menuLineRec[1].y = capRight[0].y + 1;
        menuLineRec[0].x = capRight[1].x;
        menuLineRec[0].color = edge;
        menuLineRec[0].y = capRight[1].y;
        menuLineRec[1].x = capRight[0].x;
        menuLineRec[0].z = 0;
        menuLineRec[1].color = edge;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(textLayer, menuLineRec);
        menuLineRec[0].x = capRight[3].x;
        menuLineRec[0].y = capRight[3].y;
        menuLineRec[1].x = capRight[2].x;
        menuLineRec[0].color = edge;
        menuLineRec[1].y = capRight[2].y - 1;
        menuLineRec[1].color = edge;
        menuLineRec[0].z = 0;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(textLayer, menuLineRec);

        quad[3].color = fill;
        bottom = top + height;
        quad[1].y = top;
        lowerEdge = top + height - 1;
        quad[3].y = top;
        quad[0].color = fill;
        quad[1].color = fill;
        quad[2].color = fill;
        quad[0].x = x0;
        quad[0].y = bottom;
        quad[1].x = x0;
        quad[2].x = x1;
        quad[2].y = bottom;
        quad[3].x = x1;
        quad[0].z = 0;
        quad[1].z = 0;
        quad[2].z = 0;
        quad[3].z = 0;
        drawCmdCreatePolyG4(layer, quad);

        quad[1].x = x0;
        quad[1].y = top;
        quad[3].y = top;
        quad[2].y = bottom;
        quad[3].x = x1;
        quad[0].color = overlay;
        quad[1].color = overlay;
        quad[2].color = overlay;
        quad[3].color = overlay;
        quad[0].x = x0;
        edgeRight = capX - 7;
        quad[0].y = bottom;
        quad[2].x = x1;
        edgeLeft = left - 5;
        quad[0].z = 0;
        quad[1].z = 0;
        quad[2].z = 0;
        quad[3].z = 0;
        drawCmdAllocLayer(overlayLayer, quad);
        menuLineRec[0].color = edge;
        menuLineRec[1].y = top;
        menuLineRec[0].x = edgeLeft;
        menuLineRec[0].y = top;
        menuLineRec[1].x = edgeRight;
        menuLineRec[0].z = 0;
        menuLineRec[1].color = edge;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(textLayer, menuLineRec);
        menuLineRec[0].color = edge;
        menuLineRec[0].x = edgeLeft;
        menuLineRec[1].color = edge;
        menuLineRec[1].x = edgeRight;
        menuLineRec[1].y = lowerEdge;
        menuLineRec[0].y = lowerEdge;
        menuLineRec[0].z = 0;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(textLayer, menuLineRec);

        badgeX = x - 30;
        badgeY = y - 8;
        badgeInnerR = badgeX + 17;
        badgeInnerL = badgeX + 15;
        badgeMiddle = badgeY + 16;
        badgeRight = badgeX + 32;
        quad[0].y = badgeY;
        quad[1].y = badgeY;
        badgeBottom = badgeY + 32;
        quad[0].x = badgeInnerL;
        quad[0].z = 0;
        quad[0].color = overlay;
        quad[1].x = badgeInnerR;
        quad[1].z = 0;
        quad[1].color = overlay;
        quad[2].x = badgeX;
        quad[2].y = badgeMiddle;
        quad[2].z = 0;
        quad[2].color = overlay;
        quad[3].x = badgeRight;
        quad[3].y = badgeMiddle;
        quad[3].z = 0;
        quad[3].color = overlay;
        drawCmdAllocLayer(overlayLayer, quad);
        quad[0].x = badgeX;
        quad[1].x = badgeRight;
        quad[1].y = badgeMiddle;
        quad[2].x = badgeInnerL;
        quad[3].x = badgeInnerR;
        quad[3].y = badgeBottom;
        quad[3].color = overlay;
        quad[0].y = badgeMiddle;
        quad[0].z = 0;
        quad[0].color = overlay;
        quad[1].z = 0;
        quad[1].color = overlay;
        quad[2].y = badgeBottom;
        quad[2].z = 0;
        quad[2].color = overlay;
        quad[3].z = 0;
        drawCmdAllocLayer(overlayLayer, quad);
    }
    if (text != NULL) {
        return fontDrawMesStr(text, left + textX, top + textY, 14, 14, textLayer,
                              btlPanelTextColors[style] | textAlpha, -1, 255);
    }
    return 0;
}
#else
INCLUDE_DATA(btlCmdMenuDrawItemPanelInitE);
INCLUDE_DATA(btlCmdMenuDrawItemPanelInitF);
INCLUDE_DATA(btlCmdMenuDrawItemPanelInitG);
INCLUDE_DATA(btlCmdMenuDrawItemPanelInitH);

INCLUDE_ASM(btlCmdMenuDrawItemPanel);
#endif

INCLUDE_DATA(btlCmdMenuDrawItemPanelEndB);
INCLUDE_DATA(btlDrawChoicePanelInitB);

#ifdef NON_MATCHING
/* Different outline/overlay block layout, duplicated center draw, spills and instruction scheduling (574 vs 561 words) */
void btlDrawChoicePanel(menuWin_t *win, s32 style, u32 layer, s32 x, s32 y,
                        s32 width, s32 height, void *text, s32 textX, s32 textY,
                        s32 opacity, s32 blinkStyle, s32 eventText)
{
    GuVertexCV16 capLeft[4];
    GuVertexCV16 capRight[4];
    GuVertexCV16 quad[4];
    u32 textAlpha;
    u32 fill;
    u32 overlay;
    u32 edge;
    s32 selected;
    s16 left;
    s16 top;
    s16 capX;
    s16 panelWidth;
    s16 panelHeight;
    s16 x0;
    s16 x1;
    s16 bottom;
    s16 edgeRight;
    s16 lowerEdge;

    if (style != 2 && style != 4) {
        u32 fillAlpha = (u32)(opacity * 191 / 100) << 24;
        s32 scaled = opacity * 255;
        if (style == 3) {
            fillAlpha = (u32)(scaled / 100) << 24;
        }
        fill = fillAlpha | btlCmdMenuDrawItemPanelBufB[style][0];
        textAlpha = (u32)(scaled / 100) << 24;
    } else {
        s32 blink;
        textAlpha = (u32)(opacity * 255 / 100) << 24;
        fill = textAlpha | btlCmdMenuDrawItemPanelBufB[1][0];
        if (blinkStyle != 0) {
            blink = opacity * (((win->blink * 50 / 80) * 255) / 100) / 100;
        } else {
            blink = opacity * ((win->blink * 255 + 5100) / 100) / 100;
        }
        if (style == 2) {
            if (win->pressAnimOn != 0) {
                blink = win->pressAnim * 255 / 100;
            }
        }
        overlay = ((u32)blink << 24) | btlCmdMenuDrawItemPanelBufB[style][1];
    }
    edge = (btlPanelFillColors[style * 2] & 0xFFFFFF) | textAlpha;

    memcpy(capLeft, btlDrawChoicePanelInitB, sizeof(capLeft));
    left = x;
    top = y;
    capLeft[3].x += left;
    capLeft[0].x += left;
    capLeft[0].y += top;
    capLeft[1].x += left;
    capLeft[1].y += top;
    capLeft[2].x += left;
    capLeft[2].y += top;
    capLeft[3].y += top;
    capLeft[0].color = fill;
    capLeft[1].color = fill;
    capLeft[2].color = fill;
    capLeft[3].color = fill;
    drawCmdCreatePolyG4(layer, capLeft);

    selected = (style == 2) | (style == 4);
    if (selected || style == 3) {
        menuLineRec[0].x = capLeft[0].x;
        menuLineRec[1].x = capLeft[1].x;
        menuLineRec[1].y = capLeft[1].y;
        menuLineRec[0].color = edge;
        menuLineRec[0].y = capLeft[0].y + 1;
        menuLineRec[0].z = 0;
        menuLineRec[1].color = edge;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(layer, menuLineRec);
        menuLineRec[0].color = edge;
        menuLineRec[0].x = capLeft[2].x;
        menuLineRec[0].y = capLeft[2].y - 1;
        menuLineRec[1].x = capLeft[3].x;
        menuLineRec[1].y = capLeft[3].y;
        menuLineRec[0].z = 0;
        menuLineRec[1].color = edge;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(layer, menuLineRec);
        if (selected) {
            capLeft[0].color = overlay;
            capLeft[1].color = overlay;
            capLeft[2].color = overlay;
            capLeft[3].color = overlay;
            drawCmdAllocLayer(layer - 3, capLeft);
        }
    }

    memcpy(capRight, btlCmdMenuDrawItemPanelEndB, sizeof(capRight));
    panelWidth = width;
    capX = left + panelWidth;
    capRight[2].y += top;
    capRight[0].x = capX + capRight[0].x - 8;
    capRight[0].y += top;
    capRight[1].x = capX + capRight[1].x - 8;
    capRight[1].y += top;
    capRight[2].x = capX + capRight[2].x - 8;
    capRight[3].x = capX + capRight[3].x - 8;
    capRight[3].y += top;
    capRight[0].color = fill;
    capRight[1].color = fill;
    capRight[2].color = fill;
    capRight[3].color = fill;
    drawCmdCreatePolyG4(layer, capRight);

    if (selected || style == 3) {
        goto drawRightEdges;
    }
drawPlainCenter:
    {
        s16 x0 = left + 8;
        s16 x1 = panelWidth - 16 + x0;
        s16 bottom = height + top;
        quad[3].color = fill;
        quad[2].y = bottom;
        quad[3].x = x1;
        quad[3].y = top;
        quad[0].color = fill;
        quad[1].color = fill;
        quad[2].color = fill;
        quad[0].x = x0;
        quad[0].y = bottom;
        quad[0].z = 0;
        quad[1].x = x0;
        quad[1].y = top;
        quad[1].z = 0;
        quad[2].x = x1;
        quad[2].z = 0;
        quad[3].z = 0;
        drawCmdCreatePolyG4(layer, quad);
    }

drawText:
    if (text != NULL) {
        u32 textLayer = layer - 2;
        u32 color = btlPanelTextColors[style] | textAlpha;
        if (eventText != 0) {
            fontDrawEventStr(text, x + textX, y + textY, 13, 14, textLayer, color, 0x1103, 255);
        } else {
            fontDrawMesStr(text, left + textX, top + textY, 14, 14, textLayer, color, -1, 255);
        }
    }
    return;

drawRightEdges:
    {
        menuLineRec[0].x = capRight[1].x;
        menuLineRec[0].color = edge;
        menuLineRec[0].y = capRight[1].y;
        menuLineRec[1].x = capRight[0].x;
        menuLineRec[1].y = capRight[0].y + 1;
        menuLineRec[0].z = 0;
        menuLineRec[1].color = edge;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(layer, menuLineRec);
        menuLineRec[1].y = capRight[2].y - 1;
        menuLineRec[0].x = capRight[3].x;
        menuLineRec[0].color = edge;
        menuLineRec[0].y = capRight[3].y;
        menuLineRec[1].x = capRight[2].x;
        menuLineRec[0].z = 0;
        menuLineRec[1].color = edge;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(layer, menuLineRec);
        if (selected) {
            goto drawRightOverlay;
        }
        if (style != 3) {
            goto drawPlainCenter;
        }
    }

drawCenter:
    {
        x0 = left + 8;
        panelHeight = height;
        bottom = panelHeight + top;
        x1 = panelWidth - 16 + x0;
        quad[3].color = fill;
        quad[0].color = fill;
        quad[1].color = fill;
        quad[2].color = fill;
        quad[0].x = x0;
        quad[0].y = bottom;
        quad[0].z = 0;
        quad[1].x = x0;
        quad[1].y = top;
        quad[1].z = 0;
        quad[2].x = x1;
        quad[2].y = bottom;
        quad[2].z = 0;
        quad[3].x = x1;
        quad[3].y = top;
        quad[3].z = 0;
        drawCmdCreatePolyG4(layer, quad);
        if (selected) {
            goto drawCenterOverlay;
        }
    }

drawCenterEdges:
    {
        edgeRight = capX - 8;
        menuLineRec[0].color = edge;
        menuLineRec[1].y = top;
        menuLineRec[0].x = x0;
        menuLineRec[0].y = top;
        menuLineRec[0].z = 0;
        menuLineRec[1].color = edge;
        menuLineRec[1].x = edgeRight;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(layer, menuLineRec);
        lowerEdge = top + panelHeight - 1;
        menuLineRec[0].color = edge;
        menuLineRec[0].x = x0;
        menuLineRec[1].color = edge;
        menuLineRec[1].x = edgeRight;
        menuLineRec[1].y = lowerEdge;
        menuLineRec[0].y = lowerEdge;
        menuLineRec[0].z = 0;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(layer, menuLineRec);
    }
    goto drawText;

drawRightOverlay:
    capRight[0].color = overlay;
    capRight[1].color = overlay;
    capRight[2].color = overlay;
    capRight[3].color = overlay;
    drawCmdAllocLayer(layer - 3, capRight);
    goto drawCenter;

drawCenterOverlay:
    quad[3].color = overlay;
    quad[2].y = bottom;
    quad[3].x = x1;
    quad[0].color = overlay;
    quad[1].color = overlay;
    quad[2].color = overlay;
    quad[0].x = x0;
    quad[0].y = bottom;
    quad[0].z = 0;
    quad[1].x = x0;
    quad[1].y = top;
    quad[1].z = 0;
    quad[2].x = x1;
    quad[2].z = 0;
    quad[3].y = top;
    quad[3].z = 0;
    drawCmdAllocLayer(layer - 3, quad);
    goto drawCenterEdges;
}
#else
INCLUDE_ASM(btlDrawChoicePanel);
#endif

#ifdef NON_MATCHING
/* 173 of 178 words differ: retest */
s32 menuDrawHelpBar(s32 *a1, s32 a2, s32 a3, char *a4, s32 a5, s32 a6, s32 a7, u32 a8)
{
    s16 x0;
    s16 x1;
    s16 x2;
    s32 xBase;
    s32 yBase;
    s32 y;
    s32 i;
    s32 result;
    s32 u;
    s32 v;
    u32 c1;
    u32 c2;

    xBase = (s16)(menuBarMoves[0].x >> 16) + a2;
    x0 = xBase;
    x1 = x0 + 272;
    x2 = x0 + 480;
    yBase = (s16)(menuBarMoves[0].y >> 16) + a3;
    y = (u16)yBase;
    for (i = 0; i < 24; i++) {
        if (i & 1) {
            c1 = -16250251;
            c2 = -16579537;
        } else {
            c1 = -15000192;
            c2 = -16053197;
        }
        menuLineRec[0].color = c1;
        menuLineRec[1].color = c1;
        menuLineRec[0].x = x0;
        menuLineRec[0].y = y;
        menuLineRec[0].z = 0;
        menuLineRec[1].x = x1;
        menuLineRec[1].y = y;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(a8, menuLineRec);
        menuLineRec[0].color = c1;
        menuLineRec[1].y = y;
        menuLineRec[1].color = c2;
        menuLineRec[0].x = x1;
        menuLineRec[0].y = y;
        menuLineRec[0].z = 0;
        menuLineRec[1].x = x2;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(a8, menuLineRec);
        result = y + 1;
        y = (u16)(y + 1);
    }
    u = 0;
    v = 0;
    if (a1) {
        result = (s32)drawCmdCreateSprite(a1[0], a8, -1, a1[1], a1[2], a1[3], a1[4],
                                          xBase + a1[5] + (s16)(menuBarMoves[1].x >> 16),
                                          yBase + a1[6] + (s16)(menuBarMoves[1].y >> 16));
        u = a1[7];
        v = a1[8];
    }
    if (a4) {
        return fontDrawStr(a4, xBase + u + a5, yBase + v + a6 + 1, 14, 14, a8 - 1, 0xFFE6E6E6, -1, 255);
    }
    return result;
}
#else
INCLUDE_ASM(menuDrawHelpBar);
#endif

INCLUDE_ASM(mmpAnalyzeDrawBattleHelpDraw);

void menuDrawHelpBarArg24(s32 *a1, s32 a2, s32 a3, char *a4, s32 a5, s32 a6, s32 a7)
{
    menuDrawHelpBar(a1, a2, a3, a4, a5, a6, a7, 0x18);
}

INCLUDE_ASM(menuDrawHelpBarPlain);
INCLUDE_ASM(menuDrawStripedBox);

INCLUDE_DATA(menuBoxBgColor);
INCLUDE_DATA(menuDialogDrawBoxBgValueB);

#ifdef NON_MATCHING
/* 305 real diffs: recovered 160-byte frame and scanline loop; geometry spills and scheduling still differ */
u32 menuDialogDrawBoxBg(u32 index, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8)
{
    GuVertexCV16 v[4];
    s32 i;
    s32 level = (u16)a7;
    s32 highlight = (u8)(a7 >> 16);
    s32 type = a8;
    s32 step;
    s32 left;
    s32 top;
    s32 width;
    s32 height;
    s32 x1;
    s32 y1;
    u32 color;
    u32 colA;
    u32 colB;
    u32 lineColor;
    u32 alpha;

    if (type == 3) {
        menuDrawStripedBox(index, a2, a3, a4, a5, a6, 0);
        return menuBoxBgColor | 0xFF000000;
    }
    if (type == 4) {
        menuDrawStripedBox(index, a2, a3, a4, a5, a6, 1);
        return menuBoxBgColor | 0xFF000000;
    }
    color = (255 * a6 / 100) << 24;
    left = (s16)a2;
    top = (s16)a3;
    width = (s16)a4;
    x1 = (s16)(left + width);
    height = (s16)a5;
    y1 = (s16)(top + height);
    menuDialogSetBgQuad(v, left, top, x1, y1, color);
    drawCmdCreatePolyG4(index, v);
    alpha = (229 * a6 / 100) << 24;
    if (a5 > 0) {
        s32 *steps = ttlLogoStepTable[type];
        u16 y = top;
        i = 0;
        do {
            s32 scale;
            u32 red, green, blue;
            if (i & 1) {
                step = steps[1];
            } else {
                step = steps[0];
            }
            scale = (level < 81 ? level : 160 - level) + 20;
            red = (u8)step * scale;
            green = (u8)(step >> 8) * scale;
            blue = (u8)(step >> 16) * scale;
            menuLineRec[1].y = y;
            i++;
            menuLineRec[0].x = left;
            menuLineRec[0].y = y;
            menuLineRec[0].z = 0;
            menuLineRec[1].x = x1;
            menuLineRec[1].z = 0;
            color = alpha | ((red / 100) | ((green / 100) << 8) | ((blue / 100) << 16));
            menuLineRec[1].color = color;
            menuLineRec[0].color = color;
            drawCmdCreateLineG2(index, menuLineRec);
            ++y;
        } while (a5 != i);
    }
    x1 = (s16)(a2 + width);
    y1 = (s16)(a3 + height);
    colA = ttlLogoColorTable[a8][0] | 0xFF000000;
    colB = ttlLogoColorTable[a8][1] | 0xFF000000;
    menuLineRec[0].color = colA;
    menuLineRec[0].x = a2 - 1;
    menuLineRec[0].y = a3 - 1;
    menuLineRec[0].z = 0;
    menuLineRec[1].color = colB;
    menuLineRec[1].x = x1 + 1;
    menuLineRec[1].y = a3 - 1;
    menuLineRec[1].z = 0;
    drawCmdCreateLineG2(index, menuLineRec);
    menuLineRec[0].color = colA;
    menuLineRec[0].y = y1;
    menuLineRec[1].y = y1;
    menuLineRec[1].x = x1 + 1;
    menuLineRec[0].x = a2 - 1;
    menuLineRec[0].z = 0;
    menuLineRec[1].color = colB;
    menuLineRec[1].z = 0;
    drawCmdCreateLineG2(index, menuLineRec);
    menuLineRec[1].color = colA;
    menuLineRec[1].x = a2 - 1;
    menuLineRec[0].x = a2 - 1;
    menuLineRec[0].y = a3 - 1;
    menuLineRec[0].z = 0;
    menuLineRec[1].y = y1 + 1;
    menuLineRec[1].z = 0;
    menuLineRec[0].color = colA;
    drawCmdCreateLineG2(index, menuLineRec);
    menuLineRec[0].color = colB;
    menuLineRec[0].y = a3 - 1;
    menuLineRec[1].color = colB;
    menuLineRec[1].x = x1;
    menuLineRec[1].y = y1 + 1;
    menuLineRec[0].x = x1;
    menuLineRec[0].z = 0;
    menuLineRec[1].z = 0;
    drawCmdCreateLineG2(index, menuLineRec);
    if (highlight != 0) {
        u32 lineAlpha = (255 * highlight / 100) << 24;
        lineColor = lineAlpha | 0x27E072;
        if (type == 1) {
            lineColor = lineAlpha | 0xE0E0E0;
        }
        menuDialogSetBgQuad(v, left, top, (s16)(left + width), (s16)(top + height), lineColor);
        drawCmdAllocLayer(index, v);
    }
    return menuDialogDrawBoxBgValueB[0];
}
#else
INCLUDE_ASM(menuDialogDrawBoxBg);
#endif

#ifdef NON_MATCHING
/* 55 real positional diffs: striped-mode join, saved registers, and quad and line scheduling (152 vs 150 words). */
u32 menuDrawBoxBg(u32 layer, s32 x, s32 y, s32 width, s32 height, s32 opacity, s32 style)
{
    struct {
        GuVertexCV16 vertices[4];
        s32 height;
        u32 layer;
    } box;
    GuVertexCV16 *line;
    s32 h, w, left, top;
    s32 quadRight, right, bottom, borderTop, borderLeft, borderRight;
    GuVertexCV16 *quad = box.vertices;
    u32 colorA, colorB;
    const u32 *colors;

    box.layer = layer;
    switch (style) {
    case 3:
        menuDrawStripedBox(layer, x, y, width, height, opacity, 0);
        return menuBoxBgColor | 0xFF000000;
    case 4:
        menuDrawStripedBox(layer, x, y, width, height, opacity, 1);
        return menuBoxBgColor | 0xFF000000;
    }
    h = (s16)height;
    w = (s16)width;
    left = (s16)x;
    top = (s16)y;
    box.height = h;
    bottom = (s16)(top + h);
    quadRight = (s16)((u32)left + w);
    line = menuLineRec;
    quad[3].x = quadRight;
    right = (s16)(left + w);
    quad[0].color = 0xFF000000;
    borderTop = (s16)(top - 1);
    quad[1].color = 0xFF000000;
    quad[2].color = 0xFF000000;
    quad[3].color = 0xFF000000;
    quad[0].x = left;
    quad[1].x = left;
    borderLeft = (s16)(left - 1);
    quad[1].y = top;
    quad[2].x = quadRight;
    quad[2].y = bottom;
    quad[0].y = bottom;
    quad[3].y = top;
    quad[0].z = 0;
    quad[1].z = 0;
    quad[2].z = 0;
    quad[3].z = 0;
    drawCmdCreatePolyG4(box.layer, quad);

    colors = ttlLogoColorTable[style];
    colorA = colors[0] | 0xFF000000;
    colorB = colors[1] | 0xFF000000;
    borderRight = (s16)(right + 1);
    menuLineRec[0].color = colorA;
    line[0].x = borderLeft;
    line[0].y = borderTop;
    line[1].color = colorB;
    line[1].x = borderRight;
    line[1].y = borderTop;
    line[0].z = 0;
    line[1].z = 0;
    drawCmdCreateLineG2(box.layer, line);

    menuLineRec[0].color = colorA;
    top = (s16)(top + box.height);
    line[1].x = borderRight;
    line[0].x = borderLeft;
    line[0].y = top;
    line[1].color = colorB;
    line[1].y = top;
    top = (s16)(top + 1);
    line[0].z = 0;
    line[1].z = 0;
    drawCmdCreateLineG2(box.layer, line);

    menuLineRec[0].color = colorA;
    line[0].x = borderLeft;
    line[1].x = borderLeft;
    line[0].y = borderTop;
    line[1].y = top;
    line[0].z = 0;
    line[1].z = 0;
    line[1].color = colorA;
    drawCmdCreateLineG2(box.layer, line);

    menuLineRec[0].color = colorB;
    line[0].y = borderTop;
    line[1].color = colorB;
    line[0].x = right;
    line[1].y = top;
    line[1].x = right;
    line[0].z = 0;
    line[1].z = 0;
    drawCmdCreateLineG2(box.layer, line);
    return menuDialogDrawBoxBgValueB[0];
}
#else
INCLUDE_ASM(menuDrawBoxBg);
#endif

u32 menuDrawPanelBg(u32 index, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 index2)
{
    if (a6 >= 0) {
        return menuDialogDrawBoxBg(index, a2, a3, a4, a5, 100, a6, index2);
    }
    return menuDrawBoxBg(index, a2, a3, a4, a5, 100, index2);
}

#ifdef NON_MATCHING
/* 180 of 214 words differ: nonmatch: structured C, 180 words off; retail has shared labels (func_08875BD4 tail return, goto LABEL_5 shape), pass 2 try goto-ish layout */
drawCmd_t *menuDialogDraw(u32 a1)
{
    GuVertexCV16 vtx[4];
    u32 color;
    s32 anim;
    s32 old;
    s32 step;
    s32 busy;
    s16 y;

    if (menuDialogState == 0) {
        return (drawCmd_t *)(&btlScratchBuf + 5064);
    }
    color = ((menuDialogTimer << 6) / 10) << 24;
    if (menuDialogState != 1) {
        if (menuDialogState != 2) {
            menuDialogNoDim = 0;
        } else {
            menuDialogDrawBox(a1, menuDialogTimer, 10, menuDialogText, menuDialogText2, 0, 0, 1, 0, 1, 14, 14, 1);
            y = menuDialogSelect ? 154 : 135;
            if (menuDialogPressAnim >= 0) {
                menuDialogDrawBoxBg(a1 - 1, 210, y, 60, 19, 100, menuDialogPressAnim, 2);
            } else {
                menuDrawBoxBg(a1 - 1, 210, y, 60, 19, 100, 2);
            }
            if (menuDialogPressCount) {
                if (menuDialogPressCount >= 5) {
                    busy = 1;
                    if (menuDialogPressCount >= 10) {
                        busy = 0;
                        if (menuDialogPressCount < 15) {
                            menuDialogPressAnim = (u16)menuDialogPressAnim | ((-10 * menuDialogPressCount + 140) << 16);
                            busy = 1;
                        }
                    }
                } else {
                    busy = 1;
                    menuDialogPressAnim = (u16)menuDialogPressAnim | ((10 * menuDialogPressCount + 10) << 16);
                }
                menuDialogPressCount++;
                if (!busy) {
                    menuDialogPressAnim = 0;
                    menuDialogPressCount = 0;
                }
            } else {
                old = (u16)menuDialogPressAnim;
                if (((menuDialogPressAnim >> 16) & 0xFF) == 0) {
                    step = 2;
                    if (sysGetFrameInterval() == 0) {
                        step = 1;
                    }
                    anim = old + 4 * step;
                    if (old >= 80) {
                        anim = 0;
                        if (old < 160) {
                            anim = old + 2 * step;
                        }
                    }
                    menuDialogPressAnim = anim | (menuDialogPressAnim & 0xFFFF0000);
                }
            }
        }
    } else {
        menuDialogDrawBox(a1, menuDialogTimer, 10, menuDialogText, menuDialogText2, 0, 0, 1, 0, 1, 14, 14, 1);
    }
    if (menuDialogNoDim) {
        return (drawCmd_t *)(&btlScratchBuf + 5064);
    }
    vtx[0].color = color;
    vtx[1].color = color;
    vtx[2].color = color;
    vtx[3].color = color;
    if (menuDialogDimFull) {
        y = 272;
        vtx[1].y = 0;
        vtx[3].y = 0;
    } else {
        y = 298;
        vtx[1].y = 26;
        vtx[3].y = 26;
    }
    vtx[0].x = 0;
    vtx[0].y = y;
    vtx[0].z = 0;
    vtx[1].x = 0;
    vtx[1].z = 0;
    vtx[2].x = 480;
    vtx[2].y = y;
    vtx[2].z = 0;
    vtx[3].x = 480;
    vtx[3].z = 0;
    return drawCmdCreatePolyG4(a1 + 2, vtx);
}
#else
INCLUDE_ASM(menuDialogDraw);
#endif

INCLUDE_ASM(menuDrawFadeBox);
INCLUDE_ASM(qstPhaseListDrawBar);

INCLUDE_DATA(evtSelectDrawBoxBufB);
INCLUDE_DATA(ttlLogoColorTable);
INCLUDE_DATA(D_08C48294);
INCLUDE_DATA(ttlLogoStepTable);
INCLUDE_DATA(qstPhaseListTable);
INCLUDE_DATA(ttlLogoFadeColorTable);
INCLUDE_DATA(ttlLogoPosTable);
INCLUDE_DATA(btlLabelFrameXY);
INCLUDE_DATA(drawButtonPromptTable);

#ifdef NON_MATCHING
/* 455 of 458 words differ: nonmatch 456: compiles against current header; 422 vs 458 words, structure far off */
s32 evtSelectDrawBox(u32 a1, s16 a2, s16 a3, s16 a4, s32 a5, s32 a6, s32 a7, s32 a8)
{
    GuVertexCV16 poly[4];
    u32 phase;
    s32 alpha;
    s32 right;
    s32 bottom;
    s32 lineAlpha;
    s32 i;
    s32 y;
    s32 base;
    u32 scale;
    u32 hi;
    u32 lo;
    s32 mid;
    s32 hiColor;
    s32 loColor;
    s32 boxAlpha;
    s32 shade;
    s32 extra;

    phase = (u16)a7;
    extra = (a7 >> 16) & 0xFF;
    if (a8 == 2) {
        alpha = 255 * a6 / 100;
        poly[0].color = alpha << 24;
        poly[1].color = alpha << 24;
        poly[2].color = alpha << 24;
        poly[3].color = alpha << 24;
        poly[0].x = a2;
        poly[0].y = a3 + a5;
        poly[0].z = 0;
        poly[1].x = a2;
        poly[1].y = a3;
        poly[1].z = 0;
        poly[2].x = a2 + a4;
        poly[2].y = a3 + a5;
        poly[2].z = 0;
        poly[3].x = a2 + a4;
        poly[3].y = a3;
        poly[3].z = 0;
        drawCmdCreatePolyG4(a1, poly);
        right = (s16)(a2 + a4);
        lineAlpha = (229 * a6 / 100) << 24;
        y = a3;
        for (i = 0; i < a5; i++) {
            if (i & 1) {
                base = ttlLogoStepTable[2][1];
            } else {
                base = ttlLogoStepTable[2][0];
            }
            if (a6 < 100) {
                shade = phase;
                if (phase >= 101) {
                    shade = 200 - phase;
                }
            } else {
                shade = phase;
                if (phase >= 81) {
                    shade = 160 - phase;
                }
                shade += 20;
            }
            menuLineRec[1].color = lineAlpha | ((base & 0xFF) * shade / 100) |
                                   ((((base >> 8) & 0xFF) * shade / 100) << 8) |
                                   ((((base >> 16) & 0xFF) * shade / 100) << 16);
            menuLineRec[0].color = menuLineRec[1].color;
            menuLineRec[0].x = a2;
            menuLineRec[0].y = y;
            menuLineRec[0].z = 0;
            menuLineRec[1].x = right;
            menuLineRec[1].y = y;
            menuLineRec[1].z = 0;
            drawCmdCreateLineG2(a1 - 1, menuLineRec);
            y++;
        }
        hiColor = (alpha << 24) | ttlLogoColorTable[2][0];
        loColor = (alpha << 24) | ttlLogoColorTable[2][1];
        menuLineRec[0].color = hiColor;
        menuLineRec[0].x = a2;
        menuLineRec[0].y = a3 - 1;
        menuLineRec[0].z = 0;
        menuLineRec[1].color = loColor;
        menuLineRec[1].x = right;
        menuLineRec[1].y = a3 - 1;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(a1 - 2, menuLineRec);
        menuLineRec[0].color = hiColor;
        menuLineRec[0].x = a2;
        menuLineRec[0].y = a3 + a5;
        menuLineRec[0].z = 0;
        menuLineRec[1].color = loColor;
        menuLineRec[1].x = right;
        menuLineRec[1].y = a3 + a5;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(a1 - 2, menuLineRec);
        menuLineRec[0].color = hiColor;
        menuLineRec[0].x = a2;
        menuLineRec[0].y = a3 - 1;
        menuLineRec[0].z = 0;
        menuLineRec[1].color = hiColor;
        menuLineRec[1].x = a2;
        menuLineRec[1].y = a3 + a5 + 1;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(a1 - 2, menuLineRec);
        menuLineRec[0].color = loColor;
        menuLineRec[0].x = right - 1;
        menuLineRec[0].y = a3 - 1;
        menuLineRec[0].z = 0;
        menuLineRec[1].color = loColor;
        menuLineRec[1].x = right - 1;
        menuLineRec[1].y = a3 + a5 + 1;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(a1 - 2, menuLineRec);
        if (extra) {
            poly[0].color = ((255 * extra / 100) << 24) | 0x27E072;
            poly[1].color = poly[0].color;
            poly[2].color = poly[0].color;
            poly[3].color = poly[0].color;
            poly[0].x = a2;
            poly[0].y = a3 + a5;
            poly[0].z = 0;
            poly[1].x = a2;
            poly[1].y = a3;
            poly[1].z = 0;
            poly[2].x = a2 + a4;
            poly[2].y = a3 + a5;
            poly[2].z = 0;
            poly[3].x = a2 + a4;
            poly[3].y = a3;
            poly[3].z = 0;
            drawCmdAllocLayer(a1 - 2, poly);
        }
        return menuDialogDrawBoxBgValueB[0];
    }
    if (a8 != 1) {
        return menuDialogDrawBoxBgValueB[0];
    }
    right = (s16)(a2 + a4);
    boxAlpha = (229 * a6 / 100) << 24;
    for (i = 0; i < a5; i++) {
        menuLineRec[0].color = boxAlpha | ((i & 1) ? 0xF0FCB : 0xD0DAA);
        menuLineRec[0].x = a2;
        menuLineRec[0].y = a3 + i;
        menuLineRec[0].z = 0;
        menuLineRec[1].color = boxAlpha | 1;
        menuLineRec[1].x = right;
        menuLineRec[1].y = a3 + i;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(a1 - 1, menuLineRec);
    }
    alpha = (((a6 << 8) - a6) / 100) << 24;
    loColor = alpha | evtSelectDrawBoxBufB[3];
    hiColor = alpha | evtSelectDrawBoxBufB[2];
    menuLineRec[0].color = hiColor;
    menuLineRec[0].x = a2;
    menuLineRec[0].y = a3 - 1;
    menuLineRec[0].z = 0;
    menuLineRec[1].color = loColor;
    menuLineRec[1].x = right;
    menuLineRec[1].y = a3 - 1;
    menuLineRec[1].z = 0;
    drawCmdCreateLineG2(a1 - 1, menuLineRec);
    menuLineRec[0].color = hiColor;
    menuLineRec[0].x = a2;
    menuLineRec[0].y = a3 + a5;
    menuLineRec[0].z = 0;
    menuLineRec[1].color = loColor;
    menuLineRec[1].x = right;
    menuLineRec[1].y = a3 + a5;
    menuLineRec[1].z = 0;
    drawCmdCreateLineG2(a1 - 1, menuLineRec);
    menuLineRec[0].color = hiColor;
    menuLineRec[0].x = a2;
    menuLineRec[0].y = a3 - 1;
    menuLineRec[0].z = 0;
    menuLineRec[1].color = hiColor;
    menuLineRec[1].x = a2;
    menuLineRec[1].y = a3 + a5 + 1;
    menuLineRec[1].z = 0;
    drawCmdCreateLineG2(a1 - 1, menuLineRec);
    menuLineRec[0].color = loColor;
    menuLineRec[0].x = right - 1;
    menuLineRec[0].y = a3 - 1;
    menuLineRec[0].z = 0;
    menuLineRec[1].color = loColor;
    menuLineRec[1].x = right - 1;
    menuLineRec[1].y = a3 + a5 + 1;
    menuLineRec[1].z = 0;
    drawCmdCreateLineG2(a1 - 1, menuLineRec);
    return menuDialogDrawBoxBgValueB[0];
}
#else
INCLUDE_ASM(evtSelectDrawBox);
#endif

#ifdef NON_MATCHING
/* 133 of 153 words differ: retail reads the rows through separate symbols D_08E58D50 (= evtSelectBuf+0x80, s16 high halves of x/y/alpha) and evtSelectTexts, so the symbols differ from fldLocation+off; layout h picked with movn in retail, spilled with movz in ours; first draft, no tuning */
s32 evtSelectDrawList(s32 a1)
{
    s16 h = 346;
    s32 result;
    s32 i;
    s16 x;
    s16 y;
    s32 alpha;
    s32 sprite;
    s32 step;
    u32 color;

    if (fldLocation.evtSelectLayout != 1) {
        h = 192;
    }
    result = 1;
    if (fldLocation.evtSelectActive == 1) {
        result = fldLocation.evtSelectOn;
        if (fldLocation.evtSelectOn == fldLocation.evtSelectActive) {
            result = fldLocation.evtSelectCount;
            if (fldLocation.evtSelectCount > 0) {
                for (i = 0; ; i++) {
                    alpha = (s16)(fldLocation.evtSelectBuf.alpha[i] >> 16);
                    x = fldLocation.evtSelectBuf.x[i] >> 16;
                    y = fldLocation.evtSelectBuf.y[i] >> 16;
                    if (i == fldLocation.evtSelectCursor) {
                        color = ((alpha * 255 / 100) << 24) | 0x27E072;
                        sprite = (u16)fldLocation.evtSelectCursorSprite;
                        if (!((fldLocation.evtSelectCursorSprite >> 16) & 0xFF)) {
                            step = 2;
                            if (!sysGetFrameInterval()) {
                                step = 1;
                            }
                            if (sprite < 80) {
                                fldLocation.evtSelectCursorSprite = (sprite + 4 * step) | (fldLocation.evtSelectCursorSprite & 0xFFFF0000);
                            } else if (sprite < 160) {
                                fldLocation.evtSelectCursorSprite = (sprite + 2 * step) | (fldLocation.evtSelectCursorSprite & 0xFFFF0000);
                            } else {
                                fldLocation.evtSelectCursorSprite = fldLocation.evtSelectCursorSprite & 0xFFFF0000;
                            }
                        }
                        evtSelectDrawBox(a1 - 1, x, y, h, 16, alpha, fldLocation.evtSelectCursorSprite, 2);
                    } else {
                        color = ((alpha * 255 / 100) << 24) | 0xFFFFFF;
                        evtSelectDrawBox(a1 - 1, x, y, h, 16, alpha, 0, 1);
                    }
                    fontDrawMesStr((char *)fldLocation.evtSelectTexts[i], x + 8, y, 14, 14, a1 - 4, color, -1, 255);
                    result = i + 1 < fldLocation.evtSelectCount;
                    if (i + 1 >= fldLocation.evtSelectCount) {
                        break;
                    }
                }
            }
        }
    }
    return result;
}
#else
INCLUDE_ASM(evtSelectDrawList);
#endif

#ifdef NON_MATCHING
/* 186 of 186 words differ: correct C; stack frame 112 vs 96 and block order differ; menuMesBandWork[3]/[4] stand for menuMesBandCount/qstNpcFlag (header gap row); menuLineRec used as GuVertexCV16 array */
void menuMesBandUpdate(void)
{
    GuVertexCV16 v[4];
    s32 alpha;
    s32 i;
    s16 x0;
    s16 x1;
    s16 y;
    u32 colorEven;
    u32 colorOdd;

    if (menuMesBandWork[0] == 1) {
        if (menuMesBandWork[2] != 192) {
            menuMesBandWork[2] -= 16;
            if ((u32)menuMesBandWork[2] <= 192) {
                menuMesBandWork[2] = 192;
            }
        }
        menuMesBandWork[3] += 10;
        if (menuMesBandWork[3] >= 100) {
            menuMesBandWork[3] = 100;
            menuMesBandWork[0] = 2;
        }
    } else if (menuMesBandWork[0] == 3) {
        menuMesBandWork[3] -= 12;
        if (menuMesBandWork[3] <= 0) {
            menuMesBandWork[4] = 0;
            menuMesBandWork[1] = 0;
            menuMesBandWork[2] = 0;
            menuMesBandWork[3] = 0;
            menuMesBandWork[0] = 0;
            sysCallbackRemove((void (*)())menuMesBandUpdate);
            evtClearMesBandActive();
            return;
        }
    }
    if (menuMesBandWork[3]) {
        x0 = menuMesBandWork[1];
        x1 = menuMesBandWork[1] + 480;
        alpha = (u8)(229 * menuMesBandWork[3] / 100u) << 24;
        y = menuMesBandWork[2] + 4;
        v[0].color = alpha | 0x20143;
        v[0].x = x0;
        v[0].y = y;
        v[0].z = 0;
        v[1].color = alpha | 0x1D19B9;
        v[1].x = x0;
        v[1].y = menuMesBandWork[2];
        v[1].z = 0;
        v[2].color = alpha | 0x20143;
        v[2].x = x1;
        v[2].y = y;
        v[2].z = 0;
        v[3].color = alpha | 0x1D19B9;
        v[3].x = x1;
        v[3].y = menuMesBandWork[2];
        v[3].z = 0;
        drawCmdCreatePolyG4(0x1B, v);
        colorEven = alpha | 0x30303;
        colorOdd = alpha | 0x60525;
        for (i = 0; i != 76; i++, y++) {
            menuLineRec[0].color = (i & 1) ? colorOdd : colorEven;
            menuLineRec[0].x = x0;
            menuLineRec[0].y = y;
            menuLineRec[0].z = 0;
            menuLineRec[1].color = (i & 1) ? colorOdd : colorEven;
            menuLineRec[1].x = x1;
            menuLineRec[1].y = y;
            menuLineRec[1].z = 0;
            drawCmdCreateLineG2(0x1B, menuLineRec);
        }
    }
    if (menuMesBandWork[4]) {
        menuDrawWaitIcon(0x1B, 428, 260, 0xFF06074F, 0xFF1010D8);
    }
    evtSelectDrawList(27);
}
#else
INCLUDE_ASM(menuMesBandUpdate);
#endif

INCLUDE_DATA(lit_F56_08c11da0);
INCLUDE_DATA(lit_F32_08c11da4);
INCLUDE_DATA(lit_F40_08c11da8);
INCLUDE_DATA(lit_F16_08c11dac);

INCLUDE_ASM(menuDrawSkillListFrame);

void j_menuDrawSkillListFrame(u32 a1, s32 a2, s32 a3, s32 a4, s32 a5)
{
    menuDrawSkillListFrame(a1, a2, a3, a4, a5);
}

void menuDrawSkillListFrameArg100(u32 a1, s32 a2, s32 a3, s32 a4)
{
    menuDrawSkillListFrame(a1, a2, a3, a4, 100);
}

#ifdef NON_MATCHING
/* 23 aligned diffs: saved color and width registers, coordinate and edge vertex store scheduling */
void menuDrawShadedPanel(u32 layer, s16 x, s16 y, s16 width, s16 height, s32 opacity)
{
    GuVertexCV16 vertices[4];
    u8 alpha = (u32)(opacity * 229) / 100;
    u32 shade = (u32)alpha << 24;
    u32 border = shade | 0x1E1AB9;
    s16 top = y + 1;
    s16 left;
    s32 right, bottom;
    u32 heightInset, widthInset;

    menuDrawFrameLines(layer, x, y, width, height, border, 0);
    left = x + 1;
    heightInset = (u32)height - 1;
    widthInset = (u32)width - 4;
    bottom = (s16)(heightInset + top);
    right = (s16)(widthInset + left);
    x += width;
    y += height;
    vertices[0].color = shade;
    vertices[1].color = shade;
    vertices[2].color = shade;
    vertices[3].color = shade;
    vertices[0].x = left;
    vertices[0].y = bottom;
    vertices[0].z = 0;
    vertices[1].x = left;
    vertices[1].y = top;
    vertices[1].z = 0;
    vertices[2].x = right;
    vertices[2].y = bottom;
    vertices[2].z = 0;
    vertices[3].x = right;
    vertices[3].y = top;
    vertices[3].z = 0;
    drawCmdCreatePolyG4(layer, vertices);

    {
        s16 inner;
        s32 clipped = (s32)((u32)(x - 2) << 16) >> 16;
        right = (s16)(clipped + 2);
        inner = clipped;
        x -= 3;
        vertices[0].color = shade;
        vertices[1].color = shade;
        vertices[2].color = shade;
        vertices[3].color = shade;
        vertices[0].y = bottom;
        vertices[1].y = top;
        vertices[2].x = right;
        vertices[2].y = bottom;
        vertices[3].x = right;
        vertices[3].y = top;
        vertices[0].x = inner;
        vertices[0].z = 0;
        vertices[1].x = inner;
        vertices[1].z = 0;
        vertices[2].z = 0;
        vertices[3].z = 0;
        drawCmdCreatePolyG4(layer, vertices);
    }

    menuLineRec[0].color = border;
    menuLineRec[1].color = border;
    menuLineRec[0].x = x;
    menuLineRec[0].y = top;
    menuLineRec[0].z = 0;
    menuLineRec[1].x = x;
    menuLineRec[1].y = y;
    menuLineRec[1].z = 0;
    drawCmdCreateLineG2(layer, menuLineRec);
}
#else
INCLUDE_ASM(menuDrawShadedPanel);
#endif

INCLUDE_DATA(lit_F8_08c11db0);
INCLUDE_DATA(lit_F12_08c11db4);

INCLUDE_ASM(menuDrawDigits);
INCLUDE_DATA(lit_F8_08c11db8);
INCLUDE_DATA(lit_F12_08c11dbc);

INCLUDE_ASM(menuDrawDigitsColor);
INCLUDE_DATA(lit_F8_08c11dc0);
INCLUDE_DATA(lit_F12_08c11dc4);
INCLUDE_DATA(lit_F168_08c11dc8);

INCLUDE_ASM(menuDrawMoneyDigits);
INCLUDE_ASM(ttlQuestNetDrawDrawC);
INCLUDE_ASM(menuDrawMoneyWindowDraw);
INCLUDE_DATA(menuMoneyWindowTable);

INCLUDE_ASM(menuDrawMoneyWindow);

INCLUDE_DATA(lit_F16_08c11dcc);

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

    if (menuBgWork.menuMoneyShown == 0) {
        return;
    }
    alpha = D_08E63F96[22];
    y = D_08E63F96[2];
    x = D_08E63F96[0];
    shade = (alpha * 204 / 100) << 24;
    if (menuBgWork.menuSubPanelOn == 0) {
        y -= 17;
    }
    color = shade | 0x1010D8;
    top = menuBgWork.menuSubPanelOn ? y + 1 : y;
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
    if (menuBgWork.menuSubPanelOn == 0) {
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

INCLUDE_DATA(lit_F64_08c11dd0);
INCLUDE_DATA(lit_F16_08c11dd4);
INCLUDE_DATA(lit_F8_08c11dd8);
INCLUDE_DATA(lit_F12_08c11ddc);
INCLUDE_DATA(lit_F88_08c11de0);

#ifdef NON_MATCHING
/* 23 real diffs: panel coordinate spills and play-time clamp scheduling */
void menuDrawPlayTime(void)
{
    s16 alpha;
    s32 x;
    s32 y;
    u32 minutes;
    s32 left;
    s32 top;
    s32 color;
    s32 white;
    u32 time;
    u32 hours;
    const u8 *digit;
    s32 i;
    s32 started;
    s16 dx;
    f32 dy;

    if (menuBgWork.menuSubPanelOn == 0) {
        return;
    }
    alpha = menuSidePanelMoves[1].alpha >> 16;
    x = menuSidePanelMoves[1].x >> 16;
    left = (s16)x;
    y = menuSidePanelMoves[1].y >> 16;
    top = (s16)y;
    color = menuDrawPlayTimePanel(alpha * 204 / 100, top, left);
    white = ((u32)(alpha * 255 / 100) << 24) | 0xFFFFFF;
    drawCmdCreateSprite(50, 0x1B, white, 0.0f, 0.0f, 64.0f, 16.0f, x + 3, y + 1);
    time = sysPlayTime;
    hours = time / 216000;
    time -= hours * 216000;
    minutes = time / 3600;
    if (hours >= 1000) {
        minutes = 59;
        hours = 999;
    }
    digit = (const u8 *)sysSplitDigits(hours) + 2;
    dy = (s16)(y + 3);
    dx = x + 62;
    started = 0;
    i = 0;
    do {
        if (started || *digit != 0 || i == 2) {
            drawCmdCreateSprite(45, 0x1B, white, *digit * 8, 0.0f, 8.0f, 12.0f, dx, dy);
            started = 1;
        }
        i++;
        dx += 9;
        digit--;
    } while (i < 3);
    if ((u32)sysTaskFrameCount % 60 > 30) {
        drawCmdCreateSprite(45, 0x1B, white, 88.0f, 0.0f, 8.0f, 12.0f, (s16)(x + 89), (s16)(y + 2));
    }
    digit = (const u8 *)sysSplitDigits(minutes) + 1;
    dx = x + 99;
    i = 2;
    do {
        drawCmdCreateSprite(45, 0x1B, white, *digit * 8, 0.0f, 8.0f, 12.0f, dx, dy);
        i--;
        dx += 9;
        digit--;
    } while (i != 0);
    {
        s16 lineRight = x + 129;
        s16 lineBottom;

        menuLineRec[0].color = color;
        menuLineRec[0].x = left;
        menuLineRec[0].y = top;
        menuLineRec[1].y = top;
        menuLineRec[1].color = color;
        menuLineRec[1].x = lineRight;
        menuLineRec[0].z = 0;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(0x1B, menuLineRec);

        lineBottom = y + 17;
        menuLineRec[0].color = color;
        menuLineRec[1].color = color;
        menuLineRec[1].x = lineRight;
        menuLineRec[0].x = left;
        menuLineRec[0].y = lineBottom;
        menuLineRec[1].y = lineBottom;
        menuLineRec[0].z = 0;
        menuLineRec[1].z = 0;
        drawCmdCreateLineG2(0x1B, menuLineRec);
    }
}
#else
INCLUDE_ASM(menuDrawPlayTime);
#endif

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

INCLUDE_ASM(menuStripInit);
INCLUDE_DATA(lit_InitStripDraw_08c11de4);
INCLUDE_DATA(lit_InitStripDraw_08c11de8);

INCLUDE_ASM(menuStripDraw);
INCLUDE_ASM(menuMesPicUpdateUpdate);
INCLUDE_ASM(menuMesPicUpdateUpdateB);
INCLUDE_DATA(lit_F192_08c11dec);

INCLUDE_ASM(menuMesPicUpdate);
INCLUDE_ASM(cmpTopStartSidePanelsOut);
INCLUDE_ASM(menuMoneyWinStartClose);
INCLUDE_DATA(menuMoneyWinLayout);
INCLUDE_DATA(menuBgAlphaTable);
INCLUDE_DATA(menuBgCellAlpha);
INCLUDE_DATA(menuBgCellColors);
INCLUDE_DATA(btlPanelTextColors);
INCLUDE_DATA(btlPanelFillColors);
INCLUDE_DATA(btlCmdMenuDrawItemPanelBufB);
INCLUDE_DATA(D_08C48D68);
INCLUDE_DATA(ttlColorTable);
INCLUDE_DATA(ttlStepTable);
INCLUDE_DATA(ttlTintColorTable);
INCLUDE_DATA(ttlFlashColorTable);
INCLUDE_DATA(cmpTopHelpLabel);

INCLUDE_ASM(menuMoneyWinDraw);
INCLUDE_ASM(menuMoneyWinUpdate);

#ifdef NON_MATCHING
/* initial flag stores and quotient store scheduling (22 words differ) */
void menuMoneyWinOpen(s32 slot, s64 *inputTable)
{
    menuMove_t *move = menuBarMoves;
    s32 frames;
    s32 dx;
    s32 dy;
    s32 alphaStep;
    s32 stepX;
    s32 stepY;

    if (sysCallbackCheck(menuMoneyWinDraw)) {
        return;
    }
    menuMoneyWinState.slot = slot;
    menuMoneyWinState.inputTable = inputTable;
    menuMoneyWinState.phase = 0;
    menuMoneyWinState.counter = 0;
    move->y = -0x180000;
    move->state = 1;
    move->toX = 0;
    move->toY = 0;
    menuMoneyWinState.textDone = 0;
    move->wait = 0;
    menuMoneyWinState.state = move->state;
    move->x = 0;
    frames = 8;
    if (sysGetFrameInterval()) {
        frames = 4;
        move->wait /= 2;
    }
    move->value = 80;
    move->alphaTarget = 50;
    move->frames = frames;
    move->alpha = 0;
    dx = move->toX - move->x;
    dy = move->toY - move->y;
    alphaStep = (move->alphaTarget << 16) / move->frames;
    stepX = dx / frames;
    stepY = dy / frames;
    move->alphaStep = alphaStep;
    move->stepX = stepX;
    move->stepY = stepY;

    ++move;
    move->state = 1;
    move->x = 0;
    move->y = 0;
    move->toX = 0;
    move->toY = 0;
    move->wait = 0;
    frames = 8;
    if (sysGetFrameInterval()) {
        frames = 4;
        move->wait /= 2;
    }
    move->value = 80;
    move->alphaTarget = 50;
    move->frames = frames;
    move->alpha = 0;
    dx = move->toX - move->x;
    dy = move->toY - move->y;
    alphaStep = (move->alphaTarget << 16) / move->frames;
    stepX = dx / move->frames;
    stepY = dy / move->frames;
    move->alphaStep = alphaStep;
    move->stepX = stepX;
    move->stepY = stepY;
    sysCallbackAdd(menuMoneyWinDraw, 0);
}
#else
INCLUDE_ASM(menuMoneyWinOpen);
#endif

INCLUDE_ASM(shopStartBarMoves);
INCLUDE_ASM(cmpInitSidePanelMoves);
INCLUDE_ASM(mmpModeWinInitProc);
INCLUDE_ASM(menuMoneyWinStartMoveProc);
INCLUDE_ASM(menuMoneyWinStartMove);

#ifdef NON_MATCHING
/* 90 of 103 words differ: 90/103 words off: uses 3 saved regs vs target 2 (s0 base, s1 hi); local base pointer variant no better */
s32 menuStartBarMoveIn(void)
{
    s32 frames;

    menuBarMoves[0].y = -1572864;
    menuBarMoves[0].state = 1;
    menuBarMoves[0].x = 0;
    menuBarMoves[0].toX = 0;
    menuBarMoves[0].toY = 0;
    menuBarMoves[0].wait = 0;
    frames = 8;
    if (sysGetFrameInterval()) {
        frames = 4;
        menuBarMoves[0].wait /= 2;
    }
    menuBarMoves[0].value = 80;
    menuBarMoves[0].frames = frames;
    menuBarMoves[0].alphaTarget = 50;
    menuBarMoves[1].state = 1;
    menuBarMoves[0].alpha = 0;
    menuBarMoves[1].x = 0;
    menuBarMoves[1].y = 0;
    menuBarMoves[1].toX = 0;
    menuBarMoves[1].toY = 0;
    menuBarMoves[1].wait = 0;
    menuBarMoves[0].alphaStep = 3276800 / frames;
    menuBarMoves[0].stepX = (menuBarMoves[0].toX - menuBarMoves[0].x) / frames;
    menuBarMoves[0].stepY = (menuBarMoves[0].toY - menuBarMoves[0].y) / frames;
    frames = 8;
    if (sysGetFrameInterval()) {
        frames = 4;
        menuBarMoves[1].wait /= 2;
    }
    menuBarMoves[1].value = 80;
    menuBarMoves[1].alphaTarget = 50;
    menuBarMoves[1].frames = frames;
    menuBarMoves[1].alpha = 0;
    menuBarMoves[1].alphaStep = 3276800 / frames;
    menuBarMoves[1].stepX = (menuBarMoves[1].toX - menuBarMoves[1].x) / frames;
    menuBarMoves[1].stepY = (menuBarMoves[1].toY - menuBarMoves[1].y) / frames;
    return 80;
}
#else
INCLUDE_ASM(menuStartBarMoveIn);
#endif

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
