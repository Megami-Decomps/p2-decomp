#include "common.h"
#include "battle/btlAct.h"
#include "battle/btlBgTable22.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlMain.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "camp/cmpEquip.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "contact/emtEmotion.h"
#include "debug/dbgHit.h"
#include "debug/dbgModelMenu.h"
#include "dungeon/cmbMap.h"
#include "effect/efcEclipseMirror.h"
#include "effect/efcGry.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcStagnantAir.h"
#include "effect/efcSummonGuards.h"
#include "encount/encRoll.h"
#include "event/eflwBranchFunc.h"
#include "event/evtScript.h"
#include "facility/fclPersona.h"
#include "field/fldAutoMap.h"
#include "field/fldChara.h"
#include "field/fldMain.h"
#include "field/fldPictureSprite.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "gte/gteMatrix.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/menuItem.h"
#include "menu/menuWin.h"
#include "menu/mmpAnalyzeMember.h"
#include "movie/movPlayer.h"
#include "quest/qstDraw.h"
#include "quest/qstEditor.h"
#include "quest/qstScreen.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"
#include "title/ttlMessage.h"

static inline qstPhaseBackup_t *qstEventSavePhase(qstDeletePhaseWork_t *work)
{
    u8 *base = (u8 *)work + work->cur_rec * (s32)sizeof(qstPhaseBackup_t);
    return (qstPhaseBackup_t *)(base + __builtin_offsetof(qstDeletePhaseWork_t, rec));
}

static inline s32 qstFindPlaceMark(s32 x, s32 z)
{
    s32 map, floor;
    qstDeletePhaseWork_t *work;
    qstPhaseBackup_t *records;
    qstPlace_t *place;
    s32 i;

    fldGetMapRoom(&map, &floor);
    work = work1411E8Ptr;
    records = work->rec;
    place = records[work->cur_rec].place;
    for (i = 0; i != 32; i++, place++) {
        if (place->used && place->room < 0) {
            u32 floorCode;
            s32 placeX, placeZ;
            s32 cellX, cellZ, placeFloor;

            placeZ = place->z;
            placeX = place->x;
            floorCode = place->floor;
            cellX = (s32)((u32)placeX + 255) / 256;
            cellZ = -((s32)((u32)placeZ - 255) / 256);
            placeFloor = floorCode & 255;
            if ((s32)((floorCode >> 8) & 255) != map) {
                continue;
            }
            if (placeFloor == floor && x == cellX && z == cellZ) {
                return i;
            }
        }
    }
    return -1;
}

static inline u32 qstRoomAdvance(u32 *index)
{
    u32 next = *index + 1;
    *index = next;
    return next;
}

static inline void qstNpcPlacePosHelp(void)
{
    s32 oldLabel = qstHelpBarLabel;
    s32 textId = 0x29;
    s32 label = 0x1B;

    qstHelpTextId = textId;
    qstHelpBarLabelPrev = oldLabel;
    qstHelpLabel = label;
    qstHelpBarLabel = label;
    qstHelpMode = 0;
}
static inline s32 qstNpcPlaceSelectedNoPicture(void)
{
    qstDeletePhaseWork_t *work = work1411E8Ptr;
    s32 index = work->cur_rec;
    s32 npcIndex = qstNpcTop + qstNpcCursor;
    qstPhaseBackup_t *phase = &work->rec[index];
    return qstCheckNoPicture(phase->npc[npcIndex].picture);
}

static inline void qstSceneBattleSelect(void)
{
    const u8 *entry;
    s32 i;
    s32 area;
    qstScene_t *scene = qstGetScene(qstSceneIndex);
    const s32 count = 38;
    u8 *args = qstSceneBattleArgs;
    s32 row, selected, value;

    qstSceneBattleArg = (u16)scene->data.args[0];
    area = (u16)scene->data.args[1];
    memset(args, 1, sizeof(qstSceneBattleArgs));
    entry = qstSceneBattleTable;
    for (i = 0; i < count; i++, entry++) {
        s32 id = *entry;
        s32 first = encGetSet(encGetArea(area)->set[0])[1];
        if (first != 0 && id == first)
            break;
        menuListMove(10, count, &qstSceneBattleCursor.listPos, &qstSceneBattleTop.listPos, 1);
    }
    if (i == count) {
        qstSceneBattleTop.word = 0;
        qstSceneBattleCursor.word = 0;
    }
    row = qstSceneBattleTop.word;
    selected = qstSceneBattleCursor.word;
    value = qstSceneBattleArg;
    qstSceneBattleArgs[row + selected] = value;
}

static inline __attribute__((always_inline)) s32 qstNpcPlaceFindMapCell(s32 map, s32 floor, s32 x, s32 y,
                                                                      s32 firstIndex)
{
    qstPlace_t *place = work1411E8Ptr->rec[work1411E8Ptr->cur_rec].place;
    s32 i = 0;

    do {
        if (place->used && place->room < 0) {
            s32 cellY = -((s32)(place->z - 255) / 256);
            s32 cellX = (s32)(place->x + 255) / 256;
            u32 location = place->floor;

            if (((location >> 8) & 255) == map && (location & 255) == floor &&
                x == cellX && y == cellY)
                return i + firstIndex;
        }
        i++;
        place++;
    } while (i != 32);
    return firstIndex - 1;
}

static inline u16 qstSceneReadInputGlyph(const u8 *p)
{
    return (p[0] << 8) | p[1];
}
static inline __attribute__((always_inline)) s32 qstSceneInputTextSize(const u8 *text)
{
    s32 count = 1;

    /* Size includes the terminating glyph. */
    if (qstSceneReadInputGlyph(text) == 0xFFFF)
        return 2;
    do {
        count++;
        text += 2;
    } while (qstSceneReadInputGlyph(text) != 0xFFFF);
    return count * 2;
}
static inline __attribute__((always_inline)) u16 *qstSceneWriteInputText(u16 *out, const u8 *text, s32 len)
{
    s32 i;
    s32 count = len >> 1;
    s32 pad = len % 4;

    if (count > 0) {
        i = 0;
        do {
            *out++ = qstSceneReadInputGlyph(text);
            text += 2;
            i++;
        } while (i != count);
    }
    pad /= 2;
    if (pad > 0) {
        i = 0;
        do {
            *out++ = 0xFFFF;
            i++;
        } while (i != pad);
    }
    return out;
}
static inline __attribute__((always_inline)) void qstSceneWriteMsg(qstScene_t *scene, qstDeletePhaseWork_t *work,
        s32 entrySize, s32 textCount, s32 a1, u16 a2, u16 a3, u16 a4)
{
    s32 len;
    s32 i;
    u16 *out;
    qstSceneEditMsgCopyWork_t *size;
    qstSceneEditMsgCopyWorkC_t *count;
    const u8 (*text)[0x100];

    scene->size = entrySize - 2;
    scene->kind = 0x1001;
    scene->data.args[0] = a1;
    scene->data.args[1] = a2;
    scene->data.args[2] = a3;
    scene->data.args[3] = a4;

    /* The speaker text precedes the count and length-prefixed dialogue lines. */
    size = (qstSceneEditMsgCopyWork_t *)(scene + 1);
    len = qstSceneInputTextSize(work->qstGetSpeakerBufBuf);
    size->value = len;
    out = qstSceneWriteInputText((u16 *)(size + 1), work->qstGetSpeakerBufBuf, len);
    count = (qstSceneEditMsgCopyWorkC_t *)out;
    count->value = textCount;
    size = (qstSceneEditMsgCopyWork_t *)(count + 1);

    if (textCount > 0) {
        text = work->sceneMsgText;
        i = 0;
        do {
            len = qstSceneInputTextSize(*text);
            size->value = len;
            out = qstSceneWriteInputText((u16 *)(size + 1), *text, len);
            size = (qstSceneEditMsgCopyWork_t *)out;
            text++;
            i++;
        } while (i != textCount);
    }
}

static inline __attribute__((always_inline)) void qstPhaseListCopyScroll(s32 direction)
{
    menuMove_t *slot;
    s32 x;
    s32 moving;

    for (slot = qstPhaseListCopySlots, x = 16; x != 476; slot++, x += 46)
        menuMoveStart(slot, x, 59, x + direction * 46, 59, 1, 0, 4);
    qstPhaseListCopyCursor -= direction;
    do {
        moving = 0;
        for (slot = qstPhaseListCopySlots; slot != qstPhaseListCopySlots + 10; slot++)
            moving |= menuClearBarMovesProc(5, slot);
    } while (moving != 0);
    qstPhaseListCopyCursor += direction;
    qstPhaseListCopyTop -= direction;
    for (slot = qstPhaseListCopySlots, x = 16; x != 476; slot++, x += 46)
        menuMoveStart(slot, x, 59, x, 59, 0, 0, 4);
}
static inline __attribute__((always_inline)) void qstPhaseListCopyMoveCursor(s32 cursor)
{
    s32 x = cursor * 46 + 101;
    menuMoveStart(&qstPhaseListCopyCursorPanel, x, 59, x, 59, 0, 0, 4);
}

static inline __attribute__((always_inline)) void qstPictureSelectHelp(s32 textId)
{
    qstHelpTextId = textId;
    qstHelpBarLabelPrev = qstHelpBarLabel;
    qstHelpBarLabel = 0x1C;
    qstHelpLabel = 0x1C;
    qstHelpMode = 0;
}
static inline __attribute__((always_inline)) void qstPictureReleasePreview(void)
{
    if (qstPicturePreviewId != 0) {
        drawFreePicture(qstPicturePreviewTex);
        sysMemFree(qstPicturePreviewBuf);
        sysMemFree(qstPicturePreviewData);
        qstPicturePreviewTex = 0;
        qstPicturePreviewBuf = NULL;
        qstPicturePreviewData = NULL;
        qstPicturePreviewId = 0;
    }
}
static inline __attribute__((always_inline)) const qstPicture_t *qstPictureSelectEntry(s32 index)
{
    switch (qstButtonCursor) {
    case 1:
        return &qstPictureDemon[index];
    case 2:
        return &qstPictureOther[index];
    case 0:
        return &qstPictureHuman[index];
    default:
        return NULL;
    }
}
static inline __attribute__((always_inline)) s32 qstPictureCopyNoPictureText(u8 *message)
{
    s32 i;

    for (i = 0; qstNpcNoPictureMsg[i] != 0xFF || qstNpcNoPictureMsg[i + 1] != 0xFF; i++)
        message[i] = qstNpcNoPictureMsg[i];
    return i;
}

static inline __attribute__((always_inline)) s16 qstSceneCopyItemList(s16 first, const s16 *tail)
{
    s16 count = 1;
    s16 *out = &fldLocation.itemSelectWork[1];

    if (first >= 0) {
        do {
            *out++ = first;
            count++;
            first = *tail++;
        } while (first >= 0);
    }
    return count;
}
static inline void qstWriteSceneItemCommand(u8 *out, s16 id, s16 count)
{
    qstSceneItemCommand_t *command = (qstSceneItemCommand_t *)out;
    command->quantity = count;
    command->itemId = id;
    command->header.kind = 0x1008;
    command->header.size = sizeof(*command) - sizeof(command->header.size);
}

static inline s16 qstScenePanelX(void)
{
    return qstSceneTypePanel.x >> 16;
}
static inline s16 qstScenePanelY(void)
{
    return qstSceneTypePanel.y >> 16;
}
static inline s16 qstScenePanelAlpha(void)
{
    return qstSceneTypePanel.alpha >> 16;
}

INCLUDE_ASM(qstPhaseListUpdate);
INCLUDE_ASM(qstPhaseListRunWidgets);
INCLUDE_ASM(qstPhaseListResumeInit);
INCLUDE_ASM(qstPhaseListStartSlide);
INCLUDE_ASM(qstPhaseListSelectUpdate);

void j_qstResetMovesB(void)
{
    qstResetMoves();
}

void qstPhaseListCreateUpdate(void)
{
    qstNextScreen = 6;
}

void j_qstResetMovesC(void)
{
    qstResetMoves();
}

void qstPhaseListEditUpdate(void)
{
    qstNextScreen = 7;
}

void qstPhaseListCopyInit(void)
{
    qstDeletePhaseWork_t *work = work1411E8Ptr;
    s32 count = work->recCount;
    s32 phase = work->cur_rec;
    s32 x;
    s32 previousLabel;
    s32 textId = 0x12;
    s32 label = 0x19;
    menuMove_t *slot;

    qstPhaseListCopySrc = phase;
    if (count < 9) {
        qstPhaseListCopyTop = 0;
        qstPhaseListCopyCursor = phase;
    } else {
        s32 lastTop = count - 8;
        if (phase > lastTop) {
            qstPhaseListCopyTop = lastTop;
            qstPhaseListCopyCursor = phase - count + 8;
        } else {
            qstPhaseListCopyTop = phase;
            qstPhaseListCopyCursor = 0;
        }
    }
    qstPhaseListBlinkTimer = 0;
    qstPhaseListBlinkOn = 0;
    qstPhaseListCopyFlash.anim = 0;
    menuDialogInitYesNo(0);

    previousLabel = qstHelpBarLabel;
    qstHelpTextId = textId;
    qstHelpBarLabelPrev = previousLabel;
    qstHelpLabel = label;
    qstHelpBarLabel = label;
    qstHelpMode = 0;
    qstResetMoves();

    menuMoveStart(&qstPhaseListCopyFrame, 480, 32, 56, 32, 1, 0, 4);
    slot = qstPhaseListCopySlots;
    x = 440;
    do {
        menuMoveStart(slot, x, 59, x - 424, 59, 1, 0, 4);
        slot++;
        x += 46;
    } while (x != 900);
    x = qstPhaseListCopyCursor * 46;
    menuMoveStart(&qstPhaseListCopyCursorPanel, x + 535, 59, x + 101, 59, 1, 0, 4);
    menuMoveStart(&qstPhaseListCopyInfoPanel, -222, 134, 19, 134, 1, 0, 8);
    qstPhaseListUpdateFunc = qstPhaseListUpdateCopyPanels;
    menuSetCursorRepeat(1);
}

INCLUDE_ASM(qstPhaseListUpdateCopyPanels);
INCLUDE_ASM(qstPhaseListDeleteInit);
INCLUDE_ASM(qstPhaseListUpdateDeleteTimer);
INCLUDE_ASM(qstPhaseListSaveInit);

void qstPhaseListExitInit(void)
{
    qstResetMoves();
}

void qstPhaseListExitUpdate(void)
{
    qstNextScreen = 2;
}

INCLUDE_ASM(qstPhaseListResetPanels);

s32 qstPhaseListUpdatePanels(void)
{
    s32 moving = menuMoveUpdate(5, &qstPhaseListTitlePanel);
    s32 i;

    for (i = 0; i < 2; i++) {
        moving |= menuMoveUpdate(5, &qstPhaseListPanels[i]);
    }
    qstPhaseListPanelsMoving = moving;
    return moving;
}

INCLUDE_ASM(qstPhaseListUpdateSlide);
INCLUDE_ASM(qstPhaseListDrawPanels);

void qstPhaseListInit(void)
{
    qstWidgetFn *widget = qstPhaseListWidgets;
    qstDeletePhaseWork_t *work;
    s32 count;
    s32 previousLabel;

    qstPhaseListNextSub = qstPhaseListCurSub = 5;
    do {
        *widget = NULL;
    } while (++widget != &qstPhaseListWidgets[3]);

    qstInitButtonMoves();
    work = work1411E8Ptr;
    count = work->recCount;
    if (count > 0) {
        if (count == 64) {
            qstButtonDisabled[2] = qstButtonDisabled[0] = 1;
        } else if (count < 64) {
            qstButtonDisabled[2] = qstButtonDisabled[0] = 0;
        }
    } else {
        qstButtonDisabled[1] = 1;
        qstButtonDisabled[2] = 1;
        qstButtonDisabled[3] = 1;
        qstButtonCursor = 0;
    }
    if (qstPrevScreen != 7) {
        s32 phase;

        work->cur_rec = 0;
        phase = work1411E8Ptr->cur_rec;
        menuMoveStart(&qstPhaseListTitlePanel, -222, 28, 113, 28, 1, 0, 4);
        menuMoveStart(&qstPhaseListPanels[0], -356, 69, 111, 69, 1, 0, 4);
        menuMoveStart(&qstPhaseListPanels[1], -356, 69, -356, 69, 1, 0, 4);
        qstPhaseListPanelPhase[1] = phase + 1;
        qstPhaseListPanelPhase[0] = phase;
    }
    qstPhaseListWidgets[0] = qstPhaseListUpdatePanels;
    qstPhaseIndex = work1411E8Ptr->cur_rec;
    qstHelpTextId = qstPhaseListHelpIds[qstButtonCursor];
    qstPhaseListTitleFade = 0;
    qstPhaseListPanelFade = 0;
    qstPhaseListNextFade = 0;
    qstHelpLabel = 25;
    qstHelpMode = 0;
    previousLabel = qstHelpBarLabel;
    qstHelpBarLabelPrev = previousLabel;
    qstHelpBarLabel = 25;
    if (previousLabel != 25)
        menuStartSideBarMoveIn();
}

INCLUDE_ASM(qstPhaseListSaveUpdate);
INCLUDE_ASM(qstPhaseListSelectInit);

#ifdef NON_MATCHING
/* 261 aligned diffs: phase-copy loop scheduling, cursor movement, and merged sound tails */
void qstPhaseListCopyUpdate(void)
{
    menuMove_t *slot;
    s32 selection;

    if (!qstCheckPanelIdle(&qstPhaseListCopyFrame))
        return;
    if (!qstCheckPanelIdle(&qstPhaseListCopyCursorPanel))
        return;
    if (!qstCheckPanelIdle(&qstPhaseListCopyInfoPanel))
        return;
    for (slot = qstPhaseListCopySlots; slot != qstPhaseListCopySlots + 10; slot++) {
        if (!qstCheckPanelIdle(slot))
            return;
    }

    selection = qstPhaseListCopyCursor + qstPhaseListCopyTop;
    if (sysPadCheckTrigger(0x4000)) {
        sndPlaySe(0, 1);
        qstPhaseListNextSub = 6;
        qstHelpTextId = 10;
        qstHelpBarLabelPrev = qstHelpBarLabel;
        qstHelpBarLabel = 25;
        qstHelpLabel = 25;
        qstHelpMode = 0;
    }
    if (sysPadCheckTrigger(0x2000)) {
        if (work1411E8Ptr->recCount != 64) {
            sndPlaySe(0, 0);
            menuRunFlashSync(&qstPhaseListCopyFlash);
            if (menuDialogRunYesNo(qstPhaseListMsgCopy, qstPhaseListYesNo, 0) == 1) {
                qstDeletePhaseWork_t *work = work1411E8Ptr;
                s32 source = work->cur_rec;
                s32 insert = qstPhaseListCopyTop + qstPhaseListCopyCursor + 1;
                s32 i, movedCount = 0;

                work->editRec = work->rec[source];
                if (insert < 63) {
                    qstDeletePhaseWork_t *records = work1411E8Ptr;
                    s32 moveCount = 63 - insert;
                    i = 63;
                    do {
                        records->rec[i] = work1411E8Ptr->rec[i - 1];
                        --i;
                    } while (++movedCount != moveCount);
                }
                work = work1411E8Ptr;
                work->rec[insert] = work->editRec;
                if (source >= insert) {
                    s32 moved = ++work->cur_rec;
                    qstPhaseListCopySrc = moved;
                    qstPhaseIndex = moved;
                }
                work->recCount++;
                qstPhaseListNextSub = 6;
                qstPhaseIndex = insert;
                work->cur_rec = insert;
            }
        } else {
            sndPlaySe(0, 4);
        }
        return;
    }
    if (sysPadCheckRepeat(0x80)) {
        if (qstPhaseListCopyCursor > 0) {
            qstPhaseListCopyCursor--;
            sndPlaySe(0, 2);
            qstPhaseListCopyMoveCursor(qstPhaseListCopyCursor);
        } else if (qstPhaseListCopyTop > 0) {
            sndPlaySe(0, 2);
            qstPhaseListCopyScroll(1);
        } else {
            s32 count = work1411E8Ptr->recCount;
            if (count >= 2) {
                if (count >= 8) {
                    qstPhaseListCopyCursor = 7;
                    qstPhaseListCopyTop = count - 8;
                    qstPhaseListCopyMoveCursor(7);
                    sndPlaySe(0, 2);
                } else {
                    qstPhaseListCopyCursor = count - 1;
                    qstPhaseListCopyTop = 0;
                    qstPhaseListCopyMoveCursor(count - 1);
                    sndPlaySe(0, 2);
                }
            }
        }
        goto resetRepeat;
    }
    if (sysPadCheckRepeat(0x20)) {
        s32 cursor = qstPhaseListCopyCursor;
        s32 count;
        if (cursor >= 7)
            goto scrollAfterLast;
        count = work1411E8Ptr->recCount;
        if (selection < count - 1)
            goto advanceCursor;
        if (count < 2)
            goto resetRepeat;
        goto wrapFirst;
scrollAfterLast:
        count = work1411E8Ptr->recCount;
        if (selection >= count - 1) {
            if (count < 2)
                goto resetRepeat;
            goto wrapFirst;
        }
        sndPlaySe(0, 2);
        qstPhaseListCopyScroll(-1);
        goto resetRepeat;
advanceCursor:
        qstPhaseListCopyCursor = cursor + 1;
        sndPlaySe(0, 2);
        qstPhaseListCopyMoveCursor(qstPhaseListCopyCursor);
        goto resetRepeat;
    }
    if (sysPadGetRepeatBits(0x200)) {
        s32 count = work1411E8Ptr->recCount;
        if (count < 8) {
            if (qstPhaseListCopyCursor < count - 1) {
                sndPlaySe(0, 2);
                count = work1411E8Ptr->recCount;
                qstPhaseListCopyCursor = count - 1;
                qstPhaseListCopyMoveCursor(count - 1);
            } else if (menuGetCursorRepeat() == 0 && work1411E8Ptr->recCount >= 2) {
                goto wrapFirst;
            }
        } else if (qstPhaseListCopyTop >= count - 8) {
            if (qstPhaseListCopyCursor < 7) {
                sndPlaySe(0, 2);
                qstPhaseListCopyCursor = 7;
                qstPhaseListCopyMoveCursor(7);
            } else if (menuGetCursorRepeat() == 0 && work1411E8Ptr->recCount >= 2) {
                qstPhaseListCopyTop = 0;
                qstPhaseListCopyCursor = 0;
                qstPhaseListCopyMoveCursor(0);
                sndPlaySe(0, 2);
            }
        } else {
            sndPlaySe(0, 2);
            qstPhaseListCopyScroll(-1);
        }
        goto resetRepeat;
    }
    if (sysPadGetRepeatBits(0x100)) {
        if (qstPhaseListCopyTop > 0) {
            sndPlaySe(0, 2);
            qstPhaseListCopyScroll(1);
        } else if (qstPhaseListCopyCursor > 0) {
            sndPlaySe(0, 2);
            qstPhaseListCopyCursor = 0;
            qstPhaseListCopyMoveCursor(0);
        } else if (menuGetCursorRepeat() == 0) {
            s32 count = work1411E8Ptr->recCount;
            if (count >= 8) {
                qstPhaseListCopyTop = count - 8;
                qstPhaseListCopyCursor = 7;
                qstPhaseListCopyMoveCursor(7);
                sndPlaySe(0, 2);
            } else if (count >= 2) {
                s32 x = (101 - 46) + count * 46;
                qstPhaseListCopyTop = 0;
                qstPhaseListCopyCursor = count - 1;
                menuMoveStart(&qstPhaseListCopyCursorPanel, x, 59, x, 59, 0, 0, 4);
                sndPlaySe(0, 2);
            }
        }
        goto resetRepeat;
    }
    menuUpdateCursorRepeat();
    return;

wrapFirst:
    qstPhaseListCopyCursor = 0;
    qstPhaseListCopyTop = 0;
    qstPhaseListCopyMoveCursor(0);
    sndPlaySe(0, 2);
resetRepeat:
    menuSetCursorRepeat(1);
}
#else
INCLUDE_ASM(qstPhaseListCopyUpdate);
#endif

