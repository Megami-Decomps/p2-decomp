#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPreload.h"
#include "effect/efcRagnarok.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldAutoMap.h"
#include "shop/shopSell.h"

INCLUDE_ASM(efcBlackHoleInitParticle);
INCLUDE_ASM(efcBlackHoleUpdateParticle);
INCLUDE_ASM(efcBlackHoleInitHole);
INCLUDE_ASM(efcBlackHoleUpdateHole);

s32 efcBlackHoleInitLight(efcSlotElem_t *elem)
{
    elem->slot = efcBlackHoleSlot;
    return -1;
}

INCLUDE_ASM(efcBlackHoleUpdateLight);
INCLUDE_ASM(efcSkillBlackHole);
INCLUDE_ASM(efcBlackHoleDrawSprite);
INCLUDE_ASM(efcBlackHoleInitPull);
INCLUDE_ASM(efcBlackHoleUpdatePull);
INCLUDE_ASM(efcBlackHoleHitMain);
INCLUDE_ASM(efcDevilsReelsStepStart);
INCLUDE_ASM(efcDevilsReelsStepWait);
INCLUDE_ASM(efcDevilsReelsStepAddReel);
INCLUDE_ASM(efcDevilsReelsStepHideReel);
INCLUDE_ASM(efcDevilsReelsStepHit);
INCLUDE_ASM(efcDevilsReelsStepEndHits);
INCLUDE_ASM(efcDevilsReelsStepClose);
INCLUDE_ASM(efcDevilsReelsStepCamera);
INCLUDE_ASM(efcDevilsReelsInitFrame);
INCLUDE_ASM(efcDevilsReelsUpdateFrame);
INCLUDE_ASM(efcDevilsReelsInitReel);
INCLUDE_ASM(efcDevilsReelsUpdateReel);
INCLUDE_ASM(efcDevilsReelsInitHit);
INCLUDE_ASM(efcSkillDevilsReels);
INCLUDE_ASM(efcDevilsReelsUpdateHit);
INCLUDE_ASM(efcTrimurtiInitModel);
INCLUDE_ASM(efcTrimurtiInitSprite);
INCLUDE_ASM(efcTrimurtiUpdateSprite);
INCLUDE_ASM(efcSkillTrimurti);
INCLUDE_ASM(efcTrimurtiUpdateModel);

s32 efcDeathSpiritInitModel(void *elem)
{
    efcObj_t *obj = elem;
    efcSlot_t *slot;
    s16 index;
    s32 tpage;
    s16 clut;

    slot = efcDeathSpiritSlot;
    tpage = ((slot->tpageY & 0x100) >> 4) | ((slot->tpageX & 0x3FF) >> 6) | ((slot->tpageY & 0x200) << 2) | 0xC0;
    clut = (slot->clutY << 6) | ((slot->clutX >> 4) & 0x3F);
    obj->slot = slot;
    index = btlDebugFuncTableProcId0(slot->valueB, slot->ptrC, tpage, clut, &efcDeathSpiritSys->recEnd[2].efcRec44P4, 0);
    obj->sprObjB = index;
    btlCheckEffectSlotUsedSet(index);
    obj->index = 0x1000;
    efcDeathSpiritSys->playSe(0);
    return 0;
}

INCLUDE_ASM(efcDeathSpiritUpdateSprite);
INCLUDE_ASM(efcDeathSpiritInitSpirit);
INCLUDE_ASM(efcDeathSpiritUpdateSpirit);

