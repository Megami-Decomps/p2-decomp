#include "common.h"
#include "battle/btlAttack.h"
#include "battle/btlBgTable22.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "camp/cmpSkill.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "contact/comCmd.h"
#include "debug/dbgModelMenu.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSummonGuards.h"
#include "facility/fclPersona.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldAutoMap.h"
#include "field/fldQuest.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/menuPartyStatus.h"
#include "menu/mmpAnalyzeMember.h"
#include "movie/movPlayer.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"
#include "sound/sndControl.h"
#include "system/sysMain.h"

static inline void cmpConfigDrawOptionRow(char **texts, s32 first, s16 x, s32 y, s16 style, s32 row, u32 count)
{
    s32 selected = cmpConfigWork[0] == row;
    u32 i = 0;
    char **label = texts + first;

    for (; i != count; ++i, label += 2, x += 84) {
        s32 current = cmpConfigWork[row + 1] == i;
        cmpConfigDrawOptionBox(0x17, *label, x, y, 0, style, selected, current);
    }
}

static inline s32 cmpConfigGetOptionColors(s32 active, s32 *rect, u32 *text)
{
    if (active) {
        *rect = 0xFF000000;
        *text = 0xFF27E072;
        return *text;
    }
    *rect = 0xCC000000;
    *text = 0xFF1010D8;
    return 0xFF1D19B6;
}

static inline __attribute__((always_inline)) void menuDrawBattleCommandMark(s32 x, s32 y, s32 timer, f32 u, f32 v)
{
    f32 size = (f32)(32 - timer * 2);
    f32 drawX = (f32)(x + timer - 6);
    f32 drawY = (f32)(y + timer - 11);
    f32 textureSize = 32.0f;
    drawCmdCreateSpriteRotAt(0x88, 0x15, 0xFF0000FF, 0.0f, 0.0f, textureSize, textureSize, drawX, drawY, size, size);
    drawCmdCreateSpriteRotAt(0x89, 0x14, 0xFF0000FF, u, v, textureSize, textureSize, drawX, drawY, size, size);
}

INCLUDE_DATA(D_08CEA48C);
INCLUDE_DATA(menuDialogCloseRequest);
INCLUDE_DATA(menuDialogDimFull);
INCLUDE_DATA(menuDialogNoDim);
INCLUDE_DATA(menuDialogMessageOnly);
INCLUDE_DATA(menuDialogPressCount);
INCLUDE_DATA(menuDialogPressAnim);
INCLUDE_DATA(menuDialogTimer);
INCLUDE_DATA(menuDialogState);
INCLUDE_DATA(menuDialogText2);
INCLUDE_DATA(menuDialogText);
INCLUDE_DATA(menuDialogSelect);
INCLUDE_DATA(cmpSubCursor);
INCLUDE_DATA(cmpCardListWait);
INCLUDE_DATA(cmpCardTypeWait);

