#include "common.h"
#include "battle/btlBg.h"
#include "battle/btlBgTable22.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "contact/emtEmotion.h"
#include "debug/dbgHit.h"
#include "effect/efcBufu.h"
#include "effect/efcEclipseMirror.h"
#include "effect/efcGry.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcRagnarok.h"
#include "effect/efcSealsRaid.h"
#include "event/evtModel.h"
#include "facility/fclPersona.h"
#include "field/fldAutoMap.h"
#include "field/fldBg.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "gte/gteMatrix.h"
#include "lib/cri/cri.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "lib/libm/libm.h"
#include "lib/sceGiq/sceGiq.h"
#include "lib/sceGu/sceGu.h"
#include "lib/sceGu/sceGuCallback.h"
#include "lib/sceGu/sceGuDrawBuffer.h"
#include "lib/sceGu/sceGuDrawBuffer2.h"
#include "lib/sceGu/sceGuSetCallback2.h"
#include "lib/sceGu/sceGuSwapBuffers.h"
#include "lib/sceGu/sceGuTerm.h"
#include "lib/sceGum/sceGum.h"
#include "lib/sceGum/sceGumScale.h"
#include "lib/sceWave/sceWave.h"
#include "menu/menuCommon.h"
#include "menu/menuWin.h"
#include "menu/mmpAnalyzeMember.h"
#include "movie/movPlayer.h"
#include "quest/qstEditor.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"
#include "section/sceStub_text.h"
#include "sound/sndControl.h"
#include "status/stsStatus.h"
#include "store/storeNet.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"
#include "title/ttlScreen.h"

static inline void drawCopyInvertedClut16(s32 count, u16 *out, sceGiqPicture_t *picture)
{
    const u16 *in = sceGiqPictureGetPalettePixels(picture, 0, 0);
    if (count > 0) {
        u32 i = 0;
        u32 last = count - 1;
        do {
            u16 color = in[i];
            out[i] = color;
            if (color != 0)
                out[i] = color ^ 0xFFF;
        } while (i++ != last);
    }
}

#ifdef NON_MATCHING
static inline __attribute__((always_inline)) void drawFadeDrawQuad(u32 layer, s32 level, f32 x, f32 y)
{
    u32 color = drawFadeUpdateValueB[0] | (drawFadeUpdateValueB[1] << 8) |
                (drawFadeUpdateValueB[2] << 16) | ((u32)level << 24);
    s32 type = drawFadeWork.type;
    f32 u = drawFadeWork.u;
    f32 v = drawFadeWork.v;
    f32 width = drawFadeWork.width;
    f32 height = drawFadeWork.height;
    drawCmd_t *cmd;
    u16 u0, v0, u1, v1;
    s16 x0, y0, x1, y1;
    GuVertexTV16 *vtx1;
    GuVertexTV16 *vtx2;
    GuVertexTV16 *vtx3;

    if (layer >= 0x1000 || drawCmdCount >= 2048) {
        cmd = &drawCmdDummy;
    } else {
        cmd = &drawCmdPool[drawCmdCount];
        memset(cmd, 0, sizeof(*cmd));
        drawCmdCount++;
        if (drawCmdLayerHead[layer] != NULL) {
            drawCmdLayerTail[layer]->next = cmd;
        } else {
            drawCmdLayerHead[layer] = cmd;
        }
        drawCmdLayerTail[layer] = cmd;
        cmd->vertex_count = 4;
        cmd->blend_src = 2;
        cmd->blend_dst = 3;
        cmd->blend_op = 0;
    }

    cmd->layer = layer;
    cmd->type = type;
    cmd->color = color;
    u0 = (u32)u;
    cmd->tv[0].u = u0;
    v0 = (u32)v;
    cmd->tv[0].v = v0;
    vtx1 = &cmd->tv[1];
    u1 = (u32)(width + u);
    vtx1->u = u1;
    vtx1->v = v0;
    vtx2 = &cmd->tv[2];
    vtx2->u = u0;
    v1 = (u32)(height + v);
    vtx3 = &cmd->tv[3];
    vtx2->v = v1;
    vtx3->u = u1;
    vtx3->v = v1;

    if (drawCmdFlag[0]) {
        x = 240.0f - (240.0f - x) * drawScreenScale.x;
        y = 136.0f - (136.0f - y) * drawScreenScale.y;
        width *= drawScreenScale.x;
        height *= drawScreenScale.y;
    }
    x0 = (s32)x;
    y0 = (s32)y;
    x1 = (s32)(x + width);
    y1 = (s32)(y + height);
    cmd->tv[0].z = 0;
    cmd->tv[0].x = x0;
    cmd->tv[0].y = y0;
    vtx1->y = y0;
    vtx1->z = 0;
    vtx1->x = x1;
    vtx2->x = x0;
    vtx2->z = 0;
    vtx2->y = y1;
    vtx3->x = x1;
    vtx3->y = y1;
    vtx3->z = 0;
}
#endif

INCLUDE_DATA(sysPowerTickDelay);
INCLUDE_DATA(lit_F1p5707855_08c135ec);
INCLUDE_DATA(lit_F1p0804334em05_08c135f0);
INCLUDE_DATA(lit_F1p0804273em05_08c135f4);
INCLUDE_DATA(lit_F6p0771em11_08c135f8);
INCLUDE_DATA(lit_F0p6366198_08c135fc);
INCLUDE_DATA(lit_F0p5_08c13600);
INCLUDE_DATA(lit_Fm1p5707855_08c13604);
INCLUDE_DATA(lit_F6p0770944em11_08c13608);
INCLUDE_DATA(lit_F6p123234em17_08c1360c);
INCLUDE_DATA(lit_F256_08c13610);
INCLUDE_DATA(lit_F1_08c13614);
INCLUDE_DATA(lit_Fm1p1359648em11_08c13618);
INCLUDE_DATA(lit_F2p0875723em09_08c1361c);
INCLUDE_DATA(lit_F2p7557314em07_08c13620);
INCLUDE_DATA(lit_F2p4801588em05_08c13624);
INCLUDE_DATA(lit_F0p0013888889_08c13628);
INCLUDE_DATA(lit_F0p041666668_08c1362c);
INCLUDE_DATA(lit_F0p5_08c13630);
INCLUDE_DATA(lit_F0p28125_08c13634);
INCLUDE_DATA(lit_F0p71875_08c13638);
INCLUDE_DATA(lit_F0p00390625_08c1363c);
INCLUDE_DATA(lit_Fm256_08c13640);
INCLUDE_DATA(lit_F0p125_08c13644);
INCLUDE_DATA(lit_Fm8_08c13648);
INCLUDE_DATA(lit_F0p5_08c1364c);
INCLUDE_DATA(lit_F1_08c13650);
INCLUDE_DATA(lit_F256_08c13654);
INCLUDE_DATA(lit_F1p589691em10_08c13658);
INCLUDE_DATA(lit_F2p505076em08_08c1365c);
INCLUDE_DATA(lit_F2p7557314em06_08c13660);
INCLUDE_DATA(lit_F0p0001984127_08c13664);
INCLUDE_DATA(lit_F0p008333334_08c13668);
INCLUDE_DATA(lit_F0p16666667_08c1366c);
INCLUDE_DATA(lit_F0p5_08c13670);
INCLUDE_DATA(lit_F1e30_08c13674);
INCLUDE_DATA(lit_F33554432_08c13678);
INCLUDE_DATA(lit_F1em30_08c1367c);
INCLUDE_DATA(lit_F1e30_08c13680);
INCLUDE_DATA(lit_F2p9802322em08_08c13684);
INCLUDE_DATA(lit_F60_08c13688);
INCLUDE_DATA(lit_F1000_08c1368c);
INCLUDE_DATA(lit_F0p5_08c13690);
INCLUDE_DATA(lit_F2147483600_08c13694);
INCLUDE_DATA(lit_InitStrtodR_08c13698);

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
INCLUDE_DATA(lit_SMIG001PSP_08b971c8);
INCLUDE_DATA(lit_SMIG001PSP_08b977c8);
INCLUDE_DATA(module_sdk_version);

INCLUDE_ASM(sysLoadMigPictures);

s32 sysGetFlushPending(void)
{
    return sysFlushPending;
}