#ifdef NON_MATCHING
/* 180 aligned diffs: copy-list register allocation, color setup scheduling and sprite literal relocations */
void qstPhaseListDraw(void)
{
    s32 sub;

    switch (qstPhaseListCurSub) {
    case 3:
    case 5:
        goto drawDialog;
    case 2:
        goto drawCopyList;
    }
    menuStripDraw();
    if (qstPhaseListCurSub == 2)
        goto drawCopyInfo;

drawPanels:
    if (work1411E8Ptr->recCount > 0) {
        menuMove_t *panel;
        s32 *phase;
        s32 i;

        qstDrawPhaseTitle(32, qstPhaseListTitlePanel.x >> 16, qstPhaseListTitlePanel.y >> 16,
                          (qstPhaseListTitlePanel.alpha >> 16) - qstPhaseListTitleFade, 0, 0);
        panel = qstPhaseListPanels;
        phase = qstPhaseListPanelPhase;
        i = 0;
        do {
            s32 alpha = qstPhaseListTitlePanel.alpha >> 16;
            s16 x = panel->x >> 16;
            s16 y = panel->y >> 16;

            if (i == 0)
                alpha -= qstPhaseListPanelFade;
            else if (i == 1)
                alpha -= qstPhaseListNextFade;
            i++;
            panel++;
            qstDrawPhasePanels(32, *phase, x, y, alpha, 0);
            phase++;
        } while (i != 2);
    }

drawArrows:
    if (work1411E8Ptr->recCount < 2)
        return;
    sub = qstPhaseListNextSub;
    if (sub == 2) {
        if (!qstPhaseListPanelsMoving) {
            menuDrawSpriteGlow(219, 28, 0, 32, 16, 24, 36, 57);
            menuDrawSpriteGlow(219, 28, 24, 32, 16, 24, 428, 57);
        }
        return;
    }
    if ((u32)sub - 5 < 2) {
        s32 x = qstPhaseListTitlePanel.x >> 16;
        s32 y = (qstPhaseListTitlePanel.y >> 16) + 1;
        s32 left = 0;
        s32 right = 0;

        if (qstPhaseListArrowLeft)
            goto bounceLeft;
checkRight:
        if (qstPhaseListArrowRight[0])
            goto bounceRight;
drawSubArrows:
        menuDrawSpriteGlow(226, 32, 0, 0, 16, 16, left + x + 4, y);
        menuDrawSpriteGlow(226, 32, 16, 0, 16, 16, right + x + 110, y);
        return;

bounceRight:
        right = 2;
        qstPhaseListArrowRight[0] = 0;
        goto drawSubArrows;

bounceLeft:
        qstPhaseListArrowLeft = 0;
        left = -2;
        goto checkRight;
    }
    return;

drawDialog:
    menuDialogDraw(12);
    menuStripDraw();
    if (qstPhaseListCurSub != 2)
        goto drawPanels;
drawCopyInfo:
    if (work1411E8Ptr->recCount > 0) {
        s32 x = qstPhaseListCopyInfoPanel.x >> 16;
        s32 y = qstPhaseListCopyInfoPanel.y >> 16;
        s32 alpha = (qstPhaseListCopyInfoPanel.alpha >> 16) - qstPhaseListTitleFade;

        qstDrawPhaseTitle(32, x, y, alpha, 0, 1);
        y += 41;
        qstDrawStartPanel(32, work1411E8Ptr->cur_rec, x - 6, y, alpha, 0, 1);
        qstDrawTriggerPanel(32, work1411E8Ptr->cur_rec, x + 224, y, alpha, 0, 1);
    }
    goto drawArrows;

drawCopyList:
    {
        s32 opacity = qstPhaseListCopyFrame.alpha >> 16;
        s16 x = qstPhaseListCopyFrame.x >> 16;
        s16 y = qstPhaseListCopyFrame.y >> 16;
        u16 cellX;
        s16 cellY, frameY;
        s32 i, selection;
        u32 tint, activeColor, unusedColor, usedColor;
        menuMove_t *slot;

        qstDrawEventListFrame(32, x, y, opacity);
        tint = (u32)(opacity * 229 / 100) << 24;
        activeColor = tint | 0x27E072;
        unusedColor = tint | 0x4B4B4B;
        selection = qstPhaseListCopyTop + qstPhaseListCopyCursor + 1;
        cellX = x + 26;
        cellY = y + 60;
        usedColor = tint | 0x1C18AF;
        i = 0;
        do {
            s32 selected = 1;
            u32 color;
            u32 outlineColor;

            color = activeColor;
            if (selection != i) {
                selected = 0;
                if (work1411E8Ptr->cur_rec != i) {
                    color = usedColor;
                    if (i >= work1411E8Ptr->recCount)
                        color = unusedColor;
                }
            } else {
                outlineColor = activeColor;
            }
            i++;
            menuDrawRect(29, cellX + 1, cellY, 3, 3, color, color, color, color);
            if (selected)
                menuDrawLineDstAlphaDraw(28, cellX, y + 59, 5, 5,
                                        outlineColor, outlineColor, outlineColor, outlineColor);
            cellX += 5;
        } while (i != 64);

        frameY = y + 55;
        tint = (u32)(opacity * 127 / 100) << 24;
        menuDrawRect(31, x + qstPhaseListCopyTop * 5 + 25, frameY, 41, 12, tint, tint, tint, tint);
        menuDrawFrame(30, x + qstPhaseListCopyTop * 5 + 25, frameY, 41, 12, tint | 0x27E072);
        slot = qstPhaseListCopySlots;
        i = 0;
        do {
            if (i != 0 && i != 9) {
                s32 index = qstPhaseListCopyTop + i - 1;
                s32 alpha = qstPhaseListCopyFrame.alpha >> 16;
                s32 slotX = slot->x >> 16;
                s32 slotY = slot->y >> 16;
                u32 color;

                if (qstPhaseListCopyCursor + 1 != i) {
                    s32 style = 1;

                    if (index < work1411E8Ptr->recCount)
                        goto drawBar;
                    style = 2;
drawBar:
                    qstPhaseListDrawBar(31, slotX + 1, slotY + 1, 36, 18, alpha, 0, style);
                } else {
                    qstPhaseListDrawBar(31, slotX + 1, slotY + 1, 36, 18, alpha,
                                        qstPhaseListCopyFlash.anim, 0);
                }
                if (index == qstPhaseListCopySrc)
                    color = ((u32)(alpha * 255 / 100) << 24) | 0x27E072;
                else
                    color = ((u32)(alpha * 255 / 100) << 24) | 0xFFFFFF;
                if ((u32)index < 64) {
                    if (index == 0)
                        fontDrawMesStr(qstPhaseListStartLabel, slotX + 6, slotY + 3, 14, 14, 30, color, -1, 2);
                    else if (index < 10)
                        fontDrawNumber(index, 30, slotX + 12, slotY + 2, color);
                    else
                        fontDrawNumber(index, 30, slotX + 20, slotY + 2, color);
                }
            }
            i++;
            slot++;
        } while (i != 10);
    }
    {
        s32 opacity = qstPhaseListCopyFrame.alpha >> 16;
        u32 color = ((u32)(opacity * 229 / 100) << 24) | 0xFFFFFF;
        s32 x = qstPhaseListCopyCursorPanel.x >> 16;
        s32 y = qstPhaseListCopyCursorPanel.y >> 16;

        if (qstPhaseListBlinkOn)
            drawCmdCreateSprite(220, 30, color, 0.0f, 0.0f, 6.0f, 20.0f, (f32)x, (f32)y);
        else
            drawCmdCreateSprite(220, 30, color, 1.0f, 0.0f, 4.0f, 18.0f, (f32)(x + 1), (f32)(y + 1));
        menuDrawSpriteGlow(219, 30, 0, 0, 16, 16, x - 5, y - 11);
        menuDrawSpriteGlow(219, 30, 16, 0, 16, 16, x - 5, y + 14);
        if (++qstPhaseListBlinkTimer == 41) {
            qstPhaseListBlinkTimer = 0;
            qstPhaseListBlinkOn ^= 1;
        }
    }
    goto drawDialog;
}
#else
INCLUDE_ASM(qstPhaseListDraw);
#endif

INCLUDE_ASM(qstPhaseListDeleteUpdate);
INCLUDE_ASM(qstGetMapEntry);
INCLUDE_ASM(qstFindMapCursor);
INCLUDE_ASM(qstPhaseCreateUpdate);
INCLUDE_ASM(qstPhaseCreateRunWidgets);

void qstPhaseCreateStartUpdate(void)
{
    qstPhaseCreateNextSub = 0;
}

INCLUDE_ASM(qstPhaseCreateMapUpdate);

void qstPhaseCreateFloorUpdate(void)
{
    if (sysPadCheckTrigger(0x2000)) {
        sndPlaySe(0, 0);
        menuRunFlashSync(&qstCursorFlash);
        menuStripStart(0);
        drawFadeOutBlack(16);
        drawFadeWait();
        qstPhaseCreateNextSub = 4;
        return;
    }
    if (sysPadCheckTrigger(0x4000)) {
        sndPlaySe(0, 1);
        qstPhaseCreateNextSub = 1;
        return;
    }
    if (sysPadCheckRepeat(0x10)) {
        if (--qstFloorCursor >= 0) {
        playMove:
            sndPlaySe(0, 2);
            goto repeat;
        }
        if (menuGetCursorRepeat()) {
            qstFloorCursor = 0;
        } else {
            goto wrapUp;
        }
        goto repeat;
    }
    if (sysPadCheckRepeat(0x40)) {
        if (qstPhaseCreateFloorCount > ++qstFloorCursor) {
            goto playMove;
        }
        if (__builtin_expect(!menuGetCursorRepeat(), 0)) {
            qstFloorCursor = 0;
            sndPlaySe(0, 2);
            goto repeat;
        }
        qstFloorCursor = qstPhaseCreateFloorCount - 1;
        goto repeat;
    }
    if (__builtin_expect(sysPadCheckRepeat(0x80), 1)) {
        if (qstFloorCursor != 0 && !menuGetCursorRepeat()) {
            qstFloorCursor = 0;
            sndPlaySe(0, 2);
        }
        goto repeat;
    }
    goto checkLeft;
wrapUp:
    qstFloorCursor = qstPhaseCreateFloorCount - 1;
    sndPlaySe(0, 2);
    goto repeat;
checkLeft:
    if (sysPadCheckRepeat(0x20)) {
        if (qstPhaseCreateFloorCount - 1 != qstFloorCursor && !menuGetCursorRepeat()) {
            qstFloorCursor = qstPhaseCreateFloorCount - 1;
            sndPlaySe(0, 2);
        }
        goto repeat;
    }
    menuUpdateCursorRepeat();
    return;
repeat:
    menuSetCursorRepeat(1);
}

void qstPhaseCreateSubInitNopId3(void)
{
}

void qstPhaseCreateSubUpdateNopId3(void)
{
}

void qstPhaseCreatePosUpdate(void)
{
    qstDeletePhaseWork_t *work = work1411E8Ptr;
    qstPhaseBackup_t *phase = &work->rec[work->cur_rec];
    s32 x, y, z;
    s32 prevLabel, label;
    s32 textId = 13;
    s32 nextSub = 2;

    mapSetCursor(1, -1, -1, -1, -1, -1);
    fldSetFreeStaListEnd();
    if (fldDebugPosSelect()) {
        return;
    }
    if (fldGetMapReady()) {
        qstGetEditPosXyz(&x, &y, &z);
        if (qstCheckCellOccupied(x, y, z, -1, -1, -1, -1, -1)) {
            sndPlaySe(0, 4);
        } else {
            sndPlaySe(0, 0);
            qstPhaseCreatePosSet = 1;
            qstPhaseCreateNextSub = 6;
            qstPhaseCreateDirShown = 0;
        }
        return;
    }
    fldLeaveMap(1);
    *phase = qstPhaseBackup;
    menuStripInit(0);
    menuSetBgOn(1);
    prevLabel = qstHelpBarLabel;
    label = 25;
    qstPhaseCreateNextSub = nextSub;
    qstHelpTextId = textId;
    qstHelpBarLabelPrev = prevLabel;
    qstPhaseCreateListShown = 0;
    qstHelpLabel = label;
    qstHelpBarLabel = label;
    qstHelpMode = 0;
    drawFadeInBlack(16);
    drawFadeWait();
}

INCLUDE_ASM(qstDrawMapCenterMarker);

void qstPhaseCreateSubInitNopId5(void)
{
}

void qstPhaseCreateSubUpdateNopId5(void)
{
}

INCLUDE_ASM(qstSetDirArrowFlags);
INCLUDE_ASM(qstSetEditStartPos);

void qstPhaseCreateSetPosUpdate(void)
{
    qstPhaseCreateNextSub = 8;
}

INCLUDE_ASM(qstPhaseCreateConfirmUpdate);

void qstPhaseCreateSubInitNopId10(void)
{
}

void qstPhaseCreateExitUpdate(void)
{
    qstNextScreen = 7;
}

INCLUDE_ASM(qstPhaseCreateStartInit);
INCLUDE_ASM(qstPhaseCreateConfirmInit);
INCLUDE_ASM(qstPhaseCreateDirInit);
INCLUDE_ASM(qstDrawMapFloorList);

s32 qstPhaseCreateUpdatePanel(void)
{
    return menuMoveUpdate(10, &qstPhaseCreatePanel);
}

INCLUDE_ASM(qstDrawDirBox);
INCLUDE_ASM(qstDrawDirBoxDim);

void qstPhaseCreateUpdateDirPanel(void)
{
    menuMoveUpdate(5, &qstPhaseCreatePanel);
}

void qstPhaseCreateUpdateConfirmPanel(void)
{
    menuMoveUpdate(5, &qstPhaseCreatePanel);
}

INCLUDE_ASM(qstDrawDirMarker);
INCLUDE_ASM(qstPhaseCreateDirUpdate);
INCLUDE_ASM(qstPhaseCreateInit);
INCLUDE_ASM(qstPhaseCreateMapInit);
INCLUDE_ASM(qstPhaseCreateMapResumeInit);
INCLUDE_ASM(qstPhaseCreateFloorInit);
INCLUDE_ASM(qstPhaseCreatePosInit);
INCLUDE_ASM(qstPhaseCreateSetPosInit);
INCLUDE_ASM(qstPhaseCreateDraw);
INCLUDE_ASM(qstPhaseEditInit);
INCLUDE_ASM(qstPhaseEditUpdate);
INCLUDE_ASM(qstPhaseEditRunWidgets);
INCLUDE_ASM(qstPhaseEditSelectInit);

#ifdef NON_MATCHING
/* 15 aligned differences: order of confirm-error tail and idle RA restore */
void qstPhaseEditSelectUpdate(void)
{
    qstDeletePhaseWork_t *work = work1411E8Ptr;
    qstPhaseBackup_t *phase = &work->rec[work->cur_rec];
    s32 *disabled = qstButtonDisabled;
    s32 cursor, jump;

    disabled[1] = 0;
    disabled[2] = 0;
    disabled[3] = 0;
    disabled[0] = 0;
    if (phase->buf[0].dir == 0) {
        disabled[1] = 1;
        disabled[2] = 1;
    }
    if (sysPadCheckTrigger(0x4000) != 0) {
        sndPlaySe(0, 1);
        qstPhaseEditNextSub = 5;
        return;
    }
    if (sysPadCheckTrigger(0x2000) != 0) {
        if (disabled[qstButtonCursor]) {
            sndPlaySe(0, 4);
            return;
        }
        sndPlaySe(0, 0);
        qstFlashHelpBar();
        cursor = qstButtonCursor;
        if ((u32)cursor == 3) {
            goto reset;
        }
confirm:
        qstPhaseEditNextSub = cursor;
        return;
    }
    if (sysPadCheckRepeat(0x10) != 0) {
        s32 prevHelp, label;
        qstMoveButtonCursor(-1);
updateHelp:
        prevHelp = qstHelpBarLabel;
        label = 0x19;
        qstHelpTextId = qstButtonCursor + 0x3A;
        qstHelpBarLabelPrev = prevHelp;
        qstHelpLabel = label;
        qstHelpBarLabel = label;
        qstHelpMode = 0;
        return;
    }
    if (sysPadCheckRepeat(0x40) != 0) {
        goto moveDown;
    }
    jump = -1;
    if (sysPadCheckRepeat(0x80) == 0) {
        if (sysPadCheckRepeat(0x20) == 0) {
            goto idle;
        }
        jump = 1;
    }
    qstJumpButtonCursor(jump);
    goto updateHelp;

reset:
    qstSceneSelIndex[0] = 0;
    goto confirm;

moveDown:
    qstMoveButtonCursor(1);
    goto updateHelp;

idle:
    menuUpdateCursorRepeat();
}
#else
INCLUDE_ASM(qstPhaseEditSelectUpdate);
#endif

INCLUDE_ASM(qstPhaseEditStartPosInit);

void qstPhaseEditStartPosUpdate(void)
{
    qstNextScreen = 8;
}

void qstPhaseEditNpcInit(void)
{
    qstResetMoves();
}

void qstPhaseEditNpcUpdate(void)
{
    qstNextScreen = 9;
    qstInitNpcList();
}

void qstPhaseEditEventInit(void)
{
    qstResetMoves();
}

void qstPhaseEditEventUpdate(void)
{
    qstNextScreen = 15;
}

void qstPhaseEditExitInit(void)
{
    qstResetMoves();
}

void qstPhaseEditExitUpdate(void)
{
    qstNextScreen = 5;
}

void qstPhaseEditUpdateEncounterPanel(void)
{
    menuMoveUpdate(5, &qstEncounterPanel);
}

INCLUDE_ASM(qstPhaseEditEncounterInit);
INCLUDE_ASM(qstPhaseEditEncounterUpdate);
INCLUDE_ASM(qstPhaseEditDraw);
INCLUDE_ASM(qstStartEditInit);
INCLUDE_ASM(qstStartEditUpdate);
INCLUDE_ASM(qstStartEditRunWidgets);
INCLUDE_ASM(qstStartEditSelectUpdate);

void qstStartEditFloorUpdate(void)
{
    if (sysPadCheckTrigger(0x2000)) {
        sndPlaySe(0, 0);
        menuRunFlashSync(&qstCursorFlash);
        menuStripStart(0);
        drawFadeOutBlack(16);
        drawFadeWait();
        qstStartEditNextSub = 3;
        return;
    }
    if (sysPadCheckTrigger(0x4000)) {
        sndPlaySe(0, 1);
        qstStartEditNextSub = 0;
        return;
    }
    if (sysPadCheckRepeat(0x10)) {
        if (--qstFloorCursor >= 0) {
        playMove:
            sndPlaySe(0, 2);
            goto repeat;
        }
        if (menuGetCursorRepeat()) {
            qstFloorCursor = 0;
        } else {
            goto wrapUp;
        }
        goto repeat;
    }
    if (sysPadCheckRepeat(0x40)) {
        if (qstStartEditFloorCount > ++qstFloorCursor) {
            goto playMove;
        }
        if (__builtin_expect(!menuGetCursorRepeat(), 0)) {
            goto wrapDown;
        }
        qstFloorCursor = qstStartEditFloorCount - 1;
        goto repeat;
    }
    goto checkRight;
wrapUp:
    sndPlaySe(0, 2);
    qstFloorCursor = qstStartEditFloorCount - 1;
    goto repeat;
checkRight:
    if (__builtin_expect(sysPadCheckRepeat(0x80), 1)) {
        if (qstFloorCursor != 0) {
            sndPlaySe(0, 2);
            qstFloorCursor = 0;
        }
        goto repeat;
    }
    goto checkLeft;
wrapDown:
    sndPlaySe(0, 2);
    qstFloorCursor = 0;
    goto repeat;
checkLeft:
    if (sysPadCheckRepeat(0x20)) {
        if (qstStartEditFloorCount - 1 != qstFloorCursor) {
            sndPlaySe(0, 2);
            qstFloorCursor = qstStartEditFloorCount - 1;
        }
        goto repeat;
    }
    menuUpdateCursorRepeat();
    return;
repeat:
    menuSetCursorRepeat(1);
}

void qstStartEditSubInitNopId2(void)
{
}

void qstStartEditSubUpdateNopId2(void)
{
}

#ifdef NON_MATCHING
/* 28 aligned differences: map-entry load schedule and cold position branches */
void qstStartEditPosInit(void)
{
    qstDeletePhaseWork_t *work;
    qstMapEntry_t *entry;
    qstPhaseBackup_t *phase;
    fldUpdateMapVisitWork_t *visit;
    s32 map, floor;
    s32 record, packed, posX, posZ, posDir, room;
    s32 prevLabel = qstHelpBarLabel;
    s32 label = 25;
    s32 selectedMap, selectedFloor;
    s32 x, z, dir;
    s32 gridStart, gridX, gridY;

    qstHelpTextId = 15;
    qstHelpBarLabelPrev = prevLabel;
    qstHelpLabel = label;
    qstHelpBarLabel = label;
    qstHelpMode = 0;
    menuSetBgOn(0);

    work = work1411E8Ptr;
    packed = work->rec[work->cur_rec].buf[0].dir;
    posZ = ((u32)packed >> 8) & 127;
    posX = packed & 255;
    entry = qstGetMapEntry(qstMapCursor, qstFloorCursor);
    work = work1411E8Ptr;
    map = selectedMap = entry->map;
    record = work->cur_rec;
    floor = selectedFloor = entry->floor;
    phase = &work->rec[record];
    room = phase->buf[0].roomId;
    dir = entry->c;
    x = entry->a;
    z = entry->b;
    if (room & 0x8000)
        goto checkMap;
    if (qstButtonCursor == 1)
        goto loadPosition;

useMap:
    room = -1;
enter:
    fldEnterMap(map, floor, x, z, dir, 1);
    fldSetEditPosMode(2);
    fldSetFreeStaListEndSetB();
    if (room >= 0) {
        fldUpdateSceneInit(room, &map, &floor);
        gridStart = mapGetBgGridSizeGet(map, floor);
        visit = fldLoadMapTextureCalcB(floor, room - gridStart + 1);
        gridX = visit->gridX * 2 + visit->offsetX;
        gridY = visit->gridY * 2 + visit->offsetY;
        fldSetFloor(floor);
        qstSetMapCursor(gridX, gridY);
        qstSetPosSet(room, posX, posZ, posDir);
    }
    qstStartEditCurSub = qstStartEditNextSub;
    fldStartAutoMapDraw(1);
    return;

checkMap:
    if (posZ == selectedMap) {
        if (posX == selectedFloor) {
            dir = phase->buf[1].dir;
            x = phase->buf[0].x;
            z = phase->buf[0].z;
            room = -1;
            goto enter;
        }
    }
    if (qstButtonCursor != 1)
        goto useMap;
    phase = &work->rec[work->cur_rec];
    map = posZ;
    room = -1;
    floor = posX;
    dir = phase->buf[1].dir;
    x = phase->buf[0].x;
    z = phase->buf[0].z;
    goto enter;

loadPosition:
    posX = phase->buf[0].x;
    posZ = phase->buf[0].z;
    posDir = phase->buf[1].dir;
    goto enter;
}
#else
INCLUDE_ASM(qstStartEditPosInit);
#endif

