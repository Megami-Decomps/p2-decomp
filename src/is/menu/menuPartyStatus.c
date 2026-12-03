#include "common.h"
#include "battle/btlAttack.h"
#include "battle/btlBgTable22.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPreload.h"
#include "camp/cmpEquip.h"
#include "camp/cmpSkill.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "debug/dbgModelMenu.h"
#include "facility/fclPersona.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldQuest.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/menuPartyStatus.h"
#include "menu/mmpAnalyzeMember.h"
#include "movie/movPlayer.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"
#include "sound/sndControl.h"
#include "system/sysMain.h"

static inline __attribute__((always_inline)) void menuDrawBattleCommandMark(s32 x, s32 y, s32 timer, f32 u, f32 v)
{
    f32 size = (f32)(32 - timer * 2);
    f32 drawX = (f32)(x + timer - 6);
    f32 drawY = (f32)(y + timer - 11);
    f32 textureSize = 32.0f;
    drawCmdCreateSpriteRotAt(0x88, 0x15, 0xFF0000FF, 0.0f, 0.0f, textureSize, textureSize, drawX, drawY, size, size);
    drawCmdCreateSpriteRotAt(0x89, 0x14, 0xFF0000FF, u, v, textureSize, textureSize, drawX, drawY, size, size);
}

s32 *menuGetBattlePartyStatus(s32 a1)
{
    return &menuBattlePartyStatus[34 * a1];
}

INCLUDE_ASM(menuResetPartyStatus);

s32 *menuClearPartyStatus(void)
{
    s32 *result;

    result = menuClearPartyStatusValueB;
    do
    {
        *result = 0;
        ++result;
    } while (result != &menuPartyStatusMember);
    return result;
}

INCLUDE_ASM(menuSetPartyStatus);

s32 menuGetBattlePartyStatusRet0(void)
{
    return 0;
}

s32 evtGetPartyMoveStatePreRet0(void)
{
    return 0;
}

s32 menuGetBattlePartyStatusRet0B(void)
{
    return 0;
}

s32 menuGetPartyStatusMember()
{
  return menuPartyStatusMember;
}

void menuSetPartyStatusMember(s32 a1)
{
  menuPartyStatusMember = a1;
}

s32 menuGetPartyStatusParam(void)
{
    return menuPartyStatusParam;
}

void menuSetPartyStatusParam(s32 a1)
{
    menuPartyStatusParam = a1;
}

INCLUDE_ASM(menuSetPartyStatusValue);

s32 menuGetPartyStatusValue(u32 index)
{
  s32 result;
  result = 0;
  if (index < 6)
    return menuClearPartyStatusValueB[index];
  return result;
}

s32 menuGetPartyStatusShown(void)
{
    return menuBgWork.menuPartyStatusShown;
}

void menuClearBattlePartyFlag(void)
{
    menuBattlePartyFlag = 0;
}

void menuClearBattlePartyFlagSet(void)
{
    menuBattlePartyFlag = 1;
}

void menuGetBattlePartyStatusSetValue(s32 a1)
{
  menuGetBattlePartyStatusValue = a1;
}

INCLUDE_ASM(menuGetBattlePartyStatusSetValueGet);
INCLUDE_ASM(menuGetBattlePartyStatusSetValueDraw);
INCLUDE_ASM(menuDrawPartyStatusSlot);
INCLUDE_ASM(menuGetPartyMoveStatusCalc);

menuPartyMove_t *menuGetPartyMoveStatus(s32 index)
{
    return &menuResetPartyMoveStatusBufB[index];
}

s32 evtGetPartyMoveState(void)
{
    return evtPartyMoveState;
}

#ifdef NON_MATCHING
/* 26 of 96 words differ: retest */
s32 evtGetPartyMoveStateDraw(u32 value, s32 x, s32 y, s32 a4, s32 dim, u32 tex, s32 alpha)
{
    s32 color;
    u8 *digits;
    u16 rectX;
    u8 *p;
    u8 *d;
    s32 i;
    s32 shown;

    color = (alpha << 24) | 0xFFFFFF;
    digits = (u8 *)sysSplitDigits(value);
    if (dim)
        color = (alpha << 24) | 0x2900FF;
    rectX = x - 1;
    p = digits;
    d = digits + 2;
    i = 0;
    shown = 0;
    do {
        if (i == 2 || shown || p[2]) {
            menuDrawRect(tex, rectX, y - 1, 5, 7, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000);
            drawCmdCreateSprite(63, tex, color, *d * 3 + 0.0f, 0.0f, 3.0f, 5.0f, x, y);
            shown = 1;
        }
        i++;
        x += 4;
        d--;
        p--;
        rectX += 4;
    } while (i != 3);
    return 63;
}
#else
INCLUDE_ASM(evtGetPartyMoveStateDraw);
#endif

#ifdef NON_MATCHING
/* 178 of 227 words differ: code shape right, 178 off: stack slots swapped (over sp+16 vs retail 24, color 24 vs 16), alpha/barEnd s3/s2 swapped; local decl order no effect; 225 vs 227 words */
void menuDrawPartyMoveStatusDraw(u32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7)
{
    s32 alpha;
    s32 color;
    s32 barTop;
    s32 barEnd;
    s32 low;
    s32 len;
    s16 end;
    s32 over;
    s32 any;

    any = a2 != 0;
    len = 40 * a2 / a3;
    if (any && len == 0) {
        len = 1;
    }
    over = 0;
    if (a2 > a3) {
        over = 1;
        len = 40 * a3 / a2;
    }
    alpha = a7 << 24;
    if (a6 != 0) {
        color = alpha | 0xFFFFFF;
        barEnd = color;
        low = 0;
        barTop = alpha | 0x51C484;
        if (100 * a2 / a3 < 25) {
            barEnd = alpha | 0x2900F5;
            low = 1;
            barTop = alpha | 0x2900F5;
        }
    } else {
        barEnd = alpha | 0xFFFFFF;
        low = 0;
        color = barEnd;
        barTop = alpha | 0xD19174;
    }
    evtGetPartyMoveStateDraw(a2, a4, a5, a6, low, a1, a7);
    menuDrawRect(a1, a4 + 15, a5, 40, 5, alpha | 0x4F4F4F, alpha | 0x4F4F4F, alpha | 0x4F4F4F, alpha | 0x4F4F4F);
    menuDrawRect(a1, a4 + 55, a5 + 2, 1, 1, alpha | 0x4F4F4F, alpha | 0x4F4F4F, alpha | 0x4F4F4F, alpha | 0x4F4F4F);
    if (any) {
        menuDrawRect(a1, a4 + 15, a5, len, 5, barTop, barTop, barEnd, barEnd);
        end = a4 + len + 15;
        menuDrawRect(a1, end, a5 + 2, 1, 1, barEnd, barEnd, barEnd, barEnd);
        if (over) {
            menuDrawRect(0x1A, end, a5, 40 - len, 5, alpha | 0x7EAD06, alpha | 0x7EAD06, alpha | 0x7EAD06, alpha | 0x7EAD06);
            menuDrawRect(0x1A, a4 + 55, a5 + 2, 1, 1, alpha | 0x7EAD06, alpha | 0x7EAD06, alpha | 0x7EAD06, alpha | 0x7EAD06);
        }
    }
    drawCmdCreateSprite(61, a1, color, 0.0f, 0.0f, 48.0f, 8.0f, a4 + 14, a5);
}
#else
INCLUDE_ASM(menuDrawPartyMoveStatusDraw);
#endif