#ifdef NON_MATCHING
/* 17 aligned diffs: fallback ID specialization, saved register and shared validation scheduling */
void sysFlushStart(void)
{
    s32 id = 1;
    s32 count;
    sysGameRec_t *members;
    s32 slot;
    u8 *end;
    u8 *src;
    u32 *dst;
    s32 v;
    u32 v5[8];

    if (!sysFlushPending) {
        sysFlushPending = id;
        if (sysTaskGetMain() == sysGameMainLoop && (fldLocation.sysModeRequest & 0xFFFFEFFF) < 4) {
            count = perPartyList.count;
            memset(v5, 0, sizeof(v5));
            if (count > 0) {
                end = perPartyList.slot + count;
                src = perPartyList.slot;
                dst = v5;
                do {
                    v = *src;
                    src++;
                    *dst++ = v;
                } while (src != end);
            }
            slot = v5[j_rand() & 7];
            members = sysGameWork.member;
            id = members[slot].id;
        }
        sysFlushBufId = id;
        if ((u32)(sysFlushBufId - 1) >= 6) {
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

INCLUDE_DATA(lit_InitFuncIs088047f0_08b97bcc);
INCLUDE_DATA(lit_F58_08c11418);
INCLUDE_DATA(lit_F9_08c1141c);
INCLUDE_DATA(lit_F399_08c11420);
INCLUDE_DATA(lit_F236_08c11424);
INCLUDE_DATA(lit_F14_08c11428);
INCLUDE_DATA(sysFlushDrawValueC);

INCLUDE_ASM(sysFlushDraw);
INCLUDE_ASM(sysAllocBuffers);
INCLUDE_ASM(sysGameTerm);
INCLUDE_DATA(D_08C11430);
INCLUDE_DATA(D_08C11438);

INCLUDE_ASM(utlGetVecAngle);
INCLUDE_ASM(sysExitCallback);
INCLUDE_DATA(lit_SGameExit_08c1369c);

INCLUDE_ASM(sysRegisterExitCallback);
INCLUDE_ASM(sysDeleteExitCallback);

s32 sysPowerCallback(s32 a1, s32 flags)
{
    if (flags & 0x10000) {
        if (sysPowerState) {
            sysPowerState = 2;
        }
        return 0;
    }
    if ((flags & 0x20000) == 0 || !sysPowerState) {
        return 0;
    }
    sysPowerState = 3;
    return 0;
}

INCLUDE_DATA(lit_SSleepCBack_08c136a8);

INCLUDE_ASM(sysRegisterPowerCallback);

void sysUpdateFrame(s32 a1)
{
    s16 status;
    s32 done;
    s32 draw;

    sysGuBeginFrame();
    sysRunFrame(a1);
    sysAddPlayTime(1);
    if (!sysGameFrameDrawn) {
        dbgOverlayDraw();
    }
    if (!sysPowerTickDelay) {
        sceKernelPowerTick(0);
    } else {
        sysPowerTickDelay--;
    }
    qstCheckMemoryStick();
    if (saveUtilityState == 1) {
        sceGuSync(0, 0);
        saveUpdateResult = saveUpdate(sysPadGetPressedBits(), &status);
        saveUpdateStatus = status;
        draw = 0;
    } else if (saveUtilityState == 2) {
        done = 0;
        sceGuSync(0, 0);
        saveInstallUpdate(&done);
        draw = 0;
        if (done) {
            saveUtilityState = 0;
        }
    } else if (ttlStoreCheckActive) {
        sceGuSync(0, 0);
        ttlUpdateStoreCheck();
        draw = 0;
    } else if (!mainValueB || (mainValueB & 0x7FFFF) == 0) {
        draw = 1;
    } else {
        sceGuSync(0, 0);
        adhocUpdateTransferState();
        draw = 0;
    }
    sysMemFreeCallbackNop();
    saveConfirmDialogUpdate(draw);
    saveMsgDialogUpdate(draw);
    sysGuSwapBuffers();
    sysUpdateVcount();
    sysRand();
}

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

INCLUDE_DATA(lit_SPackDatapackBin_08c136b4);

void sysInit(void)
{
  sysRunning = 1;
  sysMemInitTables();
  sceGiqPictureSetMemoryManager(sysMemZallocGiq, sysMemFree_2, 1, 0);
  sceGiqPictureSetMemoryManager2(sysMemZallocGiq, sysMemFree_2, 1, 0);
  dbgClearCharViewMode();
  fileInit();
  fileWaitUmdReady();
  sceUtilityLoadModule(768);
  sceUtilityLoadModule(771);
  sceUtilityLoadModule(769);
  sceUtilityLoadModule(770);
  sysPadInit();
  sysFrameTexBuf = sysMemZalloc(0x110000u);
  fileZallocBuf = sysMemZalloc(0x50000u);
  drawCmdInit();
  sysGuInit();
  drawFadeInit();
  sysFlushFrameEnd = 64;
  sysLoadMigPicturesFlagB[0] = 1;
  sysFlushPending = 0;
  sysFlushFramePos = 0;
  sysLoadMigPicturesCountB = 0;
  drawLoadPicture(3, lit_SMIG001PSP_08b977c8, 0);
  drawLoadPicture(4, lit_SMIG001PSP_08b971c8, 0);
  sysGuBeginFrame();
  drawCmdClearLayers();
  drawCmdDrawAll();
  dbgOverlayDraw();
  sysGuSwapBuffers();
  sysUpdateVcount();
  sndInit();
  sndInitWork();
  sndInitStreams();
  sysInitPlayClock();
  for (;;) {
    s32 status = sysCheckPspFile(lit_SPackDatapackBin_08c136b4, &sysDataPack, 2, 75440);
    if (status == 1) {
      break;
    }
    sceKernelDelayThreadCB(200000);
  }
  drawLoadPictureFile(sysDataPack, 0, 0);
  drawLoadPictureFile(sysDataPack, 2, 1);
  fileFreeBuf(sysDataPack);
}

INCLUDE_DATA(dbgCharViewMode);
INCLUDE_DATA(mainValueB);
INCLUDE_DATA(ttlStoreCheckActive);
INCLUDE_DATA(saveUpdateStatus);
INCLUDE_DATA(saveUpdateResult);
INCLUDE_DATA(saveUtilityState);
INCLUDE_DATA(sysExitCallbackFlag);
INCLUDE_DATA(sysPowerState);
INCLUDE_DATA(sysGameFrameDrawn);
INCLUDE_DATA(sysFlushSampleIndex);
INCLUDE_DATA(sysFlushSampleTimer);
INCLUDE_DATA(sysFlushSamples);
INCLUDE_DATA(D_08CBAFD0);
INCLUDE_DATA(sysLoadMigPicturesCountB);
INCLUDE_DATA(sysLoadMigPicturesFlagB);
INCLUDE_DATA(sysFlushDrawValueD);
INCLUDE_DATA(sysFlushStartFlagB);
INCLUDE_DATA(sysFlushBufId);
INCLUDE_DATA(sysFlushFramePos);
INCLUDE_DATA(sysFlushFrameEnd);
INCLUDE_DATA(sysFlushPending);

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

void sysClearClockRecs(u8 a1)
{
    sysClockRecs_t *p;

    switch (a1) {
    case 0:
        memset(sysClockRecs, 0, sizeof(sysClockRecs));
        return;
    case 1:
    case 2:
        p = sysClockRecs;
        do {
            if (p->group == a1) {
                memset(p, 0, sizeof(*p));
            }
            ++p;
        } while (p != &sysClockRecs[16]);
        break;
    }
}

#ifdef NON_MATCHING
/* 41 of 43 words differ: pseudocode shape ok; gcc inlines memset(p,0,24) as 6 stores, retail calls memset (alignment-1 dest?); void* cast no help */
void sysCallbackRemoveGroup(u8 a1)
{
    s32 group;
    crtCallback_t *p;
    crtCallback_t *cur;
    s32 i;

    group = a1;
    if (group) {
        if (group < 3) {
            p = sysCallbackTable;
            do {
                for (i = p->group;; i = p->group) {
                    cur = p++;
                    if (i != group) {
                        break;
                    }
                    memset(cur, 0, sizeof(crtCallback_t));
                    if ((u8 *)p == sysCallbackWork) {
                        return;
                    }
                }
            } while ((u8 *)p != sysCallbackWork);
        }
    } else {
        memset(sysCallbackTable, 0, sizeof(sysCallbackTable));
    }
}
#else
INCLUDE_ASM(sysCallbackRemoveGroup);
#endif

void sysCallbackRunPost(void)
{
    crtCallback_t *cb;
    s16 count;

    cb = sysCallbackTable;
    do {
        if (cb->phase == 2) {
            sysCallbackArg = cb->args[0];
            sysCallbackRunPostUnreadC = cb->args[1];
            sysCallbackRunPostUnreadD = cb->args[2];
            sysCallbackRunPostUnread = cb->args[3];
            sysCallbackRunPostUnreadB = cb;
            cb->func();
            if (cb->count != 0xFFFF) {
                count = cb->count - 1;
                cb->count = count;
                if (count == 0)
                    cb->phase = 0;
            }
        }
        cb++;
    } while (cb != &sysCallbackTable[16]);
}

#ifdef NON_MATCHING
/* 32 of 28 words differ: a2 is u16 (andi 0xffff) not s16 header; loop shapes (two cursors, single cursor, for) all 27+ words off, gcc unrolls/hoists table end differently */
char *sysCallbackAddPreCount(void (*a1)(void), u16 a2)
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
    i->func = a1;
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

#ifdef NON_MATCHING
/* 3 of 18 words differ: splicer fixed; 3 off: retail beq+nop where gcc fills a beql delay slot with the func load, and a nop vs move v0,zero at the end */
void (*sysCallbackRemove(void (*a1)(void)))(void)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        if (sysCallbackTable[i].phase && sysCallbackTable[i].func == a1) {
            sysCallbackTable[i].phase = 0;
            return sysCallbackTable[i].func;
        }
    }
    return NULL;
}
#else
INCLUDE_ASM(sysCallbackRemove);
#endif

s32 sysCallbackCheck(void (*func)(void))
{
    crtCallback_t *p = sysCallbackTable;

    do {
        if (p->phase != 0 && p->func == func) {
            return 1;
        }
        p++;
    } while ((u8 *)p != sysCallbackWork);
    return 0;
}

#ifdef NON_MATCHING
/* 73 of 116 words differ: remainders of 1e7 and 1e6 come out as shift-add multiplies (16 words longer); retail uses mult/msub for 1e9..1e4 and shifts only for 1000/100/10. value %= C and value -= q * C give the same; the zero stores also schedule before the first srl in ours */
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

char *sysConvertRgb555To8888(u16 *a1, s32 a2, s32 a3)
{
    s32 n = a2 * a3;
    char *result = sysMemZalloc(4 * n);
    u16 *src;
    u32 *dst;
    s32 i;

    if (n) {
        src = a1;
        dst = (u32 *)result;
        for (i = 0; i != n; i++) {
            u32 c = *src;
            s32 r = (c >> 10) & 0x1F;
            s32 b = c & 0x1F;
            s32 g = (c >> 5) & 0x1F;

            if (c) {
                if (b) {
                    b = 8 * b + 7;
                }
                b |= 0xFF000000;
                if (g) {
                    g = 8 * g + 7;
                }
                b |= g << 8;
                if (r) {
                    r = 8 * r + 7;
                }
                *dst = b | (r << 16);
            } else {
                *dst = 0;
            }
            src++;
            dst++;
        }
    }
    return result;
}

INCLUDE_ASM(sysConvertRgb555To4444);

#ifdef NON_MATCHING
/* 77 of 77 words differ: 77 words off incl. register order; Hex-Rays loop nest written as is; not tuned */
char *sysConvertRgbToInit(u8 *a1, u32 a2, u32 a3, s32 a4)
{
    u32 rows;
    char *out;
    u32 cols;
    s32 o;
    s32 by;
    s32 row;
    s32 bx;
    s32 x;
    s32 r;
    s32 y;
    s32 i;
    u32 v;
    u32 n;
    u8 *src;
    char *dst;

    rows = a3 >> 3;
    out = sysMemZalloc(a3 * a2);
    cols = a2 >> 4;
    if (rows) {
        o = 0;
        by = 0;
        row = 0;
        do {
            bx = 0;
            x = 0;
            if (cols) {
                do {
                    r = 0;
                    y = row;
                    do {
                        v = a2 * y;
                        if (a4 == 8) {
                            src = &a1[v + x];
                            i = 0;
                            dst = &out[o];
                            do {
                                *dst++ = *src++;
                                i++;
                            } while (i != 16);
                            o += 16;
                        } else {
                            src = &a1[v >> 1];
                            dst = &out[o];
                            for (i = 0; i != 16; i++) {
                                n = src[(u32)(i + x) >> 1];
                                v = n & 0xF;
                                if (i & 1) {
                                    v = n >> 4;
                                }
                                *dst++ = v;
                            }
                            o += 16;
                        }
                        r++;
                        y = r + row;
                    } while (r != 8);
                    bx++;
                    x += 16;
                } while (cols != bx);
            }
            by++;
            row += 8;
        } while (rows != by);
    }
    return out;
}
#else
INCLUDE_ASM(sysConvertRgbToInit);
#endif

INCLUDE_DATA(sysGimTemplate_0);
INCLUDE_DATA(lit_InitCreateGim_08b97c28);
INCLUDE_DATA(sysGimTemplate_1);
INCLUDE_DATA(lit_InitCreateGim_08b97c78);
INCLUDE_DATA(lit_InitCreateGim_08b97c88);
INCLUDE_DATA(lit_InitCreateGim_08b97c98);
INCLUDE_DATA(lit_SMIG001PSP_08b97ca8);

INCLUDE_ASM(sysCreateGim);
INCLUDE_ASM(sysCallbackAddPreGroup);
INCLUDE_ASM(sysCallbackAddPostCount);

#ifdef NON_MATCHING
/* 31 of 29 words differ: nonmatch: pseudocode loop shape (scan/p lag) tried; compiler hoists table and the p==NULL test; earlier plain for-loop 27 off */
crtCallback_t *sysCallbackAdd(void (*a1)(void), u8 a2)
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

#ifdef NON_MATCHING
/* 117 of 119 words differ: nonmatch 117 (16 reg-only): current sysTim_t/sysTimBlock_t suffice (no gap now). Unified tail (clut=NULL,w=h=0 default, one sysCreateGim call) and p_block=&tim->block gave 118->117. Retail frame 64 spills size (sw a1,0(sp); lw t2,0(sp)), keeps tim in s0 through the clut loop and takes image = (tim + p_block->size) + 8 via tim not p_block; ours reuses p_block as base so s0 dies. Untried: a distinct pseudo for p_block so CSE cannot fold &tim->block */
char *sysCreateGimFromTex(sysTim_t *tim, size_t *size, s32 a3)
{
  s32 shift;
  sysTimBlock_t *image;
  sysTimBlock_t *p_block;
  u16 *pal;
  u32 *clut;
  s32 w;
  s32 h;
  s32 i;
  s32 r;
  s32 g;
  s32 b;
  u32 col;
  s32 width;
  s32 height;
  char *pixels;

  shift = tim->flags & 7;
  clut = NULL;
  w = 0;
  h = 0;
  if (tim->flags & 8)
  {
    p_block = &tim->block;
    w = p_block->w;
    h = p_block->h;
    pal = (u16 *)(tim + 1);
    clut = (u32 *)sysMemZalloc(4 * w * h);
    for (i = 0; i != w * h; i++)
    {
      col = pal[i];
      if (col)
      {
        r = col & 0x1F;
        g = (col >> 5) & 0x1F;
        b = (col >> 10) & 0x1F;
        if (r)
          r = 8 * r + 7;
        if (g)
          g = 8 * g + 7;
        if (b)
          b = 8 * b + 7;
        clut[i] = r | 0xFF000000 | (g << 8) | (b << 16);
      }
      else
        clut[i] = 0;
    }
    image = (sysTimBlock_t *)((u8 *)&tim->block + p_block->size);
  }
  else
    image = &tim->block;
  width = image->w << shift;
  height = image->h;
  pixels = sysConvertRgbToInit((u8 *)(image + 1), width, height, a3);
  return sysCreateGim(pixels, width, height, clut, w, h, size);
}
#else
INCLUDE_ASM(sysCreateGimFromTex);
#endif

char *sysCreateGimAlloc(u8 *a1, u32 a2, u32 a3, u16 *a4, s32 a5, s32 a6, size_t *a7)
{
    s32 n;
    u32 *clut;
    u32 *dst;
    u16 *src;
    s32 i;
    u32 c;
    u32 r;
    u32 g;
    u32 b;

    n = a5 * a6;
    clut = sysMemZalloc(4 * n);
    dst = clut;
    src = a4;
    for (i = 0; i != n; i++) {
        c = *src;
        b = (c >> 10) & 0x1F;
        r = c & 0x1F;
        g = (c >> 5) & 0x1F;
        if (*src != 0) {
            if (r != 0) {
                r = r * 8 + 7;
            }
            r |= 0xFF000000;
            if (g != 0) {
                g = g * 8 + 7;
            }
            r |= g << 8;
            if (b != 0) {
                b = b * 8 + 7;
            }
            *dst = r | (b << 16);
        } else {
            *dst = 0;
        }
        src++;
        dst++;
    }
    return sysCreateGim(sysConvertRgbToInit(a1, a2, a3, 8), a2, a3, clut, a5, a6, a7);
}

INCLUDE_ASM(sysCreateGimAllocInit);

void sysTaskSetMain(sysTaskFunc_t task)
{
    sysMainTask = task;
}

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

void sysRunPostFrame(void)
{
    sysCallbackRunPost();
    menuDrawAll();
    sysTaskRunning = 0;
    sysTaskFrameCount++;
}

sysTaskFunc_t sysTaskGetMain(void)
{
    return sysMainTask;
}

INCLUDE_ASM(sysTaskGetMainProc);

void sysClockReset(void)
{
    sceRtcGetCurrentClockLocalTime(&sysClockDateTime);
    sceRtcGetTick(&sysClockDateTime, &sysClockStartTick);
}

INCLUDE_DATA(sysPlayTime);

void sysAddPlayTime(s32 a1)
{
    if (sysPlayTime != -1)
        sysPlayTime += a1;
}

INCLUDE_ASM(sysClockGetElapsedSec);
INCLUDE_ASM(sysClockGetElapsedFrames);

sysSlotRec_t *sysGetGameBufEntry(s32 slot)
{
    return &sysGameBuf[slot];
}

sysSlotSize_t *sysGetGameBufEntryGet(s32 index)
{
    return &sysLoadSlotRecs[index];
}

INCLUDE_DATA(sysGameLoadSlot);
INCLUDE_DATA(sysGameLoadFileBase);
INCLUDE_DATA(sysGameLoadCount);
INCLUDE_DATA(sysLoadSlotRecs);
INCLUDE_DATA(sysGameBuf);

INCLUDE_ASM(sysGetGameBufEntryLoad);

void sysGameInit(void)
{
  menuResetWork();
  memset(sysGameBuf, 0, sizeof(sysGameBuf));
  sysGameLoadSlot = 1;
  sysGameLoadCount = 1;
  sysGameLoadFileBase = 277;
  fileBnpStartLoad(7000, cmbCharaTable, sysGetGameBufEntryLoad);
  fileBnpLoadWait();
  sysFlushStart();
  sysGameLoadSlot = 2;
  sysGameLoadCount = 18;
  sysGameLoadFileBase = 278;
  fileBnpStartLoad(7000, sysGameBnpFiles2, sysGetGameBufEntryLoad);
  fileBnpLoadWait();
  sysGameLoadSlot = 3;
  sysGameLoadCount = 13;
  sysGameLoadFileBase = 280;
  fileBnpStartLoad(7000, sysGameBnpFiles1, sysGetGameBufEntryLoad);
  fileBnpLoadWait();
  sysGameLoadSlot = 4;
  sysGameLoadCount = 7;
  sysGameLoadFileBase = 282;
  fileBnpStartLoad(7000, sysGameBnpFiles0, sysGetGameBufEntryLoad);
  fileBnpLoadWait();
  sysGameLoadSlot = 5;
  sysGameLoadCount = 28;
  sysGameLoadFileBase = 284;
  fileBnpStartLoad(7000, sysGameFuncTable, sysGetGameBufEntryLoad);
  fileBnpLoadWait();
  sysGameLoadSlot = 6;
  sysGameLoadCount = 24;
  sysGameLoadFileBase = 286;
  fileBnpStartLoad(7000, sysGameBnpFiles3, sysGetGameBufEntryLoad);
  fileBnpLoadWait();
  sysFlushStart();
  sysGameInitLoad();
  sndInitSystemSe();
  memset(&sysFlags, 0, 0x408u);
  menuMoneyWinGetTextNop();
  qstInitSaveHeaders();
  mapResetDrawParams();
  gteInitDepthScale();
  sysBootHideSaveText();
  sysMainTask = sysTaskBoot;
  sysFlushPendingFrames();
}

void sysInitPlayClock(void)
{
    sysClearClockRecs(0);
    sysCallbackRemoveGroup(0);
    sysPlayTime = 0;
    sysMainTask = sysGameInit;
    sceRtcGetCurrentClockLocalTime(&sysClockDateTime);
    sceRtcGetTick(&sysClockDateTime, &sysClockStartTick);
}

void sysPadInit(void)
{
    s32 *p;

    sysPadFlag = 0;
    sceCtrlSetSamplingMode(1);
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetIdleCancelThreshold(64, -1);
    p = sysPadRepeatDelays;
    do {
        *p = 12;
        p++;
    } while (p != sysPadState);
}

u32 sysGetPadHeld()
{
  return sysPadHeld;
}

s32 sysPadGetPressedBits(void)
{
    return ~sysPadHeldPrev & sysPadHeld;
}

INCLUDE_DATA(sysPadTable);

INCLUDE_ASM(sysPadGetTriggerBits);
INCLUDE_ASM(dbgPadCheckHeld);
INCLUDE_ASM(sysPadCheckPressed);

INCLUDE_DATA(sysPadRepeatTimers);
INCLUDE_DATA(sysPadRepeatDelays);
INCLUDE_DATA(sysPadState);
INCLUDE_DATA(sysPadFlag);

s32 sysPadGetRepeatBits(s32 mask)
{
    s32 i;
    s32 bits = 0;

    for (i = 0; i < 12; i++) {
        if (sysPadRepeatTimers[i]) {
            bits |= sysPadTable[i];
        }
    }
    return bits & mask;
}

s32 sysPadGetAnalogX(void)
{
    return sysPadAnalogX;
}

INCLUDE_DATA(sysPadAnalogY);
INCLUDE_DATA(sysPadAnalogX);
INCLUDE_DATA(sysPadHeldPrev);
INCLUDE_DATA(sysPadHeld);
INCLUDE_DATA(D_08CBB2AC);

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

void sysPadRead(void)
{
    SceCtrlData pad;
    u8 *timer;
    u32 *mask;
    s32 *delay;
    s32 *count;

    sysPadHeldPrev = sysPadHeld;
    sceCtrlReadBufferPositive(&pad, 1);
    sysPadHeld = pad.Buttons;
    sysPadAnalogX = 128;
    sysPadAnalogY = 128;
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
    timer = sysPadRepeatTimers;
    mask = sysPadTable;
    delay = sysPadRepeatDelays;
    count = sysPadState;
    for (; timer != &sysPadRepeatTimers[12]; timer++, mask++, delay++, count++) {
        *timer = 0;
        if (*mask & sysPadHeld) {
            if (++*count > *delay / 10) {
                *count = 0;
                if (!sysGetFrameInterval()) {
                    *delay = *delay * 85 / 100;
                    if (*delay < 15) {
                        *delay = 15;
                    }
                } else {
                    *delay = *delay * 40 / 100;
                    if (*delay < 12) {
                        *delay = 12;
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

#ifdef NON_MATCHING
/* 3 of 5 words differ: 3 reg-only: retail lui v0, lw v1, and v0,a0,v1; ours lui v1, lw v0 (global value lands in v0); operand swap, local, if/return, != 0 tried */
s32 sysPadCheckHeld(s32 a1)
{
    return (a1 & sysPadHeld) != 0;
}
#else
INCLUDE_ASM(sysPadCheckHeld);
#endif

s32 sysPadCheckTrigger(u32 mask)
{
    return ((s32)mask & sysPadHeld) != 0 && (mask & sysPadHeldPrev) == 0;
}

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
/* 17 aligned diffs: mask and timer-loop register allocation; one-past timer address names the next symbol in retail */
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
    timer = sysPadRepeatTimers;
    bit = sysPadTable;
    bits = 0;
    do {
        if (*timer++) {
            bits |= *bit;
        }
        bit++;
    } while (timer != &sysPadRepeatTimers[12]);
    return bits & mask;
}
#else
INCLUDE_ASM(sysPadCheckRepeat);
#endif

s32 sysPadCheckTriggerBits(s32 a1)
{
    u8 *trigger;
    u32 *table;
    s32 bits;

    trigger = sysPadTrigger;
    table = sysPadTable;
    bits = 0;
    do {
        if (*trigger++)
            bits |= *table;
        table++;
    } while (trigger != &sysPadTrigger[12]);
    return (bits & a1) != 0;
}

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

float sysGuGetFovDeg(void)
{
    return sysGuFovDeg;
}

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

s32 sysUpdateVcount(void)
{
    u32 vcount = sceDisplayGetVcount();
    s32 prev = sysFrameVcount;

    sysFrameVcount = vcount;
    return sysFrameVblanks = vcount - prev;
}

s32 sysGetFrameVblanks(void)
{
    return sysFrameVblanks;
}

INCLUDE_ASM(drawGuFillRect);

void sysReadFrameVcount(void)
{
    sysFrameVcount = sceDisplayGetVcount();
}

#ifdef NON_MATCHING
/* 72 of 76 words differ: far off: target has an aligned loop (lw/sw) and an unaligned loop (lwl/lwr, needs packed struct, none in project types) selected at runtime; drafted single loop */
void sysReadFrameVcountProc(u32 *a1)
{
    s32 offset;
    sysSetBattleEncounterWork_t *src;
    sysSetBattleEncounterWork_t *end;
    u32 *dst;
    u32 *px;

    offset = 0;
    if (sysFrameCount % 2 != 1) {
        offset = 0x88000;
    }
    src = (sysSetBattleEncounterWork_t *)((u8 *)sceGeEdramGetAddr() + offset);
    end = src + 0xBF40;
    dst = a1;
    do {
        *(sysSetBattleEncounterWork_t *)dst = *src;
        src++;
        dst += 4;
    } while (src != end);
    for (px = a1; px != a1 + 0x2FD00; px++) {
        *px |= 0xFF000000;
    }
}
#else
INCLUDE_ASM(sysReadFrameVcountProc);
#endif

INCLUDE_ASM(sysInvertFrameBuf);

void sysReadFrameVcountNop(s32 a1)
{
}

INCLUDE_DATA(lit_InitGuSetView_08b97cb8);
INCLUDE_DATA(lit_F3p1415927_08c1143c);
INCLUDE_DATA(lit_F180_08c11440);
INCLUDE_DATA(lit_F1p7647059_08c11444);
INCLUDE_DATA(lit_F1_08c11448);
INCLUDE_DATA(lit_F1000000_08c1144c);

#ifdef NON_MATCHING
/* 37 of 64 words differ: mapGetViewEye/Center return ScePspFVector3 by value (proto_fixes): retail copies 16-aligned return temps; float literals and up vector need lit_ names (sysMain not data unit) */
void sysGuSetView(void)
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

void sysGuBeginFrame(void)
{
    s32 frame = sysFrameCount;
    s32 psm;
    void *fbp;

    psm = sysGuBeginFrameValueB == 0 ? GU_PSM_8888 : GU_PSM_5551;
    if ((frame ^ 1) & 1) {
        fbp = NULL;
    } else {
        fbp = (void *)0x88000;
    }
    sceGuStart(GU_DIRECT, sysGuBuf, 0x100000);
    sceGuClear(7);
    sceGuDrawBuffer(psm, fbp, 512);
    sceGuDepthBuffer((void *)0x110000, 512);
    sceGuOffset(2048 - 480 / 2, 2048 - 272 / 2);
    sceGuViewport(2048, 2048, 480, 272);
    sceGuDepthRange(0xFFFF, 4096);
    sceGuEnable(GU_SCISSOR_TEST);
    sceGuScissor(0, 0, 480, 272);
    sceGuClearColor(0);
    sceGuClearDepth(0);
    sceGuClearStencil(0);
    sceGuClear(7);
    sysGuSetView();
    sceGuDisable(GU_FOG);
    sceGuFog(0.0f, 65536.0f, 0xFF000000);
    sceGuDisable(GU_LIGHTING);
    sceGuAmbient(0xFF404040);
    sceGuMaterial(1, 0xFFFFFFFF);
    sceGuEnable(GU_BLEND);
    sceGuEnable(GU_TEXTURE_2D);
    sceGuEnable(GU_CLIP_PLANES);
    sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
    sceGuTexFunc(GU_TFX_MODULATE, GU_TCC_RGBA);
    sceGuTexWrap(1, 1);
    if (sysGuState != 0) {
        switch (sysGuState) {
        case 1: sceGuTexFilter(0, 0); break;
        case 2: sceGuTexFilter(0, 1); break;
        case 3: sceGuTexFilter(1, 0); break;
        case 4: sceGuTexFilter(1, 1); break;
        case 5: sceGuTexFilter(4, 0); break;
        case 6: sceGuTexFilter(4, 1); break;
        case 7: sceGuTexFilter(5, 0); break;
        case 8: sceGuTexFilter(5, 1); break;
        case 9: sceGuTexFilter(6, 0); break;
        case 10: sceGuTexFilter(6, 1); break;
        case 11: sceGuTexFilter(7, 0); break;
        case 12: sceGuTexFilter(7, 1); break;
        }
    }
    sceGuPatchDivide(sysGuPatchDivide, sysGuPatchDivide);
    sceGumMatrixMode(GU_MODEL);
    sceGumLoadIdentity();
    if (!sysGuFlag)
        sceGuDisplay(1);
}

void sysGuInit(void)
{
  f32 pos[4];
  sysFrameInterval = 1;
  sceKernelChangeCurrentThreadAttr(0, 0x4000u);
  sceGuInit();
  sceGuDisplay(0);
  sceGuStart(GU_DIRECT, &sysGuBuf, 0x100000);
  sceGuDrawBuffer(GU_PSM_8888, NULL, 512);
  sceGuDispBuffer(480, 272, (void *)0x88000, 512);
  sceGuDepthBuffer((void *)0x110000, 512);
  sceGuOffset(0x710u, 0x778u);
  sceGuViewport(2048, 2048, 480, 272);
  sceGuDepthRange(50000, 10000);
  sceGuBlendFunc(GU_ADD, GU_SRC_ALPHA, GU_ONE_MINUS_SRC_ALPHA, 0, 0);
  sceGuEnable(GU_BLEND);
  sceGuScissor(0, 0, 480, 272);
  sceGuEnable(GU_SCISSOR_TEST);
  sceGuDepthFunc(7);
  sceGuEnable(GU_DEPTH_TEST);
  sceGuFrontFace(0);
  sceGuShadeModel(1);
  sceGuEnable(GU_CLIP_PLANES);
  sceGuLightColor(0, GU_DIFFUSE, 0xFFC0C0C0);
  sceGuLightColor(0, GU_SPECULAR, 0xFFFFFFFF);
  pos[0] = -1.0;
  pos[1] = 1.0;
  pos[2] = 1.0;
  sceGuLight(0, 0, 6, pos);
  sceGuEnable(GU_LIGHT0);
  sceGuEnable(GU_LIGHTING);
  sceGuAmbient(0xFF808080);
  sceGuColor(0xFFFFFFFF);
  sceGumSetMatrixStack(&sysGuMatrix, 8, 8, 32, 0);
  sceGumMatrixMode(GU_PROJECTION);
  sceGumLoadIdentity();
  sysGuFovDeg = 30.0;
  sceGumPerspective(0.5235988f, 1.7647059f, 1.0f, 100.0f);
  sceGumMatrixMode(GU_MODEL);
  sceGuClearColor(0xFF000000);
  sceGuClearDepth(0);
  sceGuClearStencil(0);
  sceGuFinish();
  sceGuSync(0, 0);
  sceDisplayWaitVblankStartCB();
  sceDisplaySetMode(0, 480, 272);
  sysGuFlag = 0;
  sysGuState = 0;
}

INCLUDE_DATA(sysGuSwapVblanks);
INCLUDE_DATA(sysGuSwapLastVcount);
INCLUDE_DATA(sysGuPatchDivide);

#ifdef NON_MATCHING
/* 33 aligned diffs: load-percent division register allocation and store scheduling */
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
        s32 gpu = 100 * (gpuEnd - sysFrameStartTime) / 16667;
        s32 vblanks = vcount - sysGuSwapLastVcount;
        s32 cpu = 100 * (cpuEnd - sysFrameStartTime) / 16667;
        sysCpuLoadPct = cpu;
        sysGuSwapVblanks = vblanks;
        sysGpuLoadPct = gpu;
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

INCLUDE_DATA(dbgPerfMeter);
INCLUDE_DATA(sysFrameCount);
INCLUDE_DATA(sysFrameVblanks);
INCLUDE_DATA(sysFrameVcount);
INCLUDE_DATA(sysGpuLoadPct);
INCLUDE_DATA(sysCpuLoadPct);
INCLUDE_DATA(sysFrameStartTime);
INCLUDE_DATA(sysGuState);
INCLUDE_DATA(sysGuFlag);
INCLUDE_DATA(sysGuBeginFrameValueB);
INCLUDE_DATA(sysGuFovDeg);
INCLUDE_DATA(sysFrameInterval);
INCLUDE_DATA(sysGuMatrix);
INCLUDE_DATA(D_08CBB320);
INCLUDE_DATA(lit_SCPUD_08c136c8);
INCLUDE_DATA(lit_SGPUD_08c136d4);
INCLUDE_DATA(lit_SUSEMEMDREMAINMEMD_08c136e0);
INCLUDE_DATA(lit_SFRAMEDDPRGDPCNTD_08c136fc);
INCLUDE_DATA(lit_SGamePlayingTime03d02d02d_08c1371c);
INCLUDE_DATA(lit_SIL02d_08c1373c);
INCLUDE_DATA(lit_SCF02d_08c13744);

#ifdef NON_MATCHING
/* 11 aligned diffs: time-format reciprocal registers and constant scheduling; seven string relocations also differ */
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
        v[4] = v[0] = 0x8F00;
        v[5] = load + 80;
        v[2] = 2;
        v[6] = 9;
        v[3] = 0;
        v[7] = 0;
        sceGuDrawArray(GU_SPRITES, 0x800118, 2, NULL, v);

        load = sysGpuLoadPct;
        v = sceGuGetMemory(16);
        v[1] = 272;
        v[0] = 0x800F;
        v[4] = 0x800F;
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

void sysMemInitTables(void)
{
    sysMemAllocCount = 0;
    sysMemAlloc16Count = 0;
    sysMemInitTablesUnread = 0;
    memset(sysMemAllocPtrs, 0, sizeof(sysMemAllocPtrs));
    memset(sysMemAllocSizes, 0, sizeof(sysMemAllocSizes));
    memset(sysMemInitBuf, 0, sizeof(sysMemInitBuf));
    sysMemUsedBytes = 0;
}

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

void sysMemFree_0(void *ptr)
{
    void **entry;
    s32 i = 0;

    if (ptr != NULL) {
        entry = sysMemAllocPtrs;
        do {
            void *candidate = *entry++;
            if (((u32)candidate ^ (u32)ptr) == 0) {
                memset(ptr, 221, sysMemAllocSizes[i]);
                break;
            }
        } while (++i != 2048);
        free(ptr);
    }
}

INCLUDE_DATA(lit_SAlcDAlc16DAllBytesDN_08c1374c);
INCLUDE_DATA(lit_SDisc0PSPGAMEPARAMSFO_08c1376c);
INCLUDE_DATA(lit_SDisc0SceLbn0xdcc0Size0x2_08c13788);
INCLUDE_DATA(lit_SDisc0PSPGAMEICON1PMF_08c137a8);
INCLUDE_DATA(lit_SDisc0SceLbn0xdcd0Size0x6_08c137c4);
INCLUDE_DATA(lit_SDisc0PSPGAMEPIC1PNG_08c137e8);
INCLUDE_DATA(lit_SDisc0SceLbn0xddb0Size0x1_08c13804);
INCLUDE_DATA(lit_SDisc0PSPGAMEICON0PNG_08c13828);
INCLUDE_DATA(lit_SDisc0SceLbn0xdde0Size0x3_08c13844);
INCLUDE_DATA(lit_SDisc0PSPGAMESYSDIRBOOTBI_08c13864);
INCLUDE_DATA(lit_SDisc0SceLbn0xddf0Size0x6_08c13884);
INCLUDE_DATA(lit_SDisc0PSPGAMEINSDIRICON0P_08c138a8);
INCLUDE_DATA(lit_SDisc0SceLbn0xea80Size0x3_08c138cc);
INCLUDE_DATA(lit_SDisc0PSPGAMEINSDIRPIC1PN_08c138ec);
INCLUDE_DATA(lit_SDisc0SceLbn0xea90Size0x1_08c1390c);
INCLUDE_DATA(lit_SDisc0PSPGAMEINSDIRI020DA_08c13930);
INCLUDE_DATA(lit_SDisc0SceLbn0xeac0Size0xf_08c13950);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRSdataV_08c13974);
INCLUDE_DATA(lit_SDisc0SceLbn0x2cec0Size0x_08c139a0);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRSdataB_08c139c4);
INCLUDE_DATA(lit_SDisc0SceLbn0x2dea0Size0x_08c139ec);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRPackDa_08c13a10);
INCLUDE_DATA(lit_SDisc0SceLbn0x43d90Size0x_08c13a3c);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRPackP2_08c13a60);
INCLUDE_DATA(lit_SDisc0SceLbn0x43dc0Size0x_08c13a8c);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRPackMo_08c13ab0);
INCLUDE_DATA(lit_SDisc0SceLbn0x61a50Size0x_08c13adc);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRPackMo_08c13b00);
INCLUDE_DATA(lit_SDisc0SceLbn0x627a0Size0x_08c13b2c);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRPackMo_08c13b50);
INCLUDE_DATA(lit_SDisc0SceLbn0x63580Size0x_08c13b7c);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRPackMo_08c13ba0);
INCLUDE_DATA(lit_SDisc0SceLbn0x63f30Size0x_08c13bcc);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRPackMo_08c13bf0);
INCLUDE_DATA(lit_SDisc0SceLbn0x648e0Size0x_08c13c1c);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRPackMo_08c13c40);
INCLUDE_DATA(lit_SDisc0SceLbn0x667c0Size0x_08c13c6c);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRPackMo_08c13c90);
INCLUDE_DATA(lit_SDisc0SceLbn0x67a00Size0x_08c13cbc);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRPackMo_08c13ce0);
INCLUDE_DATA(lit_SDisc0SceLbn0x6a5d0Size0x_08c13d0c);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRPackMo_08c13d30);
INCLUDE_DATA(lit_SDisc0SceLbn0x6af70Size0x_08c13d5c);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRPackMo_08c13d80);
INCLUDE_DATA(lit_SDisc0SceLbn0x6f9b0Size0x_08c13dac);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRPackMo_08c13dd0);
INCLUDE_DATA(lit_SDisc0SceLbn0x70c00Size0x_08c13dfc);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRPackMo_08c13e20);
INCLUDE_DATA(lit_SDisc0SceLbn0x72260Size0x_08c13e4c);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRPackMo_08c13e70);
INCLUDE_DATA(lit_SDisc0SceLbn0x75300Size0x_08c13e9c);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRPackMo_08c13ec0);
INCLUDE_DATA(lit_SDisc0SceLbn0x76790Size0x_08c13eec);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRPackMo_08c13f10);
INCLUDE_DATA(lit_SDisc0SceLbn0x76c60Size0x_08c13f3c);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRPackMo_08c13f60);
INCLUDE_DATA(lit_SDisc0SceLbn0x7c210Size0x_08c13f8c);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRPackMo_08c13fb0);
INCLUDE_DATA(lit_SDisc0SceLbn0x826d0Size0x_08c13fdc);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRPackMo_08c14000);
INCLUDE_DATA(lit_SDisc0SceLbn0x83e70Size0x_08c1402c);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRPackMo_08c14050);
INCLUDE_DATA(lit_SDisc0SceLbn0x84e20Size0x_08c1407c);

