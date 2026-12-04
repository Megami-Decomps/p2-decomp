#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "dungeon/cmbMap.h"
#include "event/evtModelList.h"
#include "event/evtScript.h"
#include "field/fldCamera.h"
#include "field/fldChara.h"
#include "field/fldCityMap.h"
#include "field/fldGroup.h"
#include "gte/gteMatrix.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "menu/mmpAnalyzeMember.h"
#include "section/bss_0001.h"
#include "shop/shopMain.h"
#include "sound/sndControl.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"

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

void fldFadeInitWork(fldFadeSetParamsPtrC_t *fadeWork8CEDF08, s32 a2, s32 a3)
{
    fldFadeSetParamsPtrC = fadeWork8CEDF08;
    fldFadeSetParamsPtrD = (fldFadeSetParamsPtrD_t *)fadeWork8CEDF08;
    fadeWork8CEDF08->value = 0;
    fadeWork8CEDF08->buf = a2;
    fadeWork8CEDF08->bufEnd = a2 + 4 * a3;
}

INCLUDE_ASM(dbgEventSelectInitDraw);

s32 fldFadeSetParamsProc(s32 a1)
{
    return drawFadeSetParams(0, 255, a1, 0x21);
}

#ifdef NON_MATCHING
/* 23 of 25 words differ: retest */
void fldFadeSetParams(s16 a1, s16 a2, s32 a3, s32 a4, s32 a5)
{
    fldFadeSetTargetWork_t *target;

    target = (fldFadeSetTargetWork_t *)fldFadeSetParamsPtrC->pad_c;
    fldFadeSetParamsPtrD->target = target;
    target->g[0] = (u32)a3 >> 8;
    target->b[0] = (u32)a3 >> 16;
    target->g[1] = (u32)a4 >> 8;
    target->b[1] = (u32)a4 >> 16;
    target->r[0] = a3;
    target->r[1] = a4;
    target->flags = a5;
    fldFadeSetParamsPtrC->valueD = a1;
    fldFadeSetParamsPtrC->valueE = a2;
    target->fade[1] = 0;
    fldFadeSetParamsValueB = a5;
    target->fade[0] = 0;
}
#else
INCLUDE_ASM(fldFadeSetParams);
#endif

s32 fldFadeCheckBusy(s32 a1)
{
    fldFadeSetTargetWork_t *target = fldFadeSetParamsPtrD->target;
    evtRunFadeWork_t *fade;

    if (target != NULL) {
        fade = target->fade[a1];
        if (fade != NULL && *fade->fadeStatus != 3) {
            return 1;
        }
    }
    return 0;
}

INCLUDE_ASM(fldFadeSetTargetProc);
INCLUDE_ASM(fldFadeSetTarget);

#ifdef NON_MATCHING
/* 38 of 94 words differ: retest */
void evtRunFade(s32 a1)
{
    fldFadeSetParamsPtrD_t *params = fldFadeSetParamsPtrD;
    fldFadeSetTargetWork_t *target = params->target;
    evtRunFadeWork_t *fade;

    if (target == NULL) {
        evtFadeState = -1;
        return;
    }
    fade = target->fade[0];
    if ((target->flags & 4) && fade == NULL && target->fade[1] == NULL) {
        target->flags = 0;
        params->target = NULL;
        return;
    }
    if (fade != NULL) {
        target->r[0] = fade->colorR;
        target->g[0] = fade->colorG;
        target->b[0] = fade->colorB;
        *fade->fadeStatus = 3;
        if (fade->hold) {
            target->flags |= 4;
        }
        target->fade[0] = NULL;
    }
    fade = target->fade[1];
    if (fade != NULL) {
        target->r[1] = fade->colorR;
        target->g[1] = fade->colorG;
        target->b[1] = fade->colorB;
        *fade->fadeStatus = 3;
        if (fade->hold) {
            target->flags |= 4;
        }
        target->fade[1] = NULL;
    }
    if (evtFadeState == 1) {
        drawFadeInBlackFrames(evtFadeFrames);
        drawFadeWait();
    } else if (evtFadeState == 0) {
        drawFadeOutBlackFrames(evtFadeFrames);
        drawFadeWait();
    }
    evtFadeState = -1;
}
#else
INCLUDE_ASM(evtRunFade);
#endif

#ifdef NON_MATCHING
/* 74 of 83 words differ: compiles, loops do-while match; retail has double seh on x,y (seh r,a; seh r,r) and different s0-s3 allocation/prologue order; not tuned */
void fldInitGroupWork(fldGroupWork_t *work, u32 *ot, s32 depth, s16 x, s16 y)
{
    fldGroupPictures_t *pic;
    fldGroupClut_t *clut;
    fldGroupBlitWork_t *fade;
    fldGroupWork_t *data;
    s32 i;
    u16 picX;

    fldGroupData = work;
    fldGroupWork = work;
    work->free = evtPoolInit(work->nodes, 0x38, 0x1C);
    data = fldGroupData;
    work->head = NULL;
    work->tail = (fldGroupDeleteWork_t *)work;
    picX = x;
    pic = data->pictures;
    i = 2;
    do {
        i--;
        pic->x = picX;
        picX += 160;
        pic->id = -1;
        pic->value = 0;
        pic->y = y;
        pic++;
    } while (i);
    clut = data->cluts;
    i = 0;
    do {
        clut->x = x + ((i / 8) << 8);
        clut->y = y + i % 8 + 240;
        clut->id = -1;
        clut->state = 0;
        clut++;
        i++;
    } while (i != 2);
    fade = data->fades;
    i = 2;
    do {
        i--;
        fade->flags = 0;
        fade++;
    } while (i);
    work->otEnd = &ot[depth];
    work->ot = ot;
}
#else
INCLUDE_ASM(fldInitGroupWork);
#endif

INCLUDE_ASM(fldGroupFind);
INCLUDE_ASM(fldGroupLoad);
INCLUDE_ASM(fldGroupLoadLoad);
INCLUDE_ASM(fldGroupSetProc);
INCLUDE_ASM(fldGroupSet);
INCLUDE_ASM(fldGroupDelete);
INCLUDE_ASM(fldGroupBlit);

