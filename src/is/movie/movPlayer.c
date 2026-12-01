#include "common.h"
#include "battle/btlCmdMenu.h"
#include "debug/dbgMenu.h"
#include "dungeon/cmbMap.h"
#include "lib/libc/libc.h"
#include "lib/sceGu/sceGuSetCallback2.h"
#include "lib/sceWave/sceWave.h"
#include "movie/movPlayer.h"
#include "section/bss_0001.h"
#include "section/sceStub_text.h"
#include "sound/sndControl.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"

void movSetRingbufferBlocks(s32 a1, s32 a2)
{
    movRingbufferBlockCount = a1;
    movRingbufferBlockPackets = a2;
}

INCLUDE_ASM(movResetRingbufferBlocks);
INCLUDE_ASM(movInitFrameQueue);
INCLUDE_ASM(movTimeQueuePushSet);
INCLUDE_ASM(movTimeQueuePushProc);
INCLUDE_ASM(movTimeQueuePush);
INCLUDE_ASM(movTimeQueuePop);

s32 movTimeQueuePopGetField14(movThreadArgs_t *a1)
{
    return a1->count;
}

INCLUDE_ASM(movTimeQueuePopGetField18);

s32 movTimeQueuePopGetFieldSet(movThreadArgs_t *a1, s32 *a2)
{
    *a2 = a1->pts[a1->tail];
    return 0;
}

INCLUDE_ASM(movTimeQueuePopGetFieldSetB);
INCLUDE_ASM(movTimeQueuePopGetFieldSetC);

s32 movTimeQueuePopGetFieldGet(movThreadArgs_t *a1)
{
    return a1->size - a1->count;
}

INCLUDE_ASM(movInitDisplaySet);

s32 movInitDisplayGet(movDisplayFrameWork_t *a1)
{
    return a1->capacity - a1->threadDisplayCount;
}

INCLUDE_ASM(movInitDisplaySetB);
INCLUDE_ASM(movInitDisplay);
INCLUDE_ASM(movConvertFrame);

s32 movConvertFrameSetField20(movDisplayFrameWork_t *a1, s32 a2)
{
    a1->syncMode = a2;
    return 0;
}

INCLUDE_ASM(movPlayInit);
INCLUDE_ASM(movFrameQueuePop);
INCLUDE_ASM(movFrameQueuePush);
INCLUDE_ASM(movFrameQueuePushGetField20);
INCLUDE_ASM(movFrameQueuePushSetEventBit1);
INCLUDE_ASM(movFrameQueuePushClearEventBits);
INCLUDE_ASM(movGetEventFlagPattern);
INCLUDE_ASM(movKernelSetEventFlagProc);

s32 movKernelSetEventFlag(movEventFlags_t *a1, u32 a2)
{
    return sceKernelSetEventFlag(a1->control, a2);
}

INCLUDE_ASM(movIoSemaInit);

s32 movFreeIoSema(void)
{
  SceUID v0;
  if (movIoSema >= 0)
  {
    sceUmdCancelWaitDriveStat();
    sceKernelWaitSema(movIoSema, 1, NULL);
    v0 = movIoSema;
    movIoSema = -1;
    sceKernelDeleteSema(v0);
  }
  return 0;
}

INCLUDE_ASM(movSoundInit);
INCLUDE_ASM(movResetSoundCount);
INCLUDE_ASM(movPlayInitB);
INCLUDE_ASM(movSoundInitSetField24);
INCLUDE_ASM(movSoundWrite);
INCLUDE_ASM(movSeekFileLoad);
INCLUDE_ASM(movSeekFile);

void movVblankCallback(s32 idx, void *cookie)
{
    movEventFlags_t *flags = cookie;

    sceKernelSetEventFlag(flags->wait, 3);
}

INCLUDE_ASM(control_delete);
INCLUDE_ASM(movVblankFree);
INCLUDE_ASM(movVblankFreeProc);

s32 movVblankFreeWait(movEventFlags_t *a1)
{
    sceKernelWaitEventFlag(a1->control, 2, 0, NULL, NULL);
    return 0;
}

s32 movVblankFreeWaitB(movEventFlags_t *a1)
{
    sceKernelWaitEventFlag(a1->control, 1, 0, NULL, NULL);
    return 0;
}

s32 movVblankFreeRetWait(movEventFlags_t *a1)
{
    sceKernelWaitEventFlag(a1->wait, 1, 0x21, NULL, NULL);
    return 0;
}

s32 movVblankFreeRetWaitB(movEventFlags_t *a1)
{
    sceKernelWaitEventFlag(a1->wait, 2, 0x21, NULL, NULL);
    return 0;
}

INCLUDE_ASM(movVblankFreeRetSet);
INCLUDE_ASM(movVblankFreeRetSetB);

s32 movVblankFreeRet0(void)
{
    return 0;
}

INCLUDE_ASM(movVblankFreeGetField4);
INCLUDE_ASM(movVblankFreeSetField4);
INCLUDE_ASM(movMpegRingbufferAvailableSize);

#ifdef NON_MATCHING
/* 92 of 106 words differ: 92 words: header movPosX/movPosY f32 forces cvt, retail stores raw ints (header_gaps); placeholder movPreparePlayValueD[0] */
void movPreparePlay(s32 a1, s32 a2, u32 a3, s32 a4, s32 a5, u32 a6, u32 a7)
{
    sndStopStream(0);
    sndWaitStream(0);
    sndStopStream(1);
    sndWaitStream(1);
    sceKernelPowerTick(0);
    movPlayTimer = a1;
    movWidth = a6;
    movPreparePlayValueC = a3;
    movPosX = a4;
    movHeight = a7;
    movPlayActive = 1;
    movPosY = a5;
    movEndFrame = 0xFFFF;
    movPreparePlayValueD[0] = a2;
    movPreparePlayFlagD = 0;
    movPreparePlayFlagC = 0;
    movPlayState = 0;
    movPrepareMode = 0;
    movAbortReq = 0;
    movPrepareCount = 0;
    movPlaying = 0;
    memset(sysFrameTexBuf, 0, 0x110000);
    movPreparePlayCountB = 7;
    movFrameIndex = 0;
    movPreparePlayPtrB = NULL;
    movMemWork = NULL;
    movSoundWork = NULL;
    movThreadArg = NULL;
    movIDBuf = NULL;
    movStreamWork = NULL;
    movAvcEsBuf = NULL;
    movRingbufferMem = NULL;
    movMpegMem = NULL;
    movAtracEsBuf = NULL;
    movThreadDisplayId = 0;
    movThreadReadId = 0;
    movThreadSoundId = 0;
}
#else
INCLUDE_ASM(movPreparePlay);
#endif

