#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "dungeon/cmbMap.h"
#include "event/evtScript.h"
#include "field/fldAutoMap.h"
#include "field/fldChara.h"
#include "field/fldGroup.h"
#include "field/fldMain.h"
#include "gte/gteMatrix.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "lib/sceGu/sceGuSetCallback2.h"
#include "lib/sceGum/sceGum.h"
#include "lib/sceGum/sceGumScale.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysBoot.h"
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

void fldInitProjectionSteps(void)
{
    cmbProjectionStep[0] = rand() % 4 + 4;
    cmbProjectionStep[1] = rand() % 4 + 4;
    cmbProjectionStep[2] = rand() % 4 + 4;
    fldInitProjectionStepsValueB = -(rand() % 8) - 8;
}

#ifdef NON_MATCHING
/* 156 of 207 words differ: compiles against current headers; 156 words differ, not tuned */
s32 cmbDrawMapUpdate(fldObjCalcMatrixWork_t *p0)
{
    s32 result;

    cmbProjectionPos[2] += cmbProjectionStep[2];
    cmbProjectionPos[1] += cmbProjectionStep[1];
    cmbProjectionPos[0] += cmbProjectionStep[0];
    if (cmbProjectionPos[0] >= 4225) {
        cmbProjectionStep[0] = -(rand() % 4) - 4;
        cmbProjectionPos[0] = 4224;
    } else if (cmbProjectionPos[0] < 4096) {
        cmbProjectionStep[0] = rand() % 4 + 4;
        cmbProjectionPos[0] = 4096;
    }
    if (cmbProjectionPos[1] >= 4225) {
        cmbProjectionStep[1] = -(rand() % 4) - 4;
        cmbProjectionPos[1] = 4224;
    } else if (cmbProjectionPos[1] < 4096) {
        cmbProjectionStep[1] = rand() % 4 + 4;
        cmbProjectionPos[1] = 4096;
    }
    if (cmbProjectionPos[2] >= 4225) {
        cmbProjectionStep[2] = -(rand() % 4) - 4;
        cmbProjectionPos[2] = 4224;
    } else if (cmbProjectionPos[2] < 4096) {
        cmbProjectionStep[2] = rand() % 4 + 4;
        cmbProjectionPos[2] = 4096;
    }
    p0->projectionPos = cmbProjectionPos[0];
    p0->scaleY = cmbProjectionPos[1];
    p0->scaleZ = cmbProjectionPos[2];
    p0->mapValue = cmbProjectionPos[3];
    cmbSelectDrawPromptProc((SVECTOR *)&p0->rotate, (VECTOR *)&p0->projectionPos, p0);
    D_08E93E08[2] += fldInitProjectionStepsValueB;
    D_08E93E08[1] = D_08E93E08[2];
    if (D_08E93E08[2] < 1024) {
        fldInitProjectionStepsValueB = rand() % 8 + 8;
        D_08E93E08[1] = 1024;
        D_08E93E08[2] = 1024;
    }
    result = D_08E93E08[1] < 2049;
    if (D_08E93E08[1] >= 2049) {
        fldInitProjectionStepsValueB = -(rand() % 8) - 8;
        result = 2048;
        D_08E93E08[1] = 2048;
        D_08E93E08[2] = 2048;
    }
    return result;
}
#else
INCLUDE_ASM(cmbDrawMapUpdate);
#endif

#ifdef NON_MATCHING
/* 6 of 52 words differ: nonmatch 6: only float literal reloc symbol names differ (lit_F* vs .rodata.cst4); code identical */
void cmbSetProjection(void)
{
    ScePspFVector3 scale;

    sceGumMatrixMode(GU_PROJECTION);
    sceGumPushMatrix();
    sceGumLoadIdentity();
    scale.x = cmbProjectionPos[0] * 0.00024414062f;
    scale.y = cmbProjectionPos[1] * 0.00024414062f;
    scale.z = cmbProjectionPos[2] * 0.00024414062f;
    sceGumPerspective(sysGuGetFovDeg() * 3.1415927f / 180.0f, 1.7647059f, 1.0f, 1000000.0f);
    sceGumScale(&scale);
    sceGumStoreMatrix(&sysGuProjMatrix);
    sceGumPopMatrix();
    sceGumMatrixMode(GU_MODEL);
    sceGumLoadIdentity();
}
#else
INCLUDE_ASM(cmbSetProjection);
#endif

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

