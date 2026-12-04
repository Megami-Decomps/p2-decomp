#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "camp/cmpPersona.h"
#include "camp/cmpTop.h"
#include "debug/dbgMenu.h"
#include "font/fontIconChar.h"
#include "font/fontStrWidth.h"
#include "lib/crt/crt0.h"
#include "menu/menuCommon.h"
#include "menu/menuPartyStatus.h"
#include "menu/mmpAnalyzeMember.h"
#include "movie/movPlayer.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"

INCLUDE_ASM(fontDrawStrChars);

void fontDrawStrDraw(char *a1, s16 a2, s16 a3, s16 a4, s16 a5, u32 a6, u32 a7, s16 a8, s32 a9)
{
    fontDrawStrChars(a1, a2, a3, a4, a5, a6, a7, a8, a9, 0, 1);
}

INCLUDE_ASM(fontDrawStrDrawB);

s32 fontDrawStr(char *a1, s16 a2, s16 a3, s16 a4, s16 a5, u32 a6, u32 a7, s16 a8, s32 a9)
{
    return fontDrawStrChars(a1, a2, a3, a4, a5, a6, a7, a8, a9, 0, 0);
}

#ifdef NON_MATCHING
/* 287 of 288 words differ: nonmatch 287/288 first draft (237 vs 288 words); return value unclear (draft returns last x / color result), loop shape like fontGetStrWidth; a4 unused */
s32 fontDrawStrCenter(char *a1, s16 a2, s16 a3, s32 a4, s16 a5, u32 a6, u32 a7, s16 a8, s32 a9)
{
    s32 result = fontGetStrWidth(a1, a8, a9);
    s16 startX = a2 - result / 2;
    s16 x = startX;
    s16 y = a3;
    s32 count;
    s16 c;
    drawCmdCreateSpriteRecWork_t rec;

    if (a9 <= 0) {
        return result;
    }
    c = (a1[0] << 8) + (u8)a1[1];
    if (a8 == c) {
        return result;
    }
    count = 0;
    for (;;) {
        if (c == -1048) {
            c = 1191;
        }
        if (c == -253) {
            y = y + a5;
            x = startX;
            count++;
        } else if (c == -252) {
            y = y + a5 / 2;
            x = startX;
            count++;
        } else if ((u16)(c + 192) < 0x22) {
            fontDrawIconChar(c, a6, x, y, a7, 0);
            x = x + 17;
            count++;
        } else if ((u16)(c + 224) < 0x17) {
            result = fontSetColorCode(c, &a7);
            count++;
        } else if ((u16)(c + 240) < 0xD) {
            u16 *name = sysGameWork.heroLastName;
            s16 n = (s16)((name[0] << 8) | (name[0] >> 8));

            fontDrawStrCharsUnread = 1;
            while (n != -1) {
                if (n != -253 && n != -252) {
                    if (n != -32448) {
                        rec.picture = (n / 256) + 13;
                        rec.u = (f32)(16 * (n & 0xF) + 1);
                        rec.v = (f32)(n & 0xF0);
                        rec.w = 14.0f;
                        rec.h = 16.0f;
                        rec.clut = a6;
                        drawCmdCreateSpriteRec(&rec, a7, (f32)x, (f32)y);
                    }
                    x = x + 14;
                }
                name++;
                n = (s16)((name[0] << 8) | (name[0] >> 8));
            }
            count++;
        } else {
            if (c != -32448) {
                rec.picture = (c / 256) + 13;
                rec.u = (f32)(16 * (c & 0xF) + 1);
                rec.v = (f32)(c & 0xF0);
                rec.w = 14.0f;
                rec.h = 16.0f;
                rec.clut = a6;
                drawCmdCreateSpriteRec(&rec, a7, (f32)x, (f32)y);
            }
            result = x + 14;
            x = x + 14;
            count++;
        }
        if (count == a9) {
            return result;
        }
        a1 += 2;
        c = (a1[0] << 8) + (u8)a1[1];
        if (a8 == c) {
            return result;
        }
    }
}
#else
INCLUDE_ASM(fontDrawStrCenter);
#endif

