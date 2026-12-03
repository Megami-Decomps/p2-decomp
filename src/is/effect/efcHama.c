#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcHama.h"
#include "system/sysBoot.h"

INCLUDE_ASM(efcSkillSonicWave);

#ifdef NON_MATCHING
/* 42 of 52 words differ: loads to locals before a1->slot store (retail stores after all loads); still 42: retail keeps a1 in s0 for the sw and loads valueB straight into a0, ours stores via a0 and moves valueB from v0; inline args give early sw (39) */
s32 efcHamaInitModel(efcHamaModel_t *a1)
{
    efcSlot_t *slot = efcHamaSlotCurB;
    efcSlot_t *cur = efcHamaSlotCur;
    s32 tpage = ((slot->tpageY & 0x100) >> 4) | ((slot->tpageX >> 6) & 0xF) | ((slot->tpageY & 0x200) << 2);
    efcRec44P4_t **rec = &(efcHamaTrailSys->rec[cur->group] + cur->index)->efcRec44P4;
    s16 clut = (slot->clutY << 6) | ((slot->clutX >> 4) & 0x3F);
    btlEffectNodeMatrixArgB_t *valueB = slot->valueB;
    s32 *ptrC = slot->ptrC;
    s16 index;

    a1->slot = (s32)cur;
    index = btlDebugFuncTableProcId0(valueB, (u32 *)ptrC, tpage | 0xC0, clut, rec, 0);
    a1->scale = index;
    btlCheckEffectSlotUsedSet(index);
    a1->sprObj = 4096;
    return 0;
}
#else
INCLUDE_ASM(efcHamaInitModel);
#endif

s32 efcHamaUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcHamaInitTrail);
INCLUDE_ASM(efcHamaUpdateTrail);
INCLUDE_ASM(efcSkillHama);
