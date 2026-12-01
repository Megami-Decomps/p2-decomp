#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcDarkYoung.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"

INCLUDE_ASM(efcSkillHulaOfMisfortune);

#ifdef NON_MATCHING
/* 4 of 7 words differ: nonmatch 4: retail stores scale (sh 0xC) before value (sw 0x8) and returns 0 between them; gcc puts the sw first in both source orders. Sonnet: try a pointer local for the store order */
s32 efcHulaOfMisfortuneInitHit(efcHulaOfMisfortuneHit_t *a1)
{
    efcSlot_t *v1;

    a1->scale = 4096;
    v1 = efcHulaOfMisfortuneSlot;
    a1->value = (s32)v1;
    return 0;
}
#else
INCLUDE_ASM(efcHulaOfMisfortuneInitHit);
#endif

INCLUDE_ASM(efcHulaOfMisfortuneHitMain);
INCLUDE_ASM(efcHulaOfMisfortuneUpdateHit);
INCLUDE_ASM(efcProphecyInitModel);
INCLUDE_ASM(efcProphecyUpdateModel);
INCLUDE_ASM(efcSkillProphecy);
INCLUDE_ASM(efcProphecyInitHit);
INCLUDE_ASM(efcProphecyHitMain);
INCLUDE_ASM(efcProphecyUpdateHit);
INCLUDE_ASM(efcRInitModel_149);
INCLUDE_ASM(efcRInitSprite_149);
INCLUDE_ASM(efcRUpdateSprite_149);
INCLUDE_ASM(efcSkillR_149);
INCLUDE_ASM(efcRUpdateModel_149);
INCLUDE_ASM(efcRInitModel_150);
INCLUDE_ASM(efcRInitSprite_150);
INCLUDE_ASM(efcRUpdateSprite_150);
INCLUDE_ASM(efcSkillR_150);
INCLUDE_ASM(efcRUpdateModel_150);
INCLUDE_ASM(efcDarkYoungLegendInitModel);

s32 efcDarkYoungLegendUpdateModel(efcYoungLegendModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

#ifdef NON_MATCHING
/* 12 of 43 words differ: 12 off, 9 register-only: header gap objIndex u16 should be s16 (lh); last two stores secondOt/flags swapped (tried flags first: 22 off, scale last: same 12); retest after the header fix */
s32 efcDarkYoungLegendInitSprite(efcDarkYoungLegendSprite_t *a1)
{
    efcSlot_t *slot;
    s16 index;
    btlDrawWork_t *draw;
    sprObj_t *obj;

    slot = efcDarkYoungLegendSlot;
    a1->slot = slot;
    index = sprObjCreate(&slot->tpageX, &slot->clutX, slot->anim, slot->animData);
    a1->objIndex = index;
    sprObjSetAnim(index, 0, 0);
    draw = btlDrawWork;
    obj = &fldCharaSprPool->obj[a1->objIndex];
    obj->firstOt = draw->frameValue;
    obj->secondOt = draw->frameValueB;
    obj->flags |= 0x1000;
    a1->scale = 4096;
    return 0;
}
#else
INCLUDE_ASM(efcDarkYoungLegendInitSprite);
#endif

INCLUDE_ASM(efcDarkYoungLegendUpdateSprite);
INCLUDE_ASM(efcDarkYoungLegendInitFade);
INCLUDE_ASM(efcDarkYoungLegendUpdateFade);

s32 efcDarkYoungLegendInitSprite2(efcYoungLegendSprite2_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcDarkYoungLegendSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 1, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcSkillDarkYoungLegend);
INCLUDE_ASM(efcDarkYoungLegendInitHit);
INCLUDE_ASM(efcDarkYoungLegendHitMain);
INCLUDE_ASM(efcDarkYoungLegendEmitParticle);
INCLUDE_ASM(efcDarkYoungLegendUpdateHit);
INCLUDE_ASM(efcDarkYoungLegendUpdateSprite2);
INCLUDE_ASM(efcDarkMamagnaRotateVec);
INCLUDE_ASM(efcSkillDarkMamagna);

s32 efcDarkMamagnaInitHit(efcDarkMamagnaHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcDarkMamagnaSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcDarkMamagnaInitShard);
INCLUDE_ASM(efcDarkMamagnaUpdateShard);
INCLUDE_ASM(efcDarkMamagnaHitMain);
INCLUDE_ASM(efcDarkMamagnaUpdateHit);
