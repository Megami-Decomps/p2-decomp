#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcLastQuake.h"
#include "lib/crt/crt0.h"
#include "section/bss_0001.h"

INCLUDE_ASM(efcSkillMaxiTempest);
INCLUDE_ASM(efcMaxiTempestInitSprite);
INCLUDE_ASM(efcMaxiTempestHitMain);
INCLUDE_ASM(efcMaxiTempestUpdateSprite);
INCLUDE_ASM(efcDragonFlightInitSprite);
INCLUDE_ASM(efcSkillDragonFlight);
INCLUDE_ASM(efcDragonFlightUpdateSprite);
INCLUDE_ASM(efcNightmareStormRotateVec);

s32 efcNightmareStormInitModel(efcObj_t *obj)
{
    efcSlot_t *slot;
    s16 index;
    s32 tpage;
    s16 clut;

    slot = efcNightmareStormSlot;
    tpage = ((slot->tpageY & 0x100) >> 4) | ((slot->tpageX & 0x3FF) >> 6) | ((slot->tpageY & 0x200) << 2) | 0xC0;
    clut = (slot->clutY << 6) | ((slot->clutX >> 4) & 0x3F);
    obj->slot = slot;
    index = btlDebugFuncTableProcId0(slot->valueB, (u32 *)slot->ptrC, tpage, clut, &efcNightmareStormCenter, 0);
    obj->sprObjB = index;
    btlCheckEffectSlotUsedSet(index);
    return 0;
}

s32 efcNightmareStormUpdateModel(efcObj_t *obj)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(obj->sprObjB);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcNightmareStormUpdateRing);
INCLUDE_ASM(efcNightmareStormInitBurst);
INCLUDE_ASM(efcNightmareStormUpdateBurst);
INCLUDE_ASM(efcSkillNightmareStorm);
INCLUDE_ASM(efcNightmareStormInitLift);
INCLUDE_ASM(efcNightmareStormUpdateLift);
INCLUDE_ASM(efcNightmareStormHitMain);
INCLUDE_ASM(efcNightmareStormInitRing);
INCLUDE_ASM(efcLastQuakeRotateVec);
INCLUDE_ASM(efcLastQuakeDrawSprite);
INCLUDE_ASM(efcLastQuakeInitModel);

s32 efcLastQuakeUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcLastQuakeUpdateRock);
INCLUDE_ASM(efcLastQuakeInitShake);
INCLUDE_ASM(efcLastQuakeUpdateShake);
INCLUDE_ASM(efcSkillLastQuake);
INCLUDE_ASM(efcLastQuakeUpdateDebris);

s32 efcLastQuakeInitHit(efcObj_t *obj)
{
    efcSlot_t *v1;
    efcSys_t *v2;

    v1 = efcLastQuakeSlot;
    v2 = efcLastQuakeSys;
    obj->slot = efcLastQuakeSlot;
    ((void (*)(u32, u32))v2->checkRunningNopCB)(v1->group, v1->index);
    return -1;
}

INCLUDE_ASM(efcLastQuakeHitMain);
INCLUDE_ASM(efcLastQuakeInitRock);
INCLUDE_ASM(efcLastQuakeInitDebris);
INCLUDE_ASM(efcLastQuakeUpdateHit);
INCLUDE_ASM(efcBoulderSmashRotateVec);
INCLUDE_ASM(efcBoulderSmashInitRock);
INCLUDE_ASM(efcBoulderSmashInitShard);
INCLUDE_ASM(efcBoulderSmashUpdateShard);
INCLUDE_ASM(efcSkillBoulderSmash);
INCLUDE_ASM(efcBoulderSmashUpdateRock);
INCLUDE_ASM(efcCraggyFangRotateVec);
INCLUDE_ASM(efcCraggyFangInitRock);

s32 efcCraggyFangUpdateShard(efcObj_t *obj)
{
    s32 idx;
    sprObj_t *p;

    idx = obj->sprObjB;
    p = &fldCharaSprPool->obj[idx];
    if (!p->sprObjCreateState || p->sprObjCreateState == 3) {
        sprObjFree(idx);
        return -1;
    }
    p->scale = obj->index;
    ((void (*)(sprObj_t *, efcCraggyFangBurst_t *, s32 *))efcCraggyFangSys->checkRunningNop)(
        p, efcCraggyFangRec, &obj->sprObj);
    return 0;
}

INCLUDE_ASM(efcCraggyFangUpdateFang);
INCLUDE_ASM(efcSkillCraggyFang);
INCLUDE_ASM(efcCraggyFangInitHitRock);
INCLUDE_ASM(efcCraggyFangInitHitShard);
INCLUDE_ASM(efcCraggyFangUpdateHitShard);
INCLUDE_ASM(efcCraggyFangHitMain);
INCLUDE_ASM(efcCraggyFangInitShard);
INCLUDE_ASM(efcCraggyFangInitFang);
INCLUDE_ASM(efcCraggyFangEmitBurst);
INCLUDE_ASM(efcCraggyFangUpdateHitRock);
INCLUDE_ASM(efcCraggyFangUpdateRock);
