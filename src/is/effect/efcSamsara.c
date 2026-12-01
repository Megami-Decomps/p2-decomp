#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcSamsara.h"

INCLUDE_ASM(efcSkillMagicSeal);
INCLUDE_ASM(efcSamsaraInitModel);

s32 efcSamsaraUpdateModel(efcSamsaraModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillSamsara);
INCLUDE_ASM(efcSamsaraInitHit);

s32 efcSamsaraUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcSamsaraHitMain);
INCLUDE_ASM(efcWarCryInitModel);

s32 efcWarCryUpdateModel(efcWarCryModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillWarCry);
INCLUDE_ASM(efcWarCryInitHit);

s32 efcWarCryUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcWarCryHitMain);
