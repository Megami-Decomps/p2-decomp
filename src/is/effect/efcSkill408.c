#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcSkill408.h"

INCLUDE_ASM(efcR_408InitModel);

s32 efcR_408UpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRUpdateModelProcB);
INCLUDE_ASM(efcSkillRProcB);
INCLUDE_ASM(efcSkillR_408);
INCLUDE_ASM(efcRInitShard_408);
INCLUDE_ASM(efcREmitParticle_408);
INCLUDE_ASM(efcRUpdateShard_408);
INCLUDE_ASM(efcR_409InitModel);

s32 efcR_409UpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRUpdateFadeSet);
INCLUDE_ASM(efcR409UpdateFade);
INCLUDE_ASM(efcSkillR_409);
INCLUDE_ASM(efcRInitHit_409);
INCLUDE_ASM(efcRUpdateHit_409);
INCLUDE_ASM(efcRHitMain_409);
INCLUDE_ASM(efcItemMedicineDrawTarget);
INCLUDE_ASM(efcItemMedicineInitTarget);
INCLUDE_ASM(efcItemMedicine);
INCLUDE_ASM(efcItemMedicineUpdateTarget);
INCLUDE_ASM(efcItemFourDEraserDrawTarget);
INCLUDE_ASM(efcItemFourDEraserInitTarget);
INCLUDE_ASM(efcItemFourDEraser);
INCLUDE_ASM(efcItemFourDEraserUpdateTarget);
