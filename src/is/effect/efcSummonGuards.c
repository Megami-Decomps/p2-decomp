#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSummonGuards.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"

INCLUDE_ASM(efcExplosiveGetawayInitParticle);
INCLUDE_ASM(efcExplosiveGetawayInitMove);
INCLUDE_ASM(efcExplosiveGetawayUpdateMove);
INCLUDE_ASM(efcExplosiveGetawayInitHit);
INCLUDE_ASM(efcExplosiveGetawayUpdateHit);
INCLUDE_ASM(efcExplosiveGetawayInitCamera);
INCLUDE_ASM(efcExplosiveGetawayUpdateCamera);

s32 efcSkillExplosiveGetaway(efcSys_t *sys)
{
    efcExplosiveGetawaySysCopy = sys;
    efcExplosiveGetawaySlotCopy = sys->slotCur;
    efcExplosiveGetawaySys = sys;
    efcExplosiveGetawaySlot = sys->slotCur;
    if (efcExplosiveGetawaySlot->frame == 0) {
        sys->alloc(sizeof(*efcExplosiveGetawayPool));
        efcExplosiveGetawayPool = (efcExplosiveGetawayPools_t *)efcExplosiveGetawaySlot->pool;
        utlPoolInit(&efcExplosiveGetawayPool->move, 1, 24, efcExplosiveGetawayInitMove, efcExplosiveGetawayUpdateMove);
        utlPoolInit(&efcExplosiveGetawayPool->hit, 1, 24, efcExplosiveGetawayInitHit, efcExplosiveGetawayUpdateHit);
        utlPoolInit(&efcExplosiveGetawayPool->particle, 32, 24, efcExplosiveGetawayInitParticle, efcExplosiveGetawayUpdateParticle);
        utlPoolInit(&efcExplosiveGetawayPool->camera, 1, 24, efcExplosiveGetawayInitCamera, efcExplosiveGetawayUpdateCamera);
        utlPoolAlloc(&efcExplosiveGetawayPool->camera);
        efcExplosiveGetawayPool->drawFlags = frmUnitWork->unit[(u8)efcExplosiveGetawaySys->rec[0][0].unit].drawFlags;
    }
    efcExplosiveGetawayPool = (efcExplosiveGetawayPools_t *)efcExplosiveGetawaySlot->pool;
    if (efcExplosiveGetawaySlot->frame == efcExplosiveGetawayFrames[2]) {
        utlPoolAlloc(&efcExplosiveGetawayPool->move);
    }
    if (efcExplosiveGetawaySlot->frame == efcExplosiveGetawayFrames[4]) {
        utlPoolAlloc(&efcExplosiveGetawayPool->hit);
    }
    utlPoolUpdate(&efcExplosiveGetawayPool->move);
    utlPoolUpdate(&efcExplosiveGetawayPool->hit);
    utlPoolUpdate(&efcExplosiveGetawayPool->particle);
    utlPoolUpdate(&efcExplosiveGetawayPool->camera);
    return utlPoolCount(&efcExplosiveGetawayPool->move) || utlPoolCount(&efcExplosiveGetawayPool->hit)
        || utlPoolCount(&efcExplosiveGetawayPool->particle) || utlPoolCount(&efcExplosiveGetawayPool->camera);
}

INCLUDE_ASM(efcExplosiveGetawayUpdateParticle);
INCLUDE_ASM(efcSummonGuardsDrawTarget);
INCLUDE_ASM(efcSummonGuardsInitTarget);
INCLUDE_ASM(efcSummonGuardsInitHit);
INCLUDE_ASM(efcSummonGuardsInitSprite);
INCLUDE_ASM(efcSummonGuardsUpdateSprite);
INCLUDE_ASM(efcSummonGuardsUpdateShard);

