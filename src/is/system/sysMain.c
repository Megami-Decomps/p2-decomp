#include "common.h"
#include "battle/btlBg.h"
#include "facility/fclPersona.h"
#include "field/fldBg.h"
#include "field/mapRoom.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "lib/sceGiq/sceGiq.h"
#include "lib/sceGu/sceGuCallback.h"
#include "lib/sceGu/sceGuDrawBuffer2.h"
#include "lib/sceGu/sceGuSetCallback2.h"
#include "lib/sceGu/sceGuSwapBuffers.h"
#include "lib/sceGu/sceGuTerm.h"
#include "lib/sceGum/sceGum.h"
#include "lib/sceGum/sceGumScale.h"
#include "menu/menuCommon.h"
#include "menu/mmpAnalyzeMember.h"
#include "movie/movPlayer.h"
#include "section/bss_0001.h"
#include "section/sceStub_text.h"
#include "status/stsStatus.h"
#include "store/storeNet.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"
#include "title/ttlScreen.h"

INCLUDE_ASM(sysPowerTick);

void sysIncPowerTickDelay(void)
{
    if (++sysPowerTickDelay > 60)
        sysPowerTickDelay = 60;
}

void sysClearPowerTickDelay(void)
{
    sysPowerTickDelay = 0;
}

void sysRunFrame(s32 a1)
{
    sysGameFrameDrawn = 0;
    sysPadRead();
    drawCmdClearLayers();
    sysTaskRunFrame(a1);
    if (sysGameFrameDrawn == 0) {
        drawFadeUpdate();
        sndStreamUpdate();
        drawCmdDrawAll();
    }
}

INCLUDE_ASM(sysGameDrawFrame);
INCLUDE_ASM(sysGameBeginFrame);
INCLUDE_ASM(sysLoadMigPictures);

s32 sysGetFlushPending(void)
{
    return sysFlushPending;
}

#ifdef NON_MATCHING
/* 76 of 78 words differ: nonmatch 76: ours saves s0 (frame 48, ra at 36), target has no s0 and ra at 32; pseudocode shape and early-return both tried */
void sysFlushStart(void)
{
    s32 id;
    u8 *end;
    u8 *src;
    u32 *dst;
    s32 v;
    u32 v5[8];

    if (!sysFlushPending) {
        sysFlushPending = 1;
        if ((void (*)())sysTaskGetMain() == sysGameMainLoop && (sysModeRequest & 0xFFFFEFFF) < 4) {
            memset(v5, 0, sizeof(v5));
            if (perPartyList.count) {
                end = perPartyList.slot + perPartyList.count;
                src = perPartyList.slot;
                dst = v5;
                do {
                    v = *src;
                    src++;
                    *dst++ = v;
                } while (src != end);
            }
            id = sysGameWork.member[v5[j_rand() & 7]].id;
            sysFlushBufId = id;
        } else {
            sysFlushBufId = 1;
            id = 1;
        }
        if ((u32)(id - 1) >= 6) {
            sysFlushBufId = 1;
        }
        sysFlushStartFlagB = 0;
        sysFlushFramePos = 0;
    }
}
#else
INCLUDE_ASM(sysFlushStart);
#endif

void sysClearFlushPending(void)
{
    sysFlushPending = 0;
}

INCLUDE_ASM(sysFlushDraw);
INCLUDE_ASM(sysAllocBuffers);
INCLUDE_ASM(sysGameTerm);
INCLUDE_ASM(utlGetVecAngle);
INCLUDE_ASM(sysExitCallback);
INCLUDE_ASM(sysRegisterExitCallback);
INCLUDE_ASM(sysDeleteExitCallback);
INCLUDE_ASM(sysPowerCallback);
INCLUDE_ASM(sysRegisterPowerCallback);
INCLUDE_ASM(sysUpdateFrame);

void sysFinishFrame(void)
{
    s32 done;
    u16 status;
    s32 draw;

    sysRunPostFrame();
    drawFadeUpdate();
    sndStreamUpdate();
    drawCmdDrawAll();
    dbgOverlayDraw();
    sysAddPlayTime(1);
    if (sysPowerTickDelay)
        sysPowerTickDelay--;
    else
        sceKernelPowerTick(0);
    qstCheckMemoryStick();
    if (saveUtilityState == 1) {
        sceGuSync(0, 0);
        saveUpdateResult = saveUpdate(sysPadGetPressedBits(), &status);
        saveUpdateStatus = (s16)status;
        draw = 0;
    } else if (saveUtilityState == 2) {
        done = 0;
        sceGuSync(0, 0);
        saveInstallUpdate(&done);
        draw = 0;
        if (done)
            saveUtilityState = 0;
    } else if (ttlStoreCheckActive) {
        sceGuSync(0, 0);
        ttlUpdateStoreCheck();
        draw = 0;
    } else if (mainValueB && (mainValueB & 0x7FFFF)) {
        sceGuSync(0, 0);
        adhocUpdateTransferState();
        draw = 0;
    } else {
        draw = 1;
    }
    saveConfirmDialogUpdate(draw);
    saveMsgDialogUpdate(draw);
    sysMemFreeCallbackNop();
    sysGuSwapBuffers();
    sysUpdateVcount();
    sysRand();
}

INCLUDE_ASM(sysInit);
INCLUDE_ASM(main);

void sysFlushPendingFrames(void)
{
    if (sysFlushPending) {
        do {
            sysFinishFrame();
            sysGuBeginFrame();
            sysPadRead();
            drawCmdClearLayers();
            sysCallbackRunPre();
            sysFlushFramePos += 8;
        } while (sysFlushFramePos < sysFlushFrameEnd);
        sysFlushFramePos = sysFlushFrameEnd;
        sysFlushPending = 0;
    }
}

#ifdef NON_MATCHING
/* 17 of 29 words differ: gcc hoists lui sysRunning into s2 (retail reloads it each iteration, frame s0,s1,ra only); do/while+break, while, goto, for all hoist */
void sysWaitFrame(u32 frames)
{
    u32 i = 0;

    sysFinishFrame();
    if (frames >= 2) {
        do {
            if (frames == i)
                break;
            i++;
            sysUpdateFrame(1);
        } while (sysRunning);
    }
    sysGuBeginFrame();
    sysPadRead();
    drawCmdClearLayers();
    sysCallbackRunPre();
}
#else
INCLUDE_ASM(sysWaitFrame);
#endif

INCLUDE_ASM(sysCopyWords);
INCLUDE_ASM(sysCopyBlockRows);
INCLUDE_ASM(sysClearClockRecs);
INCLUDE_ASM(sysCallbackRemoveGroup);
INCLUDE_ASM(sysCallbackRunPost);

#ifdef NON_MATCHING
/* 32 of 28 words differ: a2 is u16 (andi 0xffff) not s16 header; loop shapes (two cursors, single cursor, for) all 27+ words off, gcc unrolls/hoists table end differently */
char *sysCallbackAddPreCount(s32 a1, u16 a2)
{
    crtCallback_t *v2;
    s32 v3;
    crtCallback_t *i;

    v2 = sysCallbackTable;
    v3 = 0;
    for (i = sysCallbackTable;; ++i) {
        s32 phase = v2->phase;
        ++v3;
        ++v2;
        if (!phase)
            break;
        if (v3 == 16)
            return NULL;
    }
    if (!i)
        return NULL;
    i->phase = 1;
    i->count = a2;
    i->func = (void (*)())a1;
    i->group = 0;
    i->args[0] = 0;
    i->args[1] = 0;
    i->args[2] = 0;
    i->args[3] = 0;
    return (char *)i;
}
#else
INCLUDE_ASM(sysCallbackAddPreCount);
#endif

INCLUDE_ASM(sysCallbackRemoveSet);
INCLUDE_ASM(sysCallbackRemove);

s32 sysCallbackCheck(s32 a1)
{
    crtCallback_t *p = sysCallbackTable;

    do {
        if (p->phase != 0 && (s32)p->func == a1) {
            return 1;
        }
        p++;
    } while ((u8 *)p != sysCallbackWork);
    return 0;
}

