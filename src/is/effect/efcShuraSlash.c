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

s32 efc4ShuraSlashInitModel(efcObj_t *obj)
{
    efcSlot_t *slot;
    s16 index;
    s32 tpage;
    s16 clut;

    slot = efc4ShuraSlashSlot;
    tpage = ((slot->tpageY & 0x100) >> 4) | ((slot->tpageX & 0x3FF) >> 6) | ((slot->tpageY & 0x200) << 2) | 0xC0;
    clut = (slot->clutY << 6) | ((slot->clutX >> 4) & 0x3F);
    obj->slot = slot;
    index = btlDebugFuncTableProcId0(slot->valueB, slot->ptrC, tpage, clut, efc4ShuraSlashBurst, 0);
    obj->sprObjB = index;
    btlCheckEffectSlotUsedSet(index);
    return 0;
}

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