s32 efcSkillSummonGuards(efcSys_t *sys)
{
    efcSummonGuardsPools_t *pools;
    efcSlot_t *slot;
    s16 frame;

    efcSummonGuardsSysCopy = sys;
    efcSummonGuardsSlotCopy = sys->slotCur;
    efcSummonGuardsSys = sys;
    efcSummonGuardsSlot = sys->slotCur;
    if (!efcSummonGuardsSlot->frame) {
        sys->alloc(sizeof(*pools));
        pools = efcSummonGuardsSlot->pool;
        efcSummonGuardsPools = pools;
        utlPoolInit(&pools->target, 1, sizeof(efcSummonGuardsInitTargetWork_t), (s32 (*)(void *))efcSummonGuardsInitTarget,
                    (s32 (*)(void *))efcSummonGuardsUpdateTarget);
        utlPoolAlloc(&efcSummonGuardsPools->target);
        utlPoolInit(&efcSummonGuardsPools->sprite, 24, sizeof(efcSummonGuardsInitSpriteWork_t), (s32 (*)(void *))efcSummonGuardsInitSprite,
                    (s32 (*)(void *))efcSummonGuardsUpdateSprite);
        utlPoolInit(&efcSummonGuardsPools->shard, 8, sizeof(efcSummonGuardsShard_t), (s32 (*)(void *))efcSummonGuardsInitShard,
                    (s32 (*)(void *))efcSummonGuardsUpdateShard);
        utlPoolInit(&efcSummonGuardsPools->hit, 8, sizeof(efcSummonGuardsHit_t), (s32 (*)(void *))efcSummonGuardsInitHit,
                    (s32 (*)(void *))efcSummonGuardsUpdateHit);
        efcSummonGuardsSys->playSe(NULL);
    }

    slot = efcSummonGuardsSlot;
    frame = slot->frame;
    pools = slot->pool;
    efcSummonGuardsPools = pools;
    if (frame >= efcSummonGuardsFrames[2]) {
        if (frame < efcSummonGuardsFrames[3]) {
            utlPoolAlloc(&pools->sprite);
            utlPoolAlloc(&efcSummonGuardsPools->shard);
            if ((efcSummonGuardsSlot->frame ^ 1) & 1) {
                utlPoolAlloc(&efcSummonGuardsPools->hit);
            }
        }
    }
    utlPoolUpdate(&efcSummonGuardsPools->target);
    utlPoolUpdate(&efcSummonGuardsPools->sprite);
    utlPoolUpdate(&efcSummonGuardsPools->shard);
    utlPoolUpdate(&efcSummonGuardsPools->hit);
    return utlPoolCount(&efcSummonGuardsPools->target) ||
           utlPoolCount(&efcSummonGuardsPools->sprite) ||
           utlPoolCount(&efcSummonGuardsPools->shard) ||
           utlPoolCount(&efcSummonGuardsPools->hit);
}

INCLUDE_ASM(efcSummonGuardsUpdateTarget);
INCLUDE_ASM(efcSummonGuardsInitShard);
INCLUDE_ASM(efcSummonGuardsUpdateHit);
INCLUDE_ASM(efcWhateverDrillInitHit);
INCLUDE_ASM(efcWhateverDrillInitFade);
INCLUDE_ASM(efcWhateverDrillUpdateFade);
INCLUDE_ASM(efcSkillWhateverDrill);
INCLUDE_ASM(efcWhateverDrillUpdateHit);

s32 efcChillDrillInitSprite(efcChillDrillSprite_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcChillDrillSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcChillDrillUpdateSprite);
INCLUDE_ASM(efcChillDrillInitHit);
INCLUDE_ASM(efcChillDrillUpdateHit);

s32 efcChillDrillInitFlash(efcChillDrillFlash_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcChillDrillSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 2, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcChillDrillUpdateFlash);
INCLUDE_ASM(efcChillDrillInitAttack);

s32 efcChillDrillUpdateAttack(efcObj_t *obj)
{
    frmUnit_t *unit = &frmUnitWork->unit[(u8)efcChillDrillSys->rec[0][0].unit];

    if (unit->sprObj[0].sprObj->ecmState == 0 || unit->sprObj[0].sprObj->ecmState == 3) {
        return -1;
    }
    return 0;
}

INCLUDE_ASM(efcSkillChillDrill);
