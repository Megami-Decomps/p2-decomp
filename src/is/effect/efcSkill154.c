#include "common.h"
#include "battle/frmForm.h"
#include "effect/efcSkill154.h"
#include "gte/gteMatrix.h"
#include "section/bss_0001.h"

static inline efcRec44_t *efcRMoveRecord(efcRec44_t (*records)[16], efcSlot_t *slot)
{
    s16 group = slot->group;
    s16 index = slot->index;
    s32 offset = index * (s32)sizeof((*records)[0]) + group * (s32)sizeof(*records);
    return (efcRec44_t *)((u8 *)records + offset);
}

INCLUDE_ASM(efcSkillR_154);

#ifdef NON_MATCHING
/* One fewer record-base adjustment; angle and position scheduling (78 positional words differ) */
s32 efcRInitMove_154(efcRInitMove154Work_t *work)
{
    efcRMoveAngles154_t angles;
    frmCmdArgs_t cmd;
    union {
        MATRIX matrix;
        struct {
            u32 basis[5];
            s32 translation[3];
        } words;
    } rotation;
    efcSlot_t *slot = efcRSlot_154;
    efcRec44_t (*records)[16] = efcRSys_154->rec;
    efcRec44_t *target;
    s8 unitId;
    s8 mode;
    frmUnit_t *unit;
    efcRec44_t *caster;
    s32 victimX, victimZ, casterX, casterZ;
    s16 deltaX, deltaZ;
    s32 homeXY, homeZ;
    u32 angleWord0, angleWord1;
    s32 angle;
    u16 movedX, movedY, movedZ;
    frmSprObj_t *primary, *secondary;
    s32 flags, movedXY, movedZWord;

    work->slot = slot;
    target = efcRMoveRecord(records, slot);
    unitId = target->unit;
    if (unitId == -1)
        return -1;
    mode = target->mode;
    if (mode == 0)
        return -1;
    if (mode == 127)
        return -1;

    cmd.unit = unitId;
    cmd.skillTargetSide = 1;
    frmSetUnitAnim(&cmd);
    caster = &efcRSys_154->rec[0][0];
    unit = &frmUnitWork->unit[(u8)target->unit];
    angleWord1 = lit_InitRInitMove154_08c0effc.words[1];
    angleWord0 = lit_InitRInitMove154_08c0effc.words[0];
    victimZ = target->serialB;
    victimX = target->obj;
    casterX = caster->obj;
    casterZ = caster->serialB;
    deltaX = casterX - victimX;
    deltaZ = casterZ - victimZ;
    homeZ = unit->homePosZ;
    homeXY = unit->homePos;
    work->pos = homeXY;
    work->valueB = homeZ;
    work->offset.vx = 0;
    work->offset.vy = 0;
    work->offset.vz = -512;
    angles.words[0] = angleWord0;
    angles.words[1] = angleWord1;
    angle = ratan2(deltaX, deltaZ);
    angles.axis[1] = angle;
    rotation.words.basis[0] = 4096;
    rotation.words.basis[2] = 4096;
    rotation.words.basis[4] = 4096;
    rotation.words.basis[1] = 0;
    rotation.words.basis[3] = 0;
    rotation.words.translation[0] = 0;
    rotation.words.translation[1] = 0;
    rotation.words.translation[2] = 0;
    gteLoadRotMatrixZYX(angles.axis, &rotation.matrix);
    PushMatrix();
    ApplyMatrixSV(&rotation.matrix, &work->offset, &work->offset);
    PopMatrix();
    movedX = work->vec;
    movedZ = work->valueD;
    movedY = work->valueC;
    primary = unit->sprObj[0].sprObj;
    movedX += unit->homePosition.vx;
    movedY += unit->homePosition.vy;
    movedZ += unit->homePosition.vz;
    unit->homePosition.vx = movedX;
    unit->homePosition.vy = movedY;
    flags = primary->flags;
    unit->homePosition.vz = movedZ;
    movedXY = unit->homePos;
    movedZWord = unit->homePosZ;
    secondary = unit->sprObj[0].subSprObj;
    primary->flags = flags & ~2;
    unit->posZWord = movedZWord;
    unit->pos = movedXY;
    if (secondary != (frmSprObj_t *)-1)
        secondary->flags &= ~2;
    efcRSys_154->playSe(NULL);
    return 0;
}
#else
INCLUDE_ASM(efcRInitMove_154);
#endif

INCLUDE_ASM(efcRUpdateMove_154);
INCLUDE_ASM(efcRHitMain_154);
