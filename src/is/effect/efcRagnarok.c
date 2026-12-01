#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcRagnarok.h"
#include "system/sysBoot.h"

INCLUDE_ASM(efcBlackHoleInitParticle);
INCLUDE_ASM(efcBlackHoleUpdateParticle);
INCLUDE_ASM(efcBlackHoleInitHole);
INCLUDE_ASM(efcBlackHoleUpdateHole);

s32 efcBlackHoleInitLight(s32 *elem)
{
    elem[2] = efcBlackHoleSlot;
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

s32 efcDeathSpiritInitModel(efcObj_t *obj)
{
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
INCLUDE_ASM(efcSkillDeathSpirit);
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
  ((void (*)(u32, u32))v2->checkRunningNopCB)(v1->group, v1->index);
  return 0;
}

s32 efcRagnarokUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcRagnarokHitMain);
