#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/frmForm.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcCursedName.h"
#include "effect/efcGry.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcStagnantAir.h"
#include "field/fldQuest.h"
#include "menu/menuCommon.h"
#include "quest/qstEditor.h"

static inline void efcCursedNamePrepare(void)
{
    void *buf = efcCursedNameSlot->pool;
    efcCursedNameWork_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcCursedNamePools = buf;
    work = efcCursedNameWork;
    entry = work->rec;
    work->hitFunc = efcCursedNameHitMain;
    work->flag = 0;
    work->count = 0;
    work->countB = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcCursedNameSys + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 2 * i;
    } while (++i != 16);
    work->countB = i;
}
static inline s32 efcCursedNameFrameIsDue(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}
static inline s32 efcCursedNameCheck(void *buf, s16 frame)
{
    efcCursedNameWork_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcCursedNamePools = buf;
    work = efcCursedNameWork;
    entry = work->rec;
    while (i < work->countB) {
        s32 due = efcCursedNameFrameIsDue(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcCursedNameSys;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcCursedNameSys->slotList[hitSlot].index = i;
                }
            }
            efcCursedNameWork->count++;
        }
        work = efcCursedNameWork;
        ++i;
    }
    return work->count < work->countB;
}

s32 efcSkillCursedName(efcSys_t *sys)
{
    efcCursedNameSysCopy = sys;
    efcCursedNameSlotCopy = sys->slotCur;
    efcCursedNameSys = sys;
    efcCursedNameSlot = sys->slotCur;
    if (!efcCursedNameSlot->frame) {
        sys->alloc(4);
        efcCursedNamePrepare();
    }
    return efcCursedNameCheck(efcCursedNameSlot->pool, efcCursedNameSlot->frame);
}

INCLUDE_ASM(efcCursedNameInitModel);

s32 efcCursedNameUpdateModel(efcCursedNameModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcCursedNameInitRing);
INCLUDE_ASM(efcCursedNameUpdateRing);
INCLUDE_ASM(efcCursedNameInitSprite);
INCLUDE_ASM(efcCursedNameUpdateSprite);

s32 efcCursedNameHitMain(efcSys_t *sys)
{
    enum { ELEM_SIZE = 24, RING_COUNT = 4 };
    efcCursedNameHitPools_t *pools;
    efcSlot_t *slot;
    s16 frame;

    efcCursedNameSysCopy = sys;
    efcCursedNameSlotCopy = sys->slotCur;
    efcCursedNameSys = sys;
    efcCursedNameSlot = sys->slotCur;
    if (efcCursedNameSlot->frame == 0) {
        sys->alloc(sizeof(*pools));
        pools = efcCursedNameSlot->pool;
        efcCursedNameHitPool = pools;
        utlPoolInit(&pools->model, 1, ELEM_SIZE,
                    (s32 (*)(void *))efcCursedNameInitModel, (s32 (*)(void *))efcCursedNameUpdateModel);
        utlPoolAlloc(&efcCursedNameHitPool->model);
        utlPoolInit(&efcCursedNameHitPool->ring, RING_COUNT, ELEM_SIZE,
                    (s32 (*)(void *))efcCursedNameInitRing, (s32 (*)(void *))efcCursedNameUpdateRing);
        utlPoolInit(&efcCursedNameHitPool->sprite, 1, ELEM_SIZE,
                    (s32 (*)(void *))efcCursedNameInitSprite, (s32 (*)(void *))efcCursedNameUpdateSprite);
        efcCursedNameSys->playSe(NULL);
    }
    slot = efcCursedNameSlot;
    efcCursedNameHitPool = slot->pool;
    frame = slot->frame;
    if (frame >= efcCursedNameHitTable[1] && frame < efcCursedNameHitTable[2] && ((frame ^ 1) & 1)) {
        utlPoolAlloc(&efcCursedNameHitPool->ring);
    }
    if (efcCursedNameSlot->frame == efcCursedNameHitTable[2]) {
        utlPoolAlloc(&efcCursedNameHitPool->sprite);
    }
    utlPoolUpdate(&efcCursedNameHitPool->model);
    utlPoolUpdate(&efcCursedNameHitPool->ring);
    utlPoolUpdate(&efcCursedNameHitPool->sprite);
    return utlPoolCount(&efcCursedNameHitPool->model) ||
           utlPoolCount(&efcCursedNameHitPool->ring) ||
           utlPoolCount(&efcCursedNameHitPool->sprite);
}
