#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcEclipseMirror.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"

INCLUDE_ASM(efcOmniDimensionDrawTarget);

#ifdef NON_MATCHING
/* 10 of 30 words differ: x/attr union closed; 10 off: seh a0 (needs s16 sprObjCreate, proto_fixes) and tail sched: retail sh valueB before the ofs[1]/ofs[0] loads, gcc hoists loads; tried both store orders */
s32 efcOmniDimensionInitSprite(efcOmniDimensionSprite_t *a1)
{
    efcSlot_t *slot;
    s32 sprObj;

    slot = efcOmniDimensionSlot;
    a1->slot = slot;
    sprObj = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    a1->value = sprObj;
    sprObjSetAnim(sprObj, 0, 0);
    a1->valueB = 5120;
    a1->offsetZ = efcOmniDimensionSpriteOfs[1];
    a1->offset = efcOmniDimensionSpriteOfs[0];
    return 0;
}
#else
INCLUDE_ASM(efcOmniDimensionInitSprite);
#endif

INCLUDE_ASM(efcOmniDimensionUpdateSprite);
INCLUDE_ASM(efcOmniDimensionInitTarget);
INCLUDE_ASM(efcOmniDimensionUpdateTarget);
INCLUDE_ASM(efcSkillOmniDimension);
INCLUDE_ASM(efcEclipseMirrorInitModel);

s32 efcEclipseMirrorUpdateModel(efcObj_t *a1)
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
/* 1 of 40 words differ: 1 off: header gap efcEclipseMirrorMirror_t.index u16 should be s16 (lh as obj index); expected match after the fix */
s32 efcEclipseMirrorInitMirror(efcEclipseMirrorMirror_t *a1)
{
    efcSlot_t *slot;
    s16 index;

    slot = efcEclipseMirrorSlot;
    a1->slot = slot;
    index = sprObjCreate(&slot->tpageX, &slot->clutX, slot->anim, slot->animData);
    a1->index = index;
    sprObjSetAnimPreNopSet(index, 4);
    sprObjSetAnim(a1->index, 1, 0);
    fldCharaSprPool->obj[a1->index].fade = 0;
    a1->scale = 4096;
    a1->vx = 0;
    a1->vy = 0;
    a1->vz = 0;
    return 0;
}
#else
INCLUDE_ASM(efcEclipseMirrorInitMirror);
#endif

INCLUDE_ASM(efcEclipseMirrorUpdateMirror);
INCLUDE_ASM(efcEclipseMirrorUpdateShardSlow);
INCLUDE_ASM(efcEclipseMirrorUpdateShardFast);
INCLUDE_ASM(efcSkillEclipseMirror);
INCLUDE_ASM(efcEclipseMirrorInitHitSprite);
INCLUDE_ASM(efcEclipseMirrorUpdateHitSprite);
INCLUDE_ASM(efcEclipseMirrorHitMain);
INCLUDE_ASM(efcEclipseMirrorInitShardSlow);
INCLUDE_ASM(efcEclipseMirrorInitShardFast);
INCLUDE_ASM(efcTerrorFortuneInitModel);

s32 efcTerrorFortuneUpdateModel(efcObj_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

s32 efcTerrorFortuneInitHit(efcObj_t *obj)
{
  efcSlot_t *v1;
  efcSys_t *v2;

  v1 = efcTerrorFortuneSlot;
  v2 = efcTerrorFortuneSys;
  obj->slot = efcTerrorFortuneSlot;
  ((void (*)(u32, u32))v2->checkRunningNopCB)(v1->group, v1->index);
  return 0;
}

s32 efcTerrorFortuneUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcTerrorFortuneHitMain);
INCLUDE_ASM(efcSkillTerrorFortune);
INCLUDE_ASM(efcDemonicBreathUpdateCloud);
INCLUDE_ASM(efcSkillDemonicBreath);

s32 efcDemonicBreathInitHit(efcObj_t *obj)
{
  efcSlot_t *v1;
  efcSys_t *v2;

  v1 = efcDemonicBreathSlot;
  v2 = efcDemonicBreathSys;
  obj->slot = efcDemonicBreathSlot;
  ((void (*)(u32, u32))v2->checkRunningNopCB)(v1->group, v1->index);
  return 0;
}

s32 efcDemonicBreathUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcDemonicBreathHitMain);
INCLUDE_ASM(efcDemonicBreathInitCloud);
INCLUDE_ASM(efcFireBreathUpdateCloud);
INCLUDE_ASM(efcSkillFireBreath);

s32 efcFireBreathInitHit(efcObj_t *obj)
{
  efcSlot_t *v1;
  efcSys_t *v2;

  v1 = efcFireBreathSlot;
  v2 = efcFireBreathSys;
  obj->slot = efcFireBreathSlot;
  ((void (*)(u32, u32))v2->checkRunningNopCB)(v1->group, v1->index);
  return 0;
}

s32 efcFireBreathUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcFireBreathHitMain);
INCLUDE_ASM(efcFireBreathInitCloud);
INCLUDE_ASM(efcIceBreathUpdateCloud);
INCLUDE_ASM(efcSkillIceBreath);

s32 efcIceBreathInitHit(efcObj_t *obj)
{
  efcSlot_t *v1;
  efcSys_t *v2;

  v1 = efcIceBreathSlot;
  v2 = efcIceBreathSys;
  obj->slot = efcIceBreathSlot;
  ((void (*)(u32, u32))v2->checkRunningNopCB)(v1->group, v1->index);
  return 0;
}

s32 efcIceBreathUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcIceBreathHitMain);
INCLUDE_ASM(efcIceBreathInitCloud);
INCLUDE_ASM(efcPoisonBreathUpdateCloud);
INCLUDE_ASM(efcSkillPoisonBreath);
INCLUDE_ASM(efcPoisonBreathInitHit);

s32 efcPoisonBreathUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcPoisonBreathHitMain);
INCLUDE_ASM(efcPoisonBreathInitCloud);
INCLUDE_ASM(efcMirageBreathUpdateCloud);
INCLUDE_ASM(efcSkillMirageBreath);
INCLUDE_ASM(efcMirageBreathInitHit);

s32 efcMirageBreathUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcMirageBreathHitMain);
INCLUDE_ASM(efcMirageBreathInitCloud);
