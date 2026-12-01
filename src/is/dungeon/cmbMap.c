#include "common.h"
#include "battle/btlOrder.h"
#include "dungeon/cmbMap.h"
#include "event/evtScript.h"
#include "gte/gteMatrix.h"
#include "lib/sceGum/sceGum.h"
#include "lib/sceGum/sceGumScale.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysMain.h"

INCLUDE_ASM(fldDrawEncounterBars);
INCLUDE_ASM(fldInitEncounterShards);
INCLUDE_ASM(fldPlayEncounterTransition);
INCLUDE_ASM(fldPlayEncounterTransitionArg0Arg0);
INCLUDE_ASM(fldPlayEncounterTransitionArg1Arg0);
INCLUDE_ASM(fldDrawEncounterTransition);
INCLUDE_ASM(evtAtexUpdateGet);
INCLUDE_ASM(fldDngEfctDraw);

#ifdef NON_MATCHING
/* 130 of 135 words differ: retest */
void fldTexAnimStep(void)
{
    u8 *d;
    u8 *c;
    u8 *b;
    u8 *e;
    char *list;
    fldTexAnim_t *anim;
    u8 *frames;
    s32 id;
    s32 v;
    s16 timing;

    if (fldTexAnimLists[fldLastMapId][0] < 0 || fldLastMapId != fldLocation.map) {
        return;
    }
    d = fldTexAnimStepBufD;
    c = fldTexAnimStepBufC;
    b = fldTexAnimStepBufB;
    e = fldTexAnimStepBufE;
    list = fldTexAnimLists[fldLastMapId];
    for (; d != &fldTexAnimStepBufD[10]; d++, list++, c++, b++, e++) {
        id = *list;
        if (id < 0) {
            return;
        }
        anim = &fldTexAnimTable[id];
        frames = NULL;
        if (anim->mode & 0x20) {
            timing = anim->timing;
            v = (s8)(((timing >> 8) & 0x7F) + *d);
            *d = v;
            if (anim->count < v) {
                *d = v - anim->count;
            }
            if (timing < 0) {
                frames = fldTexAnimStepBuf[(u8)timing];
            } else if ((s8)(*e)++ == (u8)timing) {
                goto next;
            } else {
                continue;
            }
        } else if (anim->mode & 0x40) {
            *c = 0;
            v = (s8)(*d + (u8)anim->timing);
            *d = v;
            if (anim->count < v) {
                *d = v - anim->count;
            }
            continue;
        } else if (anim->timing & 0x8000) {
            frames = fldTexAnimStepBuf[anim->timing & 0x7FFF];
        } else if ((s8)(*e)++ == anim->timing) {
        next:
            *e = 0;
            v = *c + 1;
            *c = (v >= (anim->w + 1) * (anim->h + 1)) ? 0 : v;
            continue;
        } else {
            continue;
        }
        if ((s8)(*e)++ == frames[0]) {
            *e = 0;
            *b = *b + 1;
            if (frames[*b] == 0xFF) {
                *b = 1;
            }
            *c = frames[*b];
        }
    }
}
#else
INCLUDE_ASM(fldTexAnimStep);
#endif

INCLUDE_ASM(fldInitProjectionSteps);
INCLUDE_ASM(cmbDrawMapUpdate);
INCLUDE_ASM(cmbSetProjection);
INCLUDE_ASM(func_0898DED8);
INCLUDE_ASM(fldFadeInsideSet);
INCLUDE_ASM(fldFadeOutsideSet);
INCLUDE_ASM(fldFadeInsideWait);

void fldFadeInsideWaitNop(void)
{
}

void fldDngEfctStartPreNop(void)
{
}

INCLUDE_ASM(fldDngEfctStart);
INCLUDE_ASM(fldTexAnimInit);
INCLUDE_ASM(fldTexAnimApply);
INCLUDE_ASM(fldUpdateWarpFade);
INCLUDE_ASM(fldDngEfctInit);
INCLUDE_ASM(cmbResetRoom);

