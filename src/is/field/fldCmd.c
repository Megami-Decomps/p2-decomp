#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "dungeon/cmbMap.h"
#include "event/evtScript.h"
#include "facility/fclPersona.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldAutoMap.h"
#include "field/fldBg.h"
#include "field/fldCamera.h"
#include "field/fldChara.h"
#include "field/fldCmd.h"
#include "field/fldCmdEffect.h"
#include "field/fldMain.h"
#include "field/fldQuest.h"
#include "gte/gteMatrix.h"
#include "quest/qstDraw.h"
#include "section/bss_0001.h"
#include "system/sysMain.h"

INCLUDE_ASM(fldCmd_WaitBgm);
INCLUDE_ASM(fldCmd_SetMemberPersona);
INCLUDE_ASM(fldCmd_SetSelectResult);
INCLUDE_ASM(fldCmdTableProcId212);
INCLUDE_ASM(fldCmdTableSetId213);
INCLUDE_ASM(fldCmdTableProcId214);
INCLUDE_ASM(fldCmdTableSetId215);

void fldCmdTableProcId218(s32 *a1, u8 *a2)
{
    s32 *v3;

    v3 = &scrWork->bank.vars[*a1];
    *v3 = itemGetPersonaMax(a1[1]);
    *a2 = 3;
}

void fldCmd_StartTimer(s32 *a1, u8 *a2)
{
  fldTimerStart(*a1);
  *a2 = 3;
}

void fldCmd_StopTimer(s32 a1, u8 *a2)
{
    fldTimerStop();
    *a2 = 3;
}

void fldCmd_NopId243(s32 *a1, u8 *a2)
{
}

void fldCmd_NopId244(s32 *a1, u8 *a2)
{
}

void fldCmd_NopId245(s32 *a1, u8 *a2)
{
}

INCLUDE_ASM(fldCmd_SetMovieReturnNewGame);

void fldCmd_ClearSelectFlag(s32 a1, u8 *a2)
{
    evtSelectClearFlag();
    *a2 = 3;
}

INCLUDE_ASM(fldCmdTableSetId249);
INCLUDE_ASM(fldCmdTableProcId263);

u32 fldCmd_CAMERA_t2(s32 *a1, u8 *a2)
{
  s32 ArgValue;
  ArgValue = scrGetArgValue(*a1);
  return cmbTurnCamera(ArgValue, a1[1], a2);
}

INCLUDE_ASM(fldCmd_CENTER_t2);

void fldCmd_StartZoom(s32 *a1, u8 *a2)
{
    cmbStartZoom(a1[0], a1[1], a2);
}

INCLUDE_ASM(fldCmd_FOCUS_t2);
INCLUDE_ASM(fldCmd_SETVIEW_t2);

void fldCmd_BANKSET_t2(s32 *a1, u8 *a2)
{
    cmbSetCharaBank(a1[0], a1[1]);
}

INCLUDE_ASM(fldCmd_BANKPARG_t2);

s32 fldCmd_BANKLOAD_t2(s32 *a1, u8 *status)
{
    return cmbLoadBank(*a1, status);
}

INCLUDE_ASM(fldCmd_CHARASET_t2);
INCLUDE_ASM(fldCmd_CHARADEL_t2);
INCLUDE_ASM(fldCmd_CHARAPAL_t2);
INCLUDE_ASM(fldCmd_MOVE_t2);

s32 fldCmd_ANIME_t2(s32 *a1)
{
    return cmbSetCharaAnime(*a1, a1[1], a1[2]);
}

void fldCmd_PANIME_t2(s32 *a1)
{
    cmbSetCharaPanime(*a1, a1[1], a1[2]);
}

INCLUDE_ASM(fldCmd_ANIMEOFF_t2);
INCLUDE_ASM(fldCmd_MUKI_t2);

void fldCmd_MUKI8_t2(s32 *a1, u8 *a2)
{
}

INCLUDE_ASM(fldCmd_KAO_t2);

