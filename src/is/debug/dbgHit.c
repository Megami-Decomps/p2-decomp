#include "common.h"
#include "debug/dbgHit.h"
#include "store/storeNet.h"

INCLUDE_ASM(dbgEditorResetWork);

#ifdef NON_MATCHING
/* 15 of 14 words differ: retest */
void dbgHitDrawLineUpdate(void)
{
    if (storePsnWork.hitState != 347) {
        storePsnWork.hitState = 347;
        storePsnWork.hitCount = 0;
    }
    if ((s32)storePsnWork.hitCount < 10) {
        ++storePsnWork.hitCount;
    }
}
#else
INCLUDE_ASM(dbgHitDrawLineUpdate);
#endif

INCLUDE_ASM(dbgHitDrawLine);
INCLUDE_ASM(dbgHitDrawRectDraw);

#ifdef NON_MATCHING
/* 15 of 14 words differ: retest */
void dbgHitDrawRectUpdate(void)
{
  if ( storePsnWork.hitState != 342 )
  {
    storePsnWork.hitState = 342;
    storePsnWork.hitCount = 0;
  }
  if ( (s32)storePsnWork.hitCount < 10 )
    ++storePsnWork.hitCount;
}
#else
INCLUDE_ASM(dbgHitDrawRectUpdate);
#endif

INCLUDE_ASM(dbgHitDrawRect);
INCLUDE_ASM(dbgHitDrawRectList);
INCLUDE_ASM(dbgHitDrawBox);

void dbgHitDrawCursorUpdate()
{
  if (D_08D3726C != 0x15C)
  {
    D_08D3726C = 0x15C;
    D_08D37268 = 0;
  }
  if (D_08D37268 < 10)
    D_08D37268++;
}

void dbgHitDrawCursorUpdateB(void)
{
  if (D_08D3726C != 0x15D)
  {
    D_08D3726C = 0x15D;
    D_08D37268 = 0;
  }
  if (D_08D37268 < 10)
    D_08D37268++;
}

void dbgHitDrawCursorUpdateC(void)
{
  if (D_08D3726C != 0x15E)
  {
    D_08D3726C = 0x15E;
    D_08D37268 = 0;
  }
  if (D_08D37268 < 10)
    D_08D37268++;
}

void dbgHitDrawCursorUpdateD(void)
{
  if (D_08D3726C != 0x15F)
  {
    D_08D3726C = 0x15F;
    D_08D37268 = 0;
  }
  if (D_08D37268 < 10)
    D_08D37268++;
}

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

void dbgAttrEditMenuUpdate(void)
{
  if (D_08D372A4 != 0x19A)
  {
    D_08D372A4 = 0x19A;
    D_08D372A0 = 0;
  }
  if (D_08D372A0 < 10)
    D_08D372A0++;
}

void dbgAttrEditMenuUpdateB(void)
{
  if (D_08D372A4 != 0x1A4)
  {
    D_08D372A4 = 0x1A4;
    D_08D372A0 = 0;
  }
  if (D_08D372A0 < 10)
    D_08D372A0++;
}

void dbgAttrEditMenuUpdateC(void)
{
  if (D_08D372A4 != 0x1C2)
  {
    D_08D372A4 = 0x1C2;
    D_08D372A0 = 0;
  }
  if (D_08D372A0 < 10)
    D_08D372A0++;
}

INCLUDE_ASM(dbgModelMenuSet);
INCLUDE_ASM(dbgAttrEditMenu);
