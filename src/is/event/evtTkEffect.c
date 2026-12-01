#include "common.h"
#include "battle/btlOrder.h"
#include "event/evtModelList.h"
#include "event/evtTkEffect.h"
#include "gte/gteMatrix.h"
#include "section/bss_0001.h"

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
INCLUDE_ASM(evtTkEffectLoadFile);
INCLUDE_ASM(evtTkEffectStartLoad);
INCLUDE_ASM(evtTkEffectStart);
INCLUDE_ASM(evtTkEffectStop);
INCLUDE_ASM(evtTkEffectLoad);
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