#ifdef NON_MATCHING
/* 308 of 306 words differ: nonmatch: target keeps cur in s0 plus a stack mirror, hoists 240/136 into s5/s6 and loads &fldLocation from a literal; ptr/cur split tried (310 vs 306 words) */
void fldGroupDrawPictures(s32 a1)
{
    efcFieldPool_t *pool = fldGroupWork;
    fldGroupDeleteWork_t *ptr = pool->ptr;
    fldGroupDeleteWork_t *cur = ptr;
    void *prev = pool;
    fldGroupBlitWork_t *fade;
    drawCmd_t *cmd;
    s32 zoom;
    s32 color;
    s32 alpha;
    s32 w;
    s32 h;

    while (ptr != NULL) {
        if (ptr->tkEffectState == 255) {
            continue;
        }
        if ((ptr->flags & 0x10) != 0) {
            if (ptr->pictures != NULL) {
                ptr->pictures->value = 0;
                if (fldLocation.sndEventSoundOn == 1) {
                    drawFreePicture(ptr->pictures->index);
                }
                ptr->pictures = NULL;
            }
            if (ptr->ptrB != NULL) {
                ptr->ptrB[2] = 0;
                ptr->ptrB = NULL;
            }
            if (ptr->fade != NULL) {
                ptr->fade->flags = 0;
                *ptr->fade->status = 3;
                ptr->fade = NULL;
            }
            cur->index = -1;
            evtPoolFree(&cur, &pool->animData[0].scale, &pool->animData[0].flags, prev, 28);
            prev = cur;
            cur = cur->next;
            ptr = cur;
            continue;
        }
        fade = ptr->fade;
        if (fade != NULL) {
            fade->curR += fade->stepR;
            fade->remain -= fade->speed;
            ptr->red = fade->curR / 4096;
            fade->curG += fade->stepG;
            ptr->green = fade->curG / 4096;
            fade->curB += fade->stepB;
            ptr->blue = fade->curB / 4096;
            if (fade->remain < 0) {
                ptr->red = fade->dstR;
                ptr->green = fade->dstG;
                ptr->blue = fade->dstB;
                *fade->status = 3;
                if ((fade->flags & 2) != 0) {
                    ptr->flags |= 0x10;
                }
                fade->flags = 0;
                ptr->fade = NULL;
            }
        }
        alpha = cur->red * 2 < 256 ? (u8)(cur->red * 2) : 255;
        color = cur->red | (cur->green << 8) | (cur->blue << 16) | (alpha << 24);
        w = drawGetPictureWidth(cur->pictures->index);
        h = drawGetPictureHeight(cur->pictures->index);
        if (cur->tkEffectState == 1) {
            cmd = drawCmdCreateSpriteDstAlpha(cur->pictures->index, 0x97, color, 0.0f, 0.0f, (float)w, (float)h,
                                              (float)(240 - w / 2), (float)(136 - h / 2));
        } else {
            if (fldLocation.sndEventSoundOn != 0) {
                if (fldLocation.sysModeRequest == 0) {
                    zoom = cmbGetZoom();
                } else if (fldLocation.sysModeRequest == 1) {
                    zoom = fldCameraGetZoom();
                }
            }
            if (fldLocation.sndEventSoundOn == 0 || zoom == 0) {
                cmd = drawCmdCreateSprite(cur->pictures->index, 0x97, color, 0.0f, 0.0f, (float)w, (float)h,
                                          (float)(240 - w / 2), (float)(136 - h / 2));
            } else {
                cmd = drawCmdCreateSpriteRotAt(cur->pictures->index, 0x97, color, 0.0f, 0.0f, (float)w, (float)h,
                                               -36.0f, -20.0f, 552.0f, 312.0f);
            }
        }
        cmd->blend_src = 6;
        if (cur->tkEffectState == 1) {
            cmd->blend_dstfix = -1;
            cmd->blend_dst = 10;
            cmd->blend_src = 10;
            cmd->blend_op = 0;
            cmd->blend_srcfix = -1;
        }
        cur = cur->next;
    }
}
#else
INCLUDE_ASM(fldGroupDrawPictures);
#endif

void fldSpriteInitWork(fldSpriteList_t *list)
{
    fldSpriteWorkPtr = list;
    fldSpriteWork = list;
    list->free = evtPoolInit(list + 1, 0x100u, 32);
    list->head = NULL;
    list->tail = (fldSpriteAllLocal_t *)list;
}

#ifdef NON_MATCHING
/* 23 of 115 words differ: nonmatch 69: &list->free for pool; alpha*229 is li/mult in retail vs our shifts (known const-multiply cost idiom); s0/s1 swap */
void fldSpriteDrawAll(void)
{
    fldSpriteAllLocal_t *prev;
    fldSpriteList_t *list;
    fldSpriteAllLocal_t *cur;
    s32 x;
    s32 y;
    s32 alpha;

    list = fldSpriteWork;
    prev = (fldSpriteAllLocal_t *)list;
    for (cur = list->head; cur != NULL; prev = cur, cur = cur->local) {
        if (cur->flags & 1) {
            x = cur->x;
            y = cur->y;
            if (cur->flags & 8) {
                cur->alpha += cur->alphaStep;
                if (cur->alpha <= 0 || cur->alpha >= 0x1000) {
                    cur->alphaStep = -cur->alphaStep;
                }
                if (cur->alpha <= 0 && (cur->flags & 2)) {
                    cur->flags |= 4;
                }
            }
            alpha = cur->alpha * 100 / 4096;
            if (alpha > 100) {
                alpha = 22900;
            } else if (alpha < 0) {
                alpha = 0;
            } else {
                alpha *= 229;
            }
            drawCmdCreateSpriteDstAlpha(0xC1, 0x96, ((alpha / 100) << 24) | 0xFFFFFF, 0.0f, 0.0f, 18.0f, 18.0f, x, y);
        }
        if (cur->flags & 4) {
            evtPoolFree(&cur, &list->tail, &list->free, prev, sizeof(fldSpriteAllLocal_t));
        }
    }
}
#else
INCLUDE_ASM(fldSpriteDrawAll);
#endif

INCLUDE_ASM(fldSpriteFind);
INCLUDE_ASM(fldSpriteSet);
INCLUDE_ASM(fldSpriteStartBlink);
INCLUDE_ASM(fldSpriteStopBlink);

