#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcMephistopheles.h"

INCLUDE_ASM(efcSkillMephistopheles);
INCLUDE_ASM(efcMephistophelesInitModel);

s32 efcMephistophelesUpdateModel(efcMephistophelesModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcMephistophelesInitSprite);
INCLUDE_ASM(efcMephistophelesUpdateSprite);
INCLUDE_ASM(efcMephistophelesInitShard);
INCLUDE_ASM(efcMephistophelesUpdateShard);
INCLUDE_ASM(efcMephistophelesHitMain);
