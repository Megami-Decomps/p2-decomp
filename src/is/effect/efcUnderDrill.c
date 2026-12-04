#include "common.h"
#include "battle/btlBgTable22.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "contact/emtEmotion.h"
#include "debug/dbgHit.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcBladeOfFury.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcUnderDrill.h"
#include "facility/fclPersona.h"
#include "gte/gteMatrix.h"
#include "shop/shopSell.h"

static inline efcRec44_t *efcDarkFieryFuryRecord(efcRec44_t (*records)[16], efcSlot_t *slot)
{
    s16 index = slot->index;
    s16 group = slot->group;
    s32 indexOffset = index * (s32)sizeof((*records)[0]);
    s32 groupOffset = group * (s32)sizeof(*records);
    s32 offset = indexOffset + groupOffset;
    return (efcRec44_t *)((u8 *)records + offset);
}

INCLUDE_ASM(efcSkillDarkFieryFury);

#ifdef NON_MATCHING
/* Shared InitModel sibling load order and texture argument scheduling (18 words differ) */
s32 efcDarkFieryFuryInitModel(efcObj_t *obj)
{
    efcDarkFieryFuryVectorInit_t displacement;
    u32 displacementZ = lit_InitDarkFieryFuryInitModel_08c0fa30.words[1];
    u32 displacementXY = lit_InitDarkFieryFuryInitModel_08c0fa30.words[0];
    efcDarkFieryFuryVectorInit_t rotation;
    union {
        MATRIX matrix;
        struct {
            u32 basis[5];
            s32 translation[3];
        } words;
    } transform;
    efcSlot_t *slot = efcDarkFieryFurySlot;
    efcModelHitPools_t *pools = efcDarkFieryFuryPool;
    efcRec44_t (*records)[16] = efcDarkFieryFurySys->rec;
    efcRec44S24_t *origin;
    efcRec44S24_t *target;
    efcRec44_t *record;
    s32 dx, dz;
    s32 targetZ, targetX;
    s32 originZ, originX;
    s32 heading;
    s32 groupIndex, targetIndex, recordOffset;
    s32 aimOffset;
    u32 angleWord0, angleWord1;
    u16 tpageY, tpageX;
    s16 clutX, clutY;
    s16 tpage, clut;
    s32 tpageLow, tpageHigh, tpageColumn, clutColumn;
    s16 offsetX, offsetZ;
    s32 translationY, translationZ;
    btlEffectNodeMatrixArgB_t *valueB;
    void *ptrC;
    displacement.words[0] = displacementXY;
    displacement.words[1] = displacementZ;
    aimOffset = pools->targetIndex * (s32)sizeof(**records);
    target = &((efcRec44_t *)((u8 *)records + aimOffset))->efcRec44S24;
    origin = &efcDarkFieryFuryRecord(records, slot)->efcRec44S24;
    targetX = target->positionX;
    targetZ = target->posumudiValue;
    originX = origin->positionX;
    originZ = origin->posumudiValue;
    dx = originX - targetX;
    dz = originZ - targetZ;
    angleWord0 = lit_InitDarkFieryFuryInitModel_08c0fa28.words[0];
    angleWord1 = lit_InitDarkFieryFuryInitModel_08c0fa28.words[1];
    obj->slot = slot;
    rotation.words[0] = angleWord0;
    rotation.words[1] = angleWord1;
    heading = ratan2((s16)dx, (s16)dz);
    rotation.angles[1] = heading;
    transform.words.basis[0] = 4096;
    transform.words.basis[2] = 4096;
    transform.words.basis[4] = 4096;
    transform.words.basis[1] = 0;
    transform.words.basis[3] = 0;
    transform.words.translation[0] = 0;
    transform.words.translation[1] = 0;
    transform.words.translation[2] = 0;
    gteLoadRotMatrixZYX(rotation.angles, &transform.matrix);
    PushMatrix();
    ApplyMatrixSV(&transform.matrix, &displacement.vector, &displacement.vector);
    PopMatrix();

    slot = obj->slot;
    records = efcDarkFieryFurySys->rec;
    offsetX = displacement.vector.vx;
    targetIndex = slot->index;
    groupIndex = slot->group;
    recordOffset = targetIndex * (s32)sizeof(**records) + groupIndex * (s32)sizeof(*records);
    record = (efcRec44_t *)(recordOffset + (u32)records);
    slot = efcDarkFieryFurySlot;
    transform.matrix.t[0] = record->efcRec44S24.positionX + offsetX;
    tpageY = slot->tpageY;
    tpageX = slot->tpageX;
    translationY = record->efcRec44S24.count + displacement.vector.vy;
    clutY = slot->clutY;
    clutX = slot->clutX;
    transform.matrix.t[1] = translationY;
    tpageLow = (tpageY & 0x100) >> 4;
    tpageColumn = (tpageX >> 6) & 0xF;
    translationZ = record->efcRec44S24.posumudiValue;
    offsetZ = displacement.vector.vz;
    tpageHigh = (tpageY & 0x200) << 2;
    clutColumn = (clutX >> 4) & 0x3F;
    tpage = tpageLow | tpageColumn | tpageHigh | 0xC0;
    ptrC = slot->ptrC;
    valueB = slot->valueB;
    clut = (clutY << 6) | clutColumn;
    transform.matrix.t[2] = translationZ + offsetZ;
    obj->index = btlDebugFuncTableProcId0(valueB, ptrC, tpage, clut, &transform.matrix, 0);
    btlCheckEffectSlotUsedSet(obj->index);
    obj->sprObjB = 4096;
    return 0;
}
#else
INCLUDE_ASM(efcDarkFieryFuryInitModel);
#endif

