#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "contact/comCmd.h"
#include "effect/efcDekaja.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldAutoMap.h"
#include "field/fldQuest.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"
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

s32 efcRecarmInitTarget(efcRecarmTarget_t *a1)
{
    efcSlot_t *slot;
    efcRec44_t *v4;
    s32 unit_low;
    s32 v6;
    s32 unit_high;
    sprObj_t *obj;
    frmUnit_t *v10;
    frmSprObj_t *sprObj;
    frmSprObj_t *subSprObj;

    slot = efcRecarmSlot;
    a1->slotCur = slot;
    v4 = efcRecarmSys->rec[slot->group] + slot->index;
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
    sprObj = v10->sprObj[0].sprObj;
    v10->scale = 0;
    subSprObj = v10->sprObj[0].subSprObj;
    obj[sprObj->index].flags = obj[sprObj->index].flags & 0xFFFFFCFF | 0x180;
    if (subSprObj == (frmSprObj_t *)-1) {
        return v6;
    }
    obj[subSprObj->index].flags = obj[subSprObj->index].flags & 0xFFFFFCFF | 0x180;
    return 0;
}

INCLUDE_ASM(efcRecarmUpdateTarget);

s32 efcSkillRecarm(efcSys_t *sys)
{
    efcRecarmPools_t *pools;
    efcSlot_t *slot;
    s32 *frames;
    s32 frame;
    s32 start;
    enum { RECARM_ELEM_SIZE = 0x20 };

    efcRecarmSysB = sys;
    efcRecarmSlotCur = sys->slotCur;
    efcRecarmSys = sys;
    efcRecarmSlot = sys->slotCur;
    if (efcRecarmSlot->frame == 0) {
        sys->alloc(sizeof(*pools));
        pools = efcRecarmSlot->pool;
        efcRecarmPool = pools;
        utlPoolInit(&pools->model, 1, RECARM_ELEM_SIZE,
                    (s32 (*)(void *))efcRecarmInitModel, (s32 (*)(void *))efcRecarmUpdateModel);
        utlPoolInit(&efcRecarmPool->shard, 4, RECARM_ELEM_SIZE,
                    (s32 (*)(void *))efcRecarmInitShard, (s32 (*)(void *))efcRecarmUpdateShard);
        utlPoolInit(&efcRecarmPool->hit, 1, RECARM_ELEM_SIZE,
                    (s32 (*)(void *))efcRecarmInitTarget, (s32 (*)(void *))efcRecarmUpdateTarget);
        efcRecarmSys->playSe(NULL);
    }

    slot = efcRecarmSlot;
    pools = slot->pool;
    efcRecarmPool = pools;
    frames = efcSkillRecarmTable;
    if (slot->frame == frames[0]) {
        utlPoolAlloc(&pools->model);
    }
    if (efcRecarmSlot->frame == frames[1]) {
        utlPoolAlloc(&efcRecarmPool->hit);
    }
    frame = efcRecarmSlot->frame;
    start = frames[0];
    if (frame >= start) {
        if (frame < frames[2]) {
            if (!(frame & 7)) {
                utlPoolAlloc(&efcRecarmPool->shard);
            }
        }
    }
    utlPoolUpdate(&efcRecarmPool->model);
    utlPoolUpdate(&efcRecarmPool->shard);
    utlPoolUpdate(&efcRecarmPool->hit);
    return utlPoolCount(&efcRecarmPool->model) ||
           utlPoolCount(&efcRecarmPool->shard) ||
           utlPoolCount(&efcRecarmPool->hit);
}

s32 efcRecarmInitShard(efcRecarmShard_t *a1)
{
    efcSlot_t *slot;
    s16 sprObj;
    s16 base;

    slot = efcRecarmSlot;
    a1->slot = slot;
    sprObj = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    a1->sprObj = sprObj;
    sprObjSetAnim(sprObj, 0, 0);
    a1->scale = 4096;
    a1->dy = -192;
    a1->dz = 16;
    a1->dx = 0;
    a1->posX = 0;
    base = a1->hdr.serial << 10;
    a1->posY = (base + sysRand() % 1024 - 512) & 0xFFF;
    a1->posZ = 0;
    return 0;
}

INCLUDE_ASM(efcRecarmEmitParticle);
INCLUDE_ASM(efcRecarmUpdateShard);