#ifdef NON_MATCHING
/* 130 of 116 words differ: remainders of 1e7 and 1e6 come out as shift-add multiplies (16 words longer); retail uses mult/msub for 1e9..1e4 and shifts only for 1000/100/10. value %= C and value -= q * C give the same; the zero stores also schedule before the first srl in ours */
char *sysSplitDigits(u32 value)
{
    u8 *digits = sysCallbackWork;

    digits[8] = 0;
    digits[7] = 0;
    digits[6] = 0;
    digits[5] = 0;
    digits[4] = 0;
    digits[3] = 0;
    digits[2] = 0;
    digits[1] = 0;
    digits[0] = 0;
    if (value) {
        value %= 1000000000;
        digits[8] = value / 100000000;
        value %= 100000000;
        digits[7] = value / 10000000;
        value %= 10000000;
        digits[6] = value / 1000000;
        value %= 1000000;
        digits[5] = value / 100000;
        value %= 100000;
        digits[4] = value / 10000;
        value %= 10000;
        digits[3] = value / 1000;
        value %= 1000;
        digits[2] = value / 100;
        value %= 100;
        digits[1] = value / 10;
        digits[0] = value % 10;
    }
    return (char *)digits;
}
#else
INCLUDE_ASM(sysSplitDigits);
#endif

s32 j_rand(void)
{
    return rand();
}

INCLUDE_ASM(sysSortPairsDesc);
INCLUDE_ASM(sysSortKeyedDesc);
INCLUDE_ASM(sysSortPairsAsc);
INCLUDE_ASM(sysSortKeyedAsc);
INCLUDE_ASM(sysConvertRgb555To8888);
INCLUDE_ASM(sysConvertRgb555To4444);
INCLUDE_ASM(sysConvertRgbToInit);
INCLUDE_ASM(sysCreateGim);
INCLUDE_ASM(sysCallbackAddPreGroup);
INCLUDE_ASM(sysCallbackAddPostCount);

#ifdef NON_MATCHING
/* 31 of 29 words differ: nonmatch: pseudocode loop shape (scan/p lag) tried; compiler hoists table and the p==NULL test; earlier plain for-loop 27 off */
crtCallback_t *sysCallbackAdd(void (*a1)(), u8 a2)
{
    crtCallback_t *scan = sysCallbackTable;
    crtCallback_t *p;
    s32 n = 0;
    s32 phase;

    for (p = sysCallbackTable; ; p++) {
        phase = scan->phase;
        n++;
        scan++;
        if (phase == 0) {
            break;
        }
        if (n == 16) {
            return NULL;
        }
    }
    if (p == NULL) {
        return p;
    }
    p->count = 0xFFFF;
    p->phase = 2;
    p->group = a2;
    p->func = a1;
    p->args[0] = 0;
    p->args[1] = 0;
    p->args[2] = 0;
    p->args[3] = 0;
    return p;
}
#else
INCLUDE_ASM(sysCallbackAdd);
#endif

u32 ttlRandBelow(s32 a1)
{
    return ((u32)(u16)rand() * a1) >> 16;
}

#ifdef NON_MATCHING
/* 2 of 62 words differ: retest */
void sysCallbackRunPre(void)
{
    crtCallback_t *cb;
    s16 count;

    for (cb = sysCallbackTable; cb != &sysCallbackTable[16]; cb++) {
        if (cb->phase != 1)
            continue;
        sysCallbackArg = cb->args[0];
        sysCallbackRunPostUnreadC = cb->args[1];
        sysCallbackRunPostUnreadD = cb->args[2];
        sysCallbackRunPostUnread = cb->args[3];
        sysCallbackRunPostUnreadB = (s32)cb;
        cb->func();
        if (cb->count == 0xFFFF)
            continue;
        count = cb->count - 1;
        cb->count = count;
        if (count == 0)
            cb->phase = 0;
    }
}
#else
INCLUDE_ASM(sysCallbackRunPre);
#endif

INCLUDE_ASM(sysCreateGimFromTex);
INCLUDE_ASM(sysCreateGimAlloc);
INCLUDE_ASM(sysCreateGimAllocInit);

void sysTaskSetMain(s32 (*a1)())
{
    sysMainTask = a1;
}

#ifdef NON_MATCHING
/* 3 of 30 words differ: 3 register-only: sysMainTask call uses v1 for lui and v0 for lw, retail swapped; local fn pointer no change */
void sysTaskRunFrame(s32 a1)
{
    sysTaskRunning = 1;
    sysCallbackRunPre();
    if (a1 == 0) {
        sysMainTask();
        menuWinUpdateAll();
    }
    sysCallbackRunPost();
    menuDrawAll();
    sysTaskRunning = 0;
    sysTaskFrameCount++;
}
#else
INCLUDE_ASM(sysTaskRunFrame);
#endif

void sysRunPostFrame(void)
{
    sysCallbackRunPost();
    menuDrawAll();
    sysTaskRunning = 0;
    sysTaskFrameCount++;
}

s32 sysTaskGetMain(void)
{
    return sysMainTask;
}

INCLUDE_ASM(sysTaskGetMainProc);
INCLUDE_ASM(sysClockReset);
INCLUDE_ASM(sysAddPlayTime);
INCLUDE_ASM(sysClockGetElapsedSec);
INCLUDE_ASM(sysClockGetElapsedFrames);

char *sysGetGameBufEntry(s32 a1)
{
    return (char *)&sysGameBuf[32 * a1];
}

char *sysGetGameBufEntryGet(s32 index)
{
    return (char *)&sysLoadSlotRecs[32 * index];
}

INCLUDE_ASM(sysGetGameBufEntryLoad);
INCLUDE_ASM(sysGameInit);
INCLUDE_ASM(sysInitPlayClock);
INCLUDE_ASM(sysPadInit);

u32 sysGetPadHeld()
{
  return sysPadHeld;
}

INCLUDE_ASM(sysPadGetPressedBits);
INCLUDE_ASM(sysPadGetTriggerBits);
INCLUDE_ASM(dbgPadCheckHeld);
INCLUDE_ASM(sysPadCheckPressed);
INCLUDE_ASM(sysPadGetRepeatBits);

s32 sysPadGetAnalogX(void)
{
    return sysPadAnalogX;
}

s32 sysPadGetAnalogY(void)
{
    return sysPadAnalogY;
}

void sysClearPadHeld()
{
  sysPadHeld = 0;
}

void sysSetPadFlag(s32 a1)
{
    sysPadFlag = a1;
}

#ifdef NON_MATCHING
/* 2 of 81 words differ: retest */
void sysPadUpdateTrigger(void)
{
    u8 *trigger = sysPadTrigger;
    u32 *mask = sysPadTable;
    s32 held = 0;
    u32 m;
    s32 h;

    do {
        m = *mask;
        h = sysPadHeld;
        *trigger = 0;
        if (m & h) {
            held = 1;
            if (m & (h & ~sysPadHeldPrev))
                *trigger = 1;
            else if ((sysGetFrameInterval() ? 3 : 6) < sysPadUpdateTriggerCountB[0])
                *trigger = 1;
        }
        trigger++;
        mask++;
    } while (trigger != &sysPadTrigger[12]);
    if (held) {
        if ((sysGetFrameInterval() ? 3 : 6) < sysPadUpdateTriggerCountB[0])
            sysPadUpdateTriggerCountB[0] = 0;
        else
            sysPadUpdateTriggerCountB[0]++;
    } else {
        sysPadUpdateTriggerCountB[0] = 0;
    }
}
#else
INCLUDE_ASM(sysPadUpdateTrigger);
#endif

#ifdef NON_MATCHING
/* 55 of 190 words differ: retest */
void sysPadRead(void)
{
    SceCtrlData pad;
    u8 *timer;
    u32 *mask;
    s32 *delay;
    s32 *count;

    sysPadHeldPrev = sysPadHeld;
    sceCtrlReadBufferPositive(&pad, 1);
    sysPadAnalogY = 128;
    sysPadAnalogX = 128;
    sysPadHeld = pad.Buttons;
    if (!(pad.Buttons & 0x20000) && !(pad.Buttons & 0x10000)) {
        if (sysPadFlag == 0) {
            if (!(pad.Buttons & 0xA0)) {
                if (pad.Lx < 0x40) {
                    sysPadHeld = pad.Buttons | 0x80;
                } else if (pad.Lx > 0xC0) {
                    sysPadHeld = pad.Buttons | 0x20;
                }
            }
            if (!(sysPadHeld & 0x50)) {
                if (pad.Ly < 0x40) {
                    sysPadHeld |= 0x10;
                } else if (pad.Ly > 0xC0) {
                    sysPadHeld |= 0x40;
                }
            }
        }
        sysPadAnalogX = pad.Lx;
        sysPadAnalogY = pad.Ly;
    }
    delay = sysPadRepeatDelays;
    count = sysPadState;
    timer = sysPadRepeatTimers;
    mask = sysPadTable;
    for (; timer != &sysPadRepeatTimers[12]; timer++, mask++, delay++, count++) {
        *timer = 0;
        if (*mask & sysPadHeld) {
            if (++*count > *delay / 10) {
                *count = 0;
                if (sysGetFrameInterval()) {
                    *delay = *delay * 40 / 100;
                    if (*delay < 12) {
                        *delay = 12;
                    }
                } else {
                    *delay = *delay * 85 / 100;
                    if (*delay < 15) {
                        *delay = 15;
                    }
                }
                *timer = 1;
            }
        } else {
            *delay = 120;
            *count = 121;
        }
    }
    sysPadUpdateTrigger();
}
#else
INCLUDE_ASM(sysPadRead);
#endif

