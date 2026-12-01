#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcRecarm.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"
#include "title/ttlScreen.h"

INCLUDE_ASM(efcRecarmInitModel);

s32 efcRecarmUpdateModel(efcRecarmModel_t *a1)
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
/* 65 of 69 words differ: 64 of 69, same shape as efcAnotherDimensionInitTarget (casts for SLOBYTE/SHIBYTE, rec[16*index+group] by the asm). Left: register order of the slot loads (retail loads index first, then group) and the sprObj store order. */
s32 efcRecarmInitTarget(efcRecarmTarget_t *a1)
{
    efcRec44_t *rec;
    efcRec44_t *v4;
    s32 unit_low;
    s32 v6;
    s32 unit_high;
    sprObj_t *obj;
    frmUnit_t *v10;
    frmSprObj_t *sprObj;
    frmSprObj_t *subSprObj;

    rec = efcRecarmSys->rec;
    a1->slotCur = (s32)efcRecarmSlot;
    v4 = &rec[16 * efcRecarmSlot->index + efcRecarmSlot->group];
    unit_low = (s8)v4->unit;
    v6 = -1;
    if (unit_low == -1) {
        return v6;
    }
    unit_high = (s8)(v4->unit >> 8);
    if (!unit_high) {
        return v6;
    }
    if (unit_high == 127) {
        return v6;
    }
    v6 = 0;
    obj = fldCharaSprPool->obj;
    v10 = &frmUnitWork->unit[(u8)unit_low];
    sprObj = v10->sprObj[0].sprObj;
    v10->scale = 0;
    subSprObj = v10->sprObj[0].subSprObj;
    obj[sprObj->index].flags = obj[sprObj->index].flags & 0xFFFFFC7F | 0x180;
    if (subSprObj == (frmSprObj_t *)-1) {
        return v6;
    }
    obj[subSprObj->index].flags = obj[subSprObj->index].flags & 0xFFFFFC7F | 0x180;
    return 0;
}
#else
INCLUDE_ASM(efcRecarmInitTarget);
#endif

INCLUDE_ASM(efcRecarmUpdateTarget);
INCLUDE_ASM(efcSkillRecarm);

#ifdef NON_MATCHING
/* 10 of 46 words differ: nonmatch 10: store order: retail stores slot before the &x/&attr args and dz before dy; gcc emits dy first for both source orders */
s32 efcRecarmInitShard(efcRecarmShard_t *a1)
{
    struct efcSlot_tag *v2;
    evtInitAtexListWork_t *animData;
    s16 *anim;
    s16 v5;
    s32 serial;

    v2 = efcRecarmSlot;
    animData = efcRecarmSlot->animData;
    anim = (s16 *)efcRecarmSlot->anim;
    a1->slot = efcRecarmSlot;
    v5 = sprObjCreate(&v2->x, &v2->attr, anim, animData);
    a1->sprObj = v5;
    sprObjSetAnim(v5, 0, 0);
    a1->scale = 4096;
    a1->dz = 16;
    a1->dy = -192;
    a1->dx = 0;
    a1->posX = 0;
    serial = a1->hdr.serial;
    a1->posY = ((serial << 10) + sysRand() % 1024 - 512) & 0xFFF;
    a1->posZ = 0;
    return 0;
}
#else
INCLUDE_ASM(efcRecarmInitShard);
#endif

INCLUDE_ASM(efcRecarmEmitParticle);
INCLUDE_ASM(efcRecarmUpdateShard);