INCLUDE_ASM(sysMemPrintStats);

char *sysMemZalloc(size_t size)
{
  char *v3;
  v3 = memalign(0x10, size);
  if (v3)
    memset(v3, 0, size);
  return v3;
}

void *sysMemZalloc3(size_t size)
{
  char *v3;
  v3 = memalign(0x10, size);
  if (v3)
    memset(v3, 0, size);
  return v3;
}

void *sysMemZallocGiq(size_t size)
{
  void *p;
  p = memalign(0x10, size);
  if (p)
    memset(p, 0, size);
  return p;
}

void sysMemFree(void *ptr)
{
    void **entry;
    s32 i = 0;

    if (ptr != NULL) {
        entry = sysMemAllocPtrs;
        do {
            void *candidate = *entry++;
            if (((u32)candidate ^ (u32)ptr) == 0) {
                memset(ptr, 221, sysMemAllocSizes[i]);
                break;
            }
        } while (++i != 2048);
        free(ptr);
    }
}

void sysMemFree_1(void *ptr)
{
    void **entry;
    s32 i = 0;

    if (ptr != NULL) {
        entry = sysMemAllocPtrs;
        do {
            void *candidate = *entry++;
            if (((u32)candidate ^ (u32)ptr) == 0) {
                memset(ptr, 221, sysMemAllocSizes[i]);
                break;
            }
        } while (++i != 2048);
        free(ptr);
    }
}

void sysMemFree_2(void *ptr)
{
    void **entry;
    s32 i = 0;

    if (ptr != NULL) {
        entry = sysMemAllocPtrs;
        do {
            void *candidate = *entry++;
            if (((u32)candidate ^ (u32)ptr) == 0) {
                memset(ptr, 221, sysMemAllocSizes[i]);
                break;
            }
        } while (++i != 2048);
        free(ptr);
    }
}

s32 fileGetBnpBusy()
{
  return fileBnpBusy;
}

void fileSetBnpBusy(s32 a1)
{
  fileBnpBusy = a1;
}

INCLUDE_ASM(fileCheckUmdReadable);

void packGetEntry(u32 *pack, s32 index, void **data, u32 *size)
{
    u32 headerSize;
    u32 entryOffset;
    const u32 *p;
    u32 len;
    s32 i;

    headerSize = *pack * 4 + 4;
    if ((headerSize & 0xF) != 0)
        headerSize = (headerSize & ~0xF) + 16;

    len = pack[index + 1];
    p = pack + 1;
    *size = len;
    entryOffset = headerSize;

    for (i = 0; i < index; i++) {
        len = *p++;
        if (len & 0xF)
            len = (len & ~0xF) + 16;
        entryOffset += len;
    }
    *data = (char *)pack + entryOffset;
}

void fileFreeBuf(void *a1)
{
    if (a1) {
        sysMemFree_0(a1);
    }
}

SceUID fileOpen(const char *a1, s32 a2, SceMode a3)
{
  char **i;

  for (i = fileLbnTable; strcmp(*i, a1); i += 2)
    ;
  return sceIoOpen(i[1], a2, a3);
}

s32 fileOpenAsync(const char *path, s32 flags, SceMode mode)
{
    char **p;

    for (p = fileLbnTable; strcmp(*p, path) != 0; p += 2) {
    }
    return sceIoOpenAsync(p[1], flags, mode);
}

INCLUDE_ASM(fileOpenWait);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRS_08c140a0);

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

#ifdef NON_MATCHING
/* 13 of 23 words differ: retest */
void fileCriErrCallback(const char *a1, void *a2, void *a3, char *a4)
{
    const char *p;
    const s8 *q;
    s32 c;

    fileCriErrFlag = 0;
    if (D_08C1A268 == 0) {
        fileCriErrFlag = 1;
    } else if (*a1 == D_08C1A268) {
        q = fileCriErrCallbackBuf;
        p = a1;
        do {
            c = *q++;
            if (c == 0) {
                fileCriErrFlag = 1;
                break;
            }
        } while (*++p == c);
    }
    criErr_Printf(a1, a2, a3, a4);
}
#else
INCLUDE_ASM(fileCriErrCallback);
#endif

INCLUDE_DATA(fileDrmKey);

INCLUDE_ASM(fileIoctlSetKey);

char *sysMemZallocCallback(s32 a1, size_t a2)
{
    return sysMemZalloc2(a2, 1);
}

void sysMemFreeCallback(void *obj, void *ptr)
{
    sysMemFree_0(ptr);
}

void sysMemFreeCallbackNop(void)
{
}

s32 cpkGetFileSize(u16 a1)
{
    u32 size[4];

    criFsBinder_GetFileSizeById(cpkBinderHn, a1, size);
    return size[0];
}

INCLUDE_ASM(cpkGetBinderSize);
INCLUDE_ASM(cpkGetBinderSizeProc);

s32 cpkOpenPackProc(void)
{
    u32 size = 0;

    mfci_get_adr_size(cpkBinderId, &size);
    if (size) {
        criFsBinder_ExecuteCpkBindProc(cpkBinderId, 0);
    }
    return 0;
}

INCLUDE_DATA(lit_SMs0PSPSAVEDATASSS_08c140bc);
INCLUDE_DATA(lit_SNPJH50329_08c140d8);
INCLUDE_DATA(lit_SINST_08c140e4);
INCLUDE_DATA(lit_SI020DAT_08c140ec);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRPackS_08c140f8);
INCLUDE_DATA(lit_SP2PTALLCpk_08c14118);

#ifdef NON_MATCHING
/* 184 of 186 words differ: a1 stored to stack and tested after bind, two identical wait loops in target (a1!=0 and a1==0); ours single loop, 184/186 off */
void cpkOpenPack(s32 a1)
{
    u32 size[4];

    criFsBinder_Create((s32 *)&cpkBinderHn);
    cpkOpenPackFlagC = 0;
    cpkOpenPackFlagD = 0;
    sprintf((char *)cpkInstallPath, "ms0:/PSP/SAVEDATA/%s%s/%s", "NPJH50329", "INST", "I020.DAT");
    sprintf(cpkPackPath, "disc0:/PSP_GAME/USRDIR/pack/%s", "P2PT_ALL.cpk");
    criFsBinder_GetWorkSizeForBindCpkByIdProc(0, (char *)cpkInstallPath, cpkOpenPackFlagC, (s32)cpkPackPath, (size_t *)&cpkOpenPackValueB);
    cpkOpenPackValueB = (cpkOpenPackValueB + 31) / 32 * 32;
    cpkMemBuf = sysMemZalloc2(cpkOpenPackValueB, 1);
    sprintf((char *)cpkInstallPath, "ms0:/PSP/SAVEDATA/%s%s/%s", "NPJH50329", "INST", "I020.DAT");
    sprintf(cpkPackPath, "disc0:/PSP_GAME/USRDIR/pack/%s", "P2PT_ALL.cpk");
    cpkOpenPackProcB(cpkOpenPackFlagD, (char *)cpkInstallPath, cpkOpenPackFlagC, cpkPackPath, (s32)cpkMemBuf, cpkOpenPackValueB, &cpkPackSize);
    sysMemFree_0(cpkMemBuf);
    cpkMemBuf = NULL;
    cpkMemWork = (btlFusionCondWork_t *)sysMemZalloc2(cpkPackSize, 1);
    for (;;) {
        sprintf((char *)cpkInstallPath, "ms0:/PSP/SAVEDATA/%s%s/%s", "NPJH50329", "INST", "I020.DAT");
        sprintf(cpkPackPath, "disc0:/PSP_GAME/USRDIR/pack/%s", "P2PT_ALL.cpk");
        criFsBinder_BindCpkAllocWork((s32)cpkBinderHn, cpkOpenPackFlagD, (char *)cpkInstallPath, cpkOpenPackFlagC, cpkPackPath, cpkMemWork, cpkPackSize, &cpkBinderId);
        for (;;) {
            criFsBinder_GetStatus(cpkBinderId, cpkBinderStatus);
            if (cpkBinderStatus[0] == 2) {
                size[0] = 0;
                mfci_get_adr_size(cpkBinderId, size);
                return;
            }
            if (cpkBinderStatus[0] == 6) {
                criFsBinder_Unbind(cpkBinderId);
                break;
            }
            criFs_ExecuteMain();
            sceKernelDelayThreadCB(10000);
        }
    }
}
#else
INCLUDE_ASM(cpkOpenPack);
#endif