#ifdef NON_MATCHING
/* 10 of 11 words differ: ValueB[1] likely separate global dword_8E9A14C (hdr placeholder); lui/addiu base differs */
void cmbResetRoom(void)
{
    cmbResetRoomValueB[1] = 4;
    cmbRoomIndex = 255;
    cmbTextWork = NULL;
    cmbResetRoomValueB[0] = 4;
}
#else
INCLUDE_ASM(cmbResetRoom);
#endif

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

void cmbUpdatePoison(void)
{
    sysGameRec_t *p;
    s32 poisoned = 0;
    s32 hp;

    for (p = sysGameWork.member; p != &sysGameWork.member[6]; p++) {
        if ((p->flags & 0x11) != 0x11) {
            continue;
        }
        if (p->cmdMaskTableIndex != 7) {
            continue;
        }
        hp = p->hp - p->hpMax / 16;
        poisoned = 1;
        if (hp <= 0) {
            p->hp = 1;
        } else {
            p->hp = hp;
        }
    }
    if (poisoned) {
        cmbStartPoisonSpr();
        sndPlaySe(0, 264);
    }
}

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

#ifdef NON_MATCHING
/* 27 of 65 words differ: retest */
void fldObjCalcMatrix(fldObjCalcMatrixWork_t *a1, fldObjCalcMatrixWork_t *a2, VECTOR *a3, SVECTOR *a4)
{
    MATRIX m;
    s32 x;
    s32 y;
    s32 z;

    fldSetPrimPtrRetDProc(a2, a1);
    x = a3->vx;
    y = a3->vy;
    z = a3->vz;
    a1->scale.vz = 4096;
    a1->trans = x;
    a1->mapValueE = y;
    a1->playerCoord = z;
    a1->coord.t[0] = x;
    a1->coord.t[1] = y;
    a1->coord.t[2] = z;
    a1->scale.vx = 4096;
    a1->scale.vy = 4096;
    a1->rot.vy = a4->vy;
    a1->rot.vx = a4->vx;
    a1->rot.vz = a4->vz;
    m.t[0] = x;
    m.t[1] = y;
    m.t[2] = z;
    gteLoadRotMatrix(&a1->rot, &m);
    if (&a1->scale != NULL) {
        ScaleMatrix(&m, &a1->scale);
    }
    a1->coord = m;
    a1->flg = 0;
}
#else
INCLUDE_ASM(fldObjCalcMatrix);
#endif

INCLUDE_ASM(cmbSetRoomName);

void fldInitMes(fldInitMesWork_t *a1)
{
    evtMesInit(fldGetMapWork()->mem, 0x15000, 0x130, 496);
    evtMesWinInit(a1->mem, a1->size, 2);
}

void cmbInitScript(void *ctx)
{
    cmbScriptCtx = ctx;
    cmbScriptFirstRun = 1;
    cmbScriptId = -1;
    cmbScriptRegMask = 0;
    cmbScriptState = 0;
    cmbSlideResume[0] = 0;
    cmbRunMemberScriptFlagB[0] = 0;
    cmbScriptSpecial = 0;
    cmbMesArgSaved = 0;
}

INCLUDE_ASM(cmbSaveMesArg);

#ifdef NON_MATCHING
/* 125 of 129 words differ: target tests mode==0 before id==cmbScriptId and keeps state stores in a different order; switch of mode/id branch shapes not matched (1 check) */
void cmbLoadScript(void *buf, s32 id, u8 mode, s32 startMode)
{
    u32 *pack;
    void *data;
    s32 unused;
    u32 size;

    if (id == 0xFFFFFFF) {
        id = 14;
    }
    cmbPlayerBusy[0] = 1;
    cmbScriptMode = startMode;
    fldLocation.cmbScriptBuf = buf;
    cmbScriptRegMask = 0;
    cmbScriptSpecial = 0;
    if (!cmbMesArgSaved && cmbLoadScriptProc(id, buf)) {
        cmbScriptState = 3;
        return;
    }
    if (id == 74) {
        sysRequestClear();
        cmbScriptSpecial = 1;
    }
    if (mode == 0) {
        if (id == cmbScriptId) {
            cmbScriptState = 3;
            return;
        }
        cmbScriptId = id;
        cmbScriptState = 1;
        if (id == 74) {
            cmbScriptState = 3;
            size = 12208;
            fileLoadByIdWait(0x2712, &pack, &unused, 0, 12208);
            packGetEntry(pack, 0, &data, &size);
            memcpy(fldLocation.cmbScriptBuf, data, size);
            fileFreeBuf(pack);
            return;
        }
        fileBnpStartLoadAlloc(5001, &cmbScriptFileTable[id], 1, cmbLoadScriptCb);
        return;
    }
    if (mode == 1 && id != cmbScriptId) {
        cmbScriptId = id;
        cmbScriptState = 2;
        if (id == 74) {
            cmbScriptState = 0;
            size = 12208;
            fileLoadByIdWait(0x2712, &pack, &unused, 0, 12208);
            packGetEntry(pack, 0, &data, &size);
            memcpy(fldLocation.cmbScriptBuf, data, size);
            fileFreeBuf(pack);
            return;
        }
        fileBnpStartLoadAlloc(5001, &cmbScriptFileTable[id], 1, cmbLoadScriptCb);
    }
}
#else
INCLUDE_ASM(cmbLoadScript);
#endif

