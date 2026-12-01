#include "common.h"
#include "battle/btlOrder.h"
#include "event/evtModelList.h"
#include "event/evtTkEffect.h"
#include "gte/gteMatrix.h"
#include "section/bss_0001.h"

INCLUDE_ASM(evtTkEffectPoolInit);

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
INCLUDE_ASM(fldGetMemberRec);
