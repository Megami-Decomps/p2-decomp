#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcStagnantAir.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"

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

#ifdef NON_MATCHING
/* 64 of 71 words differ: compiles: header fn ptr types, rec[g][i]; was nonmatch before header change */
s32 efcMedusasEyeUpdateSprite(efcObj_t *a1)
{
    s32 index;
    sprObj_t *v3;

    index = a1->index;
    v3 = &fldCharaSprPool->obj[index];
    if (!fldCharaSprPool->obj[index].sprObjCreateState || fldCharaSprPool->obj[index].sprObjCreateState == 3) {
        sprObjFree(index);
        return -1;
    } else {
        efcMedusasEyeSys->checkRunningNopB(&fldCharaSprPool->obj[index], &efcMedusasEyeSys->rec[0][0].efcRec44S24, &a1->sprObj);
        v3->prio = frmUnitWork->unit[(u8)efcMedusasEyeSys->rec[a1->slot->index][a1->slot->group].unit].sprObj[0].sprObj->unitStatusIconsFlags & 0xFFF8;
        return 0;
    }
}
#else
INCLUDE_ASM(efcMedusasEyeUpdateSprite);
#endif

INCLUDE_ASM(efcMedusasEyeUpdateSpriteRetMSet);

s32 efcMedusasEyeUpdateSpriteRetM1(void *elem)
{
    return -1;
}

INCLUDE_ASM(efcSkillMedusasEye);