#ifdef NON_MATCHING
/* 279 of 281 words differ: first draft 233 vs 281 words, far off; prologue frame 112 vs 128; if/else chain rebuilt from Hex-Rays gotos, likely different control layout (shared tail with count++ / loop-end check) */
s32 fontDrawStrRight(char *a1, s16 a2, s16 a3, s32 a4, s16 a5, u32 a6, u32 a7, s16 a8, s32 a9)
{
    s32 term = a8;
    s32 y = a3;
    u32 lineSkip = a5;
    char *p = a1;
    s32 result;
    s16 startX;
    s32 x;
    s32 count;
    s32 c;
    u16 *name;
    s32 nc;
    u32 color = a7;
    s32 half;
    drawCmdCreateSpriteRecWork_t rec;

    result = fontGetStrWidth(a1, a8, a9);
    startX = a2 - result;
    x = startX;
    if (a9 > 0) {
        c = (s16)((p[0] << 8) + (u8)p[1]);
        result = lineSkip >> 31;
        if (term != c) {
            half = (s32)lineSkip / 2;
            count = 0;
            while (1) {
                if (c == -0x418) {
                    c = 1191;
                }
                if (c == -253) {
                    y = (s16)(y + lineSkip);
                    result = startX;
                    x = (s16)startX;
                    count++;
                } else if (c == -252) {
                    y = (s16)(y + half);
                    result = startX;
                    x = (s16)startX;
                    count++;
                } else if ((u16)(c + 192) < 0x22) {
                    fontDrawIconChar(c, a6, x, y, color, 0);
                    result = x + 17;
                    x = (s16)(x + 17);
                    count++;
                } else if ((u16)(c + 224) < 0x17) {
                    result = fontSetColorCode(c, &color);
                    count++;
                } else if ((u16)(c + 240) < 0xD) {
                    fontDrawStrCharsUnread = 1;
                    name = sysGameWork.heroLastName;
                    nc = (s16)((name[0] << 8) | (name[0] >> 8));
                    result = 146866176;
                    if (nc != -1) {
                        do {
                            if (nc != -253 && nc != -252) {
                                if (nc != -32448) {
                                    rec.picture = (nc >> 8) + 13;
                                    rec.u = (f32)(16 * (nc & 0xF) + 1);
                                    rec.v = (f32)(nc & 0xF0);
                                    rec.w = 14.0f;
                                    rec.h = 16.0f;
                                    rec.clut = a6;
                                    drawCmdCreateSpriteRec(&rec, color, (f32)x, (f32)y);
                                }
                                x = (s16)(x + 14);
                            }
                            name++;
                            result = (*name << 8) | (*name >> 8);
                            nc = (s16)result;
                        } while (nc != -1);
                    }
                    count++;
                } else {
                    if (c != -32448) {
                        rec.picture = c / 256 + 13;
                        rec.w = 14.0f;
                        rec.u = (f32)(16 * (c & 0xF) + 1);
                        rec.v = (f32)(c & 0xF0);
                        rec.h = 16.0f;
                        rec.clut = a6;
                        drawCmdCreateSpriteRec(&rec, color, (f32)x, (f32)y);
                    }
                    result = x + 14;
                    count++;
                    x = (s16)(x + 14);
                }
                if (a9 == count) {
                    return result;
                }
                result = (p[2] << 8) + (u8)p[3];
                p += 2;
                if (term == (s16)result) {
                    return result;
                }
                c = (s16)result;
            }
        }
    }
    return result;
}
#else
INCLUDE_ASM(fontDrawStrRight);
#endif

