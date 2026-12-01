#include "common.h"
#include "field/fldChara.h"
#include "lib/crt/crt0.h"
#include "section/bss_0001.h"
#include "system/sysMain.h"

INCLUDE_ASM(fldDrawObjsProc);
INCLUDE_ASM(fldDrawObjsSet);

void fclSummonEffectFadeOutSet(char index)
{
  fldCharaSprPool->obj[index].funcIndex = 0;
}

INCLUDE_ASM(fldDrawObjsDraw);
INCLUDE_ASM(fldDrawObjsCalc);
INCLUDE_ASM(fldDrawObjsProcB);

fldDrawObjsWorkD_t *fldDrawObjsCalcB(s32 a1)
{
    fldDrawObjsWorkD_t *slotB;
    s32 i;

    slotB = unkWork7Copy->slotB;
    for (i = 0; i != 32; ++i) {
        if (slotB->id == a1) {
            return slotB;
        }
        ++slotB;
    }
    return NULL;
}

fldDrawObjsWorkD_t *fldDrawObjsProcC(void)
{
    fldDrawObjsWorkD_t *slotB;
    s32 v1;

    slotB = unkWork7Copy->slotB;
    v1 = 32;
    do {
        --v1;
        if (!slotB->used) {
            slotB->used = 1;
            return slotB;
        }
        ++slotB;
    } while (v1);
    return NULL;
}

#ifdef NON_MATCHING
/* 0 of 18 words differ: nonmatch: 1 word, loop compare order */
fldDrawObjsWorkE_t *fldDrawObjsCalcC(s32 a1)
{
  fldDrawObjsWorkE_t *vram;
  s32 i;

  vram = unkWork7Copy->vram;
  for ( i = 0; i != 32; ++i )
  {
    if ( vram->id == a1 )
      return vram;
    ++vram;
  }
  return NULL;
}
#else
INCLUDE_ASM(fldDrawObjsCalcC);
#endif

#ifdef NON_MATCHING
/* 0 of 19 words differ: nonmatch: 1 word */
fldDrawObjsWorkE_t *fldDrawObjsProcD(void)
{
  fldDrawObjsWorkE_t *vram;
  s32 v1;

  vram = unkWork7Copy->vram;
  v1 = 32;
  do
  {
    --v1;
    if ( !vram->used )
    {
      vram->used = 1;
      return vram;
    }
    ++vram;
  }
  while ( v1 );
  return NULL;
}
#else
INCLUDE_ASM(fldDrawObjsProcD);
#endif

INCLUDE_ASM(fldDrawObjsCalcD);
INCLUDE_ASM(fldDrawObjsProcE);

u8 *fldDrawObjsProcF(void)
{
    u8 *p;
    s32 i;

    p = unkWork7Copy->movePool[0];
    for (i = 32; i != 0; i--, p += 56) {
        if (*p == 0) {
            *p = 1;
            return p;
        }
    }
    return NULL;
}

INCLUDE_ASM(fldDrawObjsProcG);
INCLUDE_ASM(fldDrawObjsProcH);
INCLUDE_ASM(fldDrawObjsProcI);
INCLUDE_ASM(fldDrawObjsProcJ);
INCLUDE_ASM(fldDrawObjs);
INCLUDE_ASM(fldFindCharaObjSet);
INCLUDE_ASM(fldFindCharaObjCalc);

fldDrawObjsWork_t *fldFindCharaObj(s32 a1)
{
    fldDrawObjsWork_t *obj;

    for (obj = unkWork7->charaList; obj != NULL; obj = obj->next) {
        if (obj->id == a1) {
            return obj;
        }
    }
    return NULL;
}

INCLUDE_ASM(fldSetPerEffectVramPos);
INCLUDE_ASM(fldObjLink);
INCLUDE_ASM(fldObjUpdateLinkPos);
INCLUDE_ASM(fldCmdGETDISTANSGet);

