#include "common.h"
#include "battle/btlAttack.h"
#include "battle/btlFusionUnit.h"
#include "battle/btlOrder.h"
#include "battle/btlPreload.h"
#include "battle/frmForm.h"
#include "casino/bngBingo.h"
#include "effect/efcSealsRaid.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldAutoMap.h"
#include "field/fldQuest.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"

INCLUDE_ASM(btlFusionUnitUpdate);
INCLUDE_ASM(btlFusionSetUnitsProc);
INCLUDE_ASM(btlFusionSetUnitsProcB);
INCLUDE_ASM(btlFusionSetUnitsProcC);
INCLUDE_ASM(btlFusionSetUnits);
INCLUDE_ASM(btlFusionCreateUnit);
INCLUDE_ASM(btlFusionCreateUnitsTask);
INCLUDE_ASM(btlFusionUnitInit);
INCLUDE_ASM(btlResultRunBannerProc);
INCLUDE_ASM(btlEcmCmdPcomeProc);
INCLUDE_ASM(btlFusionUnitInitProc);
INCLUDE_ASM(btlPlayDefeatSound);

void btlSeqCmdKillUnitProc(btlVoiceLoadFuncsWork_t *a1)
{
    a1->task = btlUpdateUnitDefeat;
    a1->flags = (void *)256;
    a1->scale = NULL;
    frmInitTaskListProc(a1);
}

void btlSeqCmdKillUnitProcB(btlVoiceLoadFuncsWork_t *a1)
{
    a1->task = j_btlUpdateUnitDefeat;
    a1->flags = (void *)256;
    a1->scale = NULL;
    frmInitTaskListProc(a1);
}

#ifdef NON_MATCHING
/* block layout and delay-slot scheduling (110 words differ) */
void btlUpdateUnitDefeat(btlResClearFieldCDrawWork_t *work)
{
    u8 index = work->index;
    frmUnit_t *unit = &frmUnitWork->unit[index];
    frmCmdArgs_t args;
    btlPartyRec_t *rec;
    s32 count;
    s32 fade;
    s32 mode;
    u8 animMode;

    if (!(unit->unitsFlags & 0x20))
        goto update;
    work->count += 2048;
check:
    if (__builtin_expect(work->count < 4096, 1))
        return;
    goto finish;

update:
    if (__builtin_expect(work->count == 0, 1)) {
        if (__builtin_expect(work->unitDefeatValue != 2, 0)) {
            args.unit = index;
            goto start;
        }
    } else {
        animMode = work->unitDefeatValue;
        goto advance;
    }
complete:
    work->count = 4096;
finish:
    rec = btlGetUnitRec(unit->index);
    btlGetUnitStatus(unit->index);
    args.unit = unit->unit;
    mode = work->unitDefeatValue;
    if (__builtin_expect(mode == 1, 0))
        goto mark;
    if (__builtin_expect(mode == 0, 0))
        goto defeat;
    if (__builtin_expect(mode == 2, 0))
        goto defeat;
    frmEnableListRun(work);
    return;

start:
    if ((unit->unitsFlags & 0x1E) == 2)
        goto persona;
    args.skillTargetSide = 10;
    fade = 4;
play:
    frmSetUnitAnim(&args);
    btlPlayDefeatSound(unit);
    btlGetScratchBufNopB(sndFadePreRetProc(14, fade));
    animMode = work->unitDefeatValue;
advance:
    if (__builtin_expect(animMode == 2, 0))
        goto complete;
    count = work->count + work->defeatStep;
    count = count < 4096 ? count : 4096;
    work->count = count;
    if (animMode != 0)
        goto check;
    {
        frmSprObj_t *primary = unit->sprObj[0].sprObj;
        frmSprObj_t *secondary = unit->sprObj[0].subSprObj;
        sprObj_t *sprites = fldCharaSprPool->obj;
        sprObj_t *sprite;
        unit->fusionCount = unit->fusionCount * (4096 - count) >> 12;
        sprite = &sprites[(s16)primary->index];
        sprite->flags = (sprite->flags & ~0x300) | 0x180;
        if (secondary == (frmSprObj_t *)-1)
            goto noSecondary;
        sprite = &sprites[(s16)secondary->index];
        sprite->flags = (sprite->flags & ~0x300) | 0x180;
        goto check;
    }
mark:
    {
        u16 unitFlags;
        u32 recFlags;
        unit->turnState = 5;
        unit->speed = 0;
        unitFlags = unit->unitsFlags;
        recFlags = rec->gameRec.flags;
        unit->unitsFlags = unitFlags | 0x20;
        rec->gameRec.cmdMaskTableIndex = mode;
        rec->gameRec.flags = recFlags | 0x10000;
    }
defeat:
    frmSetUnitDefeated(&args);
    frmEnableListRun(work);
    return;

persona:
    args.skillTargetSide = 12;
    fade = 3;
    goto play;
noSecondary:
    goto check;
}
#else
INCLUDE_ASM(btlUpdateUnitDefeat);
#endif

void j_btlUpdateUnitDefeat(btlResClearFieldCDrawWork_t *btlWork8917DA4)
{
    btlUpdateUnitDefeat(btlWork8917DA4);
}

INCLUDE_ASM(btlEcmPatackTaskProc);
INCLUDE_ASM(btlGetViewMatrixUpdate);
