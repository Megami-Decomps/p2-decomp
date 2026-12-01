#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcTwinSlash.h"

INCLUDE_ASM(efcTwinSlashInitModel);

s32 efcTwinSlashUpdateModel(efcObj_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcTwinSlashInitHit);
INCLUDE_ASM(efcSkillTwinSlash);
INCLUDE_ASM(efcTwinSlashUpdateHit);
