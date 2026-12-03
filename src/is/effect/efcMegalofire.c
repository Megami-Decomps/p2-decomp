#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcMegalofire.h"
#include "system/sysBoot.h"

INCLUDE_ASM(efcBlazingBurstRotateVec);
INCLUDE_ASM(efcBlazingBurstInitSprite);
INCLUDE_ASM(efcBlazingBurstInitShard);
INCLUDE_ASM(efcBlazingBurstUpdateShard);
INCLUDE_ASM(efcSkillBlazingBurst);
INCLUDE_ASM(efcBlazingBurstUpdateSprite);

s32 efcMegalofireUpdateModel(efcMegalofireModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillMegalofire);
INCLUDE_ASM(efcMegalofireInitSprite);
INCLUDE_ASM(efcMegalofireInitTarget);
INCLUDE_ASM(efcMegalofireUpdateTarget);
INCLUDE_ASM(efcMegalofireHitMain);
INCLUDE_ASM(efcMegalofireInitModel);
INCLUDE_ASM(efcMegalofireUpdateSprite);

#ifdef NON_MATCHING
/* 11 of 37 words differ: x/attr closed (tpage/clut s16 view); 11 off, 6 reg-only: tpageX/tpageY regs swapped (v0/t0) and lw a1 ptrC scheduled early; tried getTPage macro order, x term first, clut first, inline args (worse); valueB/ptrC locals before slot store needed */
s32 efcMaelstromInitModel(efcMaelstromModel_t *a1)
{
    efcSlot_t *slot;
    btlEffectNodeMatrixArgB_t *valueB;
    s32 *ptrC;
    s32 tpage;
    s32 clut;
    s32 index;

    slot = efcMaelstromSlot;
    valueB = slot->valueB;
    ptrC = slot->ptrC;
    tpage = (1 << 7) | (2 << 5) | ((slot->tpageY & 0x100) >> 4) | ((slot->tpageX & 0x3FF) >> 6) | ((slot->tpageY & 0x200) << 2);
    clut = (slot->clutY << 6) | ((slot->clutX >> 4) & 0x3F);
    a1->slot = slot;
    index = btlDebugFuncTableProcId0(valueB, ptrC, tpage, clut, &efcMaelstromWork, 0);
    a1->index = index;
    btlCheckEffectSlotUsedSet(index);
    return 0;
}
#else
INCLUDE_ASM(efcMaelstromInitModel);
#endif

s32 efcMaelstromUpdateModel(efcMaelstromModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillMaelstrom);

s32 efcMaelstromInitHit(efcMaelstromHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcMaelstromSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcMaelstromInitTarget);
INCLUDE_ASM(efcMaelstromUpdateTarget);
INCLUDE_ASM(efcMaelstromHitMain);
INCLUDE_ASM(efcMaelstromUpdateHit);

s32 efcHeavyRainInitSprite(efcHeavyRainSprite_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcHeavyRainSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcHeavyRainInitLight);
INCLUDE_ASM(efcHeavyRainUpdateLight);
INCLUDE_ASM(efcSkillHeavyRain);
INCLUDE_ASM(efcHeavyRainUpdateSprite);

s32 efcBaneSplashUpdateModel(efcBaneSplashModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillBaneSplash);
INCLUDE_ASM(efcBaneSplashInitSprite);

s32 efcBaneSplashInitHit(efcSlotElem_t *elem)
{
    elem->slot = efcBaneSplashSlot;
    return -1;
}

INCLUDE_ASM(efcBaneSplashUpdateUnit);
INCLUDE_ASM(efcBaneSplashHitMain);
INCLUDE_ASM(efcBaneSplashInitModel);
INCLUDE_ASM(efcBaneSplashUpdateSprite);