void fileInitCri(void)
{
    filePackErrorReq = 0;
    filePackErrorShown = 0;
    criErr_SetCallback(fileCriErrCallback);
    filePowerCallbackId = crifsioutil_GetPowerCallbackId();
    if (filePowerCallbackId > 0) {
        filePowerCallbackSlot = scePowerRegisterCallback(-1, filePowerCallbackId);
    }
    crifsioutil_SetDnasExt(fileIoctlSetKey, ".DAT");
    criFsBinder_SetUserHeap(sysMemZallocCallback, sysMemFreeCallback, 0);
    cpkOpenPack(0);
}

ALIGN_DATA_STR4();
INCLUDE_DATA(lit_SDisc0_08c14130);

void fileInit(void)
{
    char *buf;
    u32 size;
    s32 cfg[11];

    while (sceUmdActivate(1, lit_SDisc0_08c14130) < 0) {
        sceKernelDelayThreadCB(200000);
    }
    fileUmdState = 0;
    fileBnpBusy = 0;
    cfg[3] = 2;
    cfg[1] = 16;
    cfg[2] = 16;
    cfg[4] = 16;
    cfg[6] = 16;
    cfg[7] = 16;
    cfg[8] = 256;
    cfg[0] = 0;
    cfg[5] = 0;
    criFs_CalculateWorkSizeForLibrary(cfg, &size);
    buf = sysMemZalloc(size);
    criFs_Initialize(cfg, buf, size);
    fileInitCri();
}

#ifdef NON_MATCHING
/* 2 of 39 words differ: 2 reg-only: cpkBinderHn lui into v1 (ours v0); decl order swap worse */
s32 cpkReopenPack(void)
{
    s32 result;
    u32 size;

    criFsBinder_Unbind(cpkBinderId);
    criFsBinder_Destroy(cpkBinderHn);
    sysMemFree_0(cpkMemWork);
    cpkMemWork = NULL;
    cpkOpenPack(1);
    cpkReopenPackProc(cpkBinderId, (u32 *)&result);
    size = 0;
    mfci_get_adr_size(cpkBinderId, &size);
    if (!result) {
        size = 0;
        mfci_get_adr_size(cpkBinderId, &size);
        return size == 0;
    }
    return result;
}
#else
INCLUDE_ASM(cpkReopenPack);
#endif

INCLUDE_ASM(cpkCheckReopenPack);
INCLUDE_DATA(lit_SPSPCHECK_08c14138);

INCLUDE_ASM(packCheckSignature);

void fileWaitUmdReady(void)
{
    if (sceUmdCheckMedium() != 1 || (sceUmdGetDriveStat() & 0x20) == 0) {
        while (1) {
            sceKernelDelayThreadCB(1000000);
            if (!sceUmdWaitDriveStatCB(32, 200000)) {
                break;
            }
            while (sceUmdActivate(1, lit_SDisc0_08c14130) < 0) {
                sceKernelDelayThreadCB(200000);
            }
        }
    }
}

INCLUDE_DATA(fileCurrentFd);
INCLUDE_DATA(filePowerCallbackSlot);
INCLUDE_DATA(filePowerCallbackId);
INCLUDE_DATA(D_08C1A268);
INCLUDE_DATA(fileCriErrCallbackBuf);
INCLUDE_DATA(fileLbnTable);

#ifdef NON_MATCHING
/* 20 aligned diffs: saved registers and file descriptor address rematerialization */
s32 fileLoad(const char *name, char **buffer, u32 *size)
{
    enum { READ_SIZE = 0x10000 };
    char path[256];
    char **entry;
    SceUID fd;
    s32 length;
    char *data;

    fileWaitUmdReady();
    sprintf(path, lit_SDisc0PSPGAMEUSRDIRS_08c140a0, name);
    for (entry = fileLbnTable; strcmp(*entry, path) != 0; entry += 2) {
    }
    fd = sceIoOpen(entry[1], 1, 0777);
    if (fd >= 0)
        fileCurrentFd = fd;
    else
        fd = fileCurrentFd;
    length = (s32)sceIoLseek(fd, 0, 2);
    *size = length;
    if (length > 0) {
        SceOff rewind = sceIoLseek(fileCurrentFd, 0, 0);
        if (rewind >= 0) {
            data = sysMemZalloc2(*size, 1);
            *buffer = data;
            if (data != NULL) {
                /* Keep the retail bound: it adds the chunk size, not one. */
                s32 limit = (s32)*size / READ_SIZE + READ_SIZE;
                char *cursor = data;
                s32 i;

                if (__builtin_expect(limit > 0, 0)) {
                    i = 0;
                    do {
                        s32 got = sceIoRead(fileCurrentFd, cursor, READ_SIZE);
                        i++;
                        if (got != READ_SIZE)
                            break;
                        cursor += got;
                    } while (limit != i);
                }
                sceIoClose(fileCurrentFd);
                sceKernelDcacheWritebackAll();
                fileCurrentFd = -1;
                return 1;
            }
        }
        sceIoClose(fileCurrentFd);
        fileCurrentFd = -1;
        return 0;
    }
    sceIoClose(fileCurrentFd);
    fileCurrentFd = -1;
    return 0;
}
#else
INCLUDE_ASM(fileLoad);
#endif

INCLUDE_ASM(fileLoadRetry);
INCLUDE_ASM(packLoad);

INCLUDE_DATA(lit_JtblFuncIs08809e9c_08b97d08);

#ifdef NON_MATCHING
/* 44 aligned diffs: shared state-update return, I/O snapshots, and switch table */
s32 fileOpenUmd(const char *a1, char **a2, s32 *a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8)
{
    s32 ret = 0;
    s32 nextState;
    char path[256];
    char **p;
    s32 fd;
    char *buf;

    switch (fileUmdState) {
    case 0:
        *a2 = NULL;
        fileLoadSize = 0;
        if (sceUmdCheckMedium() == 1)
            goto checkDrive;
waitDrive:
        if (__builtin_expect(sceUmdWaitDriveStatCB(32, 200000) != 0, 0))
            goto needActivation;
        nextState = 2;
        break;
    case 1:
        nextState = 2;
        if (__builtin_expect(sceUmdActivate(1, lit_SDisc0_08c14130) < 0, 1)) {
            sceKernelDelayThreadCB(200000);
            return 0;
        }
        break;
    case 2:
        sprintf(path, lit_SDisc0PSPGAMEUSRDIRS_08c140a0, a1);
        for (p = fileLbnTable; strcmp(*p, path); p += 2) {
        }
        fd = sceIoOpen(p[1], 1, 511);
        if (fd < 0) {
            ret = -1;
            if (fileCurrentFd != -1) {
                ret = 0;
                fileUmdState = 3;
            }
        } else {
            fileCurrentFd = fd;
            ret = 0;
            fileUmdState = 3;
        }
        return ret;
    case 3:
        fileLoadSize = sceIoLseek(fileCurrentFd, 0, 2);
        if ((s32)fileLoadSize > 0 && sceIoLseek(fileCurrentFd, 0, 0) >= 0 &&
            (buf = sysMemZalloc2(fileLoadSize, 1), *a2 = buf, buf != NULL)) {
            fileUmdState = 4;
            ret = 0;
            fileOpenUmdValueB = buf;
            fileReadChunkCount = 0;
            fileReadChunkBuf = buf;
        } else {
            sceIoClose(fileCurrentFd);
            ret = -1;
            fileCurrentFd = -1;
            fileUmdState = 0;
        }
        return ret;
    case 4:
        if (fileReadChunkCount < (s32)fileLoadSize / 0x10000 + 0x10000 &&
            (++fileReadChunkCount, sceIoRead(fileCurrentFd, fileReadChunkBuf, 0x10000) == 0x10000)) {
            fileReadChunkBuf = (char *)fileReadChunkBuf + 0x10000;
            sceKernelDelayThreadCB(1000);
            return 0;
        }
        ret = 0;
        fileUmdState = 5;
        return ret;
    case 5:
        sceIoClose(fileCurrentFd);
        fileCurrentFd = -1;
        sceKernelDcacheWritebackAll();
        ret = 1;
        fileUmdState = 0;
        *a2 = fileOpenUmdValueB;
        *a3 = fileLoadSize;
        return ret;
    default:
        return ret;
    }
    fileUmdState = nextState;
    return ret;

needActivation:
    fileUmdState = 1;
    return 0;

checkDrive:
    if (!(sceUmdGetDriveStat() & 0x20))
        goto waitDrive;
    fileUmdState = 2;
    return 0;
}
#else
INCLUDE_ASM(fileOpenUmd);
#endif

INCLUDE_DATA(sysCheckPspFileCountB);
INCLUDE_DATA(fileUmdState);
INCLUDE_DATA(fileBnpBusy);
INCLUDE_DATA(D_08CBBEEC);
INCLUDE_DATA(cpkOpenPackFlagC);
INCLUDE_DATA(cpkOpenPackFlagD);
INCLUDE_DATA(sysCheckPspFileValueB);
INCLUDE_DATA(fileCriErrFlag);
INCLUDE_DATA(filePackErrorShown);
INCLUDE_DATA(filePackErrorReq);
INCLUDE_DATA(cpkBinderStatus);
INCLUDE_DATA(cpkBinderId);
INCLUDE_DATA(cpkPackSize);
INCLUDE_DATA(cpkMemWork);
INCLUDE_DATA(cpkOpenPackValueB);
INCLUDE_DATA(cpkMemBuf);
INCLUDE_DATA(cpkBinderHn);
INCLUDE_DATA(cpkPackPath);
INCLUDE_DATA(cpkInstallPath);
INCLUDE_DATA(fileStatBuf);

#ifdef NON_MATCHING
/* 102 of 103 words differ: header form s32(const char*,u32**,s32,s32); 102/103 differ, retail reads CountB first, shared epilogue; not tuned */
s32 sysCheckPspFile(const char *a1, u32 **a2, s32 a3, s32 a4)
{
    s32 r;
    u32 *p;
    s32 off;
    u32 *sz;
    s32 i;
    u32 n;
    char key[16];

    if (sysCheckPspFileCountB) {
        if (sysCheckPspFileCountB != 1) {
            return 0;
        }
        p = *a2;
        strcpy(key, "PSPCHECK");
        if (p) {
            off = 4 * *p + 4;
            if ((off & 0xF) != 0) {
                off = (off & ~0xF) + 16;
            }
            sz = p + 1;
            if (a3 > 0) {
                i = 0;
                do {
                    n = *sz;
                    i++;
                    sz++;
                    if ((n & 0xF) != 0) {
                        n = (n & ~0xF) + 16;
                    }
                    off += n;
                } while (a3 != i);
            }
            if (p[a3 + 1] == 10 && !strncmp((char *)p + off, key, 8) && sysCheckPspFileValueB == a4) {
                sysCheckPspFileCountB = 0;
                return 1;
            }
        }
        sysCheckPspFileCountB = 0;
        if (p) {
            sysMemFree_0(p);
        }
        sceKernelDelayThreadCB(200000);
        return 0;
    }
    r = fileOpenUmd(a1, a2, &sysCheckPspFileValueB, a4, a3, 0, 0, 0);
    if (r < 0) {
        return -1;
    }
    if (r != 1) {
        return 0;
    }
    sysCheckPspFileCountB++;
    return 0;
}
#else
INCLUDE_ASM(sysCheckPspFile);
#endif

INCLUDE_DATA(lit_JtblUpdateLoadById_08b97d20);

#ifdef NON_MATCHING
/* 175 of 164 words differ: nonmatch: correct C with res var as pseudocode; register assignment off (retail s6=a1, 7 saved regs), proto a1 s32 per proto_fixes */
s32 fileUpdateLoadById(s32 a1, void **a2, u32 *a3, s32 a4, s32 a5, s32 a6)
{
    u32 info[4];
    s32 state;
    s32 res;

    info[0] = 0;
    if (sndGetStreamField5c()) {
        res = fileUmdState;
        if (res) {
            return 0;
        }
        state = 0;
    } else {
        state = fileUmdState;
        res = 0;
    }
    switch (state) {
    case 0:
        if (a6) {
            *a2 = 0;
        }
        fileLoadSize = 0;
        if (sceUmdCheckMedium() == 1 && (sceUmdGetDriveStat() & 0x20)) {
            fileUmdState = 2;
            return 0;
        }
        if (!sceUmdWaitDriveStatCB(32, 200000)) {
            fileUmdState = 2;
            return 0;
        }
        res = 0;
        fileUmdState = 1;
        break;
    case 1:
        if (sceUmdActivate(1, "disc0:") >= 0) {
            fileUmdState = 2;
            return 0;
        }
        sceKernelDelayThreadCB(200000);
        return 0;
    case 2:
        fileLoadSize = a5;
        if (a6) {
            *a2 = sysMemZalloc2(a5, 1);
        }
        fileLoadHandle[0] = criFsLoader_CreateHn((criFsLoaderDestroyWork_t **)&fileByIdWork);
        fileLoadHandle[0] = criFsLoader_LoadById((criFsLoaderDestroyWork_t *)fileByIdWork, (u32)cpkBinderHn, a1, a4, a5, a5 >> 31, (s32)*a2, 0, a5, a5 >> 31);
        res = 0;
        fileUmdState = 3;
        return res;
    case 3:
        criFsLoader_GetStatus(fileByIdWork, (u32 *)fileLoadHandle);
        if (fileLoadHandle[0] == 2) {
            res = 0;
            fileUmdState = 4;
            return res;
        }
        if (fileLoadHandle[0] != 3) {
            criFs_ExecuteMain();
            sceKernelDelayThreadCB(10000);
        }
        return 0;
    case 4:
        criFsLoader_Destroy((criFsLoaderDestroyWork_t *)fileByIdWork);
        fileUmdState = 0;
        *a3 = fileLoadSize;
        mfci_get_adr_size(cpkBinderId, info);
        return 1;
    }
    return res;
}
#else
INCLUDE_ASM(fileUpdateLoadById);
#endif

s32 fileUpdateLoadByIdAlloc(s32 a1, void **a2, u32 *a3, s32 a4, s32 a5)
{
    return fileUpdateLoadById(a1, a2, a3, a4, a5, 1);
}

INCLUDE_ASM(fileLoadByIdWait);
INCLUDE_DATA(fileDrmKeyCur);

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

INCLUDE_DATA(drawScreenScalePctY);
INCLUDE_DATA(drawScreenScalePctX);

void drawSetScreenScalePct(s32 a1, s32 a2)
{
    drawScreenScalePctX = a1;
    drawScreenScalePctY = a2;
}

#ifdef NON_MATCHING
/* 8 of 7 words differ: retest */
s32 drawGetScreenScalePct(float *a1, float *a2)
{
    *a1 = drawScreenScalePctX;
    *a2 = drawScreenScalePctY;
}
#else
INCLUDE_ASM(drawGetScreenScalePct);
#endif

INCLUDE_DATA(drawScreenScale);
INCLUDE_DATA(D_08C1A37C);

INCLUDE_ASM(drawSetScreenScale);
INCLUDE_DATA(lit_F240_08c1146c);
INCLUDE_DATA(lit_F136_08c11470);

INCLUDE_ASM(drawScaleScreenPos);

INCLUDE_DATA(drawCmdClearLayersUnread);
INCLUDE_DATA(drawCmdClearLayersUnreadB);
INCLUDE_DATA(drawCmdClearLayersUnreadC);
INCLUDE_DATA(drawCmdFlag);
INCLUDE_DATA(drawCmdCount);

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

void drawFreePicture(s32 slot)
{
    sceGiqPicture_t **pic = &drawPictureTable[slot];

    if (*pic) {
        sceGiqPictureUnload(*pic);
        sceGiqPictureDelete(*pic);
        *pic = NULL;
    }
    if (drawPictureClutBuf[slot]) {
        sysMemFree(drawPictureClutBuf[slot]);
        drawPictureClutBuf[slot] = NULL;
        drawPictureTintFlags[slot] = 0;
        drawPictureSizes[slot] = 0;
    }
    if (drawInvertClutBuf[slot]) {
        sysMemFree(drawInvertClutBuf[slot]);
        drawInvertClutBuf[slot] = NULL;
    }
}

#ifdef NON_MATCHING
/* 14 of 17 words differ: store order and a3*a4 operand order tried; target mult a3,a4 then lui order differs */
u8 *drawSetPictureClut(s32 index, void *clut, s16 a3, s16 a4)
{
    drawPictureSizes[index] = a3 * a4;
    drawPictureClutBuf[index] = clut;
    drawPictureTintFlags[index] = 0;
    return drawPictureTintFlags;
}
#else
INCLUDE_ASM(drawSetPictureClut);
#endif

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

sceGiqPicture_t *drawGetPictureEntry(s32 index)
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