INCLUDE_ASM(cmbSetScript);

s32 cmbWaitFade(void)
{
    s32 i;
    s32 result;

    i = 60;
    while (i != 0) {
        sysWaitFrame(0);
        i--;
        if (!fldGetDebugWarpFlag()) {
            break;
        }
    }
    menuPlaceNameSetMode(4);
    i = 0;
    result = 0;
    while (i != 60) {
        i++;
        sysWaitFrame(0);
        result = fldGetDebugWarpFlag();
        if (!result) {
            break;
        }
    }
    return result;
}

INCLUDE_ASM(cmbWaitScript);

void cmbUpdateMes(void)
{
    evtMesUpdateTexts();
    evtMesWinUpdate(0);
}

#ifdef NON_MATCHING
/* 141 of 154 words differ: no gap now (cmbScriptBuf, evtMesArg are fldLocation members; fldFadeActive struct ok); 147 vs 154 words, state dispatch layout differs, not tuned */
void cmbUpdateScript(s32 a1)
{
    if (cmbScriptState) {
        if (cmbScriptState == 2) {
            fileBnpUpdateLoad();
            if (!fileGetBnpBusy())
                cmbScriptState = 0;
        } else if (cmbScriptState >= 3) {
            if (cmbScriptState == 3) {
                if (!fldPlayerTurnReq[0]) {
                    cmbMoveActive[0] = 0;
                    cmbBankLoadActive[0] = 0;
                    fldFadeActive.valueB = 0;
                    fldFadeActive.value = 0;
                    cmbTurnActive[0] = 0;
                    cmbUpdateScriptUnread = 0;
                    fldFadeActive.active = 0;
                    cmbFreeAilmentSpr();
                    cmbStartScript(fldLocation.cmbScriptBuf, cmbScriptMode);
                }
            } else if (cmbScriptState == 4) {
                if (cmbBankLoadActive[0])
                    cmbUpdateBankLoad();
                scrRunThreads();
                evtPicUpdateLoad();
                evtPicDraw(a1);
                evtSelectUpdate();
                if (cmbScriptSpecial) {
                    sysRunRequest();
                    fldRequestShopProc();
                }
                if (cmbScriptProcStatus[0] == 3) {
                    cmbScriptSpecial = 0;
                    cmbScriptState = 0;
                    cmbFreePlayerChara();
                    fldPlayerTurnStep = 85;
                    if (cmbMesArgSaved) {
                        cmbMesArgSaved = 0;
                        fldLocation.evtMesArg = cmbMesArgSave;
                    }
                    if (cmbScriptMode == 1) {
                        fldSetupFloorFlagB = 1;
                    } else if (cmbScriptMode == 2) {
                        cmbRunObjChain(&cmbSavedObj);
                        fldSetupFloorFlagB = 1;
                    }
                    if (fldLoadMapValueE && !cmbRunMemberScriptFlagB[0]) {
                        cmbSlideResume[0] = 1;
                        cmbSlideDirSaved = scrWork->vars[0];
                    }
                }
            }
        } else if (cmbScriptState == 1) {
            fileBnpUpdateLoad();
            if (!fileGetBnpBusy())
                cmbScriptState = 3;
        }
    }
}
#else
INCLUDE_ASM(cmbUpdateScript);
#endif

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

void cmbStopSoundResult3(s32 a1, u8 *a2)
{
    *a2 = 3;
}

INCLUDE_ASM(cmbStartFree);

void cmbStopFree(void)
{
    cmbPlayerBusy[0] = 1;
    cmbPlayerSprPos.cmbPlayerIdleCount = 0;
}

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