#ifdef NON_MATCHING
/* 158 of 188 words differ: branchy: Hex-Rays gotos (animeDirLock odd-dir flip) merged into one structure; word count 155 off, shape not tuned */
void fldObjSetAnimeDir(fldLoadCharaBankWork_t *a1)
{
    fldObjSetAnimeDirWork_t *parent;
    sprObj_t *obj;
    sprObj_t *sub;
    s32 rot;
    s32 dir;
    s32 half;
    s32 odd;
    s32 anime;
    s32 entry;
    s32 v;

    if (a1 == NULL) {
        return;
    }
    parent = a1->parent;
    obj = &fldCharaSprPool->obj[(s16)a1->index];
    rot = fldCameraRotY;
    anime = a1->anime;
    if (parent) {
        rot = (s16)(fldCameraRotY - parent->flags);
    }
    dir = (a1->dirFromVector - (((rot + 128) / 512) % 8) + 8) % 8;
    if (a1->fixedDir != -1) {
        dir = a1->fixedDir;
    }
    half = dir / 2;
    odd = half & 1;
    if (odd) {
        if (a1->animeDirLock != -1) {
            if (anime == 2) {
                anime = 4;
            } else if (anime == 1) {
                anime = 3;
            } else if (anime == 3) {
                anime = 1;
            } else if (anime == 4) {
                anime = 2;
            }
        }
        obj->flags |= 8;
    } else {
        obj->flags &= ~8;
    }
    if (a1->animeSet == -1) {
        if (a1->bankSlot && a1->bankSlot->value == 1) {
            anime = (u8)anime % 36;
        }
        entry = 2 * anime + fldObjAnimeDirOffsets[half];
        a1->animEntryIndex = entry;
        obj->sprAnimEntryIndex = entry;
    } else {
        v = fldObjAnimeTable[8 * a1->animeSet + dir];
        obj->flags = (obj->flags & ~8) | ((v >> 8) & 8);
        if (a1->bankSlot && a1->bankSlot->value == 1) {
            v = (u8)v % 36;
        }
        entry = 2 * v + ((fldObjAnimeTable[8 * a1->animeSet + dir] >> 8) & 1);
        a1->animEntryIndex = entry;
        obj->sprAnimEntryIndex = entry;
    }
    if (a1->subSpr) {
        sub = &fldCharaSprPool->obj[*a1->subSpr];
        sub->flags = obj->flags;
        sub->sprAnimEntryIndex = 2 * anime + fldObjAnimeDirOffsets[half];
    }
}
#else
INCLUDE_ASM(fldObjSetAnimeDir);
#endif

s32 cmbCheckCharaIdRangeA(s32 a1)
{
    return (u32)(a1 - 0x17B) < 0x1D;
}

s32 cmbCheckCharaIdRangeB(s32 a1)
{
    return (u32)(a1 - 0x19C) < 0x29;
}

INCLUDE_ASM(fldCheckCharaBankId);
INCLUDE_ASM(fldCmdFREESTAProc);

#ifdef NON_MATCHING
/* 35 of 39 words differ: correct C; load order of move/animeCmd/jump/tintFade and result in a1 (init 3) differ, 35 words; result-var and local order tried */
s32 fldCmdCHARAWAITCalc(fldCmdCHARAWAITWork_t *a1)
{
    fldCmdCHARAWAITWorkE_t *move;
    fldCmdCHARAWAITWorkB_t *animeCmd;
    fldCmdCHARAWAITWorkD_t *jump;
    fldCmdCHARAWAITWorkC_t *tintFade;
    s32 result = 3;

    if (!a1) {
        return result;
    }
    move = a1->move;
    animeCmd = a1->animeCmd;
    jump = a1->jump;
    tintFade = a1->tintFade;
    if (move) {
        result = *(u8 *)move->ptr;
        if (result != 3) {
            return result;
        }
    }
    if (jump) {
        result = *(u8 *)jump->ptr;
        if (result != 3) {
            return result;
        }
    }
    if (!tintFade || (result = *(u8 *)tintFade->ptr) == 3) {
        if (!animeCmd) {
            return 3;
        }
        result = *(u8 *)animeCmd->ptr;
        return result;
    }
    return result;
}
#else
INCLUDE_ASM(fldCmdCHARAWAITCalc);
#endif

INCLUDE_ASM(fclSummonEffectSetCharaAnimeSet);
INCLUDE_ASM(fldObjTurnDir);
INCLUDE_ASM(fldObjFaceObj);
INCLUDE_ASM(fldObjSetPalette);
INCLUDE_ASM(fldCmdWALKDEFSet);
INCLUDE_ASM(fldSetAllWalkMode);
INCLUDE_ASM(fldObjSetWalkOnHit);
INCLUDE_ASM(fldCmdUNFREESet);
INCLUDE_ASM(fldObjSetFlagsGet);
INCLUDE_ASM(fldObjSetFlags);
INCLUDE_ASM(fldObjClearFlags);
INCLUDE_ASM(sysRunRequestSet);
INCLUDE_ASM(sysRunRequestSetB);

s32 fldObjClearFlagsGet(void)
{
    return unkWork7->objFlags & 1;
}

INCLUDE_ASM(evtMainSet);
INCLUDE_ASM(fldObjClearFlagsCalc);
INCLUDE_ASM(dbgEditorMoveCharaRun);

