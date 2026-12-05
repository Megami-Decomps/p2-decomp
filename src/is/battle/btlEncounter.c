#include "common.h"
#include "battle/btlBgm.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEncounter.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "gte/gteMatrix.h"
#include "section/bss_0001.h"

INCLUDE_ASM(btlRunVoiceLoadFunc);
INCLUDE_ASM(btlVoiceLoadFuncsProcId0);
INCLUDE_ASM(btlRunVoiceLoadFuncUpdate);
INCLUDE_ASM(btlVoiceLoadFuncsProcId1);
INCLUDE_ASM(btlRunVoiceLoadFuncUpdateB);
INCLUDE_ASM(btlVoiceLoadFuncsProcId2);
INCLUDE_ASM(btlFreeEncounterResClearFieldDraw);
INCLUDE_ASM(btlFreeEncounterResClearFieldProc);

void btlFreeEncounterResClearField2(btlEncounterResClearField2Work_t *work)
{
    work->value = 0;
}

INCLUDE_ASM(btlFreeEncounterResSetField2);

#ifdef NON_MATCHING
/* BGM branch layout and instruction scheduling (19 aligned differences) */
void btlFreeEncounterResSetFieldUpdate(btlResClearFieldCDrawWork_t *work)
{
    frmUnit_t *unit = &frmUnitWork->unit[work->index];
    s32 count = work->count;
    s32 limit = 0x800;
    u32 skip;
    s32 dx, dy, dz;

    if (count == 0) {
        if (work->unitDefeatValue == 0)
            goto startBgm;
    }
advance:
    skip = work->unitDefeatValue;
    count = count + 0x100 < limit ? count + 0x100 : limit;
    work->count = count;
    if ((u8)skip == 0) {
        s16 x = work->encounterOffset.vx;
        s16 y = work->encounterOffset.vy;
        s16 z = work->encounterOffset.vz;
        dx = x * rsinRaw(count) >> 12;
        dy = y * rsinRaw(work->count) >> 12;
        dz = z * rsinRaw(work->count) >> 12;
        unit->drawPosition.vx += dx;
        unit->drawPosition.vy += dy;
        unit->drawPosition.vz += dz;
    }
    if (work->count == limit) {
        unit->unitsFlags |= 0x80;
        /* A skipped move has no intervening call that can clear the work flag. */
        if (work->unitDefeatValue == 0) {
            unit->homePosition.vx += dx;
            unit->homePosition.vy += dy;
            unit->homePosition.vz += dz;
            unit->pos = unit->homePos;
            unit->posZWord = unit->homePosZ;
        }
        frmEnableListRun(work);
    }
    frmCopyUnitPosToParts(unit->unit);
    return;

startBgm:
    btlGetBgmStartChannelRun(14, 6);
    count = work->count;
    goto advance;
}
#else
INCLUDE_ASM(btlFreeEncounterResSetFieldUpdate);
#endif

INCLUDE_ASM(btlFreeEncounterResSetFieldUpdateB);
INCLUDE_ASM(btlFreeEncounterResClearFieldBProc);

void btlFreeEncounterResClearField2B(btlEncounterResClearField2BWork_t *a1)
{
    a1->value = 0;
}

void btlFreeEncounterResSetField2B(btlEncounterResSetField2BWork_t *a1)
{
    a1->flag = 1;
}

INCLUDE_ASM(btlVoiceLoadFuncsProcId3);
INCLUDE_ASM(btlFreeEncounterResSetFieldBUpdate);
INCLUDE_ASM(btlSelectTargetProc);
INCLUDE_ASM(btlFreeEncounterResClearFieldCDraw);
INCLUDE_ASM(btlFreeEncounterResClearFieldCProc);

void btlFreeEncounterResClearField2C(btlEncounterResClearField2CWork_t *a1)
{
    a1->value = 0;
}

void btlFreeEncounterResSetField2C(btlEncounterResSetField2CWork_t *a1)
{
    a1->flag = 1;
}
