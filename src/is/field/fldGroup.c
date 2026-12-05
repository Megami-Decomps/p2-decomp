#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "contact/comCmd.h"
#include "debug/dbgModelMenu.h"
#include "dungeon/cmbMap.h"
#include "effect/efcBufu.h"
#include "effect/efcEclipseMirror.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcPegasusStrike.h"
#include "effect/efcRagnarok.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcStagnantAir.h"
#include "effect/efcSummonGuards.h"
#include "event/eflwBranchFunc.h"
#include "event/evtModelList.h"
#include "event/evtScript.h"
#include "facility/fclPersona.h"
#include "field/fldCamera.h"
#include "field/fldCityMap.h"
#include "field/fldGroup.h"
#include "field/fldMain.h"
#include "field/fldQuest.h"
#include "gte/gteMatrix.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/menuPartyStatus.h"
#include "menu/mmpAnalyzeMember.h"
#include "section/bss_0001.h"
#include "shop/shopMain.h"
#include "sound/sndControl.h"
#include "status/stsStatus.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"
#include "field/fldChara.h"

static inline void fldResetGroupImages(fldGroupWork_t *data, s16 y, s16 x)
{
    fldGroupPictures_t *pic;
    fldGroupClut_t *clut;
    fldGroupBlitWork_t *fade;
    s32 i;
    s16 baseY = y;
    s16 baseX = x;
    u16 picX;

    picX = baseX;
    pic = data->pictures;
    i = 2;
    do {
        i--;
        pic->x = picX;
        picX += 160;
        pic->id = -1;
        pic->value = 0;
        pic->y = baseY;
        pic++;
    } while (i);
    clut = data->cluts;
    i = 0;
    do {
        clut->x = baseX + ((i / 8) << 8);
        clut->y = baseY + i % 8 + 240;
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
}

static inline void evtRunFadeSetSlot(evtRunFadeWork_t *fade, fldFadeSetTargetWork_t *target, s32 slot)
{
    target->r[slot] = fade->colorR;
    target->g[slot] = fade->colorG;
    target->b[slot] = fade->colorB;
    *fade->fadeStatus = 3;
    if (fade->hold) {
        target->flags |= 4;
    }
}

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

void fldFadeSetParamsProc(s32 frames)
{
    drawFadeSetParams(0, 255, frames, 0x21);
}

INCLUDE_DATA(fldFadeSetParamsValueB);

#ifdef NON_MATCHING
/* 23 of 25 words differ: proto per proof row */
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

INCLUDE_DATA(lit_JtblFuncIs088e17e8_08bfe470);

INCLUDE_ASM(fldFadeSetTargetProc);
INCLUDE_DATA(evtFadeFrames);
INCLUDE_DATA(evtFadeState);
INCLUDE_DATA(fldFadeSetParamsPtrC);
INCLUDE_DATA(fldFadeSetParamsPtrD);

#ifdef NON_MATCHING
/* RGB division/store scheduling (8 words differ) */
void fldFadeSetTarget(s32 index, s32 color, s16 state, s32 speed, u8 *status)
{
    s32 r = color & 0xFF;
    s32 g = ((u32)color >> 8) & 0xFF;
    u8 *curB;
    s32 b = ((u32)color >> 16) & 0xFF;
    fldFadeSetTargetWork_t *target = fldFadeSetParamsPtrD->target;
    evtRunFadeWork_t *old = target->fade[index];
    u8 *curR = &target->r[index];
    u8 *curG = &target->g[index];
    evtRunFadeWork_t *fade;
    s32 dr, dg, db;
    s32 rr, rg, rb;
    s32 ar, ag, ab;
    s32 distance;
    s32 frames;

    curB = &target->b[index];
    if (old != NULL) {
        *old->fadeStatus = 3;
    } else {
        target->fade[index] = &fldFadeSetParamsPtrC->fadeWork[index];
    }
    fade = target->fade[index];
    if ((u32)*curR == (u32)r && (u32)*curG == (u32)g && (u32)*curB == (u32)b) {
        target->fade[index] = NULL;
        *status = 3;
        return;
    }

    fade->hold = state;
    dr = r - *curR;
    dg = g - *curG;
    db = b - *curB;
    ar = dr > -dr ? dr : -dr;
    ag = dg > -dg ? dg : -dg;
    ab = db > -db ? db : -db;
    fade->frames = speed * 2;
    distance = (u32)evtInitObjPoolCalcB(ar, ag, ab) << 12;
    frames = distance / fade->frames;
    fade->frameStep = distance;
    dr *= 4096;
    dg *= 4096;
    db *= 4096;
    rr = dr / frames;
    rg = dg / frames;
    rb = db / frames;
    fade->stepR = rr;
    fade->stepG = rg;
    fade->stepB = rb;
    if (index == 0) {
        evtFadeState = state;
        evtFadeFrames = frames;
        fldFadeSetTargetProc(fldFadeSetParamsValueB);
    }
    fade->colorR = r;
    fade->colorG = g;
    fade->colorB = b;
    fade->curR = *curR << 12;
    fade->curG = *curG << 12;
    fade->curB = *curB << 12;
    *status = 2;
    fade->fadeStatus = status;
}
#else
INCLUDE_ASM(fldFadeSetTarget);
#endif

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
        evtRunFadeSetSlot(fade, target, 0);
        fade = target->fade[1];
        target->fade[0] = NULL;
    } else {
        fade = target->fade[1];
    }
    if (fade != NULL) {
        evtRunFadeSetSlot(fade, target, 1);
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

INCLUDE_DATA(fldGroupData);
INCLUDE_DATA(fldGroupWork);

void fldInitGroupWork(fldGroupWork_t *work, u32 *ot, s32 depth, s16 x, s16 y)
{
    fldGroupWork_t *data;

    fldGroupData = work;
    fldGroupWork = work;
    work->free = evtPoolInit(work->nodes, 0x38, 0x1C);
    data = fldGroupData;
    work->head = NULL;
    work->tail = (fldGroupDeleteWork_t *)work;
    fldResetGroupImages(data, (s32)y, (s32)x);
    work->ot = ot;
    work->otEnd = &ot[depth];
}

INCLUDE_ASM(fldGroupFind);
INCLUDE_ASM(fldGroupLoad);
INCLUDE_ASM(fldGroupLoadLoad);
INCLUDE_ASM(fldGroupSetProc);
INCLUDE_ASM(fldGroupSet);
INCLUDE_ASM(fldGroupDelete);
INCLUDE_ASM(fldGroupBlit);

INCLUDE_DATA(lit_Fm36_08c128a8);
INCLUDE_DATA(lit_Fm20_08c128ac);
INCLUDE_DATA(lit_F552_08c128b0);
INCLUDE_DATA(lit_F312_08c128b4);
INCLUDE_DATA(lit_InitFuncIs088e245c_08c128b8);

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

INCLUDE_DATA(fldSpriteWork);
INCLUDE_DATA(fldSpriteWorkPtr);

void fldSpriteInitWork(fldSpriteList_t *list)
{
    fldSpriteWorkPtr = list;
    fldSpriteWork = list;
    list->free = evtPoolInit(list + 1, 0x100u, 32);
    list->head = NULL;
    list->tail = (fldSpriteAllLocal_t *)list;
}

void fldSpriteDrawAll(void)
{
    fldSpriteList_t *list;
    fldSpriteAllLocal_t *prev;
    fldSpriteAllLocal_t *cur;
    s32 x;
    s32 y;
    s32 alpha;
    s32 scaled;

    list = fldSpriteWork;
    cur = list->head;
    prev = (fldSpriteAllLocal_t *)list;
    while (cur != NULL) {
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
                scaled = 100;
            } else if (alpha < 0) {
                scaled = 0;
            } else {
                scaled = alpha;
            }
            scaled *= 229;
            drawCmdCreateSpriteDstAlpha(0xC1, 0x96, ((u32)(scaled / 100) << 24) | 0xFFFFFF,
                                        0.0f, 0.0f, 18.0f, 18.0f, x, y);
        }
        if (cur->flags & 4) {
            evtPoolFree(&cur, &list->tail, &list->free, prev, sizeof(fldSpriteAllLocal_t));
        }
        prev = cur;
        cur = cur->local;
    }
}