s32 dbgGetEditorExitId(void)
{
    return dbgEditorExitId;
}

void dbgClearEditorExitId(void)
{
    dbgEditorExitId = 0;
}

INCLUDE_ASM(dbgEditorRequestExit);
INCLUDE_ASM(dbgEditorCheckPictureHit);
INCLUDE_ASM(fldInvertVramPalettes);

void fldFreeWorkCopy(void)
{
    sysMemFree(unkWork7Copy);
}

void evtSetCameraYawDeg(float a1)
{
    evtCameraYawDeg = a1;
}

INCLUDE_ASM(fldObjStoreReturnPos);
INCLUDE_ASM(qstCheckCellOccupiedProc);
INCLUDE_ASM(fldCmdWAVFADSETtProc);
INCLUDE_ASM(fldObjSetShadowSize);
INCLUDE_ASM(fldObjLoadBank);
INCLUDE_ASM(fldCmdTAIKIOFFALLProc);
INCLUDE_ASM(fldGetCharaBank);
INCLUDE_ASM(fldCmdMOVEXYZProc);
INCLUDE_ASM(dbgEditorInitWorkProc);
INCLUDE_ASM(dbgEditorInitWork);
INCLUDE_ASM(fldCmdPEFECTProc);
INCLUDE_ASM(fldObjLoadBankTaskProc);
INCLUDE_ASM(fldObjLoadBankTask);
INCLUDE_ASM(fldObjLoadBankTaskProcB);
INCLUDE_ASM(func_089AED3C);
INCLUDE_ASM(func_089AEDA4);
INCLUDE_ASM(fldCmdALLMUKIProc);
INCLUDE_ASM(fclSummonEffectStartAnimeCalc);
INCLUDE_ASM(fldObjSetAnime);
INCLUDE_ASM(fldObjStartMove);
INCLUDE_ASM(fldCmdKAOProc);
INCLUDE_ASM(fldCmdCHARAProc);
INCLUDE_ASM(fldLoadCharaBank);
INCLUDE_ASM(fldObjCreateSprite);
INCLUDE_ASM(fldObjInitSprites);
INCLUDE_ASM(fldObjSetAllDir);
INCLUDE_ASM(fldCmdBANKPARGProc);
INCLUDE_ASM(fldCreateCharaObj);
INCLUDE_ASM(fldCmdMOVEXYZProcB);
INCLUDE_ASM(fldSetFreeInit);
INCLUDE_ASM(dbgEditorMoveChara);
INCLUDE_ASM(evtMainProc);
INCLUDE_ASM(dbgEditorMoveCharaProcD);
INCLUDE_ASM(dbgEditorMoveCharaProcE);
INCLUDE_ASM(dbgEditorMoveCharaLoad);
INCLUDE_ASM(evtDrawDraw);

void evtMainProcB(s32 a1)
{
    dbgEditorMoveCharaLoad(a1, 0);
}

void fldSetPictureDrawMode(s32 a1)
{
  fldPictureDrawMode = a1;
}

void fldSetPictureDrawModeSet()
{
  fldPictureState = 1;
}

void fldSetPictureState(s32 a1)
{
  fldPictureState = a1;
}

void fldCreateCharaObjSetField6(fldCreateCharaObjSetField6Work_t *a1, char a2)
{
    a1->value = a2;
}

void fldCreateCharaObjSetField7(fldCreateCharaObjSetField7Work_t *a1, char a2)
{
    a1->value = a2;
}

void fldCreateCharaObjSetField8(fldCreateCharaObjSetField8Work_t *a1, char a2)
{
    a1->value = a2;
}

INCLUDE_ASM(fldCreateCharaObjSetFieldSet);

#ifdef NON_MATCHING
/* 2 of 4 words differ: nonmatch: 3 sw to a1[4..6] in every source order gives 2 words off; target order 0x14,0x18,0x10 (a4,a2,a3). Try a sonnet permutation or a u32 local */
void fldCreateCharaObjGetFieldSet(u32 *a1, s32 a2, s32 a3, s32 a4)
{
    a1[6] = a2;
    a1[5] = a4;
    a1[4] = a3;
}
#else
INCLUDE_ASM(fldCreateCharaObjGetFieldSet);
#endif

s32 fldCreateCharaObjGetField8(fldCreateCharaObjGetField8Work_t *a1)
{
    return a1->value;
}

s32 fldCreateCharaObjGetField9(fldCreateCharaObjGetField9Work_t *a1)
{
    return a1->value;
}

void fldCreateCharaObjClearField9(fldCreateCharaObjClearField9Work_t *a1)
{
    a1->value = 0;
}
