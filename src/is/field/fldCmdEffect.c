#include "common.h"
#include "battle/btlActEffect.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "contact/emtEmotion.h"
#include "effect/efcHolyArk.h"
#include "effect/efcHolySword.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSys.h"
#include "event/evtAtex.h"
#include "event/evtModel.h"
#include "event/evtModelList.h"
#include "event/evtScript.h"
#include "event/evtTkEffect.h"
#include "facility/fclPersona.h"
#include "field/fldChara.h"
#include "field/fldCityMap.h"
#include "field/fldCmdEffect.h"
#include "field/fldGroup.h"
#include "field/fldMain.h"
#include "field/fldQuest.h"
#include "lib/crt/crt0.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysBoot.h"

s32 fldCmd_NGPG_t0(s32 a1, u8 *a2)
{
    s32 *flag;
    s32 result;

    flag = fldCmdNGPGtGet();
    *flag = *flag == 0;
    fldInvertTexPages(*flag);
    result = fldInvertVramPalettes(*flag);
    *a2 = 3;
    return result;
}

void fldCmd_TAIKIOFF(s32 *a1, u8 *a2)
{
    fldDrawObjsWork_t *obj;
    fldCmdANIMEWorkB_t *animeCmd;

    obj = fldFindCharaObj(*a1);
    if (obj) {
        animeCmd = obj->animeCmd;
        obj->idleState = 3;
        obj->idleTimer = -3600;
        if (animeCmd) {
            animeCmd->hold = 0;
        }
    }
    *a2 = 3;
}

INCLUDE_ASM(fldCmd_TAIKION);
INCLUDE_ASM(fldCmd_TAIKIOFFALL);

void fldCmd_KAITENOFF(s32 a1, u8 *a2)
{
  fldObjClearFlags(2u);
  *a2 = 3;
}

void fldCmd_ENDMOVIE(s32 *a1, u8 *a2)
{
}

INCLUDE_ASM(fldCmd_WALKSE);

void fldCmd_WALKDEF(s32 *a1, u8 *a2)
{
    fldDrawObjsWork_t *CharaObj;

    CharaObj = scrGetArgValue(*a1);
    fldCmdWALKDEFSet(CharaObj);
    *a2 = 3;
}

INCLUDE_ASM(fldCmd_WALKALL);
INCLUDE_ASM(fldCmd_WALKONHIT);
INCLUDE_ASM(fldCmd_EXPTEFLW);
INCLUDE_ASM(fldCmdTableSetId190);
INCLUDE_ASM(fldCmdTableProcId191);
INCLUDE_ASM(fldCmd_CASINO);
INCLUDE_ASM(fldCmd_CASINOTBL);
INCLUDE_ASM(fldCmd_TODPLAY);
INCLUDE_ASM(fldCmdTableProcId195);

void fldCmd_TODLOAD(s32 *a1, u8 *a2)
{
    fldTodLoadAtex(*a1, a2);
}

void fldCmd_NopId198Set0(s32 *a1, u8 *a2)
{
}

void fldCmd_NopId199Set0(s32 *a1, u8 *a2)
{
}

void fldCmd_DELNUMPLT(s32 *a1, u8 *a2)
{
}

void fldCmd_EFCT_TK(s32 *a1, u8 *a2)
{
}

void fldCmd_EFCT_TK_C(s32 *a1, u8 *a2)
{
}

void fldCmd_EFCT_TK_OFF(s32 *a1, u8 *a2)
{
}

void fldCmd_EFCT_TK_LD(s32 *a1, u8 *a2)
{
}

INCLUDE_ASM(fldCmdTableProcId207);