s32 *menuGetFacilityPartyStatus(s32 index)
{
    return &menuFacilityPartyStatusBuf[34 * index];
}

INCLUDE_ASM(mmpDrawFacilitySelectCalc);
INCLUDE_ASM(menuInitOrderPartyPanels);
INCLUDE_ASM(menuPartyPanelsStartMoveOut);
INCLUDE_ASM(menuPartyPanelsStartMoveIn);
INCLUDE_ASM(menuPartyPanelsStartEnter);
INCLUDE_ASM(sysModeBattleInit);

#ifdef NON_MATCHING
/* 14 of 10 words differ: nonmatch: loop store placement differs from while(1) form, unresolved */
void btlCmdMenuOpenTopProc(void)
{
    s32 *v0;

    v0 = menuBattlePartyStatus;
    menuPartyStatusProcShown = 0;
    while (1)
    {
        v0 += 34;
        if (v0 == &cmpSkillMemberId)
            break;
        v0[19] = 0;
    }
}
#else
INCLUDE_ASM(btlCmdMenuOpenTopProc);
#endif

INCLUDE_ASM(menuSetPartyStatusShownProc);
INCLUDE_ASM(menuSetPartyStatusShown);
INCLUDE_ASM(menuSetPartyStatusShownSet);
INCLUDE_ASM(menuSetPartyStatusShownSetB);
INCLUDE_ASM(menuSetPartyStatusShownSetC);
INCLUDE_ASM(menuSetPartyStatusShownProcB);
INCLUDE_ASM(menuSetPartyStatusShownSetD);
INCLUDE_ASM(menuUpdatePartyStatusSlideProc);
INCLUDE_ASM(menuUpdatePartyStatusSlide);

#ifdef NON_MATCHING
/* 149 of 185 words differ: void in retail (v0 scratch): proto fix u32 to void; menuPartyMove_t members cover every access; rotated loop placement differs (retail puts the mode 3 loop bodies in later blocks); do-while loops and separate v for state not enough */
void menuSetPartyMoveStatusMode(s32 a1)
{
    menuPartyMove_t *m;
    s32 y;
    s32 i;
    s32 n;
    s32 v;

    if (evtPartyMoveState == a1) {
        return;
    }
    if ((u32)(a1 - 1) < 2) {
        if (evtPartyMoveState == 1) {
            return;
        }
        evtPartyMoveState = 2;
        n = perPartyList.count;
        y = 36 * (5 - n) + 92;
        menuPartyStatusCount = n;
        if (n > 0) {
            m = menuResetPartyMoveStatusBufB;
            i = 0;
            do {
                m->frames = 8;
                m->destY = y << 16;
                m->delay = i * 2;
                m->x = 0x1E00000;
                m->y = y << 16;
                m->destX = 0x1A00000;
                m->state = 1;
                m->scale = 0xC0000;
                m->value20 = -1;
                if (sysGetFrameInterval()) {
                    m->frames /= 2;
                }
                m->dx = (m->destX - m->x) / m->frames;
                m->dy = (m->destY - m->y) / m->frames;
                i++;
                y += 36;
                m++;
            } while (i < perPartyList.count);
        }
    } else if (a1 == 3) {
        if (evtPartyMoveState != 0) {
            evtPartyMoveState = 3;
            n = perPartyList.count;
            if (n > 0) {
                m = menuResetPartyMoveStatusBufB;
                i = 0;
                v = 1;
                do {
                    i++;
                    m->state = v;
                    v += 4;
                    m->scale = 0xC0000;
                    m++;
                } while (i < n);
            }
        }
        n = perPartyList.count;
        y = 36 * (5 - n) + 92;
        menuPartyStatusCount = n;
        if (n > 0) {
            m = menuResetPartyMoveStatusBufB;
            i = 0;
            do {
                m->frames = 8;
                m->destY = y << 16;
                m->destX = 0x1E00000;
                m->state = 1;
                m->scale = 0xC0000;
                m->value20 = -1;
                m->delay = 0;
                if (sysGetFrameInterval()) {
                    m->frames /= 2;
                }
                m->dx = (m->destX - m->x) / m->frames;
                m->dy = (m->destY - m->y) / m->frames;
                i++;
                y += 36;
                m++;
            } while (i < perPartyList.count);
        }
    } else {
        evtPartyMoveState = a1;
    }
}
#else
INCLUDE_ASM(menuSetPartyMoveStatusMode);
#endif

void menuResetPartyMoveStatus(void)
{
    memset(menuResetPartyMoveStatusBufB, 0, 0x2A8);
    menuSetPartyMoveStatusMode(0);
}

INCLUDE_ASM(menuResetPartyMoveStatusUpdate);
INCLUDE_ASM(menuUpdateFacilityPartyStatus);
INCLUDE_ASM(menuUpdatePartyStatusMove);
INCLUDE_ASM(menuGetPartyStatusPos);
INCLUDE_ASM(menuDrawFacilityPartyStatus);
INCLUDE_ASM(menuResetBattlePartyStatus);
INCLUDE_ASM(menuResetBattlePartyStatusProc);

