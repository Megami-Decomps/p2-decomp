#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcDarkSaber.h"
#include "gte/gteMatrix.h"

static inline efcRec44_t *efcDarkSaberRecord(efcRec44_t (*records)[16], efcSlot_t *slot)
{
    s16 group = slot->group;
    s16 index = slot->index;
    s32 indexOffset = index * (s32)sizeof((*records)[0]);
    s32 groupOffset = group * (s32)sizeof(*records);
    s32 offset = indexOffset + groupOffset;
    return (efcRec44_t *)((u8 *)records + offset);
}

#ifdef NON_MATCHING
/* Record position loads and texture-argument scheduling (18 words differ) */
s32 efcDarkSaberInitModel(efcObj_t *obj)
{
    efcDirectedModelVectorInit_t displacement;
    u32 displacementZ = lit_InitDarkSaberInitModel_08c101ac.words[1];
    u32 displacementXY = lit_InitDarkSaberInitModel_08c101ac.words[0];
    efcDirectedModelVectorInit_t rotation;
    union {
        MATRIX matrix;
        struct {
            u32 basis[5];
            s32 translation[3];
        } words;
    } transform;
    efcSlot_t *slot = efcDarkSaberSlot;
    efcDirectedModelPools_t *pools = efcDarkSaberPools;
    efcRec44_t (*records)[16] = efcDarkSaberSys->rec;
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
    s32 *ptrC;
    displacement.words[0] = displacementXY;
    displacement.words[1] = displacementZ;
    aimOffset = pools->targetIndex * (s32)sizeof(**records);
    target = &((efcRec44_t *)((u8 *)records + aimOffset))->efcRec44S24;
    origin = &efcDarkSaberRecord(records, slot)->efcRec44S24;
    targetX = target->positionX;
    originX = origin->positionX;
    targetZ = target->posumudiValue;
    originZ = origin->posumudiValue;
    dx = originX - targetX;
    dz = originZ - targetZ;
    angleWord0 = lit_InitDarkSaberInitModel_08c101a4.words[0];
    angleWord1 = lit_InitDarkSaberInitModel_08c101a4.words[1];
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
    records = efcDarkSaberSys->rec;
    offsetX = displacement.vector.vx;
    targetIndex = slot->index;
    groupIndex = slot->group;
    recordOffset = targetIndex * (s32)sizeof(**records) + groupIndex * (s32)sizeof(*records);
    record = (efcRec44_t *)(recordOffset + (u32)records);
    slot = efcDarkSaberSlot;
    transform.matrix.t[0] = record->efcRec44S24.positionX + offsetX;
    translationY = record->efcRec44S24.count + displacement.vector.vy;
    tpageY = slot->tpageY;
    tpageX = slot->tpageX;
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
INCLUDE_ASM(efcDarkSaberInitModel);
#endif

s32 efcDarkSaberUpdateModel(efcHamaModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->scale);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcDarkSaberInitHit);
INCLUDE_ASM(efcSkillDarkSaber);
INCLUDE_ASM(efcDarkSaberUpdateHit);
