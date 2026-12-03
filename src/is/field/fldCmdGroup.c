#include "common.h"
#include "event/evtModel.h"
#include "event/evtScript.h"
#include "field/fldCmdGroup.h"
#include "field/fldGroup.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"

void fldCmd_GETPERNUM(s32 *a1, u8 *a2)
{
    s32 *v3;

    v3 = &scrWork->bank.vars[*a1];
    *v3 = fldRollPerNum();
    *a2 = 3;
}

void fldCmdTableSetId140(u32 *a1, u8 *a2)
{
    scrWork->bank.vars[*a1] = (s16)sysGameWork.flags[52];
    *a2 = 3;
}

#ifdef NON_MATCHING
/* 1 of 12 words differ: HI16 addend 0x2F18 vs target 0x2F1A: target loads sysGameWork+0x2F1A as s16; flags[52]>>16 reuses the 0x2F18 hi and reorders PRX relocs */
void fldCmdTableSetId141(u32 *a1, u8 *a2)
{
    scrWork->bank.vars[*a1] = (s16)(sysGameWork.flags[52] >> 16);
    *a2 = 3;
}
#else
INCLUDE_ASM(fldCmdTableSetId141);
#endif

INCLUDE_ASM(fldCmd_LOADGRP);
INCLUDE_ASM(fldCmd_SETGRP);
INCLUDE_ASM(fldCmd_BLTGRP);

void fldCmd_DELGRP(s32 *a1, u8 *a2)
{
    fldDrawObjsWork_t *CharaObj;

    CharaObj = scrGetArgValue(*a1);
    fldGroupDelete(CharaObj);
    *a2 = 3;
}

#ifdef NON_MATCHING
/* 2 of 17 words differ: proto fix fldFadeSetParams a5 s32 (lw not lb); u32 reads of a1[1] via cast pending header gap */
void fldCmd_FADESET(fldCmdFADESETWork_t *a1, u8 *a2)
{
    fldFadeSetParams(a1->value, a1->valueB, a1->color, *(u32 *)&a1[1].value, *(u32 *)&a1[1].valueB);
    *a2 = 3;
}
#else
INCLUDE_ASM(fldCmd_FADESET);
#endif

void fldCmdTableProcId147(fldCmdTableWorkE_t *a1, u8 *a2)
{
    fldFadeSetTarget(1, a1->color, a1->fadeState, a1->speed, a2);
}

void fldCmd_FADEOUTSIDE(fldCmdFADEOUTSIDEWork_t *a1, u8 *a2)
{
    fldFadeSetTarget(0, a1->color, a1->fadeState, a1->speed, a2);
}

void fldCmd_FADEWAIT(s32 *a1, u8 *a2)
{
    *a2 = 2;
    if (!fldFadeCheckBusy(*a1)) {
        *a2 = 3;
    }
}

void fldCmd_PlayEventSe(s32 *a1, u8 *a2)
{
  sndPlayEventSe(*a1);
  *a2 = 3;
}

void fldCmd_PlayEventSoundVol(s32 *a1, u8 *a2)
{
    s32 vol = (a1[1] << 15) / 127;
    s32 id = scrGetArgValue(*a1);

    sndPlayEventSoundVol(id, vol);
    *a2 = 3;
}

#ifdef NON_MATCHING
/* 1 of 13 words differ: nonmatch: asm names symbol eflwEventId (separate global, 2 bytes at fldLocation+0x1166), draft uses fldLocation.eflwEventId; target lh, ours lhu (u16 param) */
void fldCmd_LoadEventBanks(s32 a1, u8 *a2)
{
    sndLoadEventBanks(fldLocation.eflwEventId);
    *a2 = 3;
}
#else
INCLUDE_ASM(fldCmd_LoadEventBanks);
#endif

void fldCmd_BGMLOADSet0(s32 a1, u8 *a2)
{
    *a2 = 3;
}

INCLUDE_ASM(fldCmdTableProcId156);

void fldCmd_FadeEventSound(s32 *a1, u8 *a2)
{
    s32 id = scrGetArgValue(*a1);

    sndFadeEventSound(id, 0, a1[1]);
    *a2 = 3;
}