s32 drawFindFreePictureSlotCalc(void)
{
  sceGiqPicture_t **v0;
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

s32 drawFindFreePictureSlot(void)
{
    sceGiqPicture_t **p = &drawPictureTable[318];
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

u8 *drawGetPicturePalette(s32 index)
{
  sceGiqPicture_t *v1;
  v1 = (sceGiqPicture_t *)drawPictureTable[index];
  if (v1)
    return sceGiqPictureGetPalettePixels(v1, 0, 0);
  return 0;
}

u8 *drawGetPicturePixels(s32 index)
{
  sceGiqPicture_t *v1;

  v1 = (sceGiqPicture_t *)drawPictureTable[index];
  if ( v1 )
    return sceGiqPictureGetImagePixels(v1, 0, 0);
  return 0;
}

void drawGetPicturePixelsNop(void)
{
}

#ifdef NON_MATCHING
/* 12 real aligned diffs: layer-head and tail address scheduling */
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
    if (drawCmdLayerHead[layer] != NULL)
        drawCmdLayerTail[layer]->next = cmd;
    else
        drawCmdLayerHead[layer] = cmd;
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

s32 drawFadeOutBlack(s32 a1)
{
    drawFadeLayer = 3;
    if (drawFadeLevel != 255) {
        drawFadeTarget = 255;
        drawFadeState = 2;
        drawFadeFrames = a1;
        drawFadeLevel = 0;
    }
}

INCLUDE_ASM(drawFadeSetParams);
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

void drawResetFadeScaleProc(s32 *a1)
{
    sysReadFrameVcountProc(a1);
    fldCmdTex_addrBuf = a1;
    drawFadeBusy = 1;
    drawFadeScaleX[0] = 4096;
    drawFadeScaleY[0] = 4096;
}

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

INCLUDE_ASM(drawFadeSetTarget);

void drawFadeInBlackFrames(s32 a1)
{
    sysFlushPendingFrames();
    drawFadeLayer = 33;
    if (drawFadeLevel) {
        drawFadeLevel = 255;
        drawFadeState = 5;
        drawFadeTarget = 0;
        sysGameTimer[0] = a1;
        drawCmdCursor[0] = 0xFF0000;
        drawFadeStep = 0xFF0000 / a1;
    }
}

#ifdef NON_MATCHING
/* 10 of 27 words differ: store order matches source order; gcc schedules li/lui differently, 6 register-only; local for div tried */
void drawFadeOutBlackFrames(s32 a1)
{
    drawFadeLayer = 33;
    if (drawFadeLevel != 255) {
        drawFadeTarget = 255;
        drawFadeState = 6;
        sysGameTimer[0] = a1;
        drawFadeLevel = 0;
        drawCmdCursor[0] = 0;
        drawFadeStep = 0xFF0000 / a1;
    }
}
#else
INCLUDE_ASM(drawFadeOutBlackFrames);
#endif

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

void drawCreateInvertClut(s32 pic)
{
    void **slot = &drawInvertClutBuf[pic];
    sceGiqPicture_t *picture;
    sceGiqImage_t *palette;
    s32 width, height, format;

    if (*slot != NULL)
        return;
    picture = drawPictureTable[pic];
    if (picture == NULL)
        return;

    palette = sceGiqPictureGetPalette(picture);
    width = sceGiqImageGetWidth(palette, 0);
    height = sceGiqImageGetHeight(palette, 0);
    format = sceGiqImageGetFormat(palette);
    if (format == 3)
        goto clut32;
    {
        u16 *out;
        height = width * height;
        out = (u16 *)sysMemZalloc(height * sizeof(*out));
        *slot = out;
        if (format == 2)
            goto clut16;
        if (format == 1)
            drawCopyInvertedClut16(height, out, picture);
        return;

clut16:
        drawCopyInvertedClut16(height, out, picture);
        return;
    }
clut32:
    {
        s32 count = width * height;
        u32 *out = (u32 *)sysMemZalloc(count * sizeof(*out));
        const u32 *pixels;
        *slot = out;
        pixels = sceGiqPictureGetPalettePixels(picture, 0, 0);
        if (__builtin_expect(count <= 0, 1))
            return;
        {
            u32 i = 0;
            u32 last = count - 1;
            do {
                u32 color = pixels[i];
                out[i] = color;
                if (color != 0)
                    out[i] = color ^ 0xFFFFFF;
            } while (i++ != last);
        }
    }
}

void drawInvertPicturePalette(s32 index)
{
    sceGiqPicture_t *pic = drawPictureTable[index];
    sceGiqImage_t *pal;
    s32 width;
    s32 height;
    s32 format;
    s32 i;
    u32 *p32;
    u16 *p16;

    if (pic == NULL) {
        return;
    }
    pal = sceGiqPictureGetPalette(pic);
    width = sceGiqImageGetWidth(pal, 0);
    height = sceGiqImageGetHeight(pal, 0);
    format = sceGiqImageGetFormat(pal);
    if (format == 3) {
        p32 = sceGiqPictureGetPalettePixels(pic, 0, 0);
        for (i = 0; i < width * height; i++) {
            if (p32[i] != 0) {
                p32[i] ^= 0xFFFFFF;
            }
        }
    } else if (format == 2) {
        p16 = sceGiqPictureGetPalettePixels(pic, 0, 0);
        for (i = 0; i < width * height; i++) {
            if (p16[i] != 0) {
                p16[i] ^= 0xFFF;
            }
        }
    } else if (format == 1) {
        p16 = sceGiqPictureGetPalettePixels(pic, 0, 0);
        for (i = 0; i < width * height; i++) {
            if (p16[i] != 0) {
                p16[i] ^= 0x7FFF;
            }
        }
    }
    if (drawPictureClutBuf[index] == NULL) {
        return;
    }
    if (format == 3) {
        p32 = drawPictureClutBuf[index];
        for (i = 0; i < 256; i++) {
            if (p32[i] != 0) {
                p32[i] ^= 0xFFFFFF;
            }
        }
    } else if (format == 2) {
        p16 = drawPictureClutBuf[index];
        for (i = 0; i < 256; i++) {
            if (p16[i] != 0) {
                p16[i] ^= 0xFFF;
            }
        }
    } else if (format == 1) {
        p16 = drawPictureClutBuf[index];
        for (i = 0; i < 256; i++) {
            if (p16[i] != 0) {
                p16[i] ^= 0x7FFF;
            }
        }
    }
}

void drawSetPictureTexClut(drawCmd_t *cmd, s32 index)
{
    sceGiqPicture_t *pic = drawPictureTable[index];
    sceGiqImage_t *image;
    sceGiqImage_t *palette;
    s32 format;
    s32 width;
    s32 height;
    void *clut;

    if (pic != NULL) {
        format = sceGiqImageGetFormat(sceGiqPictureGetImage(pic));
        palette = sceGiqPictureGetPalette(pic);
        sceGiqImageGetWidth(palette, 0);
        sceGiqImageGetHeight(palette, 0);
        sceGuClutMode(sceGiqImageGetFormat(palette), 0, 0xFF, 0);
        clut = drawPictureClutBuf[index];
        if (format == 5)
            sceGuClutLoad(32, clut + (cmd->clutIndex << 10));
        else
            sceGuClutLoad(2, clut + (cmd->clutIndex << 6));
        image = sceGiqPictureGetImage(pic);
        width = sceGiqImageGetWidth(image, 0);
        height = sceGiqImageGetHeight(image, 0);
        if (height & 7)
            height = height / 8 * 8 + 8;
        sceGuTexMode(format, 0, 0, 1);
        sceGuTexImage(0, width, height, width, sceGiqPictureGetImagePixels(drawPictureTable[index], 0, 0));
    }
}

void drawSetPictureTexInvert(drawCmd_t *cmd, s32 index)
{
    sceGiqPicture_t *pic = drawPictureTable[index];
    sceGiqImage_t *image;
    sceGiqImage_t *palette;
    s32 format;
    s32 width;
    s32 height;
    void *clut;

    if (pic != NULL) {
        format = sceGiqImageGetFormat(sceGiqPictureGetImage(pic));
        palette = sceGiqPictureGetPalette(pic);
        sceGiqImageGetWidth(palette, 0);
        sceGiqImageGetHeight(palette, 0);
        sceGuClutMode(sceGiqImageGetFormat(palette), 0, 0xff, 0);
        clut = drawInvertClutBuf[index];
        if (format == GU_PSM_T8)
            sceGuClutLoad(32, clut);
        else
            sceGuClutLoad(2, clut);
        image = sceGiqPictureGetImage(pic);
        width = sceGiqImageGetWidth(image, 0);
        height = sceGiqImageGetHeight(image, 0);
        if (height & 7)
            height = height / 8 * 8 + 8;
        sceGuTexMode(format, 0, 0, 1);
        sceGuTexImage(0, width, height, width, sceGiqPictureGetImagePixels(drawPictureTable[index], 0, 0));
    }
}

void drawFadeWait(void)
{
    do {
        sysWaitFrame(0);
    } while (drawFadeState);
}

INCLUDE_ASM(drawTintPicturePalette);

#ifdef NON_MATCHING
/* 10 of 55 words differ: index loops over the declared 242/4096; target ends loops at next symbol (sndAtracWritableBytes, drawCmdCursor) and orders UnreadC/B lui differently */
void drawCmdInit(void)
{
    s32 i;

    drawCmdPool = sysMemZalloc(0x56000);
    for (i = 0; i < 242; i++) {
        drawPictureTable[i] = 0;
        drawPictureClutBuf[i] = NULL;
        drawInvertClutBuf[i] = NULL;
        drawPictureTintFlags[i] = 0;
        drawPictureSizes[i] = 0;
    }
    drawCmdCount = 0;
    drawCmdClearLayersUnreadC = 0;
    drawCmdClearLayersUnreadB = 0;
    drawCmdClearLayersUnread = 0;
    for (i = 0; i < 4096; i++) {
        drawCmdLayerTail[i] = NULL;
        drawCmdLayerHead[i] = NULL;
    }
    drawCmdClearLayersUnreadC = 0;
    drawCmdClearLayersUnreadB = 0;
    drawCmdClearLayersUnread = 0;
}
#else
INCLUDE_ASM(drawCmdInit);
#endif

INCLUDE_DATA(lit_InitCmdDrawAll_08c11474);

#ifdef NON_MATCHING
/* 14 aligned diffs: untextured draw suffix and argument scheduling; data relocations */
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
        cmd = drawCmdLayerHead[layer];
        if (cmd == NULL)
            continue;
        for (;;) {
            s32 type = cmd->type;
            drawCmd_t *next;
            char *frameBuf;
            u32 frameOffset;
            u8 frameIndex;

            if (type >= 0) {
                pic = drawPictureTable[type];
                if (pic == NULL)
                    goto advance;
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
                goto advance;
            }
            if (type == -2)
                goto movie;
            if (type == -80)
                goto bankFlat;
            if (type == -84)
                goto bankGouraud;
            if (type == -81)
                goto clut;
            if (type == -82)
                goto clutBlend;
            if (type == -83)
                goto texture;
            if (type == -90)
                goto bufferTex;
            if (type == -128)
                goto strip;
            if (type == -129)
                goto lineStrip;
            if (type != -130)
            goto advance;
            sceGuBlendFunc(cmd->blend_op, cmd->blend_src, cmd->blend_dst, cmd->blend_srcfix, cmd->blend_dstfix);
            sceGuEnable(GU_BLEND);
            sceGuDisable(GU_TEXTURE_2D);
            sceGuColor(0xFFFFFFFF);
            prim = GU_LINES;
            count = 2;
            draw:
            sceGuDrawArray(prim, 0x80011C, count, NULL, &cmd->vtx);
            sceGuEnable(GU_TEXTURE_2D);
            goto advance;
            movie:
            sceGuTexFilter(7, 1);
            sceGuTexMode(3, 0, 0, 0);
            frameOffset = 0x88000;
            frameIndex = movFrameIndex;
            frameBuf = sysFrameTexBuf;
            frameOffset = frameIndex ? 0 : frameOffset;
            sceGuTexImage(0, 512, 512, 512, frameBuf + frameOffset);
            sceGuBlendFunc(GU_ADD, GU_FIX, GU_FIX, 0xFFFFFFFF, 0);
            sceGuEnable(GU_BLEND);
            sceKernelDcacheWritebackAll();
            sceGuColor(cmd->color);
            sceGuDrawArray(GU_TRIANGLE_STRIP, 0x800102, 4, NULL, cmd);
            sceKernelDcacheWritebackAll();
            goto advance;
            bankFlat:
            drawCmdDrawBankTexFlat(cmd);
            goto advance;
            bankGouraud:
            drawCmdDrawBankTexGouraud(cmd);
            goto advance;
            clut:
            drawCmdDrawClutTex(cmd);
            goto advance;
            clutBlend:
            drawCmdDrawClutTexBlend(cmd);
            goto advance;
            texture:
            drawCmdDrawPictureTex(cmd);
            goto advance;
            bufferTex:
            sceGuColor(cmd->color);
            sceGuTexMode(3, 0, 0, 0);
            sceGuTexImage(0, 512, 512, 512, cmd->tex_addr);
            sceGuDrawArray(GU_TRIANGLE_STRIP, 0x800102, 4, NULL, cmd);
            goto advance;
            strip:
            sceGuEnable(GU_BLEND);
            sceGuBlendFunc(cmd->blend_op, cmd->blend_src, cmd->blend_dst, cmd->blend_srcfix, cmd->blend_dstfix);
            sceGuDisable(GU_TEXTURE_2D);
            sceGuColor(0xFFFFFFFF);
            prim = GU_TRIANGLE_STRIP;
            count = cmd->vertex_count;
            goto draw;
            lineStrip:
            sceGuEnable(GU_BLEND);
            sceGuBlendFunc(cmd->blend_op, cmd->blend_src, cmd->blend_dst, cmd->blend_srcfix, cmd->blend_dstfix);
            sceGuDisable(GU_TEXTURE_2D);
            sceGuColor(0xFFFFFFFF);
            prim = GU_LINE_STRIP;
            count = 5;
            goto draw;
advance:
            next = cmd->next;
            if (!next)
                break;
            cmd = next;
        }
    }
    sceGuScissor(0, 0, 480, 272);
}
#else
INCLUDE_ASM(drawCmdDrawAll);
#endif

INCLUDE_DATA(lit_F2147483600_08c11478);
INCLUDE_DATA(lit_F240_08c1147c);
INCLUDE_DATA(lit_F136_08c11480);

#ifdef NON_MATCHING
/* 22 aligned diffs: scale loads and coordinate/store scheduling; literal relocations */
drawCmd_t *drawCmdCreateSprite(s32 type, u32 layer, s32 color, f32 u, f32 v, f32 w, f32 h, f32 x, f32 y)
{
    drawCmd_t *cmd;
    u32 u0, v0, u1, v1;
    GuVertexTV16 *second, *third, *fourth;
    u8 scaled;
    s16 x0, y0, x1, y1;
    f32 width = w;
    f32 height = h;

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
    cmd->color = color;
    cmd->type = type;
    u0 = (u32)u;
    cmd->tv[0].u = u0;
    v0 = (u32)v;
    cmd->tv[0].v = v0;
    second = &cmd->tv[1];
    u1 = (u32)(width + u);
    second->u = u1;
    third = &cmd->tv[2];
    second->v = v0;
    cmd->tv[2].u = u0;
    v1 = (u32)(height + v);
    v1 &= 0xFFFF;
    scaled = drawCmdFlag[0];
    third->v = v1;
    cmd->tv[3].u = u1;
    fourth = &cmd->tv[3];
    fourth->v = v1;
    if (scaled) {
        x = 240.0f - (240.0f - x) * drawScreenScale.x;
        y = 136.0f - (136.0f - y) * drawScreenScale.y;
        w *= drawScreenScale.x;
        h *= drawScreenScale.y;
    }
    x0 = x;
    y0 = y;
    x1 = x + w;
    y1 = y + h;
    cmd->tv[0].x = x0;
    cmd->tv[0].y = y0;
    cmd->tv[0].z = 0;
    second->z = 0;
    second->x = x1;
    second->y = y0;
    third->z = 0;
    third->x = x0;
    third->y = y1;
    fourth->x = x1;
    fourth->y = y1;
    fourth->z = 0;
    return cmd;
}
#else
INCLUDE_ASM(drawCmdCreateSprite);
#endif

INCLUDE_DATA(lit_F2147483600_08c11484);
INCLUDE_DATA(lit_F240_08c11488);
INCLUDE_DATA(lit_F136_08c1148c);

#ifdef NON_MATCHING
/* 32 aligned diffs: screen scale and coordinate scheduling, FPR assignment and data relocations */
void drawCmdCreateSpriteRec(drawCmdCreateSpriteRecWork_t *p, u32 color, f32 x, f32 y)
{
    drawCmd_t *cmd;
    u32 layer = p->clut;
    s32 type = p->picture;
    f32 h = p->h;
    f32 w = p->w;
    f32 u = p->u;
    f32 v = p->v;
    u32 u0, v0, u1, v1;
    GuVertexTV16 *second, *third, *fourth;
    u8 scaled;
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
    second = &cmd->tv[1];
    u1 = (u32)(u + w);
    second->u = u1;
    third = &cmd->tv[2];
    second->v = v0;
    cmd->tv[2].u = u0;
    v1 = (u32)(v + h);
    scaled = drawCmdFlag[0];
    v1 &= 0xFFFF;
    fourth = &cmd->tv[3];
    third->v = v1;
    cmd->tv[3].u = u1;
    fourth->v = v1;
    if (scaled) {
        f32 xCenter = 240.0f;
        f32 yCenter = 136.0f;
        f32 xDistance = xCenter - x;
        f32 yDistance = yCenter - y;
        f32 yScale = drawScreenScale.y;
        f32 xScale = drawScreenScale.x;
        yDistance *= yScale;
        xDistance *= xScale;
        h *= yScale;
        w *= xScale;
        y = yCenter - yDistance;
        x = xCenter - xDistance;
    }
    x0 = x;
    x1 = x + w;
    y0 = y;
    y1 = y + h;
    cmd->tv[0].z = 0;
    cmd->tv[0].x = x0;
    cmd->tv[0].y = y0;
    second->y = y0;
    second->z = 0;
    second->x = x1;
    third->x = x0;
    third->z = 0;
    third->y = y1;
    fourth->x = x1;
    fourth->y = y1;
    fourth->z = 0;
}
#else
INCLUDE_ASM(drawCmdCreateSpriteRec);
#endif

#ifdef NON_MATCHING
/* 10 aligned diffs: saved loop registers and layer address setup schedule */
drawCmd_t *drawCmdCreateLineG2(u32 layer, GuVertexCV16 *v)
{
    drawCmd_t *cmd = &drawCmdDummy;
    GuVertexCV16 *dst;

    if (layer < 0x1000 && drawCmdCount < 2048) {
        cmd = &drawCmdPool[drawCmdCount];
        memset(cmd, 0, sizeof(drawCmd_t));
        drawCmdCount++;
        if (drawCmdLayerHead[layer] != NULL) {
            drawCmdLayerTail[layer]->next = cmd;
        } else {
            drawCmdLayerHead[layer] = cmd;
        }
        drawCmdLayerTail[layer] = cmd;
        cmd->vertex_count = 4;
        cmd->blend_src = 2;
        cmd->blend_dst = 3;
        cmd->blend_op = 0;
    }
    cmd->layer = layer;
    cmd->type = -130;
    dst = cmd->vtx.cv;
    dst[0] = v[0];
    dst[1] = v[1];
    return cmd;
}
#else
INCLUDE_ASM(drawCmdCreateLineG2);
#endif

INCLUDE_DATA(lit_F2147483600_08c11490);
INCLUDE_DATA(lit_F240_08c11494);
INCLUDE_DATA(lit_Fm100_08c11498);
INCLUDE_DATA(lit_F136_08c1149c);
INCLUDE_DATA(lit_F100_08c114a0);