INCLUDE_ASM(fldSpriteFind);

#ifdef NON_MATCHING
/* load/store scheduling in both initialization paths (28 aligned differences) */
fldSpriteAllLocal_t *fldSpriteSet(s32 id, s16 x, s16 y, s16 width, s16 height,
                                  s16 u, s16 v, u16 a8, u16 a9, u32 color, s32 a11, s32 a12)
{
    s16 key = id;
    fldSpriteList_t *list = fldSpriteWork;
    fldSpriteAllLocal_t **tail = &list->tail;
    fldSpriteAllLocal_t *cur;
    fldSpriteAllLocal_t *last;

    for (cur = list->head; cur != NULL; cur = cur->local) {
        if ((s8)cur->set.value == key) {
            goto setup;
        }
    }

    last = *tail;
    last->local = evtPoolAlloc(1, &list->free, sizeof(*cur));
    cur = (*tail)->local;
    *tail = cur;
    cur->local = NULL;
    cur = *tail;

setup:
    cur->set.value = id;
    cur->set.flag = 1;
    cur->set.valueC = a12;
    cur->set.valueB = a11;
    cur->set.valueH = color;
    cur->set.valueI = color >> 8;
    cur->set.valueJ = color >> 16;
    cur->set.valueE = y;
    cur->set.valueF = width;
    cur->set.valueG = height;
    cur->set.valueN = a8;
    cur->set.valueM = a9;
    cur->set.valueD = x;
    cur->set.valueK = u;
    cur->set.valueL = v;
    return cur;
}
#else
INCLUDE_ASM(fldSpriteSet);
#endif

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