#ifdef NON_MATCHING
/* 307 of 312 words differ: nonmatch 307/312 first draft (251 vs 312 words); prologue 112 vs 128 frame; same char loop as fontDrawStrCenter, return count */
s32 fontDrawMesStr(char *a1, s16 a2, s16 a3, s16 a4, s16 a5, u32 a6, u32 a7, s16 a8, s32 a9)
{
    s16 x = a2;
    s16 y = a3;
    s32 count;
    s16 c;
    drawCmdCreateSpriteRecWork_t rec;

    if (a9 <= 0) {
        return 0;
    }
    c = (a1[0] << 8) + (u8)a1[1];
    if (a8 == c) {
        return 0;
    }
    count = 0;
    for (;;) {
        if (c == -1048) {
            c = 1191;
        }
        if (c == -253) {
            y = y + a5;
            x = a2;
        } else if (c == -252) {
            x = a2;
            y = y + a5 / 2;
        } else if (c == -254 || c == -3 || c == -2) {
        } else if (c == -32448) {
            x = x + a4;
        } else if ((u16)(c + 192) < 0x22) {
            fontDrawIconChar(c, a6, x, y, a7, 0);
            x = x + 17;
        } else if ((u16)(c + 224) < 0x17) {
            fontSetColorCode(c, &a7);
        } else if ((u16)(c + 240) < 0xD) {
            u16 *name = sysGameWork.heroLastName;
            s16 n = (s16)((name[0] << 8) | (name[0] >> 8));

            fontDrawStrCharsUnread = 1;
            while (n != -1) {
                if (n != -253 && n != -252) {
                    if (n != -32448) {
                        rec.picture = (n / 256) + 13;
                        rec.u = (f32)(16 * (n & 0xF) + 1);
                        rec.v = (f32)(n & 0xF0);
                        rec.w = 14.0f;
                        rec.h = 16.0f;
                        rec.clut = a6;
                        drawCmdCreateSpriteRec(&rec, a7, (f32)x, (f32)y);
                    }
                    x = x + 14;
                }
                name++;
                n = (s16)((name[0] << 8) | (name[0] >> 8));
            }
        } else {
            rec.picture = (c / 256) + 13;
            rec.w = 14.0f;
            rec.u = (f32)(16 * (c & 0xF) + 1);
            rec.v = (f32)(c & 0xF0);
            rec.h = 16.0f;
            rec.clut = a6;
            drawCmdCreateSpriteRec(&rec, a7, (f32)(a4 / 2 + x - 8), (f32)y);
            x = x + a4;
        }
        count++;
        if (count == a9) {
            break;
        }
        a1 += 2;
        c = (a1[0] << 8) + (u8)a1[1];
        if (a8 == c) {
            break;
        }
    }
    return count;
}
#else
INCLUDE_ASM(fontDrawMesStr);
#endif

#ifdef NON_MATCHING
/* 88 of 111 words differ: loop shape close; retail spills a5 (line height) and keeps a6 (clut) in s8, ours the reverse; retail returns literal 0 on early exits (separate epilogue); s16 table read gave 91; float lits as .rodata.cst4 */
s32 fontDrawEventStr(u16 *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, u32 a7, u16 a8, s32 a9)
{
    drawCmdCreateSpriteRecWork_t work;
    s32 x;
    s32 i;
    u16 ch;
    u16 code;
    s16 scode;

    x = a2;
    for (i = 0; i < a9; i++, a1++) {
        ch = *a1;
        if (ch == a8) {
            return i;
        }
        if (ch & 0x1000) {
            if (ch == 0x1101) {
                x = a2;
                a3 += a5;
            }
        } else {
        code = saveCodeMapTable[ch];
        if (code != 0x8140) {
            scode = code;
            if (ch != 0) {
                work.picture = scode / 256 + 13;
                work.u = (code & 0xF) * 16 + 1;
                work.w = 14.0f;
                work.clut = a6;
                work.v = code & 0xF0;
                work.h = 16.0f;
                drawCmdCreateSpriteRec(&work, a7, x, a3);
            }
        }
            x += 14;
        }
    }
    return i;
}
#else
INCLUDE_ASM(fontDrawEventStr);
#endif

INCLUDE_ASM(shopFeeDrawDraw);
INCLUDE_ASM(fontDrawIconStr);
INCLUDE_ASM(fontDrawIconStrCenter);
INCLUDE_ASM(fontDrawStrSpaced);
INCLUDE_ASM(menuStartBarMoveOutIfShown);
INCLUDE_ASM(menuStartBarMoveInIfMoved);
INCLUDE_ASM(sysModeBattleGet);
INCLUDE_ASM(menuStartBarMoveInIfMovedProc);
INCLUDE_ASM(btlCmdMenuTopWaitOpen);
INCLUDE_ASM(btlCmdMenuTopDraw);
INCLUDE_ASM(frmCheckSkillCmdProc);
INCLUDE_ASM(btlCmdMenuOpenNextProc);
INCLUDE_ASM(btlOrderMenuDrawListWait);
INCLUDE_ASM(btlCmdMenuOpenNext);
INCLUDE_ASM(btlCmdMenuMemberDraw);

