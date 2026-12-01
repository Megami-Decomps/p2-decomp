#include "common.h"
#include "effect/efcAnotherDimension.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"

INCLUDE_ASM(efcSkillAnotherDimension);
INCLUDE_ASM(efcAnotherDimensionInitHit);
INCLUDE_ASM(efcAnotherDimensionUpdateHit);

#ifdef NON_MATCHING
/* 64 of 68 words differ: SLOBYTE/SHIBYTE are not macros here (jal calls): use (s8)unit and (s8)(unit>>8); rec address is rec[16*index+group] per asm (lh 4 times 1088); register order and return path still differ */
s32 efcAnotherDimensionInitTarget(efcDimensionTarget_t *a1)
{
    efcRec44_t *rec;
    efcRec44_t *v4;
    s32 unit_low;
    s32 v6;
    s32 unit_high;
    sprObj_t *obj;
    frmUnit_t *v10;
    frmSprObj_t *subSprObj;
    s32 v12;

    rec = efcAnotherDimensionSys->rec;
    a1->anotherDimensionSlotCur = efcAnotherDimensionSlotCur;
    v4 = &rec[16 * efcAnotherDimensionSlotCur->index + efcAnotherDimensionSlotCur->group];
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