INCLUDE_DATA(evtStartScriptsFlagB);
INCLUDE_DATA(fldSpriteFlag);
INCLUDE_DATA(evtFadeWork);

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

#ifdef NON_MATCHING
/* Packed corner load scheduling and register allocation (11 aligned words differ) */
evtInitFadeWorkE_t *fldObjCheckHitInRangeProcB(fldObjCheckHitInRangeWork_t *point, s32 unused, s32 listIndex)
{
    evtInitFadeWorkE_t *node = evtFadeWork->head4[listIndex].next;
    s32 position = ((u32)point->z << 16) | point->value;

    while (node != NULL) {
        evtInitFadeWork_t *p0 = node->p[0];
        evtInitFadeWork_t *p1 = node->p[1];
        evtInitFadeWork_t *p2 = node->p[2];
        evtInitFadeWork_t *p3 = node->p[3];
        s32 xz[4];
        s32 i;

        s32 z0 = p0->pos.vz;
        s32 z1 = p1->pos.vz;
        s32 z2 = p2->pos.vz;
        s32 z3 = p3->pos.vz;
        u16 x0 = p0->pos.vx;
        u16 x1 = p1->pos.vx;
        u16 x2 = p2->pos.vx;
        u16 x3 = p3->pos.vx;
        s32 xz3 = ((u32)z3 << 16) | x3;
        s32 xz0 = ((u32)z0 << 16) | x0;
        s32 xz1 = ((u32)z1 << 16) | x1;
        s32 xz2 = ((u32)z2 << 16) | x2;

        xz[0] = xz0;
        xz[1] = xz1;
        xz[2] = xz2;
        xz[3] = xz3;
        for (i = 0; i < 4; i++) {
            if (NormalClip(xz[(i + 1) % 4], xz[i], position) < 0)
                break;
        }
        if (i == 4)
            return node;
        for (i = 0; i < 4; i++) {
            if (NormalClip(xz[(i + 1) % 4], position, xz[i]) < 0)
                goto next;
        }
        return node;

    next:
        node = node->next;
    }
    return node;
}
#else
INCLUDE_ASM(fldObjCheckHitInRangeProcB);
#endif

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