void fldCmd_CHARASET_0x52(fldCmdCHARASET0x52Work_t *args, u8 *status)
{
    s32 id = args->id;
    s32 charaId = args->charaId;
    fldDrawObjsWork_t *obj = fldCreateCharaObj(id, charaId, scrGetArgValue(args->index),
        scrGetArgValue(args->y), scrGetArgValue(args->z), args->dir, 1);
    s32 mode = args->appearMode;
    sprObj_t *sprites;
    s32 spriteOffset;
    sprObj_t *spr;
    s16 index;

    switch (mode) {
    default:
        return;
    case 0:
        *status = 3;
        return;
    case 1:
        index = obj->objIndex;
        sprites = fldCharaSprPool->obj;
        spr = &sprites[index];
        spr->tintR = 0;
        spr->tintG = 0;
        spr->tintB = 0;
        fldObjLoadBankTaskProcB(obj, 0x808080, 0, 32, status);
        return;
    case 2:
        index = obj->objIndex;
        sprites = fldCharaSprPool->obj;
        spriteOffset = index * (s32)sizeof(*sprites);
        spr = (sprObj_t *)((u8 *)sprites + spriteOffset);
        spr->flags = (spr->flags & ~0x300u) | 0x180;
        obj->blend = mode;
        sprites = fldCharaSprPool->obj;
        spr = &sprites[index];
        spr->tintR = 0;
        spr->tintG = 0;
        spr->tintB = 0;
        fldObjLoadBankTaskProcB(obj, 0x808080, 0, 32, status);
        return;
    }
}

void fldCmdTableProcId209(s32 *a1, u8 *a2)
{
    fldCmdMOVEXYZProcB(a1[0], a1[1]);
    *a2 = 3;
}

INCLUDE_ASM(fldCmd_MOVEXYZ);

void fldCmd_SAVE(s32 a1, u8 *a2)
{
    fldRequestSave(a2);
}

void fldCmd_TODSTOP(s16 *a1, u8 *a2)
{
  evtAtexStopById(*a1);
  *a2 = 3;
}

void fldCmd_PEFECT(s32 *a1, u8 *a2)
{
    fldCmdPEFECTProc(a1[0], a1[1]);
    *a2 = 3;
}

void fldCmd_QUAKE(s32 *a1, u8 *a2)
{
    fldDrawObjsWork_t *CharaObj;

    CharaObj = scrGetArgValue(*a1);
    evtQuakeSetLevel(CharaObj);
    *a2 = 3;
}

void fldCmd_TkEffectLoadId220Set0(s32 *a1, u8 *a2)
{
    evtTkEffectLoad(*a1, a2);
}

evtTkEffectNode_t *fldCmd_TK_EFECT(fldCmdTKEFECTWork_t *a1, u8 *a2)
{
    return evtTkEffectStart(a1->id, a1->dstX, a1->dstZ, a1->mode, a1->speed, a2);
}

INCLUDE_ASM(fldCmdTableProcId222);

void fldCmd_StopTkEffect(s16 *a1, u8 *a2)
{
  evtTkEffectStop(*a1);
  *a2 = 3;
}

void fldCmd_WaitTkEffect(s16 *a1, u8 *a2)
{
    fldCmdWaitTkEffectWork_t *effect;

    effect = evtTkEffectFind(*a1);
    if (effect != NULL) {
        *a2 = *effect->ptr;
    } else {
        *a2 = 3;
    }
}

void fldCmd_YK_EFC_PLD(s32 a1, u8 *a2)
{
    *a2 = 3;
}

void fldCmd_EfcFieldLoad(s16 *a1, u8 *a2)
{
    efcFieldStartLoad(*a1, a2);
}

INCLUDE_ASM(fldCmd_YK_EFECT);
INCLUDE_ASM(fldCmd_YK_CEFECT);
INCLUDE_ASM(fldCmd_YK_EFECT_WT);
INCLUDE_ASM(fldCmd_MAPBLT);
INCLUDE_ASM(fldCmd_KAGESIZE);
INCLUDE_ASM(fldCmd_ATEXRUN);

void fldCmd_ATEXSTOP(s16 *a1, u8 *a2)
{
  evtAtexStop(*a1);
  *a2 = 3;
}

INCLUDE_ASM(fldCmd_CHR_MDLLINK);
INCLUDE_ASM(fldCmd_SET_EVTNUM);
INCLUDE_ASM(fldCmd_RASTER);

void fldCmd_BattleAlt(u32 *a1, u8 *a2)
{
  sysRequestBattleAlt(*a1);
  *a2 = 3;
}

INCLUDE_ASM(fldCmd_StartBlinkSprite);
INCLUDE_ASM(fldCmd_StopBlinkSprite);
INCLUDE_ASM(fldCmdTableProcId240);
INCLUDE_ASM(fldCmd_SNDMARK);
INCLUDE_ASM(fldCmd_COMROT);

void fldCmd_SPOTLIGHT(s32 *a1, u8 *a2)
{
  fldSpotlightSet(*a1);
  *a2 = 3;
}

