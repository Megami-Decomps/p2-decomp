#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "effect/efcBufu.h"
#include "gte/gteMatrix.h"
#include "lib/libc/libc.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"
#include "title/ttlScreen.h"

INCLUDE_ASM(efcBufuInitHit);
INCLUDE_ASM(efcBufuUpdateHit);

#ifdef NON_MATCHING
/* 52 of 69 words differ: 52 of 69 differ at best. Retail stores v9 as s16 halves (sw zero + sh 8 at +2, sh rand at +4) with the rand after PushMatrix; s16 v9[4] version gave 60 of 69. Also memset(&pos,0,12) in retail is not a memset call (sw/sh zero), and sysRand order differs. Needs a shape for the s16 zero stores. */
s32 efcBufuInitShard(efcBufuShard_t *a1)
{
    efcSlot_t *v2;
    evtInitAtexListWork_t *animData;
    s16 *anim;
    s16 v5;
    s32 serial;
    s32 v7;
    u32 v9[2];
    efcField06Particle_t v10;

    v2 = efcBufuSlotCur;
    animData = efcBufuSlotCur->animData;
    anim = (s16 *)efcBufuSlotCur->anim;
    a1->slotCur = (s32)efcBufuSlotCur;
    v5 = sprObjCreate(&v2->x, &v2->attr, anim, animData);
    a1->sprObj = v5;
    sprObjSetAnim(v5, 1, 0);
    v9[0] = 0x80000;
    v9[1] = (u16)(sysRand() % 8 + 12);
    PushMatrix();
    serial = a1->hdr.serial;
    *(u32 *)&v10.valueH = 4096;
    *(u32 *)&v10.rec44P4 = 4096;
    *(u32 *)&v10.valueB = 0;
    *(u32 *)&v10.valueD = 4096;
    *(u32 *)&v10.valueF = 0;
    memset(&v10.pos, 0, 12);
    v7 = sysRand();
    SetRotMatrixY((((u16)serial << 10) + v7 % 1024 - 512) & 0xFFF, (s32 *)&v10.rec44P4);
    ApplyMatrixSV(&v10, (s16 *)v9, (efcAsteroidBombShard_t *)&a1->offset);
    PopMatrix();
    return 0;
}
#else
INCLUDE_ASM(efcBufuInitShard);
#endif

s32 efcBufuUpdateShard(efcObj_t *a1)
{
    s16 index;
    sprObj_t *obj;

    index = a1->sprObjB;
    obj = &fldCharaSprPool->obj[index];
    if (obj->sprObjCreateState != 1) {
        sprObjFree(index);
        return -1;
    }
    efcBufuHitSys->checkRunningNop(obj, &(efcBufuHitSys->rec[a1->slot->group] + a1->slot->index)->efcRec44P4, &a1->sprObj);
    return 0;
}

INCLUDE_ASM(efcSkillBufu);
