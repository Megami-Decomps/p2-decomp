#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcAtomicBufula.h"
#include "lib/crt/crt0.h"
#include "section/bss_0001.h"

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
INCLUDE_ASM(efcAtomicBufulaUpdateBlast_372);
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