#ifdef NON_MATCHING
/* 18 of 158 words differ: (fldMapBits + i)[row*stride] shape fixes addr order; last block width/result reg, 18 words */
s32 cmbSetMapCellBits(s16 *pos)
{
    cmbGetMapWork_t *work;
    s32 x;
    s32 y;
    s32 cx;
    s32 cy;
    u16 *cells;
    u16 *row;
    s32 result;

    x = pos[0] / 2;
    y = pos[1] / 2;
    work = cmbGetMapWork();
    cx = x * 2;
    cy = y * 2;
    cells = work->cellBits;
    if (cells[cx + cy * work->width] != 0x8000) {
        (fldMapBits + cx / 8)[cy * fldMapBitsStride[0]] |= cmbMapBitMaskCell[cx % 8];
    }
    row = &cells[cx];
    if (row[cy * work->width + 1] != 0x8000) {
        (fldMapBits + (cx + 1) / 8)[cy * fldMapBitsStride[0]] |= cmbMapBitMaskCell[(cx + 1) % 8];
    }
    if (row[(cy + 1) * work->width] != 0x8000) {
        (fldMapBits + cx / 8)[(cy + 1) * fldMapBitsStride[0]] |= cmbMapBitMaskCell[cx % 8];
    }
    result = work->width;
    if (row[(cy + 1) * work->width + 1] != 0x8000) {
        result = (fldMapBits + (cx + 1) / 8)[(cy + 1) * fldMapBitsStride[0]] |= cmbMapBitMaskCell[(cx + 1) % 8];
    }
    return result;
}
#else
INCLUDE_ASM(cmbSetMapCellBits);
#endif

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

void cmbLoadMapFiles(void)
{
    cmbMapFile_t *file;

    if (fldLocation.map == 20 || fldLocation.map == 31) {
        cmbMapAltFiles = 1;
    } else {
        cmbMapAltFiles = 0;
    }
    sysFlushStart();
    sndLoadFieldBank(fldLocation.map);
    file = &cmbMapFileTable[fldLocation.map];
    cmbMapFileFlag = file->flag;
    if (cmbMapFileFlag == 0) {
        fileBnpStartLoad(file->pack, file->entries, cmbLoadMapDataCb);
    } else {
        fileBnpStartLoad(file->pack, file->entries, cmbLoadMapEntry);
    }
}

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

void cmbFreeEffectTex(void)
{
    if (cmbEffectTex) {
        drawFreePicture(cmbEffectTex);
        cmbEffectTex = 0;
    }
}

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

void cmbDrawSprites(s32 arg)
{
    sprPoolUpdateObjs();
    cmbDrawSprObjs();
    fldPrimPtr = btlClearEncounterProc(fldPrimPtr, arg);
}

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

void cmbFreeAilmentSpr(void)
{
    if (cmbAilmentSprAnim.active) {
        cmbAilmentSprAnim.active = 0;
        sprObjFree(cmbAilmentSprAnim.sprIndex);
    }
}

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

#ifdef NON_MATCHING
/* 105 of 124 words differ: pos/attr are halves of cmbPlayerSpr_t at 0x18/0x1c passed as s32* /u32* (callee reads word via lwl/lwr); regalloc and schedule differ; not tuned */
void cmbSetPlayerAnim(s32 index)
{
    u8 *def = &cmbPlayerAnimDefs[4 * index];
    s32 v = def[2] << 6;
    s32 slot;

    cmbPlayerSprPos.animId = def[0];
    cmbPlayerSprPos.animFlag = 0;
    cmbPlayerSprPos.cmbPlayerSprPosArg = v % 704 + 320;
    cmbPlayerSprPos.cmbPlayerSprAttr = 16712000;
    sprObjFree(cmbPlayerSprPos.sprIndex);
    slot = cmbCreateSprObj(&cmbPlayerSprPos.cmbPlayerSprPosArg, &cmbPlayerSprPos.cmbPlayerSprAttr, cmbPlayerSprPos.animTable, cmbPlayerSprPos.animData);
    cmbPlayerSprPos.sprIndex = slot;
    fldCharaSprPool->obj[slot].x = cmbPlayerSprPos.screenX;
    fldCharaSprPool->obj[cmbPlayerSprPos.sprIndex].y = cmbPlayerSprPos.screenY;
    fldCharaSprPool->obj[cmbPlayerSprPos.sprIndex].scale = 4096;
    fldCharaSprPool->obj[slot].flags |= def[1] << 3;
    sprObjSetAnim(cmbPlayerSprPos.sprIndex, cmbPlayerSprPos.animId, cmbPlayerSprPos.depth);
    fldCharaSprPool->obj[cmbPlayerSprPos.sprIndex].pad_18[0] = 1;
    if (cmbPoisonSprAnim.active) {
        sprObjFree(cmbPoisonSprAnim.sprIndex);
        cmbCreatePoisonSpr();
    }
    if (cmbAilmentSprAnim.active) {
        sprObjFree(cmbAilmentSprAnim.sprIndex);
        cmbCreateAilmentSpr();
    }
}
#else
INCLUDE_ASM(cmbSetPlayerAnim);
#endif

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