void cmbResetRoomNop(void)
{
}

void cmbPlayWarpFadePreNop(void)
{
}

INCLUDE_ASM(cmbPlayWarpFade);

void cmbPlayWarpFadeNop(void)
{
}

void cmbWarpSelectUpdatePreNop(menuWin_t *menuWin)
{
}

INCLUDE_ASM(cmbWarpSelectUpdate);

void cmbSelectDrawPrompt(void)
{
    evtSelectDrawPrompt();
}

INCLUDE_ASM(cmbDrawMapSet);
INCLUDE_ASM(cmbSelectDrawPromptProc);

void cmbRegenPartySp(void)
{
    sysGameRec_t *m;

    for (m = sysGameWork.member; m != &sysGameWork.member[6]; m++) {
        if ((m->flags & 0x11) == 0x11 && m->sp < m->spMax) {
            m->sp++;
        }
    }
}

INCLUDE_ASM(cmbDamageParty);
INCLUDE_ASM(cmbDrainPartySp);
INCLUDE_ASM(cmbInflictPoison);
INCLUDE_ASM(cmbUpdatePoison);
INCLUDE_ASM(cmbRunMemberScript);

#ifdef NON_MATCHING
/* 35 of 100 words differ: retest */
void cmbUpdateMemberTimers(s32 a1)
{
    u32 *count = sysGameWork.count;
    s32 *flag = cmbUpdateMemberTimersBufB;
    s32 *limit = cmbUpdateMemberTimersBuf;
    s32 *id = cmbRunMemberScriptBuf;
    s32 i;
    s32 j;
    s32 t;

    for (i = 0; i != 6; i++, flag++, count++, limit++, id++) {
        if (!(sysGameWork.flags[*flag / 32] & (1 << (*flag & 31)))) {
            continue;
        }
        for (j = 0; j != 6; j++) {
            if (sysGameWork.member[j].id == *id) {
                break;
            }
        }
        if (j == 6 || (sysGameWork.member[j].flags & 0x11) != 0x11) {
            continue;
        }
        t = *count + a1;
        *count = t;
        if (t >= *limit) {
            cmbRunMemberScript(i);
            *count = 0;
            sysGameWork.flags[*flag / 32] &= ~(1 << (*flag & 31));
        }
    }
}
#else
INCLUDE_ASM(cmbUpdateMemberTimers);
#endif

#ifdef NON_MATCHING
/* 5 of 34 words differ: loop matches; lbu vs lb at +8 is a header gap (s8 member); tail if/else block order: found-first form 8 off, !found-first 6 off (branch senses swapped) */
void cmbRefreshAilmentSpr(void)
{
    sysGameRec_t *member;
    s32 found = 0;

    for (member = sysGameWork.member; member != &sysGameWork.member[6]; member++) {
        if ((member->flags & 0x11) == 0x11 && member->cmdMaskTableIndex == 3) {
            found = 1;
        }
    }
    if (!found) {
        if (cmbAilmentSprAnim.active) {
            cmbFreeAilmentSpr();
        }
    } else if (!cmbAilmentSprAnim.active) {
        cmbStartAilmentSpr();
    }
}
#else
INCLUDE_ASM(cmbRefreshAilmentSpr);
#endif

