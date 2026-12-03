#include "common.h"
#include "battle/btlPreload.h"
#include "casino/bngBingo.h"
#include "debug/dbgModelMenu.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSkill142.h"
#include "event/evtAtex.h"
#include "event/evtModelList.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldAutoMap.h"
#include "field/fldCamera.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "quest/qstDraw.h"
#include "quest/qstEditor.h"
#include "quest/qstTopMenu.h"
#include "system/sysBoot.h"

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
        entry->size = 0;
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

#ifdef NON_MATCHING
/* 4 real diffs: heap count and entry block stores trade slots in both reservation tails */
s32 evtAtexLoadDone(evtAtexLoadDoneWorkB_t *bnp, evtAtexLoadDoneWork_t *work)
{
    s32 index = bnp->value - 1;
    s32 id;
    s32 size;
    u32 alignedSize;
    evtAtexList_t *list;
    evtAtexList_t *storage;
    evtInitAtexListWorkB_t *first;
    evtInitAtexListWorkB_t *entry;
    u8 *dest;
    s32 i;

    if (work->state != 1) {
        fileBnpFreeEntry(index);
        return 0;
    }

    id = work->id;
    size = fileBnpGetEntrySize(index);
    storage = evtAtexListPtr;
    list = evtAtexList;
    alignedSize = (u32)size + 3;
    first = storage->entries;
    alignedSize &= ~3U;
    entry = first;
    for (i = 0; i < 4; i++, entry++) {
        if (entry->flag == 0) {
            break;
        }
    }

    if ((u32)list->heapLeft < alignedSize) {
        dest = evtAtexListPtr->heapBuf;
        list->heapLeft = sizeof(list->heapBuf);
        list->heap = dest;
        i = 4;
        do {
            if (first->flag == 0) {
                first->id = (u16)-1;
                first->block = NULL;
                first->size = 0;
            } else if (evtAtexListPtr->heapBuf != (u8 *)first->block) {
                s32 delta;

                u8 *heap;

                memcpy(list->heap, first->block, first->size);
                list->heapLeft -= first->size;
                heap = list->heap;
                delta = ((u8 *)first->block - heap) & ~3;
                first->block = (evtAtexFile_t *)heap;
                first->data = (s16 *)((u8 *)first->data - delta);
                list->heap = heap + first->size;
            }
            first++;
        } while (--i != 0);
    }
    dest = list->heap;
    entry->size = alignedSize;
    list->heapLeft -= alignedSize;
    list->heap = dest + alignedSize;
    entry->flag = 1;
    entry->id = id;
    work->data = entry->block = (evtAtexFile_t *)dest;
    memcpy(dest, fileBnpGetEntry(index), size);
    fileBnpFreeEntry(index);
    return 0;
}
#else
INCLUDE_ASM(evtAtexLoadDone);
#endif

INCLUDE_ASM(evtAtexStopById);

#ifdef NON_MATCHING
/* 191 of 192 words differ: compiles with proto_fixes (mapGetModelRec returns evtDrawWork_t *, fldMdlGetWaitStateUpdate takes evtDrawWork_t *); 188 vs 192 words, frame 64 vs 80 (retail keeps list ptr in a stack local, cur on stack); casts only for variable-size record walk */
void evtAtexStopByIdUpdate(void)
{
    evtAtexList_t *list = evtAtexList;
    evtAtexNode_t *cur;
    void *prev = list;
    s16 *data;
    evtAtexRecord_t *rec;
    evtAtexArg_t *arg;
    evtDrawWork_t *model;
    s32 count;
    s32 i;
    s32 kind;
    s32 opt;
    s32 size;

    for (cur = list->head; cur != NULL; prev = cur, cur = cur->next) {
        data = cur->entry->data;
        count = data[1];
        rec = (evtAtexRecord_t *)(data + 4);
        for (i = 0; i != count; i++) {
            arg = &rec->arg;
            model = mapGetModelRec(rec->model - 1);
            kind = rec->flags & 0xF;
            opt = rec->flags >> 4;
            if (kind == 7) {
                dbgClearCameraModeSet();
                cur->flag = 1;
                if (opt & 4) {
                    arg = (evtAtexArg_t *)(rec + 1);
                    dbgClearCameraModeUpdate(rec->arg.w[0], rec->arg.w[1], rec->arg.w[2], rec->arg.w[3], rec->arg.w[4], rec->arg.w[5], opt & 2);
                }
                if (opt & 8) {
                    dbgClearCameraModeSetB(arg->w[0], opt & 2);
                }
            } else if (kind == 1) {
                if (opt & 2) {
                    fldMdlGetWaitStateProc(model, rec->arg.h[0], rec->arg.h[2], rec->arg.h[4], opt & 1);
                    arg = (evtAtexArg_t *)&rec->arg.h[6];
                }
                if (opt & 4) {
                    mapGetBgGridSizeProc(model, arg->h[0], arg->h[1], arg->h[2], opt & 1);
                    arg = (evtAtexArg_t *)&arg->w[2];
                }
                if (opt & 8) {
                    fldMdlGetWaitStateUpdate(model, arg->w[0], arg->w[1], arg->w[2], opt & 1);
                }
            } else if (kind == 8) {
                if (opt == 0) {
                    model->flags |= 1;
                } else if (opt == 1) {
                    model->flags &= ~1;
                }
            } else if (kind == 12) {
                evtModelListAdd(rec->model - 1);
                evtModelListSetPos(rec->model - 1, rec->arg.h[0], rec->arg.h[1], rec->arg.h[2]);
            }
            size = rec->size;
            rec = (evtAtexRecord_t *)((char *)rec + 4 * size);
        }
        cur->entry->data += 2 * data[0];
        cur->frame++;
        if (cur->frame >= cur->total) {
            if (cur->mode == 1) {
                cur->frame = 1;
                cur->total = cur->entry->block->total;
                cur->entry->data = &cur->entry->block->count + 2 * cur->entry->block->count;
            } else {
                cur->entry->flag = 0;
                *cur->owner = 3;
                cur->entry = NULL;
                evtPoolFree(&cur, &list->tail, &list->free, prev, 20);
            }
        }
    }
}
#else
INCLUDE_ASM(evtAtexStopByIdUpdate);
#endif

INCLUDE_ASM(evtAtexAlloc);