#ifdef NON_MATCHING
/* 39 aligned diffs: width/height and rotation FPR assignment; float literal relocations also differ */
drawCmd_t *drawCmdCreateQuad(s32 type, u32 layer, s32 color, float x, float y, float w, float h, float u, float v, float px, float py, float sx, float sy, float angle)
{
    drawCmd_t *cmd = &drawCmdDummy;
    GuVertexTV16 *second, *third, *fourth;
    u8 scaled;
    u32 u0;
    u32 v0;
    u32 u1;
    u32 v1;
    float s;
    float c;
    float left;
    float top;
    float right;
    float bottom;

    if (layer < 0x1000 && drawCmdCount < 2048) {
        cmd = &drawCmdPool[drawCmdCount];
        memset(cmd, 0, sizeof(drawCmd_t));
        drawCmdCount++;
        if (drawCmdLayerHead[layer] == NULL) {
            drawCmdLayerHead[layer] = cmd;
        } else {
            drawCmdLayerTail[layer]->next = cmd;
        }
        drawCmdLayerTail[layer] = cmd;
        cmd->vertex_count = 4;
        cmd->blend_src = 2;
        cmd->blend_dst = 3;
        cmd->blend_op = 0;
    }
    cmd->layer = layer;
    cmd->type = type;
    cmd->color = color;
    u0 = u;
    cmd->tv[0].u = u0;
    v0 = v;
    cmd->tv[0].v = v0;
    second = &cmd->tv[1];
    u1 = u + w;
    second->u = u1;
    third = &cmd->tv[2];
    second->v = v0;
    cmd->tv[2].u = u0;
    v1 = v + h;
    v1 &= 0xFFFF;
    scaled = drawCmdFlag[0];
    third->v = v1;
    cmd->tv[3].u = u1;
    fourth = &cmd->tv[3];
    fourth->v = v1;
    if (scaled) {
        x = (240.0f - x) * (float)drawScreenScalePctX / -100.0f + 240.0f;
        y = (136.0f - y) * (float)drawScreenScalePctY / -100.0f + 136.0f;
        w = w * (float)drawScreenScalePctX / 100.0f;
        h = h * (float)drawScreenScalePctY / 100.0f;
    }
    right = sx * (w - px);
    left = -px * sx;
    s = sin(angle);
    bottom = sy * (h - py);
    top = -py * sy;
    c = cos(angle);
    x += px;
    y += py;
    cmd->tv[0].x = x + (left * c + top * s);
    cmd->tv[0].y = y + (left * -s + top * c);
    cmd->tv[0].z = 0;
    second->x = x + (right * c + top * s);
    second->y = y + (right * -s + top * c);
    second->z = 0;
    third->x = x + (left * c + bottom * s);
    third->y = y + (left * -s + bottom * c);
    third->z = 0;
    fourth->x = x + (right * c + bottom * s);
    fourth->y = y + (right * -s + bottom * c);
    fourth->z = 0;
    return cmd;
}
#else
INCLUDE_ASM(drawCmdCreateQuad);
#endif

INCLUDE_ASM(menuDrawPartyStatusSlotDraw);

drawCmd_t *j_drawCmdCreateQuad(s32 a1, u32 a2, s32 a3, float a4, float a5, float a6, float a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14)
{
    return drawCmdCreateQuad(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14);
}

INCLUDE_DATA(lit_F0p5_08c114a4);

INCLUDE_ASM(drawCmdCreateSpriteRotDraw);

drawCmd_t *drawCmdCreateSpriteRot(s32 p0, u32 p1, s32 p2, float p3, float p4, float p5, float p6, float p7, float p8, float p9, float p10, float angle)
{
    drawCmd_t *cmd = &drawCmdDummy;
    GuVertexTV16 *second;
    GuVertexTV16 *third;
    GuVertexTV16 *fourth;
    u8 scaled;
    u32 u0;
    u32 v0;
    u32 u1;
    u32 v1;
    float s;
    float c;
    float x0;
    float y0;
    f32 width = p9;
    f32 height = p10;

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
    }
    cmd->layer = p1;
    cmd->type = p0;
    cmd->color = p2;
    u0 = p7;
    cmd->tv[0].u = u0;
    v0 = p8;
    cmd->tv[0].v = v0;
    second = &cmd->tv[1];
    u1 = p7 + p5;
    second->u = u1;
    third = &cmd->tv[2];
    second->v = v0;
    cmd->tv[2].u = u0;
    v1 = p8 + p6;
    v1 &= 0xFFFF;
    scaled = drawCmdFlag[0];
    third->v = v1;
    cmd->tv[3].u = u1;
    fourth = &cmd->tv[3];
    fourth->v = v1;
    if (scaled) {
        p3 = (240.0f - p3) * drawScreenScalePctX / -100.0f + 240.0f;
        p4 = (136.0f - p4) * drawScreenScalePctY / -100.0f + 136.0f;
    }
    s = sin(angle);
    c = cos(angle);
    x0 = 0.0f;
    y0 = 0.0f;
    cmd->tv[0].x = p3 + (x0 * c + y0 * s);
    cmd->tv[0].y = p4 + (x0 * -s + y0 * c);
    cmd->tv[0].z = 0;
    second->x = p3 + (width * c + y0 * s);
    second->y = p4 + (width * -s + y0 * c);
    second->z = 0;
    third->x = p3 + (x0 * c + height * s);
    third->y = p4 + (x0 * -s + height * c);
    third->z = 0;
    fourth->x = p3 + (width * c + height * s);
    fourth->y = p4 + (width * -s + height * c);
    fourth->z = 0;
    return cmd;
}

drawCmd_t *drawCmdCreateSpriteRotAt(s32 p0, u32 p1, s32 p2, float p3, float p4, float p5, float p6, float p7, float p8, float p9, float p10)
{
    return drawCmdCreateSpriteRot(p0, p1, p2, p7, p8, p5, p6, p3, p4, p9, p10, 0.0f);
}

INCLUDE_DATA(lit_F2147483600_08c114b8);
INCLUDE_DATA(lit_F240_08c114bc);
INCLUDE_DATA(lit_F136_08c114c0);
INCLUDE_DATA(lit_F100_08c114c4);
INCLUDE_DATA(lit_F0p5_08c114c8);
INCLUDE_DATA(lit_Fm100_08c114cc);

#ifdef NON_MATCHING
/* 188 of 222 words differ: size 223 vs 222; register allocation differs throughout (s0/s1, f22/f23 swapped) plus pool+count*172 madd (see drawCmdAlloc); one check */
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

INCLUDE_DATA(drawCmdCreateSpriteScaledValueB);
INCLUDE_DATA(drawCmdPool);
INCLUDE_DATA(drawPictureSizes);
INCLUDE_DATA(drawPictureTintFlags);
INCLUDE_DATA(drawInvertClutBuf);
INCLUDE_DATA(drawPictureClutBuf);
INCLUDE_DATA(drawPictureTable);
INCLUDE_DATA(sndAtracWritableBytes);
INCLUDE_DATA(lit_F2147483600_08c114d0);
INCLUDE_DATA(lit_F240_08c114d4);
INCLUDE_DATA(lit_Fm100_08c114d8);
INCLUDE_DATA(lit_F136_08c114dc);

#ifdef NON_MATCHING
/* 304 of 333 words differ: 287 of 333, full C; header gap drawScreenScalePctY is s32 not float (cast then a no-op); prologue spill order differs; not tuned */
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

INCLUDE_DATA(drawFadeWork);
INCLUDE_DATA(lit_F2147483600_08c114e0);
INCLUDE_DATA(lit_F240_08c114e4);
INCLUDE_DATA(lit_F136_08c114e8);
INCLUDE_DATA(lit_F64_08c114ec);
INCLUDE_DATA(lit_F272_08c114f0);

#ifdef NON_MATCHING
/* Float literal pools, branch layout and register allocation (977 words differ; 999 vs 998 words) */
void drawFadeUpdate(void)
{
    s32 level;
    s32 inProgress;
    s32 target;
    s32 state = drawFadeState;
    u32 layer = drawFadeLayer;

    drawFadeWork.layer = layer;
    if (state == 1) {
        level = drawFadeLevel - drawFadeFrames;
        target = drawFadeTarget;
        inProgress = target < level;
        goto blackFade;
    }
    if (state == 2) {
        level = drawFadeLevel + drawFadeFrames;
        target = drawFadeTarget;
        inProgress = level < target;
blackFade:
        drawFadeUpdateValueB[0] = 0;
        drawFadeUpdateValueB[1] = 0;
        drawFadeUpdateValueB[2] = 0;
        drawFadeLevel = level;
        if (!inProgress) {
            goto complete;
        }
        goto drawFade;
    }
    if (state == 3) {
        level = drawFadeLevel - drawFadeFrames;
        inProgress = drawFadeTarget < level;
        goto whiteFade;
    }
    if (state == 4) {
        level = drawFadeLevel + drawFadeFrames;
        inProgress = level < drawFadeTarget;
whiteFade:
        drawFadeUpdateValueB[0] = 255;
        drawFadeUpdateValueB[1] = 255;
        drawFadeUpdateValueB[2] = 255;
        drawFadeLevel = level;
        if (!inProgress) {
            target = drawFadeTarget;
            goto complete;
        }
        goto drawFade;
    }
    if (state == 5) {
        if (--sysGameTimer[0] == 0) {
            drawFadeState = 0;
            level = drawFadeTarget;
            drawFadeLevel = level;
            goto drawFade;
        }
        drawCmdCursor[0] -= drawFadeStep;
        level = drawCmdCursor[0] >> 16;
        target = drawFadeTarget;
        drawFadeLevel = level;
        if (target >= level) {
            goto complete;
        }
        goto drawFade;
    }
    if (state == 6) {
        if (--sysGameTimer[0] == 0) {
            drawFadeState = 0;
            level = drawFadeTarget;
            drawFadeLevel = level;
            goto drawFade;
        }
        drawCmdCursor[0] += drawFadeStep;
        level = drawCmdCursor[0] >> 16;
        target = drawFadeTarget;
        drawFadeLevel = level;
        if (level < target) {
            goto drawFade;
        }
complete:
        drawFadeLevel = target;
        drawFadeState = 0;
        level = target;
    } else {
        level = drawFadeLevel;
    }
drawFade:
    if (level != 0) {
        drawFadeDrawQuad(layer, level, 0.0f, 0.0f);
        drawFadeDrawQuad(drawFadeWork.layer, drawFadeLevel, 240.0f, 0.0f);
        drawFadeDrawQuad(drawFadeWork.layer, drawFadeLevel, 0.0f, 136.0f);
        drawFadeDrawQuad(drawFadeWork.layer, drawFadeLevel, 240.0f, 136.0f);
    }

    if (drawFadeBusy && fldCmdTex_addrBuf != NULL) {
        s32 height = drawFadeScaleY[0] * 272 / 4096;
        s32 width = drawFadeScaleX[0] * 480 / 4096;
        s32 y = 136 - height / 2;
        s32 x = 240 - width / 2;
        f32 bottom = y + height;
        f32 left = x;
        f32 top = y;
        s32 step = drawFadeScaleX[0] / 64;
        s32 u;
        mmpFacilityQuad_t quad;

        /* The fade strips have no depth. Retail leaves these slots unwritten. */
        quad.pos[0][2] = 0.0f;
        quad.pos[1][2] = 0.0f;
        quad.pos[2][2] = 0.0f;
        quad.pos[3][2] = 0.0f;
        for (u = 0; u < 512; u += 64) {
            f32 right;

            x += step;
            right = x;
            quad.pos[0][0] = left;
            quad.pos[0][1] = top;
            quad.pos[1][0] = right;
            quad.pos[1][1] = top;
            quad.pos[2][0] = left;
            quad.pos[2][1] = bottom;
            quad.pos[3][0] = right;
            quad.pos[3][1] = bottom;
            left = right;
            drawCmdCreateSpriteScaled(-90, drawFadeLayer + 1, drawFadeInitValueB,
                                      quad.flat, 64.0f, 272.0f, u, 0.0f)->tex_addr = fldCmdTex_addrBuf;
        }
    }
    sysFlushDraw();
}
#else
INCLUDE_ASM(drawFadeUpdate);
#endif

INCLUDE_DATA(lit_F2147483600_08c114f4);
INCLUDE_DATA(lit_F240_08c114f8);
INCLUDE_DATA(lit_F136_08c114fc);

INCLUDE_ASM(drawCmdCreateSpriteScalePctInit);
INCLUDE_DATA(lit_F2147483600_08c11500);
INCLUDE_DATA(lit_F240_08c11504);
INCLUDE_DATA(lit_Fm100_08c11508);
INCLUDE_DATA(lit_F136_08c1150c);
INCLUDE_DATA(lit_F100_08c11510);

INCLUDE_ASM(drawCmdCreateSpriteScalePct);

INCLUDE_DATA(lit_F2147483600_08c11514);
INCLUDE_DATA(lit_F240_08c11518);
INCLUDE_DATA(lit_Fm100_08c1151c);
INCLUDE_DATA(lit_F136_08c11520);

#ifdef NON_MATCHING
/* 10 aligned diffs: final coordinate register and store scheduling; literal relocations */
void drawCmdCreateRectScalePct(u32 layer, u32 color, float x0, float y0, float x1, float y1, float u, float v, float w, float h)
{
    drawCmd_t *cmd;
    u32 u0;
    u32 v0;
    u32 u1;
    u32 v1;
    GuVertexTV16 *second, *third, *fourth;
    u8 scaled;
    s16 sx0;
    s16 sy0;
    s16 sx1;
    s16 sy1;

    if (layer < 0x1000 && drawCmdCount < 2048) {
        cmd = &drawCmdPool[drawCmdCount];
        memset(cmd, 0, sizeof(drawCmd_t));
        drawCmdCount++;
        if (drawCmdLayerHead[layer] == NULL) {
            drawCmdLayerHead[layer] = cmd;
        } else {
            drawCmdLayerTail[layer]->next = cmd;
        }
        drawCmdLayerTail[layer] = cmd;
        cmd->vertex_count = 4;
        cmd->blend_src = 2;
        cmd->blend_dst = 3;
        cmd->blend_op = 0;
    } else {
        cmd = &drawCmdDummy;
    }
    cmd->layer = layer;
    cmd->type = -2;
    cmd->color = color;
    u0 = u;
    cmd->tv[0].u = u0;
    v0 = v;
    cmd->tv[0].v = v0;
    second = &cmd->tv[1];
    u1 = u + w;
    second->u = u1;
    third = &cmd->tv[2];
    second->v = v0;
    cmd->tv[2].u = u0;
    v1 = v + h;
    v1 &= 0xFFFF;
    scaled = drawCmdFlag[0];
    third->v = v1;
    cmd->tv[3].u = u1;
    fourth = &cmd->tv[3];
    fourth->v = v1;
    if (scaled) {
        x0 = (240.0f - x0) * (float)drawScreenScalePctX / -100.0f + 240.0f;
        x1 = (float)drawScreenScalePctX * (240.0f - x1) / -100.0f + 240.0f;
        y0 = (136.0f - y0) * (float)drawScreenScalePctY / -100.0f + 136.0f;
        y1 = (float)drawScreenScalePctY * (136.0f - y1) / -100.0f + 136.0f;
    }
    sx0 = x0;
    sy0 = y0;
    sx1 = x1;
    sy1 = y1;
    cmd->tv[0].x = sx0;
    cmd->tv[0].y = sy0;
    cmd->tv[0].z = 0;
    second->x = sx1;
    second->z = 0;
    second->y = sy0;
    third->x = sx0;
    third->z = 0;
    third->y = sy1;
    fourth->x = sx1;
    fourth->y = sy1;
    fourth->z = 0;
}
#else
INCLUDE_ASM(drawCmdCreateRectScalePct);
#endif

#ifdef NON_MATCHING
/* command-link and vertex-store scheduling and register allocation (33 aligned differences) */
drawCmd_t *drawCmdCreatePolyG3(u32 layer, GuVertexCV16 *v)
{
    drawCmd_t *cmd = &drawCmdDummy;
    GuVertexCV16 *dst;

    if (layer < 0x1000 && drawCmdCount < 2048) {
        cmd = &drawCmdPool[drawCmdCount];
        memset(cmd, 0, sizeof(drawCmd_t));
        drawCmdCount++;
        if (drawCmdLayerHead[layer] != NULL)
            drawCmdLayerTail[layer]->next = cmd;
        else
            drawCmdLayerHead[layer] = cmd;
        drawCmdLayerTail[layer] = cmd;
        cmd->vertex_count = 4;
        cmd->blend_src = 2;
        cmd->blend_dst = 3;
        cmd->blend_op = 0;
    }
    cmd->type = -128;
    cmd->layer = layer;
    dst = cmd->vtx.cv;
    dst[0] = v[0];
    dst[1] = v[1];
    dst[2] = v[2];
    cmd->vertex_count = 3;
    return cmd;
}
#else
INCLUDE_ASM(drawCmdCreatePolyG3);
#endif

drawCmd_t *drawCmdCreatePolyG4(u32 layer, GuVertexCV16 *v)
{
    drawCmd_t *cmd = &drawCmdDummy;
    GuVertexCV16 *dst;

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
    }
    cmd->layer = layer;
    cmd->type = -128;
    dst = cmd->vtx.cv;
    dst[0] = v[0];
    dst[1] = v[1];
    dst[2] = v[2];
    dst[3] = v[3];
    return cmd;
}

#ifdef NON_MATCHING
/* 109 of 95 words differ: retest */
void drawCmdAllocLayer(u32 index, GuVertexCV16 *v)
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
        cmd->vertex_count = 4;
        cmd->blend_src = 2;
        cmd->blend_dst = 3;
        drawCmdLayerTail[index] = cmd;
        cmd->blend_op = 0;
    }
    cmd->layer = index;
    cmd->type = -128;
    cmd->vtx.cv[0] = v[0];
    cmd->vtx.cv[1] = v[1];
    cmd->vtx.cv[2] = v[2];
    cmd->vtx.cv[3] = v[3];
    cmd->blend_op = 0;
    cmd->blend_src = 2;
    cmd->blend_dst = 5;
}
#else
INCLUDE_ASM(drawCmdAllocLayer);
#endif

INCLUDE_ASM(drawCmdCreateQuadVerts);

u32 drawCmdCreateQuadVertsArg1(u32 index, u32 *a2)
{
    return drawCmdCreateQuadVerts(index, a2, 1);
}

INCLUDE_ASM(drawCmdCreateQuadVertsArg0);

#ifdef NON_MATCHING
/* 95 of 112 words differ: 103 off: madd for &drawCmdPool[count] (ours shifts, as drawCmdAllocLayer); retail duplicates the tail into both paths; two-return shape gave 110; proto fix GuVertexCV16 */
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

INCLUDE_DATA(lit_F2147483600_08c11524);
INCLUDE_DATA(lit_F240_08c11528);
INCLUDE_DATA(lit_F136_08c1152c);