#ifdef NON_MATCHING
/* 1 of 8 words differ: 1 word: the lui for movAbortReq has no LO16 in retail (ours pairs lo +014). Reloc pairing, not code; check with prx check-prx or leave for the link tier */
void movClearAbortReq(void)
{
    movPreparePlayFlagC = 1;
    movAbortReq = 0;
    movPreparePlayFlagD = 0;
}
#else
INCLUDE_ASM(movClearAbortReq);
#endif

void movSetAbortReq(s32 a1)
{
    movAbortReq = a1;
}

s32 movGetPrepareCount(void)
{
    return movPrepareCount;
}

void movSetFrameCount(s32 a1)
{
    movEndFrame = a1;
}

INCLUDE_ASM(movCheckBeforeEnd);

#ifdef NON_MATCHING
/* 2 of 15 words differ: retest */
s32 movCheckBeforeEndSet(movDisplayFrameWork_t *a1, void **a2)
{
  s32 capacity;
  s32 count;
  capacity = a1->capacity;
  count = a1->threadDisplayCount;
  if (capacity - count > 0)
  {
    *a2 = a1->frames[a1->ptrIndex];
    return capacity - count;
  }
  return 0;
}
#else
INCLUDE_ASM(movCheckBeforeEndSet);
#endif

INCLUDE_ASM(movResetPlayState);

s32 movResetPlayStateSet(movQueueB_t *a1, void **a2)
{
  s32 capacity;
  s32 count;

  capacity = a1->capacity;
  count = a1->count;
  if ( capacity - count > 0 )
  {
    *a2 = a1->buffers[a1->nsMpegAudioDecodePtrIndex];
    return capacity - count;
  }
  *a2 = NULL;
  return capacity - count;
}

s32 movOpenFileCBProc(movOpenFileCBWork_t *a1)
{
    sceKernelSetEventFlag(*a1->eventFlag, 0xC00u);
    return 0;
}

s32 movOpenFileCBProcB(movOpenFileCBWorkB_t *a1)
{
  sceKernelSetEventFlag(*a1->eventFlag, 4u);
  return 0;
}

INCLUDE_ASM(movOpenFileCBProcC);

SceUID movOpenFileCB(const char *path, s32 a2, SceMode a3)
{
    SceUID ret;

    if (!movFromMemory) {
        do {
            if ((sceUmdGetDriveStat() & 0x20) == 0) {
                ret = sceUmdWaitDriveStatCB(0x20, 0);
                if (ret < 0) {
                    break;
                }
            }
            ret = sceKernelWaitSemaCB(movIoSema, 1, NULL);
            if (ret < 0) {
                break;
            }
            ret = fileOpen(path, a2, a3);
            sceKernelSignalSema(movIoSema, 1);
        } while (ret < 0);
    } else {
        movReadPos = 0;
        ret = 0;
    }
    return ret;
}

#ifdef NON_MATCHING
/* 6 of 56 words differ: 6 words are string literal symbols only (lit_SHost0 etc vs .rodata.str1.4); code identical */
s32 movOpenPath(SceUID *a1, u8 *a2, s32 a3)
{
    SceUID fd;

    if (movFromMemory) {
        return 1;
    }
    if (memcmp(a2, "host0:", 6) != 0 && memcmp(a2, "ms0:", 4) != 0) {
        if (memcmp(a2, "disc0:", 6) == 0) {
            *a1 = movOpenFileCB((const char *)a2, a3, 0);
            return 1;
        }
        return -1;
    }
    fd = fileOpenWait((const char *)a2, a3, 0);
    *a1 = fd;
    if (fd < 0) {
        return -1;
    }
    return 1;
}
#else
INCLUDE_ASM(movOpenPath);
#endif

#ifdef NON_MATCHING
/* 73 of 76 words differ: correct C, 73 off: target has an inner label func_08815130 (loop head) and 76 words vs our 82; disk-first and memory-first orders tried */
size_t movReadData(SceUID a1, void *a2, size_t a3)
{
    s32 n;
    s32 res;

    if (!movFromMemory) {
        while (1) {
            if ((sceUmdGetDriveStat() & 0x20) == 0) {
                res = sceUmdWaitDriveStat(32);
                if (res < 0) {
                    break;
                }
            }
            res = sceKernelWaitSema(movIoSema, 1, NULL);
            if (res < 0) {
                break;
            }
            n = sceIoRead(a1, a2, a3);
            sceKernelSignalSema(movIoSema, 1);
            if (n >= 0) {
                return n;
            }
        }
        return res;
    }
    n = a3;
    if (movFileDataSize < movReadPos + a3) {
        n = movFileDataSize - movReadPos;
    }
    memcpy(a2, movFileData, n);
    movReadPos += n;
    return n;
}
#else
INCLUDE_ASM(movReadData);
#endif

INCLUDE_ASM(movReadFile);
INCLUDE_ASM(movOpenFile);
INCLUDE_ASM(movOpenPathAny);
INCLUDE_ASM(movOpenPathAnyCalc);
INCLUDE_ASM(movReadStreamSet);