#ifdef NON_MATCHING
/* 85 of 89 words differ: void in retail (v0 scratch): proto fix s32 to void; inner IV is &BufB[i].state as retail; retail reloads perPartyList.count each inner iteration and keeps &perPartyList in s1 and s0, ours hoists the count (u16 count not aliased by the s32 stores); do-while and switch tail tried */
void evtSelectWaitPartyMovesProc(void)
{
    s32 i;
    s32 moving;

    if (perPartyList.count > 0) {
        do {
            moving = 0;
            for (i = 0; i < perPartyList.count; i++) {
                if (menuResetPartyMoveStatusBufB[i].state != 1) {
                    continue;
                }
                moving = 1;
                if (menuResetPartyMoveStatusBufB[i].delay) {
                    menuResetPartyMoveStatusBufB[i].delay--;
                } else if (menuResetPartyMoveStatusBufB[i].frames) {
                    menuResetPartyMoveStatusBufB[i].x += menuResetPartyMoveStatusBufB[i].dx;
                    menuResetPartyMoveStatusBufB[i].y += menuResetPartyMoveStatusBufB[i].dy;
                    menuResetPartyMoveStatusBufB[i].frames--;
                } else {
                    menuResetPartyMoveStatusBufB[i].state = 0;
                    menuResetPartyMoveStatusBufB[i].x = menuResetPartyMoveStatusBufB[i].destX;
                    menuResetPartyMoveStatusBufB[i].y = menuResetPartyMoveStatusBufB[i].destY;
                }
            }
            if (!moving) {
                break;
            }
            sysWaitFrame(0);
        } while (perPartyList.count > 0);
    }
    switch (evtPartyMoveState) {
    case 2:
        evtPartyMoveState = 1;
        break;
    case 3:
        evtPartyMoveState = 0;
        break;
    }
}
#else
INCLUDE_ASM(evtSelectWaitPartyMovesProc);
#endif

INCLUDE_ASM(evtSelectWaitPartyMoves);
INCLUDE_ASM(menuSetPartyStatusShownWait);
INCLUDE_ASM(menuInitBattlePartyStatus);

#ifdef NON_MATCHING
/* 55 of 68 words differ: 55 off: do while clear loop and count>0 (blezl) tried; retail keeps i<count slt loop (ours bne), store/lui schedule differs; header gap candidate: menuFacilityPartyStatusBuf is a 0x88 record array */
void menuResetFacilityPartyStatus(void)
{
    s32 *p;
    s32 *q;
    s32 count;
    s32 i;
    s32 x;

    memset(menuFacilityPartyStatusBuf, 0, sizeof(menuFacilityPartyStatusBuf));
    memset(menuBattlePartyStatusBuf, 0, sizeof(menuBattlePartyStatusBuf));
    menuPartyStatusMember = -1;
    p = menuClearPartyStatusValueB;
    menuResetPartyStatusUnreadC = 100;
    menuResetPartyStatusUnreadD = 0;
    menuPartyStatusParam = 0;
    menuResetPartyStatusUnreadB = 0;
    menuResetPartyStatusUnread = 0;
    do {
        *p = 0;
        p++;
    } while (p != &menuPartyStatusMember);
    count = perPartyList.count;
    if (count > 0) {
        q = &menuFacilityPartyStatusBuf[1];
        i = 0;
        x = 37;
        do {
            i++;
            q[14] = x << 16;
            q[0] = x << 16;
            x += 88;
            q[1] = 14942208;
            q[15] = 14942208;
            q[16] = 0;
            q[4] = 1;
            q[5] = 786432;
            q[7] = -1;
            q += 34;
        } while (i < count);
    }
    if (menuFacilityPartyStatusMode) {
        menuFacilityPartyStatusMode = 0;
    }
}
#else
INCLUDE_ASM(menuResetFacilityPartyStatus);
#endif

INCLUDE_ASM(menuSetFacilityPartyStatusMode);

#ifdef NON_MATCHING
/* 384 of 383 words differ: first draft 402 words vs 383, every word shifted (frame 144 vs 128, extra float saves); menuPartyMove_t members cover the slide state; rec is btlPartyRec_t in battle and sysGameRec_t otherwise (same layout, draft casts btlPartyRec to sysGameRec_t, header gap); float scroll and phase shape not tuned */
void menuDrawPartyMoveStatus(void)
{
    menuPartyMoveLayout_t layout;
    s32 i;
    s32 x;
    s32 y;
    s32 posY;
    s32 count;
    s32 moving;
    s32 color;
    s32 phase;
    float scroll;
    menuPartyMove_t *move;
    sysGameRec_t *rec;

    if (!evtPartyMoveState) {
        return;
    }
    count = perPartyList.count;
    if (count != menuPartyStatusCount) {
        menuPartyStatusCount = count;
        if (count) {
            posY = 36 * (5 - count) + 92;
            for (i = 0; i < count; i++) {
                menuResetPartyMoveStatusBufB[i].y = posY << 16;
                posY += 36;
                menuResetPartyMoveStatusBufB[i].x = 27262976;
                menuResetPartyMoveStatusBufB[i].state = 1;
                menuResetPartyMoveStatusBufB[i].scale = 786432;
                menuResetPartyMoveStatusBufB[i].value20 = -1;
            }
            menuPartyStatusCount = count;
        }
    }
    for (i = 0; i < perPartyList.count; i++) {
        x = menuResetPartyMoveStatusBufB[i].x >> 16;
        y = menuResetPartyMoveStatusBufB[i].y >> 16;
        if (sysGameWork.modeId != 2) {
            rec = &sysGameWork.member[perPartyList.slot[i]];
        } else {
            rec = (sysGameRec_t *)&btlPartyRec[i];
        }
        menuDrawRect(0x1B, x, y, 64, 32, 0x991010D8, 0x991010D8, 0x99000000, 0x99000000);
        layout = menuPartyMoveStatusLayout;
        if ((sysGameWork.flags[10] & 0x1000000) && !(sysGameWork.flags[11] & 0x100)) {
            layout.sprite[1][0] = 35;
            layout.sprite[1][1] = 14;
        }
        if (rec->cmdMaskTableIndex) {
            color = menuGetTextColor(rec->cmdMaskTableIndex);
            drawCmdCreateSprite(layout.sprite[rec->id - 1][1] + 58, 0x1A, color, 0.0f, 0.0f, 64.0f, 16.0f,
                                (float)x, (float)y);
        } else {
            drawCmdCreateSprite(layout.sprite[rec->id - 1][0] + 58, 0x1A, -1, 0.0f, 0.0f, 64.0f, 16.0f,
                                (float)x, (float)y);
        }
        menuDrawPartyMoveStatusDraw(0x19, rec->hp, rec->hpMax, x + 2, y + 18, 1, 255);
        menuDrawPartyMoveStatusDraw(0x19, rec->sp, rec->spMax, x + 2, y + 25, 0, 255);
        if (rec->statusUnitBuf[0]) {
            if (sysGetFrameInterval()) {
                phase = sysTaskFrameCount % 30;
            } else {
                phase = sysTaskFrameCount % 60;
            }
            if (sysGetFrameInterval()) {
                scroll = (float)phase * 1.46f;
            } else {
                scroll = (float)phase * 0.73f;
            }
            if (scroll + 16.0f > 60.0f) {
                scroll = 44.0f;
            }
            drawCmdCreateSpriteDstAlpha(65, 0x1A, -1, 0.0f, scroll, 78.0f, 16.0f, (float)x, (float)y);
        }
        menuDrawStatusIcon(rec->cmdMaskTableIndex, 0x1A, x - 3, y);
    }
    moving = 0;
    for (i = 0; i < perPartyList.count; i++) {
        move = &menuResetPartyMoveStatusBufB[i];
        if (move->state != 1) {
            continue;
        }
        moving = 1;
        if (move->delay) {
            move->delay--;
        } else if (move->frames) {
            move->frames--;
            move->x += move->dx;
            move->y += move->dy;
        } else {
            move->x = move->destX;
            move->y = move->destY;
            move->state = 0;
        }
    }
    if (moving) {
        return;
    }
    if (evtPartyMoveState == 2) {
        evtPartyMoveState = 1;
    } else if (evtPartyMoveState == 3) {
        evtPartyMoveState = 0;
    }
}
#else
INCLUDE_ASM(menuDrawPartyMoveStatus);
#endif

