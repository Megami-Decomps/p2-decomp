#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcIceBlade.h"

INCLUDE_ASM(efcIceBladeInitModel);

s32 efcIceBladeUpdateModel(efcIceBladeModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcIceBladeInitHit);
INCLUDE_ASM(efcSkillIceBlade);
INCLUDE_ASM(efcIceBladeUpdateHit);
