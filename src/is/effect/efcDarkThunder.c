#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcDarkThunder.h"

INCLUDE_ASM(efcSkillDarkThunderInferno);
INCLUDE_ASM(efcDarkThunderInfernoInitSprite);

s32 efcDarkThunderInfernoInitHit(efcDarkThunderInfernoHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcDarkThunderInfernoSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 1, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcDarkThunderInfernoUpdateHit);
INCLUDE_ASM(efcDarkThunderInfernoHitMain);
INCLUDE_ASM(efcDarkThunderInfernoUpdateSprite);
INCLUDE_ASM(efcSkillDarkMalaques);
INCLUDE_ASM(efcDarkMalaquesInitHit);
INCLUDE_ASM(efcDarkMalaquesHitMain);
INCLUDE_ASM(efcDarkMalaquesUpdateHit);
INCLUDE_ASM(efcFaerieWindInitSprite);
INCLUDE_ASM(efcFaerieWindInitShard);
INCLUDE_ASM(efcFaerieWindUpdateShard);
INCLUDE_ASM(efcSkillFaerieWind);
INCLUDE_ASM(efcFaerieWindUpdateSprite);

#ifdef NON_MATCHING
/* 26 of 40 words differ: 26 off: header gap efcBloomModel_t.slot s32 should be efcSlot_t * (s32 store aliases slot->valueB/ptrC so gcc stores first, retail loads first); draft is the matched efcFrenzyInitModel shape; locals before the store reach 29 off (a0 reuse) */
s32 efcUnseasonableBloomInitModel(efcBloomModel_t *a1)
{
    efcSlot_t *slot;
    s16 index;

    slot = efcUnseasonableBloomSlot;
    a1->slot = slot;
    index = btlDebugFuncTableProcId0(slot->valueB, (u32 *)slot->ptrC,
        ((slot->tpageY & 0x100) >> 4) | ((slot->tpageX & 0x3FF) >> 6) | ((slot->tpageY & 0x200) << 2) | 0xC0,
        (slot->clutY << 6) | ((slot->clutX >> 4) & 0x3F), &efcUnseasonableBloomSys->rec[0][0].efcRec44S24.p4, 0);
    a1->scale = index;
    btlCheckEffectSlotUsedSet(index);
    a1->sprObj = 4096;
    return 0;
}
#else
INCLUDE_ASM(efcUnseasonableBloomInitModel);
#endif

INCLUDE_ASM(efcSkillUnseasonableBloom);

s32 efcUnseasonableBloomInitHit(efcObj_t *obj)
{
  efcSlot_t *v1;
  efcSys_t *v2;

  v1 = efcUnseasonableBloomSlot;
  v2 = efcUnseasonableBloomSys;
  obj->slot = efcUnseasonableBloomSlot;
  ((void (*)(u32, u32))v2->checkRunningNopCB)(v1->group, v1->index);
  return 0;
}

s32 efcUnseasonableBloomUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcUnseasonableBloomHitMain);
INCLUDE_ASM(efcUnseasonableBloomUpdateModel);
INCLUDE_ASM(efcFloralProfusionInitModel);
INCLUDE_ASM(efcSkillFloralProfusion);

s32 efcFloralProfusionInitHit(efcFloralProfusionHit_t *a1)
{
  efcSlot_t *v1;
  efcSys_t *v2;

  v1 = efcFloralProfusionSlot;
  v2 = efcFloralProfusionSys;
  a1->slot = efcFloralProfusionSlot;
  ((void (*)(u32, u32))v2->checkRunningNopCB)(v1->group, v1->index);
  return 0;
}

s32 efcFloralProfusionUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcFloralProfusionHitMain);
INCLUDE_ASM(efcFloralProfusionUpdateModel);
INCLUDE_ASM(efcRInitModel_163);
INCLUDE_ASM(efcSkillR_163);
INCLUDE_ASM(efcRInitTrail_163);
INCLUDE_ASM(efcRUpdateTrail_163);
INCLUDE_ASM(efcRInitHit_163);
INCLUDE_ASM(efcRHitMain_163);
INCLUDE_ASM(efcRUpdateHit_163);
INCLUDE_ASM(efcRUpdateModel_163);
INCLUDE_ASM(efcRInitModel_164);

s32 efcRUpdateModel_164(efcRUpdateModel164Work_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillR_164);

s32 efcRInitHit_164(efcObj_t *obj)
{
  efcSlot_t *v1;
  efcSys_t *v2;

  v1 = efcRSlot_164;
  v2 = efcRSys_164;
  obj->slot = efcRSlot_164;
  ((void (*)(u32, u32))v2->checkRunningNopCB)(v1->group, v1->index);
  return 0;
}

s32 efcRUpdateHit_164(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcRHitMain_164);
INCLUDE_ASM(efcSkillRDraw);
INCLUDE_ASM(efcSkillRCalc);