INCLUDE_ASM(fldEndEncAvoid);
INCLUDE_ASM(fldEndEncRate);
INCLUDE_ASM(cmbGetMemberTimerLeft);
INCLUDE_ASM(cmbRunWarpSelect);
INCLUDE_ASM(fldObjCalcMatrix);
INCLUDE_ASM(cmbSetRoomName);
INCLUDE_ASM(fldInitMes);
INCLUDE_ASM(cmbInitScript);
INCLUDE_ASM(cmbSaveMesArg);
INCLUDE_ASM(cmbLoadScript);
INCLUDE_ASM(cmbSetScript);
INCLUDE_ASM(cmbWaitFade);
INCLUDE_ASM(cmbWaitScript);
INCLUDE_ASM(cmbUpdateMes);
INCLUDE_ASM(cmbUpdateScript);
INCLUDE_ASM(cmbStartScriptProc);
INCLUDE_ASM(cmbStartScript);
INCLUDE_ASM(cmbTurnCamera);
INCLUDE_ASM(cmbMoveCenter);
INCLUDE_ASM(cmbFocusChara);
INCLUDE_ASM(cmbRequestMmap);
INCLUDE_ASM(cmbSetView);
INCLUDE_ASM(cmbSetFree);

void cmbClearFree(void)
{
}

INCLUDE_ASM(cmbPlaySe);

void cmbPlayEventSound(s32 id)
{
    sndPlayEventSound(id);
}

void cmbFadeSound(s32 a1, s32 a2, s32 a3)
{
}

void cmbFadeOutSound(s32 a1, s32 a2)
{
}

INCLUDE_ASM(cmbStopSound);
INCLUDE_ASM(cmbStopSoundResult3);
INCLUDE_ASM(cmbStartFree);
INCLUDE_ASM(cmbStopFree);

void cmbRequestEvent(void)
{
    cmbEventReq = 1;
}

INCLUDE_ASM(cmbStartZoom);

void cmbClearZoom(void)
{
    cmbZoom = 0;
    cmbZoomFrames = 0;
    cmbZoomStatus = 0;
}

#ifdef NON_MATCHING
/* 20 of 67 words differ: 6 float literal relocs (lit_F* vs .rodata.cst4) and 4096 - cmbZoom gives li/subu, retail negu/addiu (tried -cmbZoom + 4096) */
void cmbUpdateZoom(void)
{
    ScePspFVector3 scale;

    if (cmbZoomStatus == NULL)
        return;
    sceGumMatrixMode(GU_PROJECTION);
    sceGumPushMatrix();
    sceGumLoadIdentity();
    scale.z = (f32)(-cmbZoom + 4096) * 0.00024414062f;
    scale.x = scale.z;
    scale.y = scale.z;
    sceGumPerspective(sysGuGetFovDeg() * 3.1415927f / 180.0f, 1.7647059f, 1.0f, 1000000.0f);
    sceGumScale(&scale);
    sceGumStoreMatrix(&sysGuProjMatrix);
    sceGumPopMatrix();
    sceGumMatrixMode(GU_MODEL);
    sceGumLoadIdentity();
    if (--cmbZoomFrames <= 0) {
        *cmbZoomStatus = 3;
        cmbZoomStatus = NULL;
    }
}
#else
INCLUDE_ASM(cmbUpdateZoom);
#endif

s32 cmbGetZoom(void)
{
    s32 result;

    result = 0;
    if (cmbZoomStatus)
        return cmbZoom;
    return result;
}

INCLUDE_ASM(cmbRequestBattle);
INCLUDE_ASM(cmbLoadScriptCb);

s32 cmbGetScriptSpecial(void)
{
    return cmbScriptSpecial;
}

INCLUDE_ASM(cmbSetMapBit);

void cmbSetMapBitNop(s32 a1, s32 a2)
{
}

INCLUDE_ASM(cmbSetMapBitRect);
INCLUDE_ASM(cmbSetMapCellBits);

s32 cmbGetExitReturn(void)
{
    return cmbExitReturn;
}

void cmbSetExitReturn(s32 value)
{
    cmbExitReturn = value;
}

s32 cmbGetExitEvent(void)
{
    return cmbExitEvent;
}

void cmbClearExitEvent(void)
{
    cmbExitEvent = 0;
    cmbExitTarget = 0;
}

s32 cmbGetExitTarget(void)
{
    return cmbExitTarget;
}