#ifdef NON_MATCHING
/* 3 of 5 words differ: 3 reg-only: retail lui v0, lw v1, and v0,a0,v1; ours lui v1, lw v0 (global value lands in v0); operand swap, local, if/return, != 0 tried */
s32 sysPadCheckHeld(s32 a1)
{
    return (a1 & sysPadHeld) != 0;
}
#else
INCLUDE_ASM(sysPadCheckHeld);
#endif

#ifdef NON_MATCHING
/* 1 of 15 words differ: 1 reg-only: first and is v1,v1,a0 vs retail v1,a0,v1 (second and matches); operand swap, s32 mask, result-variable if form (9 off) tried */
s32 sysPadCheckTrigger(u32 mask)
{
    return (mask & sysPadHeld) != 0 && (mask & sysPadHeldPrev) == 0;
}
#else
INCLUDE_ASM(sysPadCheckTrigger);
#endif

#ifdef NON_MATCHING
/* 21 of 17 words differ: 21 of 17 words: our loop addresses sysPadUpdateTriggerCountB with no lo part; asm loop compares addresses in registers */
s32 dbgCheckPadTrigger(s32 a1)
{
  u8 *v1;
  u32 *v2;
  s32 v3;
  v1 = sysPadTrigger;
  v2 = (u32 *)sysPadTable;
  v3 = 0;
  do
  {
    if (*v1++)
      v3 |= *v2;
    ++v2;
  }
  while (v1 != sysPadUpdateTriggerCountB);
  return (v3 & a1) != 0;
}
#else
INCLUDE_ASM(dbgCheckPadTrigger);
#endif

#ifdef NON_MATCHING
/* 70 of 70 words differ: retest */
u32 sysPadCheckRepeat(u32 mask)
{
    u8 *timer;
    u32 *bit;
    u32 bits;

    switch (mask) {
    case 0x20:
        if ((sysPadHeld & 0x40) || (sysPadHeld & 0x80) || (sysPadHeld & 0x10)) {
            return 0;
        }
        break;
    case 0x10:
        if ((sysPadHeld & 0x40) || (sysPadHeld & 0x80) || (sysPadHeld & 0x20)) {
            return 0;
        }
        break;
    case 0x40:
        if ((sysPadHeld & 0x10) || (sysPadHeld & 0x80) || (sysPadHeld & 0x20)) {
            return 0;
        }
        break;
    case 0x80:
        if ((sysPadHeld & 0x40) || (sysPadHeld & 0x10) || (sysPadHeld & 0x20)) {
            return 0;
        }
        break;
    }
    bits = 0;
    bit = sysPadTable;
    for (timer = sysPadRepeatTimers; timer != &sysPadRepeatTimers[12]; timer++, bit++) {
        if (*timer) {
            bits |= *bit;
        }
    }
    return bits & mask;
}
#else
INCLUDE_ASM(sysPadCheckRepeat);
#endif

INCLUDE_ASM(sysPadCheckTriggerBits);
INCLUDE_ASM(sysPadCheckRepeatDir);

void sysSetFrameInterval(s32 a1)
{
    sysFrameInterval = a1;
}

void sysSetFrameIntervalSet(void)
{
    sysFrameInterval = 1;
}

void sysClearFrameInterval(void)
{
    sysFrameInterval = 0;
}

s32 sysGetFrameInterval(void)
{
    return sysFrameInterval;
}

void sysGuSetFov(f32 f1)
{
    sysGuFovDeg = f1;
}

INCLUDE_ASM(sysGuGetFovDeg);

void j_sceGuTerm(s32 a1)
{
    sceGuTerm();
}

s32 sysGetGuState(void)
{
    return sysGuState;
}

void sysSetGuState(s32 a1)
{
    sysGuState = a1;
}

void sysSetGuStateNop(void)
{
}

INCLUDE_ASM(dbgSetOverlayText);
INCLUDE_ASM(sysUpdateVcount);

s32 sysGetFrameVblanks(void)
{
    return sysFrameVblanks;
}

INCLUDE_ASM(drawGuFillRect);
INCLUDE_ASM(sysReadFrameVcount);
INCLUDE_ASM(sysReadFrameVcountProc);
INCLUDE_ASM(sysInvertFrameBuf);

void sysReadFrameVcountNop(s32 a1)
{
}

#ifdef NON_MATCHING
/* 37 of 64 words differ: mapGetViewEye/Center return ScePspFVector3 by value (proto_fixes): retail copies 16-aligned return temps; float literals and up vector need lit_ names (sysMain not data unit) */
void sysGuSetView(s32 a1)
{
    ScePspFVector3 eye;
    ScePspFVector3 center;
    ScePspFVector3 viewEye;
    ScePspFVector3 viewCenter;

    sceGumMatrixMode(GU_VIEW);
    sceGumLoadIdentity();
    mapGetViewEye(&viewEye.x);
    eye = viewEye;
    mapGetViewCenter(&viewCenter.x);
    center = viewCenter;
    {
        ScePspFVector3 up = { 0.0f, 1.0f, 0.0f };

        sceGumLookAt(&eye, &center, &up);
    }
    sceGumStoreMatrix(&sysGuViewMatrix);
    sceGumMatrixMode(GU_PROJECTION);
    sceGumLoadIdentity();
    sceGumPerspective(sysGuFovDeg * 3.1415927f / 180.0f, 480.0f / 272.0f, 1.0f, 1000.0f);
    sceGumStoreMatrix(&sysGuProjMatrix);
    sceGumMatrixMode(GU_MODEL);
}
#else
INCLUDE_ASM(sysGuSetView);
#endif

INCLUDE_ASM(sysGuBeginFrame);
INCLUDE_ASM(sysGuInit);

#ifdef NON_MATCHING
/* 34 of 110 words differ: 30 of 34 register-only (retail one more temp around the load pct block); n == 0 early return fixed the size; inner loop is sysUpdateVcount inlined */
void sysGuSwapBuffers(void)
{
    s32 cpuEnd;
    s32 gpuEnd;
    s32 now;
    s32 vcount;
    s32 n;
    s32 i;
    s32 v;
    s32 prev;

    cpuEnd = sceKernelGetSystemTimeLow();
    sceGuSync(0, 0);
    gpuEnd = sceKernelGetSystemTimeLow();
    sceDisplayWaitVblankCB();
    sceGuSwapBuffers();
    sysFrameCount++;
    now = sceKernelGetSystemTimeLow();
    vcount = sceDisplayGetVcount();
    if (sysGuSwapLastVcount >= 0) {
        sysGuSwapVblanks = vcount - sysGuSwapLastVcount;
        sysCpuLoadPct = 100 * (cpuEnd - sysFrameStartTime) / 16667;
        sysGpuLoadPct = 100 * (gpuEnd - sysFrameStartTime) / 16667;
    }
    sysFrameStartTime = now;
    sysGuSwapLastVcount = vcount;
    if (sysFrameInterval != 0 && !sysGetFlushPending()) {
        v = sceDisplayGetVcount();
        prev = sysFrameVcount;
        sysFrameVcount = v;
        sysFrameVblanks = v - prev;
        n = (v - prev == 1) ? sysFrameInterval : sysFrameInterval - 1;
        if (n == 0)
            return;
        for (i = 0; i < n; i++) {
            do {
                v = sceDisplayGetVcount();
                prev = sysFrameVcount;
                sysFrameVcount = v;
                sysFrameVblanks = v - prev;
            } while (v - prev != 1);
            sysAddPlayTime(1);
        }
    }
}
#else
INCLUDE_ASM(sysGuSwapBuffers);
#endif

