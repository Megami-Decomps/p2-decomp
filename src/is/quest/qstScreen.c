#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPreload.h"
#include "debug/dbgHit.h"
#include "facility/fclPersona.h"
#include "field/fldAutoMap.h"
#include "field/fldQuest.h"
#include "menu/menuCommon.h"
#include "menu/menuWin.h"
#include "quest/qstScreen.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"

#ifdef NON_MATCHING
/* 177 real diffs: table base rematerialization, register allocation, and loop scheduling */
void qstDrawHelpBar(void)
{
    s32 type;
    s32 count;

    if (qstHelpBarShown == 0) {
        return;
    }
    type = qstMsgTypeIndex;
    count = qstScreenInfo[type].count;
    if (qstHelpTextId == -1) {
        menuDrawHelpBarPlain(&cmpTopHelpLabel[qstHelpLabel * 9], 0, 0, NULL);
    } else {
        menuDrawHelpBarPlain(&cmpTopHelpLabel[qstHelpLabel * 9], 0, 0, datGetName(32, qstHelpTextId));
    }
    switch (qstHelpMode) {
    case 1:
        menuDrawBarButtonPrompt(0x14, 335, 6, 29, 1);
        menuDrawBarButtonPrompt(0x14, 383, 6, 0, 1);
        menuDrawBarButtonPrompt(0x14, 431, 6, 1, 1);
        break;
    case 2:
        menuDrawBarButtonPrompt(0x14, 335, 6, 30, 1);
        menuDrawBarButtonPrompt(0x14, 383, 6, 0, 1);
        menuDrawBarButtonPrompt(0x14, 431, 6, 1, 1);
        break;
    case 3:
        menuDrawBarButtonPrompt(0x14, 335, 6, 31, 1);
        menuDrawBarButtonPrompt(0x14, 383, 6, 0, 1);
        menuDrawBarButtonPrompt(0x14, 431, 6, 1, 1);
        break;
    case 4:
        menuDrawBarButtonPrompt(0x14, 335, 6, 32, 1);
        /* fallthrough */
    case 0:
    case 6:
    case 7:
        menuDrawBarButtonPrompt(0x14, 383, 6, 0, 1);
        /* fallthrough */
    case 5:
        menuDrawBarButtonPrompt(0x14, 431, 6, 1, 1);
        break;
    }
    if (qstEditorActive != 0) {
        if (count > 0) {
            const s32 *nameId = qstScreenInfo[type].nameId;
            menuMove_t *move = qstMoveBuf;
            s32 *disabled = qstButtonDisabled;
            s32 i = 0;
            do {
                s16 x = move->x >> 16;
                s16 y = move->y >> 16;
                s32 alpha = move->alpha >> 16;
                u32 shade, color;
                s32 style, cursor;
                char *text;

                if (qstResetMovesFlagB != 0) {
                    alpha = 255 - alpha;
                }
                style = 3;
                shade = (u32)(alpha * 255 / 100) << 24;
                color = shade | 0x1010D8;
                cursor = qstButtonCursor;
                if (i == cursor) {
                    color = shade | 0x27F490;
                    style = 2;
                }
                if (*disabled != 0) {
                    color = shade | 0x4B4B4B;
                    style = 4;
                    if (i == cursor) {
                        color = shade | 0xFFFFFF;
                        style = 1;
                    }
                }
                if (qstButtonFocus != 0) {
                    menuDrawFadeBox(0x14, x, y, qstScreenInfo[type].width, 16, alpha, qstHelpFlash, style);
                    text = datGetName(26, *nameId);
                    i++;
                    fontDrawStr(text, x + 2, y, 14, 14, 0x13, color, -1, 16);
                } else {
                    menuDrawFadeBox(0x14, x, y, qstScreenInfo[type].width, 16, alpha, -1, style);
                    text = datGetName(26, *nameId);
                    i++;
                    fontDrawStr(text, x + 2, y, 14, 14, 0x13, color, -1, 16);
                }
                move++;
                nameId++;
                disabled++;
            } while (count != i);
        }
        menuUpdateCursorBlink(&qstHelpFlash);
    }
    qstScreenTable[qstMsgTypeIndex].draw();
}
#else
INCLUDE_ASM(qstDrawHelpBar);
#endif

void qstClearHelpBarShown(void)
{
    qstHelpBarShown = 0;
}

INCLUDE_ASM(qstUpdateScreenMoves);
INCLUDE_ASM(qstInitButtonMoves);
INCLUDE_ASM(qstResetMoves);
INCLUDE_ASM(qstMoveButtonCursor);
INCLUDE_ASM(qstJumpButtonCursor);

void qstGetSaveQuestFilePtrSet(void)
{
    qstHelpBarShown = 1;
}

INCLUDE_ASM(qstGetSaveQuestFilePtr);

void qstScreenInitNopId4(void)
{
}

void qstScreenUpdateNopId4(void)
{
}

s32 qstScreenRunWidgetsRet0Id4(void)
{
    return 0;
}

void qstScreenDrawNopId4(void)
{
}

INCLUDE_ASM(qstEditorMain);