#ifdef NON_MATCHING
/* The signed divisions use swapped sign temporaries and the occupied path shares an epilogue (10 aligned differences). */
void qstStartEditPosUpdate(void)
{
    qstDeletePhaseWork_t *work = work1411E8Ptr;
    qstPhaseBackup_t *records = work->rec;
    qstPhaseBackup_t *phase = &records[work->cur_rec];
    s32 room = phase->buf[0].roomId;
    s32 x = phase->buf[0].x;
    s32 z = phase->buf[0].z;
    s32 newX, newZ, newRoom;

    if (!(room & 0x8000)) {
        x /= 100;
        z /= -100;
    }
    mapSetCursor(1, x, z, room, -1, -1);
    fldSetFreeStaListEnd();
    if (fldDebugPosSelect() != 0) {
        return;
    }
    if (fldGetMapReady() != 0) {
        qstGetEditPosXyz(&newX, &newZ, &newRoom);
        if (__builtin_expect(qstCheckCellOccupied(newX, newZ, newRoom, x, z, room, -1, -1) != 0, 0)) {
            sndPlaySe(0, 4);
            return;
        }
        sndPlaySe(0, 0);
        qstStartEditNextSub = 5;
        qstStartEditPosSet = 1;
        qstStartEditDirShown = 0;
        return;
    }
    fldLeaveMap(1);
    menuStripInit(0);
    menuSetBgOn(1);
    if (qstButtonCursor == 0) {
        qstStartEditNextSub = 1;
        return;
    }
    qstStartEditNextSub = 7;
    return;
}
#else
INCLUDE_ASM(qstStartEditPosUpdate);
#endif

void qstStartEditSubInitNopId4(void)
{
}

void qstStartEditSubUpdateNopId4(void)
{
}

INCLUDE_ASM(qstStartEditDraw);
INCLUDE_ASM(qstStartEditSummaryInit);
INCLUDE_ASM(qstStartEditDirUpdate);
INCLUDE_ASM(qstStartEditSummaryUpdate);

void qstStartEditExitInit(void)
{
    qstResetMoves();
}

void qstStartEditExitUpdate(void)
{
    qstNextScreen = 7;
}

INCLUDE_ASM(qstStartEditDirInit);
INCLUDE_ASM(qstStartEditFloorInit);

void qstStartEditUpdateListPanel(void)
{
    menuMoveUpdate(10, &qstStartEditListPanel);
}

void qstStartEditUpdateDirPanel(void)
{
    menuMoveUpdate(5, &qstStartEditDirPanel);
}

INCLUDE_ASM(qstStartEditSelectInit);
INCLUDE_ASM(qstStartEditMapInit);
INCLUDE_ASM(qstStartEditMapUpdate);
INCLUDE_ASM(qstClearNpcImages);
INCLUDE_ASM(qstNpcMenuUpdate);
INCLUDE_ASM(qstNpcMenuRunWidgets);
INCLUDE_ASM(qstNpcMenuSelectInit);

void qstNpcMenuCreateUpdate(void)
{
    qstNextScreen = 10;
}

void qstNpcMenuEditInit(void)
{
    qstResetMoves();
}

void qstNpcMenuEditUpdate(void)
{
    qstNextScreen = 11;
}

INCLUDE_ASM(qstNpcMenuCopyInit);
INCLUDE_ASM(qstNpcMenuDeleteInit);
INCLUDE_ASM(qstNpcMenuDeleteUpdate);
INCLUDE_ASM(qstNpcMenuDraw);

void qstNpcMenuPlaceInit(void)
{
    qstNpcPlaceReset();
    qstResetMoves();
}

void qstNpcMenuPlaceUpdate(void)
{
    qstNextScreen = 12;
}

INCLUDE_ASM(qstNpcMenuExitInit);
INCLUDE_ASM(qstNpcMenuCreateInit);

s32 qstNpcMenuUpdatePanels(void)
{
    s32 v0;
    s32 v1;

    v0 = menuMoveUpdate(5, &qstNpcListPanel);
    v1 = v0 | menuMoveUpdate(5, &qstNpcCountPanel);
    if (!v1)
        qstNpcMenuWidgets[0] = NULL;
    return v1;
}

INCLUDE_ASM(qstFreeNpcImage);
INCLUDE_ASM(qstFindNpcImage);
INCLUDE_ASM(qstDrawNpcImage);
INCLUDE_ASM(qstDrawNpcImageOnMap);
INCLUDE_ASM(qstNpcMenuInit);
INCLUDE_ASM(qstNpcMenuExitUpdate);
INCLUDE_ASM(qstFreeNpcImages);
INCLUDE_ASM(qstLoadNpcImages);
INCLUDE_ASM(qstNpcMenuSelectUpdate);
INCLUDE_ASM(qstNpcMenuCopyUpdate);
INCLUDE_ASM(qstLoadNpcImage);
INCLUDE_ASM(qstNpcCreateInit);
INCLUDE_ASM(qstNpcCreateUpdate);
INCLUDE_ASM(qstNpcCreateRunWidgets);

s32 qstNpcCreateDraw(void)
{
    return menuStripDraw();
}

void qstNpcCreatePictureInit(void)
{
}

#ifdef NON_MATCHING
/* 4 of 10 words differ: nonmatch 4: target stores qstNextScreen after the jal and before lw ra; ours moves the store after lw ra */
void qstNpcCreatePictureUpdate(void)
{
    qstSetPictureStartId(-1);
    qstNextScreen = 13;
}
#else
INCLUDE_ASM(qstNpcCreatePictureUpdate);
#endif

void qstNpcCreateSubInitNopId1(void)
{
}

void qstNpcCreateSubUpdateNopId1(void)
{
}

INCLUDE_ASM(qstNpcEditInit);
INCLUDE_ASM(qstNpcEditUpdate);
INCLUDE_ASM(qstNpcEditRunWidgets);
INCLUDE_ASM(qstNpcEditDraw);
INCLUDE_ASM(qstNpcEditRestore);
INCLUDE_ASM(qstNpcEditSelectInit);
INCLUDE_ASM(qstNpcEditSelectUpdate);

void qstNpcEditPictureInit(void)
{
}

INCLUDE_ASM(qstNpcEditPictureUpdate);

void qstNpcEditMsgInit(void)
{
}

INCLUDE_ASM(qstNpcEditMsgUpdate);

void qstNpcEditExitInit(void)
{
    qstResetMoves();
}

void qstNpcEditExitUpdate(void)
{
    qstNextScreen = 9;
}

void qstNpcPlaceReset(void)
{
    qstNpcPlaceResetUnread = -1;
    qstNpcPlaceSlotBase = 0;
    qstNpcPlaceFreeSlot = 0;
}

INCLUDE_ASM(qstNpcPlaceInit);
INCLUDE_ASM(qstNpcPlaceUpdate);
INCLUDE_ASM(qstNpcPlaceRunWidgets);
INCLUDE_ASM(qstNpcPlaceTargetInit);
INCLUDE_ASM(qstNpcPlaceShowNpc);

void qstNpcPlaceSubInitNopId1(void)
{
}

void qstNpcPlaceSubUpdateNopId1(void)
{
}

INCLUDE_ASM(qstNpcPlaceCopyInit);
INCLUDE_ASM(qstNpcPlaceDeleteInit);
INCLUDE_ASM(qstNpcPlaceSelectUpdate);
INCLUDE_ASM(qstNpcPlaceDeleteUpdate);

void qstNpcPlaceExitInit(void)
{
    qstResetMoves();
}

void qstNpcPlaceExitUpdate(void)
{
    qstNextScreen = 9;
}

s32 qstNpcPlaceUpdateListPanel(void)
{
    s32 result = menuMoveUpdate(5, &qstNpcPlaceListPanel);

    if (!result) {
        qstNpcPlaceWidgets[1] = 0;
    }
    return result;
}

s32 qstNpcPlaceUpdateNpcPanel()
{
    s32 result;

    result = menuMoveUpdate(5, &qstNpcPlaceNpcPanel);
    if (!result) {
        qstNpcPlaceWidgets[1] = 0;
    }
    return result;
}

INCLUDE_ASM(qstNpcPlaceNpcInit);
INCLUDE_ASM(qstNpcPlaceNpcUpdate);
INCLUDE_ASM(qstNpcPlaceReactInit);
INCLUDE_ASM(qstNpcPlaceReactUpdate);
INCLUDE_ASM(qstNpcPlaceDrawCursorNpc);

void qstNpcPlaceSubInitNopId7(void)
{
}

void qstNpcPlaceSubUpdateNopId7(void)
{
}

INCLUDE_ASM(qstNpcPlaceDirInit);
INCLUDE_ASM(qstNpcPlaceDirUpdate);

s32 qstNpcPlaceUpdateBoxPanel(void)
{
    return menuMoveUpdate(5, &qstNpcPlaceBoxPanel);
}

INCLUDE_ASM(qstFindPlaceAtCursor);
INCLUDE_ASM(qstFindPlaceAtCell);

s32 qstGetPlacePicked(void)
{
    return qstNpcPlacePicked;
}

INCLUDE_ASM(qstFindPlaceInRoom);
INCLUDE_ASM(qstDrawPlaceInfo);

#ifdef NON_MATCHING
/* 468 real positional diffs: panel/cursor case layout and register scheduling; float pool and jump table also need a data unit */
void qstNpcPlaceDraw(void)
{
    s32 showList;
    qstPhaseBackup_t *phase;
    qstPlace_t *place;
    s32 npc;

    switch (qstNpcPlaceCurSub) {
    case 2:
        if (fldGetTriggerWork() == 2 || fldGetTriggerWork() == 1) {
            qstDeletePhaseWork_t *work = work1411E8Ptr;
            qstPlace_t *places = work->rec[work->cur_rec].place;
            places[qstNpcPlaceIndex - 1].highlight = 1;
        }
        /* fall through */
    case 3:
        menuDialogDraw(12);
        /* fall through */
    default:
        showList = 1;

drawStrip:
        menuStripDraw();
        if (showList != 0) {
            s32 shown = qstNpcPlaceListShown;
            s32 opacity = qstNpcPlaceListPanel.alpha >> 16;
            s32 x = qstNpcPlaceListPanel.x >> 16;
            s32 y = qstNpcPlaceListPanel.y >> 16;

            if (shown == 0) {
                qstDrawNpcList((s32)0xDEADBEEF, 0, 0, 0);
            } else {
                qstDrawNpcList(0x20, x, y, opacity);
            }
        }
        return;

drawInfo: {
        s32 opacity = qstNpcPlaceInfoPanel.alpha >> 16;
        s32 x = qstNpcPlaceInfoPanel.x >> 16;
        s32 y = qstNpcPlaceInfoPanel.y >> 16;
        u8 backgroundAlpha = (u32)(opacity * 229) / 100;
        u32 background = (u32)backgroundAlpha << 24;
        u32 title = background | 0x3C38D7;
        u32 frame = background | 0x1E1AB9;
        u16 picture = phase->npc[npc].picture;
        s16 contentY = y + 20;
        s16 left, right, center, top, middle, bottom;
        u8 spriteAlpha;
        s32 image;

        menuDrawRect(0x20, x, y, 145, 18, title, title, title, title);
        menuDrawFrame(0x1F, x, y, 145, 18, frame);
        menuDrawFrame(0x1F, x, contentY, 145, 145, frame);
        menuDrawRect(0x20, x, contentY, 145, 145, background, background, background, background);
        left = x + 39;
        middle = y + 136;
        center = x + 72;
        top = y + 125;
        right = x + 105;
        spriteAlpha = (u32)(opacity * 255) / 100;
        drawCmdCreateSprite(0xE4, 0x1E, ((u32)spriteAlpha << 24) | 0x080A75,
                            32.0f, 16.0f, 48.0f, 16.0f, x + 49, y + 1);
        bottom = y + 147;
        menuDrawLine(0x20, left, middle, center, top, frame, frame);
        menuDrawLine(0x20, center, top, right, middle, frame, frame);
        menuDrawLine(0x20, right, middle, center, bottom, frame, frame);
        menuDrawLine(0x20, center, bottom, left, middle, frame, frame);
        image = qstFindNpcImage(picture);
        if (image >= 0) {
            qstDrawNpcImage(image, 0, x + 72, y + 136, 0x1C);
        }
        if (menuMesBandCheckActive() != 0 && menuMesBandCloseGet() == 0) {
            fontDrawMesStr((char *)phase->npc[place->npc - 1].message,
                           46, 200, 14, 14, 25, 0xFFFFFFFF, -1, 256);
            qstDrawPlaceInfo(place->reaction, 1, -77);
        }
        goto drawDialog;
    }

drawDialog:
        menuDialogDraw(12);
    case 7:
        showList = 0;
        goto drawStrip;

    case 4:
        showList = 0;
        qstDrawNpcList(0x20, qstNpcPlaceNpcPanel.x >> 16, qstNpcPlaceNpcPanel.y >> 16,
                       qstNpcPlaceNpcPanel.alpha >> 16);
        goto drawStrip;
    case 5: {
        s32 opacity = qstNpcPlaceBoxPanel.alpha >> 16;
        u8 backgroundAlpha = (u32)(opacity * 229) / 100;
        u8 textAlpha = (u32)(opacity * 255) / 100;
        u32 background = (u32)backgroundAlpha << 24;
        u32 tint = (u32)textAlpha << 24;
        u32 title = background | 0x3C38D7;
        u32 frame = background | 0x1E1AB9;
        u32 infoText = tint | 0x06074F;
        u32 choiceText = tint | 0xFFFFFF;
        s32 x = qstNpcPlaceBoxPanel.x >> 16;
        s32 y = qstNpcPlaceBoxPanel.y >> 16;
        s16 insetX = x + 1;
        s16 infoY;
        s16 textX;
        u16 textY;
        s32 cursorY;
        s32 choice;

        menuDrawRect(0x20, insetX, y + 1, 288, 16, title, title, title, title);
        menuDrawFrame(0x1F, x, y, 289, 17, frame);
        menuDrawFrame(0x1F, x, y + 19, 289, 76, frame);
        menuDrawRect(0x20, insetX, y + 20, 288, 75, background, background, background, background);
        infoY = y + 98;
        menuDrawRect(0x20, insetX, infoY, 288, 36, title, title, title, title);
        menuDrawFrame(0x1F, x, y + 97, 289, 37, background | 0x07084F);
        drawCmdCreateSprite(0xE4, 0x1F, tint | 0x080A75, 168.0f, 160.0f, 56.0f, 16.0f, x + 117, y);
        textX = x + 7;
        textY = y + 24;
        cursorY = y + 24;
        choice = 0;
        if (choiceText != 0xFFFFFFFF) {
            do {
                char *name = datGetName(26, choice + 30);
                choice++;
                fontDrawMesStr(name, textX, textY, 14, 14, 26, choiceText, -1, 18);
                textY += 17;
            } while (choice != 2);
        } else {
            do {
                u32 color = 0xFFFFFFFF;
                char *name;

                if (qstNpcPlaceReact == choice) {
                    menuDrawPanelBg(0x1E, x + 3, cursorY, 284, 16, qstNpcPlaceReactFlash, 2);
                    color = 0xFF27E072;
                }
                name = datGetName(26, choice + 30);
                choice++;
                fontDrawMesStr(name, textX, textY, 14, 14, 26, color, -1, 18);
                cursorY += 17;
                textY += 17;
            } while (choice != 2);
        }
        menuUpdateCursorBlink(&qstNpcPlaceReactFlash);
        showList = 0;
        fontDrawMesStr(qstNpcPlaceReactTexts[qstNpcPlaceReact], textX, infoY, 14, 14, 26, infoText, -1, 32);
        goto drawStrip;
    }
    case 6:
        qstDrawPlaceInfo(qstNpcPlaceReact, 0, 0);
        showList = 0;
        qstNpcPlaceDrawCursorNpc();
        menuDialogDraw(12);
        goto drawStrip;
    case 9:
        phase = &work1411E8Ptr->rec[work1411E8Ptr->cur_rec];

        if (qstNpcPlaceHover == 0 || qstNpcPlaceIndex == 0) {
            goto drawDialog;
        }
        place = &phase->place[qstNpcPlaceIndex - 1];
        npc = place->npc - 1;
        if (qstNpcPlaceInfoShown != 0)
            goto drawInfo;
        qstDrawPlaceInfo(place->reaction, 0, 0);
        menuDialogDraw(12);
        showList = 0;
        goto drawStrip;
    case 8:
        if (qstNpcPlaceDirDone[0] == 0)
            goto drawDirection;
        showList = 0;
        qstNpcPlaceDrawCursorNpc();
        goto drawStrip;
    }

drawDirection:
    qstDrawDirBoxDim(&qstNpcPlaceBoxPanel, 1, qstNpcPlaceDir);
    qstDrawDirMarker(&qstNpcPlaceBoxPanel, ~qstNpcPlaceMarker, 2, qstNpcPlaceDir);
    qstDrawPlaceInfo(qstNpcPlaceReact, 0, 0);
    showList = 0;
    qstNpcPlaceDrawCursorNpc();
    goto drawStrip;
}
#else
INCLUDE_ASM(qstNpcPlaceDraw);
#endif

void qstNpcPlaceSelectInit(void)
{
    qstDeletePhaseWork_t *work;
    qstPhaseBackup_t *phase;
    s32 npc;
    s32 i;
    s32 prevLabel = qstHelpBarLabel;
    s32 label = 0x1B;

    qstHelpTextId = qstButtonCursor + 0x24;
    qstHelpBarLabelPrev = prevLabel;
    qstHelpLabel = label;
    qstHelpMode = 0;
    qstHelpBarLabel = label;
    drawFadeInBlack(16);
    if (!qstNpcPlaceListShown) {
        qstInitButtonMoves();
    } else {
        qstInitButtonMoves();
        menuMoveStart(&qstNpcPlaceListPanel, 602, 32, 122, 32, 1, 0, 4);
        qstNpcPlaceWidgets[1] = qstNpcPlaceUpdateListPanel;
        menuMesBandOpen();
        qstNpcPlaceWidgets[0] = menuMesBandCloseGet;
    }
    work = work1411E8Ptr;
    phase = &work->rec[work->cur_rec];
    npc = qstNpcTop + qstNpcCursor;
    if (phase->npc[npc].used == 0) {
        qstButtonDisabled[0] = 1;
        qstButtonDisabled[1] = 1;
        qstButtonDisabled[2] = 1;
        qstButtonDisabled[3] = 1;
    } else {
        qstButtonDisabled[0] = 0;
        qstButtonDisabled[1] = 0;
        qstButtonDisabled[2] = 0;
        qstButtonDisabled[3] = 0;
        for (i = 0; i < 32; ++i) {
            if (phase->place[i].used && phase->place[i].npc == npc + 1)
                goto scanEmpty;
        }
        qstButtonDisabled[1] = 1;
        qstButtonDisabled[2] = 1;
        qstButtonDisabled[3] = 1;
    }
scanEmpty:
    for (i = 0; i < 32; ++i) {
        if (phase->place[i].used == 0) {
            menuSetCursorRepeat(1);
            return;
        }
    }
    qstButtonDisabled[0] = 1;
    qstButtonDisabled[2] = 1;
    menuSetCursorRepeat(1);
}

INCLUDE_ASM(qstNpcPlaceNewInit);
INCLUDE_ASM(qstNpcPlaceNewUpdate);

#ifdef NON_MATCHING
/* 117 positional words differ (133 vs 135 words): help-state store timing, phase lookup register allocation and folded base displacements, and cold-arm branch scheduling */
void qstNpcPlacePosInit(void)
{
    qstDeletePhaseWork_t *work;
    qstPhaseBackup_t *phase;
    s32 room;
    s32 packed;

    menuDialogSetMessageOnly();
    if (qstNpcPlaceMode != 0) {
        goto pickMap;
    }
    menuStripStart(0);
    drawFadeOutBlack(16);
    drawFadeWait();
    qstNpcPlacePosHelp();
    menuSetBgOn(0);
    work = work1411E8Ptr;
    phase = &work->rec[work->cur_rec];
    room = phase->buf[0].roomId;
    if (!(room & 0x8000)) {
        goto loadRoom;
    }
    packed = phase->buf[0].dir;
    fldEnterMap(((u32)packed >> 8) & 127, packed & 255,
                phase->buf[0].x, phase->buf[0].z, phase->buf[1].dir, 1);
    if (__builtin_expect(qstNpcPlaceSelectedNoPicture() != 0, 0)) {
        goto noPicture;
    }
finish:
    fldSetEditPosMode(2);
    fldStartAutoMapDraw(1);
    drawFadeInBlack(16);
    drawFadeWait();
    return;
pickMap:
    qstSetMapPickMode(0x13);
    qstNpcPlacePosHelp();
    drawFadeInBlack(16);
    drawFadeWait();
    return;
loadRoom:
    packed = phase->buf[0].dir;
    fldEnterMap(((u32)packed >> 8) & 127, packed & 255,
                (s32)-(u32)room, 0, phase->buf[1].dir, 1);
    work = work1411E8Ptr;
    phase = &work->rec[work->cur_rec];
    if (qstCheckNoPicture(phase->npc[qstNpcTop + qstNpcCursor].picture) != 1) {
        goto finish;
    }
noPicture:
    fldSetNpcPlaceMode(1);
    goto finish;
}
#else
INCLUDE_ASM(qstNpcPlacePosInit);
#endif

INCLUDE_ASM(qstNpcPlaceCopyUpdate);
INCLUDE_ASM(qstNpcPlacePosUpdate);
INCLUDE_ASM(qstNpcPlacePickAtCursor);

