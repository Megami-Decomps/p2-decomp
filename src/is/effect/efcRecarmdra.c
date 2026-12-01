#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcRecarmdra.h"

INCLUDE_ASM(efcRecarmdraDrawTarget);
INCLUDE_ASM(efcRecarmdraInitModel);

s32 efcRecarmdraUpdateModel(efcRecarmdraModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRecarmdraInitTarget);
INCLUDE_ASM(efcRecarmdraUpdateTarget);
INCLUDE_ASM(efcSkillRecarmdra);
INCLUDE_ASM(efcRecarmdraInitModel2);

s32 efcRecarmdraUpdateModel2(efcRecarmdraModel2_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRecarmdraUpdateModelProc);
INCLUDE_ASM(efcRecarmdraHitMainProc);
INCLUDE_ASM(efcRecarmdraHitMain);
INCLUDE_ASM(efcRecarmdraInitShard);
INCLUDE_ASM(efcRecarmdraEmitParticle);
INCLUDE_ASM(efcRecarmdraUpdateShard);
INCLUDE_ASM(efcTrafuriRotateVec);
INCLUDE_ASM(efcTrafuriInitSprite);
INCLUDE_ASM(efcTrafuriUpdateSprite);
INCLUDE_ASM(efcTrafuriUpdateShardSlow);
INCLUDE_ASM(efcTrafuriInitShardFast);
INCLUDE_ASM(efcTrafuriUpdateShardFast);
INCLUDE_ASM(efcTrafuriInitMove);
INCLUDE_ASM(efcTrafuriUpdateMove);
INCLUDE_ASM(efcSkillTrafuri);
INCLUDE_ASM(efcTrafuriInitShardSlow);
