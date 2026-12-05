#include "common.h"
#include "battle/btlCamera.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/frmForm.h"
#include "contact/emtEmotion.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcGry.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "facility/fclPersona.h"
#include "field/fldAutoMap.h"
#include "field/fldQuest.h"
#include "gte/gteMatrix.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"
#include "title/ttlScreen.h"

INCLUDE_ASM(efcSkillHolySword);
INCLUDE_ASM(efcHolySwordInitSprite);
INCLUDE_ASM(efcHolySwordInitShard);
INCLUDE_ASM(efcHolySwordUpdateShard);
INCLUDE_ASM(efcHolySwordHitMain);
INCLUDE_ASM(efcHolySwordUpdateSprite);
INCLUDE_ASM(efcHuatatataInitHit);
INCLUDE_ASM(efcSkillHuatatata);
INCLUDE_ASM(efcHuatatataUpdateHit);
INCLUDE_ASM(efcHuataInitHit);
INCLUDE_ASM(efcSkillHuata);
INCLUDE_ASM(efcHuataUpdateHit);
INCLUDE_ASM(efcHolyLanceInitHit);
INCLUDE_ASM(efcSkillHolyLance);
INCLUDE_ASM(efcHolyLanceUpdateHit);
INCLUDE_ASM(efcMaster18InitSprite);
INCLUDE_ASM(efcMaster18UpdateSprite);
INCLUDE_ASM(efcMaster18InitHit);

s32 efcMaster18InitShard(efcMaster18Shard_t *shard)
{
    efcSlot_t *slot = efcMaster18Slot;
    efcRec44_t (*records)[3][16] = &efcMaster18Sys->rec;
    s32 offset = slot->index * sizeof((*records)[0][0]) + slot->group * sizeof((*records)[0]);
    efcRec44_t *record = (efcRec44_t *)((u8 *)records + offset);
    s32 mode;
    s16 sprite;
    s16 angle;
    s32 jitter;
    union {
        MATRIX matrix;
        struct {
            u32 basis[5];
            s32 trans[3];
        } words;
    } rotation;

    shard->slot = slot;
    if (record->unit == -1) {
        goto invalid;
    }
    mode = record->mode;
    if (mode == 0) {
        return -1;
    }
    if (mode == 127) {
        goto invalid;
    }
    sprite = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    shard->scale = sprite;
    sprObjSetAnim(sprite, efcMaster18ShardTable[shard->hdr.serial % 8].animation + 2, 0);
    fldCharaSprPool->obj[shard->scale].x = 512;
    fldCharaSprPool->obj[shard->scale].y = 0;
    if (efcMaster18ShardTable[shard->hdr.serial % 8].flag != 0) {
        s16 index = shard->scale;
        sprObj_t *objects = fldCharaSprPool->obj;

        objects[index].flags |= 8;
    }
    shard->sprObj = 4096;
    shard->vx = 0;
    shard->vy = 0;
    shard->vz = sysRand() % 16 + 32;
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
    PushMatrix();
    ApplyMatrixSV(&rotation.matrix, &shard->velocity, &shard->velocity);
    PopMatrix();
    return 0;

invalid:
    return -1;
}

INCLUDE_ASM(efcMaster18UpdateShard);

s32 efcSkillMaster18(efcSys_t *sys)
{
    efcMaster18Pools_t *pools;
    s32 frame;

    efcMaster18SysCopy = sys;
    efcMaster18SlotCopy = sys->slotCur;
    efcMaster18Sys = sys;
    efcMaster18Slot = sys->slotCur;
    if (efcMaster18Slot->frame == 0) {
        sys->alloc(sizeof(*pools));
        pools = efcMaster18Slot->pool;
        efcMaster18Pool = pools;
        utlPoolInit(&pools->sprite, 1, sizeof(efcMaster18Sprite_t),
                    (s32 (*)(void *))efcMaster18InitSprite, (s32 (*)(void *))efcMaster18UpdateSprite);
        utlPoolAlloc(&efcMaster18Pool->sprite);
        utlPoolInit(&efcMaster18Pool->hit, 18, sizeof(efcMaster18Hit_t),
                    (s32 (*)(void *))efcMaster18InitHit, (s32 (*)(void *))efcMaster18UpdateHit);
        utlPoolInit(&efcMaster18Pool->shard, 18, sizeof(efcMaster18Shard_t),
                    (s32 (*)(void *))efcMaster18InitShard, (s32 (*)(void *))efcMaster18UpdateShard);
    }
    efcMaster18Pool = efcMaster18Slot->pool;
    if (efcMaster18Slot->frame == 16) {
        u32 position[3];
        efcRec44_t *target = efcMaster18Sys->rec[2];

        position[0] = target->obj;
        position[1] = target->countB;
        position[2] = target->serialB;
        btlCameraMoveTo(position, 512);
    }
    frame = efcMaster18Slot->frame;
    if (frame >= efcMaster18ShardFrame && frame < efcMaster18ShardFrame + 72) {
        if (!(frame & 3))
            utlPoolAlloc(&efcMaster18Pool->shard);
    }
    utlPoolUpdate(&efcMaster18Pool->sprite);
    utlPoolUpdate(&efcMaster18Pool->hit);
    utlPoolUpdate(&efcMaster18Pool->shard);
    return utlPoolCount(&efcMaster18Pool->sprite) ||
           utlPoolCount(&efcMaster18Pool->hit) ||
           utlPoolCount(&efcMaster18Pool->shard);
}

INCLUDE_ASM(efcMaster18UpdateHit);