#ifdef NON_MATCHING
/* branch layout, duplicated close path and register allocation (563 words differ; 555 vs 581 words) */
void qstNpcPlaceTargetUpdate(void)
{
    s32 cursorY, mapFirst, mapSecond, cursorX;
    s32 previousIndex, index, button, helpText, nextSub, moving;
    s32 barLabel;

    button = qstButtonCursor;
    qstNpcPlaceHover = 0;
    if (button == 1)
        goto initialHelpFirst;
    if (button == 2)
        goto initialHelpSecond;
    if (button == 3)
        goto initialHelpThird;
startSelection:
    qstSetMapPickMode(11);
    previousIndex = qstNpcPlaceIndex;
    qstNpcPlaceTargetUpdateSet();
    if (fldDebugPosSelect())
        goto updateTarget;
    if (fldGetMapReady())
        goto selectNpc;
    menuMesBandClose(1);
    fldLeaveMap(1);
    menuStripInit(0);
    menuSetBgOn(1);
    nextSub = 10;
setNextSub:
    qstNpcPlaceNextSub = nextSub;
closePanel:
    menuMoveStart(&qstNpcPlaceInfoPanel, 571, 27, 571, 27, 1, 0, 4);
    menuMesBandClose(1);
    qstNpcPlaceInfoShown = 0;
    return;

updateTarget:
    if (sysPadCheckTrigger(0x8000) && !qstNpcPlaceInfoShown)
        goto showInfo;
    if (sysPadCheckTrigger(0x4000)) {
        if (fldGetTriggerWork() == 2) {
            menuMesBandClose(1);
            sndPlaySe(0, 1);
            fldTriggerMapFree(1);
            goto closePanel;
        }
    }
    if (fldGetTriggerWork() != 0) {
        if (fldGetTriggerWork() == 1)
            goto findAtPlayer;
        index = qstFindPlaceInRoom();
        qstNpcPlaceIndex = index;
        if (index < 0) {
            qstNpcPlaceIndex = 0;
            qstNpcPlaceInfoShown = 0;
            menuMesBandClose(1);
            index = qstNpcPlaceIndex;
            goto compareIndex;
        }
        qstNpcPlaceIndex = ++index;
        qstNpcPlaceHover = 1;
        if (qstNpcPlaceInfoShown)
            goto compareIndex;
        button = qstButtonCursor;
        if (button == 1)
            goto roomHelpFirst;
roomHelp:
        if (button == 2) {
            helpText = 96;
        } else if (button == 3) {
            helpText = 97;
        } else {
            goto compareCurrentIndex;
        }
        goto updateRoomHelp;
roomHelpFirst:
        helpText = 95;
updateRoomHelp:
        barLabel = qstHelpBarLabel;
        qstHelpTextId = helpText;
        qstHelpMode = 4;
        qstHelpLabel = 27;
        index = qstNpcPlaceIndex;
        qstHelpBarLabelPrev = barLabel;
        qstHelpBarLabel = 27;
compareIndex:
        if (previousIndex != index)
            goto closePanel;
        return;
    }

    qstGetMapCursor(&cursorX, &cursorY);
    {
        s32 x = cursorX;
        s32 y = cursorY;

        fldGetMapRoom(&mapFirst, &mapSecond);
        index = qstNpcPlaceFindMapCell(mapFirst, mapSecond, x, y, 1);
    }
    qstNpcPlaceIndex = index;
    if (index != 0) {
        qstNpcPlaceHover = 1;
        if (!qstNpcPlaceInfoShown) {
            switch (qstButtonCursor) {
            case 1:
                barLabel = qstHelpBarLabel;
                qstHelpTextId = 95;
                qstHelpMode = 4;
                qstHelpBarLabelPrev = barLabel;
                qstHelpBarLabel = 27;
                qstHelpLabel = 27;
                break;
            case 2:
                helpText = 96;
                goto mapHelp;
            case 3:
                helpText = 97;
mapHelp:
                barLabel = qstHelpBarLabel;
                qstHelpTextId = helpText;
                qstHelpMode = 4;
                qstHelpBarLabelPrev = barLabel;
                qstHelpBarLabel = 27;
                qstHelpLabel = 27;
                break;
            }
        }
    } else {
        qstNpcPlaceInfoShown = 0;
        menuMesBandClose(1);
    }
    fldSetEditPosMode(0);
    if (fldGetTriggerWork() == 0) {
        s32 x = cursorX;
        s32 y = cursorY;

        fldGetMapRoom(&mapSecond, &mapFirst);
        if (qstNpcPlaceFindMapCell(mapSecond, mapFirst, x, y, 0) != -1) {
            fldSetEditPosMode(2);
            index = qstNpcPlaceIndex;
            goto compareIndex;
        }
    }
compareCurrentIndex:
    if (previousIndex != qstNpcPlaceIndex)
        goto closePanel;
    return;

showInfo:
    qstNpcPlacePickAtCursor();
    if (qstNpcPlaceIndex) {
        qstNpcPlaceShowNpc();
        qstNpcPlaceHover = 1;
        qstNpcPlaceInfoShown = 1;
        menuMoveStart(&qstNpcPlaceInfoPanel, 571, 27, 331, 27, 1, 0, 4);
        menuMesBandOpen();
        do {
            sysWaitFrame(0);
            moving = menuMoveUpdate(5, &qstNpcPlaceInfoPanel);
            if (!moving)
                qstNpcPlaceWidgets[1] = NULL;
        } while (moving | qstSetNpcFlagGet());
    }
    return;

findAtPlayer:
    {
        qstPhaseBackup_t *phase = &work1411E8Ptr->rec[work1411E8Ptr->cur_rec];
        qstPlace_t *place;
        s32 x, y;

        fldGetMapRoom(&mapSecond, &mapFirst);
        x = fldLocation.x;
        y = fldLocation.y;
        place = phase->place;
        index = 0;
        do {
            u32 location = place->floor;

            if (place->used && ((location >> 8) & 255) == mapSecond &&
                (location & 255) == mapFirst && (s32)(place->x + 128) / 256 == x &&
                -((s32)(place->z - 128) / 256) == y)
                goto foundAtPlayer;
            index++;
            place++;
        } while (index != 32);
        index = -1;
    }
foundAtPlayer:
    qstNpcPlaceIndex = index;
    if (index < 0) {
        qstNpcPlaceIndex = 0;
        qstNpcPlaceInfoShown = 0;
        menuMesBandClose(1);
        index = qstNpcPlaceIndex;
        goto compareIndex;
    }
    qstNpcPlaceIndex = ++index;
    qstNpcPlaceHover = 1;
    if (!qstNpcPlaceInfoShown) {
        button = qstButtonCursor;
        if (button == 1)
            goto roomHelpFirst;
        goto roomHelp;
    }
    goto compareIndex;

selectNpc:
    qstNpcPlacePickAtCursor();
    if (!qstNpcPlaceIndex)
        return;
    qstNpcPlaceShowNpc();
    nextSub = qstButtonCursor;
    if (nextSub == 1)
        goto backUpPlace;
    if (nextSub == 2)
        goto createPlace;
    if (nextSub == 3)
        goto setNextSub;
    goto closePanel;

backUpPlace:
    {
        qstPhaseBackup_t *phase = &work1411E8Ptr->rec[work1411E8Ptr->cur_rec];

        qstNpcPlaceBackup = phase->place[qstNpcPlaceIndex - 1];
        qstNpcPlaceNextSub = 6;
    }
    goto closePanel;

createPlace:
    {
        qstPlace_t *places = work1411E8Ptr->rec[work1411E8Ptr->cur_rec].place;
        qstPlace_t *place;
        s32 i = 0;
        s32 used = 0;
        u16 *message;

        do {
            place = &places[i++];
            if (!place->used) {
                memset(place, 0, sizeof(*place));
                qstNpcPlaceNextSub = 2;
                fldSetEditPosMode(2);
                goto closePanel;
            }
        } while (i != 32);
        place = places;
        i = 0;
        do {
            used += place->used != 0;
            place++;
        } while (++i != 32);
        message = used == 32 ? qstNpcPlaceMsgFull : qstNpcPlaceMsgRoomFull;
        menuDialogSetMessageOnly();
        do {
            sysWaitFrame(0);
        } while (menuDialogRunYesNo(message, qstNpcPlaceNoticeChoice, 1) != 1);
    }
    goto closePanel;

initialHelpFirst:
    barLabel = qstHelpBarLabel;
    helpText = 95;
    goto initialHelp;
initialHelpSecond:
    barLabel = qstHelpBarLabel;
    helpText = 96;
    goto initialHelp;
initialHelpThird:
    barLabel = qstHelpBarLabel;
    helpText = 97;
initialHelp:
    qstHelpTextId = helpText;
    qstHelpBarLabelPrev = barLabel;
    qstHelpBarLabel = 27;
    qstHelpLabel = 27;
    qstHelpMode = 0;
    goto startSelection;
}
#else
INCLUDE_ASM(qstNpcPlaceTargetUpdate);
#endif

void qstDrawPlaceMarks(void)
{
    s32 originX, originY;
    u32 width, height;
    s32 row = 0;
    s32 screenY = 28;

    qstGetMapCursor(&originX, &originY);
    originX -= 16;
    originY -= 8;
    fldGetMapGridSize(&width, &height);
    do {
        s32 y = (u32)originY + row;

        if (y >= 0 && y < (s32)height) {
            s32 column = 0;
            s32 screenX = 7;

            do {
                s32 x = (u32)originX + column;

                if (x >= 0 && x <= (s32)width && qstFindPlaceMark(x, (u32)originY + row) != -1) {
                    menuDrawAreaMark(11, screenX, screenY, 138);
                }
                screenX += 14;
            } while (++column != 33);
        }
        screenY += 14;
    } while (++row != 17);
}

INCLUDE_ASM(qstGetPictureHitType);
INCLUDE_ASM(qstCheckPictureLarge);

void qstSetPictureStartId(s32 pictureId)
{
    qstPictureStartId = pictureId;
}

INCLUDE_ASM(qstGetPictureId);
INCLUDE_ASM(qstGetPictureName);

s32 qstGetPictureNameRet0(void)
{
    return 0;
}

INCLUDE_ASM(qstPictureUpdate);
INCLUDE_ASM(qstPictureRunWidgets);

void qstPictureSelectInit(void)
{
    menuSetCursorRepeat(1);
}

INCLUDE_ASM(qstCheckNoPicture);
INCLUDE_ASM(qstGetLoadedPicture);

void qstPictureDrawDialog(void)
{
    menuDialogDraw(12);
}

INCLUDE_ASM(qstPictureExitInit);

s32 qstPictureUpdatePanels(void)
{
    s32 v0;
    s32 v1;

    v0 = menuMoveUpdate(5, &qstPictureListPanel);
    v1 = v0 | menuMoveUpdate(5, &qstPicturePreviewPanel);
    if (!v1)
        qstPictureUpdateFunc = NULL;
    return v1;
}

INCLUDE_ASM(qstFreeChosenImage);
INCLUDE_ASM(qstLoadBnpTexture);

s32 qstGetPictureTexId()
{
  return qstPictureTexId;
}

INCLUDE_ASM(qstLoadPicture);
INCLUDE_ASM(qstPictureLoadCallback);
INCLUDE_ASM(qstLoadExtraPicture);

void qstFreePictureTex(void)
{
    drawFreePicture(287);
}

INCLUDE_ASM(qstFreeMapImage);

void qstSetMapPickMode(s32 mode)
{
    qstMapPickMode = mode;
}

INCLUDE_ASM(qstCheckCellOccupied);
INCLUDE_ASM(qstGetPictureAttr);
INCLUDE_ASM(qstFindPicture);
INCLUDE_ASM(qstPictureDraw);

#ifdef NON_MATCHING
/* 30 aligned diffs: lookup loops use end pointers instead of the retail counters and byte displacements; float literal relocations also differ */
void qstDrawPictureOnMap(s32 pictureId, s32 x, s32 z, sysFlushWork_t *work, u32 depth, s32 spriteArg)
{
    SVECTOR pos;
    s16 screen[9][2];
    s32 otz[9];
    f32 quad[12];
    u32 attr;
    const qstPicture_t *pic;
    s32 i;
    s32 color;
    s32 halfWidth;
    s32 atCursor;

    /* The map marker IDs use a projected quad unless the caller requests a sprite. */
    if (pictureId == 0x198)
        goto checkX;
    if (pictureId == 0x199)
        goto checkX;
    if (pictureId == 0x19A)
        goto checkX;
    if (pictureId == 0x19B)
        goto checkX;

drawSprite:
    i = 0;
    pic = qstPictureHuman;
    while (pictureId != ((pic->idHi << 8) | pic->idLo)) {
        ++pic;
        if (++i == 209)
            goto searchDemon;
    }
    goto found;

searchDemon:
    /* Both secondary tables select the attributes at the same index in the human table. */
    {
        const qstPicture_t *human = qstPictureHuman;
        i = 0;
        pic = qstPictureDemon;
        while (pictureId != ((pic->idHi << 8) | pic->idLo)) {
            ++pic;
            ++human;
            if (++i == 45)
                goto searchOther;
        }
        pic = human;
        goto found;

searchOther:
        human = qstPictureHuman;
        i = 0;
        pic = qstPictureOther;
        while (pictureId != ((pic->idHi << 8) | pic->idLo)) {
            ++pic;
            ++human;
            if (++i == 31)
                goto notFound;
        }
        pic = human;
        goto found;
    }
notFound:
    attr = 0;
    goto setAttr;
found:
    attr = pic->attr;
setAttr:
    work->attr = attr;
    work->pictureFlag = 0;
    if (pictureId == 0x1C1)
        work->pictureFlag = 1;
    fldDrawPictureSpriteArgM1(work, depth, spriteArg);
    return;

checkX:
    if (x == 0x9000 && z == x)
        goto drawSprite;
    memset(quad, 0, sizeof(quad));
    if (pictureId == 0x198)
        goto dimColor;
    if (pictureId == 0x199)
        goto dimColor;
    if (pictureId == 0x19A)
        goto dimColor;
    color = -1;
    if (pictureId != 0x19B) {
dimColor:
        color = 0x80FFFFFF;
    }

    if (fldGetTriggerWork() == 1) {
        if (x == 0x8000 && z == x)
            qstGetDebugWarpPos(&x, &z);
        halfWidth = pictureId != 0x198 ? 128 : 256;
        setVector(&pos, x - halfWidth, 0, z - halfWidth);
        gte_ldv0(&pos);
        gteRtpsGum();
        gte_stsxy(screen[0]);
        setVector(&pos, halfWidth + x, 0, z - halfWidth);
        gte_ldv0(&pos);
        gteRtpsGum();
        gte_stsxy(screen[1]);
        setVector(&pos, halfWidth + x, 0, halfWidth + z);
        gte_ldv0(&pos);
        gteRtpsGum();
        gte_stsxy(screen[2]);
        setVector(&pos, x - halfWidth, 0, halfWidth + z);
        gte_ldv0(&pos);
        gteRtpsGum();
drawQuad:
        gte_stsxy(screen[3]);
        quad[0] = screen[0][0];
        quad[1] = screen[0][1];
        quad[3] = screen[3][0];
        quad[4] = screen[3][1];
        quad[6] = screen[1][0];
        quad[7] = screen[1][1];
        quad[9] = screen[2][0];
        quad[10] = screen[2][1];
        drawCmdCreateSpriteScaled(work->pictureOnMapValue, depth, color, quad, 64.0f, 64.0f, 0.0f, 128.0f);
        return;
    }
    if (fldGetTriggerWork() != 2)
        return;
    if (x == 0x8000 && z == x) {
        mapGetCursorPos(&x, &z);
        atCursor = 1;
    } else {
        atCursor = 0;
    }
    if (pictureId != 0x198) {
        f32 half = 50.0f;
        f32 edge = 1.0f;

        gteRtpsMapClip(((f32)x - half) - edge, 0.0f, (f32)z - half);
        gte_stsxy(screen[0]);
        gteRtpsMapClip((f32)x + half, 0.0f, ((f32)z - half) - edge);
        gte_stsxy(screen[1]);
        gteRtpsMapClip((f32)x + half + edge, 0.0f, (f32)z + half);
        gte_stsxy(screen[2]);
        gteRtpsMapClip((f32)x - half, 0.0f, (f32)z + half + edge);
        goto drawQuad;
    } else {
        f32 half = 100.0f;
        f32 texSize = 64.0f;
        f32 texOffset = 128.0f;

        /* Project a 3x3 grid, then draw its four cells with their own depths. */
        gteRtpsMapClip((f32)x - half, 0.0f, (f32)z - half);
        gte_stsxy(screen[0]);
        gte_stszotz(&otz[0]);
        gteRtpsMapClip((f32)x, 0.0f, (f32)z - half);
        gte_stsxy(screen[1]);
        gte_stszotz(&otz[1]);
        gteRtpsMapClip((f32)x + half, 0.0f, (f32)z - half);
        gte_stsxy(screen[2]);
        gte_stszotz(&otz[2]);
        gteRtpsMapClip((f32)x - half, 0.0f, (f32)z);
        gte_stsxy(screen[3]);
        gte_stszotz(&otz[3]);
        gteRtpsMapClip((f32)x, 0.0f, (f32)z);
        gte_stsxy(screen[4]);
        gte_stszotz(&otz[4]);
        gteRtpsMapClip((f32)x + half, 0.0f, (f32)z);
        gte_stsxy(screen[5]);
        gte_stszotz(&otz[5]);
        gteRtpsMapClip((f32)x - half, 0.0f, (f32)z + half);
        gte_stsxy(screen[6]);
        gte_stszotz(&otz[6]);
        gteRtpsMapClip((f32)x, 0.0f, (f32)z + half);
        gte_stsxy(screen[7]);
        gte_stszotz(&otz[7]);
        gteRtpsMapClip((f32)x + half, 0.0f, (f32)z + half);
        gte_stsxy(screen[8]);
        gte_stszotz(&otz[8]);

        if (!atCursor)
            depth = (otz[0] + otz[1] + otz[4] + otz[3]) / 4 + 254;
        quad[0] = screen[0][0];
        quad[1] = screen[0][1];
        quad[3] = screen[1][0];
        quad[4] = screen[1][1];
        quad[6] = screen[3][0];
        quad[7] = screen[3][1];
        quad[9] = screen[4][0];
        quad[10] = screen[4][1];
        drawCmdCreateSpriteScaled(work->pictureOnMapValue, depth, color, quad, texSize, texSize, 0.0f, texOffset);

        if (!atCursor)
            depth = (otz[1] + otz[2] + otz[5] + otz[4]) / 4 + 254;
        quad[0] = screen[1][0];
        quad[1] = screen[1][1];
        quad[3] = screen[2][0];
        quad[4] = screen[2][1];
        quad[6] = screen[4][0];
        quad[7] = screen[4][1];
        quad[9] = screen[5][0];
        quad[10] = screen[5][1];
        drawCmdCreateSpriteScaled(work->pictureOnMapValue, depth, color, quad, texSize, texSize, 0.0f, texOffset);

        if (!atCursor)
            depth = (otz[3] + otz[4] + otz[7] + otz[6]) / 4 + 254;
        quad[0] = screen[3][0];
        quad[1] = screen[3][1];
        quad[3] = screen[4][0];
        quad[4] = screen[4][1];
        quad[6] = screen[6][0];
        quad[7] = screen[6][1];
        quad[9] = screen[7][0];
        quad[10] = screen[7][1];
        drawCmdCreateSpriteScaled(work->pictureOnMapValue, depth, color, quad, texSize, texSize, 0.0f, texOffset);

        if (!atCursor)
            depth = (otz[4] + otz[5] + otz[8] + otz[7]) / 4 + 254;
        quad[0] = screen[4][0];
        quad[1] = screen[4][1];
        quad[3] = screen[5][0];
        quad[4] = screen[5][1];
        quad[6] = screen[7][0];
        quad[7] = screen[7][1];
        quad[9] = screen[8][0];
        quad[10] = screen[8][1];
        drawCmdCreateSpriteScaled(work->pictureOnMapValue, depth, color, quad, texSize, texSize, 0.0f, texOffset);
    }
}
#else
INCLUDE_ASM(qstDrawPictureOnMap);
#endif

INCLUDE_ASM(qstDrawChosenImage);

#ifdef NON_MATCHING
/* 460 real diffs: saved-register allocation, spill slots and cold-block scheduling; literal relocations */
void qstDrawMapObjects(void)
{
    s32 x, z, otz;
    struct {
        SVECTOR pos;
        s16 screen[2];
    } projection;
    qstPhaseBackup_t *phase;
    s32 mode;
    s32 depth;
    s32 room;
    s32 dir;
    s32 i, picked, selected, clipped;
    s32 *picId, *tex, *data, *buf;
    qstPlace_t *place;
    const qstDirSprite_t *sprite;

    phase = &work1411E8Ptr->rec[work1411E8Ptr->cur_rec];
    mode = fldGetTriggerWork();
    if (qstMapPickMode == 0x12)
        phase = &work1411E8Ptr->editRec;

    /* Draw the phase marker at its floor cell or its room coordinates. */
    room = phase->buf[0].roomId;
    projection.pos.vy = 0;
    if (room & 0x8000) {
        s32 floor = room & 0xFF;
        if (((room >> 8) & 0x7F) == fldLocation.map) {
            s32 markerX, markerZ;
            if (floor != fldLocation.floor)
                goto drawTriggerStart;
            markerX = phase->buf[0].x;
            markerZ = phase->buf[0].z;
            markerX *= 256;
            markerZ *= 256;
            projection.pos.vx = markerX - 128;
            projection.pos.vz = 128 - markerZ;
            gte_ldv0(&projection.pos);
            gteRtpsGum();
            gte_stszotz(&otz);
            depth = (otz - 56) / 4 + 256;
            if (gteFlag != 0)
                goto drawTriggerStart;
            goto drawMarker;
        }
    } else if (fldGetMapId() == phase->buf[0].roomId) {
        gteRtpsMapClip((f32)phase->buf[0].x, 0.0f, (f32)phase->buf[0].z);
        gte_stszotz(&otz);
        depth = otz + 254;
    drawMarker:
        gte_stsxy(projection.screen);
        cmbCreateMapEffect(projection.screen[0], projection.screen[1], phase->buf[1].dir, depth - 1);
    }

drawTriggerStart:
    if ((u32)(phase->buf[2].dir - 2) < 3) {
        room = phase->buf[2].roomId;
        dir = phase->buf[3].dir;
        if (mode == 1) {
            const fldLocation_t *location = &fldLocation;
            if (room & 0x8000) {
                s32 floor = room & 0xFF;
                if (((room >> 8) & 0x7F) == location->map) {
                    if (floor == location->floor) {
                        s32 triggerZ = phase->buf[3].x;
                        s32 triggerX = phase->buf[3].triggerX;
                        projection.pos.vz = triggerZ;
                        projection.pos.vx = triggerX;
                        projection.pos.vy = 0;
                        gte_ldv0(&projection.pos);
                        gteRtpsGum();
                        dir = (dir - location->dir) & 7;
                        gte_stszotz(&otz);
                        depth = (otz - 56) / 4 + 256;
                        if (gteFlag == 0)
                            goto drawTrigger;
                    }
                }
            }
        } else if (mode == 2) {
            if (!(room & 0x8000) && room == fldGetMapId()) {
                gteRtpsMapClip((f32)phase->buf[3].triggerX, 0.0f, (f32)phase->buf[3].x);
                gte_stszotz(&otz);
                depth = otz + 254;
                dir = (dir - fldGetCameraView()) & 7;
            drawTrigger:
                gte_stsxy(projection.screen);
                if (phase->buf[2].dir == 4) {
                    cmbCreateMapEffect(projection.screen[0], projection.screen[1], dir, depth - 1);
                } else if (qstMapImageIds[0] != 0) {
                    sprite = &qstDirSprites[dir];
                    fldCreateCharaObjSetFieldSet(&qstPictureSprite, sprite->frame, 1, 1, 0);
                    fldCreateCharaObjGetFieldSet(&qstPictureSprite, qstMapImageTex[0], qstMapImageData[0], qstMapImageBuf[0]);
                    qstPictureSprite.x = projection.screen[0];
                    qstPictureSprite.y = projection.screen[1];
                    qstDrawPictureOnMap(qstMapImageIds[0], phase->buf[3].triggerX, phase->buf[3].x,
                                        &qstPictureSprite, depth - 1, sprite->flip);
                }
            }
        }
    }

    /* Image slots 8 through 23 are the editable area markers. */
    if (phase->buf[2].dir == 1 || phase->buf[2].dir == 4) {
        if (mode == 2 && fldGetMapId() == phase->buf[2].roomId) {
            s32 *picId = &qstMapImageIds[8];
            s32 *tex = &qstMapImageTex[8];
            s32 *data = &qstMapImageData[8];
            s32 *buf = &qstMapImageBuf[8];
            s32 count = 0;
            s32 picked = 0;
            s32 selected;
            s32 i;
            i = 0;
            do {
                qstPictureStartSelect_t *area = &phase->bufB[i];
                if (area->used == 0)
                    goto nextArea;
                x = area->x;
                z = area->z;
                dir = (u16)area->dir;
                if (qstMapPickMode == 0x12 && qstGetSceneItemIdIndex() != -1 && qstGetSceneItemIdIndex() == i) {
                    mapGetCursorPos(&x, &z);
                    mapSetCursorState(2);
                    picked = 1;
                    selected = 1;
                } else {
                    selected = 0;
                }
                count++;
                gteRtpsMapClip((f32)x, 0.0f, (f32)z);
                gte_stsxy(projection.screen);
                gte_stszotz(&otz);
                depth = otz;
                dir = (dir - fldGetCameraView()) & 7;
                if (*picId != 0) {
                    fldCreateCharaObjSetFieldSet(&qstPictureSprite, qstDirSprites[dir].frame, 1, 1, 0);
                    fldCreateCharaObjGetFieldSet(&qstPictureSprite, *tex, *data, *buf);
                    if (qstMapPickMode == 0x12 && qstFindAreaAtPos() == i && !picked) {
                        mapSetCursorState(0);
                        depth = 251;
                    } else {
                        depth = selected ? 251 : depth + 253;
                    }
                    qstPictureSprite.x = projection.screen[0];
                    qstPictureSprite.y = projection.screen[1];
                    qstDrawPictureOnMap(*picId, area->x, area->z, &qstPictureSprite, depth, qstDirSprites[dir].flip);
                }
            nextArea:
                picId++;
                tex++;
                data++;
                buf++;
            } while (++i != 16);
            if (qstMapPickMode == 0x12)
                qstDrawInfoPanel(count);
        }
    }

    if ((u32)(mode - 1) >= 2) {
        qstDrawPlaceMarks();
        return;
    }
    /* Draw each placed picture belonging to the displayed floor or room. */
    picId = &qstMapImageIds[24];
    tex = &qstMapImageTex[24];
    data = &qstMapImageData[24];
    buf = &qstMapImageBuf[24];
    picked = 0;
    for (i = 0; i != 32; i++, picId++, tex++, data++, buf++) {
        place = &phase->place[i];
        if (place->used == 0)
            continue;
        x = place->x;
        z = place->z;
        dir = place->dir;
        if (mode == 1) {
            s32 floor;
            room = (u16)place->room;
            if ((s16)room >= 0)
                continue;
            floor = room & 0xFF;
            if (((room >> 8) & 0x7F) != fldLocation.map)
                continue;
            if (floor != fldLocation.floor)
                continue;
            if (qstMapPickMode == 0x13 && qstGetPlacePicked() != -1 && qstGetPlacePicked() == i) {
                qstGetDebugWarpPos(&x, &z);
                fldSetCursorDrawMode(2);
                picked = 1;
                selected = 1;
            } else {
                selected = 0;
            }
            projection.pos.vz = z;
            projection.pos.vx = x;
            projection.pos.vy = 0;
            gte_ldv0(&projection.pos);
            gteRtpsGum();
            dir = (dir - fldLocation.dir) & 7;
            gte_stszotz(&otz);
            depth = (otz - 56) / 4 + 256;
            clipped = gteFlag != 0;
        } else {
            if (place->room < 0 || fldGetMapId() != (u16)place->room)
                continue;
            if (qstMapPickMode == 0x13 && qstGetPlacePicked() != -1 && qstGetPlacePicked() == i) {
                mapGetCursorPos(&x, &z);
                mapSetCursorState(2);
                picked = 1;
                selected = 1;
            } else {
                selected = 0;
            }
            clipped = 0;
            gteRtpsMapClip((f32)x, 0.0f, (f32)z);
            gte_stszotz(&otz);
            depth = otz + 254;
            dir = (dir - fldGetCameraView()) & 7;
        }
        gte_stsxy(projection.screen);
        if (*picId == 0x198 || *picId == 0x199 || *picId == 0x19A || *picId == 0x19B)
            dir = 0;
        if (*picId == 0)
            continue;

        fldCreateCharaObjSetFieldSet(&qstPictureSprite, qstDirSprites[dir].frame, 1, 1, 0);
        fldCreateCharaObjGetFieldSet(&qstPictureSprite, *tex, *data, *buf);
        if (qstMapPickMode == 0x13 || qstMapPickMode == 0xB) {
            if (mode == 2) {
                if (qstFindPlaceInRoom() == i && !picked) {
                    mapSetCursorState(0);
                    goto highlight;
                }
            } else if (qstFindPlaceAtCursor() == i && !picked) {
                fldSetCursorDrawMode(0);
                goto highlight;
            }
        }
        if (selected || place->highlight != 0) {
        highlight:
            depth = 252;
        }
        qstPictureSprite.x = projection.screen[0];
        qstPictureSprite.y = projection.screen[1];
        if (!clipped)
            qstDrawPictureOnMap(*picId, place->x, place->z, &qstPictureSprite, depth - 1, qstDirSprites[dir].flip);
        if (place->highlight != 0) {
            qstPictureSprite.x = 240;
            qstPictureSprite.y = 136;
            qstDrawPictureOnMap(*picId, 0x8000, 0x8000, &qstPictureSprite, 252, qstDirSprites[dir].flip);
            place->highlight = 0;
            if (mode == 2)
                mapSetCursorState(2);
            else
                fldSetCursorDrawMode(2);
        }
    }
}
#else
INCLUDE_ASM(qstDrawMapObjects);
#endif

