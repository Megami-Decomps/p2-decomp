#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcBalzac.h"

INCLUDE_ASM(efcSkillMafui);

s32 efcBalzacInitSprite(efcBalzacSprite_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcBalzacSpriteSlotCur;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcBalzacUpdateSprite);

#ifdef NON_MATCHING
/* 5 of 50 words differ: 5 words: globals form matches head; retail reloads SpriteSlotCur inside the if into v0 and joins at jal; a slot local for that moves slot to a1 (16 off). Tried local, frame local, store orders */
s32 efcSkillBalzac(efcSys_t *sys)
{
    efcBalzacSysB = sys;
    efcBalzacSpriteSlotCur = sys->slotCur;
    efcBalzacSlotCur = sys->slotCur;
    efcBalzacSys = sys;
    if (efcBalzacSlotCur->frame == 0) {
        efcBalzacSys->alloc(32);
        utlPoolInit(efcBalzacSlotCur->pool, 1, 16, efcBalzacInitSprite, efcBalzacUpdateSprite);
        utlPoolAlloc(efcBalzacSpriteSlotCur->pool);
        efcBalzacSys->playSe(0);
    }
    utlPoolUpdate(efcBalzacSpriteSlotCur->pool);
    return utlPoolCount(efcBalzacSpriteSlotCur->pool) != 0;
}
#else
INCLUDE_ASM(efcSkillBalzac);
#endif