#ifdef NON_MATCHING
/* 76 of 84 words differ: loop layout: target enters at the drive check and the read/signal body sits first (loop rotated); movFromMemory path last (done). regs s0/s2 swapped */
size_t DvdUmdRetryReadCB(SceUID a1, void *a2, SceSize a3)
{
    SceInt64 res;
    s32 ret;
    s32 waitRet;
    size_t size;

    if (!movFromMemory) {
        while (1) {
            if ((sceUmdGetDriveStat() & 0x20) == 0) {
                ret = sceUmdWaitDriveStatCB(0x20, 0);
                if (ret < 0) {
                    break;
                }
            }
            ret = sceKernelWaitSemaCB(movIoSema, 1, NULL);
            if (ret < 0) {
                break;
            }
            ret = sceIoReadAsync(a1, a2, a3);
            if (ret >= 0) {
                waitRet = sceIoWaitAsyncCB(a1, &res);
                ret = (s32)res;
                if (waitRet) {
                    ret = waitRet;
                }
            }
            sceKernelSignalSema(movIoSema, 1);
            if (ret >= 0) {
                break;
            }
        }
        return ret;
    }
    size = a3;
    if (movFileDataSize < movReadPos + a3) {
        size = movFileDataSize - movReadPos;
    }
    memcpy(a2, movFileData, size);
    movReadPos += size;
    return size;
}
#else
INCLUDE_ASM(DvdUmdRetryReadCB);
#endif

INCLUDE_ASM(movReadStream);
INCLUDE_ASM(movReadStreamProc);

SceUInt movQueryStreamProc(movQueryStreamWorkB_t *a1)
{
    SceUID *eventFlag;
    SceKernelEventFlagInfo v3;

    eventFlag = (SceUID *)a1->eventFlag;
    v3.size = 52;
    sceKernelReferEventFlagStatus(*eventFlag, &v3);
    return (v3.currentPattern >> 3) & 1;
}

SceUInt movQueryStreamProcB(movQueryStreamWorkC_t *a1)
{
    SceUID *eventFlag;
    SceKernelEventFlagInfo v3;

    eventFlag = (SceUID *)a1->eventFlag;
    v3.size = 52;
    sceKernelReferEventFlagStatus(*eventFlag, &v3);
    return (v3.currentPattern >> 2) & 1;
}

INCLUDE_ASM(movQueryStreamProcC);
INCLUDE_ASM(movQueryStreamProcD);
INCLUDE_ASM(movQueryStreamProcE);

s32 movQueryStream(SceMpeg *a1, movReadStreamWork_t *a2, SceInt32 *a3, SceInt32 *a4)
{
    u32 buf[512];

    if (movFromMemory) {
        movReadPos = 0;
    } else if (sceIoLseek(a2->fd, 0, 0) < 0) {
        return -1;
    }
    if ((s32)movReadStream(a2, buf, 0x800) < 2048) {
        return -1;
    }
    if (sceMpegQueryStreamOffset(a1, buf, a4)) {
        return -1;
    }
    if (sceMpegQueryStreamSize(buf, a3)) {
        return -1;
    }
    if (movFromMemory) {
        movReadPos = 0;
    } else if (sceIoLseek(a2->fd, 0, 0) < 0) {
        return -1;
    }
    return 0;
}

INCLUDE_ASM(movInitIo);
INCLUDE_ASM(movThreadRead);
INCLUDE_ASM(movCheckRingbufferFull);

#ifdef NON_MATCHING
/* 52 of 109 words differ: frame 0x30 vs ours 0x20 (16 unused local bytes; both range arrays at sp+0), so every sp offset differs; code matches to +0x9c, size 108 vs 109. Tried shared range, per-branch range[4] */
s32 movDisplayFrame(movDisplayFrameWork_t *a1)
{
    if (a1->syncMode == 1 || a1->syncMode == 255) {
        s32 range[4];

        range[0] = 0;
        range[1] = 0;
        range[2] = movWidth;
        range[3] = movHeight;
        if (!sceMpegAvcCsc(&movMpeg, a1->frames[a1->threadDisplayPtrIndex], range, 512, sysFrameTexBuf + movFrameIndex * 0x88000)) {
            movFrameIndex ^= 1;
        }
        a1->threadDisplayPtrIndex = (a1->threadDisplayPtrIndex + 1) % a1->capacity;
        sceKernelWaitEventFlag(a1->eventFlag->wait, 1, 0x21, NULL, NULL);
    } else {
        s32 range[4];

        range[0] = 0;
        range[1] = 0;
        range[2] = movWidth;
        range[3] = movHeight;
        if (!sceMpegAvcCsc(&movMpeg, a1->frames[a1->threadDisplayPtrIndex], range, 512, sysFrameTexBuf + movFrameIndex * 0x88000)) {
            movFrameIndex ^= 1;
        }
        a1->threadDisplayPtrIndex = (a1->threadDisplayPtrIndex + 1) % a1->capacity;
    }
    return 0;
}
#else
INCLUDE_ASM(movDisplayFrame);
#endif

INCLUDE_ASM(movThreadDisplay);
INCLUDE_ASM(_nsMpegAudioDecode);