void fldCmd_CHARAWAIT_t2(s32 *a1, u8 *a2)
{
    cmbWaitChara(*a1, a2);
}

INCLUDE_ASM(fldCmd_MUKI2CHAR_t2);
INCLUDE_ASM(fldCmd_MUKI4CHAR_t2);
INCLUDE_ASM(fldCmd_SETFREE_t2);

void fldCmd_UNFREE_t2(s32 *a1, u8 *a2)
{
    cmbClearFree();
}

void fldCmd_FREESTP_t2(s32 *a1, u8 *a2)
{
    cmbStopFree();
}

void fldCmd_FREESTA_t2(void)
{
    cmbStartFree();
    func_08997054();
}

INCLUDE_ASM(fldCmd_SetCharaEventScript);

void fldCmd_MUKIDIR_t2(s32 a1, u8 *a2)
{
    *a2 = 3;
}

void fldCmd_EVENT_t2(s32 *a1, u8 *a2)
{
    cmbRequestEvent();
}

INCLUDE_ASM(fldCmd_MMAP);
INCLUDE_ASM(fldCmd_FADESET_t2);

void fldCmd_FADEINSIDE_t2(s32 *a1)
{
    fldFadeInsideSet(*a1, a1[1], a1[2]);
}

s32 fldCmd_FADEOUTSIDE_t2(s32 *a1)
{
    return fldFadeOutsideSet(*a1, a1[1], a1[2]);
}

s32 fldCmd_FADEWAIT_t2(s32 *a1, u8 *a2)
{
    return fldFadeInsideWait(*a1, a2);
}

INCLUDE_ASM(fldCmd_SE_t2);
INCLUDE_ASM(fldCmd_BGM_t2);

void fldCmd_SNDFADE_t2(s32 *a1, u8 *a2)
{
    cmbFadeSound(*a1, a1[1], a1[2]);
}

INCLUDE_ASM(fldCmd_SNDFADEOUT_t2);
INCLUDE_ASM(fldCmd_SNDSTOP_t2);

void fldCmd_SNDWAIT_t2(s32 *a1, u8 *a2)
{
}

void fldCmd_GETSNDREQ_t2(s32 *a1, u8 *a2)
{
}

void fldCmd_NGPG_t2(s32 *a1, u8 *a2)
{
    fldFadeInsideWaitNop();
}

void fldCmd_NopId198Set2(s32 *a1, u8 *a2)
{
}

void fldCmd_NopId199Set2(s32 *a1, u8 *a2)
{
}

void fldCmd_DELNUMPLT_t2(s32 *a1, u8 *a2)
{
}

void fldCmd_RequestBattle(u32 *a1, u8 *a2)
{
  cmbRequestBattle(*a1);
  *a2 = 3;
}

void fldCmd_StartBlinkSpriteSet2(s32 *a1, u8 *a2)
{
    fldCmd_StartBlinkSprite(a1, a2);
}

void fldCmd_StopBlinkSpriteSet2(s16 *a1, u8 *a2)
{
    fldCmd_StopBlinkSprite(a1, a2);
}

s32 fldCmd_DNGEFCT(s32 *a1, u8 *a2)
{
    return fldDngEfctStart(*a1, a2);
}

INCLUDE_ASM(fldCmd_BSTFLIP);

#ifdef NON_MATCHING
/* 1 of 16 words differ: retest */
void fldCmd_WaitCameraView(s32 *a1, fldCameraStepTurnWork_t *unkWork8E65D78P)
{
    s16 ArgValue;

    ArgValue = scrGetArgValue(*a1);
    fldCameraWaitView(ArgValue, a1[1], unkWork8E65D78P);
}
#else
INCLUDE_ASM(fldCmd_WaitCameraView);
#endif

INCLUDE_ASM(fldCmd_CAMERA2);

void fldCmd_CENTER(s32 *p0, u8 *p1)
{
  fldCameraSetCenter(*p0, p0[1], p0[2], p0[3], p1);
  dbgCameraMode.fldCameraOffsetPtr = NULL;
}

