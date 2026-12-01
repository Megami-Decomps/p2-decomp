#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcIceBlast.h"

INCLUDE_ASM(efcSkillIceBlast);
INCLUDE_ASM(efcIceBlastInitHit);
INCLUDE_ASM(efcIceBlastHitMain);
INCLUDE_ASM(efcIceBlastUpdateHit);
INCLUDE_ASM(efcIceCrushInitModel);

s32 efcIceCrushUpdateModel(efcIceCrushModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillIceCrush);
INCLUDE_ASM(efcIceCrushInitHit);
INCLUDE_ASM(efcIceCrushUpdateHit);
INCLUDE_ASM(efcIceCrushInitShard);
INCLUDE_ASM(efcIceCrushUpdateShard);
INCLUDE_ASM(efcIceCrushHitMain);
