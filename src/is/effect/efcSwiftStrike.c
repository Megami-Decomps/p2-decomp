#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcSwiftStrike.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"

INCLUDE_ASM(efcStunClawInitModel);

s32 efcStunClawUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcStunClawInitHit);
INCLUDE_ASM(efcSkillStunClaw);
INCLUDE_ASM(efcStunClawUpdateHit);

#ifdef NON_MATCHING
/* 32 of 37 words differ: x/attr closed; 32 off: gcc hoists the efcSwiftStrikeBuf load to entry (retail mid-block), extra word; tried buf local early/late; same shape as efcMaelstromInitModel (11 off) */
s32 efcSwiftStrikeInitModel(efcSwiftStrikeModel_t *a1)
{
    efcSlot_t *slot;
    btlEffectNodeMatrixArgB_t *valueB;
    s32 *ptrC;
    s32 *buf;
    s32 tpage;
    s32 clut;
    s32 index;

    slot = efcSwiftStrikeSlot;
    valueB = slot->valueB;
    ptrC = slot->ptrC;
    tpage = (1 << 7) | (2 << 5) | ((slot->tpageY & 0x100) >> 4) | ((slot->tpageX & 0x3FF) >> 6) | ((slot->tpageY & 0x200) << 2);
    clut = (slot->clutY << 6) | ((slot->clutX >> 4) & 0x3F);
    buf = efcSwiftStrikeBuf;
    a1->slot = slot;
    index = btlDebugFuncTableProcId0(valueB, ptrC, tpage, clut, buf, 0);
    a1->index = index;
    btlCheckEffectSlotUsedSet(index);
    return 0;
}
#else
INCLUDE_ASM(efcSwiftStrikeInitModel);
#endif

s32 efcSwiftStrikeUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSwiftStrikeInitDust);
INCLUDE_ASM(efcSwiftStrikeInitBurst);
INCLUDE_ASM(efcSwiftStrikeUpdateBurst);

s32 efcSwiftStrikeInitHideUnit(efcSwiftStrikeHideUnit_t *a1)
{
    frmUnit_t *unit;
    frmSprObj_t *sprObj;
    frmSprObj_t *subSprObj;

    unit = &frmUnitWork->unit[(u8)efcSwiftStrikeSys->rec[0][efcSwiftStrikePool->lastIndex].unit];
    sprObj = unit->sprObj[0].sprObj;
    subSprObj = unit->sprObj[0].subSprObj;
    a1->slotCur = efcSwiftStrikeSlot;
    sprObj->flags &= ~2;
    if (subSprObj != (frmSprObj_t *)-1) {
        subSprObj->flags &= ~2;
    }
    return 0;
}

INCLUDE_ASM(efcSwiftStrikeUpdateHideUnit);
INCLUDE_ASM(efcSkillSwiftStrike);

s32 efcSwiftStrikeInitHit(efcObj_t *obj)
{
  efcSlot_t *v1;
  efcSys_t *v2;

  v1 = efcSwiftStrikeSlot;
  v2 = efcSwiftStrikeSys;
  obj->slot = efcSwiftStrikeSlot;
  v2->checkRunningNopCB(v1->group, v1->index);
  return 0;
}

s32 efcSwiftStrikeUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcSwiftStrikeHitMain);
INCLUDE_ASM(efcSwiftStrikeUpdateDust);
