#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcBufu.h"
#include "effect/efcBufudyne.h"
#include "effect/efcBufula.h"
#include "effect/efcGry.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSkill142.h"
#include "menu/menuCommon.h"

INCLUDE_ASM(efcBufudyneInitHit);
INCLUDE_ASM(efcBufudyneUpdateHit);
INCLUDE_ASM(efcBufudyneInitShard);
INCLUDE_ASM(efcBufudyneUpdateShard);

#ifdef NON_MATCHING
/* 1 aligned diff: extra hit-pool pointer reload after frame parity guard */
s32 efcSkillBufudyne(efcSys_t *sys)
{
    enum { ELEM_SIZE = 24, SHARD_COUNT = 20 };
    typedef struct {
        utlPool_t hit;
        u8 hitElems[16];
        utlPool_t shards;
        u8 shardElems[472];
    } BufudynePools;
    efcBufudyneFrames_t frames;
    efcSlot_t *slot = sys->slotCur;
    s16 frame;

    frame = slot->frame;
    frames = lit_InitSkillBufudyne_08c0e77c;
    efcBufudyneSys = sys;
    efcBufudyneHitSys = sys;
    efcBufudyneSlotCur = slot;
    efcBufudyneShardSlotCur = slot;
    if (frame == 0) {
        BufudynePools *pools;
        sys->alloc(sizeof(*pools));
        pools = efcBufudyneSlotCur->pool;
        efcBufudynePool.shards = &pools->shards;
        efcBufudynePool.hit = &pools->hit;
        utlPoolInit(&pools->hit, 1, ELEM_SIZE,
                    (s32 (*)(void *))efcBufudyneInitHit, (s32 (*)(void *))efcBufudyneUpdateHit);
        utlPoolInit(efcBufudynePool.shards, SHARD_COUNT, ELEM_SIZE,
                    (s32 (*)(void *))efcBufudyneInitShard, (s32 (*)(void *))efcBufudyneUpdateShard);
    }
    slot = efcBufudyneSlotCur;
    if (slot->frame == frames.hitFrame)
        utlPoolAlloc(efcBufudynePool.hit);
    frame = efcBufudyneShardSlotCur->frame;
    if ((u16)(frame - 1) < 15) {
        if (frame >= 4 || (frame & 1))
            utlPoolAlloc(efcBufudynePool.shards);
    }
    utlPoolUpdate(efcBufudynePool.hit);
    utlPoolUpdate(efcBufudynePool.shards);
    return utlPoolCount(efcBufudynePool.hit) || utlPoolCount(efcBufudynePool.shards);
}
#else
INCLUDE_ASM(efcSkillBufudyne);
#endif

INCLUDE_ASM(efcZioInitHit);
INCLUDE_ASM(efcSkillZio);
INCLUDE_ASM(efcZioUpdateHit);
INCLUDE_ASM(efcZiongaInitHit);
INCLUDE_ASM(efcSkillZionga);
INCLUDE_ASM(efcZiongaUpdateHit);
INCLUDE_ASM(efcZiodyneInitHit);
INCLUDE_ASM(efcSkillZiodyne);
INCLUDE_ASM(efcZiodyneUpdateHit);
