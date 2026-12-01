#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcNovaKaiser.h"

INCLUDE_ASM(efcSkillHighPressure);
INCLUDE_ASM(efcHighPressureInitModel);

s32 efcHighPressureUpdateModel(efcHighPressureModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcHighPressureInitHitShard);
INCLUDE_ASM(efcHighPressureUpdateHitShard);
INCLUDE_ASM(efcHighPressureUpdateShard);
INCLUDE_ASM(efcHighPressureInitHit);
INCLUDE_ASM(efcHighPressureHitMain);
INCLUDE_ASM(efcHighPressureInitShard);
INCLUDE_ASM(efcHighPressureUpdateHit);
INCLUDE_ASM(efcNovaKaiserDrawSprite);
INCLUDE_ASM(efcNovaKaiserInitModel);

s32 efcNovaKaiserUpdateModel(efcNovaKaiserModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcNovaKaiserInitHit);

s32 efcNovaKaiserInitFade(efcNovaKaiserFade_t *a1)
{
    a1->slotCur = (s32)efcNovaKaiserSlot;
    return 0;
}

INCLUDE_ASM(efcNovaKaiserUpdateFade);
INCLUDE_ASM(efcNovaKaiserInitTarget);
INCLUDE_ASM(efcNovaKaiserInitBurst);
INCLUDE_ASM(efcNovaKaiserUpdateBurst);
INCLUDE_ASM(efcSkillNovaKaiser);
INCLUDE_ASM(efcNovaKaiserUpdateHit);
INCLUDE_ASM(efcNovaKaiserUpdateTarget);