void evtInitFadeWork(evtFadeWork_t *fadeWork8CEDF28)
{

  evtFadeWork = fadeWork8CEDF28;
  fadeWork8CEDF28->free0 = evtPoolInit(fadeWork8CEDF28->pool0, 0x1800u, 12);
  fadeWork8CEDF28->cur0[1] = &fadeWork8CEDF28->head0[1];
  fadeWork8CEDF28->head0[0].next = 0;
  fadeWork8CEDF28->cur0[0] = fadeWork8CEDF28;
  fadeWork8CEDF28->head0[1].next = 0;
  fadeWork8CEDF28->free1 = evtPoolInit(fadeWork8CEDF28->pool1, 0x900u, 24);
  fadeWork8CEDF28->cur1[0] = fadeWork8CEDF28->head1;
  fadeWork8CEDF28->cur1[1] = &fadeWork8CEDF28->head1[1];
  fadeWork8CEDF28->head1[0].next = 0;
  fadeWork8CEDF28->head1[1].next = 0;
  fadeWork8CEDF28->free2 = evtPoolInit(fadeWork8CEDF28->pool2, 0x600u, 24);
  fadeWork8CEDF28->cur2[0] = fadeWork8CEDF28->head2;
  fadeWork8CEDF28->cur2[1] = &fadeWork8CEDF28->head2[1];
  fadeWork8CEDF28->head2[0].next = 0;
  fadeWork8CEDF28->head2[1].next = 0;
  fadeWork8CEDF28->free3 = evtPoolInit(fadeWork8CEDF28->pool3, 0x600u, 24);
  fadeWork8CEDF28->cur3[0] = fadeWork8CEDF28->head3;
  fadeWork8CEDF28->cur3[1] = &fadeWork8CEDF28->head3[1];
  fadeWork8CEDF28->head3[0].next = 0;
  fadeWork8CEDF28->head3[1].next = 0;
  fadeWork8CEDF28->free4 = evtPoolInit(fadeWork8CEDF28->pool4, 0x380u, 28);
  fadeWork8CEDF28->cur4[0] = fadeWork8CEDF28->head4;
  fadeWork8CEDF28->cur4[1] = &fadeWork8CEDF28->head4[1];
  fadeWork8CEDF28->head4[0].next = 0;
  fadeWork8CEDF28->head4[1].next = 0;
  fadeWork8CEDF28->count = 0;
  fadeWork8CEDF28->free5 = evtPoolInit(fadeWork8CEDF28->pool5, 0x280u, 20);
  fadeWork8CEDF28->cur5[0] = fadeWork8CEDF28->head5;
  fadeWork8CEDF28->cur5[1] = &fadeWork8CEDF28->head5[1];
  fadeWork8CEDF28->head5[0].next = 0;
  fadeWork8CEDF28->head5[1].next = 0;
  fadeWork8CEDF28->free6 = evtPoolInit(
                                                   fadeWork8CEDF28->pool6,
                                                   0x380u,
                                                   28);
  fadeWork8CEDF28->cur6[0] = fadeWork8CEDF28->head6;
  fadeWork8CEDF28->cur6[1] = &fadeWork8CEDF28->head6[1];
  fadeWork8CEDF28->head6[0].next = 0;
  fadeWork8CEDF28->head6[1].next = 0;
  fadeWork8CEDF28->buf[1] = 0;
  fadeWork8CEDF28->buf[0] = 0;
  fadeWork8CEDF28->workBufIndex = 0;
}

void evtStartScriptsSet(void)
{
    evtFadeWork->buf[evtFadeWork->workBufIndex] = 0;
}

#ifdef NON_MATCHING
/* 250 of 253 words differ: retest */
s32 evtStartScripts(void)
{
    evtFadeWork_t *w = evtFadeWork;
    s32 started = 0;
    s32 idx = w->workBufIndex;
    s32 prevCount = w->buf[idx ^ 1];
    s32 curCount = w->buf[idx];
    s32 i;
    s32 j;

    evtStartScriptsFlagB = 0;
    for (i = 0; i < prevCount; i++) {
        evtStartScriptsWork_t *prev = w->scriptsPtr[idx ^ 1][i];

        for (j = 0; j < curCount; j++) {
            if (prev == w->scriptsPtr[idx][j]) {
                break;
            }
        }
        if (j == curCount) {
            prev->count = 0;
        }
    }
    if (w->buf[0] == 0 && w->buf[1] == 0 && fldLocation.sndEventSoundOn && fldObjClearFlagsGet() == 1) {
        if (fldSpriteFlag == 1) {
            fldSpriteFlag = 0;
        }
    }
    idx = w->workBufIndex;
    for (i = 0; i < w->buf[idx]; i++) {
        evtStartScriptsWork_t *s = w->scriptsPtr[idx][i];

        if (s->status == 3) {
            s->count = 0;
        }
        if (!s->stop) {
            switch (s->trigger) {
            case 1: {
                s32 pad = sysPadCheckTrigger(0x2000);

                evtStartScriptsFlagB = 1;
                if ((s16)fldLocation.eflwEventId == 265 && (u8)(s->proc - 12) < 2
                    && ((sysGameWork.flags[36] & 1) || !(sysGameWork.flags[8] & 0x2000))) {
                    evtStartScriptsFlagB = 0;
                }
                if (!pad) {
                    continue;
                }
                break;
            }
            case 2:
                if (s->count) {
                    continue;
                }
                break;
            case 3:
            case 4:
                if (fldLocation.sndEventSoundOn) {
                    if (fldSpriteFlag) {
                        continue;
                    }
                    fldSpriteFlag = 1;
                }
                break;
            default:
                continue;
            }
        } else if (s->trigger != 4) {
            continue;
        }
        if (scrStartProcByIndex(s->proc, w->scriptsBuf[idx][i], s->valueC, &s->status)) {
            started = 1;
            s->count++;
            if (s->trigger == 4) {
                continue;
            }
            w->buf[0] = 0;
            w->buf[1] = 0;
            break;
        }
        if (s->trigger != 4) {
            break;
        }
    }
    w->buf[idx] = 0;
    if (fldLocation.sndEventSoundOn && !evtStartScriptsFlagB && dbgGetEditorExitId()) {
        if (sysPadCheckTrigger(0x2000)) {
            dbgEditorRequestExit();
        }
        evtStartScriptsFlagB = 1;
    }
    dbgClearEditorExitId();
    w->workBufIndex ^= 1;
    return started;
}
#else
INCLUDE_ASM(evtStartScripts);
#endif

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