void fldCreateCharaObjSet(fldCreateCharaObjWork_t *a1)
{
    a1->script = -1;
    a1->flagA = 3;
    a1->triggerMask = 0;
    a1->active = 0;
    a1->flagB = 0;
}

static inline __attribute__((always_inline)) void fldQueueHitScriptIndex(evtFadePair_t *script, void *hit, s32 kind)
{
    evtFadeWork_t *work = evtFadeWork;
    s32 count = work->buf[work->workBufIndex];
    s32 id;

    if (script == NULL) {
        return;
    }
    if (((script->w[0].b[1] >> kind) ^ 1) & 1) {
        return;
    }
    if (script->w[0].b[2] == 0) {
        return;
    }
    id = script->w[0].b[0];
    if (id == 255 || id >= scrSetProcFlagGet() || count == 3) {
        return;
    }
    work->buf[work->workBufIndex] = count + 1;
    work->scriptsPtr[work->workBufIndex][count] = script;
    work->scriptsBuf[work->workBufIndex][count] = hit;
}

static inline __attribute__((always_inline)) void fldQueueHitScript(evtFadePair_t *script, void *hit, u8 kind)
{
    fldQueueHitScriptIndex(script, hit, kind);
}

#ifdef NON_MATCHING
/* 14 aligned diffs: prologue scheduling and saved-register swap */
evtInitFadeWorkB_t *fldObjCheckHitInRangeProcC(SVECTOR *pos, u8 direction, s32 listIndex)
{
    evtInitFadeWorkB_t *next;
    s32 kind = direction;
    s32 queueKind = (u8)kind;

    next = evtFadeWork->head1[listIndex].next;
    if (next == NULL)
        return NULL;
    do {
        if (next->flag == 0 && evtGetFadeWorkProcB(next, pos))
            goto hit;
        next = next->next;
    } while (next != NULL);
    return next;

hit:
    if (kind != 255) {
        fldQueueHitScriptIndex(&next->d8, next, queueKind);
    }
    next->flag = 1;
    return next;
}
#else
INCLUDE_ASM(fldObjCheckHitInRangeProcC);
#endif

#ifdef NON_MATCHING
/* 5 register/scheduling diffs: Z register at final X/Z gate and two reversed independent height loads */
s32 dbgEditorMoveCharaRunTableProcId0(s16 *a1, s16 *a2, u16 *a3, u8 a4, s32 a5)
{
    evtInitFadeWorkB_t *seg;
    s16 *p0;
    s16 *p1;
    s32 minX;
    s32 maxX;
    s32 minZ;
    s32 maxZ;
    s32 z;
    s32 y;
    s32 upperY;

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
        if ((((a1[0] >= minX && a1[0] <= maxX) || (a2[0] >= minX && a2[0] <= maxX)) && a1[2] >= minZ && a1[2] <= maxZ)
            || (a1[0] >= minX && a1[0] <= maxX && a2[2] >= minZ && a2[2] <= maxZ)) {
            goto height;
        }
        if (a2[0] < minX || a2[0] > maxX) {
            continue;
        }
        z = a2[2];
        if (z < minZ || z > maxZ) {
            continue;
        }
        upperY = p0[1];
        y = a2[1];
        if (y <= upperY) {
            goto lowerHeight;
        }
        continue;

height:
        y = a2[1];
        upperY = p0[1];
        if (y > upperY) {
            continue;
        }
lowerHeight:
        if (y < upperY - 170 || p1[1] < y || y < p1[1] - 170) {
            continue;
        }
        if (!fldObjCheckHitInRangeProc(a1, a2, p0, p1, a3, 0)) {
            continue;
        }
        goto selected;
    }
    return 0;