#ifdef NON_MATCHING
/* 5 of 141 words differ: 5 off: mfhi/addu order before WriteBlocking and xori index reg v1 vs v0. Needed: goto loop (no loop.c hoisting), duplicated exit after the rest-sample wait, volume split (819200*cfg; /100) to stop the fold to *8192. Tried /100 in args */
s32 movThreadSound(SceSize args, movThreadArgs_t **argp)
{
    movQueueB_t *sound = (*argp)->sound;
    SceKernelEventFlagInfo info;
    s32 volume;

    sceKernelWaitEventFlag(sound->eventFlag->control, 2, 0, NULL, NULL);
next:
    if (!movTermFlag) {
        info.size = sizeof(info);
        sceKernelReferEventFlagStatus(sound->eventFlag->control, &info);
        if ((info.currentPattern & 8) && sound->count == 0) {
            while (sceWaveAudioGetRestSample(0)) {
                sceKernelDelayThread(1000);
            }
            sceKernelSetEventFlag(sound->eventFlag->control, 0x20);
            sceKernelExitThread(0);
            return 0;
        } else {
            if (sound->count > 0) {
                memcpy(movPcmBufs[movThreadSoundIndex], sound->buffers[sound->index], sound->bufferSize);
                sound->index = (sound->index + 1) % sound->capacity;
                volume = 819200 * sysGetConfig(2);
                sceWaveAudioWriteBlocking(0, volume / 100, volume / 100, movPcmBufs[movThreadSoundIndex]);
                movThreadSoundIndex ^= 1;
                sceKernelWaitSema(sound->semaid, 1, NULL);
                sound->count--;
                sceKernelSignalSema(sound->semaid, 1);
                movSoundFrameCount++;
            } else {
                movThreadSoundCountB++;
                sceKernelDelayThread(1000);
            }
            goto next;
        }
    }
    sceKernelSetEventFlag(sound->eventFlag->control, 0x20);
    sceKernelExitThread(0);
    return 0;
}
#else
INCLUDE_ASM(movThreadSound);
#endif

INCLUDE_ASM(movSoundWriteQueued);

#ifdef NON_MATCHING
/* 80 of 115 words differ: 76 off; single-exit ret shape and early-return shape both tried (same asm); proto fix a2 is {stream, au} pair; movFramePtsStep read as s32 cast (gap) */
SceInt32 movDecodeVideo(SceMpeg *a1, movStreamPair_t *a2, movThreadArgs_t *a3)
{
    SceInt32 ret;
    movDisplayFrameWork_t *display;
    s32 pts;
    s32 count;
    s32 size;
    s32 tail;
    s32 init;
    SceInt32 unk[3];

    ret = 1;
    if (a3->display->capacity != a3->display->threadDisplayCount) {
        ret = sceMpegGetAvcAu(a1, a2->avc, a2->avcAu, unk);
        if (!ret) {
            movVideoBuf[0] = 0;
            if (a3->display->capacity - a3->display->threadDisplayCount > 0) {
                movVideoBuf[0] = (s32)a3->display->frames[a3->display->ptrIndex];
            }
            ret = sceMpegAvcDecodeYCbCr((u32)a1, a2->avcAu, movVideoBuf, &init);
            if (!ret) {
                pts = a2->avcAu->iPts;
                if (pts == -1) {
                    pts = a3->last + *(s32 *)movFramePtsStep;
                }
                a3->last = pts;
                a3->pts[a3->head] = pts;
                size = a3->size;
                count = a3->count;
                a3->count = count + 1;
                a3->head = (a3->head + 1) % size;
                if (init == 1) {
                    tail = a3->tail;
                    display = a3->display;
                    a3->count = count;
                    a3->tail = (tail + 1) % size;
                    display->framePts[display->ptrIndex] = a3->pts[tail];
                    sceKernelWaitSema(display->semaid, 1, NULL);
                    display->threadDisplayCount++;
                    display->ptrIndex = (display->ptrIndex + 1) % display->capacity;
                    sceKernelSignalSema(display->semaid, 1);
                }
                ret = 0;
            }
        }
    }
    return ret;
}
#else
INCLUDE_ASM(movDecodeVideo);
#endif

INCLUDE_ASM(movStopDecodeVideo);
INCLUDE_ASM(movReadRingbuffer);
INCLUDE_ASM(movTermThreads);
INCLUDE_ASM(movActivateUmd);

s32 movTermIo(void)
{
  SceUID v0;
  if (movIoSema >= 0)
  {
    sceUmdCancelWaitDriveStat();
    sceKernelWaitSema(movIoSema, 1, NULL);
    v0 = movIoSema;
    movIoSema = -1;
    sceKernelDeleteSema(v0);
  }
  return 0;
}

#ifdef NON_MATCHING
/* 76 of 74 words differ: correct C; retail layout differs (shared exit blocks, ext then beql on ==1 with s3=1); 76 words off */
s32 movCheckPlayEnd(movThreadArgs_t *a1, movThreadReadWork_t *a2, movEventFlags_t *a3)
{
    SceKernelEventFlagInfo info;

    if (movPreparePlayValueD[0] == 1) {
        if (a1->display->capacity != a1->display->threadDisplayCount) {
            goto refer;
        }
        if (a1->sound->capacity != a1->sound->count) {
            goto refer;
        }
    } else {
        if (a1->display->capacity != a1->display->threadDisplayCount) {
            goto refer;
        }
    }
    info.size = 52;
    sceKernelReferEventFlagStatus(a2->eventFlag->control, &info);
    info.size = 52;
    sceKernelReferEventFlagStatus(a2->eventFlag->control, &info);
    if (((info.currentPattern >> 2) & 1) == 1) {
        sceKernelSetEventFlag(a3->control, 1);
        return 0;
    }
    if (!sceMpegRingbufferAvailableSize(a2->ringbuffer)) {
        sceKernelSetEventFlag(a3->control, 1);
        return 0;
    }
refer:
    info.size = 52;
    sceKernelReferEventFlagStatus(a3->control, &info);
    if (info.currentPattern & 8) {
        sceKernelSetEventFlag(a3->control, 1);
        return 0;
    }
    return -1;
}
#else
INCLUDE_ASM(movCheckPlayEnd);
#endif

