#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "dungeon/cmbMap.h"
#include "event/evtModelList.h"
#include "field/fldAutoMap.h"
#include "field/fldCamera.h"
#include "field/fldChara.h"
#include "field/fldGroup.h"
#include "gte/gteMatrix.h"
#include "lib/crt/crt0.h"
#include "lib/sceGu/sceGuSetCallback2.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"
#include "title/ttlScreen.h"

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

fldVram8_t *fldDrawObjsCalcD(s32 a1)
{
  fldVram8_t *vram8;
  s32 i;

  vram8 = unkWork7Copy->vram8;
  for (i = 0; i != 32; i++, vram8++)
    if (vram8->id == a1)
      return vram8;
  return NULL;
}

fldVram8_t *fldDrawObjsProcE()
{
  fldVram8_t *vram8;
  s32 v1;

  vram8 = unkWork7Copy->vram8;
  v1 = 32;
  do {
    v1--;
    if (!vram8->used) {
      vram8->used = 1;
      return vram8;
    }
    vram8++;
  } while (v1);
  return NULL;
}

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

#ifdef NON_MATCHING
/* 24 of 123 words differ: body right up to the shadow loop (otz + 255 in a local fixed the s1 save); left: lit_F24 literal (header gap) and the flag-clear loop: retail keeps i and a byte offset apart with slt and lh flags (s16), rec[i]/pointer forms give one IV with bne */
void fldDrawObjs(s32 a1)
{
    dbgEditorMoveCharaWork_t *chara;
    sprObj_t *obj;
    s32 otz;
    f32 x;
    f32 y;
    s32 alpha;
    s32 prio;
    s32 count;
    fldObjShadow_t *rec;
    s32 i;

    PushMatrix();
    sprPoolUpdateObjs();
    PopMatrix();
    PushMatrix();
    btlClearEncounterProc(fldDrawObjsBufB, 0);
    cmbDrawSprObjs();
    if (evtClearStartScriptsFlag() && (chara = unkWork7->ptrB) != NULL) {
        obj = &fldCharaSprPool->obj[(s16)chara->index];
        if (obj != NULL) {
            gteRtpsMapClip(chara->x, (s16)(chara->height - 320), chara->y);
            gte_stszotz(&otz);
            x = obj->x - 12;
            y = obj->y - 80;
            prio = otz + 255;
            alpha = 255 - (sysTaskFrameCount & 0x3F) * 4;
            drawCmdCreateSprite(0xC3, prio, -1, 0.0f, 0.0f, 24.0f, 24.0f, x, y);
            drawCmdCreateSprite(0xC4, prio, (alpha << 24) | 0xFFFFFF, 0.0f, 0.0f, 24.0f, 24.0f, x, y);
        }
    }
    PopMatrix();
    count = fldObjShadows->count;
    for (i = 0; i < count; i++) {
        rec = &fldObjShadows->rec[i];
        if (rec->flags & 1) {
            rec->flags &= ~2;
        }
    }
}
#else
INCLUDE_ASM(fldDrawObjs);
#endif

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

void fldCmdGETDISTANSGet(s32 a1, s32 a2)
{
    dbgEditorInitWorkFlagB++;
}