#ifdef NON_MATCHING
/* 35 aligned diffs: saved registers and vertex-store scheduling; float-pool relocations also differ */
drawCmd_t *drawCmdCreateSpriteDstAlpha(s32 p0, u32 p1, s32 p2, float p3, float p4, float p5, float p6, float p7, float p8)
{
    drawCmd_t *cmd;
    GuVertexTV16 *second, *third, *fourth;
    u8 scaled;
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
    second = &cmd->tv[1];
    u1 = p5 + p3;
    second->u = u1;
    third = &cmd->tv[2];
    second->v = v0;
    cmd->tv[2].u = u0;
    v1 = p6 + p4;
    v1 &= 0xFFFF;
    scaled = drawCmdFlag[0];
    third->v = v1;
    cmd->tv[3].u = u1;
    fourth = &cmd->tv[3];
    fourth->v = v1;
    if (scaled) {
        f32 dx = 240.0f - p7;
        f32 dy = 136.0f - p8;
        f32 sx = drawScreenScale.x;
        f32 sy = drawScreenScale.y;
        p7 = 240.0f - dx * sx;
        p8 = 136.0f - dy * sy;
        p5 *= sx;
        p6 *= sy;
    }
    x0 = p7;
    y0 = p8;
    x1 = p7 + p5;
    y1 = p8 + p6;
    cmd->tv[0].x = x0;
    cmd->tv[0].y = y0;
    cmd->tv[0].z = 0;
    second->y = y0;
    second->z = 0;
    second->x = x1;
    third->x = x0;
    third->z = 0;
    third->y = y1;
    fourth->x = x1;
    fourth->y = y1;
    fourth->z = 0;
    cmd->blend_src = 2;
    cmd->blend_dst = 5;
    cmd->blend_op = 0;
    return cmd;
}
#else
INCLUDE_ASM(drawCmdCreateSpriteDstAlpha);
#endif

INCLUDE_DATA(lit_F2147483600_08c11530);
INCLUDE_DATA(lit_F240_08c11534);
INCLUDE_DATA(lit_Fm100_08c11538);
INCLUDE_DATA(lit_F136_08c1153c);
INCLUDE_DATA(lit_F100_08c11540);

#ifdef NON_MATCHING
/* 50 aligned diffs: oriented coordinate conversion and store scheduling; float relocations */
void drawCmdCreateSpriteDstAlphaInit(s32 type, u32 layer, u32 color, s32 flip, f32 x, f32 y, f32 w, f32 h, f32 u, f32 v)
{
    drawCmd_t *cmd = &drawCmdDummy;
    GuVertexTV16 *second, *third, *fourth;
    u32 u0, v0, u1, v1;
    u8 scaled;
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
    }
    cmd->layer = layer;
    cmd->type = type;
    cmd->color = color;
    if ((flip & 3) == 0) {
        u0 = (u32)u;
        cmd->tv[0].u = u0;
        v0 = (u32)v;
        cmd->tv[0].v = v0;
        second = &cmd->tv[1];
        u1 = (u32)(w + u);
        second->u = u1;
        third = &cmd->tv[2];
        second->v = v0;
        cmd->tv[2].u = u0;
        v1 = (u32)(h + v);
        v1 &= 0xFFFF;
        scaled = drawCmdFlag[0];
        third->v = v1;
        cmd->tv[3].u = u1;
        fourth = &cmd->tv[3];
        fourth->v = v1;
        if (scaled) {
            x = (240.0f - x) * drawScreenScalePctX / -100.0f + 240.0f;
            y = (136.0f - y) * drawScreenScalePctY / -100.0f + 136.0f;
            w = w * drawScreenScalePctX / 100.0f;
            h = h * drawScreenScalePctY / 100.0f;
        }
        x0 = x;
        x1 = w + x;
        y0 = y;
        y1 = h + y;
        cmd->tv[0].z = 0;
        cmd->tv[0].x = x0;
        cmd->tv[0].y = y0;
        second->y = y0;
        second->z = 0;
        second->x = x1;
        third->x = x0;
        third->z = 0;
        third->y = y1;
        fourth->x = x1;
        fourth->y = y1;
        fourth->z = 0;
    }
    if ((flip & 1) && !(flip & 2)) {
        u0 = (u32)u;
        cmd->tv[0].u = u0;
        v0 = (u32)v;
        cmd->tv[0].v = v0;
        second = &cmd->tv[1];
        u1 = (u32)(w + u);
        second->u = u1;
        third = &cmd->tv[2];
        second->v = v0;
        cmd->tv[2].u = u0;
        v1 = (u32)(h + v);
        v1 &= 0xFFFF;
        scaled = drawCmdFlag[0];
        third->v = v1;
        cmd->tv[3].u = u1;
        fourth = &cmd->tv[3];
        fourth->v = v1;
        if (scaled) {
            x = (240.0f - x) * drawScreenScalePctX / -100.0f + 240.0f;
            y = (136.0f - y) * drawScreenScalePctY / -100.0f + 136.0f;
            w = w * drawScreenScalePctX / 100.0f;
            h = h * drawScreenScalePctY / 100.0f;
        }
        x0 = x;
        y1 = h + y;
        y0 = y;
        x1 = w + x;
        cmd->tv[0].z = 0;
        cmd->tv[0].x = x0;
        cmd->tv[0].y = y1;
        second->y = y1;
        second->z = 0;
        second->x = x1;
        third->x = x0;
        third->z = 0;
        third->y = y0;
        fourth->x = x1;
        fourth->y = y0;
        fourth->z = 0;
    }
    if (!(flip & 1) && (flip & 2)) {
        u0 = (u32)u;
        cmd->tv[0].u = u0;
        v0 = (u32)v;
        cmd->tv[0].v = v0;
        second = &cmd->tv[1];
        u1 = (u32)(w + u);
        second->u = u1;
        third = &cmd->tv[2];
        second->v = v0;
        cmd->tv[2].u = u0;
        v1 = (u32)(h + v);
        v1 &= 0xFFFF;
        scaled = drawCmdFlag[0];
        third->v = v1;
        cmd->tv[3].u = u1;
        fourth = &cmd->tv[3];
        fourth->v = v1;
        if (scaled) {
            x = (240.0f - x) * drawScreenScalePctX / -100.0f + 240.0f;
            y = (136.0f - y) * drawScreenScalePctY / -100.0f + 136.0f;
            w = w * drawScreenScalePctX / 100.0f;
            h = h * drawScreenScalePctY / 100.0f;
        }
        y0 = y;
        x1 = w + x;
        x0 = x;
        y1 = h + y;
        cmd->tv[0].z = 0;
        cmd->tv[0].x = x1;
        cmd->tv[0].y = y0;
        second->y = y0;
        second->z = 0;
        second->x = x0;
        third->x = x1;
        third->z = 0;
        third->y = y1;
        fourth->x = x0;
        fourth->y = y1;
        fourth->z = 0;
    }
    if ((flip & 1) && (flip & 2)) {
        u0 = (u32)u;
        cmd->tv[0].u = u0;
        v0 = (u32)v;
        cmd->tv[0].v = v0;
        second = &cmd->tv[1];
        u1 = (u32)(w + u);
        second->u = u1;
        third = &cmd->tv[2];
        second->v = v0;
        cmd->tv[2].u = u0;
        v1 = (u32)(h + v);
        v1 &= 0xFFFF;
        scaled = drawCmdFlag[0];
        third->v = v1;
        cmd->tv[3].u = u1;
        fourth = &cmd->tv[3];
        fourth->v = v1;
        if (scaled) {
            x = (240.0f - x) * drawScreenScalePctX / -100.0f + 240.0f;
            y = (136.0f - y) * drawScreenScalePctY / -100.0f + 136.0f;
            w = w * drawScreenScalePctX / 100.0f;
            h = h * drawScreenScalePctY / 100.0f;
        }
        x0 = x;
        y0 = y;
        x1 = w + x;
        y1 = h + y;
        cmd->tv[0].z = 0;
        cmd->tv[0].x = x1;
        cmd->tv[0].y = y1;
        second->y = y1;
        second->z = 0;
        second->x = x0;
        third->x = x1;
        third->z = 0;
        third->y = y0;
        fourth->x = x0;
        fourth->y = y0;
        fourth->z = 0;
    }
}
#else
INCLUDE_ASM(drawCmdCreateSpriteDstAlphaInit);
#endif

INCLUDE_ASM(drawFreeAllPicturesProc);

#ifdef NON_MATCHING
/* 1 of 2 words differ: nonmatch: retail passes char p3 in a3 without seb; s32 p3 and char p3 both differ, header is char */
void drawFreeAllPicturesProcB(s32 p0, u32 p1, u32 p2, s32 p3, float p4, float p5, float p6, float p7, float p8, float p9)
{
    drawCmdCreateSpriteDstAlphaInit(p0, p1, p2, p3, p4, p5, p6, p7, p8, p9);
}
#else
INCLUDE_ASM(drawFreeAllPicturesProcB);
#endif

INCLUDE_ASM(drawFreeAllPictures);

void drawFreeScenePictures(void)
{
  s32 i;

  for (i = 318; i < 415; i++)
  {
    if (drawPictureTable[i])
    {
      sceGiqPictureUnload(drawPictureTable[i]);
      sceGiqPictureDelete(drawPictureTable[i]);
      drawPictureTable[i] = NULL;
    }
    if (drawPictureClutBuf[i])
    {
      sysMemFree(drawPictureClutBuf[i]);
      drawPictureClutBuf[i] = NULL;
      drawPictureTintFlags[i] = 0;
      drawPictureSizes[i] = 0;
    }
    if (drawInvertClutBuf[i])
    {
      sysMemFree(drawInvertClutBuf[i]);
      drawInvertClutBuf[i] = NULL;
    }
  }
  for (i = 242; i < 275; i++)
  {
    if (drawPictureTable[i])
    {
      sceGiqPictureUnload(drawPictureTable[i]);
      sceGiqPictureDelete(drawPictureTable[i]);
      drawPictureTable[i] = NULL;
    }
    if (drawPictureClutBuf[i])
    {
      sysMemFree(drawPictureClutBuf[i]);
      drawPictureClutBuf[i] = NULL;
      drawPictureTintFlags[i] = 0;
      drawPictureSizes[i] = 0;
    }
    if (drawInvertClutBuf[i])
    {
      sysMemFree(drawInvertClutBuf[i]);
      drawInvertClutBuf[i] = NULL;
    }
  }
}

s32 drawLoadPicture(s32 index, const char *name, u32 size)
{
    sceGiqPicture_t **pic = &drawPictureTable[index];
    void **invert;
    sceGiqPicture_t *created;

    if (*pic) {
        sceGiqPictureUnload(*pic);
        sceGiqPictureDelete(*pic);
        *pic = NULL;
    }
    if (drawPictureClutBuf[index]) {
        sysMemFree(drawPictureClutBuf[index]);
        drawPictureClutBuf[index] = NULL;
        drawPictureTintFlags[index] = 0;
        drawPictureSizes[index] = 0;
    }
    invert = &drawInvertClutBuf[index];
    if (*invert) {
        sysMemFree(*invert);
        *invert = NULL;
    }
    created = sceGiqPictureCreate(0);
    sceGiqPictureLoadFile(created, name, size, 0);
    *pic = created;
    return 1;
}

s32 drawLoadPictureFile(u32 *a1, s32 index, s32 a3)
{
    sceGiqPicture_t **slot;
    void *buf;
    void **inv;
    sceGiqPicture_t *pic;
    void *data;
    u32 size[3];

    slot = &drawPictureTable[index];
    if (*slot) {
        sceGiqPictureUnload(*slot);
        sceGiqPictureDelete(*slot);
        *slot = NULL;
    }
    buf = drawPictureClutBuf[index];
    if (buf) {
        sysMemFree(buf);
        drawPictureClutBuf[index] = NULL;
        drawPictureTintFlags[index] = 0;
        drawPictureSizes[index] = 0;
    }
    inv = &drawInvertClutBuf[index];
    if (*inv) {
        sysMemFree(*inv);
        *inv = NULL;
    }
    packGetEntry(a1, a3, &data, size);
    if (sceGiqPictureCheckFileHeader(data, size[0]) != 1) {
        return 0;
    }
    pic = sceGiqPictureCreate(0);
    if (!pic) {
        return 0;
    }
    sceGiqPictureLoadFile(pic, data, size[0], 0);
    *slot = pic;
    return 1;
}

s32 sndInitStreams(void)
{
    sndStream_t *s;
    s32 i;
    s32 dataSize;
    const s32 altSize = 0x20000;
    const s32 primarySize = 0x40000;

    s = sndStreamWork;
    i = 0;
    sndInitStreamsUnreadB = 0;
    sndInitStreamsUnread[0] = 0;
    do {
        memset(s, 0, sizeof(sndStream_t));
        s->channel = i;
        s->thread = -1;
        s->nextIndex = -1;
        s->index = -1;
        s->fadeStep = 1024;
        s->bufSize = 0x8000;
        s->volume = 0x8000;
        s->readState = 0;
        s->stateByte = NULL;
        if (i == 0) {
            sndStreamWork[0].dataSize = primarySize;
        } else {
            s->dataSize = altSize;
        }
        dataSize = s->dataSize;
        dataSize += sizeof(u32);
        s->data = sysMemZalloc(dataSize);
        s->buf2 = sysMemZalloc(0x8004);
        ++i;
        ++s;
    } while (i != 2);
    return 1;
}

INCLUDE_ASM(sndStreamDeleteThreads);
INCLUDE_ASM(sndStreamSetStateByte);

s32 sndStreamGetStateByte(s32 index)
{
    return (s32)sndStreamWork[index].stateByte;
}

s32 sndStreamGetIndex(s32 ch)
{
    return sndStreamWork[ch].index;
}

s32 sndStreamGetNextIndex(s32 ch)
{
    return sndStreamWork[ch].nextIndex;
}

s32 sndStreamCheckActive(s32 index)
{
    return sndStreamWork[index].active;
}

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
INCLUDE_DATA(sndAtracWritePtr);
INCLUDE_DATA(movPrepareMode);
INCLUDE_DATA(movPlayState);
INCLUDE_DATA(movTermFlag);
INCLUDE_DATA(movPlayActive);
INCLUDE_DATA(movPreparePlayFlagC);
INCLUDE_DATA(movPreparePlayFlagD);
INCLUDE_DATA(movFromMemory);
INCLUDE_DATA(movThreadSoundId);
INCLUDE_DATA(movThreadReadId);
INCLUDE_DATA(movThreadDisplayId);
INCLUDE_DATA(movAtracEsBuf);
INCLUDE_DATA(movMpegMem);
INCLUDE_DATA(movRingbufferMem);
INCLUDE_DATA(movAvcEsBuf);
INCLUDE_DATA(movStreamWork);
INCLUDE_DATA(movIDBuf);
INCLUDE_DATA(movThreadArg);
INCLUDE_DATA(movSoundWork);
INCLUDE_DATA(movMemWork);
INCLUDE_DATA(movPreparePlayPtrB);
INCLUDE_DATA(movThreadSoundIndex);
INCLUDE_DATA(saveMsgDialogCode);
INCLUDE_DATA(saveMsgDialogActive);
INCLUDE_DATA(saveMsgDialogDone);
INCLUDE_DATA(saveConfirmText);
INCLUDE_DATA(saveConfirmMsgId);
INCLUDE_DATA(saveConfirmActive);
INCLUDE_DATA(saveConfirmResult);
INCLUDE_DATA(saveMsgDialogState);
INCLUDE_DATA(saveConfirmState);
INCLUDE_DATA(saveAutoLoadKeepTime);
INCLUDE_DATA(saveKind);
INCLUDE_DATA(saveWriteFlag);
INCLUDE_DATA(savePic1File);
INCLUDE_DATA(saveIcon1File);
INCLUDE_DATA(saveIcon0File);
INCLUDE_DATA(savePackData);
INCLUDE_DATA(saveMainState);
INCLUDE_DATA(saveInstallStarted);
INCLUDE_DATA(saveInstallState);
INCLUDE_DATA(saveAltTitle);
INCLUDE_DATA(savePic1Size);
INCLUDE_DATA(savePic1Buf);
INCLUDE_DATA(saveIcon1Size);
INCLUDE_DATA(saveIcon1Buf);
INCLUDE_DATA(saveIcon0Size);
INCLUDE_DATA(saveIcon0Buf);
INCLUDE_DATA(saveWaitOkTimer);
INCLUDE_DATA(saveWaitErrorTimer);
INCLUDE_DATA(saveLoadValid);
INCLUDE_DATA(saveLoadTimer);
INCLUDE_DATA(saveGameDataPrev);
INCLUDE_DATA(saveLoadAlpha);
INCLUDE_DATA(saveLoadFade);
INCLUDE_DATA(saveAutoDeleteResult);
INCLUDE_DATA(saveAutoDeleteTimer);
INCLUDE_DATA(saveAutoDeleteAlpha);
INCLUDE_DATA(saveAutoDeleteFade);
INCLUDE_DATA(saveAutoLoadValid);
INCLUDE_DATA(saveAutoLoadTimer);
INCLUDE_DATA(saveAutoBuf);

INCLUDE_ASM(sndSeekAtracStream);
INCLUDE_ASM(sndAddAtracStreamData);
INCLUDE_ASM(sndAddAtracStreamDataAsync);
INCLUDE_DATA(sndAtracBuf);
INCLUDE_DATA(lit_SDecodingPosition10d10dN_08c14144);

INCLUDE_ASM(sndAtracPrintDecodePos);
INCLUDE_ASM(sndResetBgmAtrac);
INCLUDE_ASM(sndPollStreamFlags);

#ifdef NON_MATCHING
/* 16 of 27 words differ: nonmatch 16 words: retail keeps &sndStreamWork[ch] in a2 and copies it to s0 (two pointer locals); gcc merges them; tried v1/v2 copy and sndStreamWork[ch].index */
s32 sndStreamStopFade(s32 ch)
{
  sndStream_t *v1;
  SceUID eventFlag;

  v1 = &sndStreamWork[ch];
  if (v1->active)
  {
    eventFlag = v1->atrac.eventFlag;
    v1->fadeStep = 256;
    v1->nextIndex = -1;
    v1->busy = 1;
    sceKernelSetEventFlag(eventFlag, 2u);
  }
  sndStreamWork[ch].index = -1;
  return -1;
}
#else
INCLUDE_ASM(sndStreamStopFade);
#endif

#ifdef NON_MATCHING
/* 14 of 25 words differ: target copies &work[ch] into s0 (a2 stays for ifs); ours merges to one reg; tried s2=s copy, re-index */
s32 sndStreamStop(s32 ch)
{
    sndStream_t *s = &sndStreamWork[ch];

    if (s->active) {
        s->nextIndex = -1;
        s->busy = 1;
        sceKernelSetEventFlag(s->atrac.eventFlag, 2);
    }
    sndStreamWork[ch].index = -1;
    return -1;
}
#else
INCLUDE_ASM(sndStreamStop);
#endif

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
                sceKernelSetEventFlag(s->atrac.eventFlag, 2);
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

INCLUDE_DATA(lit_SStatusflag_08c14164);

