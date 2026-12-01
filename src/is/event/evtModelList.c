#include "common.h"
#include "event/evtModelList.h"
#include "section/bss_0001.h"

void evtPoolAllocPreNop(void)
{
}

void evtPoolAllocPreNopB(void)
{
}

INCLUDE_ASM(evtPoolAlloc);
INCLUDE_ASM(evtPoolInit);
INCLUDE_ASM(evtPoolFree);
INCLUDE_ASM(dbgEditCollectHitsCalc);
INCLUDE_ASM(evtInitObjPoolCalc);
INCLUDE_ASM(evtInitObjPoolCalcB);
INCLUDE_ASM(evtInitObjPool);
INCLUDE_ASM(evtDrawInit);
INCLUDE_ASM(evtFindPoolObj);
INCLUDE_ASM(fldCmdNGPGtGet);
INCLUDE_ASM(evtFindPoolObjDraw);
INCLUDE_ASM(evtModelListInitProc);
INCLUDE_ASM(evtModelListInitProcB);
INCLUDE_ASM(evtModelListInit);

#ifdef NON_MATCHING
/* 21 of 21 words differ: nonmatch: 27 vs 21 words, frame and branch order */
s16 *evtModelListFind(s16 a1)
{
  evtModelListSetPosWork_t *head;
  evtModelListSetPosWork_t *i;
  s16 *result;

  head = evtModelList->head;
  if ( head )
  {
    result = &evtModelList->head->id;
    if ( head->id == a1 )
      return result;
    for ( i = head->next; i; i = i->next )
    {
      if ( i->id == a1 )
        return &i->id;
    }
  }
  return NULL;
}
#else
INCLUDE_ASM(evtModelListFind);
#endif

INCLUDE_ASM(evtModelListAdd);
INCLUDE_ASM(evtModelListSetPos);
INCLUDE_ASM(evtModelListDrawEntry);
INCLUDE_ASM(evtModelListDraw);