INCLUDE_ASM(menuDrawStatusNumber);

#ifdef NON_MATCHING
/* command mark jump table needs a data unit; party record selection and register allocation (932 words differ) */
void menuDrawBattlePartyStatus(void)
{
    menuPartyPanels_t *panel = menuPartyPanels;
    const btlPartyRec_t *battleMember = btlPartyRec;
    const u8 *slot = perPartyList.slot;
    s32 i = 0;

    if (menuBgWork.menuPartyStatusShown == 0) {
        return;
    }
    if (perPartyList.count == 0) {
        goto updateBlink;
    }

    do {
        const sysGameRec_t *fieldMember = NULL;
        s32 x = panel->x >> 16;
        s32 detailOffset = panel->detailOffset;
        s32 y = panel->y >> 16;
        s32 detailY = detailOffset >> 16;
        s32 status;
        s16 frameY, detailTop;
        s16 faceX;
        s32 portraitY;
        s16 id;
        s32 hp, hpMax, sp, spMax;
        u32 nameColor;
        menuBattleStatusLayout_t statusLayout;
        f32 textX;

        if (panel->detailOpen != 1) {
            s32 nextOffset = detailOffset - 0x40000;
            panel->detailOffset = nextOffset > 0 ? nextOffset : 0;
        } else {
            panel->detailOffset = detailOffset + 0x40000;
            if (panel->detailOffset > 0x10FFFF) {
                panel->detailOffset = 0x110000;
            }
        }
        if (fldLocation.sysModeCurrent != 2) {
            fieldMember = &sysGameWork.member[*slot];
        }
        if (panel->shakeFrames != 0) {
            s32 baseY;
            panel->shakeFrames--;
            if (sysTaskFrameCount & 1) {
                baseY = panel->baseY;
                panel->x = panel->baseX + 0x40000;
                panel->y = baseY + ((rand() & 5) << 16);
            } else {
                baseY = panel->baseY;
                panel->x = panel->baseX - 0x40000;
                panel->y = baseY - ((rand() & 5) << 16);
            }
            if (panel->shakeFrames == 0) {
                s32 baseX = panel->baseX;
                baseY = panel->baseY;
                panel->x = baseX;
                panel->y = baseY;
            }
        }
        status = fieldMember ? fieldMember->cmdMaskTableIndex : (s8)battleMember->cmdMaskTableIndex;
        if (fldLocation.sysModeCurrent == 2) {
            u32 flags = btlGetUnitStatus((char)i)->flags;
            if ((flags & 0x800) || (flags & 0x80000)) {
                status = 29;
            }
        }

        portraitY = y + detailY;
        frameY = portraitY;
        detailTop = y + 17;
        menuDrawRect(0x18, x, frameY, 79, 17, 0xFF03012E, 0xFF03012E, 0xFF03012E, 0xFF03012E);
        if (i == menuPartyStatusMember || menuPartyStatusMember == 0xA11 || panel->highlightPanel != 0) {
            menuDrawFrame(0x17, x, frameY, 79, 17, 0xFF27E072);
            menuDrawRect(0x1B, x, detailTop, 79, 41, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000);
            faceX = x + 1;
            menuDrawPanelBg(0x1B, faceX, detailTop, 78, 41, menuPartyStatusCursorBlink, 2);
        } else if (panel->highlightFrame != 0) {
            s16 left, right, top, bottom;
            u16 lineY;
            s32 row;
            menuDrawFrame(0x17, x, frameY, 79, 17, 0xFF27E072);
            menuDrawRect(0x1B, x, detailTop, 79, 41, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000);
            top = y + 18;
            bottom = y + 59;
            left = x;
            menuDrawLine(0x17, left, top, left, bottom, 0xFF27E072, 0xFF27E072);
            right = x + 79;
            menuDrawLine(0x17, right, top, right, bottom, 0xFF27E072, 0xFF27E072);
            menuDrawLine(0x17, left, y + 58, x + 80, y + 58, 0xFF27E072, 0xFF27E072);
            for (row = 0, lineY = top; row != 40; row++, lineY++) {
                if (row & 1) {
                    menuDrawLine(0x1B, x + 1, lineY, right, lineY, 0x7F12692D, 0x7F12692D);
                } else {
                    menuDrawLine(0x1B, x + 1, lineY, right, lineY, 0x7F20723A, 0x7F20723A);
                }
            }
            faceX = x + 1;
        } else if (status != 1) {
            menuDrawFrame(0x17, x, frameY, 79, 17, 0xFF3C38D7);
            menuDrawRect(0x1B, x, detailTop, 79, 41, 0xCC3C38D7, 0xCC3C38D7, 0xCC000000, 0xCC000000);
            menuDrawFrame(0x19, x, detailTop, 79, 41, 0xFF3C38D7);
            faceX = x + 1;
        } else {
            menuDrawFrame(0x17, x, frameY, 79, 17, 0xFF878787);
            menuDrawRect(0x1B, x, detailTop, 79, 41, 0xCC878787, 0xCC878787, 0xCC000000, 0xCC000000);
            menuDrawFrame(0x19, x, detailTop, 79, 41, 0xFF878787);
            faceX = x + 1;
        }
        if (panel->highlightFrame != 0) {
            s16 left = x - 2;
            s16 top = frameY + 1;
            s16 height = 57 - (s16)detailY;
            menuDrawLineDstAlphaDraw(0x1B, left, frameY - 2, 84, 3, 0xFF27E072, 0xFF27E072, 0xFF27E072, 0xFF27E072);
            menuDrawLineDstAlphaDraw(0x1B, left, y + 58, 84, 3, 0xFF105C2F, 0xFF105C2F, 0xFF105C2F, 0xFF105C2F);
            menuDrawLineDstAlphaDraw(0x1B, left, top, 3, height, 0xFF105C2F, 0xFF27E072, 0xFF105C2F, 0xFF27E072);
            menuDrawLineDstAlphaDraw(0x1B, x + 79, top, 3, height, 0xFF105C2F, 0xFF27E072, 0xFF105C2F, 0xFF27E072);
        }

        statusLayout = menuBattleStatusLayout;
        if ((sysGameWork.flags[10] & 0x01000000) && !(sysGameWork.flags[11] & 0x100)) {
            statusLayout.portrait[1].normal = 28;
            statusLayout.portrait[1].afflicted = 21;
        }
        textX = (f32)faceX;
        if (status != 0) {
            s32 color = menuGetTextColor(status & 15);
            id = fieldMember ? fieldMember->id : battleMember->id;
            drawCmdCreateSprite(statusLayout.portrait[id - 1].afflicted + 0x3A, 0x17, color,
                                0.0f, 0.0f, 78.0f, 16.0f, textX, (f32)(portraitY + 1));
            nameColor = status == 1 ? 0xFF2900F5 : 0xFFE6E6E6;
        } else {
            id = fieldMember ? fieldMember->id : battleMember->id;
            drawCmdCreateSprite(statusLayout.portrait[id - 1].normal + 0x3A, 0x17, -1,
                                0.0f, 0.0f, 78.0f, 16.0f, textX, (f32)(portraitY + 1));
            nameColor = 0xFFE6E6E6;
        }
        id = fieldMember ? fieldMember->id : battleMember->id;
        fontDrawStr(menuGetCharName(id), x + 5, y + 19, 14, 14, 0x1A, nameColor, -1, 255);
        hp = fieldMember ? fieldMember->hp : battleMember->hp;
        hpMax = fieldMember ? fieldMember->hpMax : battleMember->hpMax;
        menuDrawStatusNumber(0x1A, hp, hpMax, x + 2, y + 38, 1, 255);
        sp = fieldMember ? fieldMember->sp : battleMember->sp;
        spMax = fieldMember ? fieldMember->spMax : battleMember->spMax;
        menuDrawStatusNumber(0x1A, sp, spMax, x + 2, y + 49, 0, 255);
        if (fieldMember ? fieldMember->statusUnitBuf[0] != 0 : (s8)battleMember->backupUnitRecsBuf != 0) {
            if (status != 1) {
                s32 phase;
                f32 v;
                if (sysGetFrameInterval() != 0) {
                    phase = (u32)sysTaskFrameCount % 30;
                } else {
                    phase = (u32)sysTaskFrameCount % 60;
                }
                if (sysGetFrameInterval() != 0) {
                    v = (f32)phase * 1.46f;
                } else {
                    v = (f32)phase * 0.73f;
                }
                if (v + 16.0f > 60.0f) {
                    v = 44.0f;
                }
                drawCmdCreateSpriteDstAlpha(0x41, 0x17, -1, 0.0f, v, 78.0f, 16.0f, textX, (f32)(portraitY + 1));
            }
        }
        if (status != 0) {
            u32 color = menuDrawStatusIcon(status, 0x15, x + 63, portraitY + 1) & 0xFFFFFF;
            u32 layer;
            if (status == 10) {
                color |= 0x4D000000;
                layer = 0x17;
            } else {
                color |= 0x80000000;
                layer = 0x18;
            }
            menuDrawRect(layer, x + 1, frameY + 1, 78, 16, color, color, color, color);
        }

        if (panel->commandMark != 0) {
            s32 timer;
            btlUpdateCmdMarkAnim(i);
            timer = btlWork->markTimer[i];
            switch ((s8)btlWork->memberState[i]) {
            case 0:
                menuDrawBattleCommandMark(x, portraitY, timer, 160.0f, 32.0f);
                break;
            case 1:
                menuDrawBattleCommandMark(x, portraitY, timer, 128.0f, 32.0f);
                break;
            case 2:
                menuDrawBattleCommandMark(x, portraitY, timer, 96.0f, 32.0f);
                break;
            case 3:
                menuDrawBattleCommandMark(x, portraitY, timer, 0.0f, 32.0f);
                break;
            case 5:
                menuDrawBattleCommandMark(x, portraitY, timer, 160.0f, 0.0f);
                break;
            }
        }
        if (panel->percent != 0) {
            u32 color = ((u32)(panel->percent * 255 / 100) << 24) | 0x27E072;
            menuDrawLineDstAlphaDraw(0x17, x, frameY, 80, 59 - (s16)detailY, color, color, color, color);
        }
        i++;
        panel++;
        battleMember++;
        slot++;
    } while (i < perPartyList.count);

updateBlink:
    menuUpdateCursorBlink(&menuPartyStatusCursorBlink);
}
#else
INCLUDE_ASM(menuDrawBattlePartyStatus);
#endif