#ifdef NON_MATCHING
/* 32 of 38 words differ: retest */
void btlCmdMenuAttackTargetWaitOpenWait(btlMenuAttackTargetWaitOpenWork_t *a1)
{
    s32 i;
    s32 j;
    s32 v;

    for (i = 0; i != 50;) {
        sysWaitFrame(0);
        i += 10;
        a1->value = (a1->value & 0xFFFF) | (i << 16);
    }
    sysWaitFrame(5);
    v = 50;
    for (j = 0; j < 5; j++) {
        sysWaitFrame(0);
        v -= 10;
        a1->value = (a1->value & 0xFFFF) | (v << 16);
    }
}
#else
INCLUDE_ASM(btlCmdMenuAttackTargetWaitOpenWait);
#endif

INCLUDE_ASM(btlCmdMenuAttackTargetWaitOpen);
INCLUDE_ASM(btlCmdMenuAttackTargetWaitOpenProc);
INCLUDE_ASM(btlCmdMenuSkillDraw);

void btlCmdMenuOrderInit(s32 a1)
{
    btlOrderMenuSaveAndStart();
    btlOrderMenuBuildListArg1(0);
    menuStartSideBarMoveIn();
}

INCLUDE_ASM(btlCmdMenuOrderDraw);
INCLUDE_ASM(btlResultGetItemTypeIcon);
INCLUDE_ASM(btlGetInfoBarAlias);
INCLUDE_ASM(btlDrawTargetCursorDraw);
INCLUDE_ASM(btlCalcTargetCursorPosWait);
INCLUDE_ASM(btlCalcTargetCursorPosSet);
INCLUDE_ASM(btlCalcTargetCursorPosInitB);
INCLUDE_ASM(btlCalcTargetCursorPos);
INCLUDE_ASM(btlCmdMenuPersonaClearRecsInit);
INCLUDE_ASM(btlCmdMenuPersonaClearRecs);
INCLUDE_ASM(btlDrawBeginBattleMes);

void btlCmdMenuMemberSlideOutProc(void)
{
    btlSetSkillCursorInit();
    menuStartSideBarMoveIn();
}

s32 btlCmdMenuMemberSlideOut(btlCmdMenuMemberSlideOutWork_t *a1)
{
    s32 v3;
    s32 result;

    v3 = btlCmdMenuMemberSlideOutProcB();
    result = menuUpdateBarMoves();
    if (!(v3 | result)) {
        menuWinSetUpdate(a1->state, btlCmdMenuMemberClose);
    }
}

INCLUDE_ASM(btlCmdMenuMemberClose);
INCLUDE_ASM(btlCmdMenuDrawPrompts);
INCLUDE_ASM(btlCmdMenuItemInit);
INCLUDE_ASM(btlCmdMenuPersonaInit);

void btlCmdMenuPersonaUpdate(btlCmdMenuPersona_t *a1)
{
    if (!cmpPersonaUpdateMove()) {
        menuWinSetUpdate(a1->state, btlCmdMenuPersonaClose);
    }
}

INCLUDE_ASM(btlCmdMenuPersonaClose);
INCLUDE_ASM(btlCmdMenuMemberDrawPersona);
INCLUDE_ASM(btlCmdMenuAnalyzeWaitOpen);
INCLUDE_ASM(btlAnalyzeFindNextUnit);
INCLUDE_ASM(btlAnalyzeFindPrevUnit);
INCLUDE_ASM(mmpAnalyzeInitBattleCalc);
INCLUDE_ASM(mmpAnalyzeSetupUnitDemon);
INCLUDE_ASM(btlCmdMenuAnalyzeInfoWaitOpen);
INCLUDE_ASM(btlCmdMenuAnalyzeInfoDraw);

void comCmdDIALOGUESet(void)
{
    btlWork_t *v0;

    v0 = btlWork;
    v0->selDstX = 31457280;
    v0->selState = 1;
    v0->selDelay = 0;
}

void btlCmdMenuItemDrawWinSet(void)
{
    btlWork_t *v0;

    v0 = btlWork;
    v0->selDstX = 18153472;
    v0->selState = 1;
    v0->selDelay = 0;
}

INCLUDE_ASM(btlCmdMenuItemDrawWin);
INCLUDE_ASM(btlCmdMenuPersonaViewInit);

