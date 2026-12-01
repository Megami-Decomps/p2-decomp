#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcSuperMegido389.h"
#include "lib/crt/crt0.h"
#include "section/bss_0001.h"

INCLUDE_ASM(efcSkillSuperMegido_389);
INCLUDE_ASM(efcSuperMegidoInitCore_389);

s32 efcSuperMegidoUpdateCore_389(efcSuperMegidoUpdateCore389Work_t *a1)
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
    ((void (*)(sprObj_t *, s32 *, u32))efcSuperMegidoSys_389->checkRunningNop)(
        p, efcSuperMegidoPos_389, 0);
    return 0;
}

INCLUDE_ASM(efcSuperMegidoInitBlast_389);
INCLUDE_ASM(efcSuperMegidoUpdateBlast_389);
INCLUDE_ASM(efcSuperMegidoHitMain_389);
