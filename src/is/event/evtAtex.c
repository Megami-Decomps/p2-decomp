#include "common.h"
#include "event/evtAtex.h"
#include "event/evtModelList.h"
#include "lib/crt/crt0.h"

void evtInitAtexList(efcFieldPool_t *unkWork8E9D59C)
{
    fldGroupDeleteWork_t *pool;
    evtInitAtexListWorkB_t *entry;
    s32 i;

    unkWork8E9D59C->animData[0].scale = (fldGroupSetWorkB_t *)&unkWork8E9D59C[3];
    unkWork8E9D59C->animData[0].flags = 0x11000;
    evtAtexList = unkWork8E9D59C;
    evtAtexListPtr = (evtAtexListPtr_t *)unkWork8E9D59C;
    pool = evtPoolInit(&unkWork8E9D59C->animData[0].scaleB, 0x50, 20);
    i = 4;
    entry = evtAtexListPtr->value;
    unkWork8E9D59C->ptr = pool;
    unkWork8E9D59C->next = NULL;
    unkWork8E9D59C->table = unkWork8E9D59C;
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

#ifdef NON_MATCHING
/* 2 of 21 words differ: 2 reg-only (bne operand order): header gap, node field at 0 is an s16 id (lh), header has efcSlot pointer; draft casts. for/while loop shape is right */
efcFieldPool_t *evtAtexFind(s16 a1)
{
    efcFieldPool_t *p = evtAtexList->next;

    while (p != NULL) {
        if ((s16)(s32)p->efcSlot == a1) {
            return p;
        }
        p = p->next;
    }
    return NULL;
}
#else
INCLUDE_ASM(evtAtexFind);
#endif

INCLUDE_ASM(fldTodLoadAtex);
INCLUDE_ASM(evtAtexLoadDone);
INCLUDE_ASM(evtAtexStopById);
INCLUDE_ASM(evtAtexStopByIdUpdate);
INCLUDE_ASM(evtAtexAlloc);
