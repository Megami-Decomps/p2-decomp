#include "common.h"
#include "event/evtModelList.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "section/bss_0001.h"

void evtPoolAllocPreNop(void)
{
}

void evtPoolAllocPreNopB(void)
{
}

#ifdef NON_MATCHING
/* 14 of 14 words differ: lw/addiu order and blezl delay-slot store not reproduced; tried nested if, shared store */
s32 evtPoolAlloc(s32 a1, s32 *a2, s32 a3)
{
    s32 cur = *a2;
    s32 head = cur;
    s32 i;

    a3 -= 4;
    if (a1 != 0) {
        if (a1 > 0) {
            for (i = 0; i != a1; i++) {
                cur = *(s32 *)(a3 + cur);
            }
        }
        *a2 = cur;
    }
    return head;
}
#else
INCLUDE_ASM(evtPoolAlloc);
#endif

#ifdef NON_MATCHING
/* 15 of 20 words differ: nonmatch: loop shape/regs differ (index loop over cur, target steps cur with addu then stores via t0) */
void *evtPoolInit(void *buf, u32 count, s32 size)
{
    u8 *cur = buf;
    s32 n = count / (u32)((size + 3) & ~3) - 1;
    s32 i;

    for (i = 0; i < n; i++) {
        u8 *next = cur + size;

        *(void **)(cur + size - 4) = next;
        cur = next;
    }
    *(void **)(cur + size - 4) = NULL;
    return buf;
}
#else
INCLUDE_ASM(evtPoolInit);
#endif

#ifdef NON_MATCHING
/* 8 of 21 words differ: nonmatch: target duplicates tail per path (21 words), ours shares; void* params use local void** copies */
void evtPoolFree(void *cur, void *tail, void *pool, void *prev, s32 size)
{
    void **curp = cur;
    void **tailp = tail;
    void **poolp = pool;
    void *c = *curp;
    void *t;
    void *n;

    if (c == *tailp) {
        *tailp = prev;
    }
    t = *poolp;
    n = *(void **)(size - 4 + (u8 *)c);
    *poolp = c;
    *(void **)((u8 *)prev + size - 4) = n;
    *curp = prev;
    *(void **)((u8 *)c + size - 4) = t;
}
#else
INCLUDE_ASM(evtPoolFree);
#endif

INCLUDE_ASM(dbgEditCollectHitsCalc);
INCLUDE_ASM(evtInitObjPoolCalc);

s32 evtInitObjPoolCalcB(s32 a1, s32 a2, s32 a3)
{
    s32 v[2];
    s32 i;

    v[0] = a2;
    v[1] = a3;
    for (i = 0; i < 2; i++) {
        if (v[i] > a1) {
            a1 = v[i];
        }
    }
    return a1;
}

INCLUDE_ASM(evtInitObjPool);

void evtDrawInit(void)
{
    evtInitObjPool_t *pool = evtInitObjPoolPtr;
    s32 flag = evtDrawInitBuf[3];
    evtInitObj_t *prev = (evtInitObj_t *)pool;
    evtInitObj_t *cur;

    for (cur = pool->head; cur != NULL; prev = cur, cur = cur->next) {
        switch (cur->state) {
        case 1:
            flag = 0;
            cur->state = 0;
            break;
        case 2:
            cur->state = 0;
            break;
        case 3:
            cur->state = 0;
            break;
        case 4:
            evtPoolFree(&cur, &pool->tail, &pool->free, prev, sizeof(evtInitObj_t));
            break;
        }
    }
    evtDrawInitBuf[3] = flag;
}

INCLUDE_ASM(evtFindPoolObj);

s32 fldCmdNGPGtGet(void)
{
    return (s32)(evtInitObjPoolPtr + 1);
}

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

void evtModelListDraw(void)
{
    evtModelListSetPosWork_t *p;

    for (p = evtModelList->head; p != NULL; p = p->next) {
        switch (p->state) {
        case 1:
            evtModelListDrawEntry(p, mapPrimWork->flags);
            p->state = 2;
            break;
        case 2:
            evtModelListDrawEntry(p, mapPrimWork->flags);
            p->state = 0;
            break;
        }
    }
}