INCLUDE_ASM(fldCmd_GETDISTANS);

void fldCmd_EXPSELOAD(s32 *a1, u8 *a2)
{
}

INCLUDE_ASM(fldCmdTableProcId254);

void fldCmdTableProcId256(s32 *a1, u8 *a2)
{
  sndPlayEventSe(*a1);
  *a2 = 3;
}

void fldCmd_Result3Id257Set0(s32 a1, u8 *a2)
{
    *a2 = 3;
}

INCLUDE_ASM(fldCmd_SNDRESUME);

void fldCmd_MASKGRP(s32 *a1, u8 *a2)
{
}

INCLUDE_ASM(fldCmd_PEREFCTVRAM);

void fldCmd_KILLAMAP(s32 a1, u8 *a2)
{
  eflwDisableExitMap();
  *a2 = 3;
}

void fldCmd_YK_EFC_STP(s32 *a1, u8 *a2)
{
  fldCmdYKEFCSTPSet(*a1);
  *a2 = 3;
}

void fldCmd_WHITEOUTEND(s32 *a1, u8 *a2)
{
}

INCLUDE_ASM(fldCmd_CHARAPRI);
INCLUDE_ASM(fldCmd_SetBranchIndex);

void fldCmd_BANKLOAD(s32 *a1, u8 *a2)
{
    s32 id = *a1;
    s32 on = fldLocation.sndEventSoundOn;
    u8 *p = a2;

    if (on == 1 && id == 0) {
        *p = 3;
    } else {
        fldObjLoadBank(id, p);
    }
}

#ifdef NON_MATCHING
/* 100 real diffs: mode dispatch and shared return block layout, 141 vs 144 words */
void fldCmd_CHARASET(fldCmdCHARASETWork_t *a1, u8 *a2)
{
    s32 id = a1->id;
    s32 mode;
    s16 index;
    fldDrawObjsWork_t *obj;
    sprObj_t *spr;

    if (fldLocation.sndEventSoundOn == 1 && id == 0) {
        *a2 = 3;
        return;
    }
    obj = fldCreateCharaObj(id, a1->charaId, scrGetArgValue(a1->index), scrGetArgValue(a1->y),
                            scrGetArgValue(a1->z), a1->dir, 0);
    mode = a1->appearMode;
    if (mode == 1) {
        spr = &fldCharaSprPool->obj[obj->objIndex];
        spr->tintR = 0;
        spr->tintG = 0;
        spr->tintB = 0;
        fldObjLoadBankTaskProcB(obj, 0x808080, 0, 32, a2);
        *a2 = 3;
        return;
    }
    if (mode == 2) {
        index = obj->objIndex;
        spr = &fldCharaSprPool->obj[index];
        spr->flags = (spr->flags & ~0x300u) | 0x180;
        obj->blend = mode;
        spr = &fldCharaSprPool->obj[index];
        spr->tintR = 0;
        spr->tintG = 0;
        spr->tintB = 0;
        fldObjLoadBankTaskProcB(obj, 0x808080, 0, 32, a2);
    } else if (mode != 0) {
        return;
    }
    *a2 = 3;
}
#else
INCLUDE_ASM(fldCmd_CHARASET);
#endif

void fldCmd_EVENTON(fldCmdEVENTONWork_t *a1, u8 *a2)
{
    s32 x = a1->x;
    fldCreateCharaObjWork_t *set;

    if (fldLocation.sndEventSoundOn != 1 || x != 0) {
        set = &fldFindCharaObj(x)->charaSet;
        set->script = a1->y;
        set->triggerMask = a1->z;
        set->active = a1->w;
    }
    *a2 = 3;
}

INCLUDE_ASM(fldCmd_DUNG_t3);

void fldCmd_EVENT_t3(fldCmdEVENTT3Work_t *a1, u8 *a2)
{
    mmpRequestBranchEvent(a1->value);
    *a2 = 3;
}

void fldCmd_SHOPMENU(s32 a1, u8 *a2)
{
  fldCmdSHOPMENUSet();
  *a2 = 3;
}

void fldCmd_MOVIE_t3(s32 *a1, u8 *a2)
{
    fldRequestCityMap(a1[0], a1[1]);
    *a2 = 3;
}

INCLUDE_ASM(fldCmd_FADESET_t3);