INCLUDE_ASM(cmbRunObjChain);
INCLUDE_ASM(cmbStopObjChain);
INCLUDE_ASM(cmbPlayAmbientSe);
INCLUDE_ASM(cmbCheckMapHit);
INCLUDE_ASM(cmbMovePlayerHit);
INCLUDE_ASM(cmbRunExit);
INCLUDE_ASM(cmbRunExitEntry);
INCLUDE_ASM(cmbCheckWallExit);
INCLUDE_ASM(cmbCheckFloorEvent);
INCLUDE_ASM(cmbCheckFrontEvent);

s32 cmbGetMapFileFlag(void)
{
    return cmbMapFileFlag;
}

INCLUDE_ASM(cmbLoadMapFiles);

void cmbLoadMapFilesNop(void)
{
}

s32 cmbLoadMapFilesRet0(void)
{
    return 0;
}

INCLUDE_ASM(cmbLoadFloorFiles);
INCLUDE_ASM(cmbLoadMapDataCb);

s32 cmbGetEffectTex(void)
{
    return cmbEffectTex;
}

void func_08996C44(void)
{
    cmbEffectTex = 0;
}

INCLUDE_ASM(cmbFreeEffectTex);
INCLUDE_ASM(cmbLoadMapTexCb);

s32 cmbLoadMapTexCbRet0(void)
{
    return 0;
}

INCLUDE_ASM(cmbLoadMapEntry);
INCLUDE_ASM(cmbLoadFloorDataCb);
INCLUDE_ASM(func_08997054);
INCLUDE_ASM(cmbTurnCurrentChara);
INCLUDE_ASM(cmbGetPlayerScreenPos);
INCLUDE_ASM(cmbGetPlayerCell);
INCLUDE_ASM(cmbGetPlayerPos);
INCLUDE_ASM(cmbDrawSprites);
INCLUDE_ASM(cmbCreateAilmentSpr);
INCLUDE_ASM(cmbUpdateBankLoad);
INCLUDE_ASM(cmbCellToPos);
INCLUDE_ASM(cmbGetCharaPos);

s32 cmbGetEventStatus(s32 index)
{
    return cmbEventStatus[index];
}

INCLUDE_ASM(cmbSetCharaEventScript);
INCLUDE_ASM(cmbLoadBankCb);
INCLUDE_ASM(cmbLoadBankExCb);
INCLUDE_ASM(cmbStartSpinEffect);
INCLUDE_ASM(cmbStartAilmentSpr);
INCLUDE_ASM(cmbFreeAilmentSpr);
INCLUDE_ASM(cmbCreateMapEffect);
INCLUDE_ASM(cmbDrawCharas);
INCLUDE_ASM(cmbStartFallEffect);
INCLUDE_ASM(cmbStartTrapEffect);
INCLUDE_ASM(cmbCreatePoisonSpr);

#ifdef NON_MATCHING
/* 5 of 13 words differ: gap closed (cmbPoisonSprAnim); 5 reg-only (v0/v1 swap); try after proto fix cmbCreatePoisonSpr void */
void cmbStartPoisonSpr(void)
{
    cmbSprAnim_t *anim;

    cmbCreatePoisonSpr();
    anim = &cmbPoisonSprAnim;
    anim->offset = 0;
    anim->state = 1;
    anim->active = 1;
}
#else
INCLUDE_ASM(cmbStartPoisonSpr);
#endif

INCLUDE_ASM(cmbSetPlayerAnim);
INCLUDE_ASM(cmbClearCharas);
INCLUDE_ASM(cmbInitPlayerSpr);

