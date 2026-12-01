#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcFrenzy.h"
#include "lib/crt/crt0.h"
#include "section/bss_0001.h"

INCLUDE_ASM(efcTackleInitModel);

s32 efcTackleUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcTackleInitHit);
INCLUDE_ASM(efcTackleInitMove);
INCLUDE_ASM(efcTackleUpdateMove);
INCLUDE_ASM(efcSkillTackle);
INCLUDE_ASM(efcTackleUpdateHit);
INCLUDE_ASM(efcPhotonCannonInitModel);

s32 efcPhotonCannonUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcPhotonCannonInitSprite);
INCLUDE_ASM(efcSkillPhotonCannon);

s32 efcPhotonCannonInitHit(efcObj_t *obj)
{
  efcSlot_t *v1;
  efcSys_t *v2;

  v1 = efcPhotonCannonSlot;
  v2 = efcPhotonCannonSys;
  obj->slot = efcPhotonCannonSlot;
  ((void (*)(u32, u32))v2->checkRunningNopCB)(v1->group, v1->index);
  return 0;
}

s32 efcPhotonCannonUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcPhotonCannonHitMain);
INCLUDE_ASM(efcPhotonCannonUpdateSprite);
INCLUDE_ASM(efcSkewerRotateVec);
INCLUDE_ASM(efcSkillSkewer);
INCLUDE_ASM(efcSkewerInitHit);
INCLUDE_ASM(efcSkewerInitShard);
INCLUDE_ASM(efcSkewerUpdateShard);
INCLUDE_ASM(efcSkewerHitMain);
INCLUDE_ASM(efcSkewerUpdateHit);

s32 efcFrenzyInitModel(efcObj_t *obj)
{
    efcSlot_t *slot;
    s16 index;
    s32 tpage;
    s16 clut;

    slot = efcFrenzySlot;
    tpage = ((slot->tpageY & 0x100) >> 4) | ((slot->tpageX & 0x3FF) >> 6) | ((slot->tpageY & 0x200) << 2) | 0xC0;
    clut = (slot->clutY << 6) | ((slot->clutX >> 4) & 0x3F);
    obj->slot = slot;
    index = btlDebugFuncTableProcId0(slot->valueB, (u32 *)slot->ptrC, tpage, clut, efcFrenzyBurstMatrix, 0);
    obj->index = index;
    btlCheckEffectSlotUsedSet(index);
    return 0;
}

s32 efcFrenzyUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcFrenzyInitDust);
INCLUDE_ASM(efcFrenzyInitBurst);
INCLUDE_ASM(efcFrenzyUpdateBurst);
INCLUDE_ASM(efcFrenzyInitHideUnit);
INCLUDE_ASM(efcFrenzyUpdateHideUnit);
INCLUDE_ASM(efcSkillFrenzy);

s32 efcFrenzyInitHit(efcObj_t *obj)
{
  efcSlot_t *v1;
  efcSys_t *v2;

  v1 = efcFrenzySlot;
  v2 = efcFrenzySys;
  obj->slot = efcFrenzySlot;
  ((void (*)(u32, u32))v2->checkRunningNopCB)(v1->group, v1->index);
  return 0;
}

s32 efcFrenzyUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcFrenzyHitMain);
INCLUDE_ASM(efcFrenzyUpdateDust);
INCLUDE_ASM(efcBinalStrikeInitModel);

s32 efcBinalStrikeUpdateModel(efcObj_t *obj)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(obj->sprObjB);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

s32 efcBinalStrikeInitSprite(efcMagnadyneHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcBinalStrikeSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

s32 efcBinalStrikeUpdateSprite(efcObj_t *obj)
{
    s32 idx;
    sprObj_t *p;

    idx = obj->sprObjB;
    p = &fldCharaSprPool->obj[idx];
    if (!p->sprObjCreateState || p->sprObjCreateState == 3) {
        sprObjFree(idx);
        return -1;
    }
    ((void (*)(sprObj_t *, efcRec44S24_t *, u32))efcBinalStrikeSys->checkRunningNopB)(
        p, &efcBinalStrikeSys->rec[0][0].efcRec44S24, 0);
    return 0;
}

INCLUDE_ASM(efcBinalStrikeInitFade);
INCLUDE_ASM(efcBinalStrikeUpdateFade);
INCLUDE_ASM(efcBinalStrikeInitVanish);
INCLUDE_ASM(efcBinalStrikeUpdateVanish);
INCLUDE_ASM(efcSkillBinalStrike);

s32 efcBinalStrikeInitHit(efcObj_t *obj)
{
    efcSlot_t *v1;
    efcSys_t *v2;

    v1 = efcBinalStrikeSlot;
    v2 = efcBinalStrikeSys;
    obj->index = 4096;
    obj->slot = v1;
    ((void (*)(s32, s32))v2->checkRunningNopCB)(v1->group, v1->index);
    return 0;
}

s32 efcBinalStrikeUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcBinalStrikeHitMain);
INCLUDE_ASM(efcLastResortInitModel);

s32 efcLastResortUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcLastResortInitSprite);

s32 efcLastResortUpdateSprite(efcObj_t *obj)
{
    s32 idx;
    sprObj_t *p;

    idx = obj->index;
    p = &fldCharaSprPool->obj[idx];
    if (!p->sprObjCreateState || p->sprObjCreateState == 3) {
        sprObjFree(idx);
        return -1;
    }
    efcLastResortSys->checkRunningNopB(p, &efcLastResortSys->rec[0][0].efcRec44S24, NULL);
    return 0;
}

INCLUDE_ASM(efcLastResortInitFade);
INCLUDE_ASM(efcLastResortUpdateFade);
INCLUDE_ASM(efcLastResortInitVanish);
INCLUDE_ASM(efcLastResortUpdateVanish);
INCLUDE_ASM(efcSkillLastResort);
INCLUDE_ASM(efcLastResortInitHit);
INCLUDE_ASM(efcLastResortHitMain);
INCLUDE_ASM(efcLastResortUpdateHit);
