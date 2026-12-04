#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "dungeon/cmbMap.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcGry.h"
#include "effect/efcHolyArk.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcRagnarok.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcStagnantAir.h"
#include "effect/efcSummonGuards.h"
#include "event/evtModelList.h"
#include "event/evtScript.h"
#include "facility/fclPersona.h"
#include "field/fldAutoMap.h"
#include "field/fldBg.h"
#include "field/fldCamera.h"
#include "field/fldChara.h"
#include "field/fldGroup.h"
#include "field/fldMain.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "gte/gteMatrix.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"
#include "title/ttlScreen.h"

static inline fldDrawObjsWorkC_t *fldCmdUnsharedAnimSlot(fldDrawObjsWorkC_t *slot, fldDrawObjsWork_t *obj)
{
    if (obj->animSlot == slot) {
        return NULL;
    }
    return slot;
}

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

fldObjStartMoveWork_t *fldDrawObjsProcF(void)
{
    fldObjStartMoveWork_t *p;
    s32 i;

    p = unkWork7Copy->movePool;
    for (i = 32; i != 0; i--, p++) {
        if (!p->used) {
            p->used = 1;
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
/* 12 aligned diffs: shadow loop still advances a record pointer instead of a byte offset */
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
            drawCmdCreateSprite(0xC3, prio, -1, 0.0f, 0.0f, lit_F24_08c12c74, lit_F24_08c12c74, x, y);
            drawCmdCreateSprite(0xC4, prio, (alpha << 24) | 0xFFFFFF, 0.0f, 0.0f, lit_F24_08c12c74, lit_F24_08c12c74, x, y);
        }
    }
    PopMatrix();
    fldObjShadowTable_t *table = fldObjShadows;
    count = table->count;
    if (count > 0) {
        fldObjShadow_t *base = table->rec;
        i = 0;
        do {
            s32 flags;

            rec = &base[i++];
            flags = (s16)rec->flags;
            if (flags & 1) {
                rec->flags = flags & ~2;
            }
        } while (i < table->count);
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

s32 fldCmdGETDISTANSGet(s32 a1, s32 a2)
{
    return ++dbgEditorInitWorkFlagB;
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
s32 dbgEditorMoveCharaRun(s16 *a1, s16 *a2, SVECTOR *a3, s16 *a4)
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
    a3->pad = result;
    a3->vx = a2[0];
    a3->vy = a2[1];
    a3->vz = a2[2];
    return result;
second:
    for (i = 0; i < 7; i++) {
        if (table[i](a1, v24, v25, 0, i % 2)) {
            goto third;
        }
    }
    result = v24[0];
    *(u32 *)&a3->vx = v24[0];
    *(u32 *)&a3->vz = v24[1];
    return result;
third:
    result = (u16)a4[3];
    a3->pad = result;
    a3->vx = a4[0];
    a3->vy = a4[1];
    a3->vz = a4[2];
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

#ifdef NON_MATCHING
/* 236 of 257 words differ: nonmatch 236: first draft is 92% off (structured rewrite of Hex-Rays gotos: box test as (a1x||a2x)&&(a1z||a2z), per-object size 32/64/128); a1,a2,a3 are s16 xyz triples (proto_fixes row, now indexed s16[0..2]) */
s32 dbgEditorCheckPictureHit(s16 *a1, s16 *a2, u16 *a3, u8 a4, s32 a5)
{
    fldDrawObjsWork_t *obj;
    s32 size;
    s32 radius;
    s32 vx;
    s32 vy;
    s32 vz;
    s32 x1;
    s32 x2;
    s32 z1;
    s32 z2;
    s32 lx;
    s32 hx;
    s32 lz;
    s32 hz;
    s32 reach;
    s32 dx;
    s32 dz;
    s32 ang;
    s32 s;
    s32 c;
    s16 px;
    s32 pz;
    s32 sq1;
    s32 sq2;

    dbgEditorPictureHit = 0;
    for (obj = unkWork7->charaList; obj != NULL; obj = obj->next) {
        if (obj->hidden == 1 || obj->pictureId == -1 || obj->editorFlag) {
            continue;
        }
        size = 32;
        if (fldLocation.sndEventSoundOn && qstGetPictureHitType(obj->pictureId)) {
            size = 128;
            if (!qstCheckPictureLarge(obj->pictureId)) {
                size = 64;
            }
            dbgEditorPictureHit = 1;
        }
        radius = (s8)obj->hitRadius;
        vx = obj->pos.vx;
        vz = obj->pos.vz;
        vy = obj->pos.vy;
        x1 = (s16)(vx - radius - size);
        x2 = (s16)(vx + radius + size);
        z1 = (s16)(vz - radius - size);
        z2 = (s16)(radius + vz + size);
        if (x2 >= x1) {
            lx = (s16)(x1 - size);
            hx = (s16)(x2 + size);
        } else {
            lx = (s16)(x2 - size);
            hx = (s16)(x1 + size);
        }
        if (z2 >= z1) {
            lz = (s16)(z1 - 2 * size);
            hz = (s16)(z2 + 2 * size);
        } else {
            lz = (s16)(z2 - 2 * size);
            hz = (s16)(z1 + 2 * size);
        }
        if (!((a1[0] >= lx && a1[0] <= hx) || (a2[0] >= lx && a2[0] <= hx))) {
            continue;
        }
        if (!((a1[2] >= lz && a1[2] <= hz) || (a2[2] >= lz && a2[2] <= hz))) {
            continue;
        }
        if (vy < a2[1] - 50 || a2[1] < vy - 170) {
            continue;
        }
        reach = size + radius;
        dx = vx - a2[0];
        dz = vz - a2[2];
        sq1 = SquareRoot0((vz - a1[2]) * (vz - a1[2]) + (vx - a1[0]) * (vx - a1[0]));
        if (sq1 >= reach - 1) {
            sq2 = SquareRoot0(dz * dz + dx * dx);
            if (sq2 >= reach - 1) {
                continue;
            }
        }
        ang = -(ratan2(dx, dz) + 1024);
        s = rsin(ang);
        c = rcos(ang);
        px = obj->pos.vx;
        pz = (u16)obj->pos.vz + ((reach * s) >> 12);
        a3[1] = a1[1];
        a3[0] = px + ((reach * c) >> 12);
        a3[2] = pz;
        dbgEditorCheckPictureHitProc(&obj->charaSet.script, a4, 0);
        if (!fldLocation.sndEventSoundOn || !qstGetPictureHitType(obj->pictureId)) {
            unkWork7->hitChara = obj;
            obj->editorFlag = 1;
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM(dbgEditorCheckPictureHit);
#endif

#ifdef NON_MATCHING
/* 19 of 29 words differ: nonmatch 19: header now has index; gcc counts i down (bnez) where retail counts up with s2=32 compare; do/while with i++ first 26 off, Hex-Rays nested form 49 off */
s32 fldInvertVramPalettes(s32 a1)
{
    s32 i;
    fldDrawObjsWorkE_t *vram;
    s32 result;

    vram = unkWork7Copy->vram;
    for (i = 0; i < 32; i++, vram++) {
        result = vram->used;
        if (result) {
            drawInvertPicturePalette(vram->index);
        }
    }
    return result;
}
#else
INCLUDE_ASM(fldInvertVramPalettes);
#endif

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

void fldCmdTAIKIOFFALLProc(s32 a1)
{
    fldDrawObjsWork_t *obj;
    s32 r;

    obj = unkWork7->charaList;
    while (obj != NULL) {
        if (fldLocation.sndEventSoundOn && (u32)(obj->pictureId - 379) < 29) {
            r = sysRand();
            obj->idleState = 3;
            obj->idleTimer = 180 * (r / 180) - r;
            obj = obj->next;
            continue;
        }
        if (obj->bankSlot == NULL || obj->bankSlot->common == 1) {
            if (obj->id == -2) {
                obj = obj->next;
                continue;
            }
            if (a1) {
                r = sysRand();
                obj->idleState = 3;
                obj->idleTimer = 180 * (r / 180) - r;
            } else {
                obj->idleTimer = -3600;
                obj->idleState = 3;
                if (obj->animeCmd) {
                    obj->animeCmd->hold = 0;
                }
            }
        }
        obj = obj->next;
    }
}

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

#ifdef NON_MATCHING
/* 13 words differ: quotient stores are scheduled before the following signed divides instead of after them */
void fldCmdMOVEXYZProc(fldDrawObjsWork_t *obj, s16 x, s16 y, s16 z, s16 frames, s16 kind, u8 *status)
{
    fldObjStartMoveWork_t *move;
    SVECTOR *pos;
    s32 dx, dy, dz;
    s32 remain;
    s32 dstX = x;
    s32 dstY = y;
    s32 dstZ = z;
    s32 duration = frames;

    if (!obj) {
        return;
    }
    pos = &obj->pos;
    if (obj->move) {
        *obj->move->status = 3;
        move = obj->move;
    } else {
        fldObjStartMoveWork_t *slot = unkWork7Copy->movePool;
        s32 i = 0;
        do {
            if (!slot->used) {
                slot->used = 1;
                goto gotSlot;
            }
            ++slot;
        } while (++i != 32);
        slot = NULL;
    gotSlot:
        move = slot;
        obj->move = slot;
    }
    dx = dstX - pos->vx;
    dy = dstY - pos->vy;
    dz = dstZ - pos->vz;
    if (duration != 0) {
        if (dx != 0) {
            goto startMove;
        }
        if (dy != 0) {
            goto startMove;
        }
        if (dz != 0) {
            goto startMove;
        }
    }
    move->used = 0;
    obj->move = NULL;
    *status = 3;
    return;

startMove:
    move->bankLoaded = 0;
    move->mode = 1;
    move->frames = duration;
    move->kind = kind;
    remain = (u32)SquareRoot0((u32)dx * dx + (u32)dy * dy + (u32)dz * dz) << 12;
    move->remain = remain;
    move->w = dstX;
    move->count = dstY;
    move->dstZ = dstZ;
    move->curX = (u32)pos->vx << 12;
    move->curY = (u32)pos->vy << 12;
    move->curZ = (u32)pos->vz << 12;
    move->speed = remain / duration;
    move->stepX = (s32)((u32)dx << 12) / duration;
    move->stepY = (s32)((u32)dy << 12) / duration;
    move->stepZ = (s32)((u32)dz << 12) / duration;
    *status = 2;
    move->status = status;
}
#else
INCLUDE_ASM(fldCmdMOVEXYZProc);
#endif

#ifdef NON_MATCHING
/* 1 aligned instruction differs: bank-scan branch operands are reversed; its end pointer is the adjacent symbol */
s32 dbgEditorInitWorkProc(s32 id, s32 special)
{
    s32 i;
    s32 r;

    if (fldLocation.sndEventSoundOn) {
        if (id == 1) {
            return 13;
        }
        if (id == 38 || id == 36 || id == 58) {
            return 0;
        }
        if (special) {
            goto checkSpecific;
        }
checkRange:
        if (((u32)id - 379) < 29) {
            return 7;
        }
        if (id == 40) {
            goto zero;
        }
        if (id == 39) {
            goto zero;
        }
        if (id == 90) {
            goto zero;
        }
        if (id == 453) {
            goto zero;
        }
        if (((u32)id - 450) < 3 || id == 108
            || ((u32)id - 355) < 24 || ((u32)id - 412) < 41) {
            return 0;
        }
    }
    for (i = 0; i < 24; i++) {
        if (id == fldCharaBankIdList[i]) {
            return 13;
        }
    }
    r = sysRand();
    if ((u32)(r % 6 - 3) >= 2) {
        return r % 6 + 30;
    }
    return 30;

checkSpecific:
    if (id != 163) {
        goto checkRange;
    }
zero:
    return 0;
}
#else
INCLUDE_ASM(dbgEditorInitWorkProc);
#endif

INCLUDE_ASM(dbgEditorInitWork);
INCLUDE_ASM(fldCmdPEFECTProc);
INCLUDE_ASM(fldObjLoadBankTaskProc);
INCLUDE_ASM(fldObjLoadBankTask);
INCLUDE_ASM(fldObjLoadBankTaskProcB);
INCLUDE_ASM(fldStartCharaAnime);
INCLUDE_ASM(fldCmdALLMUKIProc);
INCLUDE_ASM(fclSummonEffectStartAnimeCalc);
INCLUDE_ASM(fldObjSetAnime);
INCLUDE_ASM(fldObjStartMove);

void fldCmdKAOProc(fldDrawObjsWork_t *obj, s32 index)
{
    fldObjDirTable_t dir = fldObjDirTable;
    s32 value;

    if (obj) {
        value = dir.directions[index];
        fldObjSetAnime(obj, value, 1);
        obj->animeDirLock = value;
        fldObjSetAnimeDir(obj);
    }
}

INCLUDE_ASM(fldCmdCHARAProc);
INCLUDE_ASM(fldLoadCharaBank);
INCLUDE_ASM(fldObjCreateSprite);
INCLUDE_ASM(fldObjInitSprites);
INCLUDE_ASM(fldObjSetAllDir);

#ifdef NON_MATCHING
/* 8 aligned diffs: bank/list load scheduling and CLUT slot loop tail */
void fldCmdBANKPARGProc(fldDrawObjsWork_t *a1)
{
    fldWork_t *work;
    fldDrawObjsWork_t *obj;
    fldVram8_t *clutSlot;
    fldDrawObjsWorkE_t *texSlot;
    fldDrawObjsWorkD_t *bankSlot;
    fldDrawObjsWorkC_t *animSlot;

    work = unkWork7;
    a1->pictureId = -1;
    obj = work->charaList;
    a1->bank = NULL;
    bankSlot = a1->bankSlot;
    animSlot = a1->animSlot;
    texSlot = a1->texSlot;
    clutSlot = a1->clutSlot;
    while (obj != NULL) {
        if (obj == a1) {
            obj = a1->next;
        } else {
            if (animSlot) {
                animSlot = fldCmdUnsharedAnimSlot(animSlot, obj);
            }
            if (bankSlot && obj->bankSlot == bankSlot) {
                bankSlot = NULL;
            }
            if (texSlot && obj->texSlot == texSlot) {
                texSlot = NULL;
            }
            if (clutSlot) {
                fldVram8_t *other = obj->clutSlot;
                obj = obj->next;
                if (other == clutSlot) {
                    clutSlot = NULL;
                }
            } else {
                obj = obj->next;
            }
        }
    }
    if (animSlot) {
        animSlot->used = 0;
    }
    if (bankSlot) {
        bankSlot->used = 0;
    }
    if (texSlot) {
        texSlot->used = 0;
    }
    if (clutSlot) {
        clutSlot->used = 0;
    }
    a1->animSlot = NULL;
    a1->bankSlot = NULL;
    a1->texSlot = NULL;
    a1->clutSlot = NULL;
    if (a1->move) {
        a1->move->used = 0;
        *a1->move->status = 3;
        a1->move = NULL;
    }
    if (a1->tintFade) {
        a1->tintFade->value = 0;
        *a1->tintFade->fadeStatus = 3;
        a1->tintFade = NULL;
    }
    if (a1->animeCmd) {
        a1->animeCmd->used = 0;
        *a1->animeCmd->status = 3;
        a1->animeCmd = NULL;
    }
    sprObjFree(a1->objIndex);
    fldObjShadowReset(a1->shadowIndex);
    a1->idleAnime = -1;
    if (a1->subSpr) {
        sprObjFree(*a1->subSpr);
        evtPoolFree(&a1->subSpr, &work->procObjBuf, &work->pool2, work->cmdBANKPARGValue, 20);
        a1->subSpr = NULL;
    }
}
#else
INCLUDE_ASM(fldCmdBANKPARGProc);
#endif

#ifdef NON_MATCHING
/* 42 aligned differences: rotation and record-init scheduling; fallback bank address temporaries */
fldDrawObjsWork_t *fldCreateCharaObj(s32 a1, s32 index, s32 a3, s32 a4, s32 a5, s16 a6, s16 a7)
{
    fldWork_t *w = unkWork7;
    fldDrawObjsWork_t **last = &w->self;
    fldDrawObjsWork_t *tail;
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
    const u8 *bankId;
    s16 dx;
    s16 dz;
    s8 idleAnime;
    s32 i;
    s32 s;
    s32 c;
    s32 sprIndex;
    s32 shadowIndex;
    s32 attr;
    u16 floorY;
    s32 dirBase;
    s32 dir;

    for (obj = w->charaList; obj != NULL; obj = obj->next) {
        if (obj->id != a1)
            continue;
        dirBase = a6 * 2 + 1;
        rot = dbgCameraMode.fldCameraRotY;
        if (obj->parent != NULL)
            rot -= obj->parent->flags;
        obj->shownDir = -1;
        obj->pos.vx = a3;
        obj->pos.vy = a4;
        obj->pos.vz = a5;
        dir = (dirBase + (rot + 128) / 512 % 8) % 8;
        obj->dir = dir;
        obj->cmdCHARADELFlags |= a7 * 4;
        obj->floorY = sysRequestClearProc(&obj->pos.vx, obj->dir, 1);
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
        obj->localPos.vx = (c * dx >> 12) - (s * dz >> 12);
        obj->localPos.vz = (c * dz >> 12) + (s * dx >> 12);
        obj->localPos.vy = obj->pos.vy - parent->valueB;
        return obj;
    }

    tail = *last;
    tail->next = evtPoolAlloc(1, &w->pool, sizeof(fldDrawObjsWork_t));
    *last = (*last)->next;
    (*last)->next = NULL;
    obj = *last;
    obj->id = a1;
    obj->hidden = 0;
    obj->pictureId = index;
    obj->anime = 0;
    obj->animEntryIndex = 0;
    dirBase = a6 * 2 + 1;
    dir = (dirBase + (dbgCameraMode.fldCameraRotY + 128) / 512 % 8) % 8;
    obj->idleTimer = -3600;
    obj->dir = dir;
    obj->idleState = 3;
    obj->baseDir = dir;
    obj->shownDir = -1;
    obj->animeDirLock = -1;
    obj->animeSet = -1;
    obj->depthBias = 0;
    obj->hitRadius = 32;
    obj->bank = NULL;
    obj->subSpr = NULL;
    obj->pictureAttr = 0;
    {
        u8 walkSe = w->walkSe;
        obj->tintB = 0x80;
        obj->walkSe = walkSe;
    }
    obj->fixedDir = -1;
    obj->shadowSize = 44;
    obj->tintG = 0x80;
    obj->tintR = 0x80;
    obj->blend = 0;
    obj->parent = NULL;
    fldCreateCharaObjSet(&obj->charaSet);
    obj->charaSet.valueT = 6;
    obj->cmdCHARADELFlags = a7 * 4 | 2;
    obj->pos.vx = a3;
    obj->pos.vy = a4;
    obj->pos.vz = a5;
    obj->charaSet.valueU = 0;
    floorY = sysRequestClearProc(&obj->pos.vx, obj->dir, 1);
    obj->floorY = floorY;
    if (!(obj->cmdCHARADELFlags & 4))
        obj->pos.vy += floorY;
    slots = unkWork7Copy;
    obj->localPos = obj->pos;
    obj->parent = NULL;

    for (i = 0, tex = slots->vram; i != 32; ++i, ++tex)
        if (index == tex->id)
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

    if (bank == NULL)
        goto missingBank;
    bank->used = 1;
    if (!bank->common) {
        data = bank->entries;
        obj->bank = NULL;
        goto loaded;
    }
    pictureId = obj->pictureId;
    for (i = 0; i < 24; i++) {
        if (fldCharaBankIdList[i] == pictureId) {
            data = fldCharaBank_0;
            obj->bank = fldCharaBank_0;
            goto loaded;
        }
    }
otherBank:
    data = obj->bank = fldCharaBank_1;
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
        spr->slot = obj->texSlot->index;
        spr->pictureAttr = obj->pictureAttr;
    }
    if (fldLocation.sndEventSoundOn) {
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

missingBank:
    pictureId = obj->pictureId;
    bankId = fldCharaBankIdList;
    for (;;) {
        if (pictureId == *bankId) {
            data = obj->bank = fldCharaBank_0;
            goto loaded;
        }
        if (++bankId == fldCharaBankIdList + 24)
            goto otherBank;
    }
}
#else
INCLUDE_ASM(fldCreateCharaObj);
#endif

INCLUDE_ASM(fldCmdMOVEXYZProcB);
INCLUDE_ASM(fldSetFreeInit);

#ifdef NON_MATCHING
/* 93 aligned instruction differences: rotation and speed scheduling, cold audio branches and the zero-vector literal relocation */
s32 dbgEditorMoveChara(fldDrawObjsWork_t *chara)
{
    s16 objIndex = chara->objIndex;
    sprObj_t *sprites = fldCharaSprPool->obj;
    sprObj_t *sprite;
    s32 idleTimer = chara->idleTimer;
    fldWork_t *work = unkWork7;
    s32 oldDir;
    s32 walkSe;
    s32 viewDir;
    u8 objFlags;

    dbgEditorWork = chara;
    oldDir = work->editorValue;
    sprite = sprites + objIndex;
    walkSe = chara->walkSe;
    if (idleTimer >= 181) {
        objFlags = work->objFlags;
        work->value = 3;
        if (objFlags & 2) {
            goto rotateCamera;
        }
    } else {
        objFlags = work->objFlags;
        work->value = 0;
        if (objFlags & 2) {
        rotateCamera:
            dbgEventBgRotateCamera();
            objFlags = work->objFlags;
        }
    }
    if (!(objFlags & 1)) {
        chara->idleTimer = 0;
    } else {
        SVECTOR *pos;
        s16 rotation;
        fldWork_t *moveWork;
        s32 motion[4] = { 0, 0, 0, 0 };
        s32 rotated[4];
        s32 speed;
        u8 dir;
        fldDrawObjsWork_t *node;
        fldObjSprites_t *parent;
        s16 floorY;

        chara->idleTimer += 2;
        rotation = dbgCameraMode.fldCameraRotY;
        moveWork = unkWork7;
        pos = &chara->pos;
        dbgEditorPictureHit = 0;
        speed = sysPadCheckHeld(0x4000) ? 3 : 2;
        if (fldCheckAnalogTilt() == 0) {
            if (sysPadCheckHeld(0x80)) {
                motion[0] = -8;
            }
            if (sysPadCheckHeld(0x20)) {
                motion[0] = 8;
            }
            if (sysPadCheckHeld(0x40)) {
                motion[2] = -8;
            }
            if (sysPadCheckHeld(0x10)) {
                motion[2] = 8;
            }
        } else {
            u32 axis;
            if (sysPadGetAnalogX() == 0 || sysPadGetAnalogX() == 255 ||
                sysPadGetAnalogY() == 0 || sysPadGetAnalogY() == 255) {
                speed = 3;
            }
            axis = sysPadGetAnalogX();
            if (axis < (u32)fldGetAnalogMin()) {
                motion[0] = -8;
            }
            axis = sysPadGetAnalogX();
            if (axis > (u32)fldGetAnalogMax()) {
                motion[0] = 8;
            }
            axis = sysPadGetAnalogY();
            if (axis < (u32)fldGetAnalogMin()) {
                motion[2] = 8;
            }
            axis = sysPadGetAnalogY();
            if (axis > (u32)fldGetAnalogMax()) {
                motion[2] = -8;
            }
        }
        dbgRotVecY(motion, rotated, rotation);
        if (rotated[0] != 0 || rotated[2] != 0) {
            s32 direction = (u8)fldGetDirFromVector(motion[0], motion[2]);
            chara->dir = (direction + unkWork7->editorValue) % 8;
            dbgEditorMoveCharaValueB[0] = rotated[0];
            dbgEditorMoveCharaValueB[2] = rotated[2];
        }
        if (speed != 3) {
            motion[0] = (s32)((u32)motion[0] * speed);
            motion[2] *= speed;
        } else {
            s32 z = motion[2] * 250;
            s32 x = motion[0] * 250;

            motion[2] = z / 100;
            motion[0] = x / 100;
        }
        dbgRotVecY(motion, rotated, rotation);
        if (motion[0] != 0 || motion[2] != 0) {
            moveWork->value = 1;
            if (speed == 3) {
                moveWork->value = 2;
            }
            chara->idleTimer = 0;
        }
        dir = chara->dir;
        /* Clear the per-frame trigger hits before rechecking the new position. */
        evtStartScriptsSet();
        evtClearStartScriptsFlagCalc(0);
        evtClearStartScriptsFlagCalc(1);
        evtClearStartScriptsFlagCalcB(0);
        evtClearStartScriptsFlagCalcB(1);
        evtFadeLoadListsCalc(0);
        evtFadeLoadListsCalc(1);
        for (node = unkWork7->charaList; node != NULL; node = node->next) {
            node->editorFlag = 0;
        }
        if (!(moveWork->objFlags & 4)) {
            SVECTOR resolved __attribute__((aligned(4)));
            SVECTOR grounded __attribute__((aligned(4)));
            SVECTOR target;
            s16 y;
            target.vx = pos->vx + rotated[0];
            target.vy = pos->vy;
            target.vz = pos->vz + rotated[2];
            target.pad = pos->pad;
            dbgEditorMoveCharaRun(&pos->vx, &target.vx, &resolved, &pos->vx);
            grounded = resolved;
            y = grounded.vy;
            grounded.vy = y + sysRequestClearProc(&grounded.vx, 0, 0);
            dbgEditorMoveCharaRun(&grounded.vx, &grounded.vx, &resolved, &pos->vx);
            *pos = resolved;
            if (!(moveWork->objFlags & 4)) {
                SVECTOR probe __attribute__((aligned(4)));
                u16 hit[4];
                probe = *pos;
                probe.vx += dbgEditorMoveCharaValueB[0] * 10;
                probe.vz += dbgEditorMoveCharaValueB[2] * 10;
                if (!dbgEditorCheckPictureHit(&pos->vx, &probe.vx, hit, dir, 0) &&
                    fldObjCheckHitInRangeProcC(&probe.vx, dir, 1) == NULL &&
                    fldObjCheckHitInRangeProcC(&probe.vx, dir, 0) == NULL &&
                    !dbgEditorMoveCharaProc(&probe, dir, 1) &&
                    !dbgEditorMoveCharaProc(&probe, dir, 0) &&
                    fldObjCheckHitInRangeUpdate(&probe, dir, 1) == NULL) {
                    fldObjCheckHitInRangeUpdate(&probe, dir, 0);
                }
            }
        }
        floorY = sysRequestClearProc(&pos->vx, dir, 1);
        chara->floorY = floorY;
        if (!(chara->cmdCHARADELFlags & 4)) {
            pos->vy += floorY;
        }
        dbgEditorMoveCharaProcB(pos, dir, 1, 0);
        dbgEditorMoveCharaProcC(pos, dir, 1, 0);
        dbgEditorFlag = dir;
        dbgEditorExitId = 0;
        if (fldLocation.sndEventSoundOn != 0) {
            mapAreaData_t *areas = mapGetAreaData();
            if (areas != NULL) {
                s32 packedPos = ((u32)pos->vz << 16) | (u16)pos->vx;
                s32 count = areas->count;
                mapArea_t *area = areas->entries;
                if (count != 0) {
                    u32 dirMask = 1u << (dir & 31);
                    u32 i = 0;
                    do {
                        if (mapCheckInArea(area->rect, &packedPos) && ((s32)area->dirMask & (s32)dirMask)) {
                            dbgEditorExitId = i + 1;
                            break;
                        }
                        ++area;
                        ++i;
                    } while ((s32)i != count);
                }
            }
        }
        parent = chara->parent;
        if (parent != NULL) {
            s32 sine = rsin(parent->flags);
            s32 cosine = rcos(parent->flags);
            s32 parentZ = parent->valueC;
            s32 parentX = parent->value;
            s16 dz = chara->pos.vz - parentZ;
            s16 dx = chara->pos.vx - parentX;
            s32 cosZ = (cosine * dz) >> 12;
            s32 sinX = (sine * dx) >> 12;
            s32 cosX = (cosine * dx) >> 12;
            s32 sinZ = (sine * dz) >> 12;

            chara->localPos.vy = chara->pos.vy - parent->valueB;
            chara->localPos.vz = cosZ + sinX;
            chara->localPos.vx = cosX - sinZ;
        } else {
            chara->localPos = chara->pos;
        }
    }

    if (work->editorValueB != oldDir % 8) {
        chara->idleTimer = 0;
    }
    if (work->editorValueD != -1) {
        chara->viewDir = work->editorValueD;
    }
    viewDir = chara->viewDir;
    if (chara->viewDirPrev != viewDir || work->value != work->objValue) {
        const s16 *animation = dbgEditorMoveOffsets[work->value][dbgEditorMoveDirIdx[viewDir]];
        fldDrawObjsWorkE_t *texture;
        fldDrawObjsWorkD_t *bank;
        s8 index;

        if ((viewDir / 2) & 1) {
            sprite->flags |= 8;
        } else {
            sprite->flags &= ~8;
        }
        if (chara->viewDir == 2) {
            sprite->flags &= ~8;
        }
        sprite->tex = work->playerTexSlot[animation[0]]->pos;
        sprite->clut = work->playerClutSlot[animation[0]]->pos;
        texture = work->playerTexSlot[animation[0]];
        sprite->anim = work->playerAnimSlot[animation[0]]->anim;
        if (texture != NULL) {
            sprite->slot = texture->index;
            sprite->pictureAttr = chara->pictureAttr;
        }
        bank = work->playerBankSlot[animation[0]];
        if (bank != NULL) {
            sprite->sprAnimEntry = bank->entries;
        } else {
            sprite->sprAnimEntry = chara->bank;
        }
        if (work->value != work->objValue) {
            sprObjSetAnim(chara->objIndex, 0, 2);
        }
        index = animation[1] * 2 + fldObjAnimeDirOffsets[chara->viewDir / 2];
        chara->animEntryIndex = index;
        sprite->sprAnimEntryIndex = index;
        chara->viewDirPrev = chara->viewDir;
        work->objValue = work->value;
    }
    if (work->value == 3 && sprite->sprObjCreateState == 0) {
        chara->idleTimer = 0;
    }
    if (fldLocation.sndEventSoundOn != 0) {
        walkSe = 15;
    }
    if (walkSe != -1) {
        if (work->value == 1) {
            s32 frame = sprite->frame;
            s32 frames = sprite->sprAnimEntry[chara->animEntryIndex].frameCount;
            if (frame == frames - 1 || frame == frames / 2 - 1) {
                goto playFootstep;
            }
        } else if (work->value == 2) {
            s32 frame = sprite->frame;
            s32 frames = sprite->sprAnimEntry[chara->animEntryIndex].frameCount;
            if (frame == 0 || frame == frames / 2) {
                s32 se;
            playFootstep:
                se = (u32)(walkSe - 10) < 24 ? walkSe + 0x100 : 0x10a;
                if (!sndCheckSe(0, se)) {
                    sndPlaySe(0, se);
                }
            }
        }
    }
    chara->viewDir = (chara->dir - unkWork7->editorValue + 8) % 8;
    if (work->editorValueD != -1) {
        chara->viewDir = work->editorValueD;
    }
    return -1;
}
#else
INCLUDE_ASM(dbgEditorMoveChara);
#endif

INCLUDE_ASM(evtMainProc);
INCLUDE_ASM(dbgEditorMoveCharaProcD);
INCLUDE_ASM(dbgEditorMoveCharaProcE);

#ifdef NON_MATCHING
/* stack layout, block layout, scheduling and float literal pool (1984 words differ; 1994/2052 words) */
void dbgEditorMoveCharaLoad(s32 slot, s32 a2)
{
    s32 otz;
    fldDrawObjsWork_t *cur;
    s16 sxy[2];
    SVECTOR vec;
    s16 quadXY[4][2];
    VECTOR out;
    s32 quadZ[4];
    VECTOR local;
    MATRIX m;
    f32 vtx[12];
    ScePspFMatrix4 proj __attribute__((aligned(16)));
    fldWork_t *work;
    fldWork_t *w;
    void *prev;
    fldDrawObjsWork_t *node;
    fldDrawObjsWork_t *obj;
    struct fldObjSprites_tag *parent;
    SVECTOR *pos;
    fldDrawObjsWorkC_t *animSlot;
    fldDrawObjsWorkD_t *bankSlot;
    fldDrawObjsWorkE_t *texSlot;
    fldVram8_t *clutSlot;
    fldObjStartMoveWork_t *move;
    evtMainWorkB_t *jump;
    evtMainWorkC_t *fade;
    fldCmdANIMEWorkB_t *cmd;
    sprObj_t *spr;
    sprObj_t *sub;
    MATRIX *cam;
    s32 turn;
    s32 dirMod;
    s16 scale;
    s32 hidden;
    s32 visible;
    s32 mask = 0;
    s32 walkSe;
    s32 se;
    s32 s;
    s32 c;
    s32 t;
    s32 i;
    s32 idx;
    s32 count;
    s32 v;
    s32 x;
    s32 y;
    s32 z;
    s16 dx;
    s16 dz;
    s16 dist;
    s16 dy;
    s8 sel;
    f32 x0;
    f32 x1;
    f32 z0;
    f32 z1;
    f32 worldX;
    f32 worldZ;
    f32 halfWidth = 50.0f;
    f32 margin = 1.0f;

    work = unkWork7;
    prev = work;
    cur = work->charaList;
    turn = work->objTurnDirPtr->value;
    if (dbgCameraMode.fldCameraInitCountB || fldLocation.eflwEventId == 156 || fldLocation.eflwEventId == 208 ||
        fldLocation.eflwEventId == 175 || fldLocation.eflwEventId == 176) {
        scale = dbgCameraMode.fldCameraUpdateValueB;
    } else {
        scale = 0x1000;
    }
    work->editorValue = (dbgCameraMode.fldCameraRotY + 128) / 512 % 8;
    if (!a2) {
        if (work->objFlags & 3) {
            evtPlaceNameStartOutProc();
            sysIncPowerTickDelay();
        } else {
            evtPlaceNameStartOut();
        }
    }
    proj = sysGuProjMatrix;
    mapSetProjection();
    dirMod = turn % 8;
    if (cur == NULL) {
        goto finished;
    }
    do {
        hidden = cur->hidden;
        visible = hidden == 0;
        if (visible && !a2) {
            if (!(cur->cmdCHARADELFlags & 1)) {
                goto nextChara;
            }
        }
        if (hidden == 1 && a2) {
            if (!(cur->cmdCHARADELFlags & 1)) {
                goto drawChara;
            }
        }
        if (cur->cmdCHARADELFlags & 1) {
            if (visible) {
                obj = cur;
                obj->pictureId = -1;
                node = unkWork7->charaList;
                obj->bank = NULL;
                animSlot = obj->animSlot;
                bankSlot = obj->bankSlot;
                texSlot = obj->texSlot;
                clutSlot = obj->clutSlot;
                for (; node != NULL; node = node->next) {
                    if (node == obj) {
                        continue;
                    }
                    if (animSlot && animSlot == node->animSlot) animSlot = NULL;
                    if (bankSlot && bankSlot == node->bankSlot) bankSlot = NULL;
                    if (texSlot && texSlot == node->texSlot) texSlot = NULL;
                    if (clutSlot && clutSlot == node->clutSlot) clutSlot = NULL;
                }
                if (animSlot) animSlot->used = 0;
                if (bankSlot) bankSlot->used = 0;
                if (texSlot) texSlot->used = 0;
                if (clutSlot) clutSlot->used = 0;
                obj->animSlot = NULL;
                obj->bankSlot = NULL;
                obj->texSlot = NULL;
                obj->clutSlot = NULL;
                if (obj->move) {
                    obj->move->used = 0;
                    *obj->move->status = 3;
                    obj->move = NULL;
                }
                if (obj->tintFade) {
                    obj->tintFade->value = 0;
                    *obj->tintFade->fadeStatus = 3;
                    obj->tintFade = NULL;
                }
                if (obj->animeCmd) {
                    obj->animeCmd->used = 0;
                    *obj->animeCmd->status = 3;
                    obj->animeCmd = NULL;
                }
            } else {
                w = unkWork7;
                cur->animSlot = work->playerAnimSlot[0];
                cur->bankSlot = work->playerBankSlot[0];
                cur->texSlot = work->playerTexSlot[0];
                cur->clutSlot = work->playerClutSlot[0];
                obj = cur;
                obj->pictureId = -1;
                node = w->charaList;
                obj->bank = NULL;
                animSlot = obj->animSlot;
                bankSlot = obj->bankSlot;
                texSlot = obj->texSlot;
                clutSlot = obj->clutSlot;
                for (; node != NULL; node = node->next) {
                    if (node == obj) {
                        continue;
                    }
                    if (animSlot && animSlot == node->animSlot) animSlot = NULL;
                    if (bankSlot && bankSlot == node->bankSlot) bankSlot = NULL;
                    if (texSlot && texSlot == node->texSlot) texSlot = NULL;
                    if (clutSlot && clutSlot == node->clutSlot) clutSlot = NULL;
                }
                if (animSlot) animSlot->used = 0;
                if (bankSlot) bankSlot->used = 0;
                if (texSlot) texSlot->used = 0;
                if (clutSlot) clutSlot->used = 0;
                obj->animSlot = NULL;
                obj->bankSlot = NULL;
                obj->texSlot = NULL;
                obj->clutSlot = NULL;
                if (obj->move) {
                    obj->move->used = 0;
                    *obj->move->status = 3;
                    obj->move = NULL;
                }
                if (obj->tintFade) {
                    obj->tintFade->value = 0;
                    *obj->tintFade->fadeStatus = 3;
                    obj->tintFade = NULL;
                }
                if (obj->animeCmd) {
                    obj->animeCmd->used = 0;
                    *obj->animeCmd->status = 3;
                    obj->animeCmd = NULL;
                }
                cur->animSlot = work->playerAnimSlot[1];
                cur->bankSlot = work->playerBankSlot[1];
                cur->texSlot = work->playerTexSlot[1];
                cur->clutSlot = work->playerClutSlot[1];
                obj = cur;
                obj->pictureId = -1;
                node = w->charaList;
                obj->bank = NULL;
                animSlot = obj->animSlot;
                bankSlot = obj->bankSlot;
                texSlot = obj->texSlot;
                clutSlot = obj->clutSlot;
                for (; node != NULL; node = node->next) {
                    if (node == obj) {
                        continue;
                    }
                    if (animSlot && animSlot == node->animSlot) animSlot = NULL;
                    if (bankSlot && bankSlot == node->bankSlot) bankSlot = NULL;
                    if (texSlot && texSlot == node->texSlot) texSlot = NULL;
                    if (clutSlot && clutSlot == node->clutSlot) clutSlot = NULL;
                }
                if (animSlot) animSlot->used = 0;
                if (bankSlot) bankSlot->used = 0;
                if (texSlot) texSlot->used = 0;
                if (clutSlot) clutSlot->used = 0;
                obj->animSlot = NULL;
                obj->bankSlot = NULL;
                obj->texSlot = NULL;
                obj->clutSlot = NULL;
                if (obj->move) {
                    obj->move->used = 0;
                    *obj->move->status = 3;
                    obj->move = NULL;
                }
                if (obj->tintFade) {
                    obj->tintFade->value = 0;
                    *obj->tintFade->fadeStatus = 3;
                    obj->tintFade = NULL;
                }
                if (obj->animeCmd) {
                    obj->animeCmd->used = 0;
                    *obj->animeCmd->status = 3;
                    obj->animeCmd = NULL;
                }
                work->ptrB = NULL;
            }
            sprObjFree(cur->objIndex);
            fldObjShadowReset(cur->shadowIndex);
            if (cur->subSpr) {
                sprObjFree(*cur->subSpr);
                evtPoolFree(&cur->subSpr, &work->procObjBuf, &work->pool2, work->cmdBANKPARGValue, 20);
                cur->subSpr = NULL;
            }
            cur->id = -1;
            evtPoolFree(&cur, &work->self, &work->pool, prev, 108);
            goto nextChara;
        } else if (cur->pictureId == -1) {
            goto nextChara;
        } else if (!visible) {
            dbgEditorMoveChara(cur);
        } else {
            obj = cur;
            if (obj->idleTimer >= -3599) {
                if (obj->idleState == 1) {
                    if (obj->idleAnime == -1 && fldLocation.sndEventSoundOn && obj->pictureId >= 379 &&
                        obj->pictureId < 408) {
                        obj->idleAnime = dbgEditorInitWorkProc(obj->pictureId, 0);
                    }
                    fldObjSetAnime(obj, obj->idleAnime, 1);
                    if (obj->animeCmd) {
                        *obj->animeCmd->status = 3;
                    } else {
                        cmd = unkWork7Copy->animeCmdPool;
                        for (i = 0; i < 65; i++, cmd++) {
                            if (!cmd->used) {
                                cmd->used = 1;
                                goto found;
                            }
                        }
                        cmd = NULL;
                    found:
                        obj->animeCmd = cmd;
                    }
                    cmd = obj->animeCmd;
                    cmd->count = 0;
                    cmd->repeat = 0;
                    cmd->holdTimer = 0;
                    cmd->hold = 30;
                    cmd->status = &obj->idleState;
                    obj->idleState = 2;
                    obj->idleTimer = 30;
                } else if (obj->idleState == 3) {
                    obj->idleTimer++;
                    if (obj->idleTimer >= 180) {
                        obj->idleState = 1;
                    }
                }
            }
            if (work->editorValueB != dirMod || cur->dir != cur->shownDir || cur->parent) {
                fldObjSetAnimeDir(cur);
                cur->shownDir = cur->dir;
            }
            obj = cur;
            move = obj->move;
            if (move) {
                if (move->mode == 0) {
                    pos = &obj->pos;
                    walkSe = obj->walkSe;
                    spr = &fldCharaSprPool->obj[obj->objIndex];
                    if (move->animSync == 2) {
                        switch (spr->frame) {
                        case 1:
                        case 2:
                        case 4:
                        case 5:
                            break;
                        default:
                            goto moveDone;
                        }
                    }
                    if (move->kind == 5 && !move->bankLoaded && move->remain / move->speed >= -15 &&
                        move->remain / move->speed <= 15) {
                        fldObjLoadBankTaskProcB(obj, 0, 0, 32, move->status);
                        move->bankLoaded = 1;
                    }
                    if (walkSe != -1) {
                        spr = &fldCharaSprPool->obj[obj->objIndex];
                        if (spr->frame == 0 || spr->frame == spr->sprAnimEntry[obj->animEntryIndex].frameCount / 2) {
                            se = walkSe >= 10 && walkSe < 34 ? walkSe + 256 : 266;
                            if (!sndCheckSe(0, se)) {
                                sndPlaySe(0, se);
                            }
                        }
                    }
                    move->curX += move->stepX;
                    move->curZ += move->stepZ;
                    move->remain -= move->speed;
                    pos->vx = move->curX / 4096;
                    pos->vz = move->curZ / 4096;
                    obj->floorY = sysRequestClearProc(&pos->vx, 0, 0);
                    if (!(obj->cmdCHARADELFlags & 4)) {
                        pos->vy += obj->floorY;
                    }
                    parent = obj->parent;
                    if (parent) {
                        s = rsin(parent->flags);
                        c = rcos(parent->flags);
                        dz = obj->pos.vz - parent->valueC;
                        dx = obj->pos.vx - parent->value;
                        obj->localPos.vy = obj->pos.vy - parent->valueB;
                        obj->localPos.vz = (c * dz >> 12) + (s * dx >> 12);
                        obj->localPos.vx = (c * dx >> 12) - (s * dz >> 12);
                    } else {
                        obj->localPos = obj->pos;
                    }
                    if (move->remain < 0) {
                        if (walkSe != -1) {
                            se = walkSe >= 10 && walkSe < 34 ? walkSe + 256 : 266;
                            if (!sndCheckSe(0, se)) {
                                sndPlaySe(0, se);
                            }
                        }
                        pos->vx = move->w;
                        pos->vz = move->dstZ;
                        if (!(obj->cmdCHARADELFlags & 4)) {
                            pos->vy += obj->floorY;
                        }
                        parent = obj->parent;
                        if (parent) {
                            s = rsin(parent->flags);
                            c = rcos(parent->flags);
                            dz = obj->pos.vz - parent->valueC;
                            dx = obj->pos.vx - parent->value;
                            obj->localPos.vy = obj->pos.vy - parent->valueB;
                            obj->localPos.vz = (c * dz >> 12) + (s * dx >> 12);
                            obj->localPos.vx = (c * dx >> 12) - (s * dz >> 12);
                        } else {
                            obj->localPos = obj->pos;
                        }
                        switch (move->kind) {
                        case 0:
                        case 1:
                        case 2:
                        case 3:
                            if (obj->animeSet == -1) {
                                fldObjSetAnime(obj, 0, 1);
                            }
                            obj->dir = (move->kind * 2 + unkWork7->objTurnDirPtr->value) % 8;
                            break;
                        case 4:
                        case 5:
                            obj->cmdCHARADELFlags = 1;
                            break;
                        }
                        *move->status = 3;
                        move->used = 0;
                        obj->move = NULL;
                    }
                } else if (move->mode == 1) {
                    pos = &obj->pos;
                    if (move->kind == 2 && !move->bankLoaded && move->frames < 16) {
                        fldObjLoadBankTaskProcB(obj, 0, 0, 32, move->status);
                        move->bankLoaded = 1;
                    }
                    move->curX += move->stepX;
                    move->curY += move->stepY;
                    move->curZ += move->stepZ;
                    move->remain -= move->speed;
                    pos->vx = move->curX / 4096;
                    pos->vy = move->curY / 4096;
                    pos->vz = move->curZ / 4096;
                    parent = obj->parent;
                    obj->floorY = sysRequestClearProc(&pos->vx, 0, 0);
                    if (parent) {
                        s = rsin(parent->flags);
                        c = rcos(parent->flags);
                        dz = obj->pos.vz - parent->valueC;
                        dx = obj->pos.vx - parent->value;
                        obj->localPos.vy = obj->pos.vy - parent->valueB;
                        obj->localPos.vz = (c * dz >> 12) + (s * dx >> 12);
                        obj->localPos.vx = (c * dx >> 12) - (s * dz >> 12);
                    } else {
                        obj->localPos = obj->pos;
                    }
                    move->frames--;
                    if (move->remain <= 0) {
                        pos->vx = move->w;
                        pos->vy = move->count;
                        pos->vz = move->dstZ;
                        parent = obj->parent;
                        if (parent) {
                            s = rsin(parent->flags);
                            c = rcos(parent->flags);
                            dz = obj->pos.vz - parent->valueC;
                            dx = obj->pos.vx - parent->value;
                            obj->localPos.vy = obj->pos.vy - parent->valueB;
                            obj->localPos.vz = (c * dz >> 12) + (s * dx >> 12);
                            obj->localPos.vx = (c * dx >> 12) - (s * dz >> 12);
                        } else {
                            obj->localPos = obj->pos;
                        }
                        obj->floorY = sysRequestClearProc(&pos->vx, 0, 0);
                        if (move->kind == 1 || move->kind == 2) {
                            obj->cmdCHARADELFlags = 1;
                        }
                        *move->status = 3;
                        move->used = 0;
                        obj->move = NULL;
                    }
                }
            }
        moveDone:
            jump = obj->jump;
            if (jump) {
                pos = &obj->pos;
                t = jump->frame;
                if (jump->kind == 2 && !jump->bankLoaded && jump->frames - t < 17) {
                    fldObjLoadBankTaskProcB(obj, 0, 0, 32, jump->moveStatus);
                    jump->bankLoaded = 1;
                }
                dy = -((t * jump->velY - jump->gravity * (t * t)) >> 12);
                dist = -(t * jump->speed) >> 12;
                c = rcos(-jump->angle);
                s = rsin(-jump->angle);
                pos->vx = (dist * c >> 12) + jump->originX;
                pos->vy = dy + jump->originY;
                pos->vz = (dist * s >> 12) + jump->originZ;
                parent = obj->parent;
                obj->floorY = sysRequestClearProc(&pos->vx, 0, 0);
                if (parent) {
                    s = rsin(parent->flags);
                    c = rcos(parent->flags);
                    dz = obj->pos.vz - parent->valueC;
                    dx = obj->pos.vx - parent->value;
                    obj->localPos.vy = obj->pos.vy - parent->valueB;
                    obj->localPos.vz = (c * dz >> 12) + (s * dx >> 12);
                    obj->localPos.vx = (c * dx >> 12) - (s * dz >> 12);
                } else {
                    obj->localPos = obj->pos;
                }
                if (++jump->frame == jump->frames) {
                    if (jump->kind == 1 || jump->kind == 2) {
                        obj->cmdCHARADELFlags = 1;
                    }
                    if (!jump->land || !(obj->cmdCHARADELFlags & 4)) {
                        pos->vy += obj->floorY;
                        obj->floorY = sysRequestClearProc(&pos->vx, 0, 0);
                    }
                    parent = obj->parent;
                    if (parent) {
                        s = rsin(parent->flags);
                        c = rcos(parent->flags);
                        dz = obj->pos.vz - parent->valueC;
                        dx = obj->pos.vx - parent->value;
                        obj->localPos.vy = obj->pos.vy - parent->valueB;
                        obj->localPos.vz = (c * dz >> 12) + (s * dx >> 12);
                        obj->localPos.vx = (c * dx >> 12) - (s * dz >> 12);
                    } else {
                        obj->localPos = obj->pos;
                    }
                    *jump->moveStatus = 3;
                    jump->used = 0;
                    obj->jump = NULL;
                }
            }
            fade = obj->tintFade;
            if (fade) {
                spr = &fldCharaSprPool->obj[obj->objIndex];
                fade->tintR += fade->stepR;
                fade->count -= fade->rate;
                obj->tintR = spr->tintR = fade->tintR >> 12;
                fade->tintG += fade->stepG;
                obj->tintG = spr->tintG = fade->tintG >> 12;
                fade->tintB += fade->stepB;
                obj->tintB = spr->tintB = fade->tintB >> 12;
                fldObjShadows->rec[obj->shadowIndex].shade =
                    ((obj->tintR + obj->tintG + obj->tintB) / 3 * (128 - obj->floorY) * 32 >> 12) * 3510 >> 12;
                if (fade->count < 0) {
                    spr->tintR = obj->tintR = fade->dstR;
                    spr->tintG = obj->tintG = fade->dstG;
                    spr->tintB = obj->tintB = fade->dstB;
                    *fade->fadeStatus = 3;
                    fade->value = 0;
                    obj->tintFade = NULL;
                    if (fade->valueB == 1) {
                        obj->cmdCHARADELFlags = 1;
                    }
                }
            }
            cmd = obj->animeCmd;
            if (cmd) {
                spr = &fldCharaSprPool->obj[obj->objIndex];
                idx = obj->animEntryIndex;
                count = spr->sprAnimEntry[idx].frameCount;
                sub = NULL;
                if (obj->subSpr) {
                    sub = &fldCharaSprPool->obj[*obj->subSpr];
                }
                if (!cmd->repeat) {
                    if (spr->frameFunc == 2) {
                        spr->sprObjCreateState = 0;
                        if (sub) {
                            sub->sprObjCreateState = 0;
                        }
                        if (cmd->hold == -1) {
                            goto animeDone;
                        }
                        if (cmd->holdTimer < cmd->hold) {
                            cmd->holdTimer += 2;
                            goto animeDone;
                        }
                        spr->counter = 2;
                        spr->flags = (spr->flags & ~0x14) | 0x10;
                        spr->frameFunc = 0;
                        if (sub) {
                            sub->frameFunc = 0;
                            sub->flags = (sub->flags & ~0x14) | 0x10;
                        }
                    }
                    if (spr->frame >= count - 1) {
                        spr->flags = (spr->flags & ~0x14) | 4;
                        if (sub) {
                            sub->flags = (sub->flags & ~0x14) | 4;
                        }
                        *cmd->status = 3;
                        cmd->used = 0;
                        obj->animeCmd = NULL;
                    }
                } else {
                    if (!spr->sprObjCreateState && spr->frameFunc == 2) {
                        spr->frameFunc = 0;
                        spr->flags = (spr->flags & ~0x14) | 0x10;
                        if (sub) {
                            sub->frameFunc = 0;
                            sub->flags = (sub->flags & ~0x14) | 0x10;
                        }
                    }
                    if (spr->frame >= count - 1) {
                        if (cmd->repeat == ++cmd->count) {
                            *cmd->status = 3;
                            cmd->used = 0;
                            obj->animeCmd = NULL;
                        } else {
                            spr->sprAnimEntryIndex = -1;
                            sprObjSetAnim(obj->objIndex, idx, 0);
                            if (sub) {
                                sub->sprAnimEntryIndex = -1;
                                sprObjSetAnim(*obj->subSpr, idx, 0);
                            }
                        }
                    }
                }
            }
        animeDone:
            dbgEditorMoveCharaProcB(&cur->pos, cur->dir, 1, 1);
            dbgEditorMoveCharaProcC(&cur->pos, cur->dir, 1, 1);
        }
    drawChara:
        spr = &fldCharaSprPool->obj[cur->objIndex];
        if (!(cur->cmdCHARADELFlags & 2)) {
            spr->flags &= ~2;
            goto nextChara;
        }
        spr->flags |= 2;
        cam = evtQuakeGetCamera();
        x = cur->pos.vx;
        y = cur->pos.vy;
        z = cur->pos.vz;
        if (cur->parent) {
            vec.vy = cur->parent->flags;
            vec.vx = 0;
            vec.vz = 0;
            gteLoadRotMatrix(&vec, &m);
            local.vx = cur->localPos.vx;
            local.vy = cur->localPos.vy;
            local.vz = cur->localPos.vz;
            ApplyMatrixLV(&m, &local, &out);
            x = out.vx + cur->parent->value;
            y = out.vy + cur->parent->valueB;
            z = out.vz + cur->parent->valueC;
        }
        if (cam) {
            x += cam->t[0];
            y += cam->t[1];
            z += cam->t[2];
        }
        gteRtpsMapClip(x, y, z);
        gte_stsxy(sxy);
        gte_stszotz(&otz);
        otz = (cur->depthBias + otz) * 4 - 32;
        PushMatrix();
        if (cur->shadowSize) {
            vec = cur->localPos;
            vec.vy += cur->floorY;
            if (cam) {
                vec.vx += cam->t[0];
                vec.vy += cam->t[1];
                vec.vz += cam->t[2];
            }
            if (cur->floorY <= 128) {
                fldObjShadows->rec[cur->shadowIndex].shade =
                    ((cur->tintR + cur->tintG + cur->tintB) / 3 * (128 - cur->floorY) * 32 >> 12) * 3510 >> 12;
                fldObjShadowSetPos(cur->shadowIndex, &vec);
                fldObjShadowSetParam(cur->shadowIndex, work->spritesObjBuf[slot] + otz + 1, slot);
                v = otz / 4 + 260;
                if (v < 260) {
                    v = 260;
                }
                fldObjShadows->rec[cur->shadowIndex].valueC = v;
                fldObjShadowSetFlags(cur->shadowIndex, 0x80);
            } else {
                fldObjShadows->rec[cur->shadowIndex].valueC = 0;
                fldObjShadowSetFlags(cur->shadowIndex, 0x80);
                vec.vx = 0;
                vec.vy = 0;
                vec.vz = 0;
                fldObjShadowSetPos(cur->shadowIndex, &vec);
            }
        }
        if (fldLocation.sndEventSoundOn) {
            if (cur->hidden != 1) {
                if (fldLocation.field_23f0) {
                    spr->flags &= ~2;
                    if (cur->shadowSize) {
                        fldObjShadowClearFlags(cur->shadowIndex, 0x20);
                    }
                } else {
                    spr->flags |= 2;
                    if (cur->shadowSize) {
                        fldObjShadowSetFlags(cur->shadowIndex, 0x20);
                    }
                }
            }
            if (qstGetPictureHitType(cur->pictureId)) {
                spr->flags &= ~2;
                if (cur->shadowSize) {
                    fldObjShadowClearFlags(cur->shadowIndex, 0x20);
                }
            }
            if (qstGetPictureHitType(cur->pictureId) == 2 && !fldLocation.field_23f0) {
                worldZ = cur->pos.vz;
                worldX = cur->pos.vx;
                memset(vtx, 0, sizeof(vtx));
                z0 = worldZ - halfWidth;
                x0 = worldX - halfWidth;
                gteRtpsMapClip(x0 - margin, 0.0f, z0);
                gte_stsxy(quadXY[0]);
                gte_stszotz(&quadZ[0]);
                gte_stszotz(&quadZ[0]);
                x1 = worldX + halfWidth;
                gteRtpsMapClip(x1, 0.0f, z0 - margin);
                gte_stsxy(quadXY[1]);
                gte_stszotz(&quadZ[1]);
                gte_stszotz(&quadZ[1]);
                z1 = worldZ + halfWidth;
                gteRtpsMapClip(x1 + margin, 0.0f, z1);
                gte_stsxy(quadXY[2]);
                gte_stszotz(&quadZ[2]);
                gte_stszotz(&quadZ[2]);
                gteRtpsMapClip(x0, 0.0f, z1 + margin);
                gte_stsxy(quadXY[3]);
                gte_stszotz(&quadZ[3]);
                gte_stszotz(&quadZ[3]);
                vtx[0] = quadXY[0][0];
                vtx[1] = quadXY[0][1];
                vtx[3] = quadXY[3][0];
                vtx[4] = quadXY[3][1];
                vtx[6] = quadXY[1][0];
                vtx[7] = quadXY[1][1];
                vtx[9] = quadXY[2][0];
                vtx[10] = quadXY[2][1];
                drawCmdCreateSpriteScaled(spr->slot, (quadZ[0] + quadZ[1] + quadZ[2] + quadZ[3]) / 4 + 261, -1, vtx,
                                          64.0f, 64.0f, 0.0f, 128.0f);
            }
        }
        PopMatrix();
        spr->x = sxy[0];
        spr->y = sxy[1];
        spr->prio = otz;
        spr->scale = scale;
        if (cur->subSpr) {
            sub = &fldCharaSprPool->obj[*cur->subSpr];
            sub->x = sxy[0];
            sub->y = sxy[1];
            sel = cur->animEntryIndex % 2;
            switch (cur->pictureId) {
            case 4:
                mask = dbgEditorMoveCharaLoadBuf[sel];
                break;
            case 266:
                mask = dbgEditorMoveCharaLoadBuf[sel];
                break;
            case 15:
                mask = dbgEditorMoveCharaLoadBuf[sel + 2];
                break;
            case 268:
                mask = dbgEditorMoveCharaLoadBuf[sel + 2];
                break;
            case 20:
                mask = dbgEditorMoveCharaLoadBuf[sel + 4];
                break;
            case 262:
                mask = dbgEditorMoveCharaLoadBuf[sel + 4];
                break;
            case 26:
                mask = dbgEditorMoveCharaLoadBuf[sel + 6];
                break;
            case 263:
                mask = dbgEditorMoveCharaLoadBuf[sel + 6];
                break;
            case 30:
                mask = dbgEditorMoveCharaLoadBuf[sel + 8];
                break;
            }
            sub->scale = scale;
            sub->prio = otz - ((mask >> (cur->anime & 31)) & 1) * 4 + 4;
        }
        if (cur->shadowSize) {
            sprAnimEntry_t *entries = spr->sprAnimEntry;
            const sprAnimFrame_t *frames = (const sprAnimFrame_t *)((const u8 *)entries +
                entries[spr->sprAnimEntryIndex].frameOffset);
            v = (spr->anim[frames[spr->frame].tileIndex * 2] & 0x7FFF) + 256;
            if (v < 260) {
                v = 260;
            }
            fldObjShadows->rec[cur->shadowIndex].valueC = v + otz / 4;
        }
    nextChara:
        prev = cur;
        cur = cur->next;
    } while (cur != NULL);
finished:
    work->editorValueB = dirMod;
    sysGuProjMatrix = proj;
    mapLoadTexPagesNopC();
}
#else
INCLUDE_ASM(dbgEditorMoveCharaLoad);
#endif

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