selected:
    fldQueueHitScript(&seg->d8, seg, a4);
    seg->flag = 1;
    return 1;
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
/* 229 of 249 words differ: compiles from pseudocode (circle test); register allocation and stack layout differ everywhere, not tuned; proto a4 u8 matches header */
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
/* 48 aligned diffs: loop cursor and script queue register selection */
s32 dbgEditorMoveCharaRunTableProcId4(s16 *a1, s16 *a2, u16 *a3, u8 a4, s32 a5)
{
    evtInitFadeWorkD_t *rect;
    evtFadeWork_t *work;
    s16 pts[8][4];
    s16 (*e)[4];
    s16 (*edges)[4];
    s16 x0;
    s16 x1;
    s16 y;
    s16 z0;
    s16 z1;
    s32 minX;
    s32 maxX;
    s32 minZ;
    s32 maxZ;
    s32 ay;
    s32 n;
    s32 id;
    evtFadePair_t *script;

    rect = evtFadeWork->head3[a5].next;
    if (rect == NULL)
        return 0;
    do {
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
        edges = pts;
        e = edges;
        do {
            s32 hit = fldObjCheckHitInRangeProc(a1, a2, e[0], e[1], a3, 1);
            e += 2;
            if (hit)
                goto registerHit;
        } while (e != edges + 8);
        continue;

    registerHit:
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
    } while ((rect = rect->next) != NULL);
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
    evtStartScriptsWorkB_t *best;
    evtFadePair_t *p_d10;
    s16 *pa;
    s16 *pb;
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
        return (s16)-a1[1];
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
        pa = (s16 *)obj->p[1];
        pb = (s16 *)obj->p[2];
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
                pa = (s16 *)obj->p[2];
                pb = (s16 *)obj->p[1];
            } else {
                ok = 1;
                for (i = 1; i <= 3; i++) {
                    if (NormalClip(tri[edgeA[i - 1]], tri[edgeB[i - 1]], pos) < 0) {
                        ok = 0;
                        break;
                    }
                }
                if (ok) {
                    pa = (s16 *)obj->p[3];
                    pb = (s16 *)obj->p[2];
                } else {
                    ok = 1;
                    for (i = 1; i <= 3; i++) {
                        if (NormalClip(tri[edgeA[i - 1]], pos, tri[edgeB[i - 1]]) < 0) {
                            ok = 0;
                            break;
                        }
                    }
                    if (ok) {
                        pa = (s16 *)obj->p[2];
                        pb = (s16 *)obj->p[3];
                    }
                }
            }
        }
        sub[0] = pa[0] - bx;
        sub[1] = pa[1] - by;
        sub[2] = pa[2] - bz;
        sub2[0] = pb[0] - bx;
        sub2[1] = pb[1] - by;
        sub2[2] = pb[2] - bz;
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
    return (s16)(bestH - a1[1]);
}
#else
INCLUDE_ASM(sysRequestClearProc);
#endif

#ifdef NON_MATCHING
/* 4 aligned instructions differ: order of the two height comparisons and their temporaries */
evtInitFadeWorkF_t *dbgEditorMoveCharaProcB(SVECTOR *a1, u8 a2, s32 a3, s32 a4)
{
    evtInitFadeWorkF_t *node;
    evtInitFadeWork_t *p;
    s32 dz;
    s32 dx;
    s32 dist;

    for (node = evtFadeWork->head5[a3].next; node != NULL; node = node->next) {
        p = node->p0;
        if (a1->vy < p->pos.vy - 170 || p->pos.vy < a1->vy)
            continue;
        dx = a1->vx - p->pos.vx;
        dz = a1->vz - p->pos.vz;
        dist = SquareRoot0(dx * dx + dz * dz);
        if (node->radius >= dist)
            break;
    }
    if (node == NULL)
        return NULL;
    node->d8.w[1].b[2] = a4;
    fldQueueHitScript(&node->d8, node, a2);
    return node;
}
#else
INCLUDE_ASM(dbgEditorMoveCharaProcB);
#endif

