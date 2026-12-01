#include "common.h"
#include "menu/menuCommon.h"
#include "system/sysMain.h"
#include "title/ttlMessage.h"

INCLUDE_ASM(ttlMessageInitTextBufs);
INCLUDE_ASM(ttlMessageUpdateInputInit);
INCLUDE_ASM(ttlMessageCheckFieldFilled);
INCLUDE_ASM(ttlMessageInit);

s32 ttlGetMessageWork()
{
    return ttlMessageWork.state;
}

#ifdef NON_MATCHING
/* 145 of 148 words differ: retest */
void ttlMessageDrawPrompts(s32 a1)
{
    s32 x;
    s32 icon;
    s32 arg;

    if (!a1 || ttlMessageWork.state == 1) {
        drawButtonPrompt(0x14, 383, 6, 0);
        drawButtonPrompt(0x14, 431, 6, 1);
        return;
    }
    switch (a1) {
    case 1:
        menuDrawBarButtonPrompt(0x14, 141, 6, 36, ttlMessageWork.field_40);
        menuDrawBarButtonPrompt(0x14, 202, 6, 35, ttlMessageWork.field_28);
        arg = ttlMessageWork.field_2c;
        x = 269;
        icon = 16;
        break;
    case 2:
        menuDrawBarButtonPrompt(0x14, 83, 6, 36, ttlMessageWork.field_40);
        menuDrawBarButtonPrompt(0x14, 144, 6, 35, ttlMessageWork.field_28);
        menuDrawBarButtonPrompt(0x14, 211, 6, 16, ttlMessageWork.field_2c);
        arg = ttlMessageWork.field_30;
        x = 277;
        icon = 37;
        break;
    case 3:
        menuDrawBarButtonPrompt(0x14, 141, 6, 36, ttlMessageWork.field_40);
        menuDrawBarButtonPrompt(0x14, 202, 6, 35, ttlMessageWork.field_28);
        arg = ttlMessageWork.field_2c;
        x = 269;
        icon = 34;
        break;
    case 4:
        menuDrawBarButtonPrompt(0x14, 83, 6, 36, ttlMessageWork.field_40);
        menuDrawBarButtonPrompt(0x14, 144, 6, 35, ttlMessageWork.field_28);
        menuDrawBarButtonPrompt(0x14, 211, 6, 34, ttlMessageWork.field_2c);
        arg = ttlMessageWork.field_30;
        x = 277;
        icon = 37;
        break;
    default:
        return;
    }
    menuDrawBarButtonPrompt(0x14, x, 6, icon, arg);
    menuDrawBarButtonPrompt(0x14, 335, 6, 18, ttlMessageWork.field_34);
    menuDrawBarButtonPrompt(0x14, 383, 6, 0, ttlMessageWork.field_38);
    if (ttlMessageWork.field_10) {
        menuDrawBarButtonPrompt(0x14, 431, 6, 1, ttlMessageWork.field_3c);
    } else {
        menuDrawBarButtonPrompt(0x14, 431, 6, 19, ttlMessageWork.field_3c);
    }
}
#else
INCLUDE_ASM(ttlMessageDrawPrompts);
#endif

INCLUDE_ASM(ttlMessageFree);
INCLUDE_ASM(ttlTextListBuild);
INCLUDE_ASM(ttlNameEntryConfirm);
INCLUDE_ASM(ttlMessageSetKeyText);
INCLUDE_ASM(ttlMessageUpdateInput);
INCLUDE_ASM(ttlMessageEnd);
INCLUDE_ASM(ttlMessageRun);
INCLUDE_ASM(ttlRunMessageFaded);

s32 ttlNameEntryRun(void)
{
    drawFadeOutBlack(16);
    drawFadeWait();
    ttlMessageInit(0, NULL);
    drawFadeInBlack(16);
    drawFadeWait();
    ttlMessageEnd();
    return ttlMessageResult;
}

INCLUDE_ASM(ttlMessageDraw);
INCLUDE_ASM(qstClearSlot);
INCLUDE_ASM(qstResetNpcState);
INCLUDE_ASM(qstClearEntry);
