#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcItemSoma.h"

INCLUDE_ASM(efcSkillR_427);
INCLUDE_ASM(efcRInitModel_427);

s32 efcRUpdateModel_427(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRUpdateModelProcF);
INCLUDE_ASM(efcRHitMainProcB);
INCLUDE_ASM(efcRHitMain_427);
INCLUDE_ASM(efcRInitShard_427);
INCLUDE_ASM(efcREmitParticle_427);
INCLUDE_ASM(efcRUpdateShard_427);
INCLUDE_ASM(efcRInitSprite_428);
INCLUDE_ASM(efcRUpdateSprite_428);
INCLUDE_ASM(efcSkillR_428);
INCLUDE_ASM(efcItemTranquilizerInitSprite);
INCLUDE_ASM(efcItemTranquilizerUpdateSprite);
INCLUDE_ASM(efcItemTranquilizer);
INCLUDE_ASM(efcItemEnergyDrinkInitSprite);
INCLUDE_ASM(efcItemEnergyDrinkUpdateSprite);
INCLUDE_ASM(efcItemEnergyDrink);
INCLUDE_ASM(efcItemOhnusaInitSprite);
INCLUDE_ASM(efcItemOhnusaUpdateSprite);
INCLUDE_ASM(efcItemOhnusa);
INCLUDE_ASM(efcItemMiracleSodaDrawTarget);
INCLUDE_ASM(efcItemMiracleSodaInitTarget);
INCLUDE_ASM(efcItemMiracleSoda);
INCLUDE_ASM(efcItemMiracleSodaUpdateTarget);
INCLUDE_ASM(efcItemSoma);
INCLUDE_ASM(efcItemSomaDrawTarget);
INCLUDE_ASM(efcItemSomaInitTarget);
INCLUDE_ASM(efcItemSomaHitMain);
INCLUDE_ASM(efcItemSomaUpdateTarget);
INCLUDE_ASM(efcItemMuscleDrinkInitModel);
INCLUDE_ASM(efcItemMuscleDrink);
INCLUDE_ASM(efcItemMuscleDrinkUpdateModel);
INCLUDE_ASM(efcItemBacchusDrinkInitModel);
INCLUDE_ASM(efcItemBacchusDrink);
INCLUDE_ASM(efcItemBacchusDrinkUpdateModel);
INCLUDE_ASM(efcItemSpiritRibInitModel);
INCLUDE_ASM(efcItemSpiritRib);
INCLUDE_ASM(efcItemSpiritRibUpdateModel);
