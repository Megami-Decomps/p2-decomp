#include "common.h"
#include "debug/dbgHit.h"

INCLUDE_ASM(dbgEditorResetWork);
INCLUDE_ASM(dbgHitDrawLineUpdate);
INCLUDE_ASM(dbgHitDrawLine);
INCLUDE_ASM(dbgHitDrawRectDraw);
INCLUDE_ASM(dbgHitDrawRectUpdate);
INCLUDE_ASM(dbgHitDrawRect);
INCLUDE_ASM(dbgHitDrawRectList);
INCLUDE_ASM(dbgHitDrawBox);
INCLUDE_ASM(dbgHitDrawCursorUpdate);
INCLUDE_ASM(dbgHitDrawCursorUpdateB);
INCLUDE_ASM(dbgHitDrawCursorUpdateC);
INCLUDE_ASM(dbgHitDrawCursorUpdateD);
INCLUDE_ASM(dbgHitDrawCursorProc);
INCLUDE_ASM(dbgHitDrawCursor);
INCLUDE_ASM(dbgEditCollectHits);
INCLUDE_ASM(dbgHitDrawAll);
INCLUDE_ASM(dbgHitDrawHeights);
INCLUDE_ASM(dbgHitEditBox);
INCLUDE_ASM(dbgHitEditMenu);
INCLUDE_ASM(dbgHitEditMenuNopInit);

void dbgHitEditMenuNop(void)
{
}

INCLUDE_ASM(dbgModelPrintLoop);
INCLUDE_ASM(dbgAttrEditMenuUpdate);
INCLUDE_ASM(dbgAttrEditMenuUpdateB);
INCLUDE_ASM(dbgAttrEditMenuUpdateC);
INCLUDE_ASM(dbgModelMenuSet);
INCLUDE_ASM(dbgAttrEditMenu);
