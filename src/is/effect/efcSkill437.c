#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/frmForm.h"
#include "contact/comCmd.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSkill437.h"
#include "field/fldAutoMap.h"
#include "quest/qstEditor.h"
#include "shop/shopSell.h"

static inline void efcRPrepare_437(void)
{
    void *buf = efcRSlot_437->pool;
    efcRWork437_t *work;
    efcR437Work_t *entry;
    const s8 *units;
    s32 i;

    efcRPools_437 = buf;
    work = efcRWork_437;
    entry = work->valueC;
    work->hitFunc = efcRHitMain_437;
    work->flag = 0;
    work->count = 0;
    work->countB = 0;
    for (i = 0; i < 16; i++) {
        entry[i].cancelIndex = -1;
    }
    units = (const s8 *)efcRSys_437 + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->cancelIndex = 2 * i;
    } while (++i != 16);
    work->countB = i;
}
static inline s32 efcRFrameIsDue_437(const efcR437Work_t *entry, const s16 *current)
{
    return entry->cancelIndex == *current;
}
static inline s32 efcRCheck_437(void *buf, s16 frame)
{
    efcRWork437_t *work;
    efcR437Work_t *entry;
    s32 i = 0;

    efcRPools_437 = buf;
    work = efcRWork_437;
    entry = work->valueC;
    while (i < work->countB) {
        s32 due = efcRFrameIsDue_437(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcRSys_437;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcRSys_437->slotList[hitSlot].index = i;
                }
            }
            efcRWork_437->count++;
        }
        work = efcRWork_437;
        ++i;
    }
    return work->count < work->countB;
}

s32 efcSkillR_437(efcSys_t *sys)
{
    efcRSysCopy_437 = sys;
    efcRSlotCopy_437 = sys->slotCur;
    efcRSys_437 = sys;
    efcRSlot_437 = sys->slotCur;
    if (!efcRSlot_437->frame) {
        sys->alloc(0);
        efcRPrepare_437();
    }
    return efcRCheck_437(efcRSlot_437->pool, efcRSlot_437->frame);
}

INCLUDE_ASM(efcRInitModel_437);

s32 efcRUpdateModel_437(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRUpdateModelProcG);
INCLUDE_ASM(efcRHitMainProcC);

s32 efcRHitMain_437(efcSys_t *sys)
{
    efcRHitPools437_t *pools;
    efcSlot_t *slot;
    s32 *frames;
    s32 frame;
    s32 start;
    enum { R437_ELEM_SIZE = 0x20 };

    efcRSysCopy_437 = sys;
    efcRSlotCopy_437 = sys->slotCur;
    efcRSys_437 = sys;
    efcRSlot_437 = sys->slotCur;
    if (efcRSlot_437->frame == 0) {
        sys->alloc(sizeof(*pools));
        pools = efcRSlot_437->pool;
        efcRHitPool_437 = pools;
        utlPoolInit(&pools->model, 1, R437_ELEM_SIZE,
                    (s32 (*)(void *))efcRInitModel_437, (s32 (*)(void *))efcRUpdateModel_437);
        utlPoolInit(&efcRHitPool_437->shard, 4, R437_ELEM_SIZE,
                    (s32 (*)(void *))efcRInitShard_437, (s32 (*)(void *))efcRUpdateShard_437);
        utlPoolInit(&efcRHitPool_437->hit, 1, R437_ELEM_SIZE,
                    (s32 (*)(void *))efcRUpdateModelProcG, (s32 (*)(void *))efcRHitMainProcC);
        efcRSys_437->playSe(NULL);
    }

    slot = efcRSlot_437;
    pools = slot->pool;
    efcRHitPool_437 = pools;
    frames = efcRHitTable_437;
    if (slot->frame == frames[0]) {
        utlPoolAlloc(&pools->model);
    }
    if (efcRSlot_437->frame == frames[1]) {
        utlPoolAlloc(&efcRHitPool_437->hit);
    }
    frame = efcRSlot_437->frame;
    start = frames[0];
    if (frame >= start) {
        if (frame < frames[2]) {
            if (!(frame & 7)) {
                utlPoolAlloc(&efcRHitPool_437->shard);
            }
        }
    }
    utlPoolUpdate(&efcRHitPool_437->model);
    utlPoolUpdate(&efcRHitPool_437->shard);
    utlPoolUpdate(&efcRHitPool_437->hit);
    return utlPoolCount(&efcRHitPool_437->model) ||
           utlPoolCount(&efcRHitPool_437->shard) ||
           utlPoolCount(&efcRHitPool_437->hit);
}

INCLUDE_ASM(efcRInitShard_437);
INCLUDE_ASM(efcREmitParticle_437);
INCLUDE_ASM(efcRUpdateShard_437);
INCLUDE_ASM(__divdi3);