s32 efcDarkFieryFuryUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcDarkFieryFuryInitHit);
INCLUDE_ASM(efcDarkFieryFuryHitMain);
INCLUDE_ASM(efcDarkFieryFuryUpdateHit);
INCLUDE_ASM(efcUnderDrillRotateVec);
INCLUDE_ASM(efcUnderDrillUpdateShard);
INCLUDE_ASM(efcSkillUnderDrill);
INCLUDE_ASM(efcUnderDrillUpdateHitShard);
INCLUDE_ASM(efcUnderDrillInitHit);
INCLUDE_ASM(efcUnderDrillHitMain);
INCLUDE_ASM(efcUnderDrillInitHitShard);
INCLUDE_ASM(efcUnderDrillEmitParticle);
INCLUDE_ASM(efcUnderDrillUpdateHit);
INCLUDE_ASM(efcUnderDrillInitShard);
INCLUDE_ASM(efcMG34InitFade);
INCLUDE_ASM(efcMG34UpdateFade);
INCLUDE_ASM(efcMG34InitSprite);
INCLUDE_ASM(efcMG34UpdateSprite);
INCLUDE_ASM(efcMG34InitHit);
INCLUDE_ASM(efcSkillMG34);
INCLUDE_ASM(efcMG34UpdateHit);

s32 efcLonginusCopyInitHit(efcObj_t *a1)
{
    efcSlot_t *slot;
    s16 sprObj;

    slot = efcLonginusCopySlot;
    a1->slot = slot;
    ((void (*)(s32, s32))efcLonginusCopySys->checkRunningNopCB)(slot->group, slot->index);
    sprObj = sprObjCreate(&a1->slot->x, &a1->slot->attr, a1->slot->anim, a1->slot->animData);
    a1->sprObjB = sprObj;
    sprObjSetAnim(sprObj, 0, 0);
    a1->index = 4096;
    efcLonginusCopySys->playSe(NULL);
    return 0;
}

INCLUDE_ASM(efcSkillLonginusCopy);
INCLUDE_ASM(efcLonginusCopyUpdateHit);
