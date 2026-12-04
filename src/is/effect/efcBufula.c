#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcBufula.h"
#include "effect/efcGry.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSkill142.h"
#include "menu/menuCommon.h"

INCLUDE_ASM(efcBufulaInitHit);
INCLUDE_ASM(efcBufulaUpdateHit);
INCLUDE_ASM(efcBufulaInitShard);
INCLUDE_ASM(efcBufulaUpdateShard);

#ifdef NON_MATCHING
/* 1 aligned diff: extra hit-pool pointer reload after frame parity guard */
s32 efcSkillBufula(efcSys_t *sys)
{
    enum { ELEM_SIZE = 24, SHARD_COUNT = 20 };
    typedef struct {
        utlPool_t hit;
        u8 hitElems[16];
        utlPool_t shards;
        u8 shardElems[472];
    } BufulaPools;
    efcBufulaFrames_t frames;
    efcSlot_t *slot = sys->slotCur;
    s16 frame;

    frame = slot->frame;
    frames = lit_InitSkillBufula_08c0e768;
    efcBufulaSys = sys;
    efcBufulaHitSys = sys;
    efcBufulaSlotCur = slot;
    efcBufulaShardSlotCur = slot;
    if (frame == 0) {
        BufulaPools *pools;
        sys->alloc(sizeof(*pools));
        pools = efcBufulaSlotCur->pool;
        efcBufulaPool.shards = &pools->shards;
        efcBufulaPool.hit = &pools->hit;
        utlPoolInit(&pools->hit, 1, ELEM_SIZE,
                    (s32 (*)(void *))efcBufulaInitHit, (s32 (*)(void *))efcBufulaUpdateHit);
        utlPoolInit(efcBufulaPool.shards, SHARD_COUNT, ELEM_SIZE,
                    (s32 (*)(void *))efcBufulaInitShard, (s32 (*)(void *))efcBufulaUpdateShard);
    }
    slot = efcBufulaSlotCur;
    if (slot->frame == frames.hitFrame)
        utlPoolAlloc(efcBufulaPool.hit);
    frame = efcBufulaShardSlotCur->frame;
    if ((u16)(frame - 1) < 15) {
        if (frame >= 4 || (frame & 1))
            utlPoolAlloc(efcBufulaPool.shards);
    }
    utlPoolUpdate(efcBufulaPool.hit);
    utlPoolUpdate(efcBufulaPool.shards);
    return utlPoolCount(efcBufulaPool.hit) || utlPoolCount(efcBufulaPool.shards);
}
#else
INCLUDE_ASM(efcSkillBufula);
#endif