#ifdef NON_MATCHING
/* 17 of 17 words differ: nonmatch: s0/s1 save order */
s32 *btlCmdMenuPersonaViewWaitOpen(btlMenuPersonaViewWaitOpenWork_t *a1)
{
  s32 *result;

  result = (s32 *)mmpMemberUpdateMoves();
  if ( !result )
    menuWinSetUpdate(a1->state, btlCmdMenuPersonaViewUpdate);
  return result;
}
#else
INCLUDE_ASM(btlCmdMenuPersonaViewWaitOpen);
#endif

INCLUDE_ASM(btlCmdMenuPersonaViewUpdate);
INCLUDE_ASM(btlCmdMenuPersonaViewDraw);
INCLUDE_ASM(btlResultDrawNumber);

s16 *btlCmdMenuFusionInit(btlCmdMenuFusionInitWorkB_t *a1)
{
    s16 *result;

    result = btlFusionCondCreate();
    a1->value = 0;
    return result;
}

s32 btlCmdMenuFusionInitProc(btlCmdMenuFusionInitWork_t *a1)
{
    s32 result;

    result = btlFusionCondInitWinProc();
    a1->value = 0;
    return result;
}

INCLUDE_ASM(btlCmdMenuFusionInitProcB);

s16 *btlCmdMenuFusionDrawProc(btlCmdMenuFusionDrawWork_t *a1)
{
    s16 *result;

    result = btlFusionCondReset();
    a1->value = 0;
    return result;
}

void btlCmdMenuFusionDraw(menuWin_t *menuWin)
{
    menuDrawHelpBarPlain(btlCmdMenuFusionHelpLabel, 0, 0, btlCmdMenuFusionDrawTable);
    drawButtonPrompt(0x14, 383, 6, 0);
    drawButtonPrompt(0x14, 431, 6, 1);
    menuDrawRect(0x21, 0, 0, 480, 272, 0x80000000, 0x80000000, 0x80000000, 0x80000000);
    btlFusionCondDraw(menuWin);
}

u8 *j_btlFusionCondResetLayout(void)
{
    return btlFusionCondResetLayout();
}

INCLUDE_ASM(btlCmdMenuFusionDrawHelp);

void btlCmdMenuOrderHelpDrawProc(void)
{
    btlFusionOrderStart();
    menuStartSideBarMoveIn();
}

void btlCmdMenuOrderHelpDraw(btlOrderHelpFusionCond_t *a1)
{
    menuDrawHelpBarPlain(btlCmdMenuOrderHelpLabel, 0, 0, btlCmdMenuOrderHelpText);
    drawButtonPrompt(0x14, 383, 6, 0);
    drawButtonPrompt(0x14, 431, 6, 1);
    menuDrawRect(0x21, 0, 0, 480, 272, 0x80000000, 0x80000000, 0x80000000, 0x80000000);
    btlOrderHelpDrawFusionCond(a1);
}

#ifdef NON_MATCHING
/* 23 of 23 words differ: topY/topStepY closed; 16 off: retail clears topX..topStepY as one 32-byte block (memset order 0,0x1C,4..0x18 via base+0x4C) whose stores alias btlWork (reload, first store kept); memset(&topX,0,32) reproduces the order but gcc drops the reload (tmp/btlDrawFusionContinueWinInit.memset.c); needs a sub-struct type for top* (header_gaps) */
btlWork_t *btlDrawFusionContinueWinInit(menuWin_t *menuWin)
{
    btlWork_t *work;

    work = btlWork;
    work->topX = 0;
    work->topStepY = 0;
    work->topY = 0;
    work->topState = 0;
    work->topDstX = 0;
    work->topDstY = 0;
    work->topDelay = 0;
    work->topStepX = 0;
    work = btlWork;
    work->pos = 1;
    work->topDstX = 0xA0000;
    work->topDstY = 0x520000;
    work->topX = 0xA0000;
    work->topY = 0x520000;
    work->topState = 1;
    work->topDelay = 0;
    return work;
}
#else
INCLUDE_ASM(btlDrawFusionContinueWinInit);
#endif

INCLUDE_ASM(btlDrawFusionContinueWin);

