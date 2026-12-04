#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlMenuOp.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "camp/cmpEquip.h"
#include "camp/cmpPersona.h"
#include "camp/cmpStatus.h"
#include "debug/dbgHit.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSummonGuards.h"
#include "facility/fclPersona.h"
#include "menu/menuCommon.h"
#include "menu/mmpAnalyzeMember.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "status/stsStatus.h"
#include "system/sysMain.h"

static inline __attribute__((always_inline)) void cmpPersonaApplyChange(sysGameRec_t *member, s32 index)
{
    s32 i;
    const sysGameRec_t *persona;
    s16 cursor;
    s32 group = btlFusionFindGroup(NULL, cmpPersonaWork.menuWin->cursor);

    if (group >= 0) {
        btlGetFusionWork(group);
    }
    sndPlaySe(0, 5);
    sndPlaySe(0, 0);
    /* Keep the selected row while rebuilding the stock and owner lists. */
    cursor = cmpPersonaWork.cursor;
    member->persona = cmpPersonaWork.count[index];
    cmpPersonaWork.cursor = cursor;
    cmpPersonaWork.total = 0;
    for (i = 0; i < (s32)itemGetPersonaCarryMax(); i++) {
        cmpPersonaWork.count[i] = 0;
        cmpPersonaWork.owners[i] = -1;
    }
    persona = sysGameWork.table;
    for (i = 0; i < (s32)itemGetPersonaCarryMax();) {
        if (persona->id & 0x7fff) {
            s32 slot;
            const sysGameRec_t *party = sysGameWork.member;

            cmpPersonaWork.count[cmpPersonaWork.total] = i;
            for (slot = 0; slot < 6; slot++, party++) {
                if ((party->flags & 1) && i == party->persona) {
                    cmpPersonaWork.owners[cmpPersonaWork.total] = sysGameWork.member[slot].id;
                    cmpPersonaWork.total++;
                    goto nextPersona;
                }
            }
            cmpPersonaWork.total++;
        }
nextPersona:
        i++;
        persona++;
    }
    btlClearCursorMemory(1, member->id);
    cmpSetStatusPersona(cmpPersonaWork.menuWin->cursor);
    btlPersonaChangeStock.index = cmpPersonaWork.count[index];
    btlPersonaChangeApply();
    cmpPersonaWork.blinkSync = 0;
    cmpPersonaWork.flag = 1;
    cmpPersonaWork.blink = 0;
    btlPersonaChangeNewId = fldLocation.btlGameRecs[btlPersonaChangeStock.index].personaChangeOldId;
    cmpPersonaWaitMoves();
    cmpPersonaWork.flag = 0;
    cmpPersonaWork.blink = 0;
    menuMoveStart(&cmpPersonaWork.scrollMove, 0, -224, 0, 292, 1, 0, 30);
}

#ifdef NON_MATCHING
static inline __attribute__((always_inline)) void cmpPersonaSelectOwned(void)
{
    const sysGameRec_t *members = sysGameWork.member;
    const sysGameRec_t *member = &members[perPartyList.slot[cmpPersonaWork.menuWin->cursor]];
    s32 total = cmpPersonaWork.total;

    if (total > 0) {
        s32 id = member->id;
        const s32 *owner = cmpPersonaWork.owners;
        s32 i = 0;

        while (*owner != id) {
            if (++i == total) {
                return;
            }
            owner++;
        }
        if (i < 7) {
            cmpPersonaWork.cursor = i;
            cmpPersonaWork.scroll = 0;
        } else {
            cmpPersonaWork.cursor = 6;
            cmpPersonaWork.scroll = i - 6;
        }
    }
}

