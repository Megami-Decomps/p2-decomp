#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPreload.h"
#include "casino/bngBingo.h"
#include "effect/efcFeralStep.h"
#include "effect/efcSealsRaid.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldAutoMap.h"
#include "lib/crt/crt0.h"
#include "quest/qstEditor.h"
#include "shop/shopSell.h"

#ifdef NON_MATCHING
/* Loop layout and register allocation (79 words differ) */
s32 efcSkillFeralStep(efcSys_t *sys)
{
    efcFeralStepWork_t *work;
    efcFeralStepEntry_t *entry;
    efcSys_t *activeSys;
    efcRec44_t *rec;
    s32 *busy;
    s32 *result;
    s32 i, offset, child;
    s16 count, frame;
    efcSlot_t *slot;

    efcFeralStepSysCopy = sys;
    efcFeralStepSlotCopy = sys->slotCur;
    efcFeralStepSys = sys;
    efcFeralStepSlot = sys->slotCur;
    if (efcFeralStepSlot->frame == 0) {
        goto init;
    }
update:
    slot = efcFeralStepSlot;
    busy = slot->pool;
    efcFeralStepBuf = busy;
    work = efcFeralStepWork;
    count = work->value;
    frame = slot->frame;
    entry = work->buf;
    result = busy;
    if (count > 0) {
        i = 0;
        offset = 0;
        goto visit;
    }
    goto done;

next:
    work = efcFeralStepWork;
    ++i;
    count = work->value;
    offset += sizeof(efcRec44_t);
    if (i >= count) {
        goto finish;
    }
visit:
    if (entry++->frame != frame) {
        goto next;
    }
    activeSys = efcFeralStepSys;
    rec = (efcRec44_t *)((u8 *)activeSys + offset + __builtin_offsetof(efcSys_t, rec[2]));
    if (rec->unit == -1) {
        goto complete;
    }
    if (__builtin_expect(work->flag == 0, 0)) {
        goto spawn;
    }
    if (rec->mode != 0) {
        goto spawn;
    }
complete:
    {
        efcFeralStepWork_t *completed = efcFeralStepWork;
        completed->count++;
        work = completed;
    }
advance:
    count = work->value;
    ++i;
    offset += sizeof(efcRec44_t);
    if (i < count) {
        goto visit;
    }
finish:
    result = efcFeralStepBuf;
done:
    *busy = work->count < count;
    return *result;

spawn:
    child = activeSys->initPoolsProcB(0, work->hitMain);
    if (child == -1) {
        goto complete;
    }
    efcFeralStepSys->slotList[child].index = i;
    {
        efcFeralStepWork_t *completed = efcFeralStepWork;
        completed->count++;
        work = completed;
    }
    goto advance;

init:
    {
        efcFeralStepWork_t *newWork;
        efcFeralStepEntry_t *clear;
        const u8 *target;
        s32 j;
        sys->alloc(sizeof(s32));
        busy = efcFeralStepSlot->pool;
        newWork = efcFeralStepWork;
        entry = newWork->buf;
        *busy = 1;
        newWork->hitMain = efcFeralStepHitMain;
        efcFeralStepBuf = busy;
        newWork->flag = 0;
        newWork->count = 0;
        newWork->value = 0;
        clear = entry;
        j = 0;
        do {
            ++j;
            clear++->frame = -1;
        } while (j != 16);
        target = (const u8 *)&efcFeralStepSys->rec[2] + __builtin_offsetof(efcRec44_t, unit);
        j = 0;
        do {
            s8 unit = *(const s8 *)target;
            target += sizeof(efcRec44_t);
            if (unit == -1) {
                break;
            }
            entry++->frame = (s16)(j * 2);
        } while (++j != 16);
        newWork->value = j;
    }
    goto update;
}
#else
INCLUDE_ASM(efcSkillFeralStep);
#endif

INCLUDE_ASM(efcFeralStepInitHit);
INCLUDE_ASM(efcFeralStepUpdateHit);
INCLUDE_ASM(efcFeralStepHitMain);
INCLUDE_ASM(efcDustCloudInitShard);
INCLUDE_ASM(efcDustCloudUpdateShard);
INCLUDE_ASM(efcSkillDustCloud);
INCLUDE_ASM(efcSkillMirage);

s32 efcMirageInitHit(efcMirageHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcMirageSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcMirageUpdateHit);
INCLUDE_ASM(efcMirageHitMain);