void fldCmd_SCR(s32 *p0, fldCameraSetCenterWork_t *p1)
{
  fldCameraStartMove(*p0, p0[1], p0[2], p0[3], p1);
  dbgCameraMode.fldCameraOffsetPtr = NULL;
}

INCLUDE_ASM(fldCmd_HIKI);

void fldCmd_FOCUS(fldCmdFOCUSWork_t *a1, u8 *a2)
{
    fldDrawObjsWork_t *obj;

    obj = fldFindCharaObj(a1->id);
    fldCameraFocus(obj->pos.vx, obj->pos.vy, obj->pos.vz, a1->offset, a1->frames, a2);
}

void fldCmd_SETVIEW(fldCmdSETVIEWWork_t *a1, u8 *a2)
{
    s32 pos[4];

    pos[0] = a1->valueB;
    pos[1] = a1->valueC;
    pos[2] = a1->valueD;
    fldCameraUpdateSet(pos);
    fldSetCameraView(a1->view);
    *a2 = 3;
}

INCLUDE_ASM(fldCmd_CHARACAMERA);

void fldCmd_BANKSET(s32 *a1, u8 *a2)
{
    fldDrawObjsWork_t *obj = fldFindCharaObj(*a1);

    if (obj) {
        fldLoadCharaBank(obj, a1[1]);
        *a2 = 3;
    }
}

void fldCmd_BANKPARG(s32 *a1, u8 *a2)
{
    fldDrawObjsWork_t *CharaObj;

    CharaObj = fldFindCharaObj(*a1);
    fldCmdBANKPARGProc(CharaObj);
    *a2 = 3;
}

void fldCmd_CHARADEL(s32 *a1, u8 *a2)
{
    fldDrawObjsWork_t *obj;
    sprObj_t *spr;

    obj = fldFindCharaObj(*a1);
    switch (a1[1]) {
    case 2:
        spr = &fldCharaSprPool->obj[obj->objIndex];
        spr->flags = (spr->flags & ~0x300) | 0x180;
        obj->blend = 2;
        /* fallthrough */
    case 1:
        fldObjLoadBankTaskProcB(obj, 0, 1, 32, a2);
        break;
    case 0:
        if (obj) {
            obj->cmdCHARADELFlags = 1;
        }
        *a2 = 3;
        break;
    }
}

void fldCmd_CHARAPAL(s32 *a1, u8 *a2)
{
    fldObjSetPalette(fldFindCharaObj(a1[0]), a1[1]);
    *a2 = 3;
}

void fldCmd_MOVE(fldCmdMOVEWork_t *a1, u8 *a2)
{
    fldDrawObjsWork_t *obj;

    obj = fldFindCharaObj(a1->id);
    if (obj) {
        fldObjStartMove(obj, a1->dstX, a1->dstZ, a1->mode, a1->speed, a2);
    }
}

INCLUDE_ASM(fldCmdTableProcId53);
INCLUDE_ASM(fldCmdTableProcId54);

#ifdef NON_MATCHING
/* 2 of 24 words differ: nonmatch 2: lhu vs lh on loops (header gap: s16) and callee name fldStartCharaAnime (header gap, func_089AED3C) */
void fldCmd_ANIME(fldCmdANIMEWork_t *a1, u8 *a2)
{
    fldDrawObjsWork_t *obj = fldFindCharaObj(a1->id);

    fldObjSetAnime(obj, a1->anime, 1);
    fldStartCharaAnime(obj, a1->loops, 0, a2);
}
#else
INCLUDE_ASM(fldCmd_ANIME);
#endif

#ifdef NON_MATCHING
/* 2 of 24 words differ: retest */
void fldCmd_PANIME(fldCmdPANIMEWork_t *a1, u8 *a2)
{
    fldDrawObjsWork_t *obj = fldFindCharaObj(a1->id);

    fldObjSetAnime(obj, a1->anime, 1);
    fldStartCharaAnime(obj, 0, a1->loops, a2);
}
#else
INCLUDE_ASM(fldCmd_PANIME);
#endif