#ifdef NON_MATCHING
/* 2 of 54 words differ: only the loop end symbol differs: &cmbMapCharaSlots[64] is named cmbBanks in retail (next global), code identical */
void cmbFreeMapCharas(void)
{
    cmbMapCharaSlot_t *slot;
    cmbChara_t *chara;
    u16 rec;

    for (slot = cmbMapCharaSlots; slot != &cmbMapCharaSlots[64]; slot++) {
        rec = slot->rec;
        if (rec != 0x3FFF) {
            if (rec & 0x8000) {
                slot->rec = rec & 0x7FFF;
            } else {
                chara = &cmbCharas[rec];
                if (chara->sprite != -1) {
                    sprObjFree(chara->sprite);
                    chara->sprite = -1;
                    fldObjShadowReset(chara->shadow);
                }
                slot->rec = 0x3FFF;
                slot->id = -1;
                slot->bank = -1;
                slot->anim = -1;
            }
        }
    }
}
#else
INCLUDE_ASM(cmbFreeMapCharas);
#endif

INCLUDE_ASM(cmbResetPlayerSpr);
INCLUDE_ASM(cmbDrawPlayerMark);
INCLUDE_ASM(cmbUpdatePlayerSpr);
INCLUDE_ASM(cmbUpdateSprites);
INCLUDE_ASM(cmbLoadMapBanks);
INCLUDE_ASM(cmbLoadBank);
INCLUDE_ASM(cmbSetChara);
INCLUDE_ASM(cmbGetChara);
INCLUDE_ASM(cmbMoveChara);
INCLUDE_ASM(cmbSetCharaPal);
INCLUDE_ASM(cmbDeleteChara);
INCLUDE_ASM(cmbPurgeBank);
INCLUDE_ASM(cmbSetCharaBank);
INCLUDE_ASM(cmbWaitChara);
INCLUDE_ASM(cmbStopCharaAnime);
INCLUDE_ASM(cmbSetCharaPanime);
INCLUDE_ASM(cmbTurnChara);
INCLUDE_ASM(cmbSetCharaFace);
INCLUDE_ASM(cmbSetCharaAnime);
INCLUDE_ASM(cmbTurnCharaToChara);
INCLUDE_ASM(cmbTurnCharaToPlayer);
INCLUDE_ASM(cmbFreePlayerChara);
INCLUDE_ASM(cmbCreateChara);
INCLUDE_ASM(cmbSetMapChara);
INCLUDE_ASM(cmbUpdateMapChara);
INCLUDE_ASM(cmbAddPrim);
INCLUDE_ASM(cmbDrawObjPolyFT4);
INCLUDE_ASM(cmbDrawObjPolyFT3);
INCLUDE_ASM(cmbDrawRotPolyF4);
INCLUDE_ASM(cmbDrawRotPolyF3);
INCLUDE_ASM(cmbDrawRotPolyFT4);
INCLUDE_ASM(cmbDrawRotPolyFT3);
INCLUDE_ASM(cmbDrawPolyF4);
INCLUDE_ASM(cmbDrawPolyF3);
INCLUDE_ASM(cmbDrawMovePolyFT4);
INCLUDE_ASM(cmbDrawMovePolyFT3);
INCLUDE_ASM(cmbDrawMovePolyF4);
INCLUDE_ASM(cmbDrawMovePolyF3);

#ifdef NON_MATCHING
/* 55 of 71 words differ: header gaps: fldMapObj_t rot at 0x30 is SVECTOR (retail lh rotY, ours lhu, load order follows), matrix at 0x10 is MATRIX; gte_ldv0 proto takes SVECTOR* */
u16 *cmbTransformObjVertex(SVECTOR *a1, u16 a2, fldMapObj_t *a3)
{
    SVECTOR v;
    s16 rotY;
    u16 *out;

    v.vx = a1[a2].vx;
    v.vy = a1[a2].vy;
    v.vz = a1[a2].vz;
    rotY = a3->rotY;
    out = a3->frames;
    if (rotY != 0) {
        gte_SetRotMatrix(&a3->matrix);
        gte_SetTransMatrix(&a3->matrix);
        gte_ldv0(&v);
        gte_rt();
        gte_stsv(&v);
    } else {
        v.vx = a3->transX + v.vx;
        v.vy = a3->transY + v.vy;
        v.vz = a3->transZ + v.vz;
    }
    out += a2 * 3;
    out[0] = v.vx;
    out[1] = v.vy;
    out[2] = v.vz;
    return out;
}
#else
INCLUDE_ASM(cmbTransformObjVertex);
#endif

