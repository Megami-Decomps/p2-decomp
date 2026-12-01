#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "event/evtModelList.h"
#include "field/fldCityMap.h"
#include "field/fldGroup.h"
#include "gte/gteMatrix.h"
#include "lib/crt/crt0.h"
#include "menu/mmpAnalyzeMember.h"
#include "sound/sndControl.h"

void fldCmd_FADEINSIDE_t3(s32 *a1, u8 *a2)
{
    mmpFadeInside(a1[0], a1[1], a1[2]);
    *a2 = 3;
}

void fldCmd_FADEOUTSIDE_t3(s32 *a1, u8 *a2)
{
}

INCLUDE_ASM(fldCmd_FADEWAIT_t3);

void fldCmd_SE_t3(s32 *a1, u8 *a2)
{
  sndPlayEventBankSe(*a1);
  *a2 = 3;
}

void fldCmd_BGM_t3(s32 *args, u8 *state)
{
    btlGetScratchBufNopB(args[0]);
    *state = 3;
}

void fldCmd_SNDFADE_t3(s32 *a1, u8 *a2)
{
}

void fldCmd_SNDFADEOUT_t3(fldCmdSNDFADEOUTT3Work_t *a1, u8 *a2)
{
    fldRequestCityMapNop(a1->state);
    *a2 = 3;
}

void fldCmd_SNDSTOP_t3(s32 *a1, u8 *a2)
{
}

void fldCmd_SNDWAIT_t3(s32 *a1, u8 *a2)
{
}

void fldCmd_GETSNDREQ_t3(s32 *a1, u8 *a2)
{
}

INCLUDE_ASM(fldCmd_SYMBOL_SET);

void fldCmd_MOVIE2MMP_t3(u32 *a1, u8 *a2)
{
  mmpSaveCursorSpot(*a1);
  *a2 = 3;
}

INCLUDE_ASM(fldFadeInitWork);
INCLUDE_ASM(dbgEventSelectInitDraw);
INCLUDE_ASM(fldFadeSetParamsProc);
INCLUDE_ASM(fldFadeSetParams);
INCLUDE_ASM(fldFadeCheckBusy);
INCLUDE_ASM(fldFadeSetTargetProc);
INCLUDE_ASM(fldFadeSetTarget);
INCLUDE_ASM(evtRunFade);
INCLUDE_ASM(fldInitGroupWork);
INCLUDE_ASM(fldGroupFind);
INCLUDE_ASM(fldGroupLoad);
INCLUDE_ASM(fldGroupLoadLoad);
INCLUDE_ASM(fldGroupSetProc);
INCLUDE_ASM(fldGroupSet);
INCLUDE_ASM(fldGroupDelete);
INCLUDE_ASM(fldGroupBlit);
INCLUDE_ASM(fldGroupDrawPictures);

void fldSpriteInitWork(efcFieldPool_t *unkWork8E9D59C)
{
    fldSpriteWorkPtr = (s32)unkWork8E9D59C;
    fldSpriteWork = unkWork8E9D59C;
    unkWork8E9D59C->animData[0].scaleB = evtPoolInit((efcFieldPoolInitWork_t *)&unkWork8E9D59C->animData[0].pos, 0x100u, 32);
    unkWork8E9D59C->animData[0].scale = NULL;
    unkWork8E9D59C->animData[0].flags = (s32)unkWork8E9D59C;
}

INCLUDE_ASM(fldSpriteDrawAll);
INCLUDE_ASM(fldSpriteFind);
INCLUDE_ASM(fldSpriteSet);
INCLUDE_ASM(fldSpriteStartBlink);
INCLUDE_ASM(fldSpriteStopBlink);
INCLUDE_ASM(evtInitFadeWork);
INCLUDE_ASM(evtStartScriptsSet);
INCLUDE_ASM(evtStartScripts);

void fldClearSpriteFlag(void)
{
    fldSpriteFlag = 0;
}

s32 evtClearStartScriptsFlag(void)
{
    s32 result;

    result = evtStartScriptsFlagB;
    evtStartScriptsFlagB = 0;
    return result;
}

INCLUDE_ASM(evtClearStartScriptsFlagCalc);

void evtClearStartScriptsFlagCalcB(s32 a1)
{
    evtInitFadeWorkC_t *p;

    for (p = evtFadeWork->head2[a1].next; p != NULL; p = p->next) {
        p->flag = 0;
    }
}

void evtFadeLoadListsCalc(s32 a1)
{
    evtInitFadeWorkD_t *p;

    for (p = evtFadeWork->head3[a1].next; p != NULL; p = p->next) {
        p->flag = 0;
    }
}

INCLUDE_ASM(evtFadeLoadLists);

evtFadeWork_t *evtGetFadeWork(void)
{
    return evtFadeWork;
}

INCLUDE_ASM(evtGetFadeWorkProc);

