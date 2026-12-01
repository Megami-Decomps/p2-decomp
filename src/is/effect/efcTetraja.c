#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcTetraja.h"

INCLUDE_ASM(efcSkillTetraja);
INCLUDE_ASM(efcTetrajaInitModel);

s32 efcTetrajaUpdateModel(efcTetrajaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

#ifdef NON_MATCHING
/* 23 of 51 words differ: retail loads Pool at the join into v0 then move a0 (not in delay slot) and gives hi(Pool) s0, hi(ModelSlotCur) s1; ours swaps. Tried pool local at join, frame local, if/return 1 */
s32 efcTetrajaHitMain(efcSys_t *sys)
{
    efcSlot_t *slot = sys->slotCur;

    efcTetrajaMainSys = sys;
    efcTetrajaSlotCur = slot;
    efcTetrajaSys = sys;
    efcTetrajaModelSlotCur = slot;
    if (slot->frame == 0) {
        sys->alloc(32);
        efcTetrajaPool = efcTetrajaModelSlotCur->pool;
        utlPoolInit(efcTetrajaPool, 1, 16, efcTetrajaInitModel, efcTetrajaUpdateModel);
        utlPoolAlloc(efcTetrajaPool);
        efcTetrajaSys->playSe(0);
    }
    utlPoolUpdate(efcTetrajaPool);
    return utlPoolCount(efcTetrajaPool) != 0;
}
#else
INCLUDE_ASM(efcTetrajaHitMain);
#endif