s32 sndStreamOpen(const char *path, SceOff offset, void *data, SceSize dataSize, u8 *secondBuffer, SceSize secondBufferSize, s32 streamNo, sndAtrac_t *work)
{
    s32 loopStart;
    s32 loopEnd;
    u32 position;
    u32 dataBytes;
    s32 result;
    s32 bytesRead;
    s32 flag;

    work->fd = work->atracId = work->eventFlag = -1;
    work->offset = offset;
    work->streamNo = streamNo;
    fileWaitUmdReady();
    result = fileOpen(path, 1, 0);
    work->fd = result;
    if (result < 0) {
        goto fail;
    }
    if (work->offset != 0) {
        result = (s32)sceIoLseek(result, work->offset, 0);
        if (result < 0) {
            goto fail;
        }
    }
    bytesRead = sceIoRead(work->fd, data, dataSize);
    if (bytesRead < 0) {
        goto readFailed;
    }
    result = sceAtracSetDataAndGetID(data, bytesRead);
    work->atracId = result;
    if (result < 0) {
        goto closeFile;
    }
    result = sceAtracGetSecondBufferInfo(result, &position, &dataBytes);
    if (result != (s32)0x80630022) {
        if (result < 0) {
            goto fail;
        }
        result = (s32)sceIoLseek(work->fd, position + work->offset, 0);
        if (result < 0) {
            goto fail;
        }
        bytesRead = sceIoRead(work->fd, secondBuffer, secondBufferSize);
        result = sceAtracSetSecondBuffer(work->atracId, secondBuffer, bytesRead);
        if (result < 0) {
            goto fail;
        }
    }
    result = sceKernelCreateEventFlag(lit_SStatusflag_08c14164, 0, 0, NULL);
    work->eventFlag = result;
    if (result < 0) {
        goto fail;
    }
    result = sceAtracGetSoundSample(work->atracId, &work->totalSamples, &loopStart, &loopEnd);
    if (result < 0) {
        goto fail;
    }
    sceAtracSetLoopNum(work->atracId, -1);
    result = 0;
    goto done;

fail:
    if (work->atracId >= 0) {
        sceAtracReleaseAtracID(work->atracId);
    }
closeFile:
    if (work->fd > 0) {
        sceIoClose(work->fd);
    }
    flag = work->eventFlag;
    if (flag < 0) {
        goto done;
    }
deleteFlag:
    sceKernelDeleteEventFlag(flag);
done:
    return result;

readFailed:
    if (work->atracId >= 0) {
        sceAtracReleaseAtracID(work->atracId);
    }
    if (work->fd > 0) {
        sceIoClose(work->fd);
    }
    flag = work->eventFlag;
    result = bytesRead;
    if (flag >= 0) {
        goto deleteFlag;
    }
    goto done;
}

INCLUDE_DATA(sndStreamTable);
INCLUDE_DATA(sndStreamFuncTable);
INCLUDE_DATA(saveGzipData);
INCLUDE_DATA(lit_SBGMALLBIN_08c14170);
INCLUDE_DATA(lit_SVOICEALLBIN_08c1417c);
INCLUDE_DATA(lit_SDisc0PSPGAMEUSRDIRSdataS_08c1418c);
INCLUDE_DATA(lit_SThreadBGM_08c141ac);

INCLUDE_ASM(sndStreamPlay);

#ifdef NON_MATCHING
/* 371 of 384 words differ: nonmatch 371 (17 reg-only), 367 vs 384 words: draft compiles against exported sndStream_t/sndAtrac_t (atrac.atracId/fd/offset/eventFlag/streamNo/totalSamples, volumeStep at 0x54). Retail keeps three IVs (i, sd, and an atrac offset v0=32 +0x70 giving separate &sndStreamWork[i].atrac) and loads data/dataSize/buf2 into locals (stack 0x120/0x124, fp) before sprintf; tried at=&sd->atrac and the locals, 381 to 371 */
void sndStreamUpdate(void)
{
    sndStream_t *sd;
    sndAtrac_t *at;
    void *data;
    u32 dataSize;
    u8 *buf2;
    s32 i;
    s32 st;
    s32 ret;
    s32 loopStart;
    s32 loopEnd;
    u32 position;
    u32 dataByte;
    u32 size;
    u32 table;
    SceInt64 res;
    char path[264];

    for (i = 0; i < 2; i++) {
        sd = &sndStreamWork[i];
        if (!sd->active && sd->nextIndex >= 0) {
            if (!sd->scale) {
                sndStreamPlay(sd->nextIndex, i);
                sd->nextIndex = -1;
            } else {
                at = &sd->atrac;
                data = sd->data;
                dataSize = sd->dataSize;
                buf2 = sd->buf2;
                size = 0;
                if (i) {
                    sprintf(path, "disc0:/PSP_GAME/USRDIR/sdata/%s", "VOICEALL.BIN");
                    table = sndStreamTable[sd->nextIndex];
                } else {
                    sprintf(path, "disc0:/PSP_GAME/USRDIR/sdata/%s", "BGMALL.BIN");
                    table = sndStreamFuncTable[sd->nextIndex];
                }
                st = sd->scale;
                if (st == 0x8000) {
                    if (at->atracId >= 0) {
                        sceAtracReleaseAtracID(at->atracId);
                    }
                    if (at->fd > 0) {
                        sceIoClose(at->fd);
                    }
                    if (at->eventFlag >= 0) {
                        sceKernelDeleteEventFlag(at->eventFlag);
                    }
                    st = 0x1000;
                    sd->scale = 0x1000;
                    goto after;
                }
                if (st == 0x1000) {
                    at->offset = table;
                    at->eventFlag = -1;
                    at->atracId = -1;
                    at->fd = -1;
                    at->streamNo = i;
                    fileWaitUmdReady();
                    st = 0x2000;
                    sd->scale = 0x2000;
                }
                if (st == 0x2000) {
                    at->fd = fileOpenAsync(path, 1, 0);
                    if (at->fd < 0) {
                        goto fail;
                    }
                    st = 0x2001;
                    sd->scale = 0x2001;
                }
                if (st == 0x2001) {
                    ret = sceIoPollAsync(at->fd, &res);
                    if (ret) {
                        if (ret < 0) {
                            goto fail;
                        }
                        st = sd->scale;
                    } else {
                        if (res < 0) {
                            goto fail;
                        }
                        st = 0x3000;
                        sd->scale = 0x3000;
                    }
                }
                if (st == 0x3000) {
                    if (at->offset) {
                        if (sceIoLseekAsync(at->fd, at->offset, 0) < 0) {
                            goto fail;
                        }
                        st = 0x3001;
                        sd->scale = 0x3001;
                    } else {
                        st = 0x3500;
                        sd->scale = 0x3500;
                    }
                }
                if (st == 0x3001) {
                    ret = sceIoPollAsync(at->fd, &res);
                    if (ret) {
                        if (ret < 0) {
                            goto fail;
                        }
                        st = sd->scale;
                    } else {
                        if (res < 0) {
                            goto fail;
                        }
                        st = 0x3500;
                        sd->scale = 0x3500;
                    }
                }
                if (st == 0x3500) {
                    if (sceIoReadAsync(at->fd, data, dataSize)) {
                        goto fail;
                    }
                    st = 0x3501;
                    sd->scale = 0x3501;
                }
                if (st == 0x3501) {
                    ret = sceIoPollAsync(at->fd, &res);
                    if (ret) {
                        if (ret < 0) {
                            goto fail;
                        }
                        st = sd->scale;
                    } else {
                        if (res < 0) {
                            goto fail;
                        }
                        st = 0x4000;
                        size = res;
                        sd->scale = 0x4000;
                    }
                }
                if (st == 0x4000) {
                    at->atracId = sceAtracSetDataAndGetID(data, size);
                    if (at->atracId < 0) {
                        goto fail;
                    }
                    st = 0x5000;
                    sd->scale = 0x5000;
                }
                if (st == 0x5000) {
                    ret = sceAtracGetSecondBufferInfo(at->atracId, &position, &dataByte);
                    if (ret == -2140995550) {
                        st = 0x7000;
                        sd->scale = 0x7000;
                    } else {
                        if (ret < 0) {
                            goto fail;
                        }
                        st = 0x6000;
                        sd->scale = 0x6000;
                    }
                }
                if (st == 0x6000) {
                    if (sceIoLseekAsync(at->fd, position + at->offset, 0) < 0) {
                        goto fail;
                    }
                    st = 0x6001;
                    sd->scale = 0x6001;
                }
                if (st == 0x6001) {
                    ret = sceIoPollAsync(at->fd, &res);
                    if (ret) {
                        if (ret < 0) {
                            goto fail;
                        }
                        st = sd->scale;
                    } else {
                        if (res < 0) {
                            goto fail;
                        }
                        st = 0x6500;
                        sd->scale = 0x6500;
                    }
                }
                if (st == 0x6500) {
                    if (sceIoReadAsync(at->fd, buf2, 0x8000)) {
                        goto fail;
                    }
                    st = 0x6501;
                    sd->scale = 0x6501;
                }
                if (st == 0x6501) {
                    ret = sceIoPollAsync(at->fd, &res);
                    if (ret) {
                        if (ret < 0) {
                            goto fail;
                        }
                        st = sd->scale;
                    } else {
                        if (res < 0) {
                            goto fail;
                        }
                        if (sceAtracSetSecondBuffer(at->atracId, buf2, res) < 0) {
                            goto fail;
                        }
                        st = 0x7000;
                        sd->scale = 0x7000;
                    }
                }
                if (st == 0x7000) {
                    at->eventFlag = sceKernelCreateEventFlag("statusflag", 0, 0, NULL);
                    if (at->eventFlag < 0) {
                        goto fail;
                    }
                    if (sceAtracGetSoundSample(at->atracId, &at->totalSamples, &loopStart, &loopEnd) < 0) {
                        goto fail;
                    }
                    sceAtracSetLoopNum(at->atracId, -1);
                    st = 0xFFFF;
                    sd->scale = 0xFFFF;
                }
                goto after;
fail:
                st = 0x8000;
                sd->scale = 0x8000;
after:
                if (st == 0xFFFF) {
                    sd->scale = 0;
                    sd->thread = sceKernelCreateThread("thread BGM", sndThreadBgm, 16, 0x10000, 0, NULL);
                    if (sd->thread < 0 || sceKernelStartThread(sd->thread, 0x70, sd)) {
                        if (sceWaveExit()) {
                            st = 0x8000;
                            sd->scale = 0x8000;
                            goto tail;
                        }
                        st = sd->scale;
                    } else {
                        st = sd->scale;
                        sd->active = 1;
                    }
                }
                if (!st) {
                    sd->index = sd->nextIndex;
                    sd->nextIndex = -1;
                    sd->volumeStep = 0;
                }
            }
        }
tail:
        if (sd->stateByte) {
            u8 *stateByte = sd->stateByte;

            if (*stateByte == 1) {
                if (sd->active) {
                    *stateByte = 2;
                }
            } else if (*stateByte == 2) {
                if (!sd->active) {
                    sd->stateByte = NULL;
                    *stateByte = 3;
                }
            }
        }
    }
    sndUpdateSeFades();
}
#else
INCLUDE_ASM(sndStreamUpdate);
#endif

INCLUDE_DATA(lit_F1_08c11548);

#ifdef NON_MATCHING
/* scratch/frame layout, scheduling and literal relocations (614 words differ; 639 vs 642 words) */
s32 sndThreadBgm(SceSize args, s32 *argp)
{
    s32 remain;
    s32 end;
    s32 n;
    union {
        u32 info;
        s32 error;
        SceInt64 result;
    } io;
    u16 raw[0x4000 + 30] __attribute__((aligned(4)));
    u16 *buf;
    sndAtrac_t *atrac;
    sndStream_t *stream;
    s32 level;
    u32 pos;
    u32 written;
    s32 state;
    s32 minFrames;
    s32 changed;
    u32 avail;
    s32 cnt;
    s32 i;
    s32 k;
    s32 r;
    u16 *src;
    f32 step;
    f32 gain;

    /* The wave device needs a 64-byte-aligned PCM buffer. */
    buf = (u16 *)(((u32)raw + 60) & ~63U);
    if (*argp == 0) {
        level = sysGetConfig(2) * 6;
    } else {
        level = sysGetConfig(4) * 25;
    }
    stream = &sndStreamWork[*argp];
    level *= stream->volume;
    if (level != 0) {
        level /= 100;
    }
    stream->readState = 0;
    atrac = &stream->atrac;
    written = 0;
    sceAtracGetRemainFrame(atrac->atracId, &remain);
    pos = 0;
    minFrames = remain / 2;
    if (minFrames < 1) {
        minFrames = 1;
    }
    state = 0;
    stream = &sndStreamWork[*argp];
    stream->flag = 0;
    stream->paused = 0;
    while (1) {
        s32 volumeStep;
        stream = &sndStreamWork[*argp];
        changed = 0;
        if (stream->threadBgmFlag) {
            stream->threadBgmFlag = 0;
            changed = 1;
        }
        volumeStep = stream->volumeStep;
        if (volumeStep != 0) {
            stream->volume += volumeStep;
            if (volumeStep > 0) {
                if (stream->volume >= stream->volumeTarget) {
                    stream->volume = stream->volumeTarget;
                    stream->volumeStep = 0;
                }
            } else if (stream->volume <= stream->volumeTarget) {
                stream->volume = stream->volumeTarget;
                stream->volumeStep = 0;
            }
            changed = 1;
        }
        if (changed) {
            if (*argp == 0) {
                level = sysGetConfig(2) * 6;
            } else {
                level = sysGetConfig(4) * 25;
            }
            level *= sndStreamWork[*argp].volume;
            if (level != 0) {
                level /= 100;
            }
        }
        stream = &sndStreamWork[*argp];
        if (stream->paused) {
            do {
                if (stream->flag) {
                    goto stop;
                }
                sceKernelDelayThreadCB(100);
                stream = &sndStreamWork[*argp];
            } while (stream->paused);
        }
        if (stream->flag) {
            goto stop;
        }
        sceAtracGetNextDecodePosition(atrac->atracId, &io.info);
        sprintf(sndAtracBuf, "Decoding Position  %10d/%10d\n", (s32)io.info, atrac->totalSamples);
        if (sceAtracDecodeData(atrac->atracId, &buf[pos * 2], &n, &end, &remain) < 0) {
            sceAtracGetInternalErrorInfo(atrac->atracId, &io.error);
            goto flush;
        }
        pos += n;
        avail = pos - written;
        if (avail >= 0x800) {
            goto writeBuffer;
        }
    afterWrite:
        if (pos >= 0x1800) {
            goto compactBuffer;
        }
    afterCompact:
        stream = &sndStreamWork[*argp];
        if (remain <= minFrames) {
            if (remain != -1 && stream->readState == 0) {
                goto seekBuffer;
            }
        }
    pollRead:
        stream = &sndStreamWork[*argp];
        if (stream->readState != 0) {
            SceUID fd = atrac->fd;
            s32 atracId = atrac->atracId;
            if (stream->readState == 1) {
                if (sceIoPollAsync(fd, &io.result) == 0) {
                    if (sceIoReadAsync(fd, sndAtracWritePtr, sndAtracWritableBytes) == 0) {
                        stream->readState = 2;
                    } else {
                        stream->readState = 0;
                        sndStreamWork[*argp].readState = 0;
                    }
                }
            } else {
                r = sceIoPollAsync(fd, &io.result);
                if (r == 0) {
                    sceAtracAddStreamData(atracId, io.result);
                    sndStreamWork[*argp].readState = 0;
                } else if (r < 0) {
                    sndStreamWork[*argp].readState = 0;
                }
            }
        }
        if (state != 2) {
            SceUID eventFlag = atrac->eventFlag;
            if (sceKernelPollEventFlag(eventFlag, 1, 0x21, NULL) == 0) {
                state = 1;
            }
            if (sceKernelPollEventFlag(eventFlag, 2, 0x21, NULL) == 0) {
                state = 2;
            }
        }
        if (state == 2) {
            level -= sndStreamWork[*argp].fadeStep;
            if (level < 0) {
                sndStreamWork[*argp].fadeStep = 1024;
                level = 0;
                end = 1;
            }
        }
        if (end) {
            goto flush;
        }
    }

writeBuffer:
    src = &buf[written * 2];
    cnt = avail & ~0x3F;
    if (state == 1) {
        u16 *cursor = src;
        step = 1.0f / cnt;
        for (i = 0, k = cnt - 1; i < cnt; i++, k--, cursor += 2) {
            s16 left = cursor[0];
            s16 right = cursor[1];
            gain = step * k;
            cursor[0] = (s16)(s32)(gain * left);
            cursor[1] = (s16)(s32)(gain * right);
        }
        cursor = &src[i * 2];
        for (k = (s32)avail - i; k > 0; k--, cursor += 2) {
            cursor[0] = 0;
            cursor[1] = 0;
        }
    }
    written += cnt;
    sceWaveAudioSetSample(atrac->streamNo, cnt);
    sceWaveAudioWriteBlocking(atrac->streamNo, level, level, src);
    if (state == 1) {
        sndResetBgmAtrac(atrac);
        state = 0;
    }
    goto afterWrite;

compactBuffer:
    pos -= written;
    memcpy(buf, &buf[written * 2], pos * 4);
    written = 0;
    goto afterCompact;

seekBuffer:
    {
        SceOff offset = atrac->offset;
        SceUID fd = atrac->fd;
        sceAtracGetStreamDataInfo(atrac->atracId, &sndAtracWritePtr, &sndAtracWritableBytes, &io.info);
        sceIoLseekAsync(fd, offset + io.info, 0);
        sndStreamWork[*argp].readState = 1;
    }
    goto pollRead;

stop:
    end = 1;
    level = 0;
    sndStreamWork[*argp].flag = 0;
    goto close;
flush:
    if (level != 0 && written < pos) {
        memset(&buf[pos * 2], 0, (2048 - (pos - written)) * 4);
        sceWaveAudioSetSample(atrac->streamNo, 2048);
        sceWaveAudioWriteBlocking(atrac->streamNo, level, level, &buf[written * 2]);
    }
close:
    sceWaveAudioWriteBlocking(atrac->streamNo, level, level, NULL);
    if (sndStreamWork[*argp].readState != 0) {
        SceInt64 result;
        do {
            SceUID fd = atrac->fd;
            s32 atracId = atrac->atracId;
            stream = &sndStreamWork[*argp];
            if (stream->readState == 1) {
                if (sceIoPollAsync(fd, &result) == 0) {
                    if (sceIoReadAsync(fd, sndAtracWritePtr, sndAtracWritableBytes) != 0) {
                        stream->readState = 0;
                        break;
                    }
                    stream->readState = 2;
                }
            } else {
                r = sceIoPollAsync(fd, &result);
                if (r == 0) {
                    sceAtracAddStreamData(atracId, result);
                    break;
                }
                if (r < 0) {
                    break;
                }
            }
            sceKernelDelayThreadCB(10000);
        } while (1);
        sndStreamWork[*argp].readState = 0;
    }
    if (atrac->atracId >= 0) {
        sceAtracReleaseAtracID(atrac->atracId);
    }
    if (atrac->fd > 0) {
        sceIoClose(atrac->fd);
    }
    if (atrac->eventFlag >= 0) {
        sceKernelDeleteEventFlag(atrac->eventFlag);
    }
    sndStreamWork[*argp].active = 0;
    sceKernelExitDeleteThread(1);
    sndStreamWork[*argp].thread = -1;
    return 0;
}
#else
INCLUDE_ASM(sndThreadBgm);
#endif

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
