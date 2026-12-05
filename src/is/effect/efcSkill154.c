#include "common.h"
#include "battle/btlBgTable22.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/frmForm.h"
#include "contact/emtEmotion.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSkill154.h"
#include "effect/efcStagnantAir.h"
#include "facility/fclPersona.h"
#include "field/fldAutoMap.h"
#include "field/fldQuest.h"
#include "gte/gteMatrix.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"

static inline void efcRPrepare_154(void)
{
    void *buf = efcRSlot_154->pool;
    efcRWork_154P_t *work;
    efcTargetRec_t *entry;
    const s8 *units;
    s32 i;

    efcRPools_154 = buf;
    work = efcRWork_154;
    entry = work->rec;
    work->hitFunc = efcRHitMain_154;
    work->flag = 0;
    work->count = 0;
    work->targetCount = 0;
    for (i = 0; i < 16; i++) {
        entry[i].frame = -1;
    }
    units = (const s8 *)efcRSys_154 + __builtin_offsetof(efcSys_t, rec[2][0].unit);
    i = 0;
    do {
        if (units[i * sizeof(efcRec44_t)] == -1) {
            break;
        }
        (entry++)->frame = 2 * i;
    } while (++i != 16);
    work->targetCount = i;
}
static inline s32 efcRFrameIsDue_154(const efcTargetRec_t *entry, const s16 *current)
{
    return entry->frame == *current;
}
static inline s32 efcRCheck_154(void *buf, s16 frame)
{
    efcRWork_154P_t *work;
    efcTargetRec_t *entry;
    s32 i = 0;

    efcRPools_154 = buf;
    work = efcRWork_154;
    entry = work->rec;
    while (i < work->targetCount) {
        s32 due = efcRFrameIsDue_154(entry, &frame);
        ++entry;
        if (due) {
            efcSys_t *sys = efcRSys_154;
            efcRec44_t *target = sys->rec[2] + i;
            if (target->unit != -1 && (work->flag == 0 || target->mode != 0)) {
                s32 hitSlot = sys->initPoolsProcB(0, work->hitFunc);
                if (hitSlot != -1) {
                    efcRSys_154->slotList[hitSlot].index = i;
                }
            }
            efcRWork_154->count++;
        }
        work = efcRWork_154;
        ++i;
    }
    return work->count < work->targetCount;
}

static inline efcRec44_t *efcRMoveRecord(efcRec44_t (*records)[16], efcSlot_t *slot)
{
    s16 group = slot->group;
    s16 index = slot->index;
    s32 offset = index * (s32)sizeof((*records)[0]) + group * (s32)sizeof(*records);
    return (efcRec44_t *)((u8 *)records + offset);
}

s32 efcSkillR_154(efcSys_t *sys)
{
    efcRSysCopy_154 = sys;
    efcRSlotCopy_154 = sys->slotCur;
    efcRSys_154 = sys;
    efcRSlot_154 = sys->slotCur;
    if (!efcRSlot_154->frame) {
        sys->alloc(4);
        efcRPrepare_154();
    }
    return efcRCheck_154(efcRSlot_154->pool, efcRSlot_154->frame);
}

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
