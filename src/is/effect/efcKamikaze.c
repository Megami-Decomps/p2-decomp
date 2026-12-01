#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcKamikaze.h"
#include "system/sysBoot.h"

INCLUDE_ASM(efcKamikazeInitModel);

s32 efcKamikazeUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcKamikazeInitSprite);
INCLUDE_ASM(efcKamikazeInitMove);
INCLUDE_ASM(efcKamikazeUpdateMove);
INCLUDE_ASM(efcKamikazeInitFade);
INCLUDE_ASM(efcKamikazeUpdateFade);
INCLUDE_ASM(efcKamikazeMoveCameraSet);
INCLUDE_ASM(efcKamikazeMoveCamera);
INCLUDE_ASM(efcSkillKamikaze);

#ifdef NON_MATCHING
/* 19 of 18 words differ: nonmatch: 21 vs 18 words, frame and save order */
s32 efcKamikazeInitHit(efcKamikazeHit_t *a1)
{
  efcSlot_t *v1;
  efcSys_t *v2;

  v1 = efcKamikazeSlot;
  v2 = efcKamikazeSys;
  a1->scale = 4096;
  ((void (*)(s32, s32))v2->checkRunningNopCB)(v1->group, v1->index);
  a1->value = (s32)v1;
  return 0;
}
#else
INCLUDE_ASM(efcKamikazeInitHit);
#endif

s32 efcKamikazeUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcKamikazeHitMain);
INCLUDE_ASM(efcKamikazeUpdateSprite);
INCLUDE_ASM(efcLifeDrainDrawSprite);
INCLUDE_ASM(efcLifeDrainInitHit);
INCLUDE_ASM(efcSkillLifeDrain);
INCLUDE_ASM(efcLifeDrainUpdateHit);
INCLUDE_ASM(efcMegatonInitModel);

s32 efcMegatonUpdateModel(efcMegatonModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcMegatonInitSprite);
INCLUDE_ASM(efcMegatonUpdateSprite);

s32 efcMegatonInitHit(efcMegatonHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcMegatonSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 1, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcMegatonUpdateHit);
INCLUDE_ASM(efcMegatonInitFade);
INCLUDE_ASM(efcMegatonUpdateFade);
INCLUDE_ASM(efcSkillMegaton);