static inline __attribute__((always_inline)) void cmpPersonaEquipSelected(sysGameRec_t *member, s32 index)
{
    s32 i;
    s32 *count = cmpPersonaWork.count;
    s32 *owner = cmpPersonaWork.owners;
    const sysGameRec_t *persona;

    member->persona = cmpPersonaWork.count[index];
    cmpPersonaWork.total = 0;
    for (i = 0; i < (s32)itemGetPersonaCarryMax(); i++, count++, owner++) {
        *count = 0;
        *owner = -1;
    }
    persona = sysGameWork.table;
    for (i = 0; i < (s32)itemGetPersonaCarryMax(); i++, persona++) {
        if (persona->id & 0x7fff) {
            s32 slot;
            const sysGameRec_t *party = sysGameWork.member;

            cmpPersonaWork.count[cmpPersonaWork.total] = i;
            for (slot = 0; slot < 6; slot++, party++) {
                if ((party->flags & 1) && i == party->persona) {
                    cmpPersonaWork.owners[cmpPersonaWork.total] = sysGameWork.member[slot].id;
                    break;
                }
            }
            cmpPersonaWork.total++;
        }
    }
    btlClearCursorMemory(1, member->id);
    cmpSetStatusPersona(cmpPersonaWork.menuWin->cursor);
    cmpPersonaWork.flag = 1;
    cmpPersonaWork.blinkSync = 0;
    cmpPersonaWork.blink = 0;
    cmpPersonaWaitMoves();
    cmpPersonaWork.flag = 0;
    cmpPersonaWork.blink = 0;
    menuMoveStart(&cmpPersonaWork.scrollMove, 0, -224, 0, 292, 1, 0, 30);
}

static inline __attribute__((always_inline)) void cmpPersonaOpenCardHelp(void)
{
    s32 slot;

    drawFreePicture(cmpPersonaWork.slot);
    slot = drawFindFreePictureSlot();
    cmpPersonaWork.slot = slot;
    stsSetStatusHelp(0, slot, 0);
    menuMoveStart(&cmpPersonaWork.cardMove, 480, 34, 376, 34, 1, 0, 4);
    cmpPersonaInitMovesFlagB = 1;
}
#endif

INCLUDE_ASM(cmpPersonaSetCompatText);

void cmpPersonaInitMoves(void)
{
    cmpPersonaWork_t *work = &cmpPersonaWork;

    switch (work->state) {
    default:
        menuMoveStart(&cmpPersonaWork.move, 480, 26, 128, 26, 1, 0, 4);
        return;
    case 2:
        menuMoveStart(&cmpPersonaWork.leftPanelMove, -352, 124, 4, 124, 1, 0, 4);
        menuMoveStart(&cmpPersonaWork.bottomPanelMove, 4, 272, 4, 213, 1, 0, 4);
        menuMoveStart(&cmpPersonaWork.rightPanelMove, 480, 168, 306, 168, 1, 0, 4);
        menuMoveStart(&cmpPersonaWork.cardMove, 480, 34, 376, 34, 1, 0, 4);
        work->slot = drawFindFreePictureSlot();
        cmpPersonaMoveResult[0] = 1;
        cmpPersonaInitMovesFlagB = 0;
        /* fall through */
    case 3:
        return;
    case 1:
        menuMoveStart(&cmpPersonaWork.move, 128, 26, 4, 26, 1, 0, 4);
        menuMoveStart(&cmpPersonaWork.titleMove, 480, 16, 352, 16, 1, 0, 8);
        menuMoveStart(&work->menuMove, -348, 125, 4, 125, 1, 0, 4);
        menuMoveStart(&cmpPersonaWork.scrollMove, 0, -224, 0, 292, 1, 0, 30);
        return;
    }
}

INCLUDE_ASM(btlCmdMenuPersonaInitSet);
INCLUDE_ASM(cmpPersonaWinMoveUpdate);
INCLUDE_ASM(cmpPersonaWaitMoves);

void cmpPersonaSetMenuWin(menuWin_t *mmpWork8CEC10C)
{
  cmpPersonaWork.menuWin = mmpWork8CEC10C;
}

void cmpPersonaSetMenuWinNop(void)
{
}

void cmpSetPersonaWinShown(s32 a1)
{
    cmpPersonaWinShown = a1;
}

s32 cmpGetPersonaField25c()
{
  return cmpPersonaWork.state;
}

INCLUDE_ASM(cmpPersonaDrawCardStats);
INCLUDE_ASM(cmpPersonaDrawCardInfo);

s32 cmpGetPersonaSubMode(void)
{
    return cmpPersonaSubMode;
}

INCLUDE_ASM(cmpPersonaMoveUpdate);
INCLUDE_ASM(cmpPersonaInitModeMoves);
INCLUDE_ASM(cmpPersonaUpdateMove);
INCLUDE_ASM(cmpPersonaSetCursorMember);
INCLUDE_ASM(cmpPersonaGetCursorId);
INCLUDE_ASM(cmpInitSubMenuListParty);