#ifdef NON_MATCHING
/* 23 of 23 words differ: topY/topStepY closed; 16 off: retail clears topX..topStepY as one 32-byte block (memset order 0,0x1C,4..0x18 via base+0x4C) whose stores alias btlWork (reload, first store kept); memset(&topX,0,32) reproduces the order but gcc drops the reload (tmp/btlDrawFusionContinueWinInit.memset.c); needs a sub-struct type for top* (header_gaps) */
btlWork_t *btlDrawActionConfirmWinInit(menuWin_t *menuWin)
{
    btlWork_t *work;

    work = btlWork;
    work->topX = 0;
    work->topStepY = 0;
    work->topY = 0;
    work->topState = 0;
    work->topDstX = 0;
    work->topDstY = 0;
    work->topDelay = 0;
    work->topStepX = 0;
    work = btlWork;
    work->pos = 1;
    work->topDstX = 0xA0000;
    work->topDstY = 0x520000;
    work->topX = 0xA0000;
    work->topY = 0x520000;
    work->topState = 1;
    work->topDelay = 0;
    return work;
}
#else
INCLUDE_ASM(btlDrawActionConfirmWinInit);
#endif

INCLUDE_ASM(btlDrawActionConfirmWin);
INCLUDE_ASM(btlDrawInfoFrame);
INCLUDE_ASM(btlSkillInfoDraw);
INCLUDE_ASM(btlCmdMenuFormationInit);
INCLUDE_ASM(btlCmdMenuFormationDraw);
INCLUDE_ASM(btlDebugPrintOrder);
INCLUDE_ASM(btlItemMenuDrawList);
INCLUDE_ASM(btlItemMenuDrawCursor);
INCLUDE_ASM(btlInfoBarShow);

void btlInfoBarShowNop(void)
{
}

void btlInfoBarHide(void)
{
    sysCallbackRemove(btlInfoBarDraw);
}

INCLUDE_ASM(btlPanelSlideStart);
INCLUDE_ASM(btlPanelSlideReset);
INCLUDE_ASM(btlDrawActionName);
INCLUDE_ASM(btlDrawCmdHeader);
INCLUDE_ASM(btlPartySelWinGrow);
INCLUDE_ASM(btlPartySelWinSync);

void btlPartySelWinSyncNop(void)
{
}

INCLUDE_ASM(btlPartySelWinCheckIdle);

void btlPartySelSetMode(s32 mode)
{
    btlWork->mode = mode;
}

void btlPartySelWinOpen(void)
{
    menuWinOpen(0, btlPartySelWinInit, btlPartySelWinUpdate, btlPartySelWinDraw);
}

INCLUDE_ASM(btlPartySelWinOpenHelp);
INCLUDE_ASM(btlCopyLabelStr);
INCLUDE_ASM(btlPartyPanelShow);
INCLUDE_ASM(btlPartyPanelHide);
INCLUDE_ASM(btlWaitIconStop);
INCLUDE_ASM(btlFreeAllPictures);
INCLUDE_ASM(comSetCmdIndex);
INCLUDE_ASM(btlWaitIconStart);
INCLUDE_ASM(btlPartyPanelDraw);

void btlSetMesStr(u16 *str)
{
    btlWork->str = str;
}

void btlSetChoiceStr(s32 index, u16 *str)
{
    btlChoiceStrs[index] = str;
}

INCLUDE_ASM(btlMainWinDeactivate);
INCLUDE_ASM(btlChoiceWinOpen);
INCLUDE_ASM(btlPartyPanelFadeOut);

void btlWinUpdateNop(menuWin_t *win)
{
}

INCLUDE_ASM(btlWaitIconDraw);
INCLUDE_ASM(btlSetPicUsed);
INCLUDE_ASM(btlFreeRecPicture);

void btlPerMoveTask(void)
{
    menuUpdatePartyStatusSlide(5);
}

void btlPerMoveStart()
{
    sysCallbackRemove(btlPerMoveTask);
    sysCallbackAdd(btlPerMoveTask, 0);
}

void btlPerMoveStop(void)
{
    sysCallbackRemove(btlPerMoveTask);
}

INCLUDE_ASM(btlInitCmdMarks);
INCLUDE_ASM(btlResetMemberStates);
INCLUDE_ASM(btlUpdateCmdMarkAnim);
INCLUDE_ASM(btlDrawSpriteEntry);
INCLUDE_ASM(btlFlagRecsKind34);
INCLUDE_ASM(btlAnalyzeSelectPrevUnit);
INCLUDE_ASM(btlEffectSkipUpdate);
INCLUDE_ASM(btlEffectSkipApply);
INCLUDE_ASM(btlDrawEffectSkipIcon);
INCLUDE_ASM(btlEffectSkipStart);
INCLUDE_ASM(btlMesFadeStart);

