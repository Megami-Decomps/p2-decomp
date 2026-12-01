#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcTetraja.h"
#include "system/sysBoot.h"

INCLUDE_ASM(efcSkillTetraja);

#ifdef NON_MATCHING
/* 31 of 48 words differ: retest */
s32 efcTetrajaInitModel(efcTetrajaModel_t *a1)
{
    s32 valueB = efcTetrajaModelSlotCur->valueB;
    u32 *ptrC = (u32 *)efcTetrajaModelSlotCur->ptrC;
    s32 v4 = ((efcTetrajaModelSlotCur->tpageY & 0x100) >> 4)
           | ((u16)efcTetrajaModelSlotCur->tpageX >> 6) & 0xF
           | (4 * (efcTetrajaModelSlotCur->tpageY & 0x200));
    s16 v5 = (efcTetrajaModelSlotCur->clutY << 6) | ((u32)efcTetrajaModelSlotCur->clutX >> 4) & 0x3F;
    s32 *v6 = &efcTetrajaSys->pool + 272 * efcTetrajaModelSlotCur->group + 17 * efcTetrajaModelSlotCur->index;
    s16 v7;

    a1->modelSlotCur = (s32)efcTetrajaModelSlotCur;
    v7 = btlDebugFuncTableProcId0(valueB, ptrC, v4 | 0xC0, v5, v6 + 3, 0);
    a1->index = v7;
    btlCheckEffectSlotUsedSet(v7);
    return 0;
}
#else
INCLUDE_ASM(efcTetrajaInitModel);
#endif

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