#ifdef NON_MATCHING
/* Target-loop control flow, register allocation and delay-slot scheduling (239 words differ; 244 vs. 250 words). */
s32 efcSkillDeathSpirit(efcSys_t *sys)
{
    s32 split;
    s16 frame;
    efcDeathSpiritPools_t *pools;
    efcTargetList_t *list;
    efcTargetRec_t *rec;
    s32 i;
    s16 count;

    efcDeathSpiritSysCopy = sys;
    efcDeathSpiritSlotCopy = sys->slotCur;
    efcDeathSpiritSys = sys;
    efcDeathSpiritSlot = sys->slotCur;
    if (efcDeathSpiritSlot->frame == 0) {
        goto initialize;
    }

begin:
    split = efcDeathSpiritFrames[1];
    frame = efcDeathSpiritSlot->frame;
    efcDeathSpiritPools = efcDeathSpiritSlot->pool;
    if (frame >= split) {
        goto spiritPhase;
    }
    if ((frame ^ 1) & 1) {
        goto spritePhase;
    }

update:
    list = efcDeathSpiritTargetList;
    pools = efcDeathSpiritPools;
    frame = efcDeathSpiritSlot->frame;
    count = list->count;
    rec = list->rec;
    if (count > 0) {
        i = 0;
        do {
            s16 hitFrame = rec++->frame;
            if (hitFrame == frame) {
                efcRec44_t *target = efcDeathSpiritSys->rec[2] + i;
                if (target->unit != -1 && (list->mode == 0 || target->mode != 0)) {
                    s32 index = efcDeathSpiritSys->initPoolsProcB(0, list->sub);
                    if (index != -1) {
                        efcDeathSpiritSys->slotList[index].index = i;
                    }
                }
                efcDeathSpiritTargetList->done++;
            }
            list = efcDeathSpiritTargetList;
            count = list->count;
        } while (++i < count);
    }
    pools->targetsPending = list->done < count;
    utlPoolUpdate(&efcDeathSpiritPools->model);
    utlPoolUpdate(&efcDeathSpiritPools->sprite);
    utlPoolUpdate(&efcDeathSpiritPools->spirit);
    if (efcDeathSpiritPools->targetsPending) {
        return 1;
    }
    if (utlPoolCount(&efcDeathSpiritPools->model) || utlPoolCount(&efcDeathSpiritPools->sprite)) {
        return 1;
    }
    if (utlPoolCount(&efcDeathSpiritPools->spirit)) {
        return 1;
    }
    return 0;

spritePhase:
    i = 4;
    do {
        --i;
        utlPoolAlloc(&efcDeathSpiritPools->sprite);
    } while (i != 0);
    split = efcDeathSpiritFrames[1];
    frame = efcDeathSpiritSlot->frame;
    if (frame < split) {
        goto update;
    }
spiritPhase:
    if (frame < split + 16 && ((frame ^ 1) & 1)) {
        i = 4;
        do {
            --i;
            utlPoolAlloc(&efcDeathSpiritPools->spirit);
        } while (i != 0);
    }
    goto update;

initialize:
    sys->alloc(sizeof(*efcDeathSpiritPools));
    pools = efcDeathSpiritSlot->pool;
    pools->targetsPending = 1;
    efcDeathSpiritPools = pools;
    utlPoolInit(&pools->model, 1, 32, efcDeathSpiritInitModel, efcDeathSpiritUpdateModel);
    utlPoolAlloc(&efcDeathSpiritPools->model);
    utlPoolInit(&efcDeathSpiritPools->sprite, 32, 32, efcDeathSpiritInitSprite, efcDeathSpiritUpdateSprite);
    utlPoolInit(&efcDeathSpiritPools->spirit, 32, 32, efcDeathSpiritInitSpirit, efcDeathSpiritUpdateSpirit);
    {
        u16 hitFrame = efcDeathSpiritFrames[1] + 4;
        efcRec44_t *target;
        s32 filled = 0;
        list = efcDeathSpiritTargetList;
        list->sub = efcDeathSpiritHitMain;
        rec = list->rec;
        list->mode = 0;
        list->done = 0;
        list->count = 0;
        i = 0;
        do {
            rec++->frame = -1;
        } while (++i != 16);
        rec = list->rec;
        target = efcDeathSpiritSys->rec[2];
        do {
            if (target++->unit == -1) {
                break;
            }
            ++filled;
            rec++->frame = hitFrame;
            hitFrame = (u16)(hitFrame + 2);
        } while (filled != 16);
        list->count = filled;
    }
    goto begin;
}
#else
INCLUDE_ASM(efcSkillDeathSpirit);
#endif

INCLUDE_ASM(efcDeathSpiritInitHit);
INCLUDE_ASM(efcDeathSpiritInitHitSpirit);
INCLUDE_ASM(efcDeathSpiritUpdateHitSpirit);
INCLUDE_ASM(efcDeathSpiritHitMain);
INCLUDE_ASM(efcDeathSpiritInitSprite);
INCLUDE_ASM(efcEmitParticle);
INCLUDE_ASM(efcDeathSpiritUpdateHit);
INCLUDE_ASM(efcDeathSpiritUpdateModel);
INCLUDE_ASM(efcRagnarokInitModel);

s32 efcRagnarokUpdateModel(efcObj_t *obj)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(obj->sprObjB);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRagnarokInitSprite);
INCLUDE_ASM(efcRagnarokUpdateSprite);
INCLUDE_ASM(efcRagnarokInitFlame);
INCLUDE_ASM(efcRagnarokUpdateFlame);
INCLUDE_ASM(efcRagnarokInitFade);
INCLUDE_ASM(efcRagnarokUpdateFade);
INCLUDE_ASM(efcSkillRagnarok);

s32 efcRagnarokInitHit(efcObj_t *obj)
{
  efcSlot_t *v1;
  efcSys_t *v2;

  v1 = efcRagnarokSlot;
  v2 = efcRagnarokSys;
  obj->slot = efcRagnarokSlot;
  v2->checkRunningNopCB(v1->group, v1->index);
  return 0;
}

s32 efcRagnarokUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcRagnarokHitMain);
