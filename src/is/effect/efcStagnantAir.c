#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/frmForm.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcGry.h"
#include "effect/efcHolyArk.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcStagnantAir.h"
#include "effect/efcSummonGuards.h"
#include "field/fldChara.h"
#include "field/fldQuest.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"

static inline void efcMedusasEyeSetDirection(frmUnitWork_t *form, s32 unit, u8 index)
{
    frmCmdArgs_t args;
    efcMedusasEyeDirections_t directions = lit_InitSkillMedusasEye_08c0ed5c;
    frmUnit_t *actor = &form->unit[index];

    args.unit = unit;
    args.mode = 0;
    args.skillTargetSide = directions.direction[actor->drawFlags];
    frmSetUnitDir(&args);
}

INCLUDE_ASM(efcSkillStagnantAir);
INCLUDE_ASM(efcStagnantAirInitShard);
INCLUDE_ASM(efcStagnantAirUpdateShard);
INCLUDE_ASM(efcStagnantAirHitMain);
INCLUDE_ASM(efcMedusasEyeInitModel);

s32 efcMedusasEyeUpdateModel(efcMedusasEyeModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcMedusasEyeInitSprite);

s32 efcMedusasEyeUpdateSprite(efcObj_t *work)
{
    s16 index;
    sprObj_t *sprites;
    sprObj_t *sprite;

    index = work->index;
    sprites = fldCharaSprPool->obj;
    sprite = &sprites[index];
    if (!sprite->sprObjCreateState || sprite->sprObjCreateState == 3) {
        sprObjFree(index);
        return -1;
    } else {
        efcMedusasEyeSys->checkRunningNopB(sprite, &efcMedusasEyeSys->rec[0][0].efcRec44S24, &work->sprObj);
        sprite->prio = frmUnitWork->unit[(u8)efcMedusasEyeSys->rec[work->slot->group][work->slot->index].unit].sprObj[0].sprObj->unitStatusIconsFlags & 0xFFF8;
        return 0;
    }
}

INCLUDE_ASM(efcMedusasEyeUpdateSpriteRetMSet);

s32 efcMedusasEyeUpdateSpriteRetM1(void *elem)
{
    return -1;
}

s32 efcSkillMedusasEye(efcSys_t *sys)
{
    enum { ELEMENT_SIZE = 0x18 };
    efcMedusasEyePoolSet_t *pools;

    efcMedusasEyeSysCopy = sys;
    efcMedusasEyeSlotCopy = sys->slotCur;
    efcMedusasEyeSys = sys;
    efcMedusasEyeSlot = sys->slotCur;
    if (efcMedusasEyeSlot->frame == 0) {
        sys->alloc(sizeof(*pools));
        pools = efcMedusasEyeSlot->pool;
        efcMedusasEyePools = pools;
        utlPoolInit(&pools->model, 1, ELEMENT_SIZE,
                    (s32 (*)(void *))efcMedusasEyeInitModel, (s32 (*)(void *))efcMedusasEyeUpdateModel);
        utlPoolInit(&efcMedusasEyePools->sprite, 1, sizeof(efcMedusasEyeInitSpriteWork_t),
                    (s32 (*)(void *))efcMedusasEyeInitSprite, (s32 (*)(void *))efcMedusasEyeUpdateSprite);
        utlPoolInit(&efcMedusasEyePools->target, 1, ELEMENT_SIZE,
                    (s32 (*)(void *))efcMedusasEyeUpdateSpriteRetMSet, efcMedusasEyeUpdateSpriteRetM1);
        utlPoolAlloc(&efcMedusasEyePools->target);
        efcMedusasEyeSys->playSe(NULL);
        {
            s8 unit = efcMedusasEyeSys->rec[0][0].unit;
            efcMedusasEyeSetDirection(frmUnitWork, unit, unit);
        }
    }

    pools = efcMedusasEyeSlot->pool;
    efcMedusasEyePools = pools;
    if (efcMedusasEyeSlot->frame == efcMedusasEyeEndFrame[0]) {
        utlPoolAlloc(&pools->model);
        utlPoolAlloc(&efcMedusasEyePools->sprite);
    }
    utlPoolUpdate(&efcMedusasEyePools->model);
    utlPoolUpdate(&efcMedusasEyePools->sprite);
    utlPoolUpdate(&efcMedusasEyePools->target);
    return utlPoolCount(&efcMedusasEyePools->model) ||
           utlPoolCount(&efcMedusasEyePools->sprite) ||
           utlPoolCount(&efcMedusasEyePools->target);
}