INCLUDE_ASM(qstPictureInit);
INCLUDE_ASM(qstExtraPictureLoadCallback);
INCLUDE_ASM(qstFreeMapImages);
INCLUDE_ASM(qstInitMapImages);
INCLUDE_ASM(qstLoadMapImages);

void qstReloadMapImages(void)
{
    qstLoadMapImages(1);
}

INCLUDE_ASM(qstPictureExitUpdate);
INCLUDE_ASM(qstCopyChosenImage);

#ifdef NON_MATCHING
/* 755 words differ (778 vs 792 total): dispatch and loop layout, register allocation and scheduling */
void qstPictureSelectUpdate(void)
{
    qstPhaseBackup_t *phase = &work1411E8Ptr->rec[work1411E8Ptr->cur_rec];
    qstNpc_t *npcs = phase->npc;
    qstNpc_t *npc = &npcs[qstNpcTop + qstNpcCursor];

    if (!qstPictureListActive) {
        if (sysPadCheckTrigger(0x4000)) {
            sndPlaySe(0, 1);
            switch (qstPrevScreen) {
            case 16:
                qstPictureSelectHelp(0x65);
                break;
            case 18:
                qstPictureSelectHelp(0x2A);
                break;
            }
            qstPictureNextSub = 1;
            if (qstPrevScreen == 11)
                qstNpcEditRestore();
        } else if (sysPadCheckTrigger(0x2000)) {
            qstPictureScrollX = 0;
            qstPictureScrollY = 0;
            sndPlaySe(0, 0);
            qstFlashHelpBar();
            qstPictureListActive = 1;
            qstHelpTextId = 0x32;
            qstHelpBarLabelPrev = qstHelpBarLabel;
            qstButtonFocus = 0;
            qstHelpBarLabel = 0x1C;
            qstHelpLabel = 0x1C;
            qstHelpMode = 0;
        } else {
            s32 delta;

            if (sysPadCheckRepeat(0x10))
                delta = -1;
            else if (sysPadCheckRepeat(0x40))
                delta = 1;
            else
                delta = 0;
            if (delta) {
                qstPictureScrollY = 0;
                qstPictureScrollX = 0;
                qstMoveButtonCursor(delta);
                qstPictureSelectHelp(qstButtonCursor + 0x5C);
                return;
            }
            if (sysPadCheckRepeat(0x80))
                delta = -1;
            else if (sysPadCheckRepeat(0x20))
                delta = 1;
            else
                delta = 0;
            if (delta) {
                qstPictureScrollY = 0;
                qstPictureScrollX = 0;
                qstJumpButtonCursor(delta);
                qstPictureSelectHelp(qstButtonCursor + 0x5C);
            } else {
                menuUpdateCursorRepeat();
            }
        }
        return;
    }

    if (sysPadCheckTrigger(0x4000)) {
        sndPlaySe(0, 1);
        qstButtonFocus = 1;
        qstHelpTextId = qstButtonCursor + 0x5C;
        qstHelpBarLabelPrev = qstHelpBarLabel;
        qstHelpBarLabel = 0x1C;
        qstPictureListActive = 0;
        qstHelpLabel = 0x1C;
        qstHelpMode = 0;
    } else if (sysPadCheckTrigger(0x2000)) {
        s32 prevScreen;
        const qstPicture_t *entry;
        s32 chosenId;

        if (qstButtonDisabled[qstButtonCursor]) {
            sndPlaySe(0, 4);
            return;
        }
        prevScreen = qstPrevScreen;
        sndPlaySe(0, 0);
        qstFlashValue(&qstPictureFlash);
        entry = qstPictureSelectEntry(qstPictureScrollX + qstPictureScrollY);
        if (entry == NULL)
            return;
        chosenId = (entry->idHi << 8) | entry->idLo;
        qstPictureChosenId = chosenId;
        if ((prevScreen == 16 || prevScreen == 18) &&
            (s8)(chosenId >> 8) == 1 && (s8)chosenId == 0x7A) {
            menuDialogSetMessageOnly();
            sysCallbackAdd(qstPictureDrawDialog, 0);
            do {
                sysWaitFrame(0);
            } while (menuDialogRunYesNo(qstPictureMesNpcOnly, qstPictureMesOk, 1) != 1);
            sysCallbackRemove(qstPictureDrawDialog);
            qstButtonFocus = 1;
            return;
        }

        switch (qstPrevScreen) {
        case 10:
        case 14:
            qstPickedPictureId = chosenId;
            if ((s8)(chosenId >> 8) == 1 && (s8)chosenId == 0x7A) {
                s32 end;
                npc->picture = chosenId;
                npc->used = qstNpcTop + qstNpcCursor + 2;
                npc->msgType = 1;
                end = qstPictureCopyNoPictureText(npc->message);
                npc->message[end] = 0xFF;
                npc->message[end + 1] = 0xFF;
                qstNextScreen = 9;
            } else {
                qstNextScreen = 14;
                qstSetMsgReturnFlag(0);
            }
            break;
        case 16:
        case 18:
            qstCopyChosenImage();
            qstPickedPictureId = qstPictureChosenId;
            qstNextScreen = qstPrevScreen;
            qstPickResult.valid = 1;
            qstPickResult.buf[2] = 0;
            qstPickResult.value = 0;
            qstPickResult.unread = 0;
            qstPickResult.phaseCreateMarker = 0;
            qstPickResult.dir = 0;
            qstPickResult.buf[0] = 0;
            qstPickResult.buf[1] = 0;
            break;
        default: {
            s32 npcIndex = qstNpcTop + qstNpcCursor;
            qstNpc_t *selected = &npcs[npcIndex];
            s8 oldBank = selected->pictureBank;
            u16 oldPicture = selected->picture;

            if (oldBank == 1 && (s8)oldPicture == 0x7A)
                goto checkPictureChange;
            if ((s8)(chosenId >> 8) == 1 && (s8)chosenId == 0x7A) {
                qstPlace_t *place;
                s32 yes;

                menuDialogInitYesNo(0);
                sysCallbackAdd(qstPictureDrawDialog, 0);
                yes = menuDialogRunYesNo(qstPictureMsgNoPicture, qstPictureYesNo, 0);
                sysCallbackRemove(qstPictureDrawDialog);
                if (yes != 1) {
                    qstButtonFocus = 1;
                    return;
                }
                qstPictureCopyNoPictureText(selected->message);
                for (place = phase->place; place != phase->place + 32; place++) {
                    if (place->used != 0 && place->npc == npcIndex + 1)
                        memset(place, 0, sizeof(*place));
                }
                selected->picture = qstPictureChosenId;
                goto npcSelected;
            }
            if (oldBank == 1) {
            checkPictureChange:
                if ((s8)oldPicture == 0x7A &&
                    ((s8)(chosenId >> 8) != 1 || (s8)chosenId != (s8)oldPicture)) {
                    memset(selected->message, 0xFF, sizeof(selected->message));
                    selected->picture = qstPictureChosenId;
                    qstNextScreen = 14;
                    qstSetMsgReturnFlag(1);
                    qstButtonFocus = 1;
                    return;
                }
            }
            selected->picture = chosenId;
        npcSelected:
            qstNextScreen = 11;
            break;
        }
        }
        qstPictureReleasePreview();
        qstResetMoves();
        menuMoveStart(&qstPictureListPanel, 107, 32, 587, 32, 1, 0, 2);
        menuMoveStart(&qstPicturePreviewPanel, 309, 32, 789, 32, 1, 0, 2);
        qstPictureUpdateFunc = qstPictureUpdatePanels;
        qstButtonFocus = 1;
    } else {
        s32 count;
        s32 held;

        switch (qstButtonCursor) {
        case 1:
            count = 45;
            break;
        case 2:
            count = 31;
            break;
        case 0:
            count = 209;
            break;
        default:
            count = 0;
            break;
        }
        held = sysPadCheckHeld(0x10) || sysPadCheckHeld(0x40) ||
               sysPadCheckHeld(0x80) || sysPadCheckHeld(0x20);
        if (sysPadCheckRepeat(0x10)) {
            if (menuListMoveWrapPress(12, count, &qstPictureScrollY, &qstPictureScrollX, 0) == 1)
                sndPlaySe(0, 2);
        } else if (sysPadCheckRepeat(0x40)) {
            if (menuListMoveWrapPress(12, count, &qstPictureScrollY, &qstPictureScrollX, 1) == 1)
                sndPlaySe(0, 2);
        } else if (sysPadCheckRepeatDir(0x80)) {
            if (menuListMovePage(12, count, &qstPictureScrollY, &qstPictureScrollX, 0) == 1)
                sndPlaySe(0, 2);
        } else if (sysPadCheckRepeatDir(0x20)) {
            if (menuListMovePage(12, count, &qstPictureScrollY, &qstPictureScrollX, 1) == 1)
                sndPlaySe(0, 2);
        } else {
            menuUpdateCursorRepeat();
        }

        if (!held) {
            const qstPicture_t *entry = qstPictureSelectEntry(qstPictureScrollX + qstPictureScrollY);
            s32 previewId;

            if (entry == NULL)
                return;
            previewId = (entry->idHi << 8) | entry->idLo;
            if (previewId != qstPicturePreviewId) {
                qstPictureReleasePreview();
                qstPictureLoadId = previewId;
                fileBnpStartLoad(7000, sysFileTable[previewId], qstPictureLoadCallback);
                fileBnpLoadWait();
                qstPicturePreviewTex = qstPictureLoadTex;
                qstPicturePreviewBuf = qstPictureLoadBuf;
                qstPicturePreviewData = qstPictureLoadData;
                qstPicturePreviewBufSize = qstPictureLoadBufSize;
                qstPicturePreviewDataSize = qstPictureLoadDataSize;
                qstPicturePreviewId = previewId;
            }
        } else {
            qstPictureReleasePreview();
        }
    }
}
#else
INCLUDE_ASM(qstPictureSelectUpdate);
#endif

void qstSetMsgReturnFlag(s32 flag)
{
    qstMsgReturnFlag = flag;
}

INCLUDE_ASM(qstMsgTypeInit);
INCLUDE_ASM(qstMsgTypeUpdate);
INCLUDE_ASM(qstMsgTypeRunWidgets);
INCLUDE_ASM(qstMsgTypeDraw);
INCLUDE_ASM(qstMsgTypeSelectInit);

#ifdef NON_MATCHING
/* Tail-call RA restore not in the repeat guard delay slot (33 positional words differ) */
void qstMsgTypeSelectUpdate(void)
{
    s32 jump;
    s32 oldLabel;
    s32 label;

    if (sysPadCheckTrigger(0x4000)) {
        sndPlaySe(0, 1);
        qstMsgTypeNextSub = 2;
        return;
    }
    if (sysPadCheckTrigger(0x2000)) {
        s32 disabled = qstButtonDisabled[qstButtonCursor];
        if (disabled == 0) {
            sndPlaySe(disabled, 0);
            qstFlashHelpBar();
        } else {
            sndPlaySe(0, 4);
            return;
        }
        if (qstPrevScreen == 11) {
            qstDeletePhaseWork_t *work = work1411E8Ptr;
            qstPhaseBackup_t *phase = &work->rec[work->cur_rec];
            qstNpc_t *npcs = phase->npc;
            qstNpc_t *npc = npcs + qstNpcTop + qstNpcCursor;
            if (qstButtonCursor == 0) {
                if (npc->msgType == 1)
                    goto confirm;
            } else if (qstButtonCursor == 1 && npc->msgType == 0) {
                goto confirm;
            }
        }
accept:
        qstResetMoves();
        qstMsgTypeNextSub = 0;
        return;
    }
    if (sysPadCheckRepeat(0x10)) {
        qstMoveButtonCursor(-1);
    } else if (sysPadCheckRepeat(0x40)) {
        qstMoveButtonCursor(1);
    } else {
        if (sysPadCheckRepeat(0x80)) {
            jump = -1;
        } else if (sysPadCheckRepeat(0x20)) {
            jump = 1;
        } else {
            menuUpdateCursorRepeat();
            return;
        }
        qstJumpButtonCursor(jump);
    }
    oldLabel = qstHelpBarLabel;
    label = 27;
    qstHelpTextId = qstButtonCursor + 30;
    qstHelpBarLabelPrev = oldLabel;
    qstHelpLabel = label;
    qstHelpBarLabel = label;
    qstHelpMode = 0;
    return;

confirm:
    menuDialogInitYesNo(0);
    if (menuDialogRunYesNo(&qstMsgTypeMsgChange, &qstMsgTypeYesNo, 0) == 1)
        goto accept;
}
#else
INCLUDE_ASM(qstMsgTypeSelectUpdate);
#endif

void qstMsgTypeExitInit(void)
{
    qstResetMoves();
}

INCLUDE_ASM(qstMsgTypeExitUpdate);

void qstMsgInputInit(void)
{
}

#ifdef NON_MATCHING
/* 470 of 771 positional words differ: remaining inline-copy and loop layout, scheduling, and register allocation */
void qstMsgInputUpdate(void)
{
    qstPhaseBackup_t *phase = &work1411E8Ptr->rec[work1411E8Ptr->cur_rec];
    qstNpc_t *npc = &phase->npc[qstNpcTop + qstNpcCursor];

    qstClearHelpBarShown();
    if (qstButtonCursor == 0) {
        u8 *message;

        if (qstPrevScreen == 11) {
            if (npc->msgType == 0) {
                goto parse_existing;
            }
        }
        {
            s32 category;
            s32 nameIndex;
            s32 pictureId;

            message = npc->message;
            memset(work1411E8Ptr->qstGetSpeakerBufBuf, 0xFF, 0x100);
            memset(message, 0xFF, 0x100);
            memset(qstMsgBody, 0xFF, 0x100);
            pictureId = npc->picture;
            if (qstPrevScreen != 11) {
                pictureId = qstPickedPictureId;
            }
            if (qstFindPicture(pictureId, &category, &nameIndex)) {
                const u8 *name;
                s32 i;

                switch (category) {
                case 1:
                    name = qstNameListDemon[nameIndex];
                    break;
                case 2:
                    name = qstNameListOther[nameIndex];
                    break;
                case 0:
                    name = qstNameListHuman[nameIndex];
                    break;
                default:
                    goto save_buffers;
                }
                for (i = 0; i < 0x100; i++, name++) {
                    u8 ch = name[0];
                    if (ch == 0xFF && name[1] == ch)
                        break;
                    work1411E8Ptr->qstGetSpeakerBufBuf[i] = ch;
                }
            }
        }
        goto save_buffers;

parse_existing:
        {
            const u8 *glyph;
            s32 i;

            memset(work1411E8Ptr->qstGetSpeakerBufBuf, 0xFF, 0x100);
            for (glyph = npc->message, i = 0; i < 0x34; glyph += 2, i += 2) {
                u8 hi = glyph[0];
                u8 lo = glyph[1];

                if ((hi ^ 0xFF) == 0) {
                    if (lo == 0xFF)
                        break;
                    if (lo == 3) {
                        i += 2;
                        break;
                    }
                }
                work1411E8Ptr->qstGetSpeakerBufBuf[i] = hi;
                work1411E8Ptr->qstGetSpeakerBufBuf[i + 1] = lo;
            }
            message = npc->message;
            memcpy(qstMsgBody, message + i, 0x100 - i);
        }
save_buffers:
        memset(qstMsgInputSaveBuf, -1, 0x100);
        memset(qstMsgInputUpdateBuf, -1, 0x100);
        memcpy(qstMsgInputSaveBuf, work1411E8Ptr->qstGetSpeakerBufBuf, 0x100);
        memcpy(qstMsgInputUpdateBuf, qstMsgBody, 0x100);

        for (;;) {
            u8 *glyph;
            s32 i;

            qstEditorMainFlagC[0] = 1;
            if (ttlMessageRun(13, work1411E8Ptr->qstGetSpeakerBufBuf, 0, 0, 0)) {
                qstMsgTypeNextSub = 1;
                memcpy(work1411E8Ptr->qstGetSpeakerBufBuf, qstMsgInputSaveBuf, 0x100);
                return;
            }
            if (ttlMessageRun(11, qstMsgBody, 0, 0, 0)) {
                memcpy(qstMsgBody, qstMsgInputUpdateBuf, 0x100);
                continue;
            }

            for (glyph = message, i = 0; i < 0x34; glyph += 2, i += 2) {
                u8 hi = work1411E8Ptr->qstGetSpeakerBufBuf[i];
                u8 lo = work1411E8Ptr->qstGetSpeakerBufBuf[i + 1];

                if ((hi ^ 0xFF) == 0) {
                    if (lo == 0xFF)
                        break;
                    if (lo == 3) {
                        i += 2;
                        break;
                    }
                }
                glyph[0] = hi;
                glyph[1] = lo;
            }
            message[i] = 0xFF;
            message[i + 1] = 3;
            i += 2;
            memcpy(message + i, qstMsgBody, 0x100 - i);
            break;
        }
    } else {
        u8 *message = npc->message;

        if (qstPrevScreen == 11 && npc->msgType != 0) {
            memcpy(qstMsgBody, message, 0x100);
        } else {
            memset(message, 0xFF, 0x100);
            memset(qstMsgBody, 0xFF, 0x100);
        }
        memset(qstMsgInputSaveBuf, -1, 0x100);
        memcpy(qstMsgInputSaveBuf, qstMsgBody, 0x100);
        qstEditorMainFlagC[0] = 1;
        if (ttlMessageRun(12, qstMsgBody, 0, 0, 0)) {
            memcpy(qstMsgBody, qstMsgInputSaveBuf, 0x100);
            qstMsgTypeNextSub = 1;
            return;
        }
        memcpy(message, qstMsgBody, 0x100);
    }

    if (qstMsgReturnFlag != 1 && qstPrevScreen != 11) {
        qstNextScreen = 9;
        npc->msgType = qstButtonCursor;
        npc->used = qstNpcTop + qstNpcCursor + 2;
        npc->picture = qstPickedPictureId;
    } else {
        qstNextScreen = 11;
        npc->msgType = qstButtonCursor;
        qstMsgReturnFlag = 0;
    }
}
#else
INCLUDE_ASM(qstMsgInputUpdate);
#endif

INCLUDE_ASM(qstEventUpdate);
INCLUDE_ASM(qstEventRunWidgets);

#ifdef NON_MATCHING
/* Branch layout and register allocation across duplicated phase and scene checks differ (82 aligned words). */
void qstEventSelectInit(void)
{
    qstDeletePhaseWork_t *work = work1411E8Ptr;
    u8 *phaseBase = (u8 *)work + work->cur_rec * (s32)sizeof(qstPhaseBackup_t);
    qstPhaseBackup_t *phase = (qstPhaseBackup_t *)(phaseBase + __builtin_offsetof(qstDeletePhaseWork_t, rec));
    s32 type;

    if (__builtin_expect(phase->buf[2].dir == 0, 1)) {
        qstButtonDisabled[1] = 1;
        qstButtonDisabled[2] = 1;
        qstButtonDisabled[3] = 1;
        qstButtonDisabled[4] = 1;
        qstButtonDisabled[5] = 1;
        qstButtonDisabled[7] = 1;
        qstButtonCursor = 0;
        qstButtonDisabled[0] = 0;
        menuSetCursorRepeat(1);
        menuDialogReset();
        return;
    }
    if ((((u32)phase->buf[0].dir >> 8) & 0x7F) == 0) {
        qstButtonDisabled[0] = 1;
        type = work->rec[work->cur_rec].buf[2].dir;
        if (type == 4) {
            goto checkTrigger;
        }
    } else {
        qstButtonDisabled[0] = 0;
        type = work->rec[work->cur_rec].buf[2].dir;
        if (type == 4) {
            goto checkTrigger;
        }
    }
    if (type != 1) {
        qstButtonDisabled[1] = 1;
        goto checkScenes;
    }
checkTrigger:
    qstButtonDisabled[1] = 0;
    if (type == 1 && (work->rec[work->cur_rec].buf[0].roomId & 0x8000)) {
        qstButtonDisabled[1] = type;
        goto checkScenes;
    }
    if (!(((u32)work->rec[work->cur_rec].buf[0].dir >> 8) & 0x7F)) {
        qstButtonDisabled[1] = 1;
        qstButtonDisabled[2] = 0;
        if (work->rec[work->cur_rec].buf_count == 0) {
            goto empty;
        }
        qstButtonDisabled[5] = 0;
        goto nonempty;
    }
checkScenes:
    qstButtonDisabled[2] = 0;
    if (work->rec[work->cur_rec].buf_count != 0) {
        qstButtonDisabled[5] = 0;
        goto nonempty;
    }
empty:
    qstButtonCursor = 2;
    qstButtonDisabled[3] = 1;
    qstButtonDisabled[4] = 1;
    qstButtonDisabled[5] = 1;
    menuSetCursorRepeat(1);
    menuDialogReset();
    return;

nonempty:
    qstButtonDisabled[3] = 0;
    qstButtonDisabled[4] = 0;
    menuSetCursorRepeat(1);
    menuDialogReset();
}
#else
INCLUDE_ASM(qstEventSelectInit);
#endif

