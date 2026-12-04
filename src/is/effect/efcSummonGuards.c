#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/frmForm.h"
#include "contact/comCmd.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcGry.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSummonGuards.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"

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

#ifdef NON_MATCHING
/* slot and frame snapshots across the initialization and sound branches (30 words differ) */
s32 efcSkillWhateverDrill(efcSys_t *sys)
{
    efcSlot_t *slot;
    efcWhateverDrillPools_t *pools;
    s16 frame;
    s32 start;

    efcWhateverDrillSysCopy = sys;
    efcWhateverDrillSlotCopy = sys->slotCur;
    efcWhateverDrillSys = sys;
    efcWhateverDrillSlot = sys->slotCur;
    if (!efcWhateverDrillSlot->frame) {
        sys->alloc(sizeof(*pools));
        pools = efcWhateverDrillSlot->pool;
        efcWhateverDrillPools = pools;
        utlPoolInit(&pools->hit, 8, sizeof(efcWhateverDrillHit_t),
                    (s32 (*)(void *))efcWhateverDrillInitHit, (s32 (*)(void *))efcWhateverDrillUpdateHit);
        utlPoolInit(&efcWhateverDrillPools->fade, 1, sizeof(efcWhateverDrillFade_t),
                    (s32 (*)(void *))efcWhateverDrillInitFade, (s32 (*)(void *))efcWhateverDrillUpdateFade);
        utlPoolAlloc(&efcWhateverDrillPools->fade);
    }
    slot = efcWhateverDrillSlot;
    start = efcSkillWhateverDrillTable[1];
    efcWhateverDrillPools = slot->pool;
    if (slot->frame == start) {
        efcWhateverDrillSys->playSe(NULL);
        slot = efcWhateverDrillSlot;
        start = efcSkillWhateverDrillTable[1];
    }
    frame = slot->frame;
    if (frame >= start) {
        if (frame < efcSkillWhateverDrillTable[2]) {
            if (!(frame & 3)) {
                utlPoolAlloc(&efcWhateverDrillPools->hit);
            }
        }
    }
    utlPoolUpdate(&efcWhateverDrillPools->hit);
    utlPoolUpdate(&efcWhateverDrillPools->fade);
    if (!utlPoolCount(&efcWhateverDrillPools->hit) && !utlPoolCount(&efcWhateverDrillPools->fade)) {
        frmCmdArgs_t args;
        efcRec44_t *actor = efcWhateverDrillSys->rec[0];
        args.unit = actor->unit;
        args.skillTargetSide = frmUnitWork->unit[(u8)actor->unit].drawState;
        frmSetUnitAnim(&args);
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM(efcSkillWhateverDrill);
#endif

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
