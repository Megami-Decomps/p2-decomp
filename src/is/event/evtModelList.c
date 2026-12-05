#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "casino/bjBlackjack.h"
#include "debug/dbgModelMenu.h"
#include "effect/efcRagnarok.h"
#include "event/evtModelList.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "menu/mmpAnalyzeMember.h"
#include "quest/qstEditor.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"

static inline s32 evtModelListReadId(s16 id)
{
    return id;
}

void evtPoolAllocPreNop(void)
{
}

void evtPoolAllocPreNopB(void)
{
}

#ifdef NON_MATCHING
/* 14 of 14 words differ: proto per proof row */
void *evtPoolAlloc(s32 count, void *freeList, s32 size)
{
    void *cur = *(void **)freeList;
    void *head = cur;
    s32 i;

    size -= 4;
    if (count != 0) {
        if (count > 0) {
            for (i = 0; i != count; i++) {
                cur = *(void **)((u8 *)cur + size);
            }
        }
        *(void **)freeList = cur;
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
/* 2 real diffs: swapped independent loads after the tail update */
void evtPoolFree(void *cur, void *tail, void *pool, void *prev, s32 size)
{
    typedef void *PoolLink __attribute__((may_alias));
    PoolLink *curp = cur;
    PoolLink *tailp = tail;
    PoolLink *poolp = pool;
    void *c = *curp;
    PoolLink *prevEnd = (PoolLink *)((u8 *)prev + size);
    PoolLink *end = (PoolLink *)((u8 *)c + size);
    void *t;
    void *n;

    if (c == *tailp) {
        *tailp = prev;
    }
    t = *poolp;
    n = end[-1];
    *poolp = *curp;
    prevEnd[-1] = n;
    *curp = prev;
    end[-1] = t;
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

void *evtInitObjPool(evtInitObjPool_t *a1)
{
    void *pool;

    evtInitObjPoolUnread = a1;
    evtInitObjPoolPtr = a1;
    pool = evtPoolInit(a1->nodes, 0x2BA4, 532);
    a1->inverted = 0;
    a1->head = NULL;
    a1->tail = (evtPoolObj_t *)a1;
    a1->free = pool;
    return pool;
}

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

s32 *fldCmdNGPGtGet(void)
{
    return &evtInitObjPoolPtr->inverted;
}

#ifdef NON_MATCHING
/* 76 of 79 words differ: compiles with proto fix (returns evtPoolObj_t *). Retail hoists &pool->tail into s6 and moves the alloc block out of line (func_088D0798), loop compare id in v1 vs s2 store copy; for-loop and while-loop forms both 77 words vs 79 */
evtPoolObj_t *evtFindPoolObjDraw(u8 a1, s16 a2, s16 a3, s16 a4, s16 a5)
{
    evtInitObjPool_t *pool = evtInitObjPoolPtr;
    evtPoolObj_t *obj;
    u8 buf[16];

    for (obj = pool->head; obj != NULL; obj = obj->next) {
        if (obj->id == a1) {
            break;
        }
    }
    if (obj == NULL) {
        obj = evtPoolAlloc(1, &pool->free, 0x214);
        obj->next = NULL;
        pool->tail->next = obj;
        pool->tail = obj;
    }
    DrawSync(buf, a2, a3, a4, a5);
    obj->id = a1;
    obj->valueC = a4;
    obj->valueD = a2;
    obj->valueE = a3;
    obj->valueB = 0;
    return obj;
}
#else
INCLUDE_ASM(evtFindPoolObjDraw);
#endif

INCLUDE_ASM(evtModelListInitProc);
INCLUDE_ASM(evtModelListInitProcB);

void evtModelListInit(evtModelList_t *a1)
{
    a1->add = a1->buf;
    a1->count = 9132;
    evtModelListInitUnread = a1;
    evtModelList = a1;
    a1->pool = evtPoolInit(a1->nodes, 0x380, 28);
    a1->head = NULL;
    a1->tail = &a1->sentinel;
}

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

#ifdef NON_MATCHING
/* 67 real positional diffs: primitive-copy block and register order; two jump tables still need data handling. */
evtModelListSetPosWork_t *evtModelListAdd(s16 id)
{
    evtModelList_t *list = evtModelList;
    evtModelListSetPosWork_t *entry = list->head;
    evtModelListSetPosWork_t **tail = &list->tail;
    evtDrawWork_t *model;
    u32 *prim;
    u32 *colors;
    u32 *colorBuf;
    s32 count;
    s32 bytes;
    s32 searchId = evtModelListReadId(id);
    s32 i;
    s32 words;
    u32 header;
    s32 size;

    for (; entry != NULL; entry = entry->next) {
        if (entry->id == searchId) {
            return entry;
        }
    }
    entry = evtPoolAlloc(1, &list->pool, sizeof(*entry));
    entry->next = NULL;
    entry->id = id;
    (*tail)->next = entry;
    *tail = entry;
    model = mapGetModelRec(id);
    entry->state = 0;
    count = model->primCount;
    entry->ptr = model;
    prim = model->prims;
    bytes = 0;
    /* A primitive header packs the kind and payload length into its first two bytes. */
    if (count > 0) {
        i = 0;
        words = 0;
        do {
            header = *prim++;
            size = (u8)(header >> 8);
            switch (header & 0xFF) {
            case 0:
                words++;
                break;
            case 2:
                words++;
                break;
            case 4:
                words++;
                break;
            case 6:
                words++;
                break;
            case 5:
                goto countFour;
            case 7:
                goto countFour;
            case 1:
                goto countThree;
            case 3:
                goto countThree;
            }
        countNext:
            prim += size;
        } while (++i != count);
        bytes = words * sizeof(*colors);
    }

    /* Preserve the original colors for the model-list draw pass. */
    list = evtModelList;
    colorBuf = list->add;
    list->count -= bytes;
    list->add = (u32 *)((u8 *)colorBuf + bytes);
    model = entry->ptr;
    count = model->primCount;
    entry->colors = colorBuf;
    entry->colorBytes = bytes;
    colors = colorBuf;
    prim = model->prims;
    if (count > 0) {
        i = 0;
        do {
            header = *prim++;
            size = (u8)(header >> 8);
            switch (header & 0xFF) {
            case 0:
                *colors++ = prim[1];
                break;
            case 2:
                *colors++ = prim[1];
                break;
            case 4:
                *colors++ = prim[1];
                break;
            case 6:
                *colors++ = prim[1];
                break;
            case 5:
                colors[0] = prim[1];
                colors[1] = prim[3];
                colors[2] = prim[5];
                colors[3] = prim[7];
                colors += 4;
                break;
            case 1:
                colors[0] = prim[1];
                colors[1] = prim[3];
                colors[2] = prim[5];
                colors += 3;
                break;
            case 7:
                colors[0] = prim[1];
                colors[1] = prim[4];
                colors[2] = prim[7];
                colors[3] = prim[10];
                colors += 4;
                break;
            case 3:
                colors[0] = prim[1];
                colors[1] = prim[4];
                colors[2] = prim[7];
                colors += 3;
                break;
            }
            prim += size;
        } while (++i != count);
    }
    return entry;

countFour:
    words += 4;
    goto countNext;
countThree:
    words += 3;
    goto countNext;
}
#else
INCLUDE_ASM(evtModelListAdd);
#endif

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