s32 btlMesFadeGetState(void)
{
    return btlMesFadeState;
}

s32 btlMesFadeCheckBusy(void)
{
    return btlMesFadeState == 0 || btlMesFadeState == 2;
}

void btlMesFadeReset(void)
{
    btlMesFadeCount = 0;
    btlMesFadeState = 0;
}

INCLUDE_ASM(btlMesFadeDraw);
INCLUDE_ASM(btlCmdMenuHidePanels);
INCLUDE_ASM(btlCmdMenuHidePanelsProc);
INCLUDE_ASM(btlCmdMenuHidePanelsDraw);
INCLUDE_ASM(btlAddFrameCallbacksRun);
INCLUDE_ASM(btlAddFrameCallbacks);
INCLUDE_ASM(btlRemoveFrameCallbacks);
INCLUDE_ASM(sysModeBattleGetB);
INCLUDE_ASM(sysModeBattleGetC);
INCLUDE_ASM(btlDrawWaitIcon);

void btlDrawWaitIconRun()
{
    sysCallbackRemove((void (*)())btlDrawWaitIcon);
    sysCallbackAdd((void (*)())btlDrawWaitIcon, 0);
}

void btlRemoveWaitIcon(void)
{
    sysCallbackRemove(btlDrawWaitIcon);
}

INCLUDE_ASM(btlSetCmdVoice);
INCLUDE_ASM(btlClearTargetInfoRects);
INCLUDE_ASM(comCmdSTTSCHGProc);
INCLUDE_ASM(btlClearTargetInfoRect);

void btlSetCmdMenuOpenFlag(void)
{
    btlWork->cmdMenuOpenFlag = 1;
}

INCLUDE_ASM(btlCmdMenuFusionConfirmUpdate);
INCLUDE_ASM(btlCmdMenuFusionUpdate);
INCLUDE_ASM(btlDrawTargetCursor);

void btlCmdMenuItemTargetDraw(menuWin_t *menuWin)
{
    menuDrawHelpBarPlain(cmpConsumableTable, 0, 0, btlCmdMenuMesSelectTarget);
    drawButtonPrompt(0x14, 383, 6, 0);
    drawButtonPrompt(0x14, 431, 6, 1);
    btlDrawTargetCursor();
    btlDrawActionName();
}

INCLUDE_ASM(btlDrawTargetInfo);
INCLUDE_ASM(btlChoiceWinDraw);

void btlPartySelWinDrawHelp(menuWin_t *menuWin)
{
    menuDrawHelpBarPlain(btlChoiceWinHelpLabel, 0, 0, btlPartySelWinTargetHelp);
    drawButtonPrompt(0x14, 383, 6, 0);
    drawButtonPrompt(0x14, 431, 6, 1);
    btlDrawTargetCursor();
    btlDrawTargetInfo();
}

INCLUDE_ASM(btlPartySelWinDraw);

void btlCmdMenuAnalyzeDraw(menuWin_t *menuWin)
{
    menuDrawHelpBarPlain(btlCmdMenuAnalyzeHelpLabel, 0, 0, btlCmdMenuMesSelectTarget);
    drawButtonPrompt(0x14, 383, 6, 0);
    drawButtonPrompt(0x14, 431, 6, 1);
    btlDrawTargetCursor();
    btlDrawTargetInfo();
}

void btlCmdMenuSkillTargetDraw(menuWin_t *menuWin)
{
    menuDrawHelpBarPlain(btlCmdMenuSkillHelpLabel, 0, 0, btlCmdMenuMesSelectTarget);
    drawButtonPrompt(0x14, 383, 6, 0);
    drawButtonPrompt(0x14, 431, 6, 1);
    btlDrawTargetCursor();
    btlDrawActionName();
    btlDrawTargetInfo();
}

void btlCmdMenuAttackTargetDraw(void)
{
    menuDrawHelpBarPlain(btlCmdMenuAttackTargetTable, 0, 0, btlCmdMenuMesSelectTarget);
    drawButtonPrompt(20, 383, 6, 0);
    drawButtonPrompt(20, 431, 6, 1);
    btlDrawTargetCursor();
    btlDrawActionName();
    btlDrawTargetInfo();
}

