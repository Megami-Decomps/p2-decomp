#include "common.h"
#include "system/sysMain.h"
#include "title/ttlMessage.h"

INCLUDE_ASM(ttlMessageInitTextBufs);
INCLUDE_ASM(ttlMessageUpdateInputInit);
INCLUDE_ASM(ttlMessageCheckFieldFilled);
INCLUDE_ASM(ttlMessageInit);

s32 ttlGetMessageWork()
{
    return ttlMessageWork[0];
}

INCLUDE_ASM(ttlMessageDrawPrompts);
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
