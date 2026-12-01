#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcAtomicBufula.h"
#include "lib/crt/crt0.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"

INCLUDE_ASM(efcAtomicBufulaInitCore_372);

s32 efcAtomicBufulaUpdateCore_372(efcGarulaUpdateCore376Work_t *a1)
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
    ((void (*)(sprObj_t *, s32 *, u32))efcAtomicBufulaSys_372->checkRunningNop)(
        p, efcAtomicBufulaBlast_372, 0);
    return 0;
}

INCLUDE_ASM(efcAtomicBufulaInitShard_372);
INCLUDE_ASM(efcAtomicBufulaUpdateShard_372);
INCLUDE_ASM(efcAtomicBufulaInitBlast_372);

#ifdef NON_MATCHING
/* 40 of 48 words differ: register order: retail keeps obj in s0 and p_serial in s1; goto form and structured form (loop under && check) both differ by register allocation (40 and 47 words) */
s32 efcAtomicBufulaUpdateBlast_372(efcObj_t *obj)
{
    utlPool_t *p_serial;
    s16 frame;
    utlPool_t *p_index;
    s32 i;
    s32 v6;
    s32 v8;

    p_serial = (utlPool_t *)&obj[2].hdr.serial;
    frame = obj->hdr.frame;
    efcAtomicBufulaBlast_372 = (s32)&obj[18].atomicBufulaBlast371;
    if ((u16)(frame - 2) >= 0xA)
        goto LABEL_7;
    if ((((u8)frame ^ 1) & 1) != 0) {
        for (i = 2; ; --i) {
            utlPoolAlloc(p_serial);
            if (!i)
                break;
        }
LABEL_7:
        p_index = (utlPool_t *)&obj->index;
        goto LABEL_8;
    }
    p_index = (utlPool_t *)&obj->index;
LABEL_8:
    utlPoolUpdate(p_index);
    utlPoolUpdate(p_serial);
    if (utlPoolCount(p_index))
        return 0;
    v8 = utlPoolCount(p_serial);
    v6 = -1;
    if (v8)
        return 0;
    return v6;
}
#else
INCLUDE_ASM(efcAtomicBufulaUpdateBlast_372);
#endif

INCLUDE_ASM(efcSkillAtomicBufula_372);
INCLUDE_ASM(efcAtomicBufulaInitCore_373);

s32 efcAtomicBufulaUpdateCore_373(efcAtomicBufulaUpdateCore373Work_t *a1)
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
    ((void (*)(sprObj_t *, s32 *, u32))efcAtomicBufulaSys_373->checkRunningNop)(
        p, efcAtomicBufulaBlast_373, 0);
    return 0;
}

INCLUDE_ASM(efcAtomicBufulaInitShard_373);
INCLUDE_ASM(efcAtomicBufulaUpdateShard_373);
INCLUDE_ASM(efcAtomicBufulaInitBlast_373);
INCLUDE_ASM(efcAtomicBufulaUpdateBlast_373);
INCLUDE_ASM(efcSkillAtomicBufula_373);