void fldCmd_ANIMEOFF(s32 *a1, u8 *a2)
{
    fldCmdANIMEWorkB_t *animeCmd;

    animeCmd = fldFindCharaObj(*a1)->animeCmd;
    if (animeCmd) {
        animeCmd->hold = 0;
    }
    *a2 = 3;
}

void fldCmd_MUKI(fldCmdMUKIWork_t *a1, u8 *a2)
{
    fldObjTurnDir(fldFindCharaObj(a1->value), 2 * a1->valueB + 1);
    *a2 = 3;
}

void fldCmd_MUKI8(s32 *a1, u8 *a2)
{
  fldDrawObjsWork_t *CharaObj;

  CharaObj = fldFindCharaObj(*a1);
  fldObjTurnDir((fldObjTurnDirWork_t *)CharaObj, a1[1]);
  *a2 = 3;
}

void fldCmd_KAO(s32 *a1, u8 *a2)
{
  fldDrawObjsWork_t *CharaObj;

  CharaObj = fldFindCharaObj(*a1);
  fldCmdKAOProc((fldObjTurnDirWork_t *)CharaObj, a1[1]);
  *a2 = 3;
}

INCLUDE_ASM(fldCmd_ALLMUKI);

void fldCmd_CHARAWAIT(s32 *a1, u8 *a2)
{
    *a2 = fldCmdCHARAWAITCalc(fldFindCharaObj(*a1));
    if (scrGetProcFlag() == 1 && sysPadCheckTrigger(0x2000)) {
        *a2 = 3;
    }
}

INCLUDE_ASM(fldCmd_MUKI2CHAR);

void fldCmd_MUKI4CHAR(s32 *a1, u8 *a2)
{
    fldDrawObjsWork_t *from;

    from = fldFindCharaObj(*a1);
    fldObjFaceObj(from, fldFindCharaObj(a1[1]));
    *a2 = 3;
}

void fldCmd_SETFREE(s16 *a1, u8 *a2)
{
    s16 v3;

    v3 = *a1;
    dbgCameraMode.fldCameraOffsetPtr = NULL;
    fldSetFreeInit(v3);
    mapDrawBgObjCalc(0);
    *a2 = 3;
}

void fldCmd_UNFREE(s32 a1, u8 *a2)
{
    fldCmdUNFREESet();
    mapDrawBgObjCalc(2);
    *a2 = 3;
}

INCLUDE_ASM(fldCmd_FREESTP);

void fldCmd_FREESTA(s32 a1, u8 *a2)
{
    fldCmdJumpIfTrueWork_t *current;
    dbgEditorMoveCharaWork_t *chara;

    current = scrWork->current;
    fldObjSetFlags(3);
    chara = fldObjSetFlagsGet();
    if (chara) {
        fldCameraSetOffset(&chara->x);
        if (current->cmdFREESTAValue == 6) {
            fldCmdFREESTAProc();
        }
        mapDrawBgObjCalc(0);
        *a2 = 3;
    }
}

INCLUDE_ASM(fldCmd_FREE2CHRSET);
INCLUDE_ASM(fldCmd_EVENTOFF);
INCLUDE_ASM(fldCmd_MUKIRESET);

#ifdef NON_MATCHING
/* 3 of 33 words differ: retest */
void fldCmd_MUKIDIR(fldCmdMUKIDIRWork_t *a1, u8 *a2)
{
    s32 node = a1->node;
    fldDrawObjsWork_t *obj;

    if (fldLocation.sndEventSoundOn != 1 || node) {
        obj = fldFindCharaObj(node);
        if (obj) {
            obj->dir = 2 * a1->kind;
        }
        *a2 = 3;
    } else {
        *a2 = 3;
    }
}
#else
INCLUDE_ASM(fldCmd_MUKIDIR);
#endif

INCLUDE_ASM(fldCmd_MUKIDIR8);

void fldCmdTableProcId75(s32 *a1, u8 *a2)
{
  fldObjCreateSprite(*a1);
  *a2 = 3;
}
