#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcFeralClaw.h"

INCLUDE_ASM(efcFeralClawInitModel);

s32 efcFeralClawUpdateModel(efcObj_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcFeralClawInitHit);
INCLUDE_ASM(efcSkillFeralClaw);
INCLUDE_ASM(efcFeralClawUpdateHit);