#ifdef NON_MATCHING
/* 43 of 108 words differ: 43 off: first 0x130 match (reg-only), projection t: retail computes dz*pz, then denominator, then madd dx*px; ours numerator first; len local and sum orders tried; proto fix SVECTOR */
s32 evtGetFadeWorkProcB(SVECTOR **seg, SVECTOR *pos)
{
    SVECTOR *start = seg[0];
    SVECTOR *end = seg[1];
    s32 y = pos->vy;
    s32 startDist, endDist;
    s32 dx, dz, len, t;

    if (y > start->vy || y < start->vy - 170)
        return 0;
    if (y > end->vy || y < end->vy - 170)
        return 0;
    startDist = (pos->vx - start->vx) * (pos->vx - start->vx) + (pos->vz - start->vz) * (pos->vz - start->vz);
    endDist = (pos->vx - end->vx) * (pos->vx - end->vx) + (pos->vz - end->vz) * (pos->vz - end->vz);
    if (SquareRoot0(startDist) < 32)
        return 1;
    if (SquareRoot0(endDist) < 32)
        return 1;
    dz = end->vz - start->vz;
    dx = end->vx - start->vx;
    len = dx * dx + dz * dz;
    t = ((dx * (pos->vx - start->vx) + dz * (pos->vz - start->vz)) << 7) / len;
    if (t < 0 || t > 128)
        return 0;
    dz = ((dz * t) >> 7) + start->vz - pos->vz;
    dx = ((dx * t) >> 7) + start->vx - pos->vx;
    if (SquareRoot0(dx * dx + dz * dz) > 32)
        return 0;
    return 1;
}
#else
INCLUDE_ASM(evtGetFadeWorkProcB);
#endif

INCLUDE_ASM(fldObjCheckHitInRangeProc);
INCLUDE_ASM(fldObjCheckHitInRangeProcB);
INCLUDE_ASM(fldObjCheckHitInRange);

s32 fldObjSetWalkOnHitProc(s16 **a1, s32 a2, s32 a3)
{
    s32 xz[4];
    s32 i;
    s16 *v = a1[0];

    if (v[1] < a3 || a3 < v[1] - 170)
        return 0;
    xz[0] = (v[2] << 16) | (u16)v[0];
    xz[1] = (a1[1][2] << 16) | (u16)a1[1][0];
    xz[2] = (a1[2][2] << 16) | (u16)a1[2][0];
    xz[3] = (a1[3][2] << 16) | (u16)a1[3][0];
    for (i = 0; i < 4; i++) {
        if (NormalClip(xz[(i + 1) % 4], xz[i], a2) < 0)
            break;
    }
    if (i == 4)
        return 1;
    for (i = 0; i < 4; i++) {
        if (NormalClip(xz[(i + 1) % 4], a2, xz[i]) < 0)
            return 0;
    }
    return 1;
}

INCLUDE_ASM(dbgEditorCheckPictureHitProc);
INCLUDE_ASM(fldCreateCharaObjSet);
INCLUDE_ASM(fldObjCheckHitInRangeProcC);
INCLUDE_ASM(dbgEditorMoveCharaRunTableProcId0);
INCLUDE_ASM(dbgEditorMoveCharaProc);
INCLUDE_ASM(dbgEditorMoveCharaRunTableProcId2);
INCLUDE_ASM(fldObjCheckHitInRangeUpdate);
INCLUDE_ASM(dbgEditorMoveCharaRunTableProcId4);
INCLUDE_ASM(sysRequestClearProc);
INCLUDE_ASM(dbgEditorMoveCharaProcB);
INCLUDE_ASM(dbgEditorMoveCharaProcC);
INCLUDE_ASM(sysRequestClear);
INCLUDE_ASM(sysRequestField);
INCLUDE_ASM(sysRequestMode3);

void mapRequestExitSet(s32 a1, s32 a2)
{
    sysRequestKind[0] = 17;
}

void sysSetRequestArgs(s32 a1)
{
  sysRequestArgs = a1;
}

INCLUDE_ASM(sysRequestBattle);
INCLUDE_ASM(sysSetBattleEncounter);
INCLUDE_ASM(sysRequestBattleAlt);
INCLUDE_ASM(sysRequestMovie);
INCLUDE_ASM(sysRequestMovieReturnEvent);
INCLUDE_ASM(sysRequestTitle);
INCLUDE_ASM(sysRequestEvent);
INCLUDE_ASM(sysRequestPrepare);
INCLUDE_ASM(fldRequestSave);

void shopSetEventFileFlagSet(void)
{
    shopEventFileFlag2c = 0;
    shopEventFileFlag30 = 0;
    shopEventFileFlag34 = 0;
}

void shopSetEventFileFlag34(s32 a1)
{
    shopEventFileFlag34 = a1;
}

void shopSetEventFileFlag30(s32 a1)
{
    shopEventFileFlag30 = a1;
}

void shopSetEventFileFlag2c(s32 a1)
{
    shopEventFileFlag2c = a1;
}

INCLUDE_ASM(shopLoadForEvent);
INCLUDE_ASM(fldRequestShop);
INCLUDE_ASM(fldRequestShopProc);
INCLUDE_ASM(sysRequestCasino);
INCLUDE_ASM(sysRequestCasinoSet);

void eflwDisableExitMap(void)
{
    sysRequestClearFlagB[0] = 1;
}

INCLUDE_ASM(eflwRequestExitMap);
INCLUDE_ASM(eflwGetBranchEntry);
INCLUDE_ASM(sysRunRequest);
INCLUDE_ASM(evtInitScriptWork);
