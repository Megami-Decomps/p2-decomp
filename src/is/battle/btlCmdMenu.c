#include "common.h"
#include "battle/btlActTurn.h"
#include "battle/btlAttack.h"
#include "battle/btlBgTable22.h"
#include "battle/btlCamera.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlMain.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/btlText.h"
#include "battle/frmForm.h"
#include "camp/cmpPersona.h"
#include "camp/cmpTop.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "contact/comCmd.h"
#include "contact/comUnitLists.h"
#include "contact/emtEmotion.h"
#include "debug/dbgHit.h"
#include "debug/dbgMenu.h"
#include "debug/dbgModelMenu.h"
#include "effect/efcBufu.h"
#include "effect/efcGry.h"
#include "effect/efcOhm.h"
#include "effect/efcPegasusStrike.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSummonGuards.h"
#include "event/eflwBranchFunc.h"
#include "event/evtModel.h"
#include "facility/fclPersona.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "font/fontIconChar.h"
#include "font/fontStrWidth.h"
#include "gte/gteMatrix.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "lib/libm/libm.h"
#include "menu/menuCommon.h"
#include "menu/menuPartyStatus.h"
#include "menu/menuWin.h"
#include "menu/mmpAnalyzeMember.h"
#include "movie/movPlayer.h"
#include "quest/qstEditor.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"
#include "sound/sndControl.h"
#include "system/sysMain.h"
#include "system/sysBoot.h"

static inline s32 comPselWinCloseMove(btlWork_t *work)
{
    struct btlSelMove_tag *move = &work->selMove;
    s32 x, y, dstX, dstY;
    s32 stepX, stepY;
    s32 newX, newY;
    s32 done;
    s32 delay;

    switch (move->state) {
    case 1: {
        s32 initY = move->y;
        s32 initX = work->selX;
        move->stepX = (move->dstX - initX) / 5;
        move->stepY = (move->dstY - initY) / 5;
        move->state = 2;
        return 1;
    }
    case 2:
        break;
    default:
        return 0;
    }

    delay = move->delay;
    if (delay != 0) {
        goto waitDelay;
    }
    dstX = move->dstX;
    x = work->selX;
    if ((dstX >> 16) == (x >> 16)) {
        done = 1;
        goto stepY;
    }
    stepX = move->stepX;
    newX = x + stepX;
    work->selX = newX;
    if (stepX <= 0) {
        goto nonpositiveX;
    }
    done = 0;
    if (newX > dstX) {
        goto clampX;
    }
stepY:
    y = move->y;
    dstY = move->dstY;
    if ((dstY >> 16) == (y >> 16)) {
        done++;
        goto finish;
    }
    stepY = move->stepY;
    newY = y + stepY;
    move->y = newY;
    if (stepY > 0) {
        if (dstY < newY) {
            goto clampY;
        }
    } else {
        goto nonpositiveY;
    }
finish:
    if (done == 2) {
        move->x = dstX;
        move->y = dstY;
        move->state = 0;
    }
    return 1;

waitDelay:
    move->delay = delay - 1;
    return 1;

nonpositiveX:
    done = 0;
    if (stepX == 0 || newX >= dstX) {
        goto stepY;
    }
clampX:
    done = 1;
    move->x = dstX;
    goto stepY;

nonpositiveY:
    if (stepY == 0 || newY >= dstY) {
        goto finish;
    }
clampY:
    done++;
    move->y = dstY;
    goto finish;
}