INCLUDE_ASM(menuDrawGauge);
INCLUDE_ASM(menuDrawPartyHpSp);

#ifdef NON_MATCHING
/* 16 of 5 words differ: retest */
void cmpSkillClearMove(void)
{
    memset(&cmpSkillMove, 0, sizeof(cmpSkillMove));
}
#else
INCLUDE_ASM(cmpSkillClearMove);
#endif

INCLUDE_ASM(cmpSkillInitMemberCursor);

void cmpSkillClearDrawFlag(void)
{
    cmpSkillDrawFlag = 0;
}

s32 cmpSkillGetDrawFlag(s32 a1)
{
    return cmpSkillDrawFlag;
}

INCLUDE_ASM(cmpSkillStartMoveIn);
INCLUDE_ASM(cmpSetSkillWinShownProc);

void cmpSetSkillWinShown(s32 a1)
{
    cmpSkillWinShown = a1;
}

#ifdef NON_MATCHING
/* 39 of 223 words differ: float literals only: lit_F* symbols vs .rodata.cst4 (39 words, all lwc1/lui of the pool); code otherwise identical */
void cmpSkillDrawWin(void)
{
    s32 x;
    s32 y;

    if (cmpSkillWinShown == 0) {
        return;
    }
    x = (s16)(cmpSkillMove.x >> 16);
    y = (s16)(cmpSkillMove.y >> 16);
    drawCmdCreateSprite(124, 0x1B, 0xE6FFFFFF, 0.0f, 0.0f, 201.0f, 18.0f, x, y);
    drawCmdCreateSprite(118, 0x18, -1, 0.0f, 16.0f, 48.0f, 16.0f, x + 1, y + 1);
    drawCmdCreateSprite(124, 0x1B, 0xE6FFFFFF, 0.0f, 19.0f, 85.0f, 18.0f, x + 202, y);
    drawCmdCreateSprite(118, 0x18, -1, 176.0f, 0.0f, 40.0f, 16.0f, x + 208, y + 1);
    drawCmdCreateSprite(124, 0x1B, 0xE6FFFFFF, 177.0f, 38.0f, 82.0f, 18.0f, x + 288, y);
    drawCmdCreateSprite(118, 0x18, -1, 0.0f, 48.0f, 32.0f, 16.0f, x + 298, y + 1);
    menuDrawFilledFrame(0x1B, x, y + 22, 369, 17, 0xFF1E1AB9, 0xE63C38D7);
    drawCmdCreateSprite(118, 0x18, -1, 56.0f, 32.0f, 40.0f, 16.0f, x + 164, y + 23);
    menuDrawRect(0x1B, x, y + 41, 369, 76, 0xE6000000, 0xE6000000, 0xE6000000, 0xE6000000);
    menuDrawRect(0x1A, x + 367, y + 41, 2, 76, 0xFF322DE9, 0xFF322DE9, 0xFF322DE9, 0xFF322DE9);
    menuDrawFrame(0x19, x + 366, y + 41, 3, 76, 0xFF1E1AB9);
    menuDrawFrame(0x19, x, y + 41, 369, 76, 0xFF1E1AB9);
    menuDrawFilledFrame(0x1B, x, y + 119, 369, 37, 0xE607084F, 0xE63C38D7);
}
#else
INCLUDE_ASM(cmpSkillDrawWin);
#endif

