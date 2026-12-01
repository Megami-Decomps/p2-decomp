#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcSkill404.h"

INCLUDE_ASM(efcSkillR_404);
INCLUDE_ASM(efcRInitModel_404);

s32 efcRUpdateModel_404(efcRInitModel404Work_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRHitMain_404);
INCLUDE_ASM(efcRDrawTarget_405);
INCLUDE_ASM(efcRInitTarget_405);
INCLUDE_ASM(efcSkillR_405);
INCLUDE_ASM(efcRUpdateTarget_405);