s32 cmpPersonaGetWinCursor(void)
{
    return cmpPersonaWork.menuWin->cursor;
}

void cmpPersonaInitCursor(void)
{
    if (sysGameWork.cursorReset) {
        cmpPersonaWork.menuWin->cursor = 0;
    } else {
        cmpPersonaWork.menuWin->cursor = menuGetPartyIndex(fldLocation.menuIndexWork);
        cmpSetStatusPersona(cmpPersonaWork.menuWin->cursor);
    }
}

INCLUDE_ASM(cmpPersonaInitWork);

#ifdef NON_MATCHING
/* Branch layout, register allocation and redundant cursor stores (927 words differ, same size) */
s32 cmpPersonaUpdateList(void)
{
    sysGameRec_t *members = sysGameWork.member;
    sysGameRec_t *member = &members[perPartyList.slot[cmpPersonaWork.menuWin->cursor]];
    s32 confirmIndex;
    s32 motion;
    s32 moved;
    s32 group;
    s32 compat;
    s32 previous;
    s32 autoHelp;

    switch (cmpPersonaWork.state) {
    default:
        if (menuCheckCancel(NULL, 0, 1)) {
            if (!sysGameWork.cursorReset) {
                fldLocation.menuIndexWork = members[perPartyList.slot[cmpPersonaWork.menuWin->cursor]].id;
            }
            return 1;
        }
        if (menuCheckConfirm(cmpPersonaWork.menuWin, 1, 1)) {
            cmpPersonaWork.state = 1;
            cmpPersonaSelectOwned();
            cmpPersonaCompatCharaId = member->id;
            cmpPersonaInitMoves();
            cmpPersonaWork.move.alphaTarget = 100;
            cmpPersonaWork.move.alpha = 100 << 16;
            cmpPersonaWaitMoves();
            menuStripSetX(384);
            return 0;
        }
        previous = cmpPersonaWork.menuWin->cursor;
        menuWinResetCursorRepeat(cmpPersonaWork.menuWin);
        if (previous != cmpPersonaWork.menuWin->cursor) {
            cmpSetStatusPersona(cmpPersonaWork.menuWin->cursor);
        }
        return 0;
    case 2:
        autoHelp = 0;
        if (!sysPadCheckHeld(0x100)) {
            autoHelp = -1;
            if (sysPadCheckHeld(0x200)) {
                autoHelp = 0;
            }
        }
        if (menuCheckCancel(NULL, 0, 1)) {
            drawFreePicture(cmpPersonaWork.slot);
            cmpPersonaWork.state = 1;
            cmpPersonaMoveResult[0] = 1;
            cmpPersonaInitMovesFlagB = 0;
            cmpPersonaInitMoves();
            menuMoveStart(&cmpPersonaWork.move, 4, 26, 4, 26, 0, 0, 4);
            cmpPersonaWork.move.alphaTarget = 100;
            cmpPersonaWork.move.alpha = 100 << 16;
            cmpPersonaWaitMoves();
            stsResetSkillCursor();
            return 0;
        }
        if (menuCheckTriangle(0, 0)) {
            if (stsGetFirstSkillId(0) == DAT_SKILL_NULL) {
                goto cardError;
            }
            sndPlaySe(0, 0);
            stsSetSkillHelpOpen(1);
            cmpPersonaWork.state = 3;
        } else if (sysPadGetRepeatBits(0x100) && cmpPersonaWork.total >= 2) {
            moved = menuListMoveWrapPress(7, cmpPersonaWork.total, &cmpPersonaWork.cursor, &cmpPersonaWork.scroll, 0);
            if (moved == 1) {
                cmpPersonaWork.leftArrowOn = moved;
                goto cardMove;
            }
        } else if (sysPadGetRepeatBits(0x200) && cmpPersonaWork.total >= 2) {
            moved = menuListMoveWrapPress(7, cmpPersonaWork.total, &cmpPersonaWork.cursor, &cmpPersonaWork.scroll, 1);
            if (moved == 1) {
                cmpPersonaWork.rightArrowOn = moved;
cardMove:
                sndPlaySe(0, 2);
                cmpSetStatusPersonaId(cmpPersonaWork.count[cmpPersonaWork.cursor + cmpPersonaWork.scroll], cmpPersonaWork.menuWin->cursor);
                cmpPersonaMoveResult[0] = moved;
                cmpPersonaInitMovesFlagB = 0;
                stsResetSkillCursor();
                menuGaugeAnimReset();
            }
        } else if (menuCheckConfirm(cmpPersonaWork.menuWin, 0, 0) && cmpPersonaMoveResult[0] == 0) {
            confirmIndex = cmpPersonaWork.cursor + cmpPersonaWork.scroll;
            if (cmpPersonaSubMode) {
                group = btlFusionFindGroup(NULL, cmpPersonaWork.menuWin->cursor);
                if (group >= 0) {
                    btlGetFusionWork(group);
                }
                sndPlaySe(0, 5);
                sndPlaySe(0, 0);
                cmpPersonaEquipSelected(member, confirmIndex);
            } else {
cardError:
                sndPlaySe(0, 4);
            }
        } else {
            menuUpdateCursorRepeat();
            stsUpdateSkillCursor(0);
        }
        if (autoHelp != -1) {
            if (cmpPersonaInitMovesFlagB != 1) {
                return 0;
            }
            goto stepCardHelp;
        }
        if (cmpPersonaInitMovesFlagB == 0) {
            cmpPersonaOpenCardHelp();
            return 0;
        }
        goto checkCardHelp;
    case 3:
        if (menuCheckCancel(NULL, 0, 0) || sysPadCheckTrigger(0x1000)) {
            sndPlaySe(0, 1);
            stsSetSkillHelpOpen(0);
            cmpPersonaWork.state = 2;
        } else {
            stsUpdateSkillCursor(0);
        }
        if (!cmpPersonaInitMovesFlagB) {
            cmpPersonaOpenCardHelp();
            return 0;
        }
checkCardHelp:
        if (cmpPersonaInitMovesFlagB == 1) {
stepCardHelp:
            cmpPersonaMoveResult[0] = menuMoveUpdate(5, &cmpPersonaWork.cardMove);
            menuGaugeAnimStep();
        }
        return 0;
    case 1:
        if (menuCheckCancel(NULL, 0, 1)) {
            cmpSetStatusPersona(cmpPersonaWork.menuWin->cursor);
            cmpPersonaWork.state = 0;
            menuMoveStart(&cmpPersonaWork.titleMove, cmpPersonaWork.titleMove.x >> 16, cmpPersonaWork.titleMove.y >> 16, 480, 16, 1, 0, 8);
            menuMoveStart(&cmpPersonaWork.move, 4, 26, 128, 26, 1, 0, 4);
            cmpPersonaWork.move.alphaTarget = 100;
            cmpPersonaWork.move.alpha = 100 << 16;
            menuStripSetX(5);
            stsResetSkillCursor();
            for (;;) {
                motion = menuMoveUpdate(5, &cmpPersonaWork.titleMove);
                if (!(motion | menuClearBarMovesProc(5, &cmpPersonaWork.move))) {
                    break;
                }
                sysWaitFrame(0);
            }
            goto updateTitle;
        }
        if (menuCheckConfirm(cmpPersonaWork.menuWin, 0, 0)) {
            confirmIndex = cmpPersonaWork.cursor + cmpPersonaWork.scroll;
            compat = cmpGetPersonaCompat(sysGameWork.table[cmpPersonaWork.count[confirmIndex]].id & 0x7fff,
                                         perPartyList.slot[cmpPersonaWork.menuWin->cursor]);
            if (cmpPersonaWork.owners[confirmIndex] == -1 && compat != 4) {
                group = btlFusionFindGroup(NULL, cmpPersonaWork.menuWin->cursor);
                if (group >= 0) {
                    btlGetFusionWork(group);
                }
                sndPlaySe(0, 0);
                sndPlaySe(0, 5);
                cmpPersonaEquipSelected(member, confirmIndex);
                menuMoveUpdate(5, &cmpPersonaWork.titleMove);
            } else {
                sndPlaySe(0, 4);
                menuMoveUpdate(5, &cmpPersonaWork.titleMove);
            }
        } else if (sysPadGetRepeatBits(0x100) && cmpPersonaWork.menuWin->state >= 2) {
            if (--cmpPersonaWork.menuWin->cursor < 0) {
                if (menuGetCursorRepeat()) {
                    cmpPersonaWork.menuWin->cursor = 0;
                    menuSetCursorRepeat(1);
                    goto updateTitleAfterParty;
                }
                cmpPersonaWork.menuWin->cursor = cmpPersonaWork.menuWin->state - 1;
            }
            sndPlaySe(0, 2);
            cmpSetStatusPersona(cmpPersonaWork.menuWin->cursor);
            cmpPersonaWork.leftArrowOn = 1;
            cmpPersonaSelectOwned();
            goto afterPartyMove;
        } else if (sysPadGetRepeatBits(0x200) && cmpPersonaWork.menuWin->state >= 2) {
            if (++cmpPersonaWork.menuWin->cursor > cmpPersonaWork.menuWin->state - 1) {
                if (menuGetCursorRepeat()) {
                    cmpPersonaWork.menuWin->cursor = cmpPersonaWork.menuWin->state - 1;
                    menuSetCursorRepeat(1);
                    goto updateTitleAfterParty;
                }
                cmpPersonaWork.menuWin->cursor = 0;
            }
            sndPlaySe(0, 2);
            cmpSetStatusPersona(cmpPersonaWork.menuWin->cursor);
            cmpPersonaWork.rightArrowOn = 1;
            cmpPersonaSelectOwned();
afterPartyMove:
            stsResetSkillCursor();
            menuMoveStart(&cmpPersonaWork.titleMove, 480, 16, 352, 16, 1, 0, 8);
            menuSetCursorRepeat(1);
updateTitleAfterParty:
            menuMoveUpdate(5, &cmpPersonaWork.titleMove);
        } else if (sysPadCheckRepeat(0x10) && cmpPersonaWork.total >= 2) {
            if (menuListMoveWrapPress(7, cmpPersonaWork.total, &cmpPersonaWork.cursor, &cmpPersonaWork.scroll, 0) == 1) {
                goto listMove;
            }
updateTitle:
            menuMoveUpdate(5, &cmpPersonaWork.titleMove);
        } else if (sysPadCheckRepeat(0x40) && cmpPersonaWork.total >= 2) {
            if (menuListMoveWrapPress(7, cmpPersonaWork.total, &cmpPersonaWork.cursor, &cmpPersonaWork.scroll, 1) == 1) {
                goto listMove;
            }
            menuMoveUpdate(5, &cmpPersonaWork.titleMove);
        } else if (sysPadCheckRepeatDir(0x80)) {
            if (menuListMovePage(7, cmpPersonaWork.total, &cmpPersonaWork.cursor, &cmpPersonaWork.scroll, 0) == 1) {
                goto listMove;
            }
            menuMoveUpdate(5, &cmpPersonaWork.titleMove);
        } else if (sysPadCheckRepeatDir(0x20)) {
            if (menuListMovePage(7, cmpPersonaWork.total, &cmpPersonaWork.cursor, &cmpPersonaWork.scroll, 1) == 1) {
listMove:
                sndPlaySe(0, 2);
                cmpSetStatusPersonaId(cmpPersonaWork.count[cmpPersonaWork.cursor + cmpPersonaWork.scroll], cmpPersonaWork.menuWin->cursor);
                menuMoveUpdate(5, &cmpPersonaWork.titleMove);
            } else {
                menuMoveUpdate(5, &cmpPersonaWork.titleMove);
            }
        } else if (menuCheckSquare(0, 1)) {
            menuGaugeAnimReset();
            cmpPersonaWork.state = 2;
            cmpSetStatusPersonaId(cmpPersonaWork.count[cmpPersonaWork.cursor + cmpPersonaWork.scroll], cmpPersonaWork.menuWin->cursor);
            cmpPersonaWork.value = 0;
            stsResetSkillCursor();
            cmpPersonaInitMoves();
            menuMoveStart(&cmpPersonaWork.move, 4, 26, 4, 26, 0, 0, 4);
            cmpPersonaWork.move.alphaTarget = 100;
            cmpPersonaWork.move.alpha = 100 << 16;
            cmpPersonaWaitMoves();
            menuMoveUpdate(5, &cmpPersonaWork.titleMove);
        } else {
            menuUpdateCursorRepeat();
            menuMoveUpdate(5, &cmpPersonaWork.titleMove);
        }
        return 0;
    }
}
#else
INCLUDE_ASM(cmpPersonaUpdateList);
#endif

