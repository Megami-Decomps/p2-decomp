#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "facility/fclPersona.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"

static inline void efcSealsRaidPrepare(void)
{
    s32 *buf = efcSealsRaidSlot->pool;
    efcSealsRaid_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcSealsRaidPools = buf;
    work = efcSealsRaidWork;
    entry = work->rec;
    work->hitFunc = efcSealsRaidHitMain;
    work->flag = 0;
    work->count = 0;
    work->targetCount = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcSealsRaidSys + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 4 * i;
    } while (++i != 16);
    work->targetCount = i;
}
static inline s32 efcSealsRaidFrameIsDue(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}

static inline s32 efcSealsRaidCheck(s32 *buf, s16 frame)
{
    efcSealsRaid_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcSealsRaidPools = buf;
    work = efcSealsRaidWork;
    entry = work->rec;
    while (i < work->targetCount) {
        s32 due = efcSealsRaidFrameIsDue(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcSealsRaidSys;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcSealsRaidSys->slotList[hitSlot].index = i;
                }
            }
            efcSealsRaidWork->count++;
        }
        work = efcSealsRaidWork;
        ++i;
    }
    return work->count < work->targetCount;
}

s32 efcSkillSealsRaid(efcSys_t *sys)
{
    efcSealsRaidSysCopy = sys;
    efcSealsRaidSlotCopy = sys->slotCur;
    efcSealsRaidSys = sys;
    efcSealsRaidSlot = sys->slotCur;
    if (!efcSealsRaidSlot->frame) {
        sys->alloc(sizeof(*efcSealsRaidPools));
        efcSealsRaidPrepare();
    }
    return efcSealsRaidCheck(efcSealsRaidSlot->pool, efcSealsRaidSlot->frame);
}

INCLUDE_ASM(efcSealsRaidInitShard);
INCLUDE_ASM(efcSealsRaidUpdateShard);
INCLUDE_ASM(efcSealsRaidInitHit);
INCLUDE_ASM(efcSealsRaidInitSprite);

s32 efcSealsRaidUpdateSprite(void *elem)
{
    efcSealsRaidSprite_t *a1 = elem;
    s16 idx;
    sprObj_t *obj;
    efcSlot_t *slot;

    idx = a1->sprObj;
    obj = &fldCharaSprPool->obj[idx];
    if (!obj->sprObjCreateState || obj->sprObjCreateState == 3) {
        sprObjFree(idx);
        return -1;
    }
    obj->scale = a1->scale;
    slot = a1->slot;
    efcSealsRaidSys->checkRunningNopB(obj, &(efcSealsRaidSys->rec[slot->group] + slot->index)->efcRec44S24, NULL);
    return 0;
}

s32 efcSealsRaidHitMain(efcSys_t *sys)
{
    efcRec44_t *records, *target;
    efcSlot_t *slot;

    efcSealsRaidSysCopy = sys;
    efcSealsRaidSlotCopy = sys->slotCur;
    efcSealsRaidSys = sys;
    efcSealsRaidSlot = sys->slotCur;
    if (efcSealsRaidSlot->frame == 0) {
        sys->alloc(sizeof(efcSealsRaidHitPools_t));
        efcSealsRaidPool = efcSealsRaidSlot->pool;
        utlPoolInit(&efcSealsRaidPool->shard, 8, EFC_SEALS_RAID_ELEM_SIZE, efcSealsRaidInitShard, efcSealsRaidUpdateShard);
        utlPoolInit(&efcSealsRaidPool->hit, 1, EFC_SEALS_RAID_ELEM_SIZE, efcSealsRaidInitHit, efcSealsRaidUpdateHit);
        utlPoolInit(&efcSealsRaidPool->sprite, 1, EFC_SEALS_RAID_ELEM_SIZE, efcSealsRaidInitSprite, efcSealsRaidUpdateSprite);
        efcSealsRaidSys->playSe(NULL);
        slot = efcSealsRaidSlot;
        records = efcSealsRaidSys->rec[0];
        target = efcSealsRaidSys->rec[slot->group] + slot->index;
        efcSealsRaidPool->deltaX = target->obj - records->obj;
        efcSealsRaidPool->deltaY = target->countB - records->countB;
        efcSealsRaidPool->deltaZ = target->serialB - records->serialB;
    }
    efcSealsRaidPool = efcSealsRaidSlot->pool;
    if (efcSealsRaidSlot->frame < 8)
        utlPoolAlloc(&efcSealsRaidPool->shard);
    if (efcSealsRaidSlot->frame == 20)
        utlPoolAlloc(&efcSealsRaidPool->hit);
    if (efcSealsRaidSlot->frame == 16)
        utlPoolAlloc(&efcSealsRaidPool->sprite);
    utlPoolUpdate(&efcSealsRaidPool->shard);
    utlPoolUpdate(&efcSealsRaidPool->hit);
    utlPoolUpdate(&efcSealsRaidPool->sprite);
    return utlPoolCount(&efcSealsRaidPool->shard) || utlPoolCount(&efcSealsRaidPool->hit) || utlPoolCount(&efcSealsRaidPool->sprite);
}

INCLUDE_ASM(efcSealsRaidUpdateHit);
INCLUDE_ASM(efcToweringInfernoInitSprite);
INCLUDE_ASM(efcToweringInfernoUpdateSprite);
INCLUDE_ASM(efcToweringInfernoInitHit);
INCLUDE_ASM(efcSkillToweringInferno);
INCLUDE_ASM(efcToweringInfernoUpdateHit);
