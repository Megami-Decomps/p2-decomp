#include "common.h"
#include "event/evtAtex.h"
#include "event/evtModelList.h"
#include "lib/crt/crt0.h"

void evtInitAtexList(evtAtexList_t *list)
{
    evtAtexNode_t *pool;
    evtInitAtexListWorkB_t *entry;
    s32 i;

    list->heap = list->heapBuf;
    list->heapLeft = 0x11000;
    evtAtexList = list;
    evtAtexListPtr = list;
    pool = evtPoolInit(list->nodes, 0x50, 20);
    i = 4;
    entry = evtAtexListPtr->entries;
    list->free = pool;
    list->head = NULL;
    list->tail = (evtAtexNode_t *)list;
    do {
        i--;
        entry->id = 0xFFFF;
        entry->flag = 0;
        entry->block = 0;
        entry->work8E9D59 = 0;
        entry++;
    } while (i);
}

INCLUDE_ASM(evtAtexFindSet);

evtAtexNode_t *evtAtexFind(s16 id)
{
    evtAtexNode_t *p = evtAtexList->head;

    while (p != NULL) {
        if (p->id == id) {
            return p;
        }
        p = p->next;
    }
    return NULL;
}

INCLUDE_ASM(fldTodLoadAtex);
INCLUDE_ASM(evtAtexLoadDone);
INCLUDE_ASM(evtAtexStopById);
INCLUDE_ASM(evtAtexStopByIdUpdate);
INCLUDE_ASM(evtAtexAlloc);