INCLUDE_ASM(dbgEditorMoveCharaProcC);

void sysRequestClear(void)
{
    sysRequestKind.subKind = 0;
    sysRequestKind.args = 0;
    sysRequestKind.exitDisabled = 0;
    sysRequestKind.kind = 0;
}

INCLUDE_ASM(sysRequestField);
INCLUDE_ASM(sysRequestMode3);

void mapRequestExitSet(void)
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

#ifdef NON_MATCHING
/* District and field-quest blocks reordered (12 aligned diffs) */
void sysRequestPrepare(void)
{
    s32 sound;

    switch (fldLocation.sysModeRequest) {
    default:
        break;
    case 1:
        if (__builtin_expect(fldLocation.sndEventSoundOn == fldLocation.sysModeRequest, 0)) {
            goto eventQuest;
        }
        if (fldLocation.eflwEventId == -1) {
            eflwRunBranchEvent();
        }
        break;
    case 2:
        btlAllocWork(0x200000);
        sysUpdatePartyList();
        goto checkLoad;
    case 0:
        sound = fldLocation.sndEventSoundOn;
        if (__builtin_expect(sound == 1, 0) && fldLocation.field_2484 == sound) {
            fldStartQuest(fldLocation.field_247c);
            fldLocation.field_2484 = 0;
            fldAllocMapWorkLarge();
            cmbLoadMapFiles();
            goto checkLoad;
        }
        fldAllocMapWorkLarge();
        cmbLoadMapFiles();
        goto checkLoad;
    case 0x1002:
        sysGameResetUnitsNop();
        break;
    case 3:
        mmpStartLoadDistrict();
checkLoad:
        sysWaitFrame(0);
        fileBnpUpdateLoad();
        if (fileGetBnpBusy() == 0) {
            goto clear;
        }
        break;
eventQuest:
        if (fldLocation.field_2484 != fldLocation.sndEventSoundOn) {
            fldReloadQuest(fldGetQuestId(), 0);
        } else {
            fldStartQuest(fldLocation.field_247c);
            fldLocation.field_2484 = 0;
        }
        break;
    }

    do {
        sysWaitFrame(0);
        fileBnpUpdateLoad();
    } while (fileGetBnpBusy() != 0);
clear:
    fldLocation.field_1171 = 0;
}
#else
INCLUDE_ASM(sysRequestPrepare);
#endif

INCLUDE_ASM(fldRequestSave);

INCLUDE_DATA(shopEventFileFlag2c);
INCLUDE_DATA(shopEventFileFlag30);
INCLUDE_DATA(shopEventFileFlag34);
INCLUDE_DATA(sysRequestKind);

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

INCLUDE_DATA(lit_JtblLoadForEvent_08bfe4a0);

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

INCLUDE_DATA(eflwBranchTable);
INCLUDE_DATA(eflwExitMapOverrides);
INCLUDE_DATA(eflwExitMapOverridesEnd);
INCLUDE_DATA(D_08C56894);
INCLUDE_DATA(sndCommonBankList);
INCLUDE_DATA(sndCommonEventBanksTable);
INCLUDE_DATA(sndEventBankList);
INCLUDE_DATA(sndEventBanksTable);
INCLUDE_DATA(D_08C57000);

INCLUDE_ASM(eflwRequestExitMap);
INCLUDE_ASM(eflwGetBranchEntry);
INCLUDE_DATA(lit_JtblFuncIs088e7728_08bfe74c);

INCLUDE_ASM(sysRunRequest);
INCLUDE_ASM(evtInitScriptWork);