INCLUDE_ASM(qstEventSelectUpdate);

void j_qstResetMovesD()
{
    qstResetMoves();
}

void qstEventTriggerUpdate(void)
{
    qstNextScreen = 16;
}

void j_qstResetMovesE()
{
    qstResetMoves();
}

void qstEventMobUpdate(void)
{
    qstNextScreen = 18;
}

INCLUDE_ASM(qstEventSceneAddInit);
INCLUDE_ASM(qstEventSceneAddUpdate);

void qstEventSceneEditInit()
{
    qstResetMoves();
}

INCLUDE_ASM(qstEventSceneEditUpdate);
INCLUDE_ASM(qstEventSceneCopyInit);
INCLUDE_ASM(qstEventSceneCopyUpdate);
INCLUDE_ASM(qstEventSceneDeleteInit);
INCLUDE_ASM(qstEventUpdateDeleteTimer);
INCLUDE_ASM(qstEventSaveInit);

void qstEventDebugInit(void)
{
}

INCLUDE_ASM(qstEventDebugUpdate);

void qstEventExitInit()
{
    qstResetMoves();
}

void qstEventExitUpdate(void)
{
    qstNextScreen = 7;
}

s32 qstEventUpdateListPanel(void)
{
    return menuMoveUpdate(5, &qstEventListPanel);
}

s32 qstEventUpdateMenuPanel(void)
{
    return menuMoveUpdate(5, &qstEventMenuPanel);
}

INCLUDE_ASM(qstEventDraw);
INCLUDE_ASM(qstGetScene);
INCLUDE_ASM(qstEventSceneDeleteUpdate);
INCLUDE_ASM(qstEventInit);

void qstEventSaveUpdate(void)
{
    qstDeletePhaseWork_t *work;
    qstPhaseBackup_t *phase;
    s32 type;

    if (saveSaveMain(SAVE_KIND_QM) == 0) {
        return;
    }
    qstInitButtonMoves();
    work = work1411E8Ptr;
    phase = qstEventSavePhase(work);
    if (phase->buf[2].dir == 0) {
        qstButtonDisabled[1] = 1;
        qstButtonDisabled[2] = 1;
        qstButtonDisabled[3] = 1;
        qstButtonDisabled[4] = 1;
        qstButtonDisabled[5] = 1;
        qstButtonDisabled[7] = 1;
        qstButtonCursor = 0;
        qstButtonDisabled[0] = 0;
        goto finish;
    }
    if ((((u32)phase->buf[0].dir >> 8) & 0x7F) == 0) {
        qstButtonDisabled[0] = 1;
    } else {
        qstButtonDisabled[0] = 0;
    }
    type = qstEventSavePhase(work)->buf[2].dir;
    if (type == 4 || type == 1) {
        qstButtonDisabled[1] = 0;
        if (type == 1 && (qstEventSavePhase(work)->buf[0].roomId & 0x8000)) {
            qstButtonDisabled[1] = type;
        } else if ((((u32)qstEventSavePhase(work)->buf[0].dir >> 8) & 0x7F) == 0) {
            qstButtonDisabled[1] = 1;
        }
    } else {
        qstButtonDisabled[1] = 1;
    }
    qstButtonDisabled[2] = 0;
    if (qstEventSavePhase(work)->buf_count == 0) {
        qstButtonCursor = 2;
        qstButtonDisabled[3] = 1;
        qstButtonDisabled[4] = 1;
        qstButtonDisabled[5] = 1;
        goto finish;
    }
    qstButtonDisabled[3] = 0;
    qstButtonDisabled[4] = 0;
    qstButtonDisabled[5] = 0;
finish:
    qstEventNextSub = 8;
    qstEventCurSub = 8;
}

INCLUDE_ASM(qstTriggerUpdate);
INCLUDE_ASM(qstTriggerRunWidgets);
INCLUDE_ASM(qstTriggerTypeInit);

void qstTriggerInit(void)
{
    s32 prev = qstPrevScreen;
    s32 valid = qstPickResult.valid;

    if (prev == 13) {
        if (valid != 0) {
            qstTriggerNextSub = 2;
            qstTriggerCurSub = 0;
        } else {
            s32 textId = 0x65;
            s32 oldLabel;
            s32 label = 0x1C;

            qstTriggerNextSub = 5;
            qstTriggerTypeInit();
            oldLabel = qstHelpBarLabel;
            qstHelpTextId = textId;
            qstHelpBarLabelPrev = oldLabel;
            qstHelpLabel = label;
            qstHelpBarLabel = label;
            qstHelpMode = 0;
        }
    } else if (prev == 6) {
        if (valid != 0) {
            qstTriggerInitUnreadB = qstPickResult.value;
            qstTriggerInitUnread = qstPickResult.unread;
            qstTriggerMarker = qstPickResult.phaseCreateMarker;
            qstTriggerDir = qstPickResult.dir;
            qstTriggerInitUnreadC = 1;
            qstTriggerNextSub = prev;
        } else {
            qstTriggerNextSub = qstTriggerSavedSub;
        }
    } else {
        s32 next = 5;
        s32 type = qstTriggerTypeDefault;
        s32 (**widget)(void) = qstTriggerWidgets;
        s32 (**end)(void) = qstTriggerWidgets + 3;

        qstTriggerCurSub = next;
        qstTriggerNextSub = next;
        qstTriggerType = type;
        do {
            *widget = NULL;
        } while (++widget != end);
        qstInitButtonMoves();
        qstTriggerTypeInit();
    }
    qstClearNpcImages();
    qstTriggerChanged = 0;
    qstPickResult.valid = 0;
    qstPickResult.value = 0;
    qstPickResult.unread = 0;
    qstPickResult.phaseCreateMarker = 0;
    qstPickResult.dir = 0;
    qstPickResult.buf[0] = 0;
    qstPickResult.buf[1] = 0;
    qstPickResult.buf[2] = 0;
    drawFadeInBlack(16);
}

INCLUDE_ASM(qstTriggerTypeUpdate);
INCLUDE_ASM(qstTriggerPictureInit);

#ifdef NON_MATCHING
/* 4 of 10 words differ: nonmatch: header says s32, asm is void (proto_fixes) */
void qstTriggerPictureUpdate(void)
{
    qstSetPictureStartId(-1);
    qstNextScreen = 13;
}
#else
INCLUDE_ASM(qstTriggerPictureUpdate);
#endif

INCLUDE_ASM(qstTriggerMapInit);
INCLUDE_ASM(qstTriggerMapUpdate);
INCLUDE_ASM(qstTriggerPosInit);
INCLUDE_ASM(qstTriggerPosUpdate);
INCLUDE_ASM(qstTriggerDirInit);
INCLUDE_ASM(qstTriggerDirUpdate);

void qstTriggerExitInit(void)
{
    drawFadeInBlack(16);
}

INCLUDE_ASM(qstTriggerExitUpdate);

s32 qstTriggerUpdateTypePanel()
{
    s32 result;

    result = menuMoveUpdate(5, &qstTriggerTypePanel);
    if (!result) {
        qstTriggerWidgets[0] = 0;
    }
    return result;
}

s32 qstTriggerUpdateRoomPanel()
{
    s32 result;

    result = menuMoveUpdate(5, &qstTriggerRoomPanel);
    if (!result) {
        qstTriggerWidgets[0] = 0;
    }
    return result;
}

#ifdef NON_MATCHING
/* 30 aligned differences: saved registers and scan preheader scheduling */
const char *qstGetRoomName(s32 map, s32 floor, s32 index, s32 *count, u16 *roomId, u16 *arg5)
{
    fldFloorRooms_t *floorRooms = fldGetFloorRooms(floor);
    const char *name;
    s32 n;
    s32 room;
    s32 nameRoom;

    if (floorRooms == NULL) {
        return NULL;
    }
    if (floorRooms->count != 0) {
        u32 i;
        u32 entry;
        fldFloorRoom_t *rooms;
        fldFloorRoom_t *dst;

        i = 0;
        entry = i;
        rooms = floorRooms->rooms;
        dst = qstRoomRecs;

        n = 0;
        do {
            fldFloorRoom_t *src = &rooms[entry];
            s32 roomIndex = src->room;
            u16 id;

            roomIndex += mapGetBgGridSizeGet(map, floor);
            id = roomIndex - 1;
            if (mapGetBgGridSizeCalc(id) == 0 && qstGetRoomNameGet(id) == 0) {
                *dst++ = *src;
                n++;
            }
            entry = qstRoomAdvance(&i);
        } while (entry < floorRooms->count);
    } else {
        n = 0;
    }
    room = qstRoomRecs[index].room;
    if (n == 0) {
        *roomId = 0;
        name = NULL;
        nameRoom = 0;
        *arg5 = 0;
    } else {
        nameRoom = room + mapGetBgGridSizeGet(map, floor) - 1;
        name = datGetName(26, mapGetRoomInfo(nameRoom)[12]);
    }
    *count = n;
    if (roomId != NULL) {
        *roomId = nameRoom;
    }
    if (arg5 != NULL) {
        *arg5 = room;
    }
    return name;
}
#else
INCLUDE_ASM(qstGetRoomName);
#endif

INCLUDE_ASM(qstTriggerRoomUpdate);
INCLUDE_ASM(qstTriggerDraw);

void qstTriggerRoomInit(void)
{
    u16 other;
    u16 room;
    s32 count;
    qstEditPos_t *position;
    u8 floor, map;
    s32 limit;
    s32 row;
    fldUpdateMapVisitWork_t *tile;

    qstTriggerRoomTop.word = 0;
    qstTriggerRoomCursor.word = 0;
    position = qstGetEditPos();
    floor = fldLocation.floor;
    map = fldLocation.map;
    qstGetRoomName(map, floor, 0, &count, &room, &other);
    limit = count;
    row = 0;
    for (; row < limit; row++) {
        qstGetRoomName(map, floor, row, &count, &room, &other);
        if (room == position->roomId) {
            goto found;
        }
    }
    goto setup;
setup:
    floor = fldLocation.floor;
    qstGetRoomName(fldLocation.map, floor, qstTriggerRoomTop.word + qstTriggerRoomCursor.word, &count, &other, &room);
    tile = fldLoadMapTextureCalcB(floor, room);
    if (tile != NULL) {
        qstSetMapCursor(tile->gridX * 2 + tile->offsetX, tile->gridY * 2 + tile->offsetY);
    }
    menuSetCursorRepeat(1);
    menuMoveStart(&qstTriggerRoomPanel, -140, 48, 4, 48, 1, 0, 4);
    qstTriggerWidgets[0] = qstTriggerUpdateRoomPanel;
    return;

found:
    if (__builtin_expect(row > 0, 0)) {
        s32 cursorAddr = (s32)&qstTriggerRoomCursor;
        s32 topAddr = (s32)&qstTriggerRoomTop;
        s32 i = 0;
        do {
            i++;
            menuListMove(11, count, &((qstSceneBattleListPos_t *)cursorAddr)->listPos, &((qstSceneBattleListPos_t *)topAddr)->listPos, 1);
        } while (i != row);
    }
    goto setup;
}

#ifdef NON_MATCHING
/* 9 aligned differences: first-entry peeling and back-edge scheduling in the scene type scan */
void qstSceneInit(void)
{
    qstWidgetFn *widget = qstSceneWidgets;
    s32 previousLabel, label;
    s32 phase;
    s32 mode;
    s32 row;
    s16 cursor;

    qstSceneNextSub = qstSceneCurSub = 18;
    do {
        *widget = NULL;
    } while (++widget != &qstSceneWidgets[3]);

    qstInitButtonMoves();
    qstSceneInitCountB = 0;
    qstSceneInitUnread = 0;
    phase = qstCountItemScenes();
    mode = qstSceneMode;
    qstScenePhase = phase;
    qstSceneBuf = NULL;

    if (mode == 0) {
        qstSceneTypeCursor = 0;
        qstSceneTypeTop = 0;
    } else {
        s32 type = qstSceneType;
        const u16 *entry;
        u16 candidate;
        s32 restoreType = 0;
        qstSceneTypeCursor = 0;
        qstSceneTypeTop = 0;
        if (type == 0x1014) {
            qstSceneType = 0x100E;
            restoreType = 1;
        }
        type = qstSceneType;
        row = 0;
        if (type == 0x1001) {
            cursor = row;
            goto set_cursor;
        }
        entry = qstSceneTypeList;
        for (;;) {
            candidate = *entry;
            ++row;
            if (candidate == type)
                goto found;
            if (candidate == 0xFFFF)
                goto restore;
            ++entry;
        }
    small_row:
        cursor = row;
    set_cursor:
        qstSceneTypeCursor = cursor;
        qstSceneTypeTop = 0;
    restore:
        if (restoreType)
            qstSceneType = 0x1014;
    }

    menuSetCursorRepeat(1);
    previousLabel = qstHelpBarLabel;
    label = 28;
    qstHelpTextId = 0x44;
    qstHelpBarLabelPrev = previousLabel;
    qstHelpLabel = label;
    qstHelpBarLabel = label;
    qstHelpMode = 0;
    return;

found:
    if (row < 4)
        goto small_row;
    qstSceneTypeCursor = 3;
    qstSceneTypeTop = row - 3;
    goto restore;
}
#else
INCLUDE_ASM(qstSceneInit);
#endif

INCLUDE_ASM(qstSceneUpdate);
INCLUDE_ASM(qstSceneRunWidgets);
INCLUDE_ASM(qstSceneSetIndex);

void qstSceneSetMode(s32 mode)
{
    qstSceneMode = mode;
}

void qstSceneResetInit(void)
{
}

void qstSceneResetUpdate(void)
{
    qstSceneNextSub = 0;
}

INCLUDE_ASM(qstSceneTypeInit);
INCLUDE_ASM(qstSceneTypeUpdate);
INCLUDE_ASM(qstSceneQuestListInit);
INCLUDE_ASM(qstSceneQuestListUpdate);
INCLUDE_ASM(qstSceneMsgInputInit);

void qstSceneQuestEndInit(void)
{
}

INCLUDE_ASM(qstSceneQuestEndUpdate);
INCLUDE_ASM(qstSceneWaitInit);
INCLUDE_ASM(qstSceneWaitUpdate);
INCLUDE_ASM(qstSceneDrawValuePanel);

#ifdef NON_MATCHING
/* 17 aligned edits: saved-register allocation in battle preset lookup */
void qstSceneBattleInit(void)
{
    s32 mode;
    s32 oldLabel, label;

    menuMoveStart(&qstSceneTypePanel, -300, 32, 101, 32, 1, 0, 4);
    mode = qstSceneMode;
    qstSceneWidgets[0] = qstSceneTypePanelUpdate;
    qstSceneBattleInitFlagD = 0;
    qstSceneBattleInitUnread = 0;
    qstSceneSoundCursor = 0;
    qstSceneSoundTop = 0;
    qstSceneBattleCursor.word = qstSceneBattleTop.word = 0;
    qstSceneBattleArg = 0;
    if (mode == 1 && qstSceneType == 0x1006) {
        qstSceneBattleSelect();
    }
    oldLabel = qstHelpBarLabel;
    label = 28;
    qstHelpTextId = 78;
    qstHelpBarLabelPrev = oldLabel;
    qstHelpLabel = label;
    qstHelpBarLabel = label;
    qstHelpMode = 0;
    menuSetCursorRepeat(1);
}
#else
INCLUDE_ASM(qstSceneBattleInit);
#endif

s32 qstSceneBattleInitRet38(void)
{
    return 38;
}

INCLUDE_ASM(qstSceneBattleUpdate);
INCLUDE_ASM(qstSceneBgmUpdate);
INCLUDE_ASM(qstSceneSeUpdate);

#ifdef NON_MATCHING
/* Saved halfword-base registers and the picture lookup/cursor clamp schedule differ (20 aligned differences). */
void qstScenePictureInit(void)
{
    s32 mode = qstSceneMode;
    s32 cursor, top, index, fileIndex;
    s32 picture;
    s32 oldLabel;
    s32 label;

    qstSceneFlash = 0;
    qstSceneSoundTop = 0;
    qstSceneSoundCursor = 0;
    if (mode == 1 && qstSceneType == 0x1010) {
        s32 id = qstGetScene(qstSceneIndex)->data.value;
        s32 row = 0;
        const u16 *entry;
        u32 value;

        if (id == 8) {
            goto noScroll;
        }
        entry = D_08C0695A;
        do {
            value = *entry++;
            row++;
            if (id == value) {
                break;
            }
            if (value == 0xFFFF) {
                goto setup;
            }
        } while (1);
        if (row >= 12) {
            qstSceneSoundTop = row - 11;
            qstSceneSoundCursor = 11;
            goto setup;
        }
        row = (s16)row;
    noScroll:
        qstSceneSoundCursor = row;
        qstSceneSoundTop = 0;
    }
setup:
    menuMoveStart(&qstSceneTypePanel, -210, 32, 4, 32, 1, 0, 4);
    menuMoveStart(&qstScenePanelMove, 480, 32, 216, 32, 1, 0, 4);
    qstSceneWidgets[0] = qstSceneUpdatePanelMoves;
    picture = drawFindFreePictureSlot();
    cursor = qstSceneSoundCursor;
    top = qstSceneSoundTop;
    qstScenePictureId = picture;
    index = (u32)cursor + top;
    fileIndex = index + 8;
    qstScenePictureInitValueB = 0;
    if (index == 0) {
        qstScenePictureInitValueB = 1;
    }
    fileBnpStartLoad(6002, fldGroupBnpTable[fileIndex], (fileBnpCallback_t)qstLoadPictureCB);
    fileBnpLoadWait();
    oldLabel = qstHelpBarLabel;
    label = 28;
    qstSceneTriggerFlag = 1;
    qstHelpTextId = 77;
    qstHelpMode = 4;
    qstHelpBarLabelPrev = oldLabel;
    qstSceneSeFlag = 0;
    qstHelpLabel = label;
    qstHelpBarLabel = label;
}
#else
INCLUDE_ASM(qstScenePictureInit);
#endif

INCLUDE_ASM(qstScenePictureUpdate);
INCLUDE_ASM(qstSceneDrawSoundList);
INCLUDE_ASM(qstLoadPictureCB);

void qstSceneSubInitNopId14(void)
{
}

INCLUDE_ASM(qstSceneSubTableProcId14);

void qstSceneSubInitNopId9(void)
{
}

INCLUDE_ASM(qstSceneSubTableProcId9);

void qstSceneSubInitNopId10(void)
{
}

INCLUDE_ASM(qstSceneSubTableProcId10);

void qstSceneSubInitNopId15(void)
{
}

INCLUDE_ASM(qstSceneSubTableProcId15);

void qstSceneSubInitNopId16(void)
{
}

INCLUDE_ASM(qstSceneSubTableProcId16);

void qstSceneSubInitNopId7(void)
{
}

INCLUDE_ASM(qstSceneSubTableProcId7);
INCLUDE_ASM(qstSceneFadeOutInit);
INCLUDE_ASM(qstSceneFadeOutUpdate);

void j_qstResetMoves_1(void)
{
    qstResetMoves();
}

void qstSceneSubTableSetId19(void)
{
    qstNextScreen = 15;
}

s32 qstSceneTypePanelUpdate(void)
{
    return menuMoveUpdate(5, &qstSceneTypePanel);
}

INCLUDE_ASM(qstSceneUpdatePanelMoves);
INCLUDE_ASM(qstSceneItemUpdateMoves);
INCLUDE_ASM(qstMeasureText);
INCLUDE_ASM(qstCopyScene);
INCLUDE_ASM(qstGetSceneModeGet);

s32 qstGetSceneMode(void)
{
    return qstSceneMode;
}

INCLUDE_ASM(qstSceneBgmInit);
INCLUDE_ASM(qstSceneSeInit);