#ifdef NON_MATCHING
/* Branch layout and register allocation (731 words differ; 735 vs 745 words) */
s32 cmpPersonaChangeUpdate(void)
{
    const u8 *slots = perPartyList.slot;
    sysGameRec_t *members = sysGameWork.member;
    sysGameRec_t *member = &members[slots[cmpPersonaWork.menuWin->cursor]];
    s32 state = cmpPersonaWork.state;
    s32 moved;
    s32 index;
    s32 compat;
    s32 autoHelp;
    s32 slot;
    s32 result;
    s32 cardMoveState;

    if (state == 2) {
        goto card;
    }
    if (state == 3) {
        goto skillHelp;
    }

    if (!sysPadCheckHeld(0x100)) {
        goto rightHeld;
    }
    result = menuCheckCancel(NULL, 0, 1);
    if (result) {
        goto titleUpdate;
    }
    goto listInput;

rightHeld:
    sysPadCheckHeld(0x200);
    if (menuCheckCancel(NULL, 0, 1)) {
        result = 1;
        goto titleUpdate;
    }
listInput:
    if (menuCheckConfirm(cmpPersonaWork.menuWin, 0, 0)) {
        index = cmpPersonaWork.cursor + cmpPersonaWork.scroll;
        compat = cmpGetPersonaCompat(sysGameWork.table[cmpPersonaWork.count[index]].id & 0x7fff,
                                     slots[cmpPersonaWork.menuWin->cursor]);
        if (cmpPersonaWork.owners[index] == -1 && compat != 4) {
            cmpPersonaApplyChange(member, index);
        } else {
            sndPlaySe(0, 4);
        }
    } else if (sysPadCheckRepeat(0x10) && cmpPersonaWork.total >= 2) {
        if (menuListMoveWrapPress(7, cmpPersonaWork.total, &cmpPersonaWork.cursor, &cmpPersonaWork.scroll, 0) == 1) {
            goto listMoved;
        }
    } else if (sysPadCheckRepeat(0x40) && cmpPersonaWork.total >= 2) {
        if (menuListMoveWrapPress(7, cmpPersonaWork.total, &cmpPersonaWork.cursor, &cmpPersonaWork.scroll, 1) == 1) {
            goto listMoved;
        }
    } else if (sysPadCheckRepeatDir(0x80)) {
        if (menuListMovePage(7, cmpPersonaWork.total, &cmpPersonaWork.cursor, &cmpPersonaWork.scroll, 0) == 1) {
            goto listMoved;
        }
    } else if (sysPadCheckRepeatDir(0x20)) {
        if (menuListMovePage(7, cmpPersonaWork.total, &cmpPersonaWork.cursor, &cmpPersonaWork.scroll, 1) == 1) {
listMoved:
            sndPlaySe(0, 2);
            cmpSetStatusPersonaId(cmpPersonaWork.count[cmpPersonaWork.cursor + cmpPersonaWork.scroll],
                                  cmpPersonaWork.menuWin->cursor);
        }
    } else if (menuCheckSquare(0, 1)) {
        menuGaugeAnimReset();
        cmpPersonaWork.state = 2;
        cmpSetStatusPersonaId(cmpPersonaWork.count[cmpPersonaWork.cursor + cmpPersonaWork.scroll],
                              cmpPersonaWork.menuWin->cursor);
        cmpPersonaWork.value = 0;
        stsResetSkillCursor();
        cmpPersonaInitMoves();
        menuMoveStart(&cmpPersonaWork.move, 4, 26, 4, 26, 0, 0, 4);
        cmpPersonaWork.move.alphaTarget = 100;
        cmpPersonaWork.move.alpha = 100 << 16;
        cmpPersonaWaitMoves();
    } else {
        menuUpdateCursorRepeat();
    }
    result = 0;
titleUpdate:
    menuMoveUpdate(5, &cmpPersonaWork.titleMove);
    return result;

card:
    autoHelp = 0;
    if (!sysPadCheckHeld(0x100)) {
        autoHelp = -1;
        if (sysPadCheckHeld(0x200)) {
            autoHelp = 0;
        }
    }
    if (menuCheckCancel(NULL, 0, 1)) {
        drawFreePicture(cmpPersonaWork.slot);
        cmpPersonaWork.state = 1;
        cmpPersonaMoveResult[0] = 1;
        cmpPersonaInitMovesFlagB = 0;
        stsResetSkillCursor();
        cmpPersonaInitMoves();
        menuMoveStart(&cmpPersonaWork.move, 4, 26, 4, 26, 0, 0, 4);
        cmpPersonaWork.move.alphaTarget = 100;
        cmpPersonaWork.move.alpha = 100 << 16;
        cmpPersonaWaitMoves();
        return 0;
    }
    if (menuCheckTriangle(0, 0)) {
        if (stsGetFirstSkillId(0) != DAT_SKILL_NULL) {
            sndPlaySe(0, 0);
            stsSetSkillHelpOpen(1);
            cmpPersonaWork.state = 3;
        } else {
            goto cardError;
        }
    } else if (sysPadGetRepeatBits(0x100) && cmpPersonaWork.total >= 2) {
        moved = menuListMoveWrapPress(7, cmpPersonaWork.total, &cmpPersonaWork.cursor, &cmpPersonaWork.scroll, 0);
        if (moved == 1) {
            cmpPersonaWork.leftArrowOn = moved;
            goto cardMoved;
        }
    } else if (sysPadGetRepeatBits(0x200) && cmpPersonaWork.total >= 2) {
        moved = menuListMoveWrapPress(7, cmpPersonaWork.total, &cmpPersonaWork.cursor, &cmpPersonaWork.scroll, 1);
        if (moved == 1) {
            cmpPersonaWork.rightArrowOn = moved;
cardMoved:
            sndPlaySe(0, 2);
            cmpSetStatusPersonaId(cmpPersonaWork.count[cmpPersonaWork.cursor + cmpPersonaWork.scroll],
                                  cmpPersonaWork.menuWin->cursor);
            cmpPersonaMoveResult[0] = moved;
            cmpPersonaInitMovesFlagB = 0;
            stsResetSkillCursor();
            menuGaugeAnimReset();
        }
    } else if (menuCheckConfirm(cmpPersonaWork.menuWin, 0, 0) && !cmpPersonaMoveResult[0]) {
        index = cmpPersonaWork.cursor + cmpPersonaWork.scroll;
        if (cmpPersonaSubMode) {
            cmpPersonaApplyChange(member, index);
        } else {
cardError:
            sndPlaySe(0, 4);
        }
    } else {
        menuUpdateCursorRepeat();
        stsUpdateSkillCursor(0);
    }
    cardMoveState = cmpPersonaInitMovesFlagB;
    if (autoHelp == -1 && !cardMoveState) {
        drawFreePicture(cmpPersonaWork.slot);
        slot = drawFindFreePictureSlot();
        cmpPersonaWork.slot = slot;
        stsSetStatusHelp(0, slot, 0);
        menuMoveStart(&cmpPersonaWork.cardMove, 480, 34, 376, 34, 1, 0, 4);
        cmpPersonaInitMovesFlagB = 1;
        return 0;
    }
    goto cardUpdate;

skillHelp:
    if (menuCheckCancel(NULL, 0, 0) || sysPadCheckTrigger(0x1000)) {
        sndPlaySe(0, 1);
        stsSetSkillHelpOpen(0);
        cmpPersonaWork.state = 2;
    } else {
        stsUpdateSkillCursor(0);
    }
    cardMoveState = cmpPersonaInitMovesFlagB;
    if (!cardMoveState) {
        drawFreePicture(cmpPersonaWork.slot);
        slot = drawFindFreePictureSlot();
        cmpPersonaWork.slot = slot;
        stsSetStatusHelp(0, slot, 0);
        menuMoveStart(&cmpPersonaWork.cardMove, 480, 34, 376, 34, 1, 0, 4);
        cmpPersonaInitMovesFlagB = 1;
        return 0;
    }
cardUpdate:
    if (cardMoveState == 1) {
        cmpPersonaMoveResult[0] = menuMoveUpdate(5, &cmpPersonaWork.cardMove);
        menuGaugeAnimStep();
    }
    return 0;
}
#else
INCLUDE_ASM(cmpPersonaChangeUpdate);
#endif

INCLUDE_ASM(cmpPersonaDrawCard);
INCLUDE_ASM(btlCmdMenuDrawPersonaCard);