menuPartyPanels_t *menuGetBattlePartyStatus(s32 index)
{
    return &menuBattlePartyStatus[index].panels;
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
INCLUDE_DATA(lit_F7_08c11df0);
INCLUDE_DATA(lit_F11_08c11df4);

INCLUDE_ASM(menuGetBattlePartyStatusSetValueDraw);
INCLUDE_DATA(lit_F2_08c11df8);
INCLUDE_DATA(lit_F1_08c11dfc);
INCLUDE_DATA(lit_F25p5_08c11e00);
INCLUDE_DATA(lit_F2147483600_08c11e04);
INCLUDE_DATA(lit_Fm12p75_08c11e08);
INCLUDE_DATA(lit_F255_08c11e0c);
INCLUDE_DATA(lit_F78_08c11e10);
INCLUDE_DATA(lit_F64_08c11e14);
INCLUDE_DATA(lit_Fm4_08c11e18);
INCLUDE_DATA(lit_Fm1p7_08c11e1c);
INCLUDE_DATA(lit_F5_08c11e20);
INCLUDE_DATA(lit_F100_08c11e24);
INCLUDE_DATA(lit_F38_08c11e28);
INCLUDE_DATA(lit_F19_08c11e2c);
INCLUDE_DATA(lit_Fm2_08c11e30);
INCLUDE_DATA(lit_F4p5_08c11e34);
INCLUDE_DATA(lit_F360_08c11e38);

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

INCLUDE_DATA(lit_F3_08c11e3c);
INCLUDE_DATA(lit_F5_08c11e40);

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

void menuDrawPartyMoveStatusDraw(u32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7)
{
    s32 over;
    s32 barTop;
    s32 color;
    u32 alpha;
    s32 barEnd;
    s32 low;
    s32 len;
    s16 end;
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
    if (a6 != 0) {
        s32 percent = 100 * a2 / a3;

        alpha = (u32)a7 << 24;
        color = alpha | 0xFFFFFF;
        barEnd = color;
        low = 0;
        barTop = alpha | 0x51C484;
        if (percent < 25) {
            barEnd = alpha | 0x2900F5;
            low = 1;
            barTop = alpha | 0x2900F5;
        }
    } else {
        alpha = (u32)a7 << 24;
        color = alpha | 0xFFFFFF;
        barEnd = color;
        low = 0;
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

menuPartyMove_t *menuGetFacilityPartyStatus(s32 index)
{
    return &menuFacilityPartyStatusBuf[index];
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
    menuBattlePartyStatus_t *status = menuBattlePartyStatus;

    menuPartyStatusProcShown = 0;
    while (1)
    {
        ++status;
        if (status == menuBattlePartyStatus + 5)
            break;
        status->words[19] = 0;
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
INCLUDE_DATA(lit_F50_08c11e4c);

#ifdef NON_MATCHING
/* Scan lowered to a pointer-bound loop (29 code words differ, plus 2 literal relocations) */
void menuUpdatePartyStatusSlideProc(s32 index, s32 mode)
{
    menuBattlePartyStatus_t *status = &menuBattlePartyStatus[index];
    menuBattlePartyStatusSlide_t *slide = menuBattlePartyStatusBuf;
    s32 i = 0;

    while (1) {
        s32 occupied = slide->active;
        ++i;
        if (occupied == 0) {
            goto startSlide;
        }
        ++slide;
        if (i == 8) {
            return;
        }
    }

startSlide:
    {
        s32 currentMode = fldLocation.sysModeCurrent;
        s32 x = status->xPixels;
        s32 n = 0;
        s32 offset = 0;
        f32 speed;

        slide->active = 1;
        slide->baseX = x;
        slide->baseY = 272;
        slide->timer = 0;
        if (currentMode == 2) {
            slide->baseY = 288;
        }
        speed = 50.0f;
        do {
            f32 baseY;
            u32 dist;
            u32 step;
            s32 x;
            slide->angle[n] = (f32)((u32)j_rand() % 180);
            slide->speed[n] = speed;
            baseY = (f32)slide->baseY;
            x = slide->baseX;
            x = (s32)((u32)x + (u32)offset);
            slide->x[n] = (f32)(x - 1);
            step = (u32)j_rand() % 26 + 12;
            dist = (s32)step * n;
            slide->y[n] = baseY + (f32)dist;
            offset += 40;
        } while (++n != 2);
        if ((j_rand() ^ 1) & 1) {
            f32 y = slide->y[0];
            slide->y[0] = slide->y[1];
            slide->y[1] = y;
        }
    }
}
#else
INCLUDE_ASM(menuUpdatePartyStatusSlideProc);
#endif

INCLUDE_ASM(menuUpdatePartyStatusSlide);

#ifdef NON_MATCHING
/* 37 real diffs: mark loop registers, saved constants, and divide/store scheduling */
void menuSetPartyMoveStatusMode(s32 mode)
{
    s32 oldMode = evtPartyMoveState;
    s32 count;
    s32 firstY;
    s32 i;
    s32 state;

    if (oldMode == mode) {
        return;
    }
    if (__builtin_expect((u32)mode - 1 < 2, 0)) {
        goto moveIn;
    }
    if (mode != 3) {
        evtPartyMoveState = mode;
        return;
    }
    if (__builtin_expect(oldMode == 0, 0)) {
        goto moveOut;
    }
    count = perPartyList.count;
    evtPartyMoveState = mode;
    if (__builtin_expect(count > 0, 0)) {
        goto markRows;
    }

moveOut:
    count = perPartyList.count;
    firstY = 36 * (5 - count) + 92;
    menuPartyStatusCount = count;
    if (count > 0) {
        s32 y = firstY;
        i = 0;
        do {
            menuPartyMove_t *m = &menuResetPartyMoveStatusBufB[i];
            s32 dx, dy;

            m->destX = 0x1E00000;
            m->frames = 8;
            m->destY = (u32)y << 16;
            m->state = 1;
            m->scale = 0xC0000;
            m->value20 = -1;
            m->delay = 0;
            if (sysGetFrameInterval()) {
                m->frames /= 2;
            }
            dx = (m->destX - m->x) / m->frames;
            dy = (m->destY - m->y) / m->frames;
            i++;
            y += 36;
            m->dy = dy;
            m->dx = dx;
        } while (i < perPartyList.count);
    }
    return;

moveIn:
    if (oldMode == 1) {
        return;
    }
    count = perPartyList.count;
    firstY = 36 * (5 - count) + 92;
    evtPartyMoveState = 2;
    menuPartyStatusCount = count;
    if (count > 0) {
        s32 y = firstY;
        i = 0;
        do {
            menuPartyMove_t *m = &menuResetPartyMoveStatusBufB[i];
            s32 dx, dy;

            m->x = 0x1E00000;
            m->frames = 8;
            m->y = (u32)y << 16;
            m->destY = (u32)y << 16;
            m->delay = i * 2;
            m->destX = 0x1A00000;
            m->state = 1;
            m->scale = 0xC0000;
            m->value20 = -1;
            if (sysGetFrameInterval()) {
                m->frames /= 2;
            }
            dx = (m->destX - m->x) / m->frames;
            dy = (m->destY - m->y) / m->frames;
            i++;
            y += 36;
            m->dy = dy;
            m->dx = dx;
        } while (i < perPartyList.count);
    }
    return;

markRows:
    i = 0;
    state = 1;
    do {
        menuPartyMove_t *m = &menuResetPartyMoveStatusBufB[i];
        i++;
        m->state = state;
        state += 4;
        m->scale = 0xC0000;
    } while (i < count);
    goto moveOut;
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
INCLUDE_DATA(menuFacilityStatusLayout);
INCLUDE_DATA(menuFacilityPartyStatusMode);
INCLUDE_DATA(menuPartyStatusCount);
INCLUDE_DATA(evtPartyMoveState);
INCLUDE_DATA(menuResetPartyStatusUnread);
INCLUDE_DATA(menuResetPartyStatusUnreadB);
INCLUDE_DATA(menuResetPartyStatusUnreadC);
INCLUDE_DATA(menuClearPartyStatusValueB);
INCLUDE_DATA(D_08CEB264);
INCLUDE_DATA(menuPartyStatusMember);
INCLUDE_DATA(menuPartyStatusParam);
INCLUDE_DATA(menuResetPartyStatusUnreadD);
INCLUDE_DATA(menuPartyStatusCursorBlink);
INCLUDE_DATA(menuBattlePartyStatusBuf);
INCLUDE_DATA(menuFacilityPartyStatusBuf);
INCLUDE_DATA(menuResetPartyMoveStatusBufB);
INCLUDE_DATA(menuBattlePartyStatus);
INCLUDE_DATA(menuPartyPanels);
INCLUDE_DATA(menuSetPartyStatusShownBuf);
INCLUDE_DATA(lit_F78_08c11e50);
INCLUDE_DATA(lit_F16_08c11e54);
INCLUDE_DATA(lit_F1p46_08c11e58);
INCLUDE_DATA(lit_F0p73_08c11e5c);
INCLUDE_DATA(lit_F60_08c11e60);
INCLUDE_DATA(lit_F44_08c11e64);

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
INCLUDE_DATA(btlCmdMenuFormationWork);
INCLUDE_DATA(menuPartyStatusProcShown);
INCLUDE_DATA(D_08CEB9A4);
INCLUDE_DATA(cmpSkillMemberId);

INCLUDE_ASM(menuInitBattlePartyStatus);

#ifdef NON_MATCHING
/* Retail keeps an i < count slt loop; store and address scheduling differ. */
void menuResetFacilityPartyStatus(void)
{
    s32 *p;
    menuPartyMove_t *q;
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
        q = menuFacilityPartyStatusBuf;
        i = 0;
        x = 37;
        do {
            i++;
            q->destX = x << 16;
            q->x = x << 16;
            x += 88;
            q->y = 14942208;
            q->destY = 14942208;
            q->delay = 0;
            q->state = 1;
            q->scale = 786432;
            q->value20 = -1;
            ++q;
        } while (i < count);
    }
    if (menuFacilityPartyStatusMode) {
        menuFacilityPartyStatusMode = 0;
    }
}
#else
INCLUDE_ASM(menuResetFacilityPartyStatus);
#endif

#ifdef NON_MATCHING
/* 94 positional words differ: biased loop bases, shared party count, and move-step scheduling */
void menuSetFacilityPartyStatusMode(s32 mode)
{
    s32 oldMode = menuFacilityPartyStatusMode;
    s32 count;
    u32 i;
    s32 x;
    const perPartyList_t *party = &perPartyList;

    if (oldMode == mode) {
        goto done;
    }
    if (__builtin_expect((u32)mode - 1 < 2, 0)) {
        goto moveIn;
    }
    if (mode != 3) {
        menuFacilityPartyStatusMode = mode;
    done:
        return;
    }
    if (__builtin_expect(oldMode == 0, 0)) {
        goto done;
    }
    count = perPartyList.count;
    menuFacilityPartyStatusMode = mode;
    if (__builtin_expect(count <= 0, 1)) {
        goto done;
    }
    {
        s32 rowIndex = 0;
        s32 state = 1;
        do {
            menuPartyMove_t *animation = &menuFacilityPartyStatusBuf[rowIndex];

            ++rowIndex;
            animation->state = state;
            state += 4;
            animation->scale = 0xC0000;
        } while (rowIndex < count);
    }
    goto done;

moveIn:
    if (oldMode == 1) {
        goto done;
    }
    count = party->count;
    menuFacilityPartyStatusMode = 2;
    if (__builtin_expect(count > 0, 0)) {
        i = 0;
        x = 37;
        do {
            menuPartyMove_t *move = &menuFacilityPartyStatusBuf[i];
            s32 fixedX = (u32)x << 16;
            ++i;
            move->x = fixedX;
            x += 88;
            move->destX = fixedX;
            move->y = 228 << 16;
            move->destY = 228 << 16;
            move->delay = 0;
            move->state = 1;
            move->scale = 0xC0000;
            move->value20 = -1;
        } while ((s32)i < count);
    }
    count = party->count;
    if (__builtin_expect(count > 0, 0)) {
        i = 0;
        x = 37;
        do {
            menuPartyMove_t *move = &menuFacilityPartyStatusBuf[i];
            s32 fixedX = (u32)x << 16;
            s32 frames, dy, dx;

            move->frames = 8;
            move->destX = fixedX;
            move->delay = i * 2;
            move->x = fixedX;
            move->y = 272 << 16;
            move->destY = 228 << 16;
            move->state = 1;
            move->scale = 0xC0000;
            move->value20 = -1;
            if (sysGetFrameInterval()) {
                frames = move->frames / 2;
                move->frames = frames;
            } else {
                frames = move->frames;
            }
            dy = (move->destY - move->y) / frames;
            dx = (move->destX - move->x) / frames;
            ++i;
            x += 88;
            move->dy = dy;
            move->dx = dx;
        } while ((s32)i < party->count);
    }
}
#else
INCLUDE_ASM(menuSetFacilityPartyStatusMode);
#endif

INCLUDE_DATA(menuPartyMoveStatusLayout);
INCLUDE_DATA(lit_F64_08c11e68);
INCLUDE_DATA(lit_F16_08c11e6c);
INCLUDE_DATA(lit_F1p46_08c11e70);
INCLUDE_DATA(lit_F0p73_08c11e74);
INCLUDE_DATA(lit_F60_08c11e78);
INCLUDE_DATA(lit_F44_08c11e7c);
INCLUDE_DATA(lit_F78_08c11e80);

#ifdef NON_MATCHING
/* 28 real diffs: initialization bound and first draw-loop cursor scheduling; 20 float relocations */
void menuDrawPartyMoveStatus(void)
{
    union {
        menuPartyMoveLayout_t layout;
        u16 count;
    } draw;
    menuPartyMove_t *move;
    btlPartyRec_t *battle;
    sysGameRec_t *rec;
    s32 i;
    s32 posY;
    s32 count;
    s32 moving;
    s32 x, y;
    s32 barX;
    s32 spY;
    s8 mark;
    s32 color;
    s32 phase;
    f32 spriteX, spriteY, scroll;

    goto drawEntry;
reset:
    evtPartyMoveState = 0;
    return;
drawEntry:
    if (!evtPartyMoveState) {
        return;
    }
    count = perPartyList.count;
    if (count != menuPartyStatusCount) {
        menuPartyStatusCount = count;
        posY = 36 * (5 - count) + 92;
        if (count <= 0) {
            goto drawParty;
        }
        i = 0;
        do {
            menuPartyMove_t *init = &menuResetPartyMoveStatusBufB[i];
            init->x = 27262976;
            init->y = (u32)posY << 16;
            posY += 36;
            init->state = 1;
            init->scale = 786432;
            init->value20 = -1;
        } while ((u16)++i < count);
        menuPartyStatusCount = count;
    }

drawParty:
    memcpy(&draw.count, &perPartyList.count, sizeof(draw.count));
    if (draw.count > 0) {
        battle = btlPartyRec;
        i = 0;
        do {
            x = menuResetPartyMoveStatusBufB[i].x >> 16;
            y = menuResetPartyMoveStatusBufB[i].y >> 16;
            rec = &battle->gameRec;
            if (fldLocation.sysModeCurrent != 2) {
                rec = &sysGameWork.member[perPartyList.slot[i]];
            }
            menuDrawRect(0x1B, x, y, 64, 32, 0x99000000, 0x99000000, 0x991010D8, 0x991010D8);
            draw.layout = menuPartyMoveStatusLayout;
            if (sysGameWork.flags[10] & 0x1000000) {
                if (!(sysGameWork.flags[11] & 0x100)) {
                    draw.layout.sprite[1][0] = 35;
                    draw.layout.sprite[1][1] = 14;
                }
            }
            mark = rec->cmdMaskTableIndex;
            if (mark == 0) {
                goto drawUnmarked;
            }
            color = menuGetTextColor((u8)mark);
            spriteX = x;
            spriteY = y;
            drawCmdCreateSprite(draw.layout.sprite[rec->id - 1][1] + 58, 0x1A, color,
                                0.0f, 0.0f, 64.0f, 16.0f, spriteX, spriteY);
            barX = x + 2;
            menuDrawPartyMoveStatusDraw(0x19, rec->hp, rec->hpMax, barX, y + 18, 1, 255);
            menuDrawPartyMoveStatusDraw(0x19, rec->sp, rec->spMax, barX, y + 25, 0, 255);
            if (*(const s8 *)rec->statusUnitBuf != 0) {
                goto drawScroll;
            }
        nextPartyMember:
            menuDrawStatusIcon((u8)rec->cmdMaskTableIndex, 0x1A, x - 3, y);
            ++i;
            ++battle;
        } while (i < perPartyList.count);
    }

    moving = 0;
    for (i = 0; i < perPartyList.count; i++) {
        move = &menuResetPartyMoveStatusBufB[i];
        if (move->state == 1) {
            moving = 1;
            if (!move->delay) {
                if (!move->frames) {
                    move->x = move->destX;
                    move->state = 0;
                    move->y = move->destY;
                } else {
                    move->frames--;
                    move->x += move->dx;
                    move->y += move->dy;
                }
            } else {
                move->delay--;
            }
        }
    }
    if (moving) {
        return;
    }
    if (evtPartyMoveState == 2) {
        goto settle;
    }
    if (evtPartyMoveState == 3) {
        goto reset;
    }
    return;

drawUnmarked:
    spriteX = x;
    spriteY = y;
    drawCmdCreateSprite(draw.layout.sprite[rec->id - 1][0] + 58, 0x1A, -1,
                        0.0f, 0.0f, 64.0f, 16.0f, spriteX, spriteY);
    barX = x + 2;
    spY = y + 25;
    menuDrawPartyMoveStatusDraw(0x19, rec->hp, rec->hpMax, barX, y + 18, 1, 255);
    menuDrawPartyMoveStatusDraw(0x19, rec->sp, rec->spMax, barX, spY, 0, 255);
    if (*(const s8 *)rec->statusUnitBuf == 0) {
        goto nextPartyMember;
    }

drawScroll:
    if (sysGetFrameInterval()) {
        phase = (u32)sysTaskFrameCount % 30;
    } else {
        phase = (u32)sysTaskFrameCount % 60;
    }
    if (sysGetFrameInterval()) {
        scroll = (f32)phase * 1.46f;
    } else {
        scroll = (f32)phase * 0.73f;
    }
    if (scroll + 16.0f > 60.0f) {
        scroll = 44.0f;
    }
    drawCmdCreateSpriteDstAlpha(65, 0x1A, -1, 0.0f, scroll, 78.0f, 16.0f, spriteX, spriteY);
    goto nextPartyMember;

settle:
    evtPartyMoveState = 1;
}
#else
INCLUDE_ASM(menuDrawPartyMoveStatus);
#endif

INCLUDE_DATA(lit_F16_08c11e84);
INCLUDE_DATA(lit_F8_08c11e88);
INCLUDE_DATA(lit_F7_08c11e8c);
INCLUDE_DATA(lit_F11_08c11e90);
INCLUDE_DATA(lit_F48_08c11e94);

INCLUDE_ASM(menuDrawStatusNumber);

INCLUDE_DATA(menuBattleStatusLayout);
INCLUDE_DATA(lit_JtblDrawBattlePartyStatus_08bfaa20);
INCLUDE_DATA(D_08BFAA38);
INCLUDE_DATA(lit_F78_08c11e98);
INCLUDE_DATA(lit_F16_08c11e9c);
INCLUDE_DATA(lit_F1p46_08c11ea0);
INCLUDE_DATA(lit_F0p73_08c11ea4);
INCLUDE_DATA(lit_F60_08c11ea8);
INCLUDE_DATA(lit_F44_08c11eac);
INCLUDE_DATA(lit_F32_08c11eb0);
INCLUDE_DATA(lit_F160_08c11eb4);
INCLUDE_DATA(lit_F128_08c11eb8);
INCLUDE_DATA(lit_F96_08c11ebc);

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
            switch (btlWork->memberState[i]) {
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

INCLUDE_DATA(lit_F72_08c11ec0);
INCLUDE_DATA(lit_F16_08c11ec4);
INCLUDE_DATA(lit_F70_08c11ec8);
INCLUDE_DATA(lit_F7_08c11ecc);
INCLUDE_DATA(lit_F11_08c11ed0);
INCLUDE_DATA(lit_F88_08c11ed4);
INCLUDE_DATA(lit_F8_08c11ed8);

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

INCLUDE_DATA(cmpSkillDrawFlag);
INCLUDE_DATA(cmpSkillMove);

void cmpSkillClearDrawFlag(void)
{
    cmpSkillDrawFlag = 0;
}

s32 cmpSkillGetDrawFlag(void)
{
    return cmpSkillDrawFlag;
}

INCLUDE_ASM(cmpSkillStartMoveIn);
INCLUDE_ASM(cmpSetSkillWinShownProc);

void cmpSetSkillWinShown(s32 a1)
{
    cmpSkillWinShown = a1;
}

INCLUDE_DATA(lit_F201_08c11edc);
INCLUDE_DATA(lit_F18_08c11ee0);
INCLUDE_DATA(lit_F16_08c11ee4);
INCLUDE_DATA(lit_F48_08c11ee8);
INCLUDE_DATA(lit_F19_08c11eec);
INCLUDE_DATA(lit_F85_08c11ef0);
INCLUDE_DATA(lit_F176_08c11ef4);
INCLUDE_DATA(lit_F40_08c11ef8);
INCLUDE_DATA(lit_F177_08c11efc);
INCLUDE_DATA(lit_F38_08c11f00);
INCLUDE_DATA(lit_F82_08c11f04);
INCLUDE_DATA(lit_F32_08c11f08);
INCLUDE_DATA(lit_F56_08c11f0c);

#ifdef NON_MATCHING
/* 2 real diffs: swapped color argument moves at the second rectangle draw; also float-pool relocations */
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

INCLUDE_DATA(cmpSkillModeFlash);
INCLUDE_DATA(D_08CEBC3C);

INCLUDE_ASM(cmpSkillUpdateModeList);
INCLUDE_ASM(cmpSkillDrawPanel);
INCLUDE_DATA(D_08CEBC40);
INCLUDE_DATA(cmpConfigWork);
INCLUDE_DATA(D_08CEBC48);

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

INCLUDE_DATA(lit_JtblConfigUpdateInput_08bfaac4);
INCLUDE_DATA(lit_JtblConfigUpdateInput_08bfaaf0);
INCLUDE_DATA(D_08CEBC74);
INCLUDE_DATA(D_08CEBC7C);
INCLUDE_DATA(cmpConfigWin);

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

INCLUDE_DATA(cmpConfigDrawOptionBoxValueB);
INCLUDE_DATA(lit_F4_08c11f10);
INCLUDE_DATA(lit_F8_08c11f14);

INCLUDE_ASM(cmpConfigDrawOptionBox);
INCLUDE_DATA(lit_F16_08c11f18);
INCLUDE_DATA(lit_F112_08c11f1c);
INCLUDE_DATA(lit_F24_08c11f20);
INCLUDE_DATA(lit_F40_08c11f24);
INCLUDE_DATA(lit_F32_08c11f28);
INCLUDE_DATA(lit_F4_08c11f2c);
INCLUDE_DATA(lit_F8_08c11f30);

INCLUDE_ASM(cmpConfigDrawOptionBar);

INCLUDE_DATA(cmpSystemOptionTexts);
INCLUDE_DATA(cmpConfigDrawOptionsInitB);

void cmpConfigDrawOptions(void)
{
    cmpConfigRows_t rows = cmpConfigDrawOptionsInitB;
    cmpConfigTexts_t texts = cmpSystemOptionTexts;
    u32 textColor;
    s16 y;
    s16 i;
    s32 selected;
    s32 frameColor;
    s32 rectColor;
    s32 lineY;
    s32 rowCount;

    if (!cmpConfigWinShown) {
        return;
    }
    rowCount = sizeof(rows.text) / (2 * sizeof(rows.text[0]));
    i = 0;
    y = 32;
    do {
        selected = cmpConfigWork[0];
        frameColor = cmpConfigGetOptionColors(selected == i, &rectColor, &textColor);
        lineY = y + 1;
        menuDrawFrame(0x1A, 24, y, 431, 17, frameColor);
        menuDrawRect(0x19, 25, lineY, 430, 16, rectColor, rectColor, rectColor, rectColor);
        fontDrawStr(rows.text[2 * i], 29, lineY, 14, 14, 0x19, textColor, -1, 255);
        i++;
        y += 20;
    } while (i != rowCount);
    cmpConfigDrawOptionRow(texts.text, 18, 193, 34, 1, 0, 3);
    cmpConfigDrawOptionRow(texts.text, 24, 235, 54, 1, 1, 2);
    cmpConfigDrawOptionBar(0x17, 213, 73, cmpConfigWork[0] == 2, cmpConfigWork[3]);
    cmpConfigDrawOptionBar(0x17, 213, 93, cmpConfigWork[0] == 3, cmpConfigWork[4]);
    cmpConfigDrawOptionBar(0x17, 213, 113, cmpConfigWork[0] == 4, cmpConfigWork[5]);
    cmpConfigDrawOptionRow(texts.text, 28, 235, 134, 0, 5, 2);
    cmpConfigDrawOptionRow(texts.text, 28, 235, 154, 0, 6, 2);
    cmpConfigDrawOptionRow(texts.text, 28, 235, 174, 0, 7, 2);
    cmpConfigDrawOptionRow(texts.text, 32, 193, 194, 1, 8, 3);
    cmpConfigDrawOptionRow(texts.text, 38, 193, 214, 1, 9, 3);
    cmpConfigDrawOptionRow(texts.text, 28, 235, 234, 0, 10, 2);
}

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

INCLUDE_DATA(cmpCardPictureDirty);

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
INCLUDE_DATA(cmpItemListCursor);
INCLUDE_DATA(cmpItemMove);
INCLUDE_DATA(cmpCardMove);
INCLUDE_DATA(cmpCardPictureId);
INCLUDE_DATA(cmpItemTabWork);

INCLUDE_ASM(cmpItemDrawList);

s32 cmpItemDrawListRet1(menuWin_t *win, s32 a2)
{
    return 1;
}

INCLUDE_ASM(cmpItemListUpdateCursor);
INCLUDE_ASM(cmpItemDrawCursor);
INCLUDE_ASM(cmpCardUpdatePreviewProc);
INCLUDE_ASM(cmpCardUpdatePreviewInit);
INCLUDE_ASM(cmpCardUpdatePreview);
INCLUDE_DATA(lit_JtblFuncIs08888a28_08bfac54);

INCLUDE_ASM(cmpDrawItemWinProc);
INCLUDE_DATA(D_08BFAD00);
INCLUDE_DATA(lit_JtblDrawItemWin_08bfad90);
INCLUDE_DATA(lit_F104_08c11f34);
INCLUDE_DATA(lit_F64_08c11f38);
INCLUDE_DATA(lit_F32_08c11f3c);
INCLUDE_DATA(lit_F16_08c11f40);
INCLUDE_DATA(lit_F134_08c11f44);
INCLUDE_DATA(lit_F48_08c11f48);

INCLUDE_ASM(cmpDrawItemWin);
INCLUDE_DATA(lit_JtblValuableUpdateList_08bfae3c);

INCLUDE_ASM(cmpValuableUpdateList);
INCLUDE_DATA(lit_F464_08c11f4c);
INCLUDE_DATA(lit_F224_08c11f50);
INCLUDE_DATA(lit_F252_08c11f54);
INCLUDE_DATA(lit_F192_08c11f58);

INCLUDE_ASM(cmpValuableDrawList);
INCLUDE_ASM(cmpItemInitWin);