INCLUDE_ASM(btlCmdMenuFusionTargetDraw);
INCLUDE_ASM(btlFusionUpdateListProc);
INCLUDE_ASM(btlInfoBarDraw);
INCLUDE_ASM(comPartyChoiceWinInit);
INCLUDE_ASM(btlPartySelWinInit);
INCLUDE_ASM(btlCmdMenuOpenTop);
INCLUDE_ASM(btlFusionListOpenWin);
INCLUDE_ASM(menuStartBarMoveInIfHidden);
INCLUDE_ASM(btlCmdMenuMemberInit);
INCLUDE_ASM(comHideMenuBars);
INCLUDE_ASM(btlShowWaitIcon);
INCLUDE_ASM(btlCmdMenuAnalyzeInfoInit);
INCLUDE_ASM(btlContactDraw);
INCLUDE_ASM(btlAnalyzeSelectNextUnit);
INCLUDE_ASM(btlInfoBarShowEscape);
INCLUDE_ASM(btlItemMenuOpen);
INCLUDE_ASM(btlCmdMenuSkillUpdate);
INCLUDE_ASM(btlCmdMenuItemDrawProc);
INCLUDE_ASM(btlCmdMenuItemDraw);
INCLUDE_ASM(btlCmdMenuSetCursorUnitWait);
INCLUDE_ASM(btlCmdMenuSetCursorUnit);
INCLUDE_ASM(btlCmdMenuSetCursorUnitRun);
INCLUDE_ASM(btlCmdMenuAnalyzeInfoUpdate);
INCLUDE_ASM(btlCmdMenuHide);
INCLUDE_ASM(btlCmdMenuTopInit);
INCLUDE_ASM(btlCmdMenuMemberWaitOpen);
INCLUDE_ASM(btlCmdMenuInitFusionList);
INCLUDE_ASM(btlFusionListOpen);
INCLUDE_ASM(btlCmdMenuAttackTargetInit);
INCLUDE_ASM(btlCmdMenuSkillInit);
INCLUDE_ASM(btlItemMenuUpdate);
INCLUDE_ASM(btlCmdMenuInitUnitList);
INCLUDE_ASM(btlCmdMenuAnalyzeInit);
INCLUDE_ASM(btlCmdMenuNextMember);
INCLUDE_ASM(btlCmdMenuOrderUpdate);
INCLUDE_ASM(btlFusionMenuUpdate);
INCLUDE_ASM(btlContactEndProc);
INCLUDE_ASM(btlContactEndLoad);
INCLUDE_ASM(btlContactEnd);
INCLUDE_ASM(btlFusionListUpdate);
INCLUDE_ASM(btlCmdMenuMemberUpdate);
INCLUDE_ASM(btlCmdMenuTopUpdateInput);
INCLUDE_ASM(btlCmdMenuFormationUpdate);
INCLUDE_ASM(btlCmdMenuTopUpdate);
INCLUDE_ASM(btlEffectSkipStop);
INCLUDE_ASM(comPselWinCloseWait);
INCLUDE_ASM(comPselWinCloseWaitProc);
INCLUDE_ASM(comOpenPartyChoiceWinWait);
INCLUDE_ASM(comOpenPartyChoiceWinProc);
INCLUDE_ASM(comOpenPartyChoiceWin);
INCLUDE_ASM(comOpenPartyChoiceWinRun);
INCLUDE_ASM(btlContactStartProc);
INCLUDE_ASM(btlContactStart);
INCLUDE_ASM(btlPartySelWinUpdateProc);
INCLUDE_ASM(btlPartySelWinUpdate);
INCLUDE_ASM(btlPartySelWinUpdateRun);
INCLUDE_ASM(comEselWinDecideConfigRun);
INCLUDE_ASM(btlCmdMenuAnalyzeUpdate);
INCLUDE_ASM(btlFusionListWinUpdate);
INCLUDE_ASM(btlCmdMenuSkillTargetUpdate);
INCLUDE_ASM(btlCmdMenuAttackTargetUpdate);
INCLUDE_ASM(btlFusionListUpdateScroll);
INCLUDE_ASM(btlCmdMenuSkillWaitOpen);
INCLUDE_ASM(btlItemTargetUpdate);
INCLUDE_ASM(btlCmdMenuMemberSlideUpdate);
