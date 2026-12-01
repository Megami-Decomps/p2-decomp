#include "common.h"
#include "event/evtAtex.h"
#include "lib/crt/crt0.h"

INCLUDE_ASM(evtInitAtexList);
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