s32 cmpSkillMoveUpdate(s32 unused)
{
    return menuMoveUpdate(unused, &cmpSkillMove);
}

INCLUDE_ASM(cmpSkillUpdateModeList);
INCLUDE_ASM(cmpSkillDrawPanel);
INCLUDE_ASM(cmpConfigResetWork);
INCLUDE_ASM(cmpConfigApplyBgm);

void cmpConfigApplyBgmNop(void)
{
}

void cmpConfigDrawDialogPreNop(void)
{
}

void cmpSetConfigWinShown(s32 a1)
{
    cmpConfigWinShown = a1;
}

void cmpSetConfigWin(u32 *a1)
{
    cmpConfigWin = a1;
}

s32 cmpGetConfigWork()
{
  return cmpConfigWork[0];
}

s32 cmpConfigApplyBgmRet1(void)
{
    return 1;
}

void cmpConfigDrawDialog(void)
{
    menuDialogDraw(19);
}

static inline s32 cmpConfigStepUp(s32 *setting, s32 count)
{
    s32 old = *setting;

    *setting = old + 1;
    if (*setting >= count) {
        *setting = D_08CEBC40 == 0 ? 0 : old;
    }
    return old;
}

static inline s32 cmpConfigStepDown(s32 *setting, s32 limit)
{
    s32 old = *setting;

    *setting = old - 1;
    if (*setting >= 0) {
        return old;
    }
    if (D_08CEBC40 != 0) {
        *setting = old;
        return old;
    }
    *setting = limit;
    return old;
}