#ifdef NON_MATCHING
/* 54 of 94 words differ: alpha/li scheduling and call order differ; computing alpha inline was worse (89) */
void cmbDrawPlayerMark(s32 arg)
{
    SVECTOR a;
    SVECTOR b;
    s32 otz;
    f32 x;
    f32 y;
    s32 layer;
    s32 alpha;

    if (cmbPlayerMarkOn) {
        a.vx = cmbPlayerSprPos.x;
        a.vy = cmbPlayerSprPos.y - 528;
        a.vz = cmbPlayerSprPos.z;
        gte_ldv0(&a);
        gteRtpsGum();
        b.vx = a.vx;
        b.vy = a.vy - 256;
        b.vz = a.vz;
        gte_ldv0(&b);
        gteRtpsGum();
        gte_stszotz(&otz);
        x = cmbPlayerSprPos.screenX - 12;
        y = cmbPlayerSprPos.screenY - 80;
        otz += cmbPlayerSprPos.otzBias;
        layer = otz / 4;
        alpha = 255 - 4 * (sysTaskFrameCount & 0x3F);
        drawCmdCreateSprite(195, layer + 255, -1, 0.0f, 0.0f, 24.0f, 24.0f, x, y);
        drawCmdCreateSprite(196, layer + 254, (alpha << 24) | 0xFFFFFF, 0.0f, 0.0f, 24.0f, 24.0f, x, y);
    }
    cmbPlayerMarkOn = 0;
}
#else
INCLUDE_ASM(cmbDrawPlayerMark);
#endif

INCLUDE_ASM(cmbUpdatePlayerSpr);
INCLUDE_ASM(cmbUpdateSprites);

#ifdef NON_MATCHING
/* 180 of 182 words differ: restructured loops; target clears cmbBanks by pointer up to &cmbCharas and walks cmbMapBanksBuf(u8[62]) as u16 = &cmbBanks[1]; goto-style control flow */
void cmbLoadMapBanks(void)
{
    s32 count;
    s32 row;
    s32 col;
    s32 i;
    s32 bank;
    u16 cell;
    s32 loadX;
    s32 loadY;
    s32 id;
    s32 num;

    for (i = 0; i < 31; i++) {
        cmbBanks[i] = -1;
    }
    count = 1;
    for (row = 0; row < fldLocation.cellHeight; row++) {
        for (col = 0; col < fldLocation.cellWidth; col++) {
            cell = fldGetMapWork()->cells[col + row * fldLocation.cellWidth];
            if ((cell & 0x6000) != 0x2000) {
                continue;
            }
            if ((cell & 0x1C00) != 0xC00) {
                continue;
            }
            bank = (u16)fldMapEvents->hdr[cell & 0x3FF].bank;
            if (count > 0 && bank != (u16)cmbBanks[0]) {
                i = 0;
                if ((u16)cmbBanks[0] != 0xFFFF) {
                    for (i = 1; i != count; i++) {
                        if (bank == (u16)cmbBanks[i]) {
                            break;
                        }
                        if ((u16)cmbBanks[i] == 0xFFFF) {
                            break;
                        }
                    }
                    if (i == count || bank == (u16)cmbBanks[i]) {
                        continue;
                    }
                }
                count++;
                cmbBanks[i] = bank;
            }
        }
    }
    num = count - 1;
    if (count == 1 || num <= 0) {
        return;
    }
    loadX = 640;
    for (i = 0; i != num; i++) {
        id = (u16)cmbBanks[i];
        fldLocation.cmbBankLoadIndex[4] = i + 248;
        fldLocation.cmbBankLoadIndex[0] = i;
        fldLocation.cmbBankLoadIndex[1] = loadX;
        fldLocation.cmbBankLoadIndex[2] = 0;
        fldLocation.cmbBankLoadIndex[3] = 640;
        cmbBankLoadId = id;
        if (fldLocation.sndEventSoundOn != 0 && (id >= 311 || id == 1 || id == 36 || id == 58 || id == 28 || id == 39 || id == 40 || id == 108)) {
            fileBnpStartLoad(7000, sysFileTable[id], (s32 (*)(u32, u32))cmbLoadBankExCb);
        } else {
            fileBnpStartLoad(7001, (s16 *)&cmbBankFiles[id], (s32 (*)(u32, u32))cmbLoadBankCb);
        }
        fileBnpLoadWait();
        loadX += 64;
    }
}
#else
INCLUDE_ASM(cmbLoadMapBanks);
#endif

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

