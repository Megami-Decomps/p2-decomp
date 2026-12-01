#include "common.h"
#include "battle/btlCmdMenu.h"
#include "lib/sceGu/sceGuSetCallback2.h"
#include "menu/menuCommon.h"
#include "menu/menuWin.h"
#include "quest/qstScreen.h"
#include "section/bss_0001.h"

#ifdef NON_MATCHING
/* 214 of 274 words differ: retest */
void qstDrawHelpBar(void)
{
    qstScreenInfo_t *info;
    menuMove_t *move;
    s32 *disabled;
    s32 count;
    s32 i;
    s32 x;
    s32 y;
    s32 alpha;
    s32 shade;
    s32 color;
    s32 style;

    if (qstHelpBarShown == 0) {
        return;
    }
    info = &qstScreenInfo[qstMsgTypeIndex];
    count = info->count;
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
        move = qstMoveBuf;
        disabled = qstButtonDisabled;
        for (i = 0; i < count; i++, move++, disabled++) {
            x = (s16)(move->x >> 16);
            y = (s16)(move->y >> 16);
            alpha = (s16)(move->alpha >> 16);
            if (qstResetMovesFlagB != 0) {
                alpha = 255 - alpha;
            }
            style = 3;
            shade = (alpha * 255 / 100) << 24;
            color = shade | 0x1010D8;
            if (i == qstButtonCursor) {
                color = shade | 0x27F490;
                style = 2;
            }
            if (*disabled != 0) {
                color = shade | 0x4B4B4B;
                style = 4;
                if (i == qstButtonCursor) {
                    color = shade | 0xFFFFFF;
                    style = 1;
                }
            }
            menuDrawFadeBox(0x14, x, y, info->width, 16, alpha, qstButtonFocus != 0 ? qstHelpFlash : -1, style);
            fontDrawStr(datGetName(26, info->nameId[i]), x + 2, y, 14, 14, 0x13, color, -1, 16);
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