#ifdef NON_MATCHING
/* 60 of 205 words differ: 60 off: 14 are string literal relocs (lit_S* vs .rodata.str1.4, data unit); rest is a one word scheduling shift in the h:m:s divisions (retail mfhi before srl 11) that runs to the first sceGuGetMemory */
s32 dbgOverlayDraw(void)
{
    char buf[64];
    u32 sec;
    s32 load;
    u16 *v;

    if (dbgPerfMeter) {
        sceGuDisable(GU_TEXTURE_2D);
        sceGuDisable(GU_DEPTH_TEST);
        sprintf(buf, "CPU %d%%", sysCpuLoadPct);
        sceGuDebugPrint(8, 2, 0xFFFFFF, buf);
        sprintf(buf, "GPU %d%%", sysGpuLoadPct);
        sceGuDebugPrint(200, 2, 0xFFFFFF, buf);
        sprintf(buf, "USEMEM :%d REMAIN MEM:%d", sysMemUsedBytes, (sce_newlib_heap_kb_size[0] << 10) - sysMemUsedBytes);
        sceGuDebugPrint(8, 12, 0xFFFFFF, buf);
        sprintf(buf, "FRAME %d: %d PRG: %d PCNT: %d", sysFrameVblanks, sysFrameVcount, 0, sysTaskFrameCount);
        sceGuDebugPrint(8, 22, 0xFFFFFF, buf);
        sec = sysClockGetElapsedSec();
        sprintf(buf, "GamePlayingTime %03d:%02d:%02d", sec / 3600, sec % 3600 / 60, sec % 60);
        sceGuDebugPrint(8, 32, 0xFFFFFF, buf);
        sprintf(buf, dbgOverlayText);
        sceGuDebugPrint(8, 42, 0xFFFFFF, buf);

        load = sysCpuLoadPct;
        v = sceGuGetMemory(16);
        v[1] = 80;
        v[4] = 0x8F00;
        v[5] = load + 80;
        v[0] = 0x8F00;
        v[2] = 2;
        v[6] = 9;
        v[3] = 0;
        v[7] = 0;
        sceGuDrawArray(GU_SPRITES, 0x800118, 2, NULL, v);

        load = sysGpuLoadPct;
        v = sceGuGetMemory(16);
        v[1] = 272;
        v[4] = 0x800F;
        v[0] = 0x800F;
        v[2] = 2;
        v[5] = load + 272;
        v[6] = 9;
        v[3] = 0;
        v[7] = 0;
        sceGuDrawArray(GU_SPRITES, 0x800118, 2, NULL, v);

        sprintf(buf, "IL=%02d", fileGetPackErrorShown());
        sceGuDebugPrint(440, 256, 0xFFFFFF, buf);
        sprintf(buf, "CF=%02d", sysGetConfig(10));
        sceGuDebugPrint(440, 264, 0xFFFFFF, buf);
        return sceGuFinish();
    }
    sceGuDisable(GU_TEXTURE_2D);
    sceGuDisable(GU_DEPTH_TEST);
    return sceGuFinish();
}
#else
INCLUDE_ASM(dbgOverlayDraw);
#endif

INCLUDE_ASM(sysMemInitTables);

char *sysMemAlign(u32 a1, size_t a2)
{
    return memalign(a1, a2);
}

char *sysMemZalloc2(size_t a1, s32 a2)
{
  char *v3;
  v3 = memalign(0x10, a1);
  if (v3)
    memset(v3, 0, a1);
  return v3;
}

INCLUDE_ASM(sysMemFree_0);
INCLUDE_ASM(sysMemPrintStats);

char *sysMemZalloc(size_t size)
{
  char *v3;
  v3 = memalign(0x10, size);
  if (v3)
    memset(v3, 0, size);
  return v3;
}

char *sysMemZalloc3(size_t size)
{
  char *v3;
  v3 = memalign(0x10, size);
  if (v3)
    memset(v3, 0, size);
  return v3;
}

char *sysMemZallocGiq(size_t a1)
{
  char *v3;
  v3 = memalign(0x10, a1);
  if (v3)
    memset(v3, 0, a1);
  return v3;
}

INCLUDE_ASM(sysMemFree);
INCLUDE_ASM(sysMemFree_1);

#ifdef NON_MATCHING
/* 1 of 33 words differ: bne operand order only; tried while/for/goto, *p++ != a1, cur==a1 */
void sysMemFree_2(void *a1)
{
    void **p;
    void *cur;
    s32 i;

    if (a1) {
        p = sysMemAllocPtrs;
        i = 0;
        for (;;) {
            cur = *p++;
            if (cur == a1) {
                break;
            }
            if (++i == 2048) {
                goto done;
            }
        }
        memset(a1, 221, sysMemAllocSizes[i]);
done:
        free(a1);
    }
}
#else
INCLUDE_ASM(sysMemFree_2);
#endif

s32 fileGetBnpBusy()
{
  return fileBnpBusy;
}

void fileSetBnpBusy(s32 a1)
{
  fileBnpBusy = a1;
}

INCLUDE_ASM(fileCheckUmdReadable);
INCLUDE_ASM(packGetEntry);

void fileFreeBuf(void *a1)
{
    if (a1) {
        sysMemFree_0(a1);
    }
}

INCLUDE_ASM(fileOpen);
INCLUDE_ASM(fileOpenAsync);
INCLUDE_ASM(fileOpenWait);
INCLUDE_ASM(fileGetStat);

void fileClearPackErrorReqSet(void)
{
    filePackErrorReq = 1;
}

void fileClearPackErrorReq(void)
{
    filePackErrorReq = 0;
}

s32 fileGetPackErrorReq(void)
{
    return filePackErrorReq;
}

void sysReopenPackSet(void)
{
    filePackErrorShown = 1;
}

void fileClearPackErrorShown(void)
{
    filePackErrorShown = 0;
}

s32 fileGetPackErrorShown(void)
{
    return filePackErrorShown;
}

s32 fileGetCriErrFlag(void)
{
    return fileCriErrFlag;
}

void fileClearCriErrFlag(void)
{
    fileCriErrFlag = 0;
}

INCLUDE_ASM(fileCriErrCallback);
INCLUDE_ASM(fileIoctlSetKey);
INCLUDE_ASM(sysMemZallocCallback);

void sysMemFreeCallback(void *obj, void *ptr)
{
    sysMemFree_0(ptr);
}

void sysMemFreeCallbackNop(void)
{
}

INCLUDE_ASM(cpkGetFileSize);
INCLUDE_ASM(cpkGetBinderSize);
INCLUDE_ASM(cpkGetBinderSizeProc);
INCLUDE_ASM(cpkOpenPackProc);
INCLUDE_ASM(cpkOpenPack);
INCLUDE_ASM(fileInitCri);
INCLUDE_ASM(fileInit);
INCLUDE_ASM(cpkReopenPack);
INCLUDE_ASM(cpkCheckReopenPack);
INCLUDE_ASM(packCheckSignature);

#ifdef NON_MATCHING
/* 2 of 37 words differ: only diff: string literal disc0: in .rodata.str1.4 vs retail lit_SDisc0_08c14130 (data unit); func_08809A50 is an internal label */
void fileWaitUmdReady(void)
{
    if (sceUmdCheckMedium() != 1 || (sceUmdGetDriveStat() & 0x20) == 0) {
        while (1) {
            sceKernelDelayThreadCB(1000000);
            if (!sceUmdWaitDriveStatCB(32, 200000)) {
                break;
            }
            while (sceUmdActivate(1, "disc0:") < 0) {
                sceKernelDelayThreadCB(200000);
            }
        }
    }
}
#else
INCLUDE_ASM(fileWaitUmdReady);
#endif

INCLUDE_ASM(fileLoad);
INCLUDE_ASM(fileLoadRetry);
INCLUDE_ASM(packLoad);
INCLUDE_ASM(fileOpenUmd);
INCLUDE_ASM(sysCheckPspFile);
INCLUDE_ASM(fileUpdateLoadById);
INCLUDE_ASM(fileUpdateLoadByIdAlloc);
INCLUDE_ASM(fileLoadByIdWait);
INCLUDE_ASM(fileLoadDrmFile);
INCLUDE_ASM(fileSetupDrmKey);

s32 drawGetCmdFlag(void)
{
    return drawCmdFlag[0];
}

void drawSetCmdFlag(char a1)
{
    drawCmdFlag[0] = a1;
}

#ifdef NON_MATCHING
/* 2 of 5 words differ: nonmatch: asm stores words (sw) to drawScreenScalePctX/Y; header declares u8[4] (sysMain.h:367-368). Needs s32 header type, a header fix, not a cast */
void drawSetScreenScalePct(s32 a1, s32 a2)
{
    drawScreenScalePctX = a1;
    drawScreenScalePctY = a2;
}
#else
INCLUDE_ASM(drawSetScreenScalePct);
#endif

INCLUDE_ASM(drawGetScreenScalePct);
INCLUDE_ASM(drawSetScreenScale);
INCLUDE_ASM(drawScaleScreenPos);

#ifdef NON_MATCHING
/* 2 of 21 words differ: loop end &drawCmdLayerTail[4096] is named drawCmdCursor in retail: same address, symbol only (idiom lui/addiu [next symbol]) */
void drawCmdClearLayers(void)
{
    drawCmd_t **tail = drawCmdLayerTail;
    drawCmd_t **head = drawCmdLayerHead;

    drawCmdCount = 0;
    drawCmdClearLayersUnreadC = 0;
    drawCmdClearLayersUnreadB = 0;
    drawCmdClearLayersUnread = 0;
    do {
        *tail++ = NULL;
        *head++ = NULL;
    } while (tail != &drawCmdLayerTail[4096]);
}
#else
INCLUDE_ASM(drawCmdClearLayers);
#endif