#ifdef NON_MATCHING
/* 834 real diffs: register allocation, stack spills and block layout; float and jump-table relocations also differ */
void qstSceneDrawItemList(void)
{
    s32 i;
    s16 x;
    s16 y;
    s16 item;
    s32 icon;
    s32 opacity;
    u32 alpha;
    u32 darkAlpha;
    u32 panelColor;
    u32 frameColor;
    u32 headerColor;
    u32 selectedColor;
    u32 scrollColor;
    u32 textColor;
    u32 white;
    f32 headerY;
    s32 rowY;
    s32 highlightY;
    u16 statY;
    s32 statX;
    s32 statNames[20];

    switch (qstSceneBattleInitFlagD) {
    default:
        return;
    case 0: {
        menuMove_t *move = qstSceneItemMoveBuf;
        s32 choice = 0;
        if (qstSceneItemCount > 0) {
            do {
                s32 fade = (s16)(move->alpha >> 16);
                s32 invert = qstSceneItemFlag;
                s32 selected = qstSceneInitCountB;
                s32 reverse = 255 - fade;
                u8 percent;
                u32 optionAlpha;
                u32 color;
                s16 optionX;
                s16 optionY;

                fade = invert ? reverse : fade;
                percent = (((u32)fade << 8) - fade) / 100;
                optionAlpha = (u32)percent << 24;
                optionX = move->x >> 16;
                optionY = move->y >> 16;
                color = optionAlpha | 0x1010D8;
                if (choice == selected) {
                    color = optionAlpha | 0x27F490;
                    menuDrawFadeBox(20, optionX, optionY, 90, 16, fade, qstSceneFlash, 2);
                    fontDrawStr(datGetName(26, choice + 34), optionX + 2, optionY, 14, 14, 19, color, -1, 16);
                } else {
                    menuDrawFadeBox(20, optionX, optionY, 90, 16, fade, qstSceneFlash, 3);
                    fontDrawStr(datGetName(26, choice + 34), optionX + 2, optionY, 14, 14, 19, color, -1, 16);
                }
                choice++;
                move++;
            } while (choice < qstSceneItemCount);
        }
        menuUpdateCursorBlink(&qstSceneFlash);
        return;
    }
    case 1:
        break;
    }

    opacity = qstScenePanelAlpha();
    x = qstScenePanelX();
    darkAlpha = (u32)(u8)((u32)(opacity * 229) / 100) << 24;
    panelColor = darkAlpha | 0x3C38D7;
    y = qstScenePanelY();
    alpha = (u32)(u8)((u32)(opacity * 255) / 100) << 24;
    textColor = darkAlpha | 0x6074F;
    selectedColor = alpha | 0x27E072;
    scrollColor = alpha | 0x322DEB;
    frameColor = darkAlpha | 0x7084F;
    menuDrawRect(30, x + 1, y + 1, 350, 16, panelColor, panelColor, panelColor, panelColor);
    menuDrawFrame(29, x, y, 351, 17, darkAlpha | 0x1E1AB9);
    drawCmdCreateSprite(0xE9, 30, darkAlpha | 0xFFFFFF, 0.0f, 0.0f, 352.0f, 105.0f, (f32)x, 51.0f);
    white = alpha | 0xFFFFFF;
    if (qstSceneInitCountB == 0) {
        menuDrawFrame(29, x, 157, 351, 37, frameColor);
        menuDrawRect(30, x + 1, 158, 350, 36, panelColor, panelColor, panelColor, panelColor);
    } else {
        menuDrawFrame(29, x, 157, 351, 19, frameColor);
        menuDrawRect(30, x + 1, 158, 350, 18, panelColor, panelColor, panelColor, panelColor);
    }

    item = fldLocation.mmpAnalyzeRecBuf[qstSceneSoundTop + qstSceneSoundCursor];
    icon = menuGetItemIconId(item);
    headerY = (f32)(y + 1);
    headerColor = alpha | 0x80A75;
    drawCmdCreateSprite(0xE4, 29, headerColor, 120.0f, 64.0f, 32.0f, 16.0f, (f32)(x + 306), headerY);
    if (item == 0x4A)
        goto defaultHeader;
    switch (icon) {
    case 4:
    case 6:
        goto equipmentHeader;
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        goto consumableHeader;
    case 13:
    case 14:
    case 15:
        goto bonusHeader;
    case 0:
        break;
    default:
        goto scrollbar;
    }

defaultHeader:
    drawCmdCreateSprite(0xE4, 29, headerColor, 96.0f, 80.0f, 48.0f, 16.0f, (f32)(x + 59), headerY);

scrollbar:
    if (qstSceneItemPressCount >= 7) {
        s32 step = 0x280000 / (qstSceneItemPressCount - 6);
        s16 top = 92;
        if (qstSceneSoundTop + qstSceneSoundCursor < qstSceneItemPressCount)
            top = ((step * (qstSceneSoundTop - 1)) >> 16) + 52;
        menuDrawRect(30, x + 349, top, 2, 63, scrollColor, scrollColor, scrollColor, scrollColor);
    } else {
        menuDrawRect(30, x + 349, 52, 2, 103, scrollColor, scrollColor, scrollColor, scrollColor);
    }

    rowY = y + 23;
    statY = y + 20;
    highlightY = y;
    statX = x + 265;
    for (i = 0; i != 6; i++, rowY += 17, statY += 17, highlightY += 17) {
        s32 color = white;
        s32 nameIndex;
        const s32 *names;
        const s32 *end;
        const itemRec_t *rec;
        s32 stat;
        char *name;

        item = fldLocation.mmpAnalyzeRecBuf[qstSceneSoundTop + i];
        if (item < 0)
            break;
        if (qstSceneSoundCursor == i)
            goto selectedRow;
    drawRowIcon:
        menuDrawItemTypeIcon(item, 22, x + 5, rowY - 2, color);
        end = lit_InitSceneDrawItemList_08c133cc;
        names = qstSceneDrawItemListInitB;
        nameIndex = 0;
        do {
            statNames[nameIndex + 0] = names[0];
            statNames[nameIndex + 1] = names[1];
            statNames[nameIndex + 2] = names[2];
            statNames[nameIndex + 3] = names[3];
            names += 4;
            nameIndex += 4;
        } while (names != end);
        rec = &datItemRecs[item & 0xFFF];
        icon = menuGetItemIconId(item);
        if (icon != 0 && item != 0x4A) {
            if (icon == 6 || (icon < 7 && icon == 4)) {
                s32 slot;
                s32 digitX = x + 195;
                s32 dashX = x + 197;
                const itemRec_t *equip = &datItemRecs[item];
                for (slot = 0; slot != 5; slot++, digitX += 19, dashX += 19) {
                    stat = (equip->memberParam[slot / 2] >> ((slot % 2) * 4)) & 0xF;
                    if (stat != 0)
                        menuDrawDigitsColor(stat, 22, digitX, rowY, color);
                    else
                        drawCmdCreateSprite(0x2D, 22, color, 112.0f, 0.0f, 8.0f, 12.0f, (f32)dashX, (f32)rowY);
                }
            } else if ((u32)(icon - 13) < 3) {
                stat = rec->statAdd2;
                menuDrawDigitsColor(stat < 999 ? stat : 999, 22, x + 212, rowY, color);
                {
                    s16 nameX;
                    if ((rec->memberMask >> 6) == 1) {
                        name = datGetName(21, 13);
                        nameX = statX - 6;
                    } else if ((rec->memberMask >> 6) == 2) {
                        name = datGetName(21, 14);
                        nameX = statX - 5;
                    } else {
                        drawCmdCreateSprite(0x2D, 22, color, 112.0f, 0.0f, 8.0f, 12.0f, (f32)(x + 262), (f32)(rowY - 1));
                        goto countItem;
                    }
                    fontDrawStr(name, nameX, statY, 14, 14, 22, color, -1, 1);
                }
            } else {
                stat = rec->statAdd0;
                menuDrawDigitsColor(stat < 999 ? stat : 999, 22, x + 212, rowY, color);
                name = datGetName(21, statNames[rec->index]);
                fontDrawStr(name, statX - 6, statY + 1, 14, 14, 22, color, -1, 1);
            }
        }
    countItem:
        if (qstSceneBuf[qstSceneSoundTop + i] != 0 || color == selectedColor)
            goto drawCount;
    description:
        if (qstSceneSoundCursor == i)
            fontDrawStr(datGetName(13, item & 0xFFF), x + 5, 159, 14, 14, 22, textColor, -1, 65);
        continue;

    drawCount:
        drawCmdCreateSprite(0x2D, 22, selectedColor, 120.0f, 0.0f, 8.0f, 12.0f, (f32)(x + 310), (f32)rowY);
        menuDrawDigitsColor(qstSceneBuf[qstSceneSoundTop + i], 22, x + 326, rowY + 1, selectedColor);
        goto description;

    selectedRow: {
        f32 arrowY;
        menuDrawPanelBg(28, x + 3, highlightY + 21, 342, 16, qstSceneFlash, 2);
        arrowY = (f32)(highlightY + 22);
        drawCmdCreateSprite(0xDB, 22, white, 0.0f, 16.0f, 16.0f, 16.0f, (f32)(x + 297 - qstSceneLeftArrowShift * 2), arrowY);
        drawCmdCreateSprite(0xDB, 22, white, 16.0f, 16.0f, 16.0f, 16.0f, (f32)(x + 331 + qstSceneRightArrowShift * 2), arrowY);
        color = selectedColor;
        qstSceneRightArrowShift = 0;
        qstSceneLeftArrowShift = 0;
        goto drawRowIcon;
    }
    }
    menuUpdateCursorBlink(&qstSceneFlash);
    return;

bonusHeader:
    drawCmdCreateSprite(0xE4, 29, headerColor, 152.0f, 64.0f, 32.0f, 16.0f, (f32)(x + 59), headerY);
    drawCmdCreateSprite(0xE4, 29, headerColor, 184.0f, 64.0f, 40.0f, 16.0f, (f32)(x + 189), headerY);
    drawCmdCreateSprite(0xE4, 29, headerColor, 0.0f, 80.0f, 32.0f, 16.0f, (f32)(x + 250), headerY);
    goto scrollbar;

consumableHeader:
    drawCmdCreateSprite(0xE4, 29, headerColor, 192.0f, 48.0f, 32.0f, 16.0f, (f32)(x + 68), headerY);
    drawCmdCreateSprite(0xE4, 29, headerColor, 72.0f, 64.0f, 48.0f, 16.0f, (f32)(x + 185), headerY);
    drawCmdCreateSprite(0xE4, 29, headerColor, 192.0f, 32.0f, 32.0f, 16.0f, (f32)(x + 250), (f32)(y + 2));
    goto scrollbar;

equipmentHeader: {
    s32 u;
    s32 headerX = x + 193;
    drawCmdCreateSprite(0xE4, 29, headerColor, 32.0f, 80.0f, 64.0f, 16.0f, (f32)(x + 54), headerY);
    for (u = 0; u != 80; u += 16, headerX += 19)
        drawCmdCreateSprite(0xE4, 29, headerColor, (f32)u, 96.0f, 16.0f, 16.0f, (f32)headerX, headerY);
    goto scrollbar;
}
}
#else
INCLUDE_ASM(qstSceneDrawItemList);
#endif

#ifdef NON_MATCHING
/* Regalloc/scheduling and jump table/float relocations in an asm-backed data unit; 1813 vs 1824 words (1747 positional differences), same frame. */
s32 qstSceneDraw(void)
{
    switch (qstSceneCurSub) {
    case 2: {
        s32 opacity = qstScenePanelAlpha();
        u32 bgAlpha = ((u32)(opacity * 229) / 100) << 24;
        u32 fill = bgAlpha | 0x3C38D7;
        u32 fgAlpha = ((u32)(opacity * 255) / 100) << 24;
        s32 x = qstScenePanelX();
        s16 y = qstScenePanelY();
        u32 white = fgAlpha | 0xFFFFFF;
        u32 border = bgAlpha | 0x1E1AB9;
        u32 tint = fgAlpha | 0x80A75;
        s32 initValue = qstSceneTable[qstSceneListTop[0] + qstSceneListCursor[0]].initValue;
        qstSceneDrawPosTable_t positions = qstSceneSeFuncTable;
        s16 innerX = x + 1;
        s16 scrollY;
        s16 boxX;
        s32 i;
        s32 lineY;

        menuDrawRect(32, innerX, y + 1, 122, 18, fill, fill, fill, fill);
        menuDrawFrame(31, x, y, 123, 19, border);
        drawCmdCreateSprite(228, 30, tint, 176.0f, 80.0f, 48.0f, 16.0f, x + 34, y + 3);
        menuDrawRect(32, innerX, 54, 122, 18, bgAlpha, bgAlpha, bgAlpha, bgAlpha);
        menuDrawFrame(31, x, 53, 123, 19, border);
        fontDrawStrCenter(positions.text[qstSceneTimer], x + 61, 55, 14, 14, 26,
                          qstSceneQuestListInitFlagH ? white : 0xFF27E072, -1, 5);
        if (!qstSceneQuestListInitFlagH) {
            drawCmdCreateSprite(219, 26, white, 0.0f, 16.0f, 16.0f, 16.0f,
                                x + 35 - 2 * qstSceneLeftArrowShift, 55.0f);
            drawCmdCreateSprite(219, 26, white, 16.0f, 16.0f, 16.0f, 16.0f,
                                x + 73 + 2 * qstSceneRightArrowShift, 55.0f);
            qstSceneRightArrowShift = 0;
            qstSceneLeftArrowShift = 0;
        }
        menuDrawRect(32, innerX, 76, 198, 16, fill, fill, fill, fill);
        menuDrawFrame(32, x, 75, 199, 17, border);
        drawCmdCreateSprite(228, 30, tint, 0.0f, 16.0f, 32.0f, 16.0f, x + 81, 76.0f);
        menuDrawRect(30, innerX, 95, 198, 171, bgAlpha, bgAlpha, bgAlpha, bgAlpha);
        menuDrawFrame(30, x, 94, 199, 172, border);
        menuDrawLine(30, x + 196, 95, x + 196, 266, border, border);
        if (qstSceneListCursor[0] + qstSceneListTop[0] >= 101) {
            scrollY = 180;
        } else {
            scrollY = ((qstSceneListCursor[0] * 0xEF4D) >> 16) + 95;
        }
        menuDrawRect(29, x + 197, scrollY, 2, 86, fill, fill, fill, fill);
        boxX = qstScenePanelX() + 202;
        menuDrawRect(32, boxX + 1, 76, 193, 190, bgAlpha, bgAlpha, bgAlpha, bgAlpha);
        menuDrawFrame(32, boxX, 75, 194, 191, border);
        for (i = 0, lineY = 96; i < 10; i++, lineY += 17) {
            s16 nameX = qstScenePanelX() + 7;
            u32 color = white;
            if (qstSceneListTop[0] == i) {
                color = qstSceneQuestListInitFlagH ? 0xFF27E072 : white;
            }
            fontDrawMesStr(datGetName(29, qstSceneListCursor[0] + i), nameX, lineY,
                           14, 14, 26, color, -1, 24);
        }
        if (!qstSceneQuestListInitFlagH) {
            menuDrawPanelBg(30, qstScenePanelX() + 1, 54, 122, 18, qstSceneFlash, 2);
        } else {
            menuDrawPanelBg(30, qstScenePanelX() + 1, 54, 122, 18, -1, 2);
            menuDrawPanelBg(30, qstScenePanelX() + 3, qstSceneListTop[0] * 17 + 96,
                            191, 16, qstSceneFlash, 2);
            if (initValue >= 2 && qstSceneQuestListInitFlagG == 1) {
                s32 glowX = qstScenePanelX() + 204;
                s32 left = 0;
                s32 right = 0;
                if (qstSceneQuestListInitFlagF) {
                    qstSceneQuestListInitFlagF = 0;
                    left = -2;
                }
                if (qstSceneQuestListInitFlagE) {
                    qstSceneQuestListInitFlagE = 0;
                    right = 2;
                }
                menuDrawSpriteGlow(226, 32, 0, 0, 16, 16, glowX + left - 2, 164);
                menuDrawSpriteGlow(226, 32, 16, 0, 16, 16, glowX + right + 175, 164);
            }
        }
        menuUpdateCursorBlink(&qstSceneFlash);
        if ((u16)qstScenePicId && qstSceneTriggerFlag == 1) {
            menuCheckMesPicActiveProc(26, qstSceneQuestListPicSlot, qstScenePanelX() + 203, 74, white, 0);
        }
        break;
    }
    case 0: {
        qstSceneDrawEntries_t options = qstSceneDrawPtrs;
        s32 opacity = qstScenePanelAlpha();
        u32 bgAlpha = (u32)((opacity * 229) / 100) << 24;
        u32 fill = bgAlpha | 0x3C38D7;
        u32 fgAlpha = (u32)((opacity * 255) / 100) << 24;
        u32 white = fgAlpha | 0xFFFFFF;
        s16 y = qstScenePanelY();
        s16 x = qstScenePanelX();
        u32 tint = fgAlpha | 0x80A75;
        s16 innerX = x + 1;
        s16 countY = y - 20;
        s32 panelX = qstScenePanelX();
        s32 panelY = qstScenePanelY();
        u32 helpColor = fgAlpha | 0x6074F;
        u32 border;
        s16 listY;
        s16 scrollY;
        s16 helpY;
        s32 top;
        s32 i;
        s16 lineY;
        s32 iconY;

        menuDrawRect(32, innerX, countY, 111, 16, fill, fill, fill, fill);
        border = bgAlpha | 0x1E1AB9;
        menuDrawRect(32, x + 112, countY, 177, 16, bgAlpha, bgAlpha, bgAlpha, bgAlpha);
        menuDrawFrame(31, x, y - 21, 289, 17, border);
        drawCmdCreateSprite(228, 31, tint, 0.0f, 32.0f, 72.0f, 16.0f, panelX + 18, panelY - 20);
        qstSceneDrawDraw(work1411E8Ptr->rec[work1411E8Ptr->cur_rec].buf_used, 26, panelX + 229, panelY - 18, white);
        drawCmdCreateSprite(45, 26, white, 128.0f, 0.0f, 8.0f, 12.0f, panelX + 236, panelY - 17);
        qstSceneDrawDraw(10000, 26, panelX + 275, panelY - 18, white);
        menuDrawRect(32, innerX, y, 288, 16, fill, fill, fill, fill);
        menuDrawFrame(31, x, y - 1, 289, 17, border);
        menuDrawFrame(31, x, y + 18, 289, 76, border);
        listY = y + 19;
        menuDrawLine(31, x + 286, listY, x + 286, y + 94, border, border);
        menuDrawRect(32, innerX, listY, 288, 75, bgAlpha, bgAlpha, bgAlpha, bgAlpha);
        if (qstSceneTypeTop + qstSceneTypeCursor < 14) {
            s32 scroll = qstSceneTypeTop * 0x03A2E8BA;
            scrollY = scroll ? y + (scroll >> 24) + 18 : listY;
        } else {
            scrollY = y + 57;
        }
        menuDrawRect(31, x + 287, scrollY, 2, 37, fill, fill, fill, fill);
        helpY = y + 97;
        menuDrawRect(32, innerX, helpY, 288, 36, fill, fill, fill, fill);
        menuDrawFrame(31, x, y + 96, 289, 37, bgAlpha | 0x7084F);
        drawCmdCreateSprite(228, 31, tint, 72.0f, 32.0f, 72.0f, 16.0f, panelX + 102, panelY);
        top = qstSceneTypeTop;
        lineY = y + 23;
        iconY = panelY + 23;
        for (i = 0; i < 4; i++, lineY += 17, iconY += 17) {
            qstSceneDrawEntry_t *entry = &options.entry[top + i];
            s32 icon = entry->icon;
            s32 phaseLimit = 2;
            u32 color = white;
            s32 remaining;
            if (qstSceneMode == 1 && qstSceneType == 0x1008) {
                phaseLimit = 3;
            }
            if (top + i == 3 && phaseLimit < qstScenePhase + 1) {
                color = fgAlpha | 0x4B4B4B;
            }
            if (qstSceneMode == 0) {
                remaining = 10000 - work1411E8Ptr->rec[work1411E8Ptr->cur_rec].buf_used;
            } else {
                qstScene_t *scene = qstGetScene(qstSceneIndex);
                s32 size = scene->sizeBytes[0] | (scene->sizeBytes[1] << 8);
                remaining = size - work1411E8Ptr->rec[work1411E8Ptr->cur_rec].buf_used + 10002;
            }
            if (remaining < qstSceneTypeTable[top + i].size) {
                color = fgAlpha | 0x4B4B4B;
            }
            if (qstSceneTypeCursor == i) {
                s32 highlight = 1;
                if (color == white) {
                    color = 0xFF27E072;
                    highlight = 2;
                }
                menuDrawPanelBg(30, panelX + 3, panelY + qstSceneTypeCursor * 17 + 23, 281, 16, qstSceneFlash, highlight);
            }
            qstDrawIcon(icon, 26, panelX + 6, iconY, color);
            fontDrawMesStr(entry->name, x + 26, lineY, 14, 14, 26, color, -1, 18);
        }
        menuUpdateCursorBlink(&qstSceneFlash);
        fontDrawMesStr(options.entry[top + qstSceneTypeCursor].help, x + 5, helpY, 14, 14, 26, helpColor, -1, 32);
        menuDialogDrawMessage(12);
        break;
    }
    case 1: {
        s32 i;
        menuMove_t *move = qstSceneItemMoveBuf;
        for (i = 0; i < qstSceneItemCount; i++, move++) {
            s32 opacity = (s16)(move->alpha >> 16);
            s16 x = move->x >> 16;
            s16 y = move->y >> 16;
            s32 fade = qstSceneItemFlag ? 255 - opacity : opacity;
            u32 fgAlpha = ((u32)(fade * 255) / 100) << 24;
            u32 color = fgAlpha | 0x1010D8;
            s32 highlight = 3;
            if (i == qstSceneInitCountB) {
                color = fgAlpha | 0x27F490;
                highlight = 2;
            }
            menuDrawFadeBox(20, x, y, 90, 16, fade, qstSceneFlash, highlight);
            fontDrawStr(datGetName(26, i + 16), x + 2, y, 14, 14, 19, color, -1, 16);
        }
        menuUpdateCursorBlink(&qstSceneFlash);
        menuDialogDraw(12);
        break;
    }
    case 11: {
        s32 opacity = qstScenePanelAlpha();
        s32 x = qstScenePanelX();
        u32 bgAlpha = ((u32)(opacity * 229) / 100) << 24;
        u32 fill = bgAlpha | 0x3C38D7;
        u32 fgAlpha = ((u32)(opacity * 255) / 100) << 24;
        s32 y = qstScenePanelY();
        s16 innerX;
        u32 border;
        s16 listY;
        s16 scrollY;
        s16 lineY;
        s32 i;

        drawCmdCreateSprite(228, 30, fgAlpha | 0x80A75, 144.0f, 80.0f, 32.0f, 16.0f, x + 89, y);
        innerX = x + 1;
        border = bgAlpha | 0x1E1AB9;
        menuDrawRect(32, innerX, y + 1, 212, 16, fill, fill, fill, fill);
        menuDrawFrame(31, x, y, 213, 17, border);
        listY = y + 20;
        menuDrawFrame(31, x, y + 19, 213, 206, border);
        menuDrawRect(32, innerX, listY, 212, 205, bgAlpha, bgAlpha, bgAlpha, bgAlpha);
        menuDrawLine(31, x + 210, listY, x + 210, y + 225, border, border);
        if (qstSceneSoundTop + qstSceneSoundCursor >= 13) {
            scrollY = y + 124;
        } else {
            scrollY = y + (s16)(qstSceneSoundTop * 52) + 20;
        }
        menuDrawRect(31, x + 211, scrollY, 2, 101, fill, fill, fill, fill);
        for (i = 0, lineY = y + 22; i < 12; i++, lineY += 17) {
            u32 color = i == qstSceneSoundCursor ? 0xFF27E072 : fgAlpha | 0xFFFFFF;
            fontDrawMesStr(datGetName(28, qstSceneSoundTop + i), x + 7, lineY, 14, 14, 26, color, -1, 18);
        }
        menuDrawPanelBg(30, x + 3, y + qstSceneSoundCursor * 17 + 21, 205, 16, qstSceneFlash, 2);
        menuUpdateCursorBlink(&qstSceneFlash);
        break;
    }
    case 12: {
        s32 opacity = qstScenePanelAlpha();
        s32 x = qstScenePanelX();
        u32 fgAlpha = ((u32)(opacity * 255) / 100) << 24;
        s32 y = qstScenePanelY();
        u32 bgAlpha;
        u32 fill;
        u32 border;
        s16 listY;
        s16 lineY;
        s32 i;

        drawCmdCreateSprite(228, 30, fgAlpha | 0x80A75, 208.0f, 0.0f, 16.0f, 16.0f, x + 40, y);
        bgAlpha = ((u32)(opacity * 229) / 100) << 24;
        fill = bgAlpha | 0x3C38D7;
        border = bgAlpha | 0x1E1AB9;
        listY = y + 19;
        menuDrawRect(32, x, y, 97, 17, fill, fill, fill, fill);
        menuDrawFrame(31, x, y, 97, 17, border);
        menuDrawFrame(31, x, listY, 97, 129, border);
        menuDrawRect(32, x, listY, 97, 129, bgAlpha, bgAlpha, bgAlpha, bgAlpha);
        for (i = 0, lineY = y + 25; i < 7; i++, lineY += 17) {
            u32 color = i == qstSceneSoundCursor ? 0xFF27E072 : fgAlpha | 0xFFFFFF;
            fontDrawMesStr(datGetName(28, qstSceneSoundTop + i + 33), x + 8, lineY, 14, 14, 26, color, -1, 18);
        }
        menuDrawPanelBg(30, x + 3, y + qstSceneSoundCursor * 17 + 25, 92, 16, qstSceneFlash, 2);
        menuUpdateCursorBlink(&qstSceneFlash);
        break;
    }
    case 13:
        qstSceneDrawSoundList();
        break;
    case 17:
        qstSceneDrawItemList();
        break;
    case 6: {
        s32 opacity = qstScenePanelAlpha();
        s16 x = qstScenePanelX();
        s16 y = qstScenePanelY();
        u32 bgAlpha = ((u32)(opacity * 229) / 100) << 24;
        u32 fgAlpha = ((u32)(opacity * 255) / 100) << 24;
        u32 tint = fgAlpha | 0x80A75;
        u32 white = fgAlpha | 0xFFFFFF;
        f32 titleY;
        s16 scrollY;
        s32 i;
        s32 lineOffset;

        menuDrawFilledFrame(32, x, y, 278, 17, bgAlpha | 0x1E1AB9, bgAlpha | 0x3C38D7);
        titleY = y + 2;
        drawCmdCreateSprite(228, 30, tint, 0.0f, 224.0f, 48.0f, 16.0f, x + 215, titleY);
        drawCmdCreateSprite(228, 30, tint, 176.0f, 16.0f, 24.0f, 16.0f, x + 10, y + 1);
        drawCmdCreateSprite(228, 30, tint, 0.0f, 16.0f, 32.0f, 16.0f, x + 91, titleY);
        drawCmdCreateSprite(228, 30, tint, 192.0f, 32.0f, 32.0f, 16.0f, x + 176, titleY);
        menuDrawShadedPanel(32, x, y + 19, 278, 172, opacity);
        if (qstSceneBattleTop.word + qstSceneBattleCursor.word + 1 >= 38) {
            scrollY = y + 175;
        } else {
            scrollY = ((qstSceneBattleTop.word * 0x59B6D) >> 16) + y + 20;
        }
        menuDrawRect(30, x + 276, scrollY, 2, 16, 0xE6322DE9, 0xE6322DE9, 0xE6322DE9, 0xE6322DE9);
        for (i = 0, lineOffset = 0; i < 10; i++, lineOffset += 17) {
            char *formation = encGetFormation(qstSceneBattleTable[qstSceneBattleTop.word + i]);
            s32 count = (formation[0] != 0) + (formation[1] != 0) + (formation[2] != 0);
            s32 level = 0;
            s8 *name = NULL;
            s8 *race = NULL;
            u32 color;
            s16 nameX;
            s16 lineY;
            if (count > 0) {
                s32 oldFlag = btlItemMenuFlag;
                s32 j;
                for (j = 0; j < count; j++) {
                    u8 enemyId;
                    btlItemMenuFlag = 1;
                    enemyId = formation[j];
                    level = datGetEnemyRec(enemyId)->level;
                    name = datGetName(0, enemyId);
                    race = datGetName(21, (u8)datGetEnemyRec(enemyId)->field_a >> 5);
                    btlItemMenuFlag = oldFlag;
                }
            }
            color = white;
            if (qstSceneBattleCursor.word == i) {
                s32 arrowX = qstScenePanelX() + 204;
                s32 arrowY = qstScenePanelY() + qstSceneBattleCursor.word * 17 + 21;
                s32 left = 0;
                s32 right = 0;
                if (qstSceneLeftArrowShift) {
                    qstSceneLeftArrowShift = 0;
                    left = -2;
                }
                if (qstSceneRightArrowShift) {
                    qstSceneRightArrowShift = 0;
                    right = 2;
                }
                menuDrawSideArrow(26, 0, arrowX + left + 1, arrowY, 0, qstSceneLeftArrowShift);
                menuDrawSideArrow(26, 1, arrowX + right + 47, arrowY, 0, qstSceneRightArrowShift);
                color = 0xFF27E072;
            }
            nameX = qstScenePanelX();
            lineY = lineOffset + qstScenePanelY() + 20;
            qstSceneDrawDraw(level, 28, nameX + 21, lineY + 3, color);
            fontDrawMesStr(name, nameX + 37, lineY, 14, 14, 28, color, -1, 13);
            fontDrawMesStr(race, nameX + 185, lineY, 14, 14, 28, color, -1, 3);
            fontDrawMesStr(qstSceneSeTable[(s8)qstSceneBattleArgs[qstSceneBattleTop.word + i]], nameX + 225, lineY,
                           14, 14, 26, color, -1, 8);
        }
        menuDrawPanelBg(30, qstScenePanelX() + 3, qstScenePanelY() + 21 + qstSceneBattleCursor.word * 17, 270, 16, qstSceneFlash, 2);
        menuUpdateCursorBlink(&qstSceneFlash);
        break;
    }
    case 8: {
        s32 opacity = qstScenePanelAlpha();
        s32 y = qstScenePanelY();
        s32 x = qstScenePanelX();
        u32 bgAlpha = ((u32)(opacity * 229) / 100) << 24;
        u32 fill = bgAlpha | 0x3C38D7;
        u32 border = bgAlpha | 0x1E1AB9;
        u32 fgAlpha;
        u32 white;
        s16 listY;
        f32 arrowY;

        menuDrawRect(32, x, y, 124, 20, fill, fill, fill, fill);
        menuDrawFrame(31, x, y, 124, 20, border);
        fgAlpha = ((u32)(opacity * 255) / 100) << 24;
        white = fgAlpha | 0xFFFFFF;
        listY = y + 22;
        drawCmdCreateSprite(228, 30, fgAlpha | 0x80A75, 176.0f, 144.0f, 40.0f, 16.0f, x + 44, y + 2);
        menuDrawRect(32, x, listY, 124, 20, bgAlpha, bgAlpha, bgAlpha, bgAlpha);
        menuDrawFrame(31, x, listY, 124, 20, border);
        menuDrawPanelBg(30, x + 2, y + 24, 121, 17, qstSceneFlash, 2);
        menuUpdateCursorBlink(&qstSceneFlash);
        fontDrawStrCenter(datGetName(26, qstSceneFadeMode + 38), x + 65, y + 25, 14, 14, 26, 0xFF27E072, -1, 5);
        x = qstScenePanelX();
        arrowY = qstScenePanelY() + 25;
        drawCmdCreateSprite(219, 26, white, 0.0f, 16.0f, 16.0f, 16.0f, x - 2 * qstSceneLeftArrowShift + 43, arrowY);
        drawCmdCreateSprite(219, 26, white, 16.0f, 16.0f, 16.0f, 16.0f, x + 2 * qstSceneRightArrowShift + 69, arrowY);
        qstSceneRightArrowShift = 0;
        qstSceneLeftArrowShift = 0;
        break;
    }
    case 5:
        qstSceneDrawValuePanel();
        break;
    }
    return menuStripDraw();
}
#else
INCLUDE_ASM(qstSceneDraw);
#endif

