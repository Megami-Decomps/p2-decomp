#include "common.h"
#include "quest/qstScreen.h"

INCLUDE_ASM(qstDrawHelpBar);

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
