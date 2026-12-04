#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcBufu.h"
#include "gte/gteMatrix.h"
#include "section/bss_0001.h"
#include "title/ttlScreen.h"

INCLUDE_ASM(efcBufuInitHit);
INCLUDE_ASM(efcBufuUpdateHit);

s32 efcBufuInitShard(efcBufuShard_t *shard)
{
    efcSlot_t *slot = efcBufuSlotCur;
    s16 sprite;
    union {
        SVECTOR vector;
        u32 packed[2];
    } local;
    union {
        MATRIX matrix;
        struct {
            u32 basis[5];
            s32 trans[3];
        } words;
    } rotation;
    s16 angle;
    s32 jitter;

    shard->slotCur = slot;
    sprite = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    shard->sprObj = sprite;
    sprObjSetAnim(sprite, 1, 0);

    local.packed[0] = 0;
    local.packed[1] = 0;
    local.vector.vy = 8;
    local.vector.vz = sysRand() % 8 + 12;
    PushMatrix();
    angle = (u32)shard->hdr.serial << 10;
    rotation.words.basis[0] = 4096;
    rotation.words.basis[1] = 0;
    rotation.words.basis[2] = 4096;
    rotation.words.basis[3] = 0;
    rotation.words.basis[4] = 4096;
    rotation.words.trans[0] = 0;
    rotation.words.trans[1] = 0;
    rotation.words.trans[2] = 0;
    jitter = sysRand() % 1024;
    angle += jitter - 512;
    SetRotMatrixY(angle & 0xFFF, &rotation.matrix);
    ApplyMatrixSV(&rotation.matrix, &local.vector, &shard->offset);
    PopMatrix();
    return 0;
}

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