static inline void btlCmdMenuAnalyzeInitMove(struct btlSelMove_tag *move, s32 x)
{
    s32 y = move->y;
    s32 dy = move->dstY - y;
    s32 dx = move->dstX - x;

    move->state = 2;
    move->stepX = dx / 5;
    move->stepY = dy / 5;
}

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
/* Loop and jump-table layout differ; a4 unused. */
void fontDrawStrCenter(char *a1, s16 a2, s16 a3, s32 a4, s16 a5, u32 a6, u32 a7, s16 a8, s32 a9)
{
    s32 result = fontGetStrWidth(a1, a8, a9);
    s16 startX = a2 - result / 2;
    s16 x = startX;
    s16 y = a3;
    s32 count;
    s16 c;
    drawCmdCreateSpriteRecWork_t rec;

    if (a9 <= 0) {
        return;
    }
    c = (a1[0] << 8) + (u8)a1[1];
    if (a8 == c) {
        return;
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
            fontSetColorCode(c, &a7);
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
            x = x + 14;
            count++;
        }
        if (count == a9) {
            return;
        }
        a1 += 2;
        c = (a1[0] << 8) + (u8)a1[1];
        if (a8 == c) {
            return;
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
/* 270 positional diffs including literal/table references; register allocation and block layout remain */
s32 fontDrawMesStr(char *a1, s16 a2, s16 a3, s16 a4, s16 a5, u32 a6, u32 a7, s16 a8, s32 a9)
{
    drawCmdCreateSpriteRecWork_t rec;
    s32 y = a4;
    s16 glyphAdvance = a3;
    s16 x;
    s16 raw;
    s32 c;
    s16 term = a8;
    s32 count;
    s32 halfLine;
    u16 *name;
    s16 n;

    if (a9 <= 0) {
        return 0;
    }
    raw = a1[0] * 256 + (u8)a1[1];
    if (term == raw) {
        return 0;
    }
    halfLine = a5 / 2;
    x = a2;
    count = 0;
    c = (raw ^ -1048) ? raw : 1191;
    for (;;) {
        if (c == -253) {
            y = (s16)(y + a5);
            x = a2;
            if (++count == a9) {
                return count;
            }
            goto readNext;
        }
        if (c == -252) {
            x = a2;
            y = (s16)(y + halfLine);
            goto advance;
        }
        if (c == -254 || c == -3 || c == -2) {
            goto advance;
        }
        if (c == -32448) {
            goto space;
        }
        if ((u16)(c + 192) < 34) {
            fontDrawIconChar(c, a6, x, y, a7, 0);
            x += 17;
            goto advance;
        }
        if ((u16)(c + 224) < 23) {
            fontSetColorCode(c, &a7);
            goto advance;
        }
        if ((u16)(c + 240) < 13) {
            s32 unread = 0;
            fontDrawStrCharsUnread = 0;
            switch (c) {
            default:
                unread = 1;
                name = sysGameWork.heroLastName;
                break;
            case -240:
                name = sysGameWork.heroLastName;
                unread = 1;
                break;
            case -239:
                name = sysGameWork.heroFirstName;
                unread = 1;
                break;
            case -238:
                name = sysGameWork.heroNickname;
                unread = 1;
                break;
            case -237:
                name = fldLocation.fontStrArg_0;
                break;
            case -236:
                name = fldLocation.fontStrArg_1;
                break;
            case -235:
                name = fldLocation.fontStrArg_2;
                break;
            case -234:
                name = fldLocation.fontStrArg_3;
                break;
            case -233:
                name = fldLocation.fontDrawStrCenterValueC;
                break;
            case -232:
                name = fldLocation.fontDrawStrCenterValueD;
                break;
            case -231:
                name = fldLocation.fontStrArg_6;
                break;
            case -230:
                name = fldLocation.fontStrArg_7;
                break;
            case -229:
                name = fldLocation.fontStrArg_8;
                break;
            case -228:
                name = fldLocation.fontStrArg_9;
                break;
            }
            fontDrawStrCharsUnread = unread;
            n = (s16)((name[0] << 8) | (name[0] >> 8));
            if (n != -1) {
                f32 glyphWidth = 14.0f;
                f32 glyphHeight = 16.0f;
                do {
                    if (n != -253 && n != -252) {
                        if (n != -32448) {
                            rec.picture = n / 256 + 13;
                            rec.u = (f32)(16 * (n & 0xF) + 1);
                            rec.v = (f32)(n & 0xF0);
                            rec.w = glyphWidth;
                            rec.h = glyphHeight;
                            rec.clut = a6;
                            glyphAdvance = 14;
                            drawCmdCreateSpriteRec(&rec, a7, (f32)x, (f32)y);
                        }
                        x += 14;
                    }
                    ++name;
                    n = (s16)((name[0] << 8) | (name[0] >> 8));
                } while (n != -1);
            }
            goto advance;
        }
        rec.picture = c / 256 + 13;
        rec.u = (f32)(16 * (c & 0xF) + 1);
        rec.v = (f32)(c & 0xF0);
        rec.w = 14.0f;
        rec.h = 16.0f;
        rec.clut = a6;
        drawCmdCreateSpriteRec(&rec, a7, (f32)(glyphAdvance / 2 + x - 8), (f32)y);
space:
        x += glyphAdvance;
advance:
        ++count;
        if (count == a9) {
            break;
        }
readNext:
        raw = a1[2] * 256 + (u8)a1[3];
        if (term == raw) {
            break;
        }
        a1 += 2;
        c = (raw ^ -1048) ? raw : 1191;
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

#ifdef NON_MATCHING
static inline s32 shopFeeMeasure(const u16 *text, u32 stop, s32 count)
{
    s32 width = 0;
    s32 i = 0;
    u16 glyph;

    if (count > 0) {
        glyph = *text;
        if (glyph != stop) {
            do {
                if (glyph & 0x1000)
                    goto advance;
                width += 14;
            advance:
                if (++i == count)
                    break;
                glyph = *++text;
            } while (stop != glyph);
        }
    }
    return width;
}

/* Loop layout, register allocation and sprite argument scheduling (124 positional words; 120 vs 126 words) */
s32 shopFeeDrawDraw(u16 *text, s32 center, s32 y, s32 unused, s32 lineHeight, s32 clut, u32 color, u16 stop, s32 count)
{
    drawCmdCreateSpriteRecWork_t work;
    s32 width = shopFeeMeasure(text, stop, count);
    s32 left = center - width / 2;
    s32 x = left;
    s32 i = 0;
    u16 glyph, code;
    u32 end = (u16)stop;
    s16 signedCode;

    if (count <= 0)
        return width;
    glyph = *text;
    if (glyph == end)
        return width;
    do {
        if (glyph & 0x1000) {
            if (glyph == 0x1101) {
                x = left;
                y += lineHeight;
            }
        } else {
            code = saveCodeMapTable[glyph];
            if (code != 0x8140) {
                signedCode = code;
                if (glyph != 0) {
                    work.picture = signedCode / 256 + 13;
                    work.clut = clut;
                    work.u = (f32)((code & 0xF) * 16 + 1);
                    work.v = (f32)(code & 0xF0);
                    work.w = lit_F14_08c115b8;
                    work.h = lit_F16_08c115bc;
                    drawCmdCreateSpriteRec(&work, color, (f32)x, (f32)y);
                }
            }
            x += 14;
        }
        if (++i == count)
            break;
        glyph = *++text;
    } while (end != glyph);
    return width;
}
#else
INCLUDE_ASM(shopFeeDrawDraw);
#endif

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

#ifdef NON_MATCHING
/* 7 aligned differences: scan-bound reload and duplicated exhausted-scan continuation */
void btlCmdMenuOpenNext(menuWin_t *menuWin)
{
    frmCmdArgs_t args;
    btlCmdMenuWork_t *menu = &btlCmdMenuWork;
    s32 pos = menu->orderPos;
    s32 first, count, limit, next;

    if (pos < 5) {
        btlWork->memberState[menu->order[pos]] = 6;
    }
    first = pos - 1;
    next = first;
    if (first >= 0) {
        s8 *cursor = (s8 *)menu + pos + __builtin_offsetof(btlCmdMenuWork_t, order) - 1;
        limit = menu->orderPos;
        for (count = 0; ; --next) {
            s32 index = *cursor--;
            u32 unit = index & 255;
            u16 flags = frmUnitWork->unit[unit].unitsFlags;
            ++count;
            if ((flags & 0x1F) == 3) {
                if (!(flags & 0x20)) {
                    args.unit = index;
                    args.mode = 0;
                    args.skillTargetSide = 0;
                    if (frmCheckUnitCmdAllowed(&args))
                        break;
                }
            }
            if (limit == count) {
                --next;
                break;
            }
        }
    }
    btlCmdMenuWork.orderPos = next;
    if (next >= 0) {
        btlWork_t *work;
        s8 state;
        btlSetPartyHighlight(btlGetUnitRec(frmUnitWork->unit[(u8)btlCmdMenuWork.order[next]].index)->gameRec.id);
        work = btlWork;
        state = work->memberState[btlCmdMenuWork.order[next]];
        if (state == 1) {
            work->cmdMenuOpenValue = state;
        } else if (state < 2) {
            work->cmdMenuOpenValue = 0;
        } else if (state == 2) {
            work->cmdMenuOpenValue = state;
        } else if (state == 3) {
            work->cmdMenuOpenValue = 6;
        } else {
            work->cmdMenuOpenValue = 0;
        }
        btlWork->memberState[btlCmdMenuWork.order[next]] = 6;
        menuWin->active = 0;
        menuWinOpen(1, btlCmdMenuMemberInit, btlCmdMenuMemberWaitOpen, btlCmdMenuMemberDraw);
        return;
    }
    btlSetPartyHighlight(-1);
    menuWin->active = 0;
    menuWinOpen(0, btlCmdMenuTopInit, btlCmdMenuTopWaitOpen, btlCmdMenuTopDraw);
}
#else
INCLUDE_ASM(btlCmdMenuOpenNext);
#endif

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

#ifdef NON_MATCHING
/* 37 aligned diffs: trig arithmetic and conversion register schedule; literal relocation */
void btlDrawTargetCursorDraw(u32 layer, s32 x, s32 y, s32 angle, u32 color, f32 scale)
{
    GuVertexCV16 quad[4];
    u16 rawSin = rsinRaw(angle);
    u16 rawCos = rcosRaw(angle);
    s32 sin = (s16)rawSin;
    s32 cos = (s16)rawCos;
    s32 outerSin = 16 * sin;
    s32 innerSin = 12 * sin;
    s32 negCos = -cos;
    s32 negSin = -sin;
    s32 shiftedCos = 16 * cos;
    s32 innerCos = 4 * cos - shiftedCos;
    s32 outerCos = -shiftedCos;
    const f32 invScale = 1.0f / 4096.0f;
    s32 x0 = (f32)(outerCos + negSin) * scale * invScale;
    s32 y0 = scale * (f32)(outerSin + negCos) * invScale;
    s32 x1 = scale * (f32)(negCos - outerSin) * invScale;
    s32 y1 = scale * (f32)(outerCos + sin) * invScale;
    s32 x2 = scale * (f32)(negSin + innerCos) * invScale;
    s32 y2 = scale * (f32)(negCos + innerSin) * invScale;
    s32 x3 = scale * (f32)(negCos - innerSin) * invScale;
    s32 y3 = scale * (f32)(sin + innerCos) * invScale;

    if (angle == 0x800)
        goto adjustHalfTurn;
    if (angle == 0xC00)
        goto adjustThreeQuarterTurn;

draw:
    quad[3].color = color;
    quad[2].color = color;
    quad[1].color = color;
    quad[0].color = color;
    quad[0].x = (s16)x + x0;
    quad[0].y = (s16)y + y0;
    quad[1].x = (s16)x + x1;
    quad[1].y = (s16)y + y1;
    quad[2].x = (s16)x + x2;
    quad[2].y = (s16)y + y2;
    quad[3].x = (s16)x + x3;
    quad[3].y = (s16)y + y3;
    quad[0].z = 0;
    quad[1].z = 0;
    quad[2].z = 0;
    quad[3].z = 0;
    drawCmdAllocLayer(layer, quad);
    return;

adjustThreeQuarterTurn:
    y0--;
    x1++;
    y2--;
    x3++;
    goto draw;

adjustHalfTurn:
    x0++;
    y1++;
    x2++;
    y3++;
    goto draw;
}
#else
INCLUDE_ASM(btlDrawTargetCursorDraw);
#endif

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

void btlCmdMenuFusionDrawProc(menuWin_t *win)
{
    btlFusionCondReset();
    win->list.pressAnim = 0;
}

void btlCmdMenuFusionDraw(menuWin_t *menuWin)
{
    menuDrawHelpBarPlain(btlCmdMenuFusionHelpLabel, 0, 0, btlCmdMenuFusionDrawTable);
    drawButtonPrompt(0x14, 383, 6, 0);
    drawButtonPrompt(0x14, 431, 6, 1);
    menuDrawRect(0x21, 0, 0, 480, 272, 0x80000000, 0x80000000, 0x80000000, 0x80000000);
    btlFusionCondDraw(menuWin);
}

void j_btlFusionCondResetLayout(menuWin_t *win)
{
    btlFusionCondResetLayout();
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

#ifdef NON_MATCHING
/* panel call delay slot and dot-table end address scheduling (6 words differ) */
void btlDrawActionConfirmWin(menuWin_t *menuWin)
{
    s32 x = btlWork->topX >> 16;
    s32 y = btlWork->topY >> 16;
    btlActionConfirmDot_t *dot;
    btlActionConfirmDot_t *end;
    s16 panelX;
    s16 panelY;
    s32 panelColor;
    s16 center;
    s32 logoY;
    s32 logoX;

    btlWork->beginBattleMesCount++;
    if (sysGetFrameInterval() != 0) {
        btlWork->beginBattleMesCount++;
    }
    menuDrawRect(17, 0, 0, 480, 272, 0x7F000000, 0x7F000000, 0x7F000000, 0x7F000000);
    panelColor = 0xCC27E072;
    panelY = y;
    panelX = x;
    menuDrawRect(16, panelX, panelY, 460, 104, panelColor, panelColor, panelColor, panelColor);
    menuDrawFrame(16, x - 2, y - 2, 463, 107, 0xCC157B17);
    menuDrawFrame(16, x - 1, y - 1, 461, 105, 0xCC157B17);
    dot = btlActionConfirmWinLayout;
    end = dot + 24;
    do {
        menuDrawRect(16, x + dot->x, y + dot->y, 2, 2,
                     0xCC157B35, 0xCC157B35, 0xCC157B35, 0xCC157B35);
    } while (++dot != end);

    center = x + 230;
    fontDrawStrCenter(btlActionKindTable, center, 95, 14, 18, 15, 0xFF000000, -1, 60);
    logoX = (btlWork->topX >> 16) + 200;
    logoY = (btlWork->topY >> 16) + 58;
    fontDrawStrCenter(btlBeginBattleMesText_Yes, center, y + 59, 14, 18, 14, 0xFF27E072, -1, 10);
    ttlDrawLogoArg0(menuWin, 2, 16, logoX, logoY, 60, 19, NULL, 0, 0, 100);
}
#else
INCLUDE_ASM(btlDrawActionConfirmWin);
#endif

INCLUDE_ASM(btlDrawInfoFrame);
INCLUDE_ASM(btlSkillInfoDraw);

#ifdef NON_MATCHING
/* 4 aligned diffs: first quotient store moves before the second divide guard in each frame-rate arm */
void btlCmdMenuFormationInit(menuWin_t *win)
{
    s32 i = 0;
    s32 y = 33;
    s32 dstX = 4 << 16;
    s32 x = -(98 << 16);
    s32 active = 1;
    s32 distance = 8 << 16;
    s32 width = 102;

    if (btlCmdMenuFormationUpdateValueB == 0) {
        win->cursor = 0;
    } else {
        win->cursor = 1;
    }
    win->state = 2;
    do {
        s32 fixedY = y << 16;
        s32 duration, row = i;
        s32 dx, dy, stepY, stepX;

        win->itemTargetX[i] = dstX;
        win->itemTargetY[i] = fixedY;
        win->itemCurrentY[i] = fixedY;
        win->itemSlideDelay[i] = i * 2;
        win->itemCurrentX[i] = x;
        win->itemSlideState[i] = active;
        win->itemSlideDuration[i] = distance;
        if (sysGetFrameInterval() != 0) {
            win->itemSlideDelay[i] /= 2;
        }
        win->itemFrames[i] = 8;
        win->itemSlideDistanceX[i] = width;
        if (sysGetFrameInterval() != 0) {
            win->itemFrames[i] /= 2;
        }
        duration = win->itemFrames[i];
        dy = win->itemTargetY[i] - win->itemCurrentY[i];
        dx = win->itemTargetX[i] - win->itemCurrentX[i];
        stepY = dy / duration;
        stepX = dx / duration;
        ++i;
        y += 19;
        win->itemStepY[row] = stepY;
        win->itemStepX[row] = stepX;
    } while (i < win->state);
    btlOrderMenuSaveAndStart();
    btlOrderMenuBuildListArg1(0);
    btlOrderMenuCurMove->yFixed = 76 << 16;
    btlOrderMenuCurMove->valueE = 76 << 16;
    menuStartSideBarMoveIn();
}
#else
INCLUDE_ASM(btlCmdMenuFormationInit);
#endif

void btlCmdMenuFormationDraw(menuWin_t *win)
{
    struct {
        btlCmdMenuFormationLabels_t text;
        btlCmdMenuFormationLabels_t help;
    } labels;
    s32 i;
    s32 count;
    s32 cursor;

    if (win->shown == 0) {
        return;
    }
    menuDrawRect(33, 0, 0, 480, 272, 0x80000000, 0x80000000, 0x80000000, 0x80000000);
    cursor = win->cursor;
    labels.help.encoded = btlCmdMenuFormationDrawValueB.encoded;
    menuDrawHelpBarPlain(btlCmdMenuFormationHelpLabel, 0, 0, labels.help.items[cursor]);
    drawButtonPrompt(20, 335, 6, 23);
    drawButtonPrompt(20, 383, 6, 0);
    drawButtonPrompt(20, 431, 6, 1);
    count = win->state;
    labels.text.encoded = btlCmdMenuFormationTexts.encoded;
    for (i = 0; i < count; i++) {
        s32 x = win->itemCurrentX[i] >> 16;
        s32 y = win->itemCurrentY[i] >> 16;
        s32 disabled;
        s32 style;
        s32 progress;
        if (i == win->cursor) {
            disabled = win->itemDisabled[i];
            style = disabled ? 4 : 2;
        } else {
            disabled = win->itemDisabled[i];
            style = disabled == 0;
        }
        progress = ((win->itemTargetX[i] >> 16) - x) * 100 / win->itemSlideDistanceX[i];
        if (progress < 51) {
            s32 opacity = 100 - progress * 2;
            btlDrawChoicePanel(win, style, 26, x, y, 102, 16, labels.text.items[i], 9, 0, opacity, disabled, 0);
            count = win->state;
        }
    }
    btlOrderMenuDrawFormation(win);
}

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

void btlCmdMenuFusionUpdate(menuWin_t *win)
{
    btlCmdMenuPersonaWork_t *persona;
    s32 i;

    btlFusionCondUpdateBattle();
    if (menuWinCheckDecide(win, 0, 0)) {
        if (btlFusionCondWork->index == -10) {
            sndPlaySe(0, 4);
            return;
        }
        sndPlaySe(0, 0);
        menuRunFlashSync(&win->list.pressFlash);
        win->active = 0;
        if (!btlCmdMenuFusionUpdateFlagB) {
            btlFusionCondWork_t *cond = btlFusionCondWork;
            btlWork_t *work = btlWork;
            work->fusionCondSpellsIndex = cond->fusionCondSpellsIndex;
            work->fusionCondScrollX = cond->scrollX;
        }
        menuWinOpen(win->index, j_btlFusionCondResetLayout, btlCmdMenuFusionSlideUpdate,
                    btlCmdMenuFusionDrawHelp);
        return;
    }
    if (!menuCheckCancel(NULL, 0, 1))
        return;
    if (!btlCmdMenuFusionUpdateFlagB) {
        win->active = 0;
        menuWinOpen(win->index - 1, btlCmdMenuTopInit, btlCmdMenuTopWaitOpen, btlCmdMenuTopDraw);
        btlFusionCondWorkFree();
        menuStartSideBarMoveIn();
        return;
    }
    btlCmdMenuFusionUpdateFlagB = 0;
    {
        const btlCmdMenuFusionUpdateWork_t *saved = btlWork->fusionConfirm;
        u32 orderAddress = (u32)&btlCmdMenuWork.order;
        memcpy((s8 *)orderAddress, saved, sizeof(btlCmdMenuWork.order));
    }
    btlApplyUnitOrder();
    btlOrderMenuBuildListArg1(0);
    persona = btlCmdMenuPersonaWork;
    for (i = 0; i < 11; i++) {
        persona->recs[i].bufC = 0;
    }
    btlGetFusionWork(0);
    btlGetFusionWork(1);
    win->active = 0;
    menuWinOpen(win->index, btlCmdMenuFusionInitProcB, btlCmdMenuFusionWaitOpen,
                btlCmdMenuFusionDraw);
}

INCLUDE_ASM(btlDrawTargetCursor);

void btlCmdMenuItemTargetDraw(menuWin_t *menuWin)
{
    menuDrawHelpBarPlain(cmpConsumableTable, 0, 0, btlCmdMenuMesSelectTarget);
    drawButtonPrompt(0x14, 383, 6, 0);
    drawButtonPrompt(0x14, 431, 6, 1);
    btlDrawTargetCursor();
    btlDrawActionName();
}

static inline void btlTargetInfoVertex(GuVertexCV16 *vertex, u32 color, s16 x, s16 y)
{
    vertex->color = color;
    vertex->x = x;
    vertex->y = y;
    vertex->z = 0;
}

static inline s32 btlTargetInfoOffset(s32 value)
{
    if (sysGameWork.flags[0x1F] & 0x40000000) {
        return btlTargetInfoLayout_2[value];
    }
    if (sysGameWork.flags[0x20] & 2) {
        return btlTargetInfoLayout_0[value];
    }
    return btlTargetInfoLayout_1[value];
}

static inline __attribute__((always_inline)) void btlTargetInfoFlashQuad(GuVertexCV16 *quad, u32 color)
{
    drawCmd_t *cmd;

    quad[0].color = color;
    quad[1].color = color;
    quad[2].color = color;
    quad[3].color = color;
    cmd = drawCmdAlloc(0x13);
    cmd->layer = 0x13;
    cmd->type = -0x80;
    *drawCmdGetVertex(cmd, 0) = quad[0];
    *drawCmdGetVertex(cmd, 1) = quad[1];
    *drawCmdGetVertex(cmd, 2) = quad[2];
    *drawCmdGetVertex(cmd, 3) = quad[3];
}

#ifdef NON_MATCHING
/* 840 real diffs: remaining chart block layout, spill slots and scheduling; 22 data diffs */
void btlDrawTargetInfo(void)
{
    typedef struct {
        u32 outer;
        u32 inner;
    } EmotionColors;
    u32 redIcon, greenIcon, yellowIcon, blueIcon;
    s32 chartRightX, chartMidY, chartMidX, chartBottomY;
    s32 x, y, panelX, panelY;
    s32 opacity;
    u32 white, frame, blueFrame, blue;
    btlPartyRec_t *unit;
    btlCmdMenuUnitListEntry_t *entry;
    s32 selected = 0;
    s16 id = 0;
    s32 phase, pulse, arcana;
    s32 fadePhase;
    u8 pulseByte;
    u32 shadeAlpha, alpha, red, darkRed;
    u32 itemColor, personalityColor, flashColor, background;
    struct {
        GuVertexCV16 chartBottom[4];
        GuVertexCV16 trim[4];
        GuVertexCV16 chartBackground[4];
        GuVertexCV16 chartTop[4];
        GuVertexCV16 chartRight[4];
        GuVertexCV16 chartLeft[4];
        GuVertexCV16 divider[3][4];
    } vertices;
    EmotionColors colors[4], cappedColors[4];
    s32 top, right, left, bottom, limit;
    s32 capMask, cappedCount, i;
    s16 y1, y2, y16, offset;
    s32 chartOriginX, chartOriginY, chartLeftCenterX, chartTopCenterY;
    f32 chartX1, chartX2, chartY1, chartY2;

    btlWork->beginBattleMesCount++;
    opacity = (100 * (btlWork->selX >> 16) - 48000) / -203;
    shadeAlpha = (u32)(opacity * 230 / 100) << 24;
    alpha = (u32)(opacity * 255 / 100) << 24;
    white = alpha | 0xFFFFFF;
    red = shadeAlpha | 0x3C38D7;
    darkRed = shadeAlpha | 0x1E1AB9;
    frame = alpha | 0x1E1AB9;
    blue = shadeAlpha | 0x101160;
    blueFrame = alpha | 0x07084F;

    if (sysGetFrameInterval() != 0) {
        btlWork->beginBattleMesCount++;
    }
    if (btlWork->index == 0xFF) {
        return;
    }
    entry = btlCmdMenuUnitList;
    do {
        selected += entry->state != 0;
        entry++;
    } while (entry != btlCmdMenuUnitList + 10);
    /* Show one shared panel only if all selected targets have the same ID. */
    if (selected >= 2) {
        for (entry = btlCmdMenuUnitList; entry != btlCmdMenuUnitList + 10; entry++) {
            if (entry->state != 0) {
                unit = btlGetUnitRec(frmUnitWork->unit[(u8)entry->unitIndex].index);
                if (id == 0) {
                    id = unit->id;
                } else if (id != unit->id) {
                    return;
                }
            }
        }
    }

    unit = btlGetUnitRec(frmUnitWork->unit[(u8)btlWork->index].index);
    y = btlWork->selY >> 16;
    x = btlWork->selX >> 16;
    y1 = y + 1;
    fontDrawStr(datGetEnemyName(unit->id), x + 56, y1, 14, 14, 0x14, white, -1, 10);
    menuDrawRect(0x16, x + 51, y, 150, 18, shadeAlpha, shadeAlpha, shadeAlpha, shadeAlpha);
    menuDrawFrame(0x15, x, y, 200, 17, frame);
    menuDrawRect(0x16, x + 1, y1, 51, 17, red, red, red, red);
    y2 = y + 2;
    menuDrawRect(0x15, x + 10, y2, 34, 14, darkRed, darkRed, darkRed, darkRed);
    y16 = y + 16;
    vertices.trim[0].x = x + 11;
    vertices.trim[0].y = y2;
    vertices.trim[0].z = 0;
    vertices.trim[1].x = x + 8;
    vertices.trim[1].y = y + 5;
    vertices.trim[1].z = 0;
    vertices.trim[2].x = x + 11;
    vertices.trim[2].y = y16;
    vertices.trim[2].z = 0;
    vertices.trim[3].x = x + 8;
    vertices.trim[3].y = y + 13;
    vertices.trim[3].z = 0;
    vertices.trim[3].color = darkRed;
    vertices.trim[2].color = darkRed;
    vertices.trim[1].color = darkRed;
    vertices.trim[0].color = darkRed;
    drawCmdCreatePolyG4(0x15, vertices.trim);
    vertices.trim[0].x = x + 43;
    vertices.trim[0].y = y2;
    vertices.trim[0].z = 0;
    vertices.trim[1].x = x + 46;
    vertices.trim[1].y = y + 4;
    vertices.trim[1].z = 0;
    vertices.trim[2].x = x + 43;
    vertices.trim[2].y = y16;
    vertices.trim[2].z = 0;
    vertices.trim[3].x = x + 46;
    vertices.trim[3].y = y + 14;
    vertices.trim[3].z = 0;
    vertices.trim[3].color = darkRed;
    vertices.trim[2].color = darkRed;
    vertices.trim[1].color = darkRed;
    vertices.trim[0].color = darkRed;
    drawCmdCreatePolyG4(0x15, vertices.trim);

    if (gwGetMoneyCalc(unit->id) != 0) {
        phase = (u32)btlWork->beginBattleMesCount % 60;
        fadePhase = phase - 20;
        if (phase < 20) {
            pulse = phase * 127 / 20 + 128;
        } else {
            pulse = fadePhase * -127 / 40 + 255;
        }
        pulseByte = pulse;
        if (pulse >= 256) {
            pulseByte = 255;
        }
        pulse = opacity * pulseByte;
        flashColor = ((u32)(pulse / 100) << 24) | 0xFFFFFF;
        drawCmdCreateSprite(0x6E, 0x14, flashColor, 0.0f, 0.0f, 38.0f, 14.0f, x + 8, y + 2);
    }
    if (btlWork->detail != 1) {
        return;
    }

    y = btlWork->selY >> 16;
    x = btlWork->selX >> 16;
    panelY = y + 19;
    menuDrawFrame(0x15, x, panelY, 49, 17, frame);
    menuDrawRect(0x16, x, panelY, 21, 18, red, red, red, red);
    menuDrawRect(0x16, x + 21, panelY, 29, 18, shadeAlpha, shadeAlpha, shadeAlpha, shadeAlpha);
    drawCmdCreateSprite(0x76, 0x14, white, 0.0f, 112.0f, 16.0f, 16.0f, x + 3, y + 20);
    menuDrawDigitChars((u8 *)sysSplitDigits(datGetEnemyRec(unit->id & 0xFFF)->level) + 1,
                      0x14, x + 27, panelY + 4, 2, 0, 1, white);

    y = btlWork->selY >> 16;
    x = btlWork->selX >> 16;
    panelX = x + 51;
    panelY = y + 19;
    menuDrawFrame(0x15, panelX, panelY, 149, 17, frame);
    menuDrawRect(0x16, panelX + 80, panelY, 70, 18, red, red, red, red);
    menuDrawRect(0x16, panelX, panelY, 79, 18, shadeAlpha, shadeAlpha, shadeAlpha, shadeAlpha);
    btlTargetInfoVertex(&vertices.divider[0][0], shadeAlpha, 79, 1);
    btlTargetInfoVertex(&vertices.divider[0][1], shadeAlpha, 79, 17);
    btlTargetInfoVertex(&vertices.divider[0][2], shadeAlpha, 86, 8);
    btlTargetInfoVertex(&vertices.divider[0][3], shadeAlpha, 86, 9);
    btlTargetInfoVertex(&vertices.divider[1][0], red, 79, 1);
    btlTargetInfoVertex(&vertices.divider[1][1], red, 86, 9);
    btlTargetInfoVertex(&vertices.divider[1][2], red, 86, 1);
    btlTargetInfoVertex(&vertices.divider[1][3], red, 86, 1);
    btlTargetInfoVertex(&vertices.divider[2][0], red, 79, 17);
    btlTargetInfoVertex(&vertices.divider[2][1], red, 86, 9);
    btlTargetInfoVertex(&vertices.divider[2][2], red, 86, 17);
    btlTargetInfoVertex(&vertices.divider[2][3], red, 86, 17);
    for (i = 0; i < 3; i++) {
        vertices.divider[i][0].x += panelX;
        vertices.divider[i][0].y += panelY;
        vertices.divider[i][1].x += panelX;
        vertices.divider[i][1].y += panelY;
        vertices.divider[i][2].x += panelX;
        vertices.divider[i][2].y += panelY;
        vertices.divider[i][3].x += panelX;
        vertices.divider[i][3].y += panelY;
    }
    drawCmdCreatePolyG4(0x15, vertices.divider[0]);
    drawCmdCreatePolyG4(0x15, vertices.divider[1]);
    drawCmdCreatePolyG4(0x15, vertices.divider[2]);
    drawCmdCreateSprite(0x8E, 0x14, white, 0.0f, 0.0f, 13.0f, 13.0f, x + 140, y + 22);
    itemColor = alpha | 0x080A75;
    drawCmdCreateSprite(0x2D, 0x14, itemColor, 120.0f, 0.0f, 8.0f, 12.0f, x + 154, y + 23);
    arcana = datGetArcana(unit->id, 0);
    if (arcana < 34) {
        fontDrawStr(datGetName(0x13, arcana), panelX + 5, panelY + 1, 14, 14, 0x15, white, -1, 5);
        s32 items = gwGetItemCount(comGetArcana(unit->id) | 0x2000);
        menuDrawDigitChars((u8 *)sysSplitDigits(items) + 2, 0x14, panelX + 115, panelY + 4, 3, 0, 1, itemColor);
    } else {
        fontDrawStr(datGetName(0x15, 11), panelX + 33, panelY + 1, 14, 14, 0x15, white, -1, 5);
        menuDrawDigitChars((u8 *)sysSplitDigits(0) + 2, 0x14, panelX + 115, panelY + 4, 3, 0, 1, itemColor);
    }

    y = btlWork->selY >> 16;
    x = btlWork->selX >> 16;
    panelY = y + 38;
    menuDrawFrame(0x15, x, panelY, 200, 17, blueFrame);
    menuDrawRect(0x16, x, panelY, 52, 18, blue, blue, blue, blue);
    menuDrawRect(0x16, x + 52, panelY, 149, 18, shadeAlpha, shadeAlpha, shadeAlpha, shadeAlpha);
    personalityColor = alpha | 0x4548A0;
    drawCmdCreateSprite(0x78, 0x14, personalityColor, 0.0f, 0.0f, 32.0f, 16.0f, x + 10, y + 39);
    btlDrawTargetPersonality(btlWork->personality, x + 56, y + 39, unit->id, 0x14, personalityColor);

    x = btlWork->selX >> 16;
    y = btlWork->selY >> 16;
    drawCmdCreateSprite(0x90, 0x16, white, 0.0f, 0.0f, 79.0f, 79.0f, x + 122, y + 57);
    chartX1 = x + 124;
    chartY1 = y + 59;
    redIcon = alpha | 0x1900E1;
    drawCmdCreateSprite(0x8F, 0x15, redIcon, 0.0f, 0.0f, 32.0f, 32.0f, chartX1, chartY1);
    chartX2 = x + 167;
    greenIcon = alpha | 0x00FF6C;
    drawCmdCreateSprite(0x8F, 0x15, greenIcon, 32.0f, 0.0f, 32.0f, 32.0f, chartX2, chartY1);
    chartY2 = y + 102;
    yellowIcon = alpha | 0x00E4FF;
    drawCmdCreateSprite(0x8F, 0x15, yellowIcon, 64.0f, 0.0f, 32.0f, 32.0f, chartX1, chartY2);
    blueIcon = alpha | 0xFF5A00;
    drawCmdCreateSprite(0x8F, 0x15, blueIcon, 96.0f, 0.0f, 32.0f, 32.0f, chartX2, chartY2);

    chartOriginY = (btlWork->selY >> 16) + 66;
    chartOriginX = (btlWork->selX >> 16) + 131;
    background = (u32)(opacity * 128 / 100) << 24;
    chartMidY = (s16)(chartOriginY + 31);
    chartLeftCenterX = (s16)(chartOriginX + 30);
    chartRightX = (s16)(chartOriginX + 61);
    chartTopCenterY = (s16)(chartOriginY + 30);
    chartMidX = (s16)(chartOriginX + 31);
    chartBottomY = (s16)(chartOriginY + 61);
    btlTargetInfoVertex(&vertices.chartBackground[0], background, chartLeftCenterX, chartOriginY);
    btlTargetInfoVertex(&vertices.chartBackground[1], background, chartRightX, chartTopCenterY);
    btlTargetInfoVertex(&vertices.chartBackground[2], background, chartOriginX, chartMidY);
    btlTargetInfoVertex(&vertices.chartBackground[3], background, chartMidX, chartBottomY);
    drawCmdCreatePolyG4(0x15, vertices.chartBackground);

    top = btlWork->countB[2];
    right = btlWork->countB[1];
    bottom = btlWork->countB[3];
    left = btlWork->countB[0];
    limit = emtGetEmotionMax() + 1;
    if (comCheckUnitSelectable((s8)btlWork->index) == 1) {
        goto classifyEmotions;
    }
    {
        const s32 *rect = btlTargetInfoRects[btlWork->index];
        bottom = rect[3];
        top = rect[2];
        right = rect[1];
        left = rect[0];
    }
classifyEmotions:
    capMask = top >= limit;
    if (right >= limit) {
        capMask |= 2;
    }
    if (left >= limit) {
        capMask |= 4;
    }
    if (bottom >= limit) {
        capMask |= 8;
    }
    colors[0].outer = alpha;
    colors[0].inner = redIcon;
    colors[1].outer = alpha;
    colors[1].inner = greenIcon;
    colors[2].outer = alpha;
    colors[2].inner = yellowIcon;
    colors[3].outer = alpha;
    colors[3].inner = blueIcon;
    cappedCount = 0;
    for (i = 0; i < 4; i++) {
        if ((capMask >> i) & 1) {
            cappedColors[cappedCount].outer = colors[i].outer;
            cappedColors[cappedCount].inner = colors[i].inner;
            cappedCount++;
        }
    }
    /* At the cap, cycle the whole chart through the capped emotions' colors. */
    if (capMask != 0) {
        s32 cycleCount = cappedCount > 1 ? cappedCount : 1;
        EmotionColors color = cappedColors[((u32)btlWork->beginBattleMesCount / 60) % (u32)cycleCount];

        EmotionColors *cursor = colors;
        do {
            cursor->outer = color.outer;
            cursor->inner = color.inner;
        } while (++cursor != colors + 4);
        top = right = left = bottom = limit;
    }
    phase = (u32)btlWork->beginBattleMesCount % 60;
    fadePhase = phase - 30;
    if (phase < 30) {
        pulse = phase * 179 / 30;
    } else {
        pulse = 179 - fadePhase * 179 / 30;
    }
    pulseByte = pulse;
    if (pulse >= 256) {
        pulseByte = 255;
    }
    pulse = opacity * pulseByte;
    flashColor = ((u32)(pulse / 100) << 24) | 0xFFFFFF;

    btlTargetInfoVertex(&vertices.chartTop[0], colors[0].outer, chartLeftCenterX, chartOriginY + 1);
    btlTargetInfoVertex(&vertices.chartTop[1], colors[0].outer, chartOriginX + 1, chartTopCenterY);
    btlTargetInfoVertex(&vertices.chartTop[2], colors[0].inner, chartLeftCenterX, chartTopCenterY);
    btlTargetInfoVertex(&vertices.chartTop[3], colors[0].inner, chartLeftCenterX, chartTopCenterY);
    offset = btlTargetInfoOffset(top);
    vertices.chartTop[2].x -= offset;
    vertices.chartTop[2].y -= offset;
    vertices.chartTop[3].x -= offset;
    vertices.chartTop[3].y -= offset;
    drawCmdCreatePolyG4(0x14, vertices.chartTop);
    if (capMask != 0) {
        btlTargetInfoFlashQuad(vertices.chartTop, flashColor);
    }

    btlTargetInfoVertex(&vertices.chartRight[0], colors[1].outer, chartMidX, chartOriginY);
    btlTargetInfoVertex(&vertices.chartRight[1], colors[1].outer, chartRightX, chartTopCenterY);
    btlTargetInfoVertex(&vertices.chartRight[2], colors[1].inner, chartMidX, chartTopCenterY);
    btlTargetInfoVertex(&vertices.chartRight[3], colors[1].inner, chartMidX, chartTopCenterY);
    offset = btlTargetInfoOffset(right);
    vertices.chartRight[2].x += offset;
    vertices.chartRight[2].y -= offset;
    vertices.chartRight[3].x += offset;
    vertices.chartRight[3].y -= offset;
    drawCmdCreatePolyG4(0x14, vertices.chartRight);
    if (capMask != 0) {
        btlTargetInfoFlashQuad(vertices.chartRight, flashColor);
    }

    btlTargetInfoVertex(&vertices.chartLeft[0], colors[2].outer, chartOriginX + 1, chartMidY);
    btlTargetInfoVertex(&vertices.chartLeft[1], colors[2].outer, chartLeftCenterX, chartOriginY + 60);
    btlTargetInfoVertex(&vertices.chartLeft[2], colors[2].inner, chartLeftCenterX, chartMidY);
    btlTargetInfoVertex(&vertices.chartLeft[3], colors[2].inner, chartLeftCenterX, chartMidY);
    offset = btlTargetInfoOffset(left);
    vertices.chartLeft[2].x -= offset;
    vertices.chartLeft[2].y += offset;
    vertices.chartLeft[3].x -= offset;
    vertices.chartLeft[3].y += offset;
    drawCmdCreatePolyG4(0x14, vertices.chartLeft);
    if (capMask != 0) {
        btlTargetInfoFlashQuad(vertices.chartLeft, flashColor);
    }

    btlTargetInfoVertex(&vertices.chartBottom[0], colors[3].outer, chartRightX, chartMidY);
    btlTargetInfoVertex(&vertices.chartBottom[1], colors[3].outer, chartMidX, chartBottomY);
    btlTargetInfoVertex(&vertices.chartBottom[2], colors[3].inner, chartMidX, chartMidY);
    btlTargetInfoVertex(&vertices.chartBottom[3], colors[3].inner, chartMidX, chartMidY);
    offset = btlTargetInfoOffset(bottom);
    vertices.chartBottom[2].x += offset;
    vertices.chartBottom[2].y += offset;
    vertices.chartBottom[3].x += offset;
    vertices.chartBottom[3].y += offset;
    drawCmdCreatePolyG4(0x14, vertices.chartBottom);
    if (capMask != 0) {
        btlTargetInfoFlashQuad(vertices.chartBottom, flashColor);
    }
}
#else
INCLUDE_ASM(btlDrawTargetInfo);
#endif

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

#ifdef NON_MATCHING
/* Y-step store scheduled before the second division in both frame-rate paths (8 words differ) */
void comPartyChoiceWinInit(menuWin_t *win)
{
    s32 targetX = 4 * 65536;
    s32 startX = -98 * 65536;
    s32 slideState = 1;
    s32 duration = 8 * 65536;
    s32 distance = 102;
    s32 y = 33;
    s32 i = 0;
    s32 cursor = (s8)btlGetPartyBuf()->cursor;

    win->state = 4;
    win->cursor = cursor;
    do {
        s32 posY = y << 16;
        s32 stepY, stepX;
        s32 dy, dx;
        s32 row = i;
        win->itemTargetX[i] = targetX;
        win->itemTargetY[i] = posY;
        win->itemCurrentY[i] = posY;
        win->itemSlideDelay[i] = i * 2;
        win->itemCurrentX[i] = startX;
        win->itemSlideState[i] = slideState;
        win->itemSlideDuration[i] = duration;
        if (sysGetFrameInterval() != 0) {
            win->itemSlideDelay[i] /= 2;
        }
        win->itemFrames[i] = 8;
        win->itemSlideDistanceX[i] = distance;
        if (sysGetFrameInterval() != 0) {
            win->itemFrames[i] /= 2;
        }
        dy = win->itemTargetY[i] - win->itemCurrentY[i];
        dx = win->itemTargetX[i] - win->itemCurrentX[i];
        stepY = dy / win->itemFrames[i];
        stepX = dx / win->itemFrames[i];
        ++i;
        y += 20;
        win->itemStepY[row] = stepY;
        win->itemStepX[row] = stepX;
    } while (i < win->state);

    if (menuBarMoves[0].y != 0 || menuBarMoves[0].toY != 0) {
        menuStartBarMoveIn();
    }
    btlWork->selMove.dstY = 25 << 16;
    btlWork->selMove.dstX = 277 << 16;
    btlWork->selMove.state = 1;
    btlWork->selMove.delay = 0;
    btlWork->selWinState = 0;
}
#else
INCLUDE_ASM(comPartyChoiceWinInit);
#endif

#ifdef NON_MATCHING
/* Loop layout, scheduling and register allocation differ (59 aligned words). */
void btlPartySelWinInit(menuWin_t *win)
{
    btlGetPartyBufWork_t *party = btlGetPartyBuf();
    s32 count;

    win->cursor = (s8)party->cursor;
    count = (s8)party->state - 1;
    win->state = count;
    if (__builtin_expect(count > 0, 0)) {
        s32 targetX = 4 * 65536;
        s32 startX = -98 * 65536;
        s32 slideState = 1;
        s32 duration = 8 * 65536;
        s32 distance = 102;
        s32 y = 33;
        s32 i = 0;
        do {
            s32 posY = y << 16;
            s32 stepY, stepX;
            s32 dy, dx;
            s32 currentY, targetY, currentX, endX;
            s32 row = i;
            s32 frames, interval;

            win->itemTargetX[i] = targetX;
            win->itemTargetY[i] = posY;
            win->itemCurrentY[i] = posY;
            win->itemSlideDelay[i] = i * 2;
            win->itemCurrentX[i] = startX;
            win->itemSlideState[i] = slideState;
            win->itemSlideDuration[i] = duration;
            if (sysGetFrameInterval() != 0) {
                win->itemSlideDelay[i] /= 2;
            }
            win->itemFrames[i] = 8;
            win->itemSlideDistanceX[i] = distance;
            interval = sysGetFrameInterval();
            frames = win->itemFrames[i];
            if (__builtin_expect(interval != 0, 0)) {
                frames /= 2;
                win->itemFrames[i] = frames;
            }
            currentY = win->itemCurrentY[i];
            targetY = win->itemTargetY[i];
            endX = win->itemTargetX[i];
            currentX = win->itemCurrentX[i];
            dy = targetY - currentY;
            dx = endX - currentX;
            stepY = dy / frames;
            stepX = dx / frames;
            if (party->entries[i].flags & 8) {
                win->itemDisabled[i] = slideState;
            } else {
                win->itemDisabled[i] = 0;
            }
            ++i;
            y += 19;
            win->itemStepY[row] = stepY;
            win->itemStepX[row] = stepX;
        } while (i < win->state);
    }
    btlWork->panelAlpha = 255;
    btlWork->partyPanelFadeFlag = 1;
    btlWork->menuWin = win;
    if (menuBarMoves[0].y != 0 || menuBarMoves[0].toY != 0) {
        menuStartBarMoveIn();
    }
    btlWork->selMove.dstY = 25 << 16;
    btlWork->selMove.dstX = 277 << 16;
    btlWork->selMove.state = 1;
    btlWork->selMove.delay = 0;
    btlWork->selWinState = 0;
}
#else
INCLUDE_ASM(btlPartySelWinInit);
#endif

#ifdef NON_MATCHING
/* Saved-register allocation, loop branch operand order, and merged second epilogue (24 aligned words differ) */
void btlCmdMenuOpenTop(void)
{
    frmCmdArgs_t args;
    s32 i = 0;
    s8 *next;
    s8 *cursor;
    btlWork_t *work = btlWork;
    s32 unit;
    s32 allowed;
    u16 flags;

    if (__builtin_expect(work->cmdMenuOpenFlag == 0, 0)) {
        sndPlaySe(0, 0x100);
    }
    btlWork->cmdMenuOpenFlag = 0;
    btlSaveActOrder();
    btlCmdMenuOpenTopProc();
    btlCmdMenuResetTarget();

    next = btlCmdMenuWork.order;
    do {
        s32 index = *next;
        u32 unitIndex = index & 255;
        btlWork_t *battle = btlWork;
        ++next;
        if (battle->memberState[index] != 6) {
            battle->memberState[index] = frmUnitWork->unit[unitIndex].cmd;
        }
    } while (++i != sizeof(btlCmdMenuWork.order));

    cursor = btlCmdMenuWork.order;
    do {
        unit = *cursor;
        flags = frmUnitWork->unit[unit & 255].unitsFlags;
        if (__builtin_expect((flags & 0x1F) == 3, 0)) {
            if (!(flags & 0x20)) {
                args.unit = unit;
                args.mode = 0;
                args.skillTargetSide = 0;
                allowed = frmCheckUnitCmdAllowed(&args);
                if ((u32)allowed == 1) {
                    btlWork->cmdAllowed[*cursor] = allowed;
                }
            }
        }
        ++cursor;
    } while (cursor != next);

    menuWinOpen(0, btlCmdMenuTopInit, btlCmdMenuTopWaitOpen, btlCmdMenuTopDraw);
    if (__builtin_expect(menuBarMoves[0].y >= 0, 1)) {
        menuStartSideBarMoveIn();
    } else {
        menuStartBarMoveIn();
    }
}
#else
INCLUDE_ASM(btlCmdMenuOpenTop);
#endif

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

#ifdef NON_MATCHING
/* Fusion loop induction/address hoisting, register saves and repeat-arm scheduling (132 positional words differ) */
void btlContactEndLoad(menuWin_t *win)
{
    btlWork_t *work;
    u32 flags;
    s32 mode;
    s32 i;
    u8 groupIndex;
    s32 menuIndex;
    btlCmdMenuPersonaWork_t *personaWork;
    u8 *member;
    btlFusionGroup_t *group;
    u8 memberIndex;
    btlWork_t *memberWork;

    if (menuWinCheckDecide(win, 0, 1)) {
        menuGetBlinkColorWait(win);
        work = btlWork;
        flags = work->pos | 0x80;
        work->pos = flags;
        mode = flags & 0xF;
        if (mode == 0)
            goto openFusion;
        if (mode == 1)
            goto nextMember;
clearHighlight:
        personaWork = btlCmdMenuPersonaWork;
        i = 0;
        do {
            personaWork->recs[i].bufC = 0;
        } while (++i != 11);
        return;
    }
    if (!sysPadGetRepeatBits(0x10))
        goto moveDown;
    sndPlaySe(0, 2);
    btlWork->pos = (btlWork->pos + 1) & 1;
    return;

moveDown:
    if (!sysPadGetRepeatBits(0x40))
        return;
    sndPlaySe(0, 2);
    btlWork->pos = (btlWork->pos + 1) & 1;
    return;

openFusion:
    win->active = 0;
    menuWinOpen(win->index - 1, btlCmdMenuFusionDrawProc, btlCmdMenuFusionWaitOpen, btlCmdMenuFusionDraw);
    goto clearHighlight;

nextMember:
    btlCmdMenuNextMember(win, 0, 1);
    groupIndex = 0;
testGroup:
    if (__builtin_expect(btlGetFusionWorkGet(groupIndex) != 0, 0))
        goto useGroup;
nextGroup:
    if (++groupIndex != 2)
        goto testGroup;
    btlFusionCondWorkFree();
    goto clearHighlight;

useGroup:
    menuIndex = btlGetFusionWorkGetB(groupIndex);
    if (((sysGameWork.fusionMenuBuf[menuIndex] >> 1) & 3) != 2)
        goto nextGroup;
    group = &sysGameWork.fusion.group[groupIndex];
    member = group->member;
    i = 0;
    if (group->count > 0)
        goto checkMember;
    goto resetGroup;

nextMemberInGroup:
    if (i >= group->count)
        goto resetGroup;
checkMember:
    memberIndex = *member++;
    memberWork = btlWork;
    i++;
    if (memberWork->memberState[memberIndex] == 5)
        memberWork->memberState[memberIndex] = 1;
    goto nextMemberInGroup;

resetGroup:
    btlGetFusionWork(groupIndex);
    goto nextGroup;
}
#else
INCLUDE_ASM(btlContactEndLoad);
#endif

INCLUDE_ASM(btlContactEnd);
INCLUDE_ASM(btlFusionListUpdate);
INCLUDE_ASM(btlCmdMenuMemberUpdate);
INCLUDE_ASM(btlCmdMenuTopUpdateInput);

#ifdef NON_MATCHING
/* paired bar-position comparison register allocation (6 words differ) */
void btlCmdMenuFormationUpdate(menuWin_t *win)
{
    if (win->input != 0) {
        s32 parent = win->index - 1;
        if (menuWinCheckDecide(win, 1, 1)) {
            if (win->cursor == 0) {
                btlCmdMenuFormationUpdateValueB = 0;
                return;
            }
            btlCmdMenuFormationUpdateValueB = 1;
            return;
        }
        if (menuCheckCancel(win, 0, 1)) {
            win->active = 0;
            menuWinOpen(parent, btlCmdMenuTopInit, btlCmdMenuTopWaitOpen, btlCmdMenuTopDraw);
            menuStartSideBarMoveIn();
            return;
        }
        if (sysPadCheckTrigger(0x1000)) {
            menuPartyPanels_t *status;
            s32 count;
            menuSetPartyStatusShownProc();
            if (menuBarMoves[0].y != -24 * 65536 || menuBarMoves[0].toY != menuBarMoves[0].y) {
                menuStartBarMoveOut();
            }
            while (menuUpdateBarMoves()) {
                sysWaitFrame(0);
            }
            win->active = 0;
            menuGetWin(0)->active = 0;
            btlSetPartyHighlight(-1);
            status = menuGetBattlePartyStatus(0);
            count = 5;
            do {
                --count;
                status->highlightPanel = 0;
                status++;
            } while (count != 0);
            btlSetActTurnFlagProc(0);
            sndPlaySe(0, 0);
            btlInitCmdMarks();
            btlCheckEffectSkip();
            if (btlEffectSkipOn) {
                btlSetEffectSeen(1);
            } else {
                btlClearEffectSeen(1);
            }
            btlCheckEffectSkip();
            btlFreeLoadBufsProc();
            btlQueueFree();
            btlPhase = 1;
            return;
        }
        menuWinResetCursorRepeat(win);
    }
}
#else
INCLUDE_ASM(btlCmdMenuFormationUpdate);
#endif

INCLUDE_ASM(btlCmdMenuTopUpdate);
INCLUDE_ASM(btlEffectSkipStop);
INCLUDE_ASM(comPselWinCloseWait);

#ifdef NON_MATCHING
/* 51 aligned diffs: movement registers, paired division schedule, and the zero-step branch. */
void comPselWinCloseWaitProc(menuWin_t *win)
{
    s32 busy = comPselWinCloseMove(btlWork);
    btlWork_t *work;

    busy |= menuUpdateBarMoves();
    busy |= drawButtonPromptProc(menuGetWin(0), -90);
    work = btlWork;
    if (work->panelAlpha != 0) {
        work->panelAlpha -= 64;
        if (work->panelAlpha < 0) {
            work->panelAlpha = 0;
        }
    } else {
        work->partyPanelFadeFlag = 0;
        if (!busy) {
            menuWinSetUpdate(win->index, btlWinUpdateNop);
        }
    }
}
#else
INCLUDE_ASM(comPselWinCloseWaitProc);
#endif

INCLUDE_ASM(comOpenPartyChoiceWinWait);
INCLUDE_ASM(comOpenPartyChoiceWinProc);
INCLUDE_ASM(comOpenPartyChoiceWin);

#ifdef NON_MATCHING
/* 53 aligned differences: movement register allocation, divide scheduling, and cold clamp branches */
void comOpenPartyChoiceWinRun(menuWin_t *win)
{
    s32 prompt = drawButtonPromptProc(menuGetWin(0), -90);
    btlWork_t *work = btlWork;
    struct btlSelMove_tag *move = &work->selMove;
    s32 busy;
    s32 x, y, dstX, dstY;
    s32 stepX, stepY, newX, newY;
    s32 done, delay;

    switch (move->state) {
    case 1: {
        s32 initY = move->y;
        s32 initX = work->selX;
        move->stepX = (move->dstX - initX) / 5;
        move->stepY = (move->dstY - initY) / 5;
        move->state = 2;
        busy = 1;
        break;
    }
    case 2:
        goto stepMove;
    default:
        busy = 0;
        break;
    }
updateBars:
    busy |= prompt;
    busy |= menuUpdateBarMoves();
    if (!busy) {
        menuWinSetUpdate(win->index, btlContactStartProc);
    }
    return;

stepMove:
    delay = move->delay;
    if (delay != 0) {
        goto waitDelay;
    }
    dstX = move->dstX;
    x = work->selX;
    if ((dstX >> 16) == (x >> 16)) {
        done = 1;
        goto stepY;
    }
    stepX = move->stepX;
    newX = x + stepX;
    work->selX = newX;
    if (stepX <= 0) {
        goto nonpositiveX;
    }
    done = 0;
    if (newX > dstX) {
        goto clampX;
    }
stepY:
    y = move->y;
    dstY = move->dstY;
    if ((dstY >> 16) == (y >> 16)) {
        done++;
        goto finish;
    }
    stepY = move->stepY;
    newY = y + stepY;
    move->y = newY;
    if (stepY <= 0) {
        goto nonpositiveY;
    }
    if (dstY < newY) {
        goto clampY;
    }
finish:
    busy = 1;
    if (done == 2) {
        move->x = dstX;
        move->y = dstY;
        move->state = 0;
    }
    goto updateBars;

waitDelay:
    move->delay = delay - 1;
    busy = 1;
    goto updateBars;

nonpositiveX:
    done = 0;
    if (stepX == 0 || newX >= dstX) {
        goto stepY;
    }
clampX:
    done = 1;
    move->x = dstX;
    goto stepY;

nonpositiveY:
    if (stepY == 0 || newY >= dstY) {
        goto finish;
    }
clampY:
    done++;
    move->y = dstY;
    goto finish;
}
#else
INCLUDE_ASM(comOpenPartyChoiceWinRun);
#endif

INCLUDE_ASM(btlContactStartProc);
INCLUDE_ASM(btlContactStart);
INCLUDE_ASM(btlPartySelWinUpdateProc);
INCLUDE_ASM(btlPartySelWinUpdate);

#ifdef NON_MATCHING
/* Paired division schedule, movement register allocation, and cold delay/clamp layout differ (69 words off) */
void btlPartySelWinUpdateRun(s32 unused)
{
    btlWork_t *work = btlWork;
    struct btlSelMove_tag *move;
    s32 x, y, dstX, dstY;
    s32 stepX, stepY;
    s32 done;
    s32 delay;

    work->kind = 8;
    work->infoMes = 0;
    sysCallbackRemove(btlInfoBarDraw);
    sysCallbackAdd(btlInfoBarDraw, 0);
    btlWork->selDstX = btlWork->selX = 480 << 16;
    sysWaitFrame(50);
    sysCallbackRemove(btlInfoBarDraw);
    work = btlWork;
    work->selDstX = 277 << 16;
    work->selState = 1;
    work->selDelay = 0;

dispatch:
    move = &work->selMove;
    switch (move->state) {
    case 1:
        btlCmdMenuAnalyzeInitMove(move, work->selX);
        break;
    case 2:
        goto stepMove;
    default:
        return;
    }
wait:
    sysWaitFrame(0);
    work = btlWork;
    goto dispatch;

stepMove:
    delay = move->delay;
    if (delay != 0) {
        move->delay = delay - 1;
        sysWaitFrame(0);
        work = btlWork;
        goto dispatch;
    }

    x = work->selX;
    dstX = move->dstX;
    done = 1;
    if ((dstX >> 16) == (x >> 16)) {
        goto stepY;
    }
    stepX = move->stepX;
    x += stepX;
    work->selX = x;
    if (stepX <= 0) {
        goto nonpositiveX;
    }
    done = 0;
    if (x > dstX) {
        goto snapX;
    }
stepY:
    y = move->y;
    dstY = move->dstY;
    if ((dstY >> 16) == (y >> 16)) {
        done++;
        goto finish;
    }
    stepY = move->stepY;
    y += stepY;
    move->y = y;
    if (stepY <= 0) {
        goto nonpositiveY;
    }
    if (dstY >= y) {
        goto finish;
    }
    done++;
    move->y = dstY;
finish:
    if (done != 2) {
        goto wait;
    }
    move->x = dstX;
    move->y = dstY;
    move->state = 0;
    sysWaitFrame(0);
    work = btlWork;
    goto dispatch;

nonpositiveX:
    done = 0;
    if (stepX == 0 || x >= dstX) {
        goto stepY;
    }
snapX:
    done = 1;
    move->x = dstX;
    goto stepY;

nonpositiveY:
    if (stepY == 0 || y >= dstY) {
        goto finish;
    }
    move->y = dstY;
    done++;
    goto finish;
}
#else
INCLUDE_ASM(btlPartySelWinUpdateRun);
#endif

#ifdef NON_MATCHING
/* 51 words differ: fixed-point step scheduling, scratch registers and cold delay-block order */
void comEselWinDecideConfigRun(char kind, s16 message)
{
    btlWork_t *work;
    struct btlSelMove_tag *move;
    s32 state;
    s32 x, y, dstX, dstY;
    s32 stepX, stepY;
    s32 newX, newY;
    s32 done;
    s32 delay;

    sndPlaySe(0, 4);
    while (btlCameraCheckBusy() == 1) {
        btlUpdateFrame();
    }
    work = btlWork;
    work->kind = kind;
    work->infoMes = message;
    sysCallbackRemove(btlInfoBarDraw);
    sysCallbackAdd(btlInfoBarDraw, 0);
    btlWork->selDstX = btlWork->selX = 480 << 16;
    sysWaitFrame(75);
    sysCallbackRemove(btlInfoBarDraw);
    work = btlWork;
    work->selDstX = 277 << 16;
    work->selState = 1;
    work->selDelay = 0;

dispatch:
    move = &work->selMove;
    state = move->state;
    switch (state) {
    case 1: {
        s32 initY = move->y;
        s32 initX = work->selX;
        move->state = 2;
        move->stepX = (move->dstX - initX) / 5;
        move->stepY = (move->dstY - initY) / 5;
        break;
    }
    case 2:
        goto stepMove;
    default:
        return;
    }
wait:
    sysWaitFrame(0);
    work = btlWork;
    goto dispatch;

stepMove:
    delay = move->delay;
    if (delay != 0) {
        goto waitDelay;
    }
    x = work->selX;
    dstX = move->dstX;
    if ((dstX >> 16) == (x >> 16)) {
        done = 1;
        goto stepY;
    }
    stepX = move->stepX;
    newX = x + stepX;
    work->selX = newX;
    if (stepX <= 0) {
        goto nonpositiveX;
    }
    done = 0;
    if (newX > dstX) {
        goto clampX;
    }
stepY:
    y = move->y;
    dstY = move->dstY;
    if ((dstY >> 16) == (y >> 16)) {
        done++;
        goto finish;
    }
    stepY = move->stepY;
    newY = y + stepY;
    move->y = newY;
    if (stepY > 0) {
        if (dstY < newY) {
            goto clampY;
        }
    } else {
        goto nonpositiveY;
    }
finish:
    if (done != 2) {
        goto wait;
    }
    move->x = dstX;
    move->y = dstY;
    move->state = 0;
    sysWaitFrame(0);
    work = btlWork;
    goto dispatch;

waitDelay:
    move->delay = delay - 1;
    sysWaitFrame(0);
    work = btlWork;
    goto dispatch;

nonpositiveX:
    done = 0;
    if (stepX == 0 || newX >= dstX) {
        goto stepY;
    }
clampX:
    done = 1;
    move->x = dstX;
    goto stepY;

nonpositiveY:
    if (stepY == 0 || newY >= dstY) {
        goto finish;
    }
clampY:
    done++;
    move->y = dstY;
    goto finish;
}
#else
INCLUDE_ASM(comEselWinDecideConfigRun);
#endif

#ifdef NON_MATCHING
/* Fixed-point step scheduling and register allocation (62 words differ) */
void btlCmdMenuAnalyzeUpdate(menuWin_t *win)
{
    btlWork_t *work = btlWork;
    struct btlSelMove_tag *move = &work->selMove;

    switch (move->state) {
    case 1:
        btlCmdMenuAnalyzeInitMove(move, work->selX);
        break;
    case 2: {
        s32 delay = move->delay;
        s32 x, y, dstX, dstY;
        u32 done = 0;

        if (delay != 0) {
            move->delay = delay - 1;
            break;
        }
        x = work->selX;
        dstX = move->dstX;
        if ((dstX >> 16) == (x >> 16)) {
            done++;
        } else {
            s32 step = move->stepX;
            s32 next = x + step;

            work->selX = next;
            if (step > 0) {
                if (next > dstX)
                    goto snapX;
            } else if (step != 0 && next < dstX) {
            snapX:
                done++;
                move->x = dstX;
            }
        }
        y = move->y;
        dstY = move->dstY;
        if ((dstY >> 16) == (y >> 16)) {
            done++;
        } else {
            s32 step = move->stepY;
            s32 next = y + step;

            move->y = next;
            if (step > 0) {
                if (next > dstY)
                    goto snapY;
            } else if (step != 0 && next < dstY) {
            snapY:
                done++;
                move->y = dstY;
            }
        }
        if (done == 2) {
            move->x = dstX;
            move->y = dstY;
            move->state = 0;
        }
        break;
    }
    }

    btlAnalyzeUpdateUnit();
    if (menuWinCheckDecide(win, 0, 1)) {
        btlAnalyzeEnd(0);
        menuWinOpen(win->index, btlCmdMenuAnalyzeInfoInit, btlCmdMenuAnalyzeInfoWaitOpen, btlCmdMenuAnalyzeInfoDraw);
    } else if (menuCheckCancel(NULL, 0, 1)) {
        win->active = 0;
        menuPartyPanelsStartMoveIn();
        menuWinOpen(win->index - 1, btlCmdMenuTopInit, btlCmdMenuTopWaitOpen, btlCmdMenuTopDraw);
        btlOrderMenuRebuild();
        btlCmdMenuAnalyzeFreeBuf();
        menuStartSideBarMoveIn();
    }
}
#else
INCLUDE_ASM(btlCmdMenuAnalyzeUpdate);
#endif

INCLUDE_ASM(btlFusionListWinUpdate);
INCLUDE_ASM(btlCmdMenuSkillTargetUpdate);
INCLUDE_ASM(btlCmdMenuAttackTargetUpdate);
INCLUDE_ASM(btlFusionListUpdateScroll);
INCLUDE_ASM(btlCmdMenuSkillWaitOpen);
INCLUDE_ASM(btlItemTargetUpdate);
INCLUDE_ASM(btlCmdMenuMemberSlideUpdate);
