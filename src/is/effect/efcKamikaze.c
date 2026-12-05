#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/frmForm.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcGry.h"
#include "effect/efcKamikaze.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSummonGuards.h"
#include "menu/menuCommon.h"

INCLUDE_ASM(efcKamikazeInitModel);

s32 efcKamikazeUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcKamikazeInitSprite);
INCLUDE_ASM(efcKamikazeInitMove);
INCLUDE_ASM(efcKamikazeUpdateMove);
INCLUDE_ASM(efcKamikazeInitFade);
INCLUDE_ASM(efcKamikazeUpdateFade);
INCLUDE_ASM(efcKamikazeMoveCameraSet);
INCLUDE_ASM(efcKamikazeMoveCamera);
INCLUDE_ASM(efcSkillKamikaze);

#ifdef NON_MATCHING
/* 19 of 18 words differ: nonmatch: 21 vs 18 words, frame and save order */
s32 efcKamikazeInitHit(efcKamikazeHit_t *a1)
{
  efcSlot_t *v1;
  efcSys_t *v2;

  v1 = efcKamikazeSlot;
  v2 = efcKamikazeSys;
  a1->scale = 4096;
  ((void (*)(s32, s32))v2->checkRunningNopCB)(v1->group, v1->index);
  a1->value = (s32)v1;
  return 0;
}
#else
INCLUDE_ASM(efcKamikazeInitHit);
#endif

s32 efcKamikazeUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcKamikazeHitMain);
INCLUDE_ASM(efcKamikazeUpdateSprite);
INCLUDE_ASM(efcLifeDrainDrawSprite);
INCLUDE_ASM(efcLifeDrainInitHit);
INCLUDE_ASM(efcSkillLifeDrain);
INCLUDE_ASM(efcLifeDrainUpdateHit);
INCLUDE_ASM(efcMegatonInitModel);

s32 efcMegatonUpdateModel(efcMegatonModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcMegatonInitSprite);
INCLUDE_ASM(efcMegatonUpdateSprite);

s32 efcMegatonInitHit(efcMegatonHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcMegatonSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 1, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcMegatonUpdateHit);
INCLUDE_ASM(efcMegatonInitFade);
INCLUDE_ASM(efcMegatonUpdateFade);

s32 efcSkillMegaton(efcSys_t *sys)
{
    efcSlot_t *slot;
    efcMegatonPools_t *pools;
    s32 *frames = efcMegatonFrames;

    efcMegatonSysCopy = sys;
    efcMegatonSlotCopy = sys->slotCur;
    efcMegatonSys = sys;
    efcMegatonSlot = sys->slotCur;
    if (efcMegatonSlot->frame == 0) {
        sys->alloc(sizeof(*pools));
        pools = efcMegatonSlot->pool;
        efcMegatonPools = pools;
        utlPoolInit(&pools->model.pool, 1, 24, efcMegatonInitModel, efcMegatonUpdateModel);
        utlPoolInit(&efcMegatonPools->sprite.pool, 1, 24, efcMegatonInitSprite, efcMegatonUpdateSprite);
        utlPoolInit(&efcMegatonPools->hit.pool, 1, 24, efcMegatonInitHit, efcMegatonUpdateHit);
        utlPoolInit(&efcMegatonPools->fade.pool, 1, 24, efcMegatonInitFade, efcMegatonUpdateFade);
        utlPoolAlloc(&efcMegatonPools->fade.pool);
        efcMegatonSys->playSe(NULL);
    }
    slot = efcMegatonSlot;
    pools = slot->pool;
    efcMegatonPools = pools;
    if (slot->frame == frames[0]) {
        utlPoolAlloc(&pools->sprite.pool);
    }
    if (efcMegatonSlot->frame == frames[1]) {
        utlPoolAlloc(&efcMegatonPools->model.pool);
        utlPoolAlloc(&efcMegatonPools->hit.pool);
    }
    utlPoolUpdate(&efcMegatonPools->model.pool);
    utlPoolUpdate(&efcMegatonPools->sprite.pool);
    utlPoolUpdate(&efcMegatonPools->hit.pool);
    utlPoolUpdate(&efcMegatonPools->fade.pool);
    return utlPoolCount(&efcMegatonPools->model.pool) || utlPoolCount(&efcMegatonPools->sprite.pool) ||
           utlPoolCount(&efcMegatonPools->hit.pool) || utlPoolCount(&efcMegatonPools->fade.pool);
}
