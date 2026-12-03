#include "common.h"
#include "effect/efcAnotherDimension.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"

INCLUDE_ASM(efcSkillAnotherDimension);
INCLUDE_ASM(efcAnotherDimensionInitHit);
INCLUDE_ASM(efcAnotherDimensionUpdateHit);

#ifdef NON_MATCHING
/* Register order and return path still differ. */
s32 efcAnotherDimensionInitTarget(efcDimensionTarget_t *a1)
{
    efcSlot_t *slot;
    efcRec44_t *v4;
    s32 unit_low;
    s32 v6;
    s32 unit_high;
    sprObj_t *obj;
    frmUnit_t *v10;
    frmSprObj_t *subSprObj;
    s32 v12;

    slot = efcAnotherDimensionSlotCur;
    a1->anotherDimensionSlotCur = slot;
    v4 = efcAnotherDimensionSys->rec[slot->group] + slot->index;
    unit_low = v4->unit;
    v6 = -1;
    if (unit_low == -1) {
        return v6;
    }
    unit_high = v4->mode;
    if (!unit_high) {
        return v6;
    }
    if (unit_high == 127) {
        return v6;
    }
    v6 = 0;
    obj = fldCharaSprPool->obj;
    v10 = &frmUnitWork->unit[(u8)unit_low];
    subSprObj = v10->sprObj[0].subSprObj;
    v12 = v10->sprObj[0].sprObj->index;
    fldCharaSprPool->obj[v12].flags = fldCharaSprPool->obj[v12].flags & 0xFFFFFC7F | 0x180;
    if (subSprObj == (frmSprObj_t *)-1) {
        return v6;
    }
    obj[subSprObj->index].flags = obj[subSprObj->index].flags & 0xFFFFFC7F | 0x180;
    return 0;
}
#else
INCLUDE_ASM(efcAnotherDimensionInitTarget);
#endif

INCLUDE_ASM(efcAnotherDimensionUpdateTarget);
INCLUDE_ASM(efcAnotherDimensionHitMain);
