#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcGeisteblitz.h"

INCLUDE_ASM(efcSkillR_156);
INCLUDE_ASM(efcRDrawTarget_156);
INCLUDE_ASM(efcRInitModel_156);
INCLUDE_ASM(efcRInitTarget_156);
INCLUDE_ASM(efcRUpdateTarget_156);
INCLUDE_ASM(efcRHitMain_156);
INCLUDE_ASM(efcRUpdateModel_156);
INCLUDE_ASM(efcGeisteblitzInitSprite);
INCLUDE_ASM(efcSkillGeisteblitz);
INCLUDE_ASM(efcGeisteblitzInitHit);

#ifdef NON_MATCHING
/* 31 of 70 words differ: 32 of 70. Store order: retail stores efcGeisteblitzSys before efcGeisteblitzSlot at the top, ours the reverse. Also the loop reloads slot from its address each pass; the tail utlPoolUpdate/utlPoolCount order differs. Labels func_08AC3E58/E84 are local labels (the precheck listing them as undeclared is wrong). */
s32 efcGeisteblitzHitMain(efcSys_t *a1)
{
    efcSlot_t *slotCur;
    s32 frame;
    s32 *v4;
    efcSlot_t *v5;

    slotCur = a1->slotCur;
    efcGeisteblitzSysCopy = a1;
    frame = slotCur->frame;
    efcGeisteblitzSlotCopy = slotCur;
    efcGeisteblitzSys = efcGeisteblitzSysCopy;
    efcGeisteblitzSlot = slotCur;
    if (!frame) {
        ((void (*)(s32))a1->alloc)(88);
        efcGeisteblitzHitPool = (utlPool_t *)efcGeisteblitzSlot->pool;
        utlPoolInit(efcGeisteblitzHitPool, 3, 24, (s32 (*)(void *))efcGeisteblitzInitHit, (s32 (*)(void *))efcGeisteblitzUpdateHit);
        ((void (*)(u32))efcGeisteblitzSys->playSe)(0);
    }
    v4 = (s32 *)&efcGeisteblitzHitTable;
    efcGeisteblitzHitPool = (utlPool_t *)efcGeisteblitzSlot->pool;
    v5 = efcGeisteblitzSlot;
    do {
        if (v5->frame == *v4++) {
            utlPoolAlloc(efcGeisteblitzHitPool);
        }
        v5 = efcGeisteblitzSlot;
    } while (v4 != (s32 *)efcGeisteblitzTable);
    utlPoolUpdate(efcGeisteblitzHitPool);
    return utlPoolCount(efcGeisteblitzHitPool) != 0;
}
#else
INCLUDE_ASM(efcGeisteblitzHitMain);
#endif

INCLUDE_ASM(efcGeisteblitzEmitParticle);
INCLUDE_ASM(efcGeisteblitzUpdateHit);
INCLUDE_ASM(efcGeisteblitzUpdateSprite);