#ifdef NON_MATCHING
/* 272 of 289 words differ: correct C restructured from goto form; 272 off (frame/reg shift); proto fix a3/a5 types (casts in draft) */
s32 movPlayLoop(SceMpeg *a1, SceMpegRingbuffer *a2, movStreamPair_t *a3, movThreadReadWork_t *a4, movThreadArgs_t *a5, movEventFlags_t *a6)
{
    SceKernelEventFlagInfo info;
    s32 mode;
    SceInt32 ret;
    SceInt32 audio;

    mode = movPrepareMode;
    if (mode < 2) {
        if (mode == 0) {
            movPlayLoopFlagB = 1;
            movPlayEndResult[0] = -1;
            movPrepareMode = 1;
        }
        if (movFromMemory) {
            while (1) {
                info.size = 52;
                sceKernelReferEventFlagStatus(a4->eventFlag->control, &info);
                info.size = 52;
                sceKernelReferEventFlagStatus(a4->eventFlag->control, &info);
                if (((info.currentPattern >> 2) & 1) == 1 || !sceMpegRingbufferAvailableSize(a4->ringbuffer)) {
                    break;
                }
                sceKernelWaitEventFlag(a6->wait, 2, 0x21, NULL, NULL);
            }
        } else {
            info.size = 52;
            sceKernelReferEventFlagStatus(a4->eventFlag->control, &info);
            info.size = 52;
            sceKernelReferEventFlagStatus(a4->eventFlag->control, &info);
            if (((info.currentPattern >> 2) & 1) != 1 && sceMpegRingbufferAvailableSize(a4->ringbuffer)) {
                info.size = 52;
                sceKernelReferEventFlagStatus(a6->control, &info);
                if (info.currentPattern & 0x800) {
                    sceKernelSetEventFlag(a6->control, 0xFF);
                    return 0;
                }
                sceKernelWaitEventFlag(a6->wait, 2, 0x21, NULL, NULL);
                sceKernelDelayThreadCB(1000);
                return 1;
            }
        }
        movPrepareMode = 2;
    } else if (movPreparePlayFlagC && movPrepareCount > 100) {
        movPreparePlayFlagD = 1;
    }
    if (movPrepareMode == 2) {
        if (movAbortReq) {
            return 1;
        }
        movPrepareCount++;
        if (movPlayEndResult[0]) {
            movPlayEndResult[0] = movCheckPlayEnd(a5, a4, a6);
        } else if (movPreparePlayFlagD) {
            sceMpegAvcDecodeFlush((u32)a1);
            sceKernelSetEventFlag(a6->control, 0xFF);
            return 0;
        }
        info.size = 52;
        sceKernelReferEventFlagStatus(a4->eventFlag->control, &info);
        if (((info.currentPattern >> 2) & 1) == 1
            && sceMpegRingbufferAvailableSize(a2) == movRingbufferBlockCount * movRingbufferBlockPackets) {
            movPrepareMode = 3;
        } else {
            info.size = 52;
            sceKernelReferEventFlagStatus(a6->control, &info);
            if (info.currentPattern & 0x800) {
                sceKernelSetEventFlag(a6->control, 0xFF);
                return 0;
            }
            if (movPreparePlayValueD[0] == 1) {
                audio = _nsMpegAudioDecode(a1, a3, a5, movPlayLoopFlagB);
                if (audio >= 0) {
                    movPlayLoopFlagB = 0;
                } else if (audio != -2141093887) {
                    sceKernelSetEventFlag(a6->control, 0xFF);
                    return 0;
                }
            }
            ret = movDecodeVideo(a1, a3, a5);
            if (ret != -2141093887 && ret < 0) {
                sceKernelSetEventFlag(a6->control, 0xFF);
                return 0;
            }
            sceKernelWaitEventFlag(a6->wait, 2, 0x21, NULL, NULL);
            movPlayActive = 0;
            sceKernelCheckCallback();
        }
    }
    if (movPrepareMode == 3) {
        sceKernelSetEventFlag(a6->control, 8);
        while (1) {
            ret = movStopDecodeVideo(a1, a5);
            if (ret < 0) {
                sceKernelSetEventFlag(a6->control, 0xFF);
                return 0;
            }
            sceKernelWaitEventFlag(a6->wait, 2, 0x21, NULL, NULL);
            if (!ret) {
                sceKernelSetEventFlag(a6->control, 0xFF);
                movPrepareMode = 0;
                return 0;
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM(movPlayLoop);
#endif

INCLUDE_ASM(movPlay);
INCLUDE_ASM(movPlayIndex);
INCLUDE_ASM(movPlayName);
INCLUDE_ASM(movPlayDiscFileSprite);
INCLUDE_ASM(movPlayDiscFile);
INCLUDE_ASM(movPlayFromMemory);
INCLUDE_ASM(saveUtilitySaveUpdateProc);
INCLUDE_ASM(saveUtilitySaveUpdate);
INCLUDE_ASM(saveUtilityLoadUpdate);
INCLUDE_ASM(saveUtilityDeleteUpdate);
INCLUDE_ASM(saveGetMsFreeSize);
INCLUDE_ASM(saveRequestMsgDialog);
INCLUDE_ASM(saveRequestConfirmDialog);

#ifdef NON_MATCHING
/* 32 of 29 words differ: retest */
s32 saveProcWaitAutoLoad(void)
{
    if (saveUtilitySavedataWork.saveProcB.get(&saveUtilitySavedataWork.saveProcB, 0))
        return 0;
    saveStatus = 26;
    ((void (*)(saveProc_t *, s32, s32 (*)()))saveUtilitySavedataWork.saveProc.clear)(
        &saveUtilitySavedataWork.saveProc, 1, saveProcEndSub);
    return 1;
}
#else
INCLUDE_ASM(saveProcWaitAutoLoad);
#endif

INCLUDE_ASM(saveProcWaitOk);
INCLUDE_ASM(saveProcWaitSave);
INCLUDE_ASM(saveProcWaitError);

s32 saveProcEndMain(void)
{
    return 0;
}

s32 saveProcEndSub(void)
{
    return 0;
}

INCLUDE_ASM(saveProcInit);
INCLUDE_ASM(saveProcExec);

void saveProcSet(saveProc_t *proc, s32 idx, saveProcFunc fn)
{
    proc->slot[idx] = fn;
}

saveProcFunc saveProcGet(saveProc_t *proc, s32 idx)
{
    return proc->slot[idx];
}

void saveProcClear(saveProc_t *proc, s32 idx)
{
    proc->slot[idx] = NULL;
}

void saveProcSetMain(saveProc_t *proc, saveProcFunc fn)
{
    proc->slot[0] = fn;
}

INCLUDE_ASM(saveGetDataBuf);

s32 saveCheckLoadOk(void)
{
    return saveUtilitySavedataWork.loadOk;
}

INCLUDE_ASM(saveStoreGame);

void saveStoreGameNop(void)
{
}

INCLUDE_ASM(saveRestoreSys);
INCLUDE_ASM(saveGetLoadResult);
INCLUDE_ASM(saveStoreSys);

void saveDrawText(const u16 *str, s32 x, s32 y)
{
    fontDrawStr((char *)str, x, y, 15, 16, 0, 0xFFFFFFFF, -1, 128);
}

INCLUDE_ASM(saveRequestConfirmDialogText);
INCLUDE_ASM(saveRestoreGame);

void saveRestoreGameNop(void)
{
}

INCLUDE_ASM(saveGetUtf8Char);

void saveSetAltTitle(s32 alt)
{
    saveAltTitle = alt;
}

INCLUDE_ASM(saveSetDetailText);

s32 saveCheckSavePending(void)
{
    return saveSavePending[0];
}

INCLUDE_ASM(saveCheckDir);

#ifdef NON_MATCHING
/* 345 of 346 words differ: full C; 512-byte msg copies written as memcpy (retail inlines word copy with align check, likely struct assign of 512 byte type); params cast needs gap msgDialogParams */
void saveMsgDialogUpdate(s32 draw)
{
    s32 status;

    if (!saveMsgDialogActive) {
        return;
    }
    if (draw) {
        sceGuSync(0, 0);
    }
    if (saveMsgDialogState == 2) {
        status = sceUtilityMsgDialogGetStatus();
        if (status == 2) {
            sceUtilityMsgDialogUpdate(1);
        } else if (status == 3) {
            sceUtilityMsgDialogShutdownStart();
            saveMsgDialogState++;
        }
    } else if (saveMsgDialogState == 3) {
        if (!sceUtilityMsgDialogGetStatus()) {
            saveMsgDialogDone = 1;
            saveMsgDialogState = 0;
            saveMsgDialogActive = 0;
        }
    } else if (saveMsgDialogState == 1) {
        if (sceUtilityMsgDialogGetStatus() == 2) {
            saveMsgDialogState++;
        }
    } else {
        memset(&saveUtilitySavedataWork.msgDialog, 0, 0x2C4);
        saveUtilitySavedataWork.msgDialog.base.size = 708;
        saveUtilitySavedataWork.msgDialog.base.graphicsThread = 17;
        saveUtilitySavedataWork.msgDialog.base.accessThread = 19;
        saveUtilitySavedataWork.msgDialog.base.fontThread = 18;
        saveUtilitySavedataWork.msgDialog.base.soundThread = 16;
        saveUtilitySavedataWork.msgDialog.base.language = 0;
        saveUtilitySavedataWork.msgDialog.base.buttonSwap = 0;
        switch (saveMsgDialogCode) {
        case -2146368637:
            sprintf((char *)saveUtilitySavedataWork.src, saveMesSaveNoSpace, 256);
            memcpy(saveUtilitySavedataWork.msgDialog.message, saveUtilitySavedataWork.src, 512);
            saveUtilitySavedataWork.msgDialog.mode = PSP_UTILITY_MSGDIALOG_MODE_TEXT;
            break;
        case -2146363134:
            sprintf((char *)saveUtilitySavedataWork.src, saveMesInstallNoSpace,
                    &saveUtilitySavedataWork.installStartInstallValueUnused[1176]);
            memcpy(saveUtilitySavedataWork.msgDialog.message, saveUtilitySavedataWork.src, 512);
            saveUtilitySavedataWork.msgDialog.mode = PSP_UTILITY_MSGDIALOG_MODE_TEXT;
            break;
        case 65280:
            memcpy(saveUtilitySavedataWork.msgDialog.message, saveMesParentalLock, 512);
            saveUtilitySavedataWork.msgDialog.mode = PSP_UTILITY_MSGDIALOG_MODE_TEXT;
            break;
        case 65281:
            memcpy(saveUtilitySavedataWork.msgDialog.message, saveMesInstallLoadFailed, 512);
            saveUtilitySavedataWork.msgDialog.mode = PSP_UTILITY_MSGDIALOG_MODE_TEXT;
            break;
        case 2:
            memcpy(saveUtilitySavedataWork.msgDialog.message, saveMesSaveSleepFailed, 512);
            saveUtilitySavedataWork.msgDialog.mode = PSP_UTILITY_MSGDIALOG_MODE_TEXT;
            break;
        default:
            saveUtilitySavedataWork.msgDialog.errorValue = saveMsgDialogCode;
            saveUtilitySavedataWork.msgDialog.mode = PSP_UTILITY_MSGDIALOG_MODE_ERROR;
            break;
        }
        saveUtilitySavedataWork.msgDialog.options = 0;
        if (!sceUtilityMsgDialogInitStart(&saveUtilitySavedataWork.msgDialog)) {
            saveMsgDialogState++;
        }
    }
}
#else
INCLUDE_ASM(saveMsgDialogUpdate);
#endif

INCLUDE_ASM(saveInstallMsgUpdate);

s32 saveCheckInstallStarted(void)
{
    return saveInstallStarted;
}

s32 saveGetUtilityState(void)
{
    return saveUtilityState;
}

s32 cpkCheckReopenPackThunk(void)
{
    return cpkCheckReopenPack();
}

void *saveGetInstallParam(void)
{
    return &saveInstallParam;
}

INCLUDE_ASM(saveConvStrToUtf8);
INCLUDE_ASM(saveConvMsgLineToUtf8);
INCLUDE_ASM(saveConvMsgToUtf8);
INCLUDE_ASM(saveConvStrToUtf8Mapped);
INCLUDE_ASM(saveConvMsgToUtf8Mapped);
INCLUDE_ASM(saveConvNumToUtf8);
INCLUDE_ASM(saveProcMsError);
INCLUDE_ASM(saveGetInstallCancel);
INCLUDE_ASM(saveClearInstallCancel);
INCLUDE_ASM(saveProcInitAll);
INCLUDE_ASM(saveConvUtf8ToCode);
INCLUDE_ASM(saveSetQuestDetail);
INCLUDE_ASM(saveProcAutoLoadNoSpace);
INCLUDE_ASM(saveProcListLoadFail);
INCLUDE_ASM(saveProcListLoadBroken);
INCLUDE_ASM(saveProcListSaveFail);
INCLUDE_ASM(saveProcAutoSaveError);
INCLUDE_ASM(saveProcExecAll);
INCLUDE_ASM(saveInit);
INCLUDE_ASM(saveConvUtf8ToStr);
INCLUDE_ASM(saveUpdate);
INCLUDE_ASM(saveGetDataSize);
INCLUDE_ASM(saveProcAutoLoad);
INCLUDE_ASM(saveProcListLoad);
INCLUDE_ASM(saveProcListSave);
INCLUDE_ASM(saveProcAutoSave);
INCLUDE_ASM(saveProcSizes);
INCLUDE_ASM(saveApplyLoadData);
INCLUDE_ASM(saveProcDeleteListSave);
INCLUDE_ASM(saveProcAutoDelete);
INCLUDE_ASM(saveProcListDelete);
INCLUDE_ASM(saveProcDeleteAutoSave);
INCLUDE_ASM(saveInitParam);

s32 saveStartAutoDelete(void)
{
  saveInitParam(SCE_UTILITY_SAVEDATA_AUTODELETE, NULL, 0);
  sceUtilitySavedataInitStart((SceUtilitySavedataParam *)&saveUtilitySavedataWork.params);
  return 0;
}

s32 saveStartListDelete(void)
{
  saveInitParam(PSP_UTILITY_SAVEDATA_LISTDELETE, NULL, 0);
  sceUtilitySavedataInitStart((SceUtilitySavedataParam *)&saveUtilitySavedataWork.params);
  return 0;
}

s32 saveStartDelete(void)
{
    saveInitParam(PSP_UTILITY_SAVEDATA_LISTALLDELETE, 0, 0);
    sceUtilitySavedataInitStart((SceUtilitySavedataParam *)&saveUtilitySavedataWork.params);
    return 0;
}

INCLUDE_ASM(saveStartAutoLoad);

s32 saveStartListLoad(void *buf, SceSize size)
{
    saveInitParam(PSP_UTILITY_SAVEDATA_LISTLOAD, buf, size);
    sceUtilitySavedataInitStart((SceUtilitySavedataParam *)&saveUtilitySavedataWork.params);
    return 0;
}

s32 saveStartSizes(void *buf, SceSize size)
{
    saveInitParam(SCE_UTILITY_SAVEDATA_SIZES, buf, size);
    sceUtilitySavedataInitStart((SceUtilitySavedataParam *)&saveUtilitySavedataWork.params);
    return 0;
}

s32 saveStartAutoSave(void *buf, SceSize size)
{
    saveInitParam(PSP_UTILITY_SAVEDATA_AUTOSAVE, buf, size);
    sceUtilitySavedataInitStart((SceUtilitySavedataParam *)&saveUtilitySavedataWork.params);
    return 0;
}

s32 saveStartListSave(void *buf, SceSize size)
{
    saveInitParam(PSP_UTILITY_SAVEDATA_LISTSAVE, buf, size);
    sceUtilitySavedataInitStart((SceUtilitySavedataParam *)&saveUtilitySavedataWork.params);
    return 0;
}

INCLUDE_ASM(saveInitSizes);
INCLUDE_ASM(saveInitAutoDelete);
INCLUDE_ASM(saveInitListLoad);
INCLUDE_ASM(saveLoadMain);
INCLUDE_ASM(saveProcListLoadRetry);
INCLUDE_ASM(saveAutoDeleteMain);
INCLUDE_ASM(saveDeleteSuspendWait);

#ifdef NON_MATCHING
/* 12 of 21 words differ: retest */
void saveInitListDelete(void)
{
    saveInitParam(PSP_UTILITY_SAVEDATA_LISTDELETE, NULL, 0);
    sceUtilitySavedataInitStart((SceUtilitySavedataParam *)&saveUtilitySavedataWork.params);
    saveUtilitySavedataWork.saveProcB.setMain(&saveUtilitySavedataWork.saveProcB, saveProcListDelete);
    saveStatus = 26;
}
#else
INCLUDE_ASM(saveInitListDelete);
#endif

INCLUDE_ASM(saveInitAutoLoad);
INCLUDE_ASM(saveAutoLoadMain);
INCLUDE_ASM(saveProcLoadErrorRetry);

s32 saveProcAutoLoadBroken(void)
{
    return saveProcLoadErrorRetry();
}

#ifdef NON_MATCHING
/* 62 of 61 words differ: 62 words: retail addresses saveUtilitySavedataWork+0x928/0x99C/0x9B4 each via own lui/offset (no shared base), ours keeps base in s0; saveProc.clear called with 4 args in retail (set used with extra a3=&saveProcB) */
s32 saveProcAutoLoadNoData(void)
{
    u32 freeSpace[4];

    if (saveUtilitySavedataWork.autoFlag) {
        return saveProcLoadErrorRetry();
    }
    if (sceIoDevctl("fatms0:", 0x2425823, NULL, 0, freeSpace, 4) < 0 || freeSpace[0] == 1) {
        saveUtilitySavedataWork.saveProc.set(&saveUtilitySavedataWork.saveProc, 0, saveProcEndMain);
        saveUtilitySavedataWork.saveProc.set(&saveUtilitySavedataWork.saveProc, 1, saveProcEndSub);
        return 1;
    }
    saveStatus = 2;
    saveUtilitySavedataWork.saveProcB.setMain(&saveUtilitySavedataWork.saveProcB, saveProcAutoLoadRetry);
    return 0;
}
#else
INCLUDE_ASM(saveProcAutoLoadNoData);
#endif

INCLUDE_ASM(saveProcAutoLoadRetry);
INCLUDE_ASM(saveProcDeleteAutoLoad);
INCLUDE_ASM(saveInitListSave);
INCLUDE_ASM(saveSaveMain);
INCLUDE_ASM(saveProcListSaveRetry);
INCLUDE_ASM(saveProcConfirmListSave);
INCLUDE_ASM(saveInitAutoSave);
INCLUDE_ASM(saveAutoSaveWait);

s32 saveAutoSave(saveKind_t kind)
{
    return saveAutoSaveWait(kind, 0);
}

INCLUDE_ASM(saveProcAutoSaveRetry);
INCLUDE_ASM(saveProcConfirmAutoSave);
INCLUDE_ASM(saveProcConfirmDeleteAutoSave);
INCLUDE_ASM(saveInitDeleteListSave);
INCLUDE_ASM(saveInitDeleteAutoLoad);

#ifdef NON_MATCHING
/* 12 of 21 words differ: retest */
void saveInitDeleteAutoSave(void)
{
  saveInitParam(PSP_UTILITY_SAVEDATA_LISTALLDELETE, NULL, 0);
  sceUtilitySavedataInitStart(&saveUtilitySavedataWork.params);
  saveUtilitySavedataWork.saveProcB.setMain(&saveUtilitySavedataWork.saveProcB, saveProcDeleteAutoSave);
  saveStatus = 26;
}
#else
INCLUDE_ASM(saveInitDeleteAutoSave);
#endif

INCLUDE_ASM(saveProcConfirmDeleteListSave);
INCLUDE_ASM(saveDeleteMain);
INCLUDE_ASM(saveSetGameDetail);
INCLUDE_ASM(saveSetDefaultDetail);

#ifdef NON_MATCHING
/* 239 of 239 words differ: retest */
void saveConfirmDialogUpdate(s32 draw)
{
    s32 status;
    s32 i;
    size_t n;
    u16 *text;
    u16 c;
    char *utf8;

    if (!saveConfirmActive) {
        return;
    }
    if (draw) {
        sceGuSync(0, 0);
    }
    if (saveConfirmState[0] == 2) {
        status = sceUtilityMsgDialogGetStatus();
        if (status == 2) {
            sceUtilityMsgDialogUpdate(1);
        } else if (status == 3) {
            sceUtilityMsgDialogShutdownStart();
            saveConfirmState[0]++;
        }
    } else if (saveConfirmState[0] == 3) {
        if (!sceUtilityMsgDialogGetStatus()) {
            saveConfirmState[0] = 0;
            if (saveConfirmDialogParam.buttonPressed == 1) {
                saveConfirmResult = 1;
                saveConfirmActive = 0;
            } else if (saveConfirmDialogParam.buttonPressed) {
                saveConfirmResult = 2;
                saveConfirmActive = 0;
            } else {
                sceKernelDelayThreadCB(200000);
                saveConfirmState[0] = 0;
            }
        }
    } else if (saveConfirmState[0] == 1) {
        if (sceUtilityMsgDialogGetStatus() == 2) {
            saveConfirmState[0]++;
        }
    } else {
        saveConfirmResult = 0;
        memset(&saveConfirmDialogParam, 0, 0x2C4);
        saveConfirmDialogParam.base.size = 708;
        saveConfirmDialogParam.base.graphicsThread = 17;
        saveConfirmDialogParam.base.accessThread = 19;
        saveConfirmDialogParam.base.fontThread = 18;
        saveConfirmDialogParam.base.soundThread = 16;
        saveConfirmDialogParam.mode = PSP_UTILITY_MSGDIALOG_MODE_TEXT;
        saveConfirmDialogParam.base.buttonSwap = 0;
        if (saveConfirmText) {
            n = strlen(saveConfirmText);
            memcpy(saveConfirmDialogParam.message, saveConfirmText, n);
        } else {
            text = saveConfirmDialogTable[saveConfirmMsgId];
            c = *text;
            n = 0;
            i = 0;
            if (c != 0xFFFF) {
            next:
                if (c == 1191 || c == 64488) {
                    saveUtilitySavedataWork.src[n] = 0xE9;
                    saveUtilitySavedataWork.src[n + 1] = 0x96;
                    saveUtilitySavedataWork.src[n + 2] = 0x92;
                    n += 3;
                } else if (c == 8482) {
                    saveUtilitySavedataWork.src[n] = 0xE2;
                    saveUtilitySavedataWork.src[n + 1] = 0x84;
                    saveUtilitySavedataWork.src[n + 2] = 0xA2;
                    n += 3;
                } else {
                    utf8 = saveUtf8Table;
                    if (c != 0x8140) {
                        utf8 = &saveUtf8Table[3 * c];
                    }
                    saveUtilitySavedataWork.src[n] = utf8[0];
                    saveUtilitySavedataWork.src[n + 1] = utf8[1];
                    if (utf8[2]) {
                        saveUtilitySavedataWork.src[n + 2] = utf8[2];
                        n += 3;
                    } else {
                        n += 2;
                    }
                }
                if (++i != 20) {
                    c = *++text;
                    if (c != 0xFFFF) {
                        goto next;
                    }
                }
            }
            saveUtilitySavedataWork.src[n] = 0;
            memcpy(saveConfirmDialogParam.message, saveUtilitySavedataWork.src, n);
        }
        saveConfirmDialogParam.options = 273;
        if (!sceUtilityMsgDialogInitStart(&saveConfirmDialogParam)) {
            saveConfirmState[0]++;
        }
    }
}
#else
INCLUDE_ASM(saveConfirmDialogUpdate);
#endif

INCLUDE_ASM(saveStartInstall);
INCLUDE_ASM(saveInstallUpdate);