INCLUDE_ASM(drawFreePicture);
INCLUDE_ASM(drawSetPictureClut);

s32 drawGetPictureClut(s32 index)
{
    return drawPictureClutBuf[index];
}

s32 drawGetPictureTintFlag(s32 index)
{
    return drawPictureTintFlags[index];
}

s32 drawGetPictureSizeByte(s32 a1)
{
    return (u8)drawPictureSizes[a1];
}

s32 drawGetPictureEntry(s32 index)
{
    return drawPictureTable[index];
}

s32 drawGetInvertClut(s32 a1)
{
    return drawInvertClutBuf[a1];
}

void drawFreeInvertClut(s32 index)
{
  void **v1;
  v1 = (void **)&drawInvertClutBuf[index];
  if (*v1)
  {
    sysMemFree(*v1);
    *v1 = NULL;
  }
}

#ifdef NON_MATCHING
/* 0 of 15 words differ: 1 word: retail tail-jumps to func_0880ACB8 (loop head of the same loop), ours loops in place */
s32 drawFindFreePictureSlotCalc(void)
{
  u32 *v0;
  s32 v1;
  v0 = drawPictureTable;
  v1 = 0;
  while (*v0++ != 0)
  {
    if (++v1 == 512)
      return -1;
  }
  return v1;
}
#else
INCLUDE_ASM(drawFindFreePictureSlotCalc);
#endif

s32 drawFindFreePictureSlot(void)
{
    u32 *p = drawScenePictures_9;
    s32 i = 318;

    while (*p++ != 0) {
        if (++i == 415) {
            return -1;
        }
    }
    return i;
}

INCLUDE_ASM(drawFindFreePicture);

s32 drawGetPictureWidth(s32 a1)
{
    sceGiqImage_t *Image;

    Image = sceGiqPictureGetImage((sceGiqPicture_t *)drawPictureTable[a1]);
    return sceGiqImageGetWidth(Image, 0);
}

s32 drawGetPictureHeight(s32 index)
{
    sceGiqImage_t *Image;

    Image = sceGiqPictureGetImage((sceGiqPicture_t *)drawPictureTable[index]);
    return sceGiqImageGetHeight(Image, 0);
}

INCLUDE_ASM(drawDuplicatePicture);
INCLUDE_ASM(drawDuplicatePictureProc);

#ifdef NON_MATCHING
/* 5 of 13 words differ: 5 of 13: retail beqz to a zero return, ours bnez and a non-tail return; if/else and early return tried */
s32 drawGetPicturePalette(s32 index)
{
  sceGiqPicture_t *v1;
  v1 = (sceGiqPicture_t *)drawPictureTable[index];
  if (v1)
    return sceGiqPictureGetPalettePixels(v1, 0, 0);
  return 0;
}
#else
INCLUDE_ASM(drawGetPicturePalette);
#endif

#ifdef NON_MATCHING
/* 5 of 13 words differ: nonmatch: 5 of 13 words, sceGiq call arg order */
s32 drawGetPicturePixels(s32 index)
{
  sceGiqPicture_t *v1;

  v1 = (sceGiqPicture_t *)drawPictureTable[index];
  if ( v1 )
    return sceGiqPictureGetImagePixels(v1, 0, 0);
  return 0;
}
#else
INCLUDE_ASM(drawGetPicturePixels);
#endif

void drawGetPicturePixelsNop(void)
{
}

#ifdef NON_MATCHING
/* 60 of 66 words differ: retail pool + count*172 is mtlo/madd, our gcc synthesizes shifts (same as mapMakeRotMatrix *-360); rest of shape matches */
drawCmd_t *drawCmdAlloc(u32 layer)
{
    drawCmd_t *cmd;

    if (layer >= 0x1000)
        return &drawCmdDummy;
    if (drawCmdCount >= 2048)
        return &drawCmdDummy;
    cmd = &drawCmdPool[drawCmdCount];
    memset(cmd, 0, sizeof(drawCmd_t));
    drawCmdCount++;
    if (drawCmdLayerHead[layer] == NULL)
        drawCmdLayerHead[layer] = cmd;
    else
        drawCmdLayerTail[layer]->next = cmd;
    drawCmdLayerTail[layer] = cmd;
    cmd->vertex_count = 4;
    cmd->blend_src = 2;
    cmd->blend_dst = 3;
    cmd->blend_op = 0;
    return cmd;
}
#else
INCLUDE_ASM(drawCmdAlloc);
#endif

INCLUDE_ASM(drawCmdAllocUnchecked);

GuVertexCV16 *drawCmdGetVertex(drawCmd_t *cmd, s32 i)
{
    return &cmd->vtx.cv[i];
}

INCLUDE_ASM(drawCmdAppend);

void drawCmdAppendNop(void)
{
}

INCLUDE_ASM(drawCmdAppendNopDraw);
INCLUDE_ASM(drawGetCmdDummySet);

drawCmd_t *drawGetCmdDummy(void)
{
    return &drawCmdDummy;
}

drawCmd_t *drawGetCmdDummy_0(void)
{
    return &drawCmdDummy;
}

drawCmd_t *drawGetCmdDummy_1(void)
{
    return &drawCmdDummy;
}

#ifdef NON_MATCHING
/* 23 of 26 words differ: 23 words off: retail keeps source store order, ours reschedules independent global stores; source order as asm tried */
void drawFadeInit(void)
{
    drawFadeTarget = 255;
    drawFadeFrames = 16;
    drawFadeLayer = 3;
    drawFadeScaleY[0] = 4096;
    drawFadeInitValueB = -1;
    drawFadeLevel = 255;
    drawFadeState = 0;
    drawFadeBusy = 0;
    drawFadeScaleX[0] = 4096;
    fldCmdTex_addrBuf = NULL;
}
#else
INCLUDE_ASM(drawFadeInit);
#endif

void drawFadeInBlack(s32 frames)
{
    sysFlushPendingFrames();
    drawFadeLayer = 3;
    if (drawFadeLevel != 0) {
        drawFadeLevel = 255;
        drawFadeState = 1;
        drawFadeFrames = frames;
        drawFadeTarget = 0;
    }
}

INCLUDE_ASM(drawFadeInBlackRange);
INCLUDE_ASM(drawFadeOutBlack);
INCLUDE_ASM(func_0880B498);
INCLUDE_ASM(drawFadeInWhite);
INCLUDE_ASM(drawFadeInWhiteRange);
INCLUDE_ASM(drawFadeOutWhite);

#ifdef NON_MATCHING
/* 18 of 20 words differ: retest */
s32 drawFadeOutWhiteRange(s32 a1, s32 a2, s32 a3, u32 a4)
{
  s32 result;
  s32 v5;

  result = 149225472;
  drawFadeLayer = a4;
  v5 = drawFadeLevel;
  if ( drawFadeLevel != a2 )
  {
    drawFadeState = 4;
    if ( drawFadeLevel != drawFadeTarget )
      v5 = a1;
    drawFadeLevel = v5;
    drawFadeTarget = a2;
    drawFadeFrames = a3;
    return 149225472;
  }
  return result;
}
#else
INCLUDE_ASM(drawFadeOutWhiteRange);
#endif

INCLUDE_ASM(drawResetFadeScaleProc);
INCLUDE_ASM(drawResetFadeScale);

s32 drawGetFadeBusy(void)
{
    return drawFadeBusy;
}

s32 *drawGetFadeScaleX(void)
{
    return &drawFadeScaleX;
}

s32 *drawGetFadeScaleY(void)
{
    return &drawFadeScaleY;
}

void sysInvertFrameBufThunk(s32 *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6)
{
  sysInvertFrameBuf(a1);
}

INCLUDE_ASM(func_0880B714);
INCLUDE_ASM(drawFadeInBlackFrames);
INCLUDE_ASM(drawFadeOutBlackFrames);

s32 drawFadeGetState(void)
{
    return drawFadeState;
}

INCLUDE_ASM(drawGetFadeLevel);

drawCmd_t *drawGetCmdDummy_2(void)
{
    return &drawCmdDummy;
}

drawCmd_t *drawGetCmdDummy_3(void)
{
    return &drawCmdDummy;
}

