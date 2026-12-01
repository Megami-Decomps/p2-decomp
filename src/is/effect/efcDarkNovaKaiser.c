#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcDarkNovaKaiser.h"

INCLUDE_ASM(efcSkillR_165);
INCLUDE_ASM(efcDarkNovaKaiserDrawSprite);
INCLUDE_ASM(efcDarkNovaKaiserInitModel);

s32 efcDarkNovaKaiserUpdateModel(efcObj_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcDarkNovaKaiserInitHit);
INCLUDE_ASM(efcDarkNovaKaiserInitFade);
INCLUDE_ASM(efcDarkNovaKaiserUpdateFade);
INCLUDE_ASM(efcDarkNovaKaiserInitTarget);
INCLUDE_ASM(efcDarkNovaKaiserInitBurst);
INCLUDE_ASM(efcDarkNovaKaiserUpdateBurst);
INCLUDE_ASM(efcSkillDarkNovaKaiser);
INCLUDE_ASM(efcDarkNovaKaiserUpdateHit);
INCLUDE_ASM(efcDarkNovaKaiserUpdateTarget);