#ifdef NON_MATCHING
/* 43 of 49 words differ: 43 words; retail entry is bgtz with s-reg saves s0-s4, not a blez skip; loop shape differs */
void cmbTransformPolyFT4(u16 *prims, s32 verts, s32 count, void *obj)
{
    u16 *v7 = prims;
    s32 v8;
    u16 i;
    u16 v10;

    if (count > 0) {
        v8 = 0;
        for (i = prims[11];; i = v7[11]) {
            cmbTransformObjVertex((SVECTOR *)verts, i, (fldMapObj_t *)obj);
            cmbTransformObjVertex((SVECTOR *)verts, v7[12], (fldMapObj_t *)obj);
            cmbTransformObjVertex((SVECTOR *)verts, v7[13], (fldMapObj_t *)obj);
            v10 = v7[14];
            ++v8;
            v7 += 16;
            cmbTransformObjVertex((SVECTOR *)verts, v10, (fldMapObj_t *)obj);
            if (count == v8)
                break;
        }
    }
}
#else
INCLUDE_ASM(cmbTransformPolyFT4);
#endif

void cmbTransformPolyFT3(u16 *prims, s32 verts, s32 count, void *obj)
{
    s32 i;

    for (i = 0; i < count; i++, prims += 12) {
        cmbTransformObjVertex(verts, prims[9], obj);
        cmbTransformObjVertex(verts, prims[10], obj);
        cmbTransformObjVertex(verts, prims[11], obj);
    }
}

#ifdef NON_MATCHING
/* 43 of 49 words differ: 45 words, target 49: retail saves s3-s5 (count kept in s5) and loads prims[5] before the count test (lhu at +0x30); the do-while form made it 48 off */
void cmbTransformPolyF4(u16 *prims, s32 verts, s32 count, void *obj)
{
    u16 *v7;
    s32 v8;
    u16 i;
    u16 v10;

    v7 = prims;
    if (count > 0) {
        v8 = 0;
        for (i = prims[5]; ; i = v7[5]) {
            cmbTransformObjVertex((SVECTOR *)verts, i, (fldMapObj_t *)obj);
            cmbTransformObjVertex((SVECTOR *)verts, v7[6], (fldMapObj_t *)obj);
            cmbTransformObjVertex((SVECTOR *)verts, v7[7], (fldMapObj_t *)obj);
            v10 = v7[8];
            ++v8;
            v7 += 10;
            cmbTransformObjVertex((SVECTOR *)verts, v10, (fldMapObj_t *)obj);
            if (count == v8)
                break;
        }
    }
}
#else
INCLUDE_ASM(cmbTransformPolyF4);
#endif

void cmbTransformPolyF3(u16 *prims, s32 verts, s32 count, void *obj)
{
    s32 i;

    for (i = 0; i < count; i++, prims += 8) {
        cmbTransformObjVertex((SVECTOR *)verts, prims[5], (fldMapObj_t *)obj);
        cmbTransformObjVertex((SVECTOR *)verts, prims[6], (fldMapObj_t *)obj);
        cmbTransformObjVertex((SVECTOR *)verts, prims[7], (fldMapObj_t *)obj);
    }
}

INCLUDE_ASM(cmbDrawMatPolyFT4);
INCLUDE_ASM(cmbDrawMatPolyFT3);
INCLUDE_ASM(cmbReloadMap);
INCLUDE_ASM(cmbCreateSprObj);
INCLUDE_ASM(cmbDrawSprObj);
INCLUDE_ASM(cmbDrawSprObjFrame);
INCLUDE_ASM(cmbDrawSprObjFrameDraw);
INCLUDE_ASM(cmbDrawSprObjs);
