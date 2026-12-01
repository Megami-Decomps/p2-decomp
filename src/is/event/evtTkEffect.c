#include "common.h"
#include "battle/btlOrder.h"
#include "dungeon/cmbMap.h"
#include "event/evtModelList.h"
#include "event/evtTkEffect.h"
#include "gte/gteMatrix.h"
#include "lib/libc/libc.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"

#ifdef NON_MATCHING
/* 9 of 32 words differ: header ok now; only constant register choice/store scheduling differs (li -1 / 320 in v1/v0); tried J-first, D-first */
void evtTkEffectPoolInit(evtTkEffectPool_t *a1)
{
    evtTkEffectPoolArg = (s32)a1;
    evtTkEffectPool = a1;
    a1->pool = evtPoolInit(a1->nodes, 0x300, 24);
    a1->valueD = 320;
    a1->valueJ = -1;
    a1->valueE = 256;
    a1->valueG = 490;
    a1->valueI = a1->bufI;
    a1->valueH = a1->bufH;
    a1->head = NULL;
    a1->tail = (evtTkEffectNode_t *)a1;
    a1->valueF = 0;
}
#else
INCLUDE_ASM(evtTkEffectPoolInit);
#endif

#ifdef NON_MATCHING
/* 99 of 122 words differ: nonmatch 37: uses evtTkEffectNode_t/evtTkEffectPool_t now in header; loop invariant regs (fldCharaSprPool s6 vs s7, &otz) allocated in a different order; if/else vs switch tried */
void evtDrawTkEffects(void)
{
    evtTkEffectPool_t *pool = evtTkEffectPool;
    s16 scale = dbgCameraMode.fldCameraUpdateValueB;
    evtTkEffectNode_t *prev = (evtTkEffectNode_t *)pool;
    evtTkEffectNode_t *cur;
    s16 xy[2];
    s32 flag;
    s32 otz;

    for (cur = pool->head; cur != NULL; prev = cur, cur = cur->next) {
        sprObj_t *obj = &fldCharaSprPool->obj[cur->sprIndex];

        gteRtpsMapClip(cur->x, cur->y, cur->z);
        gte_stsxy(xy);
        gte_stflg(&flag);
        gte_stszotz(&otz);
        otz = otz * 4 - 8;
        obj->x = xy[0];
        obj->y = xy[1];
        obj->prio = otz;
        obj->scale = scale;
        if (obj->frame >= obj->sprAnimEntry->frameCount - 1) {
            if (cur->state == 0) {
                cur->flags |= 2;
            } else if (cur->state == 1) {
                obj->sprAnimEntryIndex = -1;
                sprObjSetAnim(cur->sprIndex, 0, otz);
            }
        }
        if (cur->flags & 2) {
            *cur->owner = 3;
            sprObjFree(cur->sprIndex);
            evtPoolFree(&cur, &pool->tail, &pool->pool, prev, sizeof(evtTkEffectNode_t));
        }
    }
}
#else
INCLUDE_ASM(evtDrawTkEffects);
#endif

INCLUDE_ASM(evtTkEffectFind);

#ifdef NON_MATCHING
/* 106 of 108 words differ: retest */
s32 evtTkEffectLoadFile(evtTkEffectLoadFileWorkB_t *a1, evtTkEffectLoadFileWork_t *a2)
{
    evtTkEffectPool_t *pool;
    u16 *clut;
    void *tex;
    char *gim;
    size_t size[4];

    pool = evtTkEffectPool;
    switch (a1->state) {
    case 1:
        a2->state = (s32)pool->valueI;
        memcpy(pool->valueI, fileBnpGetEntry(0), fileBnpGetEntrySize(0));
        fileBnpFreeEntry(0);
        break;
    case 2:
        a2->state = (s32)pool->valueH;
        memcpy(pool->valueH, fileBnpGetEntry(1), fileBnpGetEntrySize(1));
        fileBnpFreeEntry(1);
        break;
    case 3:
        fileBnpFreeEntry(2);
        break;
    case 4:
        fileBnpFreeEntry(3);
        break;
    case 5:
        a2->state = (pool->valueE << 16) | (u16)pool->valueD;
        break;
    case 6:
        a2->state = (pool->valueG << 16) | pool->valueF;
        tex = fileBnpGetEntry(4);
        clut = fileBnpGetEntry(5);
        gim = sysCreateGimAlloc(tex, 0x100, 0x100, clut, 256, 1, size);
        drawLoadPicture(16 * (pool->valueE / 256) + pool->valueD / 64 + 242, gim, size[0]);
        sysMemFree(gim);
        fileBnpFreeEntry(4);
        fileBnpFreeEntry(5);
        break;
    default:
        return 0;
    }
    return 0;
}
#else
INCLUDE_ASM(evtTkEffectLoadFile);
#endif

INCLUDE_ASM(evtTkEffectStartLoad);
INCLUDE_ASM(evtTkEffectStart);
INCLUDE_ASM(evtTkEffectStop);

void evtTkEffectLoad(s32 index, u8 *a2)
{
    u32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s16 *v7;

    v2 = evtTkEffectBuf[index][1];
    v3 = evtTkEffectFileOffsetTable[2 * index];
    v4 = v2 + 2047;
    v5 = v2 + 4094;
    if (v4 < 0) {
        v4 = v5;
    }
    evtTkEffectPool->valueJ = index;
    evtTkEffectLoadFlagB[3] = 6;
    evtTkEffectLoadFlagB[2] = v4 >> 11;
    evtTkEffectLoadFlagB[1] = 0;
    evtTkEffectLoadFlagB[0] = 0;
    v7 = evtTkEffectBnpTable[index];
    fileBnpStartLoadAt(18, v7, evtTkEffectLoadFile, v3 / 2048);
    fileBnpLoadWait();
    *a2 = 3;
}

INCLUDE_ASM(evtTkEffectCreate);

#ifdef NON_MATCHING
/* 2 of 13 words differ: only the symbol differs: asm names global btlMemberRecTable (== fldLocation.btlMemberRecTable) */
sysGameRec_t *fldGetMemberRec(s16 a1)
{
    sysGameRec_t *rec;
    s32 i;

    rec = fldLocation.btlMemberRecTable;
    for (i = 0; i < 6; i++) {
        if (rec->id == a1) {
            return rec;
        }
        rec++;
    }
    return NULL;
}
#else
INCLUDE_ASM(fldGetMemberRec);
#endif
