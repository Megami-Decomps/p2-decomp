#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcShuraSlash.h"
#include "lib/crt/crt0.h"
#include "section/bss_0001.h"

INCLUDE_ASM(efcLightSmasherInitModel);

s32 efcLightSmasherUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcLightSmasherInitHit);
INCLUDE_ASM(efcSkillLightSmasher);
INCLUDE_ASM(efcLightSmasherUpdateHit);
INCLUDE_ASM(efc4ShuraSlashInitModel);

s32 efc4ShuraSlashUpdateModel(efc4ShuraSlashModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efc4ShuraSlashInitSprite);
INCLUDE_ASM(efc4ShuraSlashUpdateSprite);

s32 efc4ShuraSlashInitSprite2(efc4ShuraSlashSprite2_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efc4ShuraSlashSlot;
  a1->slot = (s32)v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 8, 0);
  a1->scale = 4608;
  return 0;
}

s32 efc4ShuraSlashUpdateSprite2(efc4ShuraSlashSprite2_t *a1)
{
    s32 idx;
    sprObj_t *p;

    idx = a1->sprObj;
    p = &fldCharaSprPool->obj[idx];
    if (!p->sprObjCreateState || p->sprObjCreateState == 3) {
        sprObjFree(idx);
        return -1;
    }
    p->scale = a1->scale;
    ((void (*)(sprObj_t *, s32 *, u32))efc4ShuraSlashSys->checkRunningNop)(
        p, efc4ShuraSlashBurst, 0);
    return 0;
}

INCLUDE_ASM(efc4ShuraSlashInitBurst);
INCLUDE_ASM(efc4ShuraSlashUpdateBurst);
INCLUDE_ASM(efcSkillShuraSlashSet);
INCLUDE_ASM(efcSkillShuraSlashProc);
INCLUDE_ASM(efcSkill4ShuraSlash);