#ifdef NON_MATCHING
/* 10 of 15 words differ: retest */
void evtClearStartScriptsFlagCalc(s32 a1)
{
  struct evtInitFadeWorkB_tag *next;
  next = evtFadeWork->head1[a1].next;
  if (next)
  {
    for (next->flag = 0; ; next->flag = 0)
    {
      next = next->next;
      if (!next)
        break;
    }
  }
}
#else
INCLUDE_ASM(evtClearStartScriptsFlagCalc);
#endif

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
s32 evtGetFadeWorkProcB(evtInitFadeWorkB_t *seg, SVECTOR *pos)
{
    SVECTOR *start = &seg->p0->pos;
    SVECTOR *end = &seg->p1->pos;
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

#ifdef NON_MATCHING
/* 399 of 398 words differ: full C, goto flow untangled to corner3/corner4/segment checks; frame 96 vs 112, retail keeps more saved regs, all words shifted */
s32 fldObjCheckHitInRangeProc(s16 *a1, s16 *a2, s16 *a3, s16 *a4, u16 *a5, s32 a6)
{
    s32 ang;
    s32 sn;
    s32 cs;
    s32 sn2;
    s32 cs2;
    s32 y;
    s16 va1;
    s16 ua1;
    s16 va2;
    s16 ua2;
    s16 len;
    s32 dx1;
    s32 dz1;
    s32 dx2;
    s32 dz2;
    s32 r;
    s32 t;
    s32 diff;
    s32 side;

    ang = ratan2(a4[0] - a3[0], a4[2] - a3[2]) - 1024;
    sn = rsin(ang);
    cs = rcos(ang);
    sn2 = rsin(-ang);
    cs2 = rcos(-ang);
    y = a1[1];
    va2 = ((cs * (a2[2] - a3[2])) >> 12) + ((sn * (a2[0] - a3[0])) >> 12);
    len = ((cs * (a4[0] - a3[0])) >> 12) - ((sn * (a4[2] - a3[2])) >> 12);
    va1 = ((cs * (a1[2] - a3[2])) >> 12) + ((sn * (a1[0] - a3[0])) >> 12);
    ua1 = ((cs * (a1[0] - a3[0])) >> 12) - ((sn * (a1[2] - a3[2])) >> 12);
    ua2 = ((cs * (a2[0] - a3[0])) >> 12) - ((sn * (a2[2] - a3[2])) >> 12);

    if (a6 == 0 || (a6 == 1 && va1 < 0)) {
        if (ua1 <= 0) {
            dz1 = a3[2] - a1[2];
            dx1 = a3[0] - a1[0];
            dx2 = a3[0] - a2[0];
            dz2 = a3[2] - a2[2];
            if (SquareRoot0(dz1 * dz1 + dx1 * dx1) < 31 || SquareRoot0(dz2 * dz2 + dx2 * dx2) < 31) {
                r = (ratan2(dx2, dz2) + 1024) % 4096;
                t = r - (ratan2(dx1, dz1) + 1024) % 4096;
                if (t >= -54 && t <= 54) {
                    if (t > 0) {
                        r += 55;
                    } else {
                        r -= 55;
                    }
                }
                a5[0] = ((34 * rcos(-r)) >> 12) + a3[0];
                a5[1] = a1[1];
                a5[2] = ((34 * rsin(-r)) >> 12) + a3[2];
                return 1;
            }
        }
        if (ua2 >= len) {
            dz1 = a4[2] - a1[2];
            dx1 = a4[0] - a1[0];
            dz2 = a4[2] - a2[2];
            dx2 = a4[0] - a2[0];
            if (SquareRoot0(dz1 * dz1 + dx1 * dx1) < 31 || SquareRoot0(dz2 * dz2 + dx2 * dx2) < 31) {
                t = ratan2(dx2, dz2);
                diff = t - ratan2(dx1, dz1);
                r = t + 1024;
                if (diff >= -54 && diff <= 54) {
                    if (diff > 0) {
                        r = t + 1079;
                    } else {
                        r = t + 969;
                    }
                }
                a5[0] = ((34 * rcos(-r)) >> 12) + a4[0];
                a5[1] = a1[1];
                a5[2] = ((34 * rsin(-r)) >> 12) + a4[2];
                return 1;
            }
        }
    }

    if ((va1 >= -32 && va1 <= 32 && ua1 >= 0 && len >= ua1)
        || (va2 >= -32 && va2 <= 32 && ua2 >= 0 && len >= ua2)) {
        side = (va1 < 0) ? -36 : 36;
        diff = va2 - va1;
        if (diff != 0) {
            t = ((side - va1) << 12) / diff;
            if (t <= 4096) {
                if (a6 == 1 && va1 >= 0) {
                    side = -side;
                }
                if (t == 0 && sysPadCheckHeld(0x4000)) {
                    if (len / 2 >= ua2) {
                        ua2 -= 4;
                    } else {
                        ua2 += 4;
                    }
                }
                goto out;
            }
        }
        if (a6 == 1 && va1 >= 0) {
            side = -side;
        }
    out:
        a5[1] = y;
        a5[2] = ((side * cs2) >> 12) + ((sn2 * ua2) >> 12) + a3[2];
        a5[0] = ((cs2 * ua2) >> 12) - ((side * sn2) >> 12) + a3[0];
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM(fldObjCheckHitInRangeProc);
#endif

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

#ifdef NON_MATCHING
/* 3 of 8 words differ: store order only (target 4,1,2 ours 2,4,1); tried source orders and chained assignment */
void fldCreateCharaObjSet(fldCreateCharaObjWork_t *a1)
{
    a1->script = -1;
    a1->flagA = 3;
    a1->flagB = 0;
    a1->triggerMask = 0;
    a1->active = 0;
}
#else
INCLUDE_ASM(fldCreateCharaObjSet);
#endif

#ifdef NON_MATCHING
/* 84 of 87 words differ: retest */
s32 fldObjCheckHitInRangeProcC(s16 *a1, u8 a2, s32 a3)
{
    evtInitFadeWorkB_t *next;
    evtFadeWork_t *fade;
    s32 n;
    s32 idx;
    s32 pri;

    for (next = evtFadeWork->head1[a3].next; next != NULL; next = next->next) {
        if (next->flag == 0 && evtGetFadeWorkProcB(next, (SVECTOR *)a1)) {
            break;
        }
    }
    if (next == NULL) {
        return 0;
    }
    fade = evtFadeWork;
    if (a2 != 255) {
        n = fade->buf[fade->workBufIndex];
        if ((&next->d8 != NULL) && ((next->d8.w[0].b[1] >> a2) & 1) && next->d8.w[0].b[2]) {
            pri = next->d8.w[0].b[0];
            if (pri != 255 && pri < scrSetProcFlagGet() && n != 3) {
                idx = fade->workBufIndex;
                fade->buf[idx] = n + 1;
                fade->scriptsPtr[idx][n] = &next->d8;
                fade->scriptsBuf[idx][n] = next;
            }
        }
    }
    next->flag = 1;
    return (s32)next;
}
#else
INCLUDE_ASM(fldObjCheckHitInRangeProcC);
#endif

#ifdef NON_MATCHING
/* 65 of 182 words differ: retest */
s32 dbgEditorMoveCharaRunTableProcId0(s16 *a1, s16 *a2, u16 *a3, u8 a4, s32 a5)
{
    evtInitFadeWorkB_t *seg;
    evtFadeWork_t *work;
    s16 *p0;
    s16 *p1;
    s32 minX;
    s32 maxX;
    s32 minZ;
    s32 maxZ;
    s32 y;
    s32 n;
    s32 id;
    evtFadePair_t *script;

    for (seg = evtFadeWork->head1[a5].next; seg != NULL; seg = seg->next) {
        if (seg->flag) {
            continue;
        }
        p0 = seg->p0->d0.w[0].h;
        p1 = seg->p1->d0.w[0].h;
        if (p0[0] <= p1[0]) {
            minX = (s16)(p0[0] - 32);
            maxX = (s16)(p1[0] + 32);
        } else {
            minX = (s16)(p1[0] - 32);
            maxX = (s16)(p0[0] + 32);
        }
        if (p0[2] <= p1[2]) {
            minZ = (s16)(p0[2] - 64);
            maxZ = (s16)(p1[2] + 64);
        } else {
            minZ = (s16)(p1[2] - 64);
            maxZ = (s16)(p0[2] + 64);
        }
        if (!(((a1[0] >= minX && a1[0] <= maxX) || (a2[0] >= minX && a2[0] <= maxX)) && a1[2] >= minZ && a1[2] <= maxZ)
            && !(a1[0] >= minX && a1[0] <= maxX && a2[2] >= minZ && a2[2] <= maxZ)
            && !(a2[0] >= minX && a2[0] <= maxX && a2[2] >= minZ && a2[2] <= maxZ)) {
            continue;
        }
        y = a2[1];
        if (p0[1] < y || y < p0[1] - 170 || p1[1] < y || y < p1[1] - 170) {
            continue;
        }
        if (!fldObjCheckHitInRangeProc(a1, a2, p0, p1, a3, 0)) {
            continue;
        }
        work = evtFadeWork;
        n = work->buf[work->workBufIndex];
        script = &seg->d8;
        if (script != NULL && ((script->w[0].b[1] >> a4) & 1) && script->w[0].b[2]) {
            id = script->w[0].b[0];
            if (id != 255 && id < scrSetProcFlagGet() && n != 3) {
                work->buf[work->workBufIndex] = n + 1;
                work->scriptsPtr[work->workBufIndex][n] = script;
                work->scriptsBuf[work->workBufIndex][n] = seg;
            }
        }
        seg->flag = 1;
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM(dbgEditorMoveCharaRunTableProcId0);
#endif

#ifdef NON_MATCHING
/* 92 of 99 words differ: same tail as fldObjCheckHitInRangeProcC; 92 off, retail computes head2[a3] offset before loading evtFadeWork, loop shape untried (do-while) */
s32 dbgEditorMoveCharaProc(SVECTOR *a1, u8 a2, s32 a3)
{
    evtInitFadeWorkC_t *next;
    evtInitFadeWork_t *p0;
    evtFadeWork_t *fade;
    s32 dx;
    s32 dz;
    s32 n;
    s32 idx;
    s32 pri;

    for (next = evtFadeWork->head2[a3].next; next != NULL; next = next->next) {
        if (next->flag != 0) {
            continue;
        }
        p0 = next->p0;
        if (p0->pos.vy < a1->vy || a1->vy < p0->pos.vy - 170) {
            continue;
        }
        dz = a1->vz - p0->pos.vz;
        dx = a1->vx - p0->pos.vx;
        if (SquareRoot0(dz * dz + dx * dx) < next->radius + 32) {
            break;
        }
    }
    if (next == NULL) {
        return 0;
    }
    fade = evtFadeWork;
    if (a2 != 255) {
        n = fade->buf[fade->workBufIndex];
        if ((&next->d8 != NULL) && ((next->d8.w[0].b[1] >> a2) & 1) && next->d8.w[0].b[2]) {
            pri = next->d8.w[0].b[0];
            if (pri != 255 && pri < scrSetProcFlagGet() && n != 3) {
                idx = fade->workBufIndex;
                fade->buf[idx] = n + 1;
                fade->scriptsPtr[idx][n] = (evtStartScriptsWork_t *)&next->d8;
                fade->scriptsBuf[idx][n] = (s32)next;
            }
        }
    }
    next->flag = 1;
    return (s32)next;
}
#else
INCLUDE_ASM(dbgEditorMoveCharaProc);
#endif

#ifdef NON_MATCHING
/* 229 of 249 words differ: retest */
s32 dbgEditorMoveCharaRunTableProcId2(s16 *a1, s16 *a2, u16 *a3, u8 a4, s32 a5)
{
    evtInitFadeWorkC_t *seg;
    evtFadeWork_t *work;
    evtFadePair_t *script;
    evtInitFadeWork_t *p0;
    s32 radius;
    s32 x;
    s32 z;
    s32 y;
    s32 minX;
    s32 maxX;
    s32 minZ;
    s32 maxZ;
    s32 dx0;
    s32 dz0;
    s32 dx1;
    s32 dz1;
    s32 ang;
    s32 diff;
    s32 rot;
    s32 n;
    s32 id;

    for (seg = evtFadeWork->head2[a5].next; seg != NULL; seg = seg->next) {
        if (seg->flag) {
            continue;
        }
        p0 = seg->p0;
        radius = seg->radius;
        x = p0->pos.vx;
        z = p0->pos.vz;
        y = p0->pos.vy;
        minX = (s16)(x + radius);
        maxX = (s16)(x - radius);
        if ((s16)(minX + 32) >= (s16)(maxX - 32)) {
            minX = (s16)(maxX - 64);
            maxX = (s16)(x + radius + 64);
        }
        if ((s16)(radius + z + 32) < (s16)(z - radius - 32)) {
            minZ = (s16)(radius + z - 32);
            maxZ = (s16)(z - radius + 32);
        } else {
            minZ = (s16)(z - radius - 96);
            maxZ = (s16)(radius + z + 96);
        }
        if (!(((a1[0] >= minX && a1[0] <= maxX) || (a2[0] >= minX && a2[0] <= maxX)) && a1[2] >= minZ && a1[2] <= maxZ)
            && !(a1[0] >= minX && a1[0] <= maxX && a2[2] >= minZ && a2[2] <= maxZ)
            && !(a2[0] >= minX && a2[0] <= maxX && a2[2] >= minZ && a2[2] <= maxZ)) {
            continue;
        }
        if (y < a2[1] || a2[1] < y - 170) {
            continue;
        }
        dz0 = z - a1[2];
        dx0 = x - a1[0];
        dx1 = x - a2[0];
        dz1 = z - a2[2];
        if (SquareRoot0(dz0 * dz0 + dx0 * dx0) >= radius + 31 && SquareRoot0(dz1 * dz1 + dx1 * dx1) >= radius + 31) {
            continue;
        }
        ang = ratan2(dx1, dz1);
        diff = ang - ratan2(dx0, dz0);
        if ((u32)(diff + 11) < 0x17) {
            rot = ang + 1012;
            if (diff > 0) {
                rot = ang + 1036;
            }
            rot = -rot;
        } else {
            rot = -(ang + 1024);
        }
        a3[2] = ((rsin(rot) * (radius + 33)) >> 12) + z;
        a3[0] = ((rcos(rot) * (radius + 33)) >> 12) + x;
        a3[1] = a1[1];
        work = evtFadeWork;
        n = work->buf[work->workBufIndex];
        script = &seg->d8;
        if (script != NULL && ((script->w[0].b[1] >> a4) & 1) && script->w[0].b[2]) {
            id = script->w[0].b[0];
            if (id != 255 && id < scrSetProcFlagGet() && n != 3) {
                work->buf[work->workBufIndex] = n + 1;
                work->scriptsPtr[work->workBufIndex][n] = script;
                work->scriptsBuf[work->workBufIndex][n] = seg;
            }
        }
        seg->flag = 1;
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM(dbgEditorMoveCharaRunTableProcId2);
#endif

#ifdef NON_MATCHING
/* 268 of 268 words differ: retest */
evtInitFadeWorkD_t *fldObjCheckHitInRangeUpdate(SVECTOR *pos, u8 mask, s32 group)
{
    evtInitFadeWork_t a;
    evtInitFadeWork_t b;
    evtInitFadeWorkB_t seg = { &a, &b };
    evtInitFadeWorkD_t *next;
    evtInitFadeWork_t *p;
    evtFadeWork_t *fade;
    evtStartScriptsWorkB_t *script;
    s32 w;
    s32 d;
    s32 n;
    s32 pri;
    s32 idx;

    for (next = evtFadeWork->head3[group].next; next != NULL; next = next->next) {
        if (next->flag) {
            continue;
        }
        p = next->p0;
        w = next->d4.h[0];
        d = next->d4.h[1];
        if (p->pos.vy < pos->vy || pos->vy < p->pos.vy - 170) {
            continue;
        }
        if (pos->vx < p->pos.vx - 32 || p->pos.vx + w + 32 < pos->vx) {
            continue;
        }
        if (pos->vz < p->pos.vz - 32 || p->pos.vz + d + 32 < pos->vz) {
            continue;
        }
        a.d0.w[0] = p->d0.w[0];
        a.d0.w[1] = p->d0.w[1];
        b.d0.w[0] = p->d0.w[0];
        b.d0.w[1] = p->d0.w[1];
        b.d0.w[0].h[0] += w;
        if (evtGetFadeWorkProcB(&seg, pos)) {
            break;
        }
        a.d0.w[0].h[0] += w;
        b.d0.w[1].h[0] += d;
        if (evtGetFadeWorkProcB(&seg, pos)) {
            break;
        }
        a.d0.w[1].h[0] += d;
        b.d0.w[0].h[0] -= w;
        if (evtGetFadeWorkProcB(&seg, pos)) {
            break;
        }
        a.d0.w[0].h[0] -= w;
        b.d0.w[1].h[0] -= d;
        if (evtGetFadeWorkProcB(&seg, pos)) {
            break;
        }
        if (pos->vx >= p->pos.vx && p->pos.vz >= pos->vz && pos->vx >= w + p->pos.vx
            && d + p->pos.vz >= pos->vz) {
            break;
        }
    }
    if (next == NULL) {
        return NULL;
    }
    fade = evtFadeWork;
    if (mask != 255) {
        script = &next->d8;
        n = fade->buf[fade->workBufIndex];
        if (script != NULL && ((script->b[1] >> mask) & 1) && script->b[2]) {
            pri = script->b[0];
            if (pri != 255 && pri < scrSetProcFlagGet() && n != 3) {
                idx = fade->workBufIndex;
                fade->buf[idx] = n + 1;
                fade->scriptsPtr[idx][n] = script;
                fade->scriptsBuf[idx][n] = next;
            }
        }
    }
    next->flag = 1;
    return next;
}
#else
INCLUDE_ASM(fldObjCheckHitInRangeUpdate);
#endif

#ifdef NON_MATCHING
/* 203 of 216 words differ: retest */
s32 dbgEditorMoveCharaRunTableProcId4(s16 *a1, s16 *a2, u16 *a3, u8 a4, s32 a5)
{
    evtInitFadeWorkD_t *rect;
    evtFadeWork_t *work;
    s16 pts[8][4];
    s16 (*e)[4];
    s16 x0;
    s16 x1;
    s32 y;
    s32 z0;
    s32 z1;
    s32 minX;
    s32 maxX;
    s32 minZ;
    s32 maxZ;
    s32 ay;
    s32 n;
    s32 id;
    evtFadePair_t *script;

    for (rect = evtFadeWork->head3[a5].next; rect != NULL; rect = rect->next) {
        if (rect->flag) {
            continue;
        }
        x0 = rect->p0->pos.vx;
        z0 = rect->p0->pos.vz;
        y = rect->p0->pos.vy;
        x1 = x0 + rect->d4.h[0];
        z1 = (s16)(z0 + rect->d4.h[1]);
        if (x0 <= x1) {
            minX = (s16)(x0 - 32);
            maxX = (s16)(x1 + 32);
        } else {
            minX = (s16)(x1 - 32);
            maxX = (s16)(x0 + 32);
        }
        if (z0 <= z1) {
            minZ = (s16)(z0 - 64);
            maxZ = (s16)(z1 + 64);
        } else {
            minZ = (s16)(z1 - 64);
            maxZ = (s16)(z0 + 64);
        }
        if (!(((a1[0] >= minX && a1[0] <= maxX) || (a2[0] >= minX && a2[0] <= maxX)) && a1[2] >= minZ && a1[2] <= maxZ)
            && !(a1[0] >= minX && a1[0] <= maxX && a2[2] >= minZ && a2[2] <= maxZ)
            && !(a2[0] >= minX && a2[0] <= maxX && a2[2] >= minZ && a2[2] <= maxZ)) {
            continue;
        }
        ay = a2[1];
        if (y < ay || ay < y - 170) {
            continue;
        }
        pts[0][0] = x0; pts[0][1] = y; pts[0][2] = z0;
        pts[1][0] = x1; pts[1][1] = y; pts[1][2] = z0;
        pts[2][0] = x1; pts[2][1] = y; pts[2][2] = z0;
        pts[3][0] = x1; pts[3][1] = y; pts[3][2] = z1;
        pts[4][0] = x1; pts[4][1] = y; pts[4][2] = z1;
        pts[5][0] = x0; pts[5][1] = y; pts[5][2] = z1;
        pts[6][0] = x0; pts[6][1] = y; pts[6][2] = z1;
        pts[7][0] = x0; pts[7][1] = y; pts[7][2] = z0;
        for (e = pts; e != &pts[8]; e += 2) {
            if (!fldObjCheckHitInRangeProc(a1, a2, e[0], e[1], a3, 1)) {
                continue;
            }
            work = evtFadeWork;
            n = work->buf[work->workBufIndex];
            script = &rect->d8;
            if (script != NULL && ((script->w[0].b[1] >> a4) & 1) && script->w[0].b[2]) {
                id = script->w[0].b[0];
                if (id != 255 && id < scrSetProcFlagGet() && n != 3) {
                    work->buf[work->workBufIndex] = n + 1;
                    work->scriptsPtr[work->workBufIndex][n] = script;
                    work->scriptsBuf[work->workBufIndex][n] = rect;
                }
            }
            rect->flag = 1;
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM(dbgEditorMoveCharaRunTableProcId4);
#endif

#ifdef NON_MATCHING
/* 454 of 454 words differ: draft from pseudocode, whole function off by size (398 vs 454 words); no tuning */
s16 sysRequestClearProc(s16 *a1, u8 a2, s32 a3)
{
    evtFadeWork_t *work;
    evtInitFadeWorkE_t *next;
    evtInitFadeWorkE_t *obj;
    evtFadePair_t *p_d10;
    SVECTOR *pa;
    SVECTOR *pb;
    u32 pos;
    u32 quad[4];
    u32 tri[4];
    s32 sub[4];
    s32 sub2[4];
    s32 normal[4];
    s32 list;
    s32 count;
    s32 total;
    s32 idx;
    s32 i;
    s32 h;
    s32 bestH;
    s32 diff;
    s32 bx;
    s32 by;
    s32 bz;
    s32 slot;
    s32 buf;
    s32 ok;
    s32 edgeA[3] = { 3, 0, 2 };
    s32 edgeB[3] = { 2, 3, 0 };

    work = evtFadeWork;
    work->count = 0;
    total = 0;
    pos = (a1[2] << 16) | (u16)a1[0];
    for (list = 0; list < 2; list++) {
        next = work->head4[list].next;
        count = work->count;
        while (next != NULL && count < 8) {
            for (i = 0; i < 4; i++) {
                quad[i] = (next->p[i]->pos.vz << 16) | (u16)next->p[i]->pos.vx;
            }
            ok = 1;
            for (i = 1; i <= 4; i++) {
                if (NormalClip(quad[i % 4], quad[i - 1], pos) < 0) {
                    ok = 0;
                    break;
                }
            }
            if (!ok) {
                ok = 1;
                for (i = 1; i <= 4; i++) {
                    if (NormalClip(quad[i % 4], pos, quad[i - 1]) < 0) {
                        ok = 0;
                        break;
                    }
                }
            }
            if (ok) {
                work->charaObjPtr[count++] = next;
            }
            next = next->next;
        }
        work->count = count;
        total += count;
    }
    if (total == 0) {
        return -a1[1];
    }

    obj = NULL;
    p_d10 = NULL;
    bestH = -1;
    for (idx = 0; idx < work->count; idx++) {
        obj = work->charaObjPtr[idx];
        for (i = 0; i < 4; i++) {
            tri[i] = (obj->p[i]->pos.vz << 16) | (u16)obj->p[i]->pos.vx;
        }
        bx = obj->p[0]->pos.vx;
        by = obj->p[0]->pos.vy;
        bz = obj->p[0]->pos.vz;
        pa = &obj->p[1]->pos;
        pb = &obj->p[2]->pos;
        ok = 1;
        for (i = 1; i <= 3; i++) {
            if (NormalClip(tri[i % 3], tri[i - 1], pos) < 0) {
                ok = 0;
                break;
            }
        }
        if (!ok) {
            ok = 1;
            for (i = 1; i <= 3; i++) {
                if (NormalClip(tri[i % 3], pos, tri[i - 1]) < 0) {
                    ok = 0;
                    break;
                }
            }
            if (ok) {
                pa = &obj->p[2]->pos;
                pb = &obj->p[1]->pos;
            } else {
                ok = 1;
                for (i = 1; i <= 3; i++) {
                    if (NormalClip(tri[edgeA[i - 1]], tri[edgeB[i - 1]], pos) < 0) {
                        ok = 0;
                        break;
                    }
                }
                if (ok) {
                    pa = &obj->p[3]->pos;
                    pb = &obj->p[2]->pos;
                } else {
                    ok = 1;
                    for (i = 1; i <= 3; i++) {
                        if (NormalClip(tri[edgeA[i - 1]], pos, tri[edgeB[i - 1]]) < 0) {
                            ok = 0;
                            break;
                        }
                    }
                    if (ok) {
                        pa = &obj->p[2]->pos;
                        pb = &obj->p[3]->pos;
                    }
                }
            }
        }
        sub[0] = pa->vx - bx;
        sub[1] = pa->vy - by;
        sub[2] = pa->vz - bz;
        sub2[0] = pb->vx - bx;
        sub2[1] = pb->vy - by;
        sub2[2] = pb->vz - bz;
        OuterProduct0(sub, sub2, normal);
        if (normal[1] != 0) {
            h = (by * normal[1] + bx * normal[0] + bz * normal[2] - normal[0] * a1[0] - normal[2] * a1[2]) / normal[1];
        }
        diff = a1[1] - h;
        if (diff < 0) {
            diff = -diff;
        }
        if (diff < 170 && h < bestH) {
            p_d10 = &obj->d10;
            bestH = h;
        }
    }
    if (a3 != 0 && p_d10 != NULL) {
        slot = work->workBufIndex;
        buf = work->buf[slot];
        if (((p_d10->w[0].b[1] >> a2) & 1) && p_d10->w[0].b[2] != 0 && p_d10->w[0].b[0] != 255 && p_d10->w[0].b[0] < scrSetProcFlagGet() && buf != 3) {
            work->buf[slot] = buf + 1;
            work->scriptsBuf[slot][buf] = obj;
            work->scriptsPtr[slot][buf] = p_d10;
        }
    }
    return bestH - a1[1];
}
#else
INCLUDE_ASM(sysRequestClearProc);
#endif

#ifdef NON_MATCHING
/* 62 of 92 words differ: retest */
evtInitFadeWorkF_t *dbgEditorMoveCharaProcB(SVECTOR *a1, u8 a2, s32 a3, s32 a4)
{
    evtInitFadeWorkF_t *node;
    evtInitFadeWork_t *p;
    evtFadePair_t *scr;
    evtFadeWork_t *work;
    s32 count;
    s32 dz;
    s32 dx;
    s32 dist;

    for (node = evtFadeWork->head5[a3].next; node != NULL; node = node->next) {
        p = node->p0;
        if (p->pos.vy < a1->vy || a1->vy < p->pos.vy - 170)
            continue;
        dz = a1->vz - p->pos.vz;
        dx = a1->vx - p->pos.vx;
        dist = SquareRoot0(dz * dz + dx * dx);
        if (node->radius >= dist)
            break;
    }
    if (node == NULL)
        return NULL;
    node->d8.w[1].b[2] = a4;
    scr = &node->d8;
    work = evtFadeWork;
    count = work->buf[work->workBufIndex];
    if (scr != NULL && ((scr->w[0].b[1] >> a2) & 1) && scr->w[0].b[2] && scr->w[0].b[0] != 255
        && scr->w[0].b[0] < scrSetProcFlagGet() && count != 3) {
        work->buf[work->workBufIndex] = count + 1;
        work->scriptsPtr[work->workBufIndex][count] = (evtStartScriptsWork_t *)scr;
        work->scriptsBuf[work->workBufIndex][count] = (s32)node;
    }
    return node;
}
#else
INCLUDE_ASM(dbgEditorMoveCharaProcB);
#endif

INCLUDE_ASM(dbgEditorMoveCharaProcC);

#ifdef NON_MATCHING
/* 2 of 7 words differ: store order only; args,subKind,exitDisabled,kind gives 2 off; target order subKind,kind,exitDisabled,args */
void sysRequestClear(void)
{
    sysRequestKind.args = 0;
    sysRequestKind.subKind = 0;
    sysRequestKind.exitDisabled = 0;
    sysRequestKind.kind = 0;
}
#else
INCLUDE_ASM(sysRequestClear);
#endif

INCLUDE_ASM(sysRequestField);
INCLUDE_ASM(sysRequestMode3);

void mapRequestExitSet(s32 a1, s32 a2)
{
    sysRequestKind.kind = 17;
}

void sysSetRequestArgs(s32 a1)
{
  sysRequestKind.args = a1;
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

void fldRequestShopProc(void)
{
    if (sysRequestKind.subKind == 14) {
        if (!sysRequestKind.shopDone && shopFacilityMain(0) == 2) {
            sysRequestKind.shopDone = 1;
            if (!shopGetReturnModeCalc()) {
                sysRequestKind.subKind = 0;
                *sysRequestKind.shopMode = 3;
            }
        }
    }
}

void sysRequestCasino(void)
{
    sysRequestKind.kind = 10;
}

INCLUDE_ASM(sysRequestCasinoSet);

void eflwDisableExitMap(void)
{
    sysRequestKind.exitDisabled = 1;
}

INCLUDE_ASM(eflwRequestExitMap);
INCLUDE_ASM(eflwGetBranchEntry);
INCLUDE_ASM(sysRunRequest);
INCLUDE_ASM(evtInitScriptWork);
