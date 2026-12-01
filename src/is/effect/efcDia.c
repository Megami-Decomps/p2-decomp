#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcDia.h"

INCLUDE_ASM(efcSkillSukukaja);
INCLUDE_ASM(efcSkillTetrakarn);
INCLUDE_ASM(efcTetrakarnHitMain);
INCLUDE_ASM(efcSkillMakarakarn);
INCLUDE_ASM(efcMakarakarnHitMain);
INCLUDE_ASM(efcDiaDrawTarget);
INCLUDE_ASM(efcDiaInitTarget);

#ifdef NON_MATCHING
/* 18 of 49 words differ: 18 of 49 off (14 register-only): retail stores efcDiaSysB before loading the frame and keeps v2 in v0, reloads efcDiaSlotCur in v0 after the if; header return is s32, not BOOL */
s32 efcSkillDia(efcSys_t *a1)
{
    efcSlot_t *slotCur;
    efcSlot_t *v2;
    s32 frame;

    slotCur = a1->slotCur;
    efcDiaSysB = a1;
    v2 = slotCur;
    frame = slotCur->frame;
    efcDiaSlot = slotCur;
    efcDiaSlotCur = slotCur;
    efcDiaSys = a1;
    if (!frame) {
        a1->alloc(40);
        utlPoolInit(efcDiaSlotCur->pool, 1, 24, efcDiaInitTarget, efcDiaUpdateTarget);
        utlPoolAlloc(efcDiaSlotCur->pool);
        efcDiaSys->playSe(0);
        v2 = efcDiaSlotCur;
    }
    utlPoolUpdate(v2->pool);
    return utlPoolCount(efcDiaSlotCur->pool) != 0;
}
#else
INCLUDE_ASM(efcSkillDia);
#endif

INCLUDE_ASM(efcDiaUpdateTarget);
INCLUDE_ASM(efcSkillMedia);
INCLUDE_ASM(efcMediaDrawTarget);
INCLUDE_ASM(efcMediaInitTarget);
INCLUDE_ASM(efcMediaHitMain);
INCLUDE_ASM(efcMediaUpdateTarget);

s32 efcPosumudiInitSprite(efcPosumudiSprite_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcPosumudiSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcPosumudiUpdateSprite);
INCLUDE_ASM(efcSkillPosumudi);

s32 efcKotoludiInitSprite(efcKotoludiSprite_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcKotoludiSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcKotoludiUpdateSprite);
INCLUDE_ASM(efcSkillKotoludi);

s32 efcPatraInitSprite(efcPatraSprite_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcPatraSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcPatraUpdateSprite);
INCLUDE_ASM(efcSkillPatra);

s32 efcMePatraInitSprite(efcMePatraSprite_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcMePatraSpriteSlotCur;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcMePatraUpdateSprite);
INCLUDE_ASM(efcMePatraHitMain);
INCLUDE_ASM(efcSkillMePatra);