#ifdef NON_MATCHING
/* inlined text loop layout and register scheduling (626 words differ; 651 vs 654) */
void qstSceneEditMsgCopy(s32 a1, u16 a2, u16 a3, u16 a4)
{
    u8 *base = (u8 *)qstGetScene(0);
    qstScene_t *scene = qstGetScene(qstSceneIndex);
    qstDeletePhaseWork_t *work = work1411E8Ptr;
    s32 offset = (u8 *)scene - base;
    s32 speakerLen = qstSceneInputTextSize(work->qstGetSpeakerBufBuf);
    s32 size = (speakerLen + (s32)(sizeof(qstScene_t) + sizeof(qstSceneEditMsgCopyWork_t))) + (speakerLen % 4);
    const u8 (*text)[0x100];
    s32 count;
    s32 i;
    s32 oldSize;
    s32 tailSize;
    qstPhaseBackup_t *phase;

    for (text = work->sceneMsgText, count = 0; count < 8; count++, text++) {
        if (qstSceneReadInputGlyph(*text) == 0xFFFF)
            break;
    }
    size += sizeof(qstSceneEditMsgCopyWorkC_t);
    for (text = work->sceneMsgText, i = 0; i < count; i++, text++) {
        s32 len = qstSceneInputTextSize(*text);
        size = size + (s32)sizeof(qstSceneEditMsgCopyWork_t) + len + (len % 4);
    }

    if (qstSceneMode == 0) {
        /* Insert after the current entry, or append when the cursor is at the end. */
        phase = &work->rec[work->cur_rec];
        if (phase->buf_count != qstSceneIndex) {
            offset += (scene->sizeBytes[1] << 8 | scene->sizeBytes[0]) + 2;
            tailSize = phase->buf_used - offset;
            memcpy(work->editRec.scene, base + offset, tailSize);
            work = work1411E8Ptr;
            qstSceneWriteMsg((qstScene_t *)&work->rec[work->cur_rec].scene[offset], work,
                             size, count, a1, a2, a3, a4);
            memcpy(base + (offset + size), work->editRec.scene, tailSize);
        } else {
            qstSceneWriteMsg((qstScene_t *)&phase->scene[phase->buf_used], work,
                             size, count, a1, a2, a3, a4);
        }
        work = work1411E8Ptr;
        if (work->rec[work->cur_rec].buf_count > 0)
            qstSceneSelIndex[0]++;
    } else {
        /* Replace the current entry and keep the following entries. */
        phase = &work->rec[work->cur_rec];
        oldSize = (scene->sizeBytes[1] << 8 | scene->sizeBytes[0]) + 2;
        offset += oldSize;
        tailSize = phase->buf_used - offset;
        memcpy(work->editRec.scene, base + offset, tailSize);
        work = work1411E8Ptr;
        work->rec[work->cur_rec].buf_used -= oldSize;
        work->rec[work->cur_rec].buf_count--;
        offset -= oldSize;
        qstSceneWriteMsg((qstScene_t *)&work->rec[work->cur_rec].scene[offset], work,
                         size, count, a1, a2, a3, a4);
        memcpy(base + (offset + size), work->editRec.scene, tailSize);
    }
    work = work1411E8Ptr;
    work->rec[work->cur_rec].buf_used += size;
    work->rec[work->cur_rec].buf_count++;
}
#else
INCLUDE_ASM(qstSceneEditMsgCopy);
#endif

INCLUDE_ASM(qstSceneMsgInputUpdate);
INCLUDE_ASM(ttlNameEntryConfirmProc);
INCLUDE_ASM(ttlNameEntryConfirmProcB);
INCLUDE_ASM(qstSceneYesNoInit);
INCLUDE_ASM(qstSceneYesNoUpdate);
INCLUDE_ASM(qstSceneItemInit);

#ifdef NON_MATCHING
/* 637 real positional diffs: switch paths, relocation bases, and scheduling */
void qstSceneItemUpdate(void)
{
    s32 state = qstSceneBattleInitFlagD;
    struct {
        s16 scroll;
        s16 cursor;
    } position;
    position.scroll = qstSceneSoundTop - 1;
    position.cursor = qstSceneSoundCursor;

    switch (state) {
    case 0:
        if (sysPadCheckTrigger(0x4000)) {
            s32 i, y;
            menuMove_t *move = qstSceneItemMoveBuf;
            sndPlaySe(0, 1);
            for (i = 0, y = 33; i < qstSceneItemCount; i++, y += 20, move++) {
                menuMoveStart(move, 8, y, -146, y, 1, 0, 2);
            }
            qstSceneItemFlag = 1;
            qstSceneItemMoveFunc[0] = qstSceneItemUpdateMoves;
            qstSceneNextSub = 0x12;
            return;
        }
        if (sysPadCheckTrigger(0x2000)) {
            s32 i, y;
            s16 count;
            s16 *quantity;
            menuMove_t *move = qstSceneItemMoveBuf;
            sndPlaySe(0, 0);
            qstFlashValue(&qstSceneFlash);
            for (i = 0, y = 33; i < qstSceneItemCount; i++, y += 20, move++) {
                menuMoveStart(move, 8, y, -146, y, 1, 0, 2);
            }
            qstSceneItemMoveFunc[0] = qstSceneItemUpdateMoves;
            qstSceneItemFlag = 1;
            menuMoveStart(&qstSceneTypePanel, 482, 32, 63, 32, 1, 0, 4);
            qstSceneWidgets[0] = qstSceneTypePanelUpdate;
            memset(fldLocation.itemSelectWork, -1, sizeof(fldLocation.itemSelectWork));
            switch (qstSceneInitCountB) {
            case 0:
                count = qstSceneCopyItemList(qstSceneItemInitValueC, qstSceneItemList_3);
                break;
            case 1:
                count = qstSceneCopyItemList(qstSceneItemList1, qstSceneItemList_2);
                break;
            case 2:
                count = qstSceneCopyItemList(qstSceneItemList2, qstSceneItemList_1);
                break;
            case 3:
                count = qstSceneCopyItemList(D_08CB61AC, qstSceneItemList_0);
                break;
            default:
                fldLocation.itemSelectWork[1] = 74;
                count = 1;
                break;
            }
            qstSceneItemPressCount = count - 1;
            quantity = sysMemZalloc(count * sizeof(*quantity));
            qstSceneBuf = quantity;
            quantity[0] = 0;
            quantity[1] = 0;
            qstSceneBattleInitFlagD = 1;
            qstHelpTextId = 0x49;
            qstHelpBarLabelPrev = qstHelpBarLabel;
            qstHelpBarLabel = 0x1C;
            qstHelpLabel = 0x1C;
            qstHelpMode = 0;
            return;
        }
        if (sysPadCheckRepeat(0x10)) {
            if (--qstSceneInitCountB >= 0) {
                goto playCursorMove;
            }
            if (menuGetCursorRepeat() != 0) {
                qstSceneInitCountB = 0;
            } else {
                qstSceneInitCountB = qstSceneItemCount - 1;
                sndPlaySe(0, 2);
            }
            goto updateHelp;
        }
        if (sysPadCheckRepeat(0x40)) {
            if (++qstSceneInitCountB >= qstSceneItemCount) {
                if (menuGetCursorRepeat() != 0) {
                    qstSceneInitCountB = qstSceneItemCount - 1;
                } else {
                    qstSceneInitCountB = 0;
                    sndPlaySe(0, 2);
                }
            } else {
            playCursorMove:
                sndPlaySe(0, 2);
            }
        updateHelp:
            qstHelpTextId = qstSceneInitCountB + 0x50;
            qstHelpBarLabelPrev = qstHelpBarLabel;
            qstHelpBarLabel = 0x1C;
            qstHelpLabel = 0x1C;
            qstHelpMode = 0;
            menuSetCursorRepeat(1);
            return;
        }
        if (sysPadCheckRepeat(0x80)) {
            if (qstSceneInitCountB != 0 && menuGetCursorRepeat() == 0) {
                qstSceneInitCountB = 0;
                sndPlaySe(0, 2);
            }
            menuSetCursorRepeat(1);
        } else if (sysPadCheckRepeat(0x20)) {
            if (qstSceneItemCount - 1 != qstSceneInitCountB && menuGetCursorRepeat() == 0) {
                qstSceneInitCountB = qstSceneItemCount - 1;
                sndPlaySe(0, 2);
            }
            menuSetCursorRepeat(1);
        } else {
            goto updateRepeat;
        }
        return;
    case 1: {
        s32 choiceIndex;
        s16 *choices;

        if (sysPadCheckTrigger(0x4000)) {
            s32 i, y;
            menuMove_t *move = qstSceneItemMoveBuf;
            sndPlaySe(0, 1);
            memset(fldLocation.itemSelectWork, -1, sizeof(fldLocation.itemSelectWork));
            sysMemFree(qstSceneBuf);
            qstSceneBuf = NULL;
            for (i = 0, y = 33; i < qstSceneItemCount; i++, y += 20, move++) {
                menuMoveStart(move, -92, y, 8, y, 1, i * 2, 4);
            }
            qstSceneItemMoveFunc[0] = qstSceneItemUpdateMoves;
            qstHelpTextId = qstSceneInitCountB + 0x50;
            qstHelpBarLabelPrev = qstHelpBarLabel;
            qstSceneItemFlag = 0;
            qstSceneSoundTop = 1;
            qstHelpBarLabel = 0x1C;
            qstSceneBattleInitFlagD = 0;
            qstSceneSoundCursor = 0;
            qstHelpLabel = 0x1C;
            qstHelpMode = 0;
        } else if (sysPadCheckTrigger(0x2000)) {
            if (qstSceneBuf[qstSceneSoundTop + qstSceneSoundCursor] > 0) {
                s16 *item = &fldLocation.itemSelectWork[1];
                s32 i;
                sndPlaySe(0, 0);
                qstFlashValue(&qstSceneFlash);
                for (i = 1; i < qstSceneItemPressCount + 1; i++, item++) {
                    s16 quantity = qstSceneBuf[i];
                    s16 id = *item;
                    if (quantity != 0) {
                        u8 *base = (u8 *)qstGetScene(0);
                        const qstScene_t *selected = qstGetScene(qstSceneIndex);
                        s32 offset = (const u8 *)selected - base;
                        qstPhaseBackup_t *phase;
                        if (qstSceneMode != 0)
                            goto replaceItem;
                        phase = &work1411E8Ptr->rec[work1411E8Ptr->cur_rec];
                        if (phase->buf_count != qstSceneIndex)
                            goto insertItem;
                        qstWriteSceneItemCommand(&phase->scene[phase->buf_used], id, quantity);

                    updateSelection:
                        if (work1411E8Ptr->rec[work1411E8Ptr->cur_rec].buf_count > 0)
                            qstSceneSelIndex[0]++;
                    updateSize:
                        work1411E8Ptr->rec[work1411E8Ptr->cur_rec].buf_used += sizeof(qstSceneItemCommand_t);
                        work1411E8Ptr->rec[work1411E8Ptr->cur_rec].buf_count++;
                        continue;

                    insertItem: {
                        s32 tailStart = offset + ((selected->sizeBytes[1] << 8) | selected->sizeBytes[0]) + 2;
                        s32 tailSize = phase->buf_used - tailStart;
                        memcpy(work1411E8Ptr->editRec.scene, base + tailStart, tailSize);
                        qstWriteSceneItemCommand(&work1411E8Ptr->rec[work1411E8Ptr->cur_rec].scene[tailStart], id, quantity);
                        memcpy(base + tailStart + sizeof(qstSceneItemCommand_t), work1411E8Ptr->editRec.scene, tailSize);
                        goto updateSelection;
                    }
                    replaceItem: {
                        s32 oldSize = ((selected->sizeBytes[1] << 8) | selected->sizeBytes[0]) + 2;
                        s32 tailStart = offset + oldSize;
                        s32 tailSize = work1411E8Ptr->rec[work1411E8Ptr->cur_rec].buf_used - tailStart;
                        memcpy(work1411E8Ptr->editRec.scene, base + tailStart, tailSize);
                        work1411E8Ptr->rec[work1411E8Ptr->cur_rec].buf_used -= oldSize;
                        work1411E8Ptr->rec[work1411E8Ptr->cur_rec].buf_count--;
                        qstWriteSceneItemCommand(&work1411E8Ptr->rec[work1411E8Ptr->cur_rec].scene[offset], id, quantity);
                        memcpy(base + offset + sizeof(qstSceneItemCommand_t), work1411E8Ptr->editRec.scene, tailSize);
                        goto updateSize;
                    }
                    }
                }
                memset(fldLocation.itemSelectWork, -1, sizeof(fldLocation.itemSelectWork));
                sysMemFree(qstSceneBuf);
                qstSceneNextSub = 0x13;
                qstSceneBuf = NULL;
            } else {
                sndPlaySe(0, 4);
            }
        } else if (sysPadCheckRepeat(0x10)) {
            if (menuListMoveWrapPress(6, qstSceneItemPressCount, &position.cursor, &position.scroll, 0) == state) {
                goto applyCursor;
            }
        } else if (sysPadCheckRepeat(0x40)) {
            if (menuListMoveWrapPress(6, qstSceneItemPressCount, &position.cursor, &position.scroll, 1) == state) {
            applyCursor:
                qstSceneSoundCursor = position.cursor;
                qstSceneSoundTop = position.scroll + 1;
                sndPlaySe(0, 2);
            }
        } else if (sysPadCheckRepeat(0x80)) {
            s32 index = qstSceneSoundTop + qstSceneSoundCursor;
            s16 *buf = qstSceneBuf;
            s16 quantity = buf[index];
            s16 cursorAfter;
            s16 topAfter;
            if (quantity <= 0) {
                quantity = 10;
            } else {
                quantity--;
            }
            buf[index] = quantity;
            cursorAfter = qstSceneSoundCursor;
            topAfter = qstSceneSoundTop;
            qstSceneLeftArrowShift = state;
            index = topAfter + cursorAfter;
            if (buf[index] == 0) {
                qstSceneItemSel[0] = -1;
            }
            if (qstSceneItemSel[0] != -1 && index != qstSceneItemSel[0]) {
                buf[qstSceneItemSel[0]] = 0;
                sndPlaySe(0, 1);
            }
            qstSceneItemSel[0] = qstSceneSoundTop + qstSceneSoundCursor;
            sndPlaySe(0, 2);
        } else if (sysPadCheckRepeat(0x20)) {
            choiceIndex = qstSceneSoundTop + qstSceneSoundCursor;
            choices = qstSceneBuf;
            if (choices[choiceIndex] >= 10)
                goto wrapQuantity;
            if (qstSceneItemSel[0] != -1 && choiceIndex != qstSceneItemSel[0]) {
                choices[qstSceneItemSel[0]] = 0;
                sndPlaySe(0, 1);
            }
            choiceIndex = qstSceneSoundCursor + qstSceneSoundTop;
            qstSceneItemSel[0] = choiceIndex;
            qstSceneRightArrowShift = 1;
            qstSceneBuf[choiceIndex]++;
            sndPlaySe(0, 2);
        } else {
        updateRepeat:
            menuUpdateCursorRepeat();
        }
        return;

    wrapQuantity:
        if (qstSceneItemSel[0] != -1 && choiceIndex != qstSceneItemSel[0]) {
            choices[qstSceneItemSel[0]] = 0;
            sndPlaySe(0, 1);
        }
        choiceIndex = qstSceneSoundCursor + qstSceneSoundTop;
        qstSceneItemSel[0] = choiceIndex;
        qstSceneRightArrowShift = 1;
        qstSceneBuf[choiceIndex] = 0;
        sndPlaySe(0, 2);
        break;
    }
    }
}
#else
INCLUDE_ASM(qstSceneItemUpdate);
#endif

INCLUDE_ASM(qstScreenTableProcId18);
INCLUDE_ASM(qstPictureRunState);
INCLUDE_ASM(qstRunPictureHelpFuncs);
INCLUDE_ASM(qstPictureUpdateEdit);

void j_qstResetMovesF(void)
{
    qstResetMoves();
}

void qstPictureInitPlace(void)
{
    qstSceneItemIdIndex = -1;
    qstResetMoves();
}

void qstPictureInitItem(void)
{
    qstPictureItemIndex = -1;
    qstResetMoves();
}

INCLUDE_ASM(qstPictureScreenInit);
INCLUDE_ASM(qstPictureSaveEdit);

void qstPictureStateInitNopId3(void)
{
}

void qstPictureStateUpdateNopId3(void)
{
}

INCLUDE_ASM(qstPictureUpdateStartSelect);
INCLUDE_ASM(qstPictureStateDraw);

s32 qstPictureDirMoveUpdate(void)
{
    return menuMoveUpdate(5, &qstPictureDirMove);
}

INCLUDE_ASM(qstPictureSetHelp);
INCLUDE_ASM(qstDrawInfoPanel);

s32 qstGetSceneItemIdIndex(void)
{
    return qstSceneItemIdIndex;
}

INCLUDE_ASM(qstFindAreaAtPos);
INCLUDE_ASM(qstPictureInitEdit);
INCLUDE_ASM(qstPicturePlaceItem);
INCLUDE_ASM(qstPictureUpdatePlace);
INCLUDE_ASM(qstPictureMobDelete);
INCLUDE_ASM(saveGetBlockSize);
INCLUDE_ASM(saveGetDataWork);
INCLUDE_ASM(saveGetMagic);
INCLUDE_ASM(saveMakeQuestDetailText);
INCLUDE_ASM(saveMakeDetailText);
INCLUDE_ASM(saveSetDataBuf);

void saveSetSlot(s32 a1)
{
    saveSlot = a1;
}

s32 saveGetSlot(void)
{
    return saveSlot;
}

INCLUDE_ASM(saveGetSlotProc);
INCLUDE_ASM(qstShopLoadUpdateProc);

void saveSetDataBufNop(void)
{
}

void evtClearMesArg()
{
  fldLocation.evtMesArg = 0;
}

INCLUDE_ASM(qstExitQuest);