#ifdef NON_MATCHING
/* two jump tables in a non-data unit, plus branch/reload scheduling (584 words differ; size 578 vs 607) */
s32 cmpConfigUpdateInput(void)
{
    u8 oldInstall = cmpConfigWork[11];
    s32 old, i, changed;
    s32 oldSeVolume, seVolume;

    if (sysPadCheckRepeat(0x40)) {
        old = cmpConfigWork[0];
        cmpConfigWork[0] = old + 1;
        i = 0;
        do {
            D_08CEBC74[0][i] = 0;
            D_08CEBC74[1][i] = 0;
        } while (++i != 2);
        if (cmpConfigWork[0] >= 11) {
            if (D_08CEBC40 != 0) {
                goto keepCursor;
            }
            cmpConfigWork[0] = 0;
        }
        goto compareCursor;
    } else if (sysPadCheckRepeat(0x10)) {
        old = cmpConfigWork[0];
        cmpConfigWork[0] = old - 1;
        i = 0;
        do {
            D_08CEBC74[0][i] = 0;
            D_08CEBC74[1][i] = 0;
        } while (++i != 2);
        if (cmpConfigWork[0] < 0) {
            if (D_08CEBC40 != 0) {
keepCursor:
                cmpConfigWork[0] = old;
                D_08CEBC40 = 1;
                goto unchanged;
            }
            cmpConfigWork[0] = 10;
        }
compareCursor:
        D_08CEBC40 = 1;
        if (old != cmpConfigWork[0]) {
            goto changedOption;
        }
        goto unchanged;
    } else if (sysPadCheckRepeat(0x20)) {
        switch (cmpConfigWork[0]) {
        case 0:
            old = cmpConfigStepUp(&cmpConfigWork[1], 3);
            goto updateMessage;
        case 1:
            old = cmpConfigStepUp(&cmpConfigWork[2], 2);
            goto updateOption1;
        case 2:
            old = cmpConfigStepUp(&cmpConfigWork[3], 5);
            goto updateBgm;
        case 3:
            old = cmpConfigStepUp(&cmpConfigWork[4], 5);
            goto updateSe;
        case 4:
            old = cmpConfigStepUp(&cmpConfigWork[5], 5);
            goto updateStream;
        case 5:
            old = cmpConfigStepUp(&cmpConfigWork[6], 2);
            goto updateOption5;
        case 6:
            old = cmpConfigStepUp(&cmpConfigWork[7], 2);
            goto updateOption6;
        case 7:
            old = cmpConfigStepUp(&cmpConfigWork[8], 2);
            goto updateOption7;
        case 8:
            old = cmpConfigStepUp(&cmpConfigWork[9], 3);
            goto updateConfigValue;
        case 9:
            old = cmpConfigStepUp(&cmpConfigWork[10], 3);
            goto updateOption9;
        case 10:
            old = cmpConfigStepUp(&cmpConfigWork[11], 2);
            goto updateInstall;
        default:
            goto unchanged;
        }
    } else if (sysPadCheckRepeat(0x80)) {
        switch (cmpConfigWork[0]) {
        case 0:
            old = cmpConfigStepDown(&cmpConfigWork[1], 2);
updateMessage:
            changed = old != cmpConfigWork[1];
            D_08CEBC40 = 1;
            sysGameWork.mesMode = cmpConfigWork[1];
            break;
        case 1:
            old = cmpConfigStepDown(&cmpConfigWork[2], 1);
updateOption1:
            D_08CEBC40 = 1;
            if (old != cmpConfigWork[2]) {
                goto changedOption;
            }
            goto unchanged;
        case 2:
            old = cmpConfigStepDown(&cmpConfigWork[3], 4);
updateBgm:
            D_08CEBC40 = 1;
            changed = old != cmpConfigWork[3];
            cmpConfigUpdateInputSet(0);
            break;
        case 3:
            old = cmpConfigStepDown(&cmpConfigWork[4], 4);
updateSe:
            D_08CEBC40 = 1;
            if (old != cmpConfigWork[4]) {
                goto changedOption;
            }
            goto unchanged;
        case 4:
            old = cmpConfigStepDown(&cmpConfigWork[5], 4);
updateStream:
            D_08CEBC40 = 1;
            if (old != cmpConfigWork[5]) {
                goto changedOption;
            }
            goto unchanged;
        case 5:
            old = cmpConfigStepDown(&cmpConfigWork[6], 1);
updateOption5:
            D_08CEBC40 = 1;
            if (old != cmpConfigWork[6]) {
                goto changedOption;
            }
            goto unchanged;
        case 6:
            old = cmpConfigStepDown(&cmpConfigWork[7], 1);
updateOption6:
            D_08CEBC40 = 1;
            if (old != cmpConfigWork[7]) {
                goto changedOption;
            }
            goto unchanged;
        case 7:
            old = cmpConfigStepDown(&cmpConfigWork[8], 1);
updateOption7:
            D_08CEBC40 = 1;
            if (old != cmpConfigWork[8]) {
                goto changedOption;
            }
            goto unchanged;
        case 8:
            old = cmpConfigStepDown(&cmpConfigWork[9], 2);
updateConfigValue:
            changed = old != cmpConfigWork[9];
            D_08CEBC40 = 1;
            sysGameWork.configValue = cmpConfigWork[9];
            break;
        case 9:
            old = cmpConfigStepDown(&cmpConfigWork[10], 2);
updateOption9:
            D_08CEBC40 = 1;
            if (old != cmpConfigWork[10]) {
                goto changedOption;
            }
            goto unchanged;
        case 10:
            old = cmpConfigStepDown(&cmpConfigWork[11], 1);
updateInstall:
            D_08CEBC40 = 1;
            if (old != cmpConfigWork[11]) {
                goto changedOption;
            }
            goto unchanged;
        default:
            goto unchanged;
        }
    } else {
        if (sysPadCheckHeld(0x10) || sysPadCheckHeld(0x40) ||
            sysPadCheckHeld(0x80) || sysPadCheckHeld(0x20)) {
            goto unchanged;
        }
        changed = 0;
        D_08CEBC40 = 0;
    }
    goto updateVolumes;

changedOption:
    changed = 1;
updateVolumes:
    oldSeVolume = sysGameWork.seVolume;
    seVolume = cmpConfigWork[4];
    sysGameWork.bgmVolume = cmpConfigWork[3];
    sysGameWork.seVolume = seVolume;
    if (oldSeVolume == seVolume) {
        goto updateStreamVolume;
    }
    goto applySeVolume;

unchanged:
    changed = 0;
    oldSeVolume = sysGameWork.seVolume;
    seVolume = cmpConfigWork[4];
    sysGameWork.bgmVolume = cmpConfigWork[3];
    sysGameWork.seVolume = seVolume;
    if (oldSeVolume != seVolume) {
applySeVolume:
        sndApplySeVolume();
    }
updateStreamVolume:
    sysGameWork.streamVolume = cmpConfigWork[5];

    if (oldInstall != cmpConfigWork[11]) {
        if (cmpConfigWork[11] == 0) {
            s32 result = cpkReopenPack();
            if (result != 0) {
                u16 *message;
                cmpConfigWork[11] = 1;
                switch (result) {
                case 1:
                    message = cmpConfigMesInstallDataBroken;
                    break;
                case 2:
                    message = cmpConfigMesNoMemoryStick;
                    break;
                case 3:
                    message = D_08C1A48C;
                    break;
                default:
                    return 0;
                }
                sysCallbackAdd(cmpConfigDrawDialog, 0);
                menuDialogSetMessageOnly();
                do {
                    sysWaitFrame(0);
                } while (menuDialogRunYesNo(message, &saveInstallYesNoItems, 1) == 0);
                sysCallbackRemove(cmpConfigDrawDialog);
                return 0;
            }
        } else {
            cpkOpenPackProc();
        }
    }
    if (changed) {
        sndPlaySe(0, 2);
    }
    return 0;
}
#else
INCLUDE_ASM(cmpConfigUpdateInput);
#endif

