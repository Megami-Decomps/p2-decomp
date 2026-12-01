#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcCrescentMirror.h"

INCLUDE_ASM(efcSkillDiamondDust);
INCLUDE_ASM(efcDiamondDustInitHit);

s32 efcDiamondDustUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcDiamondDustHitMain);
INCLUDE_ASM(efcDiamondDustInitShard);
INCLUDE_ASM(efcDiamondDustEmitParticle);
INCLUDE_ASM(efcDiamondDustUpdateShard);
INCLUDE_ASM(efcCrescentMirrorInitModel);

s32 efcCrescentMirrorUpdateModel(efcCrescentMirrorModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcCrescentMirrorInitMirror);
INCLUDE_ASM(efcCrescentMirrorUpdateMirror);
INCLUDE_ASM(efcCrescentMirrorUpdateShardSlow);
INCLUDE_ASM(efcCrescentMirrorUpdateShardFast);
INCLUDE_ASM(efcSkillCrescentMirror);
INCLUDE_ASM(efcCrescentMirrorInitShard);
INCLUDE_ASM(efcCrescentMirrorUpdateShard);
INCLUDE_ASM(efcCrescentMirrorHitMain);
INCLUDE_ASM(efcCrescentMirrorInitShardSlow);
INCLUDE_ASM(efcCrescentMirrorInitShardFast);