#ifdef NON_MATCHING
/* 158 of 188 words differ: branchy: Hex-Rays gotos (animeDirLock odd-dir flip) merged into one structure; word count 155 off, shape not tuned */
void fldObjSetAnimeDir(fldDrawObjsWork_t *a1)
{
    fldObjSprites_t *parent;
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
    obj = &fldCharaSprPool->obj[(s16)a1->objIndex];
    rot = dbgCameraMode.fldCameraRotY;
    anime = a1->anime;
    if (parent) {
        rot = (s16)(dbgCameraMode.fldCameraRotY - parent->flags);
    }
    dir = (a1->dir - (((rot + 128) / 512) % 8) + 8) % 8;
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
        if (a1->bankSlot && a1->bankSlot->common == 1) {
            anime = (u8)anime % 36;
        }
        entry = 2 * anime + fldObjAnimeDirOffsets[half];
        a1->animEntryIndex = entry;
        obj->sprAnimEntryIndex = entry;
    } else {
        v = fldObjAnimeTable[8 * a1->animeSet + dir];
        obj->flags = (obj->flags & ~8) | ((v >> 8) & 8);
        if (a1->bankSlot && a1->bankSlot->common == 1) {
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

void fldObjTurnDir(fldObjTurnDirWork_t *a1, s32 a2)
{
    if (a1) {
        a1->value = (unkWork7->objTurnDirPtr->value + a2) % 8;
    }
}

void fldObjFaceObj(fldObjFaceObjWork_t *a1, fldObjFaceObjWorkB_t *a2)
{
    u16 value;
    u16 posX;
    s16 dz;

    if (a1) {
        if (a2) {
            value = a2->value;
            posX = a1->posX;
            dz = a2->valueB - a1->posZ;
            a1->baseDir = a1->dirFromVector;
            a1->dirFromVector = fldGetDirFromVector((s16)(value - posX), dz);
        }
    }
}

void fldObjSetPalette(fldDrawObjsWork_t *a1, s32 a2)
{
    sprObj_t *obj;

    obj = &fldCharaSprPool->obj[a1->objIndex];
    a1->pictureAttr = a2;
    obj->pictureAttr = a2;
    obj->pal = 16 * (a2 + 16 * ((obj->pal - 320) / 256)) + 320;
}

void fldCmdWALKDEFSet(s32 a1)
{
    unkWork7->walkSe = a1;
}

INCLUDE_ASM(fldSetAllWalkMode);
INCLUDE_ASM(fldObjSetWalkOnHit);
INCLUDE_ASM(fldCmdUNFREESet);

dbgEditorMoveCharaWork_t *fldObjSetFlagsGet(void)
{
    return unkWork7->ptrB;
}

void fldObjSetFlags(u8 flags)
{
    unkWork7->objFlags |= flags;
}

INCLUDE_ASM(fldObjClearFlags);
INCLUDE_ASM(sysRunRequestSet);
INCLUDE_ASM(sysRunRequestSetB);

s32 fldObjClearFlagsGet(void)
{
    return unkWork7->objFlags & 1;
}

INCLUDE_ASM(evtMainSet);
INCLUDE_ASM(fldObjClearFlagsCalc);

#ifdef NON_MATCHING
/* 112 of 113 words differ: error: proto fix: dbgEditorMoveCharaRunTable entry arg types (proto_fixes); draft written with a table copy loop, unverified; also retail copies table with 7 lw/sw before loop */
s32 dbgEditorMoveCharaRun(s32 a1, s16 *a2, dbgEditorMoveCharaWorkB_t *a3, s16 *a4)
{
    s32 (*table[7])(s32, void *, void *, s8, s32);
    u32 v24[2];
    u8 v25[16];
    s32 i;
    s32 result;

    for (i = 0; i < 7; i++) {
        table[i] = dbgEditorMoveCharaRunTable[i];
    }
    for (i = 0; i < 7; i++) {
        if (table[i](a1, a2, v24, 0, i % 2)) {
            goto second;
        }
    }
    result = (u16)a2[3];
    a3->alphaStep = result;
    a3->layer = a2[0];
    a3->alpha = a2[1];
    a3->targetAlpha = a2[2];
    return result;
second:
    for (i = 0; i < 7; i++) {
        if (table[i](a1, v24, v25, 0, i % 2)) {
            goto third;
        }
    }
    result = v24[0];
    *(u32 *)&a3->layer = v24[0];
    *(u32 *)&a3->targetAlpha = v24[1];
    return result;
third:
    result = (u16)a4[3];
    a3->alphaStep = result;
    a3->layer = a4[0];
    a3->alpha = a4[1];
    a3->targetAlpha = a4[2];
    return result;
}
#else
INCLUDE_ASM(dbgEditorMoveCharaRun);
#endif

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

#ifdef NON_MATCHING
/* 97 of 83 words differ: retest */
s32 fldObjLoadBank(s32 a1, u8 *a2)
{
    fldDrawObjsWorkE_t *vram = NULL;
    fldVram8_t *vram8 = NULL;
    fldDrawObjsWorkC_t *slotA = NULL;
    fldDrawObjsWorkD_t *slotB = NULL;
    s32 i;

    for (i = 0; i < 32; i++) {
        if (a1 == unkWork7Copy->vram[i].id) {
            vram = &unkWork7Copy->vram[i];
            break;
        }
    }
    for (i = 0; i < 32; i++) {
        if (a1 == unkWork7Copy->vram8[i].id) {
            vram8 = &unkWork7Copy->vram8[i];
            break;
        }
    }
    for (i = 0; i < 32; i++) {
        if (a1 == unkWork7Copy->slotA[i].id) {
            slotA = &unkWork7Copy->slotA[i];
            break;
        }
    }
    for (i = 0; i < 32; i++) {
        if (a1 == unkWork7Copy->slotB[i].id) {
            slotB = &unkWork7Copy->slotB[i];
            break;
        }
    }
    if (vram) {
        vram->used = 1;
        vram8->used = 1;
        if (slotA) {
            slotA->used = 1;
        }
        if (slotB) {
            slotB->used = 1;
        }
    } else {
        fldObjBankId = a1;
        fileBnpStartLoad(7000, sysFileTable[a1], (s32 (*)(u32, u32))fldObjLoadBankTask);
        fileBnpLoadWait();
    }
    *a2 = 3;
    return 3;
}
#else
INCLUDE_ASM(fldObjLoadBank);
#endif

INCLUDE_ASM(fldCmdTAIKIOFFALLProc);

#ifdef NON_MATCHING
/* 18 of 15 words differ: retail j into loop middle (rotated while); do-while/while/for all give strength-reduced or inverted loops */
void *fldGetCharaBank(s32 a1)
{
    u8 *p = fldCharaBankIdList;

    do {
        if (a1 == *p++) {
            return fldCharaBank_0;
        }
    } while (p != fldObjMoveAnimeIds);
    return fldCharaBank_1;
}
#else
INCLUDE_ASM(fldGetCharaBank);
#endif

INCLUDE_ASM(fldCmdMOVEXYZProc);

#ifdef NON_MATCHING
/* 45 of 84 words differ: first draft 45/84 off; condition order and loop vs pointer compare differ; target loop bound is fldObjMoveAnimeIds pointer */
s32 dbgEditorInitWorkProc(s32 a1, s32 a2)
{
    s32 i;
    s32 r;

    if (fldLocation.sndEventSoundOn) {
        if (a1 == 1) {
            return 13;
        }
        if (a1 == 38 || a1 == 36 || a1 == 58) {
            return 0;
        }
        if (a2 && a1 == 163) {
            return 0;
        }
        if ((u32)(a1 - 379) < 29) {
            return 7;
        }
        if (a1 == 40 || a1 == 39 || a1 == 90 || a1 == 453 || (u32)(a1 - 450) < 3 || a1 == 108
            || (u32)(a1 - 355) < 24 || (u32)(a1 - 412) < 41) {
            return 0;
        }
    }
    for (i = 0; i < 24; i++) {
        if (a1 == fldCharaBankIdList[i]) {
            return 13;
        }
    }
    r = sysRand();
    if ((u32)(r % 6 - 3) >= 2) {
        return r % 6 + 30;
    }
    return 30;
}
#else
INCLUDE_ASM(dbgEditorInitWorkProc);
#endif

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

#ifdef NON_MATCHING
/* 3 of 36 words differ: local dir[5] init is .rodata copy, target copies from fldObjDirTable symbol; only symbol differs */
void fldCmdKAOProc(char *a1, s32 index)
{
    s32 dir[5] = { 4, 3, 0, 1, 2 };
    s32 v;

    if (a1) {
        v = dir[index];
        fldObjSetAnime((fldDrawObjsWork_t *)a1, v, 1);
        a1[1] = v;
        fldObjSetAnimeDir((fldDrawObjsWork_t *)a1);
    }
}
#else
INCLUDE_ASM(fldCmdKAOProc);
#endif

INCLUDE_ASM(fldCmdCHARAProc);
INCLUDE_ASM(fldLoadCharaBank);
INCLUDE_ASM(fldObjCreateSprite);
INCLUDE_ASM(fldObjInitSprites);
INCLUDE_ASM(fldObjSetAllDir);
INCLUDE_ASM(fldCmdBANKPARGProc);

#ifdef NON_MATCHING
/* 449 of 464 words differ: retest */
fldDrawObjsWork_t *fldCreateCharaObj(s32 a1, s32 index, s32 a3, s32 a4, s32 a5, s16 a6, s16 a7)
{
    fldWork_t *w = unkWork7;
    fldWork_t *slots;
    fldDrawObjsWork_t *obj;
    fldObjSprites_t *parent;
    fldDrawObjsWorkE_t *tex;
    fldVram8_t *clut;
    fldDrawObjsWorkC_t *anim;
    fldDrawObjsWorkD_t *bank;
    sprObj_t *spr;
    fldObjShadow_t *shadow;
    void *data;
    s16 rot;
    s16 pictureId;
    s16 dx;
    s16 dz;
    s8 idleAnime;
    s32 i;
    s32 s;
    s32 c;
    s32 sprIndex;
    s32 shadowIndex;
    s32 attr;
    s32 floorY;
    s32 dirBase;
    s32 dir;

    for (obj = w->charaList; obj != NULL; obj = obj->next) {
        if (obj->id != a1)
            continue;
        dirBase = a6 * 2 + 1;
        rot = fldCameraRotY;
        if (obj->parent != NULL)
            rot -= obj->parent->flags;
        obj->shownDir = -1;
        obj->pos.vx = a3;
        obj->pos.vy = a4;
        obj->cmdCHARADELFlags |= a7 * 4;
        obj->pos.vz = a5;
        dir = (dirBase + (rot + 128) / 512 % 8) % 8;
        obj->dir = dir;
        obj->floorY = sysRequestClearProc(&obj->pos.vx, dir, 1);
        if (!(obj->cmdCHARADELFlags & 4))
            obj->pos.vy += obj->floorY;
        parent = obj->parent;
        if (parent == NULL) {
            obj->localPos = obj->pos;
            return obj;
        }
        s = rsin(parent->flags);
        c = rcos(parent->flags);
        dz = obj->pos.vz - parent->valueC;
        dx = obj->pos.vx - parent->value;
        obj->localPos.vz = (c * dz >> 12) + (s * dx >> 12);
        obj->localPos.vy = obj->pos.vy - parent->valueB;
        obj->localPos.vx = (c * dx >> 12) - (s * dz >> 12);
        return obj;
    }

    w->self->next = evtPoolAlloc(1, &w->pool, sizeof(fldDrawObjsWork_t));
    w->self = w->self->next;
    w->self->next = NULL;
    obj = w->self;
    obj->id = a1;
    obj->hidden = 0;
    obj->pictureId = index;
    obj->anime = 0;
    obj->animEntryIndex = 0;
    obj->idleTimer = -3600;
    dirBase = a6 * 2 + 1;
    obj->dir = obj->baseDir = (dirBase + (fldCameraRotY + 128) / 512 % 8) % 8;
    obj->idleState = 3;
    obj->shownDir = -1;
    obj->animeDirLock = -1;
    obj->animeSet = -1;
    obj->hitRadius = 32;
    obj->depthBias = 0;
    obj->bank = NULL;
    obj->subSpr = NULL;
    obj->pictureAttr = 0;
    obj->tintB = 0x80;
    obj->walkSe = w->walkSe;
    obj->shadowSize = 44;
    obj->fixedDir = -1;
    obj->tintR = 0x80;
    obj->tintG = 0x80;
    obj->blend = 0;
    obj->parent = NULL;
    fldCreateCharaObjSet(&obj->charaSet);
    obj->charaSet.valueT = 6;
    obj->cmdCHARADELFlags = a7 * 4 | 2;
    obj->pos.vz = a5;
    obj->pos.vx = a3;
    obj->pos.vy = a4;
    obj->charaSet.valueU = 0;
    floorY = sysRequestClearProc(&obj->pos.vx, obj->dir, 1);
    if (!(obj->cmdCHARADELFlags & 4))
        obj->pos.vy += floorY;
    obj->floorY = floorY;
    slots = unkWork7Copy;
    obj->localPos = obj->pos;
    obj->parent = NULL;

    for (i = 0, tex = slots->vram; i < 32; i++, tex++)
        if (tex->id == index)
            break;
    if (i == 32)
        tex = NULL;
    obj->texSlot = tex;
    tex->used = 1;

    for (i = 32, clut = slots->vram8; i != 0; i--, clut++)
        if (clut->id == index)
            break;
    if (i == 0)
        clut = NULL;
    obj->clutSlot = clut;
    clut->used = 1;

    for (i = 32, anim = slots->slotA; i != 0; i--, anim++)
        if (anim->id == index)
            break;
    if (i == 0)
        anim = NULL;
    obj->animSlot = anim;
    anim->used = 1;

    for (i = 32, bank = slots->slotB; i != 0; i--, bank++)
        if (bank->id == index)
            break;
    if (i == 0)
        bank = NULL;
    obj->bankSlot = bank;

    if (bank != NULL) {
        bank->used = 1;
        if (!bank->common) {
            data = bank->entries;
            obj->bank = NULL;
            goto loaded;
        }
    }
    pictureId = obj->pictureId;
    for (i = 0; i < 24; i++) {
        if (fldCharaBankIdList[i] == pictureId) {
            data = fldCharaBank_0;
            obj->bank = fldCharaBank_0;
            goto loaded;
        }
    }
    data = fldCharaBank_1;
    obj->bank = fldCharaBank_1;
loaded:
    obj->move = NULL;
    obj->jump = NULL;
    obj->tintFade = NULL;
    obj->animeCmd = NULL;
    if (obj->bankSlot == NULL || obj->bankSlot->common == 1)
        idleAnime = dbgEditorInitWorkProc(index, 0);
    else
        idleAnime = -1;
    obj->idleAnime = idleAnime;
    sprIndex = cmbCreateSprObj(&obj->texSlot->pos, &obj->clutSlot->pos, obj->animSlot->anim, data);
    spr = &fldCharaSprPool->obj[sprIndex];
    obj->objIndex = sprIndex;
    spr->tintR = obj->tintR;
    spr->tintG = obj->tintG;
    spr->tintB = obj->tintB;
    if (obj->texSlot != NULL) {
        spr->slot = obj->texSlot->field_8;
        spr->pictureAttr = obj->pictureAttr;
    }
    if (sndEventSoundOn) {
        if ((index >= 450 && index < 453) || index == 108) {
            attr = qstGetPictureAttr(index);
            spr->pictureAttr = attr;
            obj->pictureAttr = attr;
        }
        spr->sprObjCreateFlag = 0;
        if (index == 449)
            spr->sprObjCreateFlag = 1;
    }
    fldObjSetAnime(obj, 0, 1);
    shadowIndex = fldObjShadowAdd(16, obj->shadowSize);
    obj->shadowIndex = shadowIndex;
    shadow = &fldObjShadows->rec[shadowIndex];
    shadow->flags |= 8;
    shadow->shade = ((obj->tintR + obj->tintG + obj->tintB) / 3 * (128 - obj->floorY) * 32 >> 12) * 3510 >> 12;
    return obj;
}
#else
INCLUDE_ASM(fldCreateCharaObj);
#endif

INCLUDE_ASM(fldCmdMOVEXYZProcB);
INCLUDE_ASM(fldSetFreeInit);
INCLUDE_ASM(dbgEditorMoveChara);
INCLUDE_ASM(evtMainProc);
INCLUDE_ASM(dbgEditorMoveCharaProcD);
INCLUDE_ASM(dbgEditorMoveCharaProcE);
INCLUDE_ASM(dbgEditorMoveCharaLoad);

void evtDrawDraw(s32 a1)
{
    dbgEditorMoveCharaLoad(a1, 1);
    fldDrawObjs(0);
}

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