#ifdef NON_MATCHING
/* 173 of 133 words differ: correct C per pseudocode; retail addresses sndEventSoundOn off the fldLocation base (one lui), ours separate global: 173 vs 133 words, likely header gap (sndEventSoundOn member of fldLocation_t) */
void cmbSetMapChara(u8 index, s8 x, s8 z)
{
    cmbMapCharaSlot_t *slot = &cmbMapCharaSlots[index];
    s32 anim = slot->anim;
    s32 rec;
    cmbChara_t *chara;
    s32 bank;

    if (fldLocation.sndEventSoundOn) {
        rec = slot->rec;
        chara = &cmbCharas[rec];
        if (!chara->flag) {
            cmbSetChara(rec, slot->id, (x << 8) - 128, 128 - (z << 8), (u16)fldMapEvents->hdr[index].dir, slot->bank, HIWORD(fldMapEvents->hdr[index].bank), anim);
            slot = &cmbMapCharaSlots[index];
            slot->timer = 90;
            if (!fldLocation.sndEventSoundOn) {
                return;
            }
            goto check;
        }
        cmbSetChara(rec, slot->id, (x << 8) - 128, 128 - (z << 8), chara->dir, slot->bank, HIWORD(fldMapEvents->hdr[index].bank), anim);
    } else {
        cmbSetChara(slot->rec, slot->id, (x << 8) - 128, 128 - (z << 8), (u16)fldMapEvents->hdr[index].dir, slot->bank, HIWORD(fldMapEvents->hdr[index].bank), anim);
    }
    slot = &cmbMapCharaSlots[index];
    slot->timer = 90;
    if (!fldLocation.sndEventSoundOn) {
        return;
    }
check:
    if (cmbCheckCharaIdRangeB(slot->bank) || slot->bank == 36) {
        bank = slot->bank;
        if (bank == 442 || bank == 417 || bank == 423 || bank == 429 || bank == 432 || bank == 435 || bank == 445 || bank == 444) {
            cmbMapCharaSlots[index].timer = 11;
        } else {
            slot->timer = 1;
        }
    }
}
#else
INCLUDE_ASM(cmbSetMapChara);
#endif

#ifdef NON_MATCHING
/* 246 of 247 words differ: 246 off (frame 48 vs 32, flag test not hoisted in retail: hdr flag read inside each branch); sprObj +0x2C u16==512 compared as frameFunc==2 (header gap); D_08D02E64 is cmbCharas[i].sprite scan */
void cmbUpdateMapChara(u8 index, s8 x, s8 z)
{
    cmbMapCharaSlot_t *slot;
    cmbChara_t *chara;
    fldMapEventsHdr_t *hdr;
    sprObj_t *spr;
    u32 flag;
    s32 rec;
    s32 i;

    slot = &cmbMapCharaSlots[index];
    rec = slot->rec;
    hdr = &fldMapEvents->hdr[index];
    flag = (u16)hdr->flag;
    if (rec == 0x3FFF) {
        if (flag == 0xFFFF || (sysGameWork.flags[flag >> 5] & (1 << flag)) == 0) {
            for (i = 0; i < 32; i++) {
                if (cmbCharas[i].sprite == -1) {
                    break;
                }
            }
            slot->id = hdr->id;
            cmbCharas[i].anim = (u8)hdr->kind;
            slot->bank = hdr->bank;
            slot->anim = (u8)hdr->kind;
            if (fldLocation.sndEventSoundOn) {
                slot->anim = dbgEditorInitWorkProc(hdr->bank, 1);
            }
            slot->rec = i;
            cmbSetMapChara(index, x, z);
            slot->rec |= 0x8000;
        }
    } else if (flag == 0xFFFF || (sysGameWork.flags[flag >> 5] & (1 << flag)) == 0) {
        if (!cmbScriptState) {
            chara = &cmbCharas[rec];
            if (slot->anim != chara->anim) {
                chara->anim = slot->anim;
                fldObjShadowReset(chara->shadow);
                cmbSetMapChara(index, x, z);
            }
        }
        chara = &cmbCharas[slot->rec];
        if (slot->anim != chara->anim) {
            goto done;
        }
        spr = &fldCharaSprPool->obj[chara->sprite];
        if (spr->frameFunc == 1 || spr->frameFunc == 3) {
            spr->flags |= 4;
            if (slot->timer) {
                slot->timer--;
            } else {
                fldObjShadowReset(cmbCharas[slot->rec].shadow);
                cmbSetMapChara(index, x, z);
            }
        } else if (spr->frameFunc == 2) {
            spr->frameFunc = 0;
            spr->flags = (spr->flags & ~0x14) | 0x10;
        }
done:
        slot->rec |= 0x8000;
    } else {
        chara = &cmbCharas[rec];
        if (chara->sprite != -1) {
            sprObjFree(chara->sprite);
            chara->sprite = -1;
            fldObjShadowReset(chara->shadow);
        }
        slot->anim = -1;
        slot->rec = 0x3FFF;
        slot->bank = -1;
        slot->id = -1;
    }
}
#else
INCLUDE_ASM(cmbUpdateMapChara);
#endif

