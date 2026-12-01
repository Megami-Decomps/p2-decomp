#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcSuperMegido390.h"
#include "lib/crt/crt0.h"
#include "section/bss_0001.h"

INCLUDE_ASM(efcSkillSuperMegido_390);
INCLUDE_ASM(efcSuperMegidoInitCore_390);

s32 efcSuperMegidoUpdateCore_390(efcSuperMegidoUpdateCore390Work_t *a1)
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
    ((void (*)(sprObj_t *, s32 *, u32))efcSuperMegidoSys_390->checkRunningNop)(
        p, efcSuperMegidoPos_390, 0);
    return 0;
}

INCLUDE_ASM(efcSuperMegidoInitBlast_390);
INCLUDE_ASM(efcSuperMegidoUpdateBlast_390);
INCLUDE_ASM(efcSuperMegidoHitMain_390);