INCLUDE_ASM(drawGetCmdDummySetB);
INCLUDE_ASM(drawCreateInvertClutSet);
INCLUDE_ASM(drawCreateInvertClut);
INCLUDE_ASM(drawInvertPicturePalette);
INCLUDE_ASM(drawSetPictureTexClut);
INCLUDE_ASM(drawSetPictureTexInvert);
INCLUDE_ASM(drawFadeWait);
INCLUDE_ASM(drawTintPicturePalette);
INCLUDE_ASM(drawCmdInit);

#ifdef NON_MATCHING
/* 256 of 277 words differ: 256 off, size 278 vs 277: block layout differs (retail jumps into the loop with the flags&1 tcv draw block first; ours falls into the type test); retail compares the layer pointer against drawFadeScaleY (&head[-1]), ours an index; clut table address via rodata literal both */
void drawCmdDrawAll(void)
{
    s32 layer;
    drawCmd_t *cmd;
    sceGiqPicture_t *pic;
    s32 count;
    s32 prim;

    sceKernelDcacheWritebackAll();
    sceGuTexFilter(0, 0);
    for (layer = 4095; layer >= 0; layer--) {
        for (cmd = drawCmdLayerHead[layer]; cmd != NULL; cmd = cmd->next) {
            if (cmd->type >= 0) {
                pic = (sceGiqPicture_t *)drawPictureTable[cmd->type];
                if (pic == NULL)
                    continue;
                count = cmd->vertex_count;
                if (cmd->blend_src == 0)
                    sceGuEnable(GU_BLEND);
                sceGuBlendFunc(cmd->blend_op, cmd->blend_src, cmd->blend_dst, cmd->blend_srcfix, cmd->blend_dstfix);
                sceGuTexMode(3, 0, 0, 1);
                if (cmd->clutIndex != 0 && drawPictureClutBuf[cmd->type] != 0)
                    drawSetPictureTexClut(cmd, cmd->type);
                else
                    sceGiqPictureActivate(pic);
                sceGuColor(cmd->color);
                if (cmd->flags & 1)
                    sceGuDrawArray(GU_TRIANGLE_STRIP, 0x80011E, count, NULL, &cmd->vtx);
                else
                    sceGuDrawArray(GU_TRIANGLE_STRIP, 0x800102, count, NULL, cmd);
                continue;
            }
            switch (cmd->type) {
            case -2:
                sceGuTexFilter(7, 1);
                sceGuTexMode(3, 0, 0, 0);
                sceGuTexImage(0, 512, 512, 512, sysFrameTexBuf[movFrameIndex[0] ? 0 : 1]);
                sceGuBlendFunc(GU_ADD, GU_FIX, GU_FIX, 0xFFFFFFFF, 0);
                sceGuEnable(GU_BLEND);
                sceKernelDcacheWritebackAll();
                sceGuColor(cmd->color);
                sceGuDrawArray(GU_TRIANGLE_STRIP, 0x800102, 4, NULL, cmd);
                sceKernelDcacheWritebackAll();
                break;
            case -80:
                drawCmdDrawBankTexFlat(cmd);
                break;
            case -84:
                drawCmdDrawBankTexGouraud(cmd);
                break;
            case -81:
                drawCmdDrawClutTex(cmd);
                break;
            case -82:
                drawCmdDrawClutTexBlend(cmd);
                break;
            case -83:
                drawCmdDrawPictureTex(cmd);
                break;
            case -90:
                sceGuColor(cmd->color);
                sceGuTexMode(3, 0, 0, 0);
                sceGuTexImage(0, 512, 512, 512, cmd->tex_addr);
                sceGuDrawArray(GU_TRIANGLE_STRIP, 0x800102, 4, NULL, cmd);
                break;
            case -128:
                sceGuEnable(GU_BLEND);
                sceGuBlendFunc(cmd->blend_op, cmd->blend_src, cmd->blend_dst, cmd->blend_srcfix, cmd->blend_dstfix);
                sceGuDisable(GU_TEXTURE_2D);
                sceGuColor(0xFFFFFFFF);
                prim = GU_TRIANGLE_STRIP;
                count = cmd->vertex_count;
                goto draw;
            case -129:
                sceGuEnable(GU_BLEND);
                sceGuBlendFunc(cmd->blend_op, cmd->blend_src, cmd->blend_dst, cmd->blend_srcfix, cmd->blend_dstfix);
                sceGuDisable(GU_TEXTURE_2D);
                sceGuColor(0xFFFFFFFF);
                prim = GU_LINE_STRIP;
                count = 5;
                goto draw;
            case -130:
                sceGuBlendFunc(cmd->blend_op, cmd->blend_src, cmd->blend_dst, cmd->blend_srcfix, cmd->blend_dstfix);
                sceGuEnable(GU_BLEND);
                sceGuDisable(GU_TEXTURE_2D);
                sceGuColor(0xFFFFFFFF);
                prim = GU_LINES;
                count = 2;
            draw:
                sceGuDrawArray(prim, 0x80011C, count, NULL, &cmd->vtx);
                sceGuEnable(GU_TEXTURE_2D);
                break;
            }
        }
    }
    sceGuScissor(0, 0, 480, 272);
}
#else
INCLUDE_ASM(drawCmdDrawAll);
#endif

#ifdef NON_MATCHING
/* 162 of 195 words differ: inline drawCmdAlloc madd; GuVertexTV16 u/v should be u16 (retail andi, ours seh, header_gaps); lit_F* relocs */
drawCmd_t *drawCmdCreateSprite(s32 type, u32 layer, s32 color, f32 u, f32 v, f32 w, f32 h, f32 x, f32 y)
{
    drawCmd_t *cmd;
    u16 u0, v0, u1, v1;
    s16 x0, y0, x1, y1;

    if (layer < 0x1000 && drawCmdCount < 2048) {
        cmd = &drawCmdPool[drawCmdCount];
        memset(cmd, 0, sizeof(drawCmd_t));
        drawCmdCount++;
        if (drawCmdLayerHead[layer] == NULL)
            drawCmdLayerHead[layer] = cmd;
        else
            drawCmdLayerTail[layer]->next = cmd;
        drawCmdLayerTail[layer] = cmd;
        cmd->vertex_count = 4;
        cmd->blend_src = 2;
        cmd->blend_dst = 3;
        cmd->blend_op = 0;
    } else {
        cmd = &drawCmdDummy;
    }
    cmd->layer = layer;
    cmd->type = type;
    cmd->color = color;
    u0 = (u32)u;
    cmd->tv[0].u = u0;
    v0 = (u32)v;
    cmd->tv[0].v = v0;
    u1 = (u32)(u + w);
    cmd->tv[1].u = u1;
    cmd->tv[1].v = v0;
    cmd->tv[2].u = u0;
    v1 = (u32)(v + h);
    cmd->tv[2].v = v1;
    cmd->tv[3].u = u1;
    cmd->tv[3].v = v1;
    if (drawCmdFlag[0]) {
        w = w * drawScreenScale.x;
        h = h * drawScreenScale.y;
        x = 240.0f - (240.0f - x) * drawScreenScale.x;
        y = 136.0f - (136.0f - y) * drawScreenScale.y;
    }
    x0 = x;
    y0 = y;
    x1 = x + w;
    y1 = y + h;
    cmd->tv[0].z = 0;
    cmd->tv[0].x = x0;
    cmd->tv[0].y = y0;
    cmd->tv[1].y = y0;
    cmd->tv[1].z = 0;
    cmd->tv[1].x = x1;
    cmd->tv[2].x = x0;
    cmd->tv[2].z = 0;
    cmd->tv[2].y = y1;
    cmd->tv[3].x = x1;
    cmd->tv[3].y = y1;
    cmd->tv[3].z = 0;
    return cmd;
}
#else
INCLUDE_ASM(drawCmdCreateSprite);
#endif

INCLUDE_ASM(drawCmdCreateSpriteRec);
INCLUDE_ASM(drawCmdCreateLineG2);
INCLUDE_ASM(drawCmdCreateQuad);
INCLUDE_ASM(menuDrawPartyStatusSlotDraw);

drawCmd_t *j_drawCmdCreateQuad(s32 a1, u32 a2, s32 a3, float a4, float a5, float a6, float a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14)
{
    return drawCmdCreateQuad(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14);
}

INCLUDE_ASM(drawCmdCreateSpriteRotDraw);
INCLUDE_ASM(drawCmdCreateSpriteRot);
INCLUDE_ASM(drawCmdCreateSpriteRotAt);