INCLUDE_ASM(cmpConfigDrawOptionBox);
INCLUDE_ASM(cmpConfigDrawOptionBar);

#ifdef NON_MATCHING
/* 307 of 325 words differ: retest */
void cmpConfigDrawOptions(void)
{
    cmpConfigRows_t rows = cmpConfigDrawOptionsInitB;
    cmpConfigTexts_t texts = cmpSystemOptionTexts;
    s32 i;
    s32 y;
    s32 x;
    s32 selected;
    u32 frameColor;
    u32 textColor;
    s32 rectColor;

    if (!cmpConfigWinShown) {
        return;
    }
    y = 32;
    for (i = 0; i < 11; i++) {
        frameColor = 0xFF27E072;
        textColor = 0xFF27E072;
        rectColor = 0xFF000000;
        if (cmpConfigWork[0] != i) {
            rectColor = 0xCC000000;
            frameColor = 0xFF1D19B6;
            textColor = 0xFF1010D8;
        }
        menuDrawFrame(0x1A, 24, y, 431, 17, frameColor);
        menuDrawRect(0x19, 25, y + 1, 430, 16, rectColor, rectColor, rectColor, rectColor);
        fontDrawStr(rows.text[i * 2], 29, y + 1, 14, 14, 0x19, textColor, -1, 255);
        y += 20;
    }
    selected = cmpConfigWork[0] == 0;
    x = 193;
    for (i = 0; i < 3; i++) {
        cmpConfigDrawOptionBox(0x17, texts.text[18 + i * 2], x, 34, 0, 1, selected, cmpConfigWork[1] == i);
        x += 84;
    }
    selected = cmpConfigWork[0] == 1;
    x = 235;
    for (i = 0; i < 2; i++) {
        cmpConfigDrawOptionBox(0x17, texts.text[24 + i * 2], x, 54, 0, 1, selected, cmpConfigWork[2] == i);
        x += 84;
    }
    cmpConfigDrawOptionBar(0x17, 213, 73, cmpConfigWork[0] == 2, cmpConfigWork[3]);
    cmpConfigDrawOptionBar(0x17, 213, 93, cmpConfigWork[0] == 3, cmpConfigWork[4]);
    cmpConfigDrawOptionBar(0x17, 213, 113, cmpConfigWork[0] == 4, cmpConfigWork[5]);
    selected = cmpConfigWork[0] == 5;
    x = 235;
    for (i = 0; i < 2; i++) {
        cmpConfigDrawOptionBox(0x17, texts.text[28 + i * 2], x, 134, 0, 0, selected, cmpConfigWork[6] == i);
        x += 84;
    }
    selected = cmpConfigWork[0] == 6;
    x = 235;
    for (i = 0; i < 2; i++) {
        cmpConfigDrawOptionBox(0x17, texts.text[28 + i * 2], x, 154, 0, 0, selected, cmpConfigWork[7] == i);
        x += 84;
    }
    selected = cmpConfigWork[0] == 7;
    x = 235;
    for (i = 0; i < 2; i++) {
        cmpConfigDrawOptionBox(0x17, texts.text[28 + i * 2], x, 174, 0, 0, selected, cmpConfigWork[8] == i);
        x += 84;
    }
    selected = cmpConfigWork[0] == 8;
    x = 193;
    for (i = 0; i < 3; i++) {
        cmpConfigDrawOptionBox(0x17, texts.text[32 + i * 2], x, 194, 0, 1, selected, cmpConfigWork[9] == i);
        x += 84;
    }
    selected = cmpConfigWork[0] == 9;
    x = 193;
    for (i = 0; i < 3; i++) {
        cmpConfigDrawOptionBox(0x17, texts.text[38 + i * 2], x, 214, 0, 1, selected, cmpConfigWork[10] == i);
        x += 84;
    }
    selected = cmpConfigWork[0] == 10;
    x = 235;
    for (i = 0; i < 2; i++) {
        cmpConfigDrawOptionBox(0x17, texts.text[28 + i * 2], x, 234, 0, 0, selected, cmpConfigWork[11] == i);
        x += 84;
    }
}
#else
INCLUDE_ASM(cmpConfigDrawOptions);
#endif

INCLUDE_ASM(cmpItemInitMoves);

void cmpSetItemWinShownProc(void)
{
    menuMoveStart(&cmpItemMove, 55, 26, 55, 26, 1, 0, 4);
}

void cmpSetItemWinShown(s32 a1)
{
    cmpItemWinShown = a1;
}

void cmpSetItemTab(u32 a1)
{
    if (a1 >= 3)
        a1 = 0;
    cmpItemTabWork[0] = a1;
}

s32 cmpItemMoveUpdate(s32 unused)
{
    return menuMoveUpdate(unused, &cmpItemMove);
}

s32 cmpCardMoveUpdate(s32 unused)
{
    return menuMoveUpdate(unused, &cmpCardMove);
}

void cmpCardFreePicture(void)
{
    drawFreePicture(cmpCardPictureId);
}

void cmpSetCardPictureDirty(void)
{
    cmpCardPictureDirty = 1;
}

INCLUDE_ASM(cmpCardLoadPicture);
INCLUDE_ASM(cmpCardLoadPictureId);

void cmpCardLoadPictureIdNop(s32 a1)
{
}

INCLUDE_ASM(cmpItemDrawRow);
INCLUDE_ASM(cmpItemDrawList);

s32 cmpItemDrawListRet1(s32 a1, s32 a2)
{
    return 1;
}

INCLUDE_ASM(cmpItemListUpdateCursor);
INCLUDE_ASM(cmpItemDrawCursor);
INCLUDE_ASM(cmpCardUpdatePreviewProc);
INCLUDE_ASM(cmpCardUpdatePreviewInit);
INCLUDE_ASM(cmpCardUpdatePreview);
INCLUDE_ASM(cmpDrawItemWinProc);
INCLUDE_ASM(cmpDrawItemWin);
INCLUDE_ASM(cmpValuableUpdateList);
INCLUDE_ASM(cmpValuableDrawList);
INCLUDE_ASM(cmpItemInitWin);