#ifdef NON_MATCHING
/* 457 of 414 words differ: redraft vs union header: 457/414 off (13 reg), size 471 vs 414; flags2 char gives seb vs andi 0xff (proto_fixes row added); switch+ternary uv inset, per-prim vertex writes */
void cmbAddPrim(char flags, s32 a2, cmbAddPrimWork_t *a3, char flags2)
{
    drawCmd_t *cmd;
    GuVertexCV16 *vtx0;
    GuVertexCV16 *vtx1;
    GuVertexCV16 *vtx2;
    GuVertexCV16 *vtx3;
    s32 layer;
    s32 type;
    s32 tpage;
    u32 color;
    u8 u0, u1, u2, u3, uMax;
    u8 v0, v1, v2, v3, vMax;
    u8 r, g, b, high;

    layer = a2 + 256;
    switch (flags & 0xFD) {
    case 36:
        color = cmbPrimColor;
        tpage = (u16)(a3->ft3.tpage & cmbPrimUvMask[0]) - 23;
        cmd = drawCmdAlloc(layer);
        cmd->layer = layer;
        cmd->color = color;
        cmd->vertex_count = 3;
        u0 = a3->ft3.u0;
        u1 = a3->ft3.u1;
        u2 = a3->ft3.u2;
        uMax = u0 > u1 ? u0 : u1;
        uMax = u2 > uMax ? u2 : uMax;
        v0 = a3->ft3.v0;
        v1 = a3->ft3.v1;
        v2 = a3->ft3.v2;
        vMax = v0 > v1 ? v0 : v1;
        vMax = v2 > vMax ? v2 : vMax;
        cmd->tv[0].u = u0 == uMax ? uMax - cmbPrimUvInset : u0 + cmbPrimUvInset;
        cmd->tv[1].u = u1 == uMax ? uMax - cmbPrimUvInset : u1 + cmbPrimUvInset;
        cmd->tv[2].u = u2 == uMax ? u2 - cmbPrimUvInset : u2 + cmbPrimUvInset;
        cmd->tv[0].v = v0 == vMax ? vMax - cmbPrimUvInset : v0 + cmbPrimUvInset;
        cmd->tv[1].v = v1 == vMax ? vMax - cmbPrimUvInset : v1 + cmbPrimUvInset;
        cmd->tv[2].v = v2 == vMax ? v2 - cmbPrimUvInset : v2 + cmbPrimUvInset;
        type = fldApplyTexPageFT3(cmd, tpage);
        cmd->type = type;
        cmd->tv[0].x = a3->ft3.x0;
        cmd->tv[0].z = 0;
        cmd->tv[0].y = a3->ft3.y0;
        cmd->tv[1].x = a3->ft3.x1;
        cmd->tv[1].z = 0;
        cmd->tv[1].y = a3->ft3.y1;
        cmd->tv[2].x = a3->ft3.x2;
        cmd->tv[2].z = 0;
        cmd->tv[2].y = a3->ft3.y2;
        if (flags2 & 2) {
            r = a3->ft3.r0;
            g = a3->ft3.g0;
            b = a3->ft3.b0;
            high = cmd->color >> 24;
            if (!(r | g | b)) {
                high = 0;
            }
            cmd->color = r | (g << 8) | (b << 16) | (high << 24);
            gteSetPrimBlend((a3->ft3.tpage >> 5) & 3, cmd, 0);
        }
        break;
    case 32:
        cmd = drawCmdAlloc(layer);
        cmd->layer = layer;
        cmd->type = -128;
        vtx0 = drawCmdGetVertex(cmd, 0);
        vtx1 = drawCmdGetVertex(cmd, 1);
        drawCmdGetVertex(cmd, 2)->color = 0x80000000;
        vtx1->color = 0x80000000;
        vtx0->color = 0x80000000;
        drawCmdGetVertex(cmd, 0)->x = a3->f3.x2;
        drawCmdGetVertex(cmd, 0)->y = a3->f3.y2;
        drawCmdGetVertex(cmd, 1)->x = a3->f3.x0;
        drawCmdGetVertex(cmd, 1)->y = a3->f3.y0;
        drawCmdGetVertex(cmd, 2)->x = a3->f3.x1;
        drawCmdGetVertex(cmd, 2)->y = a3->f3.y1;
        cmd->vertex_count = 3;
        break;
    case 40:
        cmd = drawCmdAlloc(layer);
        cmd->layer = layer;
        cmd->type = -128;
        vtx0 = drawCmdGetVertex(cmd, 0);
        vtx1 = drawCmdGetVertex(cmd, 1);
        vtx2 = drawCmdGetVertex(cmd, 2);
        drawCmdGetVertex(cmd, 3)->color = 0x80000000;
        vtx2->color = 0x80000000;
        vtx1->color = 0x80000000;
        vtx0->color = 0x80000000;
        drawCmdGetVertex(cmd, 0)->x = a3->f4.x2;
        drawCmdGetVertex(cmd, 0)->y = a3->f4.y2;
        drawCmdGetVertex(cmd, 1)->x = a3->f4.x0;
        drawCmdGetVertex(cmd, 1)->y = a3->f4.y0;
        drawCmdGetVertex(cmd, 2)->x = a3->f4.x3;
        drawCmdGetVertex(cmd, 2)->y = a3->f4.y3;
        drawCmdGetVertex(cmd, 3)->x = a3->f4.x1;
        drawCmdGetVertex(cmd, 3)->y = a3->f4.y1;
        break;
    case 44:
        color = cmbPrimColor;
        tpage = (u16)(a3->ft4.tpage & cmbPrimUvMask[0]) - 23;
        cmd = drawCmdAlloc(layer);
        cmd->layer = layer;
        cmd->color = color;
        u0 = a3->ft4.u0;
        u1 = a3->ft4.u1;
        u2 = a3->ft4.u2;
        u3 = a3->ft4.u3;
        uMax = u0 > u1 ? u0 : u1;
        uMax = u2 > uMax ? u2 : uMax;
        uMax = u3 > uMax ? u3 : uMax;
        v0 = a3->ft4.v0;
        v1 = a3->ft4.v1;
        v2 = a3->ft4.v2;
        v3 = a3->ft4.v3;
        vMax = v0 > v1 ? v0 : v1;
        vMax = v2 > vMax ? v2 : vMax;
        vMax = v3 > vMax ? v3 : vMax;
        cmd->tv[0].u = u0 == uMax ? uMax - cmbPrimUvInset : u0 + cmbPrimUvInset;
        cmd->tv[1].u = u1 == uMax ? uMax - cmbPrimUvInset : u1 + cmbPrimUvInset;
        cmd->tv[2].u = u2 == uMax ? uMax - cmbPrimUvInset : u2 + cmbPrimUvInset;
        cmd->tv[3].u = u3 == uMax ? u3 - cmbPrimUvInset : u3 + cmbPrimUvInset;
        cmd->tv[0].v = v0 == vMax ? vMax - cmbPrimUvInset : v0 + cmbPrimUvInset;
        cmd->tv[1].v = v1 == vMax ? vMax - cmbPrimUvInset : v1 + cmbPrimUvInset;
        cmd->tv[2].v = v2 == vMax ? vMax - cmbPrimUvInset : v2 + cmbPrimUvInset;
        cmd->tv[3].v = v3 == vMax ? v3 - cmbPrimUvInset : v3 + cmbPrimUvInset;
        type = fldApplyTexPageFT4(cmd, tpage);
        cmd->type = type;
        cmd->tv[0].x = a3->ft4.x0;
        cmd->tv[0].z = 0;
        cmd->tv[0].y = a3->ft4.y0;
        cmd->tv[1].x = a3->ft4.x1;
        cmd->tv[1].z = 0;
        cmd->tv[1].y = a3->ft4.y1;
        cmd->tv[2].x = a3->ft4.x2;
        cmd->tv[2].z = 0;
        cmd->tv[2].y = a3->ft4.y2;
        cmd->tv[3].x = a3->ft4.x3;
        cmd->tv[3].z = 0;
        cmd->tv[3].y = a3->ft4.y3;
        if (flags2 & 2) {
            r = a3->ft4.r0;
            g = a3->ft4.g0;
            b = a3->ft4.b0;
            high = cmd->color >> 24;
            if (!(r | g | b)) {
                high = 0;
            }
            cmd->color = r | (g << 8) | (b << 16) | (high << 24);
            gteSetPrimBlend((a3->ft4.tpage >> 5) & 3, cmd, 0);
        }
        break;
    }
}
#else
INCLUDE_ASM(cmbAddPrim);
#endif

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