#ifdef NON_MATCHING
/* 192 of 222 words differ: size 223 vs 222; register allocation differs throughout (s0/s1, f22/f23 swapped) plus pool+count*172 madd (see drawCmdAlloc); one check */
drawCmd_t *drawCmdCreateSpriteRotAtInit(s32 p0, u32 p1, s32 p2, float p3, float p4, float p5, float p6, float p7, float p8, float p9)
{
    drawCmd_t *cmd;
    s16 u0;
    s16 v0;
    s16 u1;
    s16 v1;
    float hh;
    float hw;
    float sh;
    float sw;
    s16 x0;
    s16 x1;
    u16 y0;
    u16 y1;

    if (p1 < 0x1000 && drawCmdCount < 2048) {
        cmd = &drawCmdPool[drawCmdCount];
        memset(cmd, 0, sizeof(drawCmd_t));
        drawCmdCount++;
        if (drawCmdLayerHead[p1] == NULL) {
            drawCmdLayerHead[p1] = cmd;
        } else {
            drawCmdLayerTail[p1]->next = cmd;
        }
        drawCmdLayerTail[p1] = cmd;
        cmd->vertex_count = 4;
        cmd->blend_src = 2;
        cmd->blend_dst = 3;
        cmd->blend_op = 0;
    } else {
        cmd = &drawCmdDummy;
    }
    cmd->layer = p1;
    cmd->type = p0;
    cmd->color = p2;
    u0 = (u32)p3;
    cmd->tv[0].u = u0;
    v0 = (u32)p4;
    cmd->tv[0].v = v0;
    u1 = (u32)(p3 + p5);
    cmd->tv[1].u = u1;
    cmd->tv[1].v = v0;
    cmd->tv[2].u = u0;
    v1 = (u32)(p4 + p6);
    cmd->tv[2].v = v1;
    cmd->tv[3].u = u1;
    cmd->tv[3].v = v1;
    if (drawCmdFlag[0]) {
        p5 = p5 * drawScreenScale.x;
        p6 = p6 * drawScreenScale.y;
        p7 = 240.0f - (240.0f - p7) * drawScreenScale.x;
        p8 = 136.0f - (136.0f - p8) * drawScreenScale.y;
    }
    hh = p6 * (p9 * 0.5f);
    hw = p5 * (p9 * 0.5f);
    cmd->tv[0].z = 0;
    sh = p6 * (p9 / 100.0f) * 0.5f;
    sw = p5 * (p9 / 100.0f) * 0.5f;
    y1 = (s32)(sh + (p8 + hh / 100.0f));
    y0 = (s32)((p8 + hh / -100.0f) - sh);
    x1 = (s32)(sw + (p7 + hw / 100.0f));
    x0 = (s32)((p7 + hw / -100.0f) - sw);
    cmd->tv[0].x = x0;
    cmd->tv[0].y = y0;
    cmd->tv[1].y = y0;
    cmd->tv[1].z = 0;
    cmd->tv[1].x = x1;
    cmd->tv[2].x = x0;
    cmd->tv[2].y = y1;
    cmd->tv[2].z = 0;
    cmd->tv[3].x = x1;
    cmd->tv[3].y = y1;
    cmd->tv[3].z = 0;
    return cmd;
}
#else
INCLUDE_ASM(drawCmdCreateSpriteRotAtInit);
#endif

drawCmd_t *drawCmdCreateSpriteScaledProc(s32 p0, u32 p1, s32 p2, float p3, float p4, float p5, float p6, float p7, float p8, float p9)
{
    drawCmd_t *cmd = drawCmdCreateSpriteRotAtInit(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9);

    cmd->blend_dst = 5;
    cmd->blend_src = 2;
    cmd->blend_op = 0;
    return cmd;
}

#ifdef NON_MATCHING
/* 308 of 333 words differ: 287 of 333, full C; header gap drawScreenScalePctY is s32 not float (cast then a no-op); prologue spill order differs; not tuned */
drawCmd_t *drawCmdCreateSpriteScaled(s32 p0, u32 p1, s32 p2, float *p3, float p4, float p5, float p6, float p7)
{
    drawCmd_t *cmd;
    s16 u0;
    s16 v0;
    s16 u1;
    s16 v1;
    float x0;
    float y0;
    float x1;
    float y1;
    float x2;
    float y2;
    float x3;
    float y3;

    if (p1 < 0x1000 && drawCmdCount < 2048) {
        cmd = &drawCmdPool[drawCmdCount];
        memset(cmd, 0, sizeof(drawCmd_t));
        drawCmdCount++;
        if (drawCmdLayerHead[p1] == NULL) {
            drawCmdLayerHead[p1] = cmd;
        } else {
            drawCmdLayerTail[p1]->next = cmd;
        }
        drawCmdLayerTail[p1] = cmd;
        cmd->vertex_count = 4;
        cmd->blend_src = 2;
        cmd->blend_dst = 3;
        cmd->blend_op = 0;
    } else {
        cmd = &drawCmdDummy;
    }
    cmd->layer = p1;
    cmd->type = p0;
    cmd->color = p2;
    u0 = (u32)p6;
    cmd->tv[0].u = u0;
    v0 = (u32)p7;
    cmd->tv[0].v = v0;
    u1 = (u32)(p6 + p4);
    cmd->tv[1].u = u1;
    cmd->tv[1].v = v0;
    cmd->tv[2].u = u0;
    v1 = (u32)(p7 + p5);
    cmd->tv[2].v = v1;
    cmd->tv[3].u = u1;
    cmd->tv[3].v = v1;
    if (drawCmdFlag[0]) {
        x0 = (240.0f - p3[0]) * (float)drawScreenScalePctX / -100.0f + 240.0f;
        y0 = (136.0f - p3[1]) * (float)drawScreenScalePctY / -100.0f + 136.0f;
        x1 = (float)drawScreenScalePctX * (240.0f - p3[3]) / -100.0f + 240.0f;
        y1 = (float)drawScreenScalePctY * (136.0f - p3[4]) / -100.0f + 136.0f;
        x2 = (float)drawScreenScalePctX * (240.0f - p3[6]) / -100.0f + 240.0f;
        y2 = (float)drawScreenScalePctY * (136.0f - p3[7]) / -100.0f + 136.0f;
        x3 = (float)drawScreenScalePctX * (240.0f - p3[9]) / -100.0f + 240.0f;
        y3 = (float)drawScreenScalePctY * (136.0f - p3[10]) / -100.0f + 136.0f;
        drawCmdCreateSpriteScaledValueB[2] = 0;
        drawCmdCreateSpriteScaledValueB[5] = 0;
        drawCmdCreateSpriteScaledValueB[8] = 0;
        cmd->tv[0].z = (s32)p3[2];
        cmd->tv[0].x = (s32)x0;
        cmd->tv[0].y = (s32)y0;
        drawCmdCreateSpriteScaledValueB[11] = 0;
        drawCmdCreateSpriteScaledValueB[3] = x1;
        drawCmdCreateSpriteScaledValueB[6] = x2;
        drawCmdCreateSpriteScaledValueB[9] = x3;
        drawCmdCreateSpriteScaledValueB[1] = y0;
        drawCmdCreateSpriteScaledValueB[4] = y1;
        drawCmdCreateSpriteScaledValueB[7] = y2;
        drawCmdCreateSpriteScaledValueB[10] = y3;
        cmd->tv[1].z = (s32)p3[5];
        cmd->tv[1].x = (s32)x1;
        cmd->tv[1].y = (s32)y1;
        drawCmdCreateSpriteScaledValueB[0] = x0;
        cmd->tv[2].x = (s32)x2;
        cmd->tv[2].y = (s32)y2;
        cmd->tv[2].z = (s32)p3[8];
        cmd->tv[3].z = (s32)p3[11];
        cmd->tv[3].x = (s32)x3;
        cmd->tv[3].y = (s32)y3;
        return cmd;
    }
    cmd->tv[0].x = (s32)p3[0];
    cmd->tv[0].y = (s32)p3[1];
    cmd->tv[0].z = 0;
    cmd->tv[1].x = (s32)p3[3];
    cmd->tv[1].y = (s32)p3[4];
    cmd->tv[1].z = 0;
    cmd->tv[2].x = (s32)p3[6];
    cmd->tv[2].y = (s32)p3[7];
    cmd->tv[2].z = 0;
    cmd->tv[3].x = (s32)p3[9];
    cmd->tv[3].y = (s32)p3[10];
    cmd->tv[3].z = 0;
    return cmd;
}
#else
INCLUDE_ASM(drawCmdCreateSpriteScaled);
#endif

INCLUDE_ASM(drawFadeUpdate);
INCLUDE_ASM(drawCmdCreateSpriteScalePctInit);
INCLUDE_ASM(drawCmdCreateSpriteScalePct);
INCLUDE_ASM(drawCmdCreateRectScalePct);
INCLUDE_ASM(drawCmdCreatePolyG3);
INCLUDE_ASM(drawCmdCreatePolyG4);
INCLUDE_ASM(drawCmdAllocLayer);
INCLUDE_ASM(drawCmdCreateQuadVerts);

u32 drawCmdCreateQuadVertsArg1(u32 index, u32 *a2)
{
    return drawCmdCreateQuadVerts(index, a2, 1);
}

INCLUDE_ASM(drawCmdCreateQuadVertsArg0);

#ifdef NON_MATCHING
/* 103 of 112 words differ: 103 off: madd for &drawCmdPool[count] (ours shifts, as drawCmdAllocLayer); retail duplicates the tail into both paths; two-return shape gave 110; proto fix GuVertexCV16 */
drawCmd_t *drawCmdCreateLineG2DstAlpha(u32 index, GuVertexCV16 *v)
{
    drawCmd_t *cmd = &drawCmdDummy;

    if (index < 0x1000 && drawCmdCount < 2048) {
        cmd = &drawCmdPool[drawCmdCount];
        memset(cmd, 0, sizeof(drawCmd_t));
        drawCmdCount++;
        if (drawCmdLayerHead[index] == NULL)
            drawCmdLayerHead[index] = cmd;
        else
            drawCmdLayerTail[index]->next = cmd;
        drawCmdLayerTail[index] = cmd;
        cmd->blend_src = 2;
        cmd->blend_dst = 3;
        cmd->blend_op = 0;
        cmd->vertex_count = 4;
    }
    cmd->type = -130;
    cmd->layer = index;
    cmd->vtx.cv[0] = v[0];
    cmd->vtx.cv[1] = v[1];
    cmd->blend_src = 2;
    cmd->blend_dst = 5;
    cmd->blend_op = 0;
    return cmd;
}
#else
INCLUDE_ASM(drawCmdCreateLineG2DstAlpha);
#endif

#ifdef NON_MATCHING
/* 167 of 200 words differ: 167 off, size 201 vs 200: same body shape; madd for &drawCmdPool[count] (ours shifts) shifts the rest; p0/p2 saved regs swapped; float literals need lit_ (data unit) */
drawCmd_t *drawCmdCreateSpriteDstAlpha(s32 p0, u32 p1, s32 p2, float p3, float p4, float p5, float p6, float p7, float p8)
{
    drawCmd_t *cmd;
    u32 u0, v0, u1, v1;
    s16 x0, y0, x1, y1;

    if (p1 < 0x1000 && drawCmdCount < 2048) {
        cmd = &drawCmdPool[drawCmdCount];
        memset(cmd, 0, sizeof(drawCmd_t));
        drawCmdCount++;
        if (drawCmdLayerHead[p1] == NULL)
            drawCmdLayerHead[p1] = cmd;
        else
            drawCmdLayerTail[p1]->next = cmd;
        drawCmdLayerTail[p1] = cmd;
        cmd->vertex_count = 4;
        cmd->blend_src = 2;
        cmd->blend_dst = 3;
        cmd->blend_op = 0;
    } else {
        cmd = &drawCmdDummy;
    }
    cmd->layer = p1;
    cmd->type = p0;
    cmd->color = p2;
    u0 = p3;
    cmd->tv[0].u = u0;
    v0 = p4;
    cmd->tv[0].v = v0;
    u1 = p3 + p5;
    cmd->tv[1].u = u1;
    cmd->tv[1].v = v0;
    cmd->tv[2].u = u0;
    v1 = p4 + p6;
    cmd->tv[2].v = v1;
    cmd->tv[3].u = u1;
    cmd->tv[3].v = v1;
    if (drawCmdFlag[0]) {
        p5 = p5 * drawScreenScale.x;
        p6 = p6 * drawScreenScale.y;
        p7 = 240.0f - (240.0f - p7) * drawScreenScale.x;
        p8 = 136.0f - (136.0f - p8) * drawScreenScale.y;
    }
    x0 = p7;
    y0 = p8;
    x1 = p7 + p5;
    y1 = p8 + p6;
    cmd->tv[0].x = x0;
    cmd->tv[0].y = y0;
    cmd->tv[0].z = 0;
    cmd->tv[1].x = x1;
    cmd->tv[1].y = y0;
    cmd->tv[1].z = 0;
    cmd->tv[2].x = x0;
    cmd->tv[2].y = y1;
    cmd->tv[2].z = 0;
    cmd->tv[3].x = x1;
    cmd->tv[3].y = y1;
    cmd->tv[3].z = 0;
    cmd->blend_src = 2;
    cmd->blend_dst = 5;
    cmd->blend_op = 0;
    return cmd;
}
#else
INCLUDE_ASM(drawCmdCreateSpriteDstAlpha);
#endif

INCLUDE_ASM(drawCmdCreateSpriteDstAlphaInit);
INCLUDE_ASM(drawFreeAllPicturesProc);

#ifdef NON_MATCHING
/* 1 of 2 words differ: nonmatch: retail passes char p3 in a3 without seb; s32 p3 and char p3 both differ, header is char */
s32 drawFreeAllPicturesProcB(s32 p0, u32 p1, u32 p2, s32 p3, float p4, float p5, float p6, float p7, float p8, float p9)
{
    return drawCmdCreateSpriteDstAlphaInit(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9);
}
#else
INCLUDE_ASM(drawFreeAllPicturesProcB);
#endif

INCLUDE_ASM(drawFreeAllPictures);
INCLUDE_ASM(drawFreeScenePictures);
INCLUDE_ASM(drawLoadPicture);
INCLUDE_ASM(drawLoadPictureFile);
INCLUDE_ASM(sndInitStreams);
INCLUDE_ASM(sndStreamDeleteThreads);
INCLUDE_ASM(sndStreamSetStateByte);

s32 sndStreamGetStateByte(s32 index)
{
    return (s32)sndStreamWork[index].stateByte;
}

INCLUDE_ASM(sndStreamGetIndex);
INCLUDE_ASM(sndStreamGetNextIndex);
INCLUDE_ASM(sndStreamCheckActive);
INCLUDE_ASM(sndStreamReset);
INCLUDE_ASM(cmpConfigUpdateInputSet);
INCLUDE_ASM(sndStreamFadeVolumeSet);
INCLUDE_ASM(sndStreamFadeVolume);
INCLUDE_ASM(sndStreamGetVolume);
INCLUDE_ASM(sndStreamGetVolumeSet);
INCLUDE_ASM(sndFadeOutSamples);

s32 sndGetStreamField5c()
{
  return sndStreamWork[0].readState;
}

s32 sndFadeOutSamplesSetEventBit2(sndOutSamplesSetEventBit2Work_t *a1)
{
    return sceKernelSetEventFlag(a1->prev, 2);
}

s32 sndFadeOutSamplesSetEventBit1(sndOutSamplesSetEventBit1Work_t *a1)
{
    return sceKernelSetEventFlag(a1->prev, 1);
}

INCLUDE_ASM(sndStreamClose);
INCLUDE_ASM(sndSeekAtracStream);
INCLUDE_ASM(sndAddAtracStreamData);
INCLUDE_ASM(sndAddAtracStreamDataAsync);
INCLUDE_ASM(sndAtracPrintDecodePos);
INCLUDE_ASM(sndResetBgmAtrac);
INCLUDE_ASM(sndPollStreamFlags);
INCLUDE_ASM(sndStreamStopFade);
INCLUDE_ASM(sndStreamStop);
INCLUDE_ASM(sndStreamRequest);

#ifdef NON_MATCHING
/* 97 of 98 words differ: 97 off: correct; limit select via movz vs retail separate ch/else branches with duplicated wait loop entry */
s32 sndStreamRequestWait(s32 track, s32 ch, s32 volume)
{
    sndStream_t *s;
    s32 limit;

    limit = (ch != 0) ? 312 : 288;
    if (track >= 0 && track < limit) {
        s = &sndStreamWork[ch];
        if (s->active) {
            if (track != s->index) {
                s->nextIndex = track;
                s->busy = 1;
                sceKernelSetEventFlag(s->eventFlag, 2);
                s->scale = 4096;
                s->volume = volume;
                s->bufSize = 0x8000;
            }
        } else {
            s->nextIndex = track;
            s->scale = 4096;
            s->volume = volume;
            s->bufSize = 0x8000;
        }
    }
    do {
        sysWaitFrame(0);
    } while (sndStreamWork[ch].scale);
    return 1;
}
#else
INCLUDE_ASM(sndStreamRequestWait);
#endif

INCLUDE_ASM(sndStreamOpen);
INCLUDE_ASM(sndStreamPlay);
INCLUDE_ASM(sndStreamUpdate);
INCLUDE_ASM(sndThreadBgm);

void dbgClearCharViewMode(void)
{
    dbgCharViewMode = 0;
}

s32 sndThreadBgmRet0(void)
{
    return 0;
}

void sndThreadBgmNop(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5)
{
}
