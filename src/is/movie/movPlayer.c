#include "common.h"
#include "battle/btlAct.h"
#include "battle/btlActEffect.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "contact/comCmd.h"
#include "debug/dbgMenu.h"
#include "effect/efcBufu.h"
#include "effect/efcGry.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcPegasusStrike.h"
#include "effect/efcRagnarok.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSummonGuards.h"
#include "facility/fclPersona.h"
#include "field/fldGroup.h"
#include "field/fldMain.h"
#include "field/fldQuest.h"
#include "lib/libc/libc.h"
#include "lib/sceDisplay/sceDisplay.h"
#include "lib/sceGu/sceGuSetCallback2.h"
#include "lib/sceGzip/sceGzip.h"
#include "lib/sceWave/sceWave.h"
#include "menu/menuCommon.h"
#include "menu/mmpAnalyzeMember.h"
#include "movie/movPlayer.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "section/sceStub_text.h"
#include "sound/sndControl.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"

static inline void saveAutoSaveFailed(u8 kind)
{
    saveProc_t *proc;
    s32 failure;
    if (kind == 6) {
        proc = &saveUtilitySavedataWork.saveProcB;
        saveStatus = 18;
        saveErrorState = 0;
        proc->setMain(proc, saveProcConfirmDeleteAutoSave);
        return;
    }
    if (kind == 7) {
        proc = &saveUtilitySavedataWork.saveProcB;
        saveStatus = 25;
        saveErrorState = 0;
        proc->setMain(proc, saveProcAutoSaveError);
        return;
    }
    failure = 20;
    proc = &saveUtilitySavedataWork.saveProcB;
    saveStatus = failure;
    saveErrorState = 0;
    proc->setMain(proc, saveProcAutoSaveError);
}

static inline s32 saveUtf8CharSize(u8 lead)
{
    s32 size;

    if (lead == 0) {
        size = 0;
    } else if ((s8)lead >= 0) {
        size = 1;
    } else {
        s32 prefix = lead & 0xf0;
        if (prefix == 0xc0)
            size = 2;
        else if (prefix != 0xd0)
            size = 3;
        else
            size = 2;
    }
    return size;
}
static inline s32 savePackedUtf8(const u8 *row)
{
    return (row[0] << 16) | (row[1] << 8) | row[2];
}

static inline __attribute__((always_inline)) s32 saveInitSlotNames(void)
{
    s32 count = (u32)(saveKind - 3) < 3 ? 50 : 128;
    char (*slot)[20] = saveUtilitySavedataWork.saveNames;
    s32 i = 0;

    do {
        if (saveKind == 3) {
            sprintf(*slot, lit_SQM02d_08c142d8, i);
        } else if (saveKind == 4) {
            sprintf(*slot, lit_SQF02d_08c142e0, i);
        } else if (saveKind == 5) {
            sprintf(*slot, lit_SFD02d_08c142e8, i);
        } else {
            sprintf(*slot, lit_S04d_08c142f0, i);
        }
        ++slot;
    } while (count != ++i);
    return count;
}

static inline __attribute__((always_inline)) void saveLoadSnapshot(s32 kind)
{
    if ((u32)(kind - SAVE_KIND_QM) >= 3) {
        saveGameData.playTime = sysPlayTime;
        saveGameData.gameWork = sysGameWork;
        saveGameData.magic = SAVE_DATA_MAGIC;
    }
    if (saveKind == SAVE_KIND_GAME)
        saveGameDataPrev = saveGameData;
}
static inline __attribute__((always_inline)) void saveLoadInitProc(saveProc_t *proc)
{
    saveProcFunc *slot;

    proc->set = saveProcSet;
    proc->get = saveProcGet;
    proc->clear = saveProcClear;
    proc->setMain = saveProcSetMain;
    for (slot = proc->slot; slot != &proc->slot[2]; slot++)
        *slot = NULL;
}
static inline __attribute__((always_inline)) void saveLoadInitList(void)
{
    saveIcon0Buf = saveIcon0File;
    saveIcon0Size = saveIcon0FileSize;
    saveIcon1Buf = saveIcon1File;
    saveIcon1Size = saveIcon1FileSize;
    savePic1Buf = savePic1File;
    savePic1Size = savePic1FileSize[0];
    saveUtilitySavedataWork.loadOk = 0;
    saveLoadInitProc(&saveUtilitySavedataWork.saveProcC);
    saveLoadInitProc(&saveUtilitySavedataWork.saveProcB);
    saveLoadInitProc(&saveUtilitySavedataWork.saveProc);
    saveInitListLoad();
}
static inline __attribute__((always_inline)) void saveLoadRestoreGame(void)
{
    sysPlayTime = saveGameData.playTime;
    sysClockReset();
    sysGameWork = saveGameData.gameWork;
}
static inline __attribute__((always_inline)) u32 saveLoadMagic(saveKind_t kind)
{
    if ((u32)(kind - SAVE_KIND_QM) < 3)
        return saveGetMagic(kind);
    if (kind == SAVE_KIND_SYSI)
        return saveSysData.magic;
    return saveGameData.magic;
}
static inline __attribute__((always_inline)) void saveLoadRestoreBackup(void)
{
    if (saveKind == SAVE_KIND_GAME) {
        saveGameData = saveGameDataPrev;
    } else {
        void *data;
        size_t size;

        if ((u32)(saveKind - SAVE_KIND_QM) < 3)
            data = saveGetDataWork(saveKind);
        else if (saveKind == SAVE_KIND_SYSI)
            data = &saveSysData;
        else
            data = &saveGameData;
        if ((u32)(saveKind - SAVE_KIND_QF) < 2 ||
            (saveKind != SAVE_KIND_SYSI && (u32)(saveKind - SAVE_KIND_QM) < 3)) {
            size = saveGetBlockSize(saveKind);
        } else {
            size = saveKind == SAVE_KIND_SYSI ? sizeof(saveSysData) : sizeof(saveGameData);
        }
        memset(data, 0, size);
    }
    saveApplyLoadData();
    if ((u32)(saveKind - SAVE_KIND_QM) >= 3)
        saveLoadRestoreGame();
}

static inline __attribute__((always_inline)) s32 saveDetailPutGlyph(s32 pos, u16 glyph)
{
    const char *utf8;
    u8 first;
    u8 second;
    char third;
    s32 next;

    if (glyph == 0x8140)
        utf8 = saveUtf8Table;
    else
        utf8 = &saveUtf8Table[glyph * 3];
    first = utf8[0];
    second = utf8[1];
    third = utf8[2];
    saveUtilitySavedataWork.src[pos] = first;
    next = pos + 2;
    (&saveUtilitySavedataWork.src[1])[pos] = second;
    if (third != 0) {
        saveUtilitySavedataWork.src[next] = third;
        next = pos + 3;
    }
    return next;
}
static inline __attribute__((always_inline)) s32 saveDetailPutKanji(s32 pos)
{
    saveUtilitySavedataWork.src[pos] = 0xE9;
    (&saveUtilitySavedataWork.src[1])[pos] = 0x96;
    (&saveUtilitySavedataWork.src[2])[pos] = 0x92;
    return pos + 3;
}
static inline __attribute__((always_inline)) s32 saveDetailAppendName(char *dest, const u8 *name, s32 limit, const u8 *end)
{
    s32 len = 0;
    s32 i = 0;
    s32 glyph = (name[0] << 8) | name[1];

    if (glyph != 0xFFFF) {
        do {
            if (glyph == 0xFF03) {
                saveUtilitySavedataWork.src[len] = '\n';
                len++;
            } else if (glyph == 0x04A7 || glyph == 0xFBE8) {
                len = saveDetailPutKanji(len);
            } else {
                len = saveDetailPutGlyph(len, glyph);
            }
            if (end != NULL) {
                if (name + 2 == end) {
                    saveUtilitySavedataWork.src[len] = '\0';
                    memcpy(dest, saveUtilitySavedataWork.src, len);
                    return len;
                }
            } else if (++i == limit) {
                break;
            }
            glyph = (name[2] << 8) | name[3];
            name += 2;
        } while (glyph != 0xFFFF);
    }
    saveUtilitySavedataWork.src[len] = '\0';
    memcpy(dest, saveUtilitySavedataWork.src, len);
    return len;
}
static inline __attribute__((always_inline)) s32 saveDetailEncodeLabel(const u16 *label, const u16 *end)
{
    s32 len = 0;
    s32 glyph = *label++;

    if (glyph != 0xFFFF) {
        do {
            if (glyph == 0x04A7 || glyph == 0xFBE8) {
                len = saveDetailPutKanji(len);
            } else if (glyph == 0x2122) {
                saveUtilitySavedataWork.src[len] = 0xE2;
                (&saveUtilitySavedataWork.src[1])[len] = 0x84;
                (&saveUtilitySavedataWork.src[2])[len] = 0xA2;
                len += 3;
            } else {
                len = saveDetailPutGlyph(len, glyph);
            }
            if (label == end)
                break;
            glyph = *label++;
        } while (glyph != 0xFFFF);
    }
    saveUtilitySavedataWork.src[len] = '\0';
    return len;
}
static inline __attribute__((always_inline)) s32 saveDetailEncodeNumber(u32 value, s32 width, s32 padZeroes)
{
    const char *digits = sysSplitDigits(value) + width - 1;
    s32 len = 0;
    s32 i = 0;
    s32 started = padZeroes;

    do {
        u8 digit = *digits;
        if (started || digit != 0 || i == width - 1) {
            len = saveDetailPutGlyph(len, saveDigitTable[digit]);
            started = 1;
        }
        if (++i == width)
            break;
        digits--;
    } while (1);
    saveUtilitySavedataWork.src[len] = '\0';
    return len;
}

void movSetRingbufferBlocks(s32 a1, s32 a2)
{
    movRingbufferBlockCount = a1;
    movRingbufferBlockPackets = a2;
}

INCLUDE_ASM(movResetRingbufferBlocks);
INCLUDE_DATA(lit_F90000_08c1154c);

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
INCLUDE_DATA(lit_SDisplayLockSema_08c141b8);
INCLUDE_DATA(lit_SDisplayDelayFlag_08c141cc);

INCLUDE_ASM(movInitDisplay);
INCLUDE_ASM(movConvertFrame);

s32 movConvertFrameSetField20(movDisplayFrameWork_t *a1, s32 a2)
{
    a1->syncMode = a2;
    return 0;
}

s32 movPlayInit(movDisplayFrameWork_t *display)
{
    s32 i;

    sceKernelDeleteSema(display->semaid);
    sceKernelDeleteEventFlag(display->event);
    if (display->frames) {
        for (i = 0; i < display->capacity; i++) {
            if (display->frames[i]) {
                sysMemFree_1(display->frames[i]);
                display->frames[i] = NULL;
            }
        }
        sysMemFree_1(display->frames);
        display->frames = NULL;
    }
    if (display->framePts) {
        sysMemFree_1(display->framePts);
        display->framePts = NULL;
    }
    return 0;
}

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

INCLUDE_DATA(lit_SUMDSAMPLEIOSEMA_08c141e0);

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

s32 movSoundInit(movQueueB_t *sound, size_t bufferSize, s32 count, movEventFlags_t *eventFlag)
{
    s32 ret;
    void **allocated;
    s32 i;

    sound->eventFlag = eventFlag;
    sound->buffers = NULL;
    sound->bufferPts = NULL;
    sound->bufferSize = bufferSize;
    sound->capacity = count;
    movPcmBufs[1] = NULL;
    movPcmBufs[0] = NULL;
    ret = -1;
    if (sceWaveAudioSetSample(0, 2048) != 0) {
        goto cleanup;
    }
    sound->semaid = sceKernelCreateSema("sound_lockSema", 0, 1, 1, NULL);
    allocated = sysMemZalloc3(4 * count);
    sound->buffers = allocated;
    if (allocated == NULL) {
        goto cleanup;
    }
    for (i = 0; i < count; i++) {
        allocated[i] = NULL;
    }
    for (i = 0; i < count; i++) {
        sound->buffers[i] = sysMemAlign(0x40, bufferSize);
        if (!sound->buffers[i]) {
            goto cleanup;
        }
    }
    sound->bufferPts = sysMemZalloc3(4 * count);
    if (sound->bufferPts == NULL) {
        goto cleanup;
    }
    for (i = 0; i < 2; i++) {
        movPcmBufs[i] = sysMemZalloc3(bufferSize);
        if (!movPcmBufs[i]) {
            ret = 0;
            goto cleanup;
        }
    }
    movAudioPtsOffset = 4179;
    return 0;

cleanup:
    if (sound->buffers) {
        for (i = 0; i < sound->capacity; i++) {
            void **buffers = sound->buffers;
            if (buffers[i]) {
                sysMemFree_1(buffers[i]);
                buffers = sound->buffers;
                buffers[i] = NULL;
            }
        }
        sysMemFree_1(sound->buffers);
        sound->buffers = NULL;
    }
    if (sound->bufferPts) {
        sysMemFree_1(sound->bufferPts);
        sound->bufferPts = NULL;
    }
    for (i = 0; i < 2; i++) {
        if (movPcmBufs[i]) {
            sysMemFree_1(movPcmBufs[i]);
            movPcmBufs[i] = NULL;
        }
    }
    return ret;
}

INCLUDE_ASM(movResetSoundCount);

s32 movPlayInitB(movQueueB_t *sound)
{
    s32 i;

    sceKernelDeleteSema(sound->semaid);
    if (sound->buffers) {
        for (i = 0; i < sound->capacity; i++) {
            if (sound->buffers[i]) {
                sysMemFree_1(sound->buffers[i]);
                sound->buffers[i] = NULL;
            }
        }
        sysMemFree_1(sound->buffers);
        sound->buffers = NULL;
    }
    if (sound->bufferPts) {
        sysMemFree_1(sound->bufferPts);
        sound->bufferPts = NULL;
    }
    for (i = 0; i < 2; i++) {
        if (movPcmBufs[i]) {
            sysMemFree_1(movPcmBufs[i]);
            movPcmBufs[i] = NULL;
        }
    }
    return 0;
}

INCLUDE_ASM(movSoundInitSetField24);
INCLUDE_ASM(movSoundWrite);
INCLUDE_ASM(movSeekFileLoad);
INCLUDE_ASM(movSeekFile);

void movVblankCallback(s32 idx, void *cookie)
{
    movEventFlags_t *flags = cookie;

    sceKernelSetEventFlag(flags->wait, 3);
}

ALIGN_DATA_STR4();
INCLUDE_DATA(lit_SControlFlag_08c14204);
INCLUDE_DATA(lit_SWaitFlag_08c14210);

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

INCLUDE_DATA(movPlaying);
INCLUDE_DATA(D_08C1A479);
INCLUDE_DATA(movRingbufferBlockPackets);
INCLUDE_DATA(movRingbufferBlockCount);
INCLUDE_DATA(movPlayTimer);
INCLUDE_DATA(movIoSema);
INCLUDE_DATA(D_08C1A48C);
INCLUDE_DATA(cmpConfigMesNoMemoryStick);
INCLUDE_DATA(cmpConfigMesInstallDataBroken);

#ifdef NON_MATCHING
/* 5 aligned diffs: sentinel constant register and memset argument scheduling */
void movPreparePlay(s32 a1, s32 a2, u32 a3, s32 a4, s32 a5, u32 a6, u32 a7)
{
    sndStopStream(0);
    sndWaitStream(0);
    sndStopStream(1);
    sndWaitStream(1);
    sceKernelPowerTick(0);
    movPlayTimer = a1;
    movPreparePlayValueC = a3;
    movWidth = a6;
    movHeight = a7;
    movPosX = a4;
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

void movClearAbortReq(void)
{
    movPreparePlayFlagC = 1;
    movAbortReq = 0;
    movPreparePlayFlagD = 0;
}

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
  *a2 = NULL;
  return capacity - count;
}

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

INCLUDE_DATA(lit_SHost0_08c1421c);
INCLUDE_DATA(lit_SMs0_08c14224);
INCLUDE_DATA(lit_SDisc0_08c1422c);

s32 movOpenPath(SceUID *a1, u8 *a2, s32 a3)
{
    SceUID fd;

    if (movFromMemory) {
        return 1;
    }
    if (memcmp(a2, lit_SHost0_08c1421c, 6) != 0 && memcmp(a2, lit_SMs0_08c14224, 4) != 0) {
        if (memcmp(a2, lit_SDisc0_08c1422c, 6) == 0) {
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

#ifdef NON_MATCHING
/* 35 real diffs: saved-register order and conditional wait-result load */
size_t movReadStream(movReadStreamWork_t *work, void *dst, SceSize size)
{
    s32 ret;
    SceInt64 res;

    if (movFromMemory) {
        s32 pos = movReadPos;
        ret = size;
        if (movFileDataSize < (s32)(pos + size)) {
            ret = movFileDataSize - pos;
        }
        memcpy(dst, (char *)movFileData + pos, ret);
        movReadPos += ret;
    } else {
        SceUID fd;
        if (strcmp(work->device, lit_SDisc0_08c1422c) == 0) {
            return DvdUmdRetryReadCB(work->fd, dst, size);
        }
        fd = work->fd;
        ret = sceIoReadAsync(fd, dst, size);
        if (ret >= 0) {
            ret = sceIoWaitAsyncCB(fd, &res);
            if (ret == 0) {
                ret = res;
            }
        }
    }
    return ret;
}
#else
INCLUDE_ASM(movReadStream);
#endif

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

#ifdef NON_MATCHING
/* only data relocations differ (14 words): prefixes and the semaphore name are shared with asm; using named arrays changes the inlined strcpy schedule */
s32 movInitIo(movReadStreamWork_t *file, u8 *path)
{
    SceUID sema;

    if (movFromMemory) {
        return 1;
    }
    if (memcmp(path, "host0:", 6) == 0) {
        strcpy(file->device, "host0:");
        return 1;
    }
    if (memcmp(path, "disc0:", 6) == 0) {
        strcpy(file->device, "disc0:");
        if (sceUmdActivate(1, "disc0:") >= 0) {
            if (movIoSema >= 0) {
                return 1;
            }
            sema = sceKernelCreateSema("UMD_SAMPLE_IO_SEMA", 0, 1, 1, NULL);
            if (sema >= 0) {
                movIoSema = sema;
            }
            return 1;
        }
    } else if (memcmp(path, "ms0:", 4) == 0) {
        strcpy(file->device, "ms0:");
        return 1;
    }
    return -1;
}
#else
INCLUDE_ASM(movInitIo);
#endif

s32 movThreadRead(SceSize args, void *argp)
{
    movThreadReadWork_t **readArg = argp;
    movThreadReadWork_t *work;
    SceKernelEventFlagInfo info;
    s32 total;
    s32 avail;
    s32 num;
    s32 put;
    s32 bytes;

    work = *readArg;
    total = 0;
    while (!movTermFlag) {
        info.size = 52;
        sceKernelReferEventFlagStatus(work->eventFlag->control, &info);
        if ((u8)info.currentPattern == 255) {
            work->state = 3;
        }
        if (work->state == 3) {
            break;
        }
        avail = sceMpegRingbufferAvailableSize(work->ringbuffer);
        if (work->state == 1) {
            num = 32;
            if (avail < 32) {
                num = work->streamSize - total;
                if (avail < num) {
                    num = avail;
                }
            }
            put = sceMpegRingbufferPut(work->ringbuffer, num, avail);
            bytes = (u32)put << 11;
            if (put < 0) {
                work->state = 2;
                sceKernelSetEventFlag(work->eventFlag->control, 0xC00);
                bytes = 0;
            }
            total += bytes;
        }
        if (total == work->streamSize && work->state == 1) {
            work->state = 3;
            sceKernelSetEventFlag(work->eventFlag->control, 4);
            break;
        }
        sceKernelDelayThread(100);
    }
    sceKernelExitThread(0);
    return 0;
}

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

#ifdef NON_MATCHING
/* 39 aligned diffs: initial stop block is outlined instead of preceding the loop */
s32 movThreadDisplay(SceSize args, void *argp)
{
    movThreadArgs_t **threadArg = argp;
    movThreadArgs_t *thread = *threadArg;
    movDisplayFrameWork_t *display = thread->display;
    movQueueB_t *sound;
    movEventFlags_t *eventFlag;
    SceKernelEventFlagInfo info;
    s32 count;
    s32 mode;
    s32 diff;

    sceKernelWaitEventFlag(display->eventFlag->control, 1, 0, NULL, NULL);
    if (!movTermFlag)
        goto run;
stop:
    sceKernelSetEventFlag(display->eventFlag->control, 0x10);
    sceKernelExitThread(0);
    return 0;

run:
    eventFlag = display->eventFlag;
    do {
        info.size = sizeof(info);
        sceKernelReferEventFlagStatus(eventFlag->control, &info);
        if (info.currentPattern & 8) {
            count = display->threadDisplayCount;
            display->syncMode = 255;
            if (!count) {
                sceKernelWaitEventFlag(display->eventFlag->wait, 1, 0x21, NULL, NULL);
                goto stop;
            }
        }
        info.size = sizeof(info);
        sceKernelReferEventFlagStatus(display->event, &info);
        if (info.currentPattern == 1) {
            sceKernelDelayThread(1000000);
            sceKernelClearEventFlag(display->event, 0);
        }
        mode = 1;
        sound = thread->sound;
        if (sound && sound->count && thread->display->threadDisplayCount) {
            diff = sound->bufferPts[sound->index]
                 - thread->display->framePts[thread->display->threadDisplayPtrIndex];
            if (diff < -2 * movFramePtsStep) {
                mode = 4;
                if (2 * movFramePtsStep < diff) {
                    mode = 2;
                }
            } else {
                mode = 2;
                if (2 * movFramePtsStep >= diff) {
                    mode = 1;
                }
            }
        }
        display->syncMode = mode;
        if (display->threadDisplayCount <= 0) {
            movFrameCount++;
        } else if (mode != 4) {
            movDisplayFrame(display);
            sceKernelWaitSema(display->semaid, 1, NULL);
            display->threadDisplayCount--;
            sceKernelSignalSema(display->semaid, 1);
            movFrame++;
        }
        sceKernelSetEventFlag(display->eventFlag->control, 2);
        sceKernelWaitEventFlag(display->eventFlag->wait, 1, 0x21, NULL, NULL);
        eventFlag = display->eventFlag;
    } while (!movTermFlag);
    sceKernelSetEventFlag(eventFlag->control, 0x10);
    sceKernelExitThread(0);
    return 0;
}
#else
INCLUDE_ASM(movThreadDisplay);
#endif

#ifdef NON_MATCHING
/* 8 real diffs: s1/s2 swapped for the stream and queue arguments */
SceInt32 _nsMpegAudioDecode(SceMpeg *mpeg, movStreamPair_t *streams, movThreadArgs_t *args, SceInt32 init)
{
    SceInt32 ret;
    movQueueB_t *sound;
    void *buf;
    u32 pts;
    s32 unk;

    ret = 1;
    if (__builtin_expect(args->sound->capacity != args->sound->count, 0)) {
        ret = sceMpegGetAtracAu(mpeg, streams->atrac, streams->atracAu, &unk);
        if (ret == 0) {
            sound = args->sound;
            buf = NULL;
            if (sound->capacity - sound->count > 0) {
                buf = sound->buffers[sound->nsMpegAudioDecodePtrIndex];
            }
            ret = sceMpegAtracDecode(mpeg, streams->atracAu, buf, init);
            if (ret == 0) {
                pts = streams->atracAu->iPts;
                sound = args->sound;
                if (pts == -1) {
                    pts = sound->iPts + movAudioPtsOffset;
                }
                sound->iPts = pts;
                sound->bufferPts[sound->nsMpegAudioDecodePtrIndex] = pts;
                if (init == 0) {
                    sceKernelWaitSema(sound->semaid, 1, NULL);
                    sound->count++;
                    sceKernelSignalSema(sound->semaid, 1);
                    sound->nsMpegAudioDecodePtrIndex = (sound->nsMpegAudioDecodePtrIndex + 1) % sound->capacity;
                }
            }
        }
    }
    return ret;
}
#else
INCLUDE_ASM(_nsMpegAudioDecode);
#endif

s32 movThreadSound(SceSize args, void *argp)
{
    movThreadArgs_t **threadArg = argp;
    movQueueB_t *sound = (*threadArg)->sound;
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

INCLUDE_ASM(movSoundWriteQueued);

SceInt32 movDecodeVideo(SceMpeg *mpeg, movStreamPair_t *streams, movThreadArgs_t *q)
{
    SceInt32 ret;
    SceInt32 status;
    SceInt32 unknown[3];
    movDisplayFrameWork_t *display;
    void *frame;
    s32 pts;
    s32 count;
    s32 size;
    s32 tail;
    s32 nextTail;
    s32 framePts;
    s32 *displayPts;

    ret = 1;
    if (__builtin_expect(q->display->capacity != q->display->threadDisplayCount, 0)) {
        ret = sceMpegGetAvcAu(mpeg, streams->avc, streams->avcAu, unknown);
        if (ret == 0) {
            display = q->display;
            frame = NULL;
            if (display->capacity - display->threadDisplayCount > 0) {
                frame = display->frames[display->ptrIndex];
            }
            movVideoBuf[0] = frame;
            ret = sceMpegAvcDecodeYCbCr(mpeg, streams->avcAu, movVideoBuf, &status);
            if (ret == 0) {
                pts = streams->avcAu->iPts;
                if (pts == -1) {
                    pts = movFramePtsStep + q->last;
                }
                q->last = pts;
                q->pts[q->head] = pts;
                size = q->size;
                count = q->count;
                q->count = count + 1;
                q->head = (q->head + 1) % size;
                if (status == 1) {
                    tail = q->tail;
                    display = q->display;
                    nextTail = (tail + 1) % size;
                    framePts = q->pts[tail];
                    q->count = count;
                    displayPts = display->framePts;
                    q->tail = nextTail;
                    displayPts[display->ptrIndex] = framePts;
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

INCLUDE_ASM(movStopDecodeVideo);

#ifdef NON_MATCHING
/* 5 of 76 words differ: nonmatch 5 (1 reg-only): same code, scheduling only: retail puts sra 11 after the rem subu (v1) and in the bgez delay slot, ours sra into a0 before it; rem local computed before the sign test, branch order strcmp==0 -> movReadData first. Tried packets local before/after rem, inline shift */
SceInt32 movReadRingbuffer(void *pData, SceInt32 iNumPackets, void *param)
{
    movReadStreamWork_t *file = param;
    SceInt32 size;
    s32 rem;

    size = iNumPackets << 11;
    if (movFromMemory) {
        if (movFileDataSize < size + movReadPos) {
            size = movFileDataSize - movReadPos;
        }
        memcpy(pData, (char *)movFileData + movReadPos, size);
        movReadPos += size;
    } else if (strcmp(file->device, lit_SDisc0_08c1422c) == 0) {
        size = movReadData(file->fd, pData, size);
    } else {
        size = sceIoRead(file->fd, pData, size);
    }
    rem = size % 2048;
    if (size < 0) {
        return size;
    }
    if (rem == 0) {
        return size >> 11;
    }
    return -1;
}
#else
INCLUDE_ASM(movReadRingbuffer);
#endif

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

INCLUDE_DATA(lit_F90000_08c11550);

#ifdef NON_MATCHING
/* 733 words differ: stage dispatch, shared thread shutdown, register scheduling and string/float relocations (743 of 756 words) */
s32 movPlay(u8 *name)
{
    s32 state;
    s32 result;
    s32 mode;
    movThreadArgs_t *thread;
    movEventFlags_t *eventFlags;

restart:
    state = movPlayState;
    if (state == 0) {
        /* Open the MPEG stream and allocate the decoder buffers. */
        movPlayingFlag[0] = 1;
        movPlayActive = 1;
        pStream = NULL;
        movFileName = name;
        movAvcStream = NULL;
        if (sceMpegInit() != 0)
            goto releaseMpeg;
        movRingbufferMemSize = sceMpegRingbufferQueryMemSize(movRingbufferBlockCount * movRingbufferBlockPackets);
        if (movRingbufferMemSize < 0)
            goto releaseMpeg;
        movMpegMemSize = sceMpegQueryMemSize(0);
        if (movMpegMemSize < 0)
            goto releaseMpeg;
        movRingbufferMem = sysMemZalloc3(movRingbufferMemSize);
        if (movRingbufferMem == NULL)
            goto releaseMpeg;
        movMpegMem = sysMemZalloc3(movMpegMemSize);
        if (movMpegMem == NULL)
            goto releaseMpeg;
        if (sceMpegRingbufferConstruct(&movMpegRingbufferBuf, movRingbufferBlockCount * movRingbufferBlockPackets,
                                      movRingbufferMem, movRingbufferMemSize, movReadRingbuffer, &movFd) != 0)
            goto releaseMpeg;
        if (sceMpegCreate(&movMpeg, movMpegMem, movMpegMemSize, &movMpegRingbufferBuf, 512, 0, 0) != 0)
            goto releaseMpeg;
        if (movInitIo(&movFd, movFileName) < 0)
            goto releaseMpeg;
        if (movOpenPath(&movFd.fd, movFileName, 1) < 0)
            goto releaseMpeg;
        if (movQueryStream(&movMpeg, &movFd, &movStreamSize, &movStreamOffset) != 0)
            goto releaseMpeg;
        movAvcStream = sceMpegRegistStream(&movMpeg, 0, 0);
        if (movAvcStream == NULL)
            goto releaseMpeg;
        if (movPreparePlayValueD[0] == 1) {
            pStream = sceMpegRegistStream(&movMpeg, 1, 0);
            if (pStream == NULL)
                goto releaseMpeg;
        }
        movAvcEsBuf = sceMpegMallocAvcEsBuf(&movMpeg);
        if (movAvcEsBuf == NULL)
            goto releaseMpeg;
        if (sceMpegInitAu(&movMpeg, movAvcEsBuf, &movMpegAuBuf) != 0)
            goto releaseMpeg;
        if (movPreparePlayValueD[0] == 1) {
            if (sceMpegQueryAtracEsSize(&movMpeg, &movAlignSize, &movAtracEsSize) != 0)
                goto releaseMpeg;
            movAtracEsBuf = sysMemAlign(64, movAlignSize);
            if (movAtracEsBuf == NULL)
                goto releaseMpeg;
            if (sceMpegInitAu(&movMpeg, movAtracEsBuf, &playMpegAu) != 0)
                goto releaseMpeg;
            movPlayState = 1;
            state = movPlayState;
        } else {
            movPlayState = 1;
            state = movPlayState;
        }
    }

    if (state == 1) {
        /* Allocate the sample queues and create the worker threads. */
        movStreamPair_t *streams;
        movEventFlags_t *flags;
        movDisplayFrameWork_t *display;
        movThreadReadWork_t *read;
        movThreadArgs_t *args;

        sceCtrlSetSamplingMode(1);
        streams = sysMemZalloc3(sizeof(*streams));
        movStreamWork = streams;
        if (streams == NULL)
            goto releaseWork;
        streams->avc = movAvcStream;
        streams->atracAu = &playMpegAu;
        streams->atrac = pStream;
        streams->avcAu = &movMpegAuBuf;
        flags = sysMemZalloc3(sizeof(*flags));
        movIDBuf = flags;
        if (flags == NULL)
            goto releaseWork;
        flags->control = sceKernelCreateEventFlag(lit_SControlFlag_08c14204, 0x200, 0, NULL);
        flags->wait = sceKernelCreateEventFlag(lit_SWaitFlag_08c14210, 0x200, 0, NULL);
        sceDisplaySetVblankCallback(0, movVblankCallback, flags);
        display = sysMemZalloc3(sizeof(*display));
        movPreparePlayPtrB = display;
        if (display == NULL)
            goto releaseWork;
        if (movInitDisplay(display, 0x88000, 4, movIDBuf) < 0)
            goto releaseWork;
        if (movPreparePlayValueD[0] == state) {
            movQueueB_t *sound = sysMemZalloc3(sizeof(*sound));

            movSoundWork = sound;
            if (sound == NULL)
                goto releaseWork;
            if (movSoundInit(sound, movAtracEsSize, 4, movIDBuf) < 0)
                goto releaseWork;
        }
        read = sysMemZalloc3(sizeof(*read));
        movMemWork = read;
        if (read == NULL)
            goto releaseWork;
        read->eventFlag = movIDBuf;
        read->ringbuffer = &movMpegRingbufferBuf;
        args = sysMemZalloc3(sizeof(*args));
        movThreadArg = args;
        if (args == NULL)
            goto releaseWork;
        args->pts = NULL;
        args->display = movPreparePlayPtrB;
        args->sound = movSoundWork;
        args->pts = sysMemZalloc3(6 * sizeof(*args->pts));
        if (args->pts == NULL)
            goto releaseWork;
        args->size = 6;
        movFramePtsStep = (s32)(2.0f * (90000.0f / sceDisplayGetFramePerSec()));
        sceKernelChangeThreadPriority(sceKernelGetThreadId(), 62);
        movThreadDisplayId = sceKernelCreateThread("displayThread", movThreadDisplay, 65, 0x800, 0, NULL);
        movThreadReadId = sceKernelCreateThread("readThread", movThreadRead, 64, 0x800, 0, NULL);
        if (movPreparePlayValueD[0] == state) {
            movThreadSoundId = sceKernelCreateThread("soundThread", movThreadSound, 61, 0x800, 0, NULL);
            movPlayState = 2;
            movPlayMode[0] = 0;
        } else {
            movPlayState = 2;
            movPlayMode[0] = 0;
        }
        state = movPlayState;
    }

    if (state == 2) {
        /* Rewind the stream and reset the queues before starting the threads. */
        SceOff pos;
        s32 offset;
        movDisplayFrameWork_t *display;
        movThreadReadWork_t *read;
        movThreadArgs_t *args;
        movEventFlags_t *flags;

        offset = movStreamOffset;
        if (movFromMemory != 0) {
            movReadPos = offset;
            pos = offset;
        } else {
            pos = sceIoLseek(movFd.fd, offset, 0);
        }
        if (pos < 0)
            goto stopThreads;
        if (movPreparePlayValueD[0] == 1) {
            movQueueB_t *sound = movSoundWork;

            movSoundFrameCount = 0;
            movThreadSoundCountB = 0;
            sound->count = 0;
            sound->nsMpegAudioDecodePtrIndex = 0;
            sound->index = 0;
        }
        display = movPreparePlayPtrB;
        movFrame = 0;
        movFrameCount = 0;
        display->ptrIndex = 0;
        display->threadDisplayPtrIndex = 0;
        display->threadDisplayCount = 0;
        display->syncMode = 1;
        sceKernelClearEventFlag(display->event, 0);
        read = movMemWork;
        args = movThreadArg;
        flags = movIDBuf;
        read->streamSize = movStreamSize;
        read->state = 1;
        args->count = 0;
        args->last = 0;
        args->head = 0;
        args->tail = 0;
        sceKernelClearEventFlag(flags->control, 0);
        sceKernelClearEventFlag(flags->wait, 0);
        if (movPreparePlayValueD[0] == 1)
            sceKernelStartThread(movThreadSoundId, sizeof(movThreadArg), &movThreadArg);
        sceKernelStartThread(movThreadDisplayId, sizeof(movThreadArg), &movThreadArg);
        sceKernelStartThread(movThreadReadId, sizeof(movMemWork), &movMemWork);
        state = 3;
        movPlayState = 3;
    }

    if (state != 3)
        return 1;
    result = movPlayLoop(&movMpeg, &movMpegRingbufferBuf, movStreamWork, movMemWork, movThreadArg, movIDBuf);
    if (movPreparePlayFlagD != 0)
        goto stopThreads;
    if (result == 0) {
        if (movPreparePlayValueD[0] == 1)
            sceKernelWaitThreadEndCB(movThreadSoundId, NULL);
        sceKernelWaitThreadEndCB(movThreadDisplayId, NULL);
        sceKernelWaitThreadEndCB(movThreadReadId, NULL);
        if (--movPlayTimer == 0)
            goto stopThreads;
        movPlayState = 2;
        goto restart;
    }
    if (result < 0)
        goto stopThreads;
    mode = movPlayMode[0];
    if (mode == 1) {
        if (movPreparePlayValueD[0] == mode)
            sceKernelWaitThreadEndCB(movThreadSoundId, NULL);
        sceKernelWaitThreadEndCB(movThreadDisplayId, NULL);
        sceKernelWaitThreadEndCB(movThreadReadId, NULL);
        movPlayState = 2;
        if (sceMpegFlushAllStream(&movMpeg) != 0)
            goto stopThreads;
        movPlayMode[0] = 0;
        return 1;
    }
    if (mode != 10)
        return 1;

stopThreads:
    if (movPreparePlayValueD[0] == 1)
        sceKernelWaitThreadEndCB(movThreadSoundId, NULL);
    sceKernelWaitThreadEndCB(movThreadDisplayId, NULL);
    sceKernelWaitThreadEndCB(movThreadReadId, NULL);
    if (movPreparePlayValueD[0] == 1)
        sceKernelTerminateDeleteThread(movThreadSoundId);
    sceKernelTerminateDeleteThread(movThreadDisplayId);
    sceKernelTerminateDeleteThread(movThreadReadId);

releaseWork:
    if (movMemWork != NULL) {
        sysMemFree_1(movMemWork);
        movMemWork = NULL;
    }
    thread = movThreadArg;
    if (thread != NULL) {
        if (thread->pts != NULL) {
            sysMemFree_1(thread->pts);
            thread->pts = NULL;
            thread = movThreadArg;
        }
        sysMemFree_1(thread);
        movThreadArg = NULL;
    }
    if (movSoundWork != NULL) {
        movPlayInitB(movSoundWork);
        sysMemFree_1(movSoundWork);
        movSoundWork = NULL;
    }
    if (movPreparePlayPtrB != NULL) {
        movPlayInit(movPreparePlayPtrB);
        sysMemFree_1(movPreparePlayPtrB);
        movPreparePlayPtrB = NULL;
    }
    eventFlags = movIDBuf;
    if (eventFlags != NULL) {
        sceDisplaySetVblankCallback(0, NULL, NULL);
        sceKernelDeleteEventFlag(eventFlags->control);
        sceKernelDeleteEventFlag(eventFlags->wait);
        sysMemFree_1(movIDBuf);
        movIDBuf = NULL;
    }
    if (movStreamWork != NULL) {
        sysMemFree_1(movStreamWork);
        movStreamWork = NULL;
    }

releaseMpeg:
    if (movPreparePlayValueD[0] == 1) {
        if (movAtracEsBuf != NULL)
            sysMemFree_1(movAtracEsBuf);
        movAtracEsBuf = NULL;
    }
    if (movAvcEsBuf != NULL) {
        sceMpegFreeAvcEsBuf(&movMpeg, movAvcEsBuf);
        movAvcEsBuf = NULL;
    }
    if (movAvcStream != NULL) {
        sceMpegUnRegistStream(&movMpeg, movAvcStream);
        movAvcStream = NULL;
    }
    if (movPreparePlayValueD[0] == 1 && pStream != NULL) {
        sceMpegUnRegistStream(&movMpeg, pStream);
        pStream = NULL;
    }
    if (movFromMemory == 0 && movFd.fd >= 0) {
        sceIoClose(movFd.fd);
        if (strcmp(movFd.device, lit_SDisc0_08c1422c) != 0)
            goto releaseDecoder;
    } else if (strcmp(movFd.device, lit_SDisc0_08c1422c) != 0) {
        goto releaseDecoder;
    }
    sceUmdActivate(2, lit_SDisc0_08c1422c);
    if (movIoSema >= 0) {
        SceUID sema;

        sceUmdCancelWaitDriveStat();
        sceKernelWaitSema(movIoSema, 1, NULL);
        sema = movIoSema;
        movIoSema = -1;
        sceKernelDeleteSema(sema);
    }

releaseDecoder:
    sceMpegDelete(&movMpeg);
    sceMpegRingbufferDestruct(&movMpegRingbufferBuf);
    sceMpegFinish();
    if (movMpegMem != NULL) {
        sysMemFree_1(movMpegMem);
        movMpegMem = NULL;
    }
    if (movRingbufferMem != NULL) {
        sysMemFree_1(movRingbufferMem);
        movRingbufferMem = NULL;
    }
    movPlaying = 1;
    movPlayState = 0;
    movPlayingFlag[0] = 0;
    return 0;
}
#else
INCLUDE_ASM(movPlay);
#endif

s32 movPlayIndex(const char *index, float f1, float f2, float f3, float f4)
{
    char name[64];
    s32 ret;
    s32 i;
    float scale;

    ret = 0;
    sceKernelPowerTick(0);
    if (movPlaying) {
        return ret;
    }
    sprintf(name, lit_SDisc0_08c1422c + 0x30, index);
    movFromMemory = 0;
    ret = movPlay((u8 *)name);
    if (movPlayActive) {
        return ret;
    }
    if (movPreparePlayCountB) {
        movPreparePlayCountB--;
        if (movPreparePlayCountB != 0) {
            return ret;
        }
    }
    scale = (f3 * 64.0f) / (float)(s32)movWidth;
    for (i = 0; i < (s32)movWidth / 64; i++) {
        drawCmdCreateRectScalePct(movPreparePlayValueC, 0xFFFFFFFF,
                                  f1 + scale * (float)i, f2,
                                  f1 + scale * (float)(i + 1), f2 + f4,
                                  (float)i * 64.0f, 0.0f, 64.0f, (float)(s32)movHeight);
    }
    if (movWidth & 0x3F) {
        drawCmdCreateRectScalePct(movPreparePlayValueC, 0xFFFFFFFF,
                                  f1 + scale * (float)i, f2,
                                  f1 + scale * (float)(i + 1), f2 + f4,
                                  (float)i * 64.0f, 0.0f, 64.0f, (float)(s32)movHeight);
    }
    return ret;
}

INCLUDE_DATA(lit_F64_08c11558);

INCLUDE_ASM(movPlayName);
INCLUDE_DATA(lit_F64_08c1155c);

INCLUDE_ASM(movPlayDiscFileSprite);

s32 movPlayDiscFile(const char *name)
{
    char path[64];
    s32 result = 0;
    s32 i;
    s32 width;
    f32 x, u;

    if (movPlaying) {
        return result;
    }
    sprintf(path, lit_SDisc0_08c1422c + 0x30, name);
    movFromMemory = 0;
    result = movPlay((u8 *)path);
    if (movPlayActive) {
        return result;
    }
    if (movPreparePlayCountB) {
        movPreparePlayCountB--;
        if (movPreparePlayCountB != 0) {
            return result;
        }
    }
    i = 0;
    do {
        width = (s32)(movWidth - (u32)i * 64);
        if (width < 64) {
            x = (f32)movPosX;
            u = (f32)i * 64.0f;
            drawCmdCreateSpriteScalePct(movPreparePlayValueC, 0xFFFFFFFF,
                                        x + u, (f32)movPosY,
                                        u, 0.0f, (f32)width, (f32)(s32)movHeight);
            return result;
        }
        x = (f32)movPosX;
        u = (f32)i * 64.0f;
        i++;
        drawCmdCreateSpriteScalePct(movPreparePlayValueC, 0xFFFFFFFF,
                                    x + u, (f32)movPosY,
                                    u, 0.0f, 64.0f, (f32)(s32)movHeight);
    } while (i != 5);
    return result;
}

INCLUDE_DATA(saveAutoSaveFuncTable);
INCLUDE_DATA(lit_SDUMMY_08c14278);

INCLUDE_ASM(movPlayFromMemory);
INCLUDE_ASM(saveUtilitySaveUpdateProc);
INCLUDE_ASM(saveUtilitySaveUpdate);
INCLUDE_ASM(saveUtilityLoadUpdate);
INCLUDE_ASM(saveUtilityDeleteUpdate);
INCLUDE_DATA(lit_SMs0_08c14280);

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
    saveUtilitySavedataWork.saveProc.clear(&saveUtilitySavedataWork.saveProc, 1, saveProcEndSub);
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

void saveProcClear(saveProc_t *proc, s32 idx, saveProcFunc fn)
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

INCLUDE_DATA(saveInstallMsgTable);
INCLUDE_DATA(D_08C1A506);
INCLUDE_DATA(saveInstallYesNoItems);
INCLUDE_DATA(D_08C1A516);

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
INCLUDE_DATA(lit_SFatms0_08c14288);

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

#ifdef NON_MATCHING
/* register allocation, lookup loop scheduling and cold block layout (133 positional words differ) */
s32 saveConvUtf8ToStr(saveConvUtf8ToStrWork_t *src, u16 *dst, s32 max)
{
    const u8 *text = (const u8 *)src;
    s32 n = 0;
    u8 lead;
    s32 size;
    s16 glyph;
    s32 code;
    s32 found;
    s16 index;
    const u8 *row;

    if (max <= 0)
        return max;
nextChar:
    lead = *text;
    if (lead == 0) {
        size = 0;
    } else if ((s8)lead >= 0) {
        size = 1;
    } else {
        goto multibyteSize;
    }
chooseSize:
    if (__builtin_expect(size == 1, 0))
        goto ascii;
    glyph = -1;
    if (__builtin_expect(size == 0, 0))
        goto writeGlyph;

    code = (lead << 16) | (text[1] << 8);
    if (size == 3)
        goto threeBytes;

    row = (const u8 *)saveUtf8Table;
    index = 0;
    for (;;) {
        if (code == savePackedUtf8(row))
            goto foundGlyph;
        if (++index == 0x1f20)
            goto missingGlyph;
        row += 3;
    }
foundGlyph:
    found = 1;
finishLookup:
    if (code == 0xc2a5)
        glyph = 0x6600;
    else if (code == 0xe280be)
        glyph = 0x6600;
    else if (__builtin_expect(found, 0))
        glyph = ((u16)index >> 8) | ((u8)index << 8);
    else
        glyph = 0x6600;
writeGlyph:
    {
        u32 output = (u16)glyph;
        *dst = output;
        if (output == 0xffff)
            return n;
    }
advance:
    n++;
    text += saveUtf8CharSize(*text);
    dst++;
    if (max != n)
        goto nextChar;
    return max;
ascii:
    {
        s16 asciiGlyph = saveAsciiTable[lead - ' '];
        *dst = asciiGlyph;
        if (asciiGlyph != -1)
            goto advance;
        return n;
    }
multibyteSize:
    if ((lead & 0xf0) == 0xc0)
        size = 2;
    else if ((lead & 0xf0) != 0xd0)
        size = 3;
    else
        size = 2;
    goto chooseSize;
threeBytes:
    {
        s32 last = text[2];
        s32 fullCode;
        index = 0;
        row = (const u8 *)saveUtf8Table;
        do {
            fullCode = code | (u8)last;
            if (savePackedUtf8(row) == fullCode) {
                code = fullCode;
                goto foundGlyph;
            }
            row += 3;
        } while (++index != 0x1f20);
        code = fullCode;
    }
missingGlyph:
    found = 0;
    goto finishLookup;
}
#else
INCLUDE_ASM(saveConvUtf8ToStr);
#endif

#ifdef NON_MATCHING
/* 87 of 84 words differ: nonmatch 87: correct C against saveProc_t slots; retail uses a separate lui/addiu per saveUtilitySavedataWork+0x9xx access (no shared base), so the header struct is a header gap (split globals); index and pointer loops both give a shared base */
s32 saveUpdate(s16 mode, s16 *status)
{
    saveProcFunc *slot;
    s32 ret;

    saveUtilitySavedataWork.mode = mode;
    for (slot = saveUtilitySavedataWork.saveProcC.slot; slot != &saveUtilitySavedataWork.saveProcC.slot[2]; slot++) {
        if (*slot && (*slot)()) {
            *slot = NULL;
        }
    }
    for (slot = saveUtilitySavedataWork.saveProcB.slot; slot != &saveUtilitySavedataWork.saveProcB.slot[2]; slot++) {
        if (*slot && (*slot)()) {
            *slot = NULL;
        }
    }
    for (slot = saveUtilitySavedataWork.saveProc.slot; slot != &saveUtilitySavedataWork.saveProc.slot[2]; slot++) {
        if (*slot && (*slot)()) {
            *slot = NULL;
        }
    }
    *status = saveStatus;
    if (saveUtilitySavedataWork.saveProc.get(&saveUtilitySavedataWork.saveProcB, 0)) {
        return 0;
    }
    ret = 0;
    if (!saveUtilitySavedataWork.saveProc.get(&saveUtilitySavedataWork.saveProcC, 0)) {
        ret = 1;
        if (saveUtilitySavedataWork.saveProc.get(&saveUtilitySavedataWork.saveProcC, 0)) {
            return 0;
        }
    }
    return ret;
}
#else
INCLUDE_ASM(saveUpdate);
#endif

INCLUDE_ASM(saveGetDataSize);

#ifdef NON_MATCHING
/* 188 of 175 words differ: nonmatch 188 of 175: correct C from pseudocode (Hex-Rays gotos folded: saveProcB.setMain(&saveProcB, cb) per result kind, devctl info u32[5]); retail uses a lui/addiu per saveUtilitySavedataWork+0x924/0x9B4/0x9E4/0xA04 access so the struct is split globals (see header_gaps saveUtilitySavedataWork), frame also differs (0x30 vs 0x20) */
s32 saveProcAutoLoad(void)
{
    s32 status;
    s32 kind;
    s32 result;
    u32 *infoPtr;
    u32 info[5];

    status = sceUtilitySavedataGetStatus();
    if (status == 2) {
        sceUtilitySavedataUpdate(2);
        saveUtilitySavedataWork.loadResult = 0;
        return 0;
    }
    if (status == 3) {
        sceUtilitySavedataShutdownStart();
        saveUtilitySavedataWork.loadResult = 0;
        return 0;
    }
    kind = 0;
    if (status) {
        saveUtilitySavedataWork.loadResult = kind;
        return 0;
    }
    result = saveUtilitySavedataWork.params.base.result;
    if (result == (s32)0x80110306) {
        kind = 7;
    } else if (result > (s32)0x80110306) {
        if (result == 0) {
            saveUtilitySavedataWork.loadOk = 1;
            saveStatus = 5;
            saveUtilitySavedataWork.saveProcB.setMain(&saveUtilitySavedataWork.saveProcB, saveProcWaitOk);
            saveUtilitySavedataWork.loadResult = 1;
            return 0;
        }
        if (result <= 0) {
            if (result == (s32)0x80110307) {
                kind = 6;
            } else {
                kind = 8;
            }
        } else {
            kind = 2;
            if (result >= 3) {
                kind = 8;
            }
        }
    } else {
        kind = 4;
        switch (result) {
        case (s32)0x80110302:
            saveStatus = 6;
            saveErrorState = 0;
            saveUtilitySavedataWork.saveProcB.setMain(&saveUtilitySavedataWork.saveProcB, saveProcAutoLoadRetry);
            saveUtilitySavedataWork.loadResult = kind;
            return 0;
        case (s32)0x80110305:
            kind = 5;
            break;
        case (s32)0x80110301:
            kind = 3;
            saveStatus = 6;
            saveErrorState = 0;
            saveUtilitySavedataWork.saveProcB.setMain(&saveUtilitySavedataWork.saveProcB, saveProcAutoLoadRetry);
            saveUtilitySavedataWork.loadResult = kind;
            return 0;
        default:
            kind = 8;
            break;
        }
    }
    if (kind == 6) {
        saveErrorState = 0;
        infoPtr = info;
        if (sceIoDevctl("ms0:", 0x2425818, &infoPtr, 4, NULL, 0) >= 0 && (info[3] * info[4] * info[1]) >> 10 >= 0x100) {
            saveStatus = 7;
            saveUtilitySavedataWork.saveProcB.setMain(&saveUtilitySavedataWork.saveProcB, saveProcAutoLoadNoData);
        } else {
            saveStatus = 8;
            saveUtilitySavedataWork.saveProcB.setMain(&saveUtilitySavedataWork.saveProcB, saveProcAutoLoadNoSpace);
        }
        saveUtilitySavedataWork.loadResult = kind;
        return 0;
    }
    if (kind == 7) {
        saveStatus = 13;
        saveErrorState = 0;
        saveUtilitySavedataWork.saveProcB.setMain(&saveUtilitySavedataWork.saveProcB, saveProcAutoLoadBroken);
        saveUtilitySavedataWork.loadResult = kind;
        return 0;
    }
    saveStatus = 4;
    saveUtilitySavedataWork.saveProcB.setMain(&saveUtilitySavedataWork.saveProcB, saveProcWaitError);
    saveUtilitySavedataWork.loadResult = kind;
    return 0;
}
#else
INCLUDE_ASM(saveProcAutoLoad);
#endif

#ifdef NON_MATCHING
/* Savedata status/result branch layout and shared work base differ (139 positional words differ; 140 vs 143 words). */
s32 saveProcListLoad(void)
{
    s32 utilityStatus = sceUtilitySavedataGetStatus();
    s32 result, kind;
    saveProc_t *proc;

    switch (utilityStatus) {
    case 2:
        sceUtilitySavedataUpdate(2);
        break;
    case 3:
        sceUtilitySavedataShutdownStart();
        return 0;
    case 0:
        goto complete;
    }
    if (utilityStatus == 2)
        saveStatus = 26;
    return 0;

complete:
    result = saveUtilitySavedataWork.params.base.result;
    switch (result) {
    case (s32)0x80110306:
        kind = 7;
        break;
    case (s32)0x80110305:
        kind = 5;
        break;
    case (s32)0x80110307:
        kind = 6;
        break;
    case 0:
        proc = &saveUtilitySavedataWork.saveProcB;
        saveUtilitySavedataWork.loadOk = 1;
        saveStatus = 12;
        proc->setMain(proc, saveProcWaitOk);
        return 0;
    case 1:
    case 2:
        proc = &saveUtilitySavedataWork.saveProc;
        proc->clear(proc, 0, saveProcEndMain);
        proc->clear(proc, 1, saveProcEndSub);
        return 1;
    case (s32)0x80110301:
    case (s32)0x80110302:
        proc = &saveUtilitySavedataWork.saveProcB;
        saveStatus = 17;
        proc->setMain(proc, saveProcListLoadRetry);
        return 0;
    default:
        kind = 8;
        break;
    }

    proc = &saveUtilitySavedataWork.saveProcB;
    switch (kind) {
    case 6:
        saveStatus = 9;
        proc->setMain(proc, saveProcListLoadFail);
        return 0;
    case 7:
        saveStatus = 13;
        proc->setMain(proc, saveProcListLoadBroken);
        return 0;
    default:
        saveStatus = 11;
        proc->setMain(proc, saveProcListLoadFail);
        return 0;
    }
}
#else
INCLUDE_ASM(saveProcListLoad);
#endif

#ifdef NON_MATCHING
/* Savedata dispatch layout and shared work-base register allocation (146 positional diffs, 144 vs 148 words). */
s32 saveProcListSave(void)
{
    s32 status = sceUtilitySavedataGetStatus();
    SceUtilitySavedataParam *params;
    s32 result;
    s32 kind;

    switch (status) {
    case 2:
        sceUtilitySavedataUpdate(2);
        break;
    case 3:
        sceUtilitySavedataShutdownStart();
        return 0;
    default:
        if (status != 0)
            break;
        goto complete;
    }
    if (status == 2)
        saveStatus = 26;
    return 0;

complete:
    params = &saveUtilitySavedataWork.params;
    result = params->base.result;
    switch (result) {
    case (s32)0x80110384:
        kind = 7;
        break;
    case (s32)0x80110383:
        kind = 6;
        break;
    case (s32)0x80110385:
        kind = 5;
        break;
    default:
        kind = 10;
        break;
    case (s32)0x80110381:
    case (s32)0x80110382: {
        saveProc_t *proc = &saveUtilitySavedataWork.saveProcB;
        saveStatus = 14;
        proc->setMain(proc, saveProcListSaveRetry);
        return 0;
    }
    case 0:
        goto waitError;
    case 2:
        if (!params->abortStatus)
            goto waitError;
        /* fall through */
    case 1: {
        saveProc_t *proc = &saveUtilitySavedataWork.saveProc;
        proc->clear(proc, 0, saveProcEndMain);
        proc->clear(proc, 1, saveProcEndSub);
        return 1;
    }
    }
    if (kind == 6) {
        saveStatus = 18;
        saveErrorState = 0;
        saveUtilitySavedataWork.saveProcB.setMain(&saveUtilitySavedataWork.saveProcB, saveProcConfirmDeleteListSave);
        return 0;
    }
    if (kind == 7) {
        saveStatus = 25;
    } else {
        saveStatus = 20;
    }
    saveUtilitySavedataWork.saveProcB.setMain(&saveUtilitySavedataWork.saveProcB, saveProcListSaveFail);
    return 0;

waitError:
    saveStatus = 21;
    saveUtilitySavedataWork.saveProcB.setMain(&saveUtilitySavedataWork.saveProcB, saveProcWaitError);
    *saveSavePending = 0;
    return 0;
}
#else
INCLUDE_ASM(saveProcListSave);
#endif

#ifdef NON_MATCHING
/* Parameter/procedure base addressing and callback block scheduling (31 aligned diffs) */
s32 saveProcAutoSave(void)
{
    SceUtilitySavedataParam *params;
    saveProc_t *proc;
    s32 kind;
    s32 failure;
    void (*setMain)(saveProc_t *, saveProcFunc);

    switch (sceUtilitySavedataGetStatus()) {
    case 2:
        sceUtilitySavedataUpdate(2);
        return 0;
    case 3:
        sceUtilitySavedataShutdownStart();
        return 0;
    case 0:
        break;
    default:
        return 0;
    }

    params = &saveUtilitySavedataWork.params;
    switch (params->base.result) {
    case (s32)0x80110384:
        kind = 7;
        break;
    case (s32)0x80110383:
        kind = 6;
        break;
    case (s32)0x80110381:
        proc = &saveUtilitySavedataWork.saveProcB;
        setMain = proc->setMain;
        failure = 14;
        goto report;
    case (s32)0x80110382:
        failure = 14;
        proc = &saveUtilitySavedataWork.saveProcB;
        setMain = proc->setMain;
        goto report;
    case (s32)0x80110385:
        kind = 5;
        break;
    case 0:
        goto waitError;
    case 2:
        if (params->abortStatus == 0) {
            goto waitError;
        }
        /* fall through */
    case 1:
        kind = 2;
        break;
    default:
        kind = 10;
        break;
    }
    saveAutoSaveFailed(kind);
    return 0;

report:
    saveStatus = failure;
    saveErrorState = 0;
    setMain(proc, saveProcAutoSaveError);
    return 0;

waitError:
    proc = &saveUtilitySavedataWork.saveProcB;
    saveStatus = 21;
    proc->setMain(proc, saveProcWaitError);
    return 0;
}
#else
INCLUDE_ASM(saveProcAutoSave);
#endif

INCLUDE_ASM(saveProcSizes);

void saveApplyLoadData(void)
{
    if ((u32)(saveKind - SAVE_KIND_QM) < 3) {
        const u8 *data = (const u8 *)saveGetDataWork(saveKind);
        s32 i;
        s16 index;

        for (i = 0; (index = i) < saveGetBlockSize(saveKind); i++) {
            if (data[index] != 0)
                break;
        }

        if ((u32)(saveKind - SAVE_KIND_QM) >= 3)
            saveLoadRestoreGame();
        return;
    }
    if (saveKind == SAVE_KIND_SYSI) {
        const u8 *data = (const u8 *)&saveSysData;
        if (*data == 0) {
            s16 i = 0;
            s32 offset = 0;

            do {
                if (++i == sizeof(saveSysData))
                    break;
                offset++;
            } while (data[offset] == 0);
        }
        sysFlags = saveSysData;
    } else {
        const u8 *data = (const u8 *)&saveGameData;
        if (*data == 0) {
            s16 i = 0;
            s32 offset = 0;

            do {
                if (++i == sizeof(saveGameData))
                    break;
                offset++;
            } while (data[offset] == 0);
        }
        saveLoadRestoreGame();
    }
}

INCLUDE_ASM(saveProcDeleteListSave);
INCLUDE_ASM(saveProcAutoDelete);
INCLUDE_ASM(saveProcListDelete);
INCLUDE_ASM(saveProcDeleteAutoSave);

INCLUDE_DATA(lit_SNPJH50329_08c14290);
INCLUDE_DATA(D_08C1429C);
INCLUDE_DATA(D_08C142A4);
INCLUDE_DATA(D_08C142AC);
INCLUDE_DATA(lit_SQM00_08c142b4);
INCLUDE_DATA(lit_SQF00_08c142bc);
INCLUDE_DATA(lit_SFD00_08c142c4);
INCLUDE_DATA(lit_SP2PTUMISAV_08c142cc);
INCLUDE_DATA(lit_SQM02d_08c142d8);
INCLUDE_DATA(lit_SQF02d_08c142e0);
INCLUDE_DATA(lit_SFD02d_08c142e8);
INCLUDE_DATA(lit_S04d_08c142f0);

#ifdef NON_MATCHING
/* 558 real diffs: work-block addressing, UTF-8 loop scheduling and branch layout */
void saveInitParam(PspUtilitySavedataMode mode, void *buf, SceSize size)
{
    SceUtilitySavedataParam *params = &saveUtilitySavedataWork.params;
    s32 i, n, length;
    const u16 *label;

    memset(params, 0, sizeof(*params));
    params->base.size = sizeof(*params);
    params->base.graphicsThread = 17;
    params->base.accessThread = 19;
    params->base.fontThread = 18;
    params->base.buttonSwap = 0;
    params->base.soundThread = 16;
    if (mode == PSP_UTILITY_SAVEDATA_LISTSAVE) {
        if (saveKind == 1)
            mode = PSP_UTILITY_SAVEDATA_SAVE;
    } else if (mode == PSP_UTILITY_SAVEDATA_LISTLOAD) {
        if (saveKind == 1)
            mode = PSP_UTILITY_SAVEDATA_LOAD;
    }
    params->secureVersion = 0;
    params->mode = mode;
    params->focus = PSP_UTILITY_SAVEDATA_FOCUS_LATEST;
    for (i = 0; i < 16; ++i)
        params->key[i] = i;
    memcpy(params->gameName, lit_SNPJH50329_08c14290, 10);
    if (saveKind == 0) {
        memcpy(params->saveName, D_08C1429C, 5);
    } else if (saveKind == 1) {
        memcpy(params->saveName, D_08C142A4, 5);
    } else if (saveKind == 2) {
        memcpy(params->saveName, D_08C142AC, 5);
    } else if (saveKind == 3) {
        memcpy(params->saveName, lit_SQM00_08c142b4, 5);
    } else if (saveKind == 4) {
        memcpy(params->saveName, lit_SQF00_08c142bc, 5);
    } else if (saveKind == 5) {
        memcpy(params->saveName, lit_SFD00_08c142c4, 5);
    }
    memcpy(params->fileName, lit_SP2PTUMISAV_08c142cc, 12);

    if (mode == PSP_UTILITY_SAVEDATA_AUTOSAVE || mode == PSP_UTILITY_SAVEDATA_LISTSAVE ||
        mode == PSP_UTILITY_SAVEDATA_SAVE) {
        n = saveInitSlotNames();
        saveUtilitySavedataWork.saveNames[n][0] = '\0';
        params->saveNameList = saveUtilitySavedataWork.saveNames;
        if ((u32)(saveKind - 3) < 3) {
            params->dataSize = size;
            params->dataBuf = buf;
            params->dataBufSize = size;
        } else {
            memcpy(saveWriteBuf, buf, size);
            params->dataBuf = saveWriteBuf;
            params->dataSize = size;
            params->dataBufSize = 0xF000;
        }

        /* The fixed title has its terminator within the table. */
        label = saveTitleStr;
        length = 0;
        if (*label != 0xFFFF) {
            do {
                u16 glyph = *label++;
                if (glyph == 0x04A7 || glyph == 0xFBE8) {
                    length = saveDetailPutKanji(length);
                } else if (glyph == 0x2122) {
                    saveUtilitySavedataWork.src[length] = 0xE2;
                    (&saveUtilitySavedataWork.src[1])[length] = 0x84;
                    (&saveUtilitySavedataWork.src[2])[length] = 0xA2;
                    length += 3;
                } else {
                    length = saveDetailPutGlyph(length, glyph);
                }
                if (label == saveTitleStr + sizeof(saveTitleStr) / sizeof(saveTitleStr[0])) {
                    saveUtilitySavedataWork.src[length] = '\0';
                    strcpy(params->sfoParam.title, (char *)saveUtilitySavedataWork.src);
                    goto chooseTitle;
                }
            } while (*label != 0xFFFF);
        }
        saveUtilitySavedataWork.src[length] = '\0';
        strcpy(params->sfoParam.title, (char *)saveUtilitySavedataWork.src);
chooseTitle:
        if (saveKind == 0) {
            label = D_08C20718;
        } else if (saveKind == 1) {
            label = D_08C2070C;
        } else if (saveKind == 2) {
            label = saveSystemDataStr;
        } else if (saveKind == 3) {
            label = saveAltTitle ? saveQuestDraftAltStr : saveQuestDraftStr;
        } else if (saveKind == 4) {
            label = saveAltTitle ? saveQuestCompleteAltStr : saveQuestCompleteStr;
        } else if (saveKind == 5) {
            label = saveAltTitle ? saveQuestIncompleteAltStr : saveQuestIncompleteStr;
        } else {
            label = saveUtilitySavedataWork.fallbackTitle;
        }
        length = 0;
        i = 0;
        if (*label != 0xFFFF) {
            do {
                u16 glyph = *label++;
                if (glyph == 0x04A7 || glyph == 0xFBE8) {
                    length = saveDetailPutKanji(length);
                } else if (glyph == 0x2122) {
                    saveUtilitySavedataWork.src[length] = 0xE2;
                    (&saveUtilitySavedataWork.src[1])[length] = 0x84;
                    (&saveUtilitySavedataWork.src[2])[length] = 0xA2;
                    length += 3;
                } else {
                    length = saveDetailPutGlyph(length, glyph);
                }
                if (++i == 16)
                    break;
            } while (*label != 0xFFFF);
        }
        saveUtilitySavedataWork.src[length] = '\0';
        strcpy(params->sfoParam.savedataTitle, (char *)saveUtilitySavedataWork.src);
        strcpy(params->sfoParam.detail, saveUtilitySavedataWork.detailText);
        params->sfoParam.parentalLevel = 5;
        params->icon0FileData.buf = saveIcon0Buf;
        params->icon0FileData.size = saveIcon0Size;
        params->icon1FileData.buf = saveIcon1Buf;
        params->icon1FileData.size = saveIcon1Size;
        params->pic1FileData.buf = savePic1Buf;
        params->pic1FileData.size = savePic1Size;
        params->icon0FileData.bufSize = saveIcon0Size;
        params->icon1FileData.bufSize = saveIcon1Size;
        params->pic1FileData.bufSize = savePic1Size;
        return;
    }

    if (mode == PSP_UTILITY_SAVEDATA_AUTOLOAD || mode == PSP_UTILITY_SAVEDATA_LISTLOAD ||
        mode == PSP_UTILITY_SAVEDATA_LOAD || mode == SCE_UTILITY_SAVEDATA_SIZES) {
        n = saveInitSlotNames();
        saveUtilitySavedataWork.saveNames[n][0] = '\0';
        params->saveNameList = saveUtilitySavedataWork.saveNames;
        if (mode == PSP_UTILITY_SAVEDATA_AUTOLOAD && (u32)(saveKind - 4) < 2)
            strcpy(params->saveName, saveUtilitySavedataWork.saveNames[saveGetSlot()]);
        params->dataBufSize = size;
        params->dataBuf = buf;
        memset(&params->sfoParam, 0, sizeof(params->sfoParam));
        if (mode == SCE_UTILITY_SAVEDATA_SIZES) {
            memset(&saveUtilitySavedataWork.freeInfo, 0, sizeof(saveUtilitySavedataWork.freeInfo));
            memset(&saveUtilitySavedataWork.dataInfo, 0, sizeof(saveUtilitySavedataWork.dataInfo));
            memcpy(saveUtilitySavedataWork.dataInfo.gameName, lit_SNPJH50329_08c14290, 10);
            params->msFree = &saveUtilitySavedataWork.freeInfo;
            memset(&saveUtilitySavedataWork.usedInfo, 0, sizeof(saveUtilitySavedataWork.usedInfo));
            params->msData = &saveUtilitySavedataWork.dataInfo;
            strcpy(saveUtilitySavedataWork.dataInfo.saveName, params->saveName);
            params->utilityData = &saveUtilitySavedataWork.usedInfo;
        }
        return;
    }

    if (mode == SCE_UTILITY_SAVEDATA_DELETE || mode == SCE_UTILITY_SAVEDATA_AUTODELETE ||
        mode == PSP_UTILITY_SAVEDATA_LISTDELETE) {
        n = saveInitSlotNames();
        params->saveNameList = saveUtilitySavedataWork.saveNames;
        saveUtilitySavedataWork.saveNames[n][0] = '\0';
    }
}
#else
INCLUDE_ASM(saveInitParam);
#endif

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

INCLUDE_DATA(saveFadeRect);
INCLUDE_DATA(lit_JtblLoadMain_08bea234);

#ifdef NON_MATCHING
/* 694 words differ: branch layout and register scheduling, duplicated memset tails, jump table belongs to the asm data unit (754 of 747 words) */
s32 saveLoadMain(saveKind_t kind)
{
    s32 fade;

    saveKind = kind;
    switch (saveMainState[0]) {
    case 0:
    default: {
        s32 icon;
        u32 *pack;

        saveWriteFlag[0] = 0;
        saveLoadFade = 0xff;
        saveLoadValid[0] = 0;
        sceGzipDecompress(sysFrameTexBuf, 0x83b00, saveGzipData, NULL);
        pack = (u32 *)sysFrameTexBuf;
        savePackData = pack;
        if (saveKind == SAVE_KIND_QM || saveKind == SAVE_KIND_QF)
            icon = 2;
        else if (saveKind == SAVE_KIND_FD)
            icon = 3;
        else
            icon = saveKind != SAVE_KIND_SYSI;
        packGetEntry(pack, icon, &saveIcon0File, &saveIcon0FileSize);
        saveIcon1FileSize = 0;
        packGetEntry(savePackData, 4, &savePic1File, savePic1FileSize);
        drawLoadPictureFile(savePackData, 1, (u32)(saveKind - SAVE_KIND_QF) < 2 ? 7 : 5);
        saveLoadTimer = 30;
        saveMainState[0] = 1;
        saveLoadSnapshot(saveKind);
        saveLoadInitList();
        fade = saveLoadFade;
        saveUpdateStatus = 0;
        break;
    }
    case 1:
        if (--saveLoadTimer == -1) {
            saveLoadFade = 0;
            saveMainState[0] = 2;
            fade = saveLoadFade;
            saveLoadAlpha = 0;
        } else {
            fade = saveLoadFade;
        }
        break;
    case 2:
        if (saveLoadAlpha >= 0xff) {
            saveUtilityState = 1;
            fade = saveLoadFade;
            saveMainState[0] = 3;
        } else {
            fade = saveLoadFade;
        }
        break;
    case 3:
        if (saveUpdateResult == 0) {
            fade = saveLoadFade;
            break;
        }
        if (saveUtilitySavedataWork.loadOk != 0) {
            if (saveLoadMagic(kind) == SAVE_DATA_MAGIC)
                goto applyData;
            saveLoadRestoreBackup();
        } else {
            if (saveUtilitySavedataWork.params.base.result == 2) {
                if (saveUtilitySavedataWork.params.abortStatus == 0) {
                    if (saveLoadMagic(kind) == SAVE_DATA_MAGIC)
                        goto applyData;
                }
            }
            saveLoadRestoreBackup();
        }
        sceKernelDelayThreadCB(200000);
        saveLoadAlpha = 0xff;
        fade = 1;
        saveLoadFade = 1;
        saveMainState[0] = 4;
        break;

applyData:
        saveApplyLoadData();
        saveLoadValid[0] = 1;
        saveLoadFade = 1;
        saveUpdateStatus = 0;
        fade = saveLoadFade;
        saveLoadAlpha = 0xff;
        saveUtilityState = 0;
        saveMainState[0] = 4;
        break;
    case 4:
        if (saveLoadAlpha <= 0) {
            s32 result;

            if ((u32)(kind - SAVE_KIND_QM) >= 3)
                saveLoadRestoreGame();
            drawFreePicture(1);
            result = (saveLoadValid[0] ^ 1) ? 2 : 1;
            saveMainState[0] = 0;
            saveUtilityState = 0;
            saveUpdateStatus = 0;
            return result;
        }
        fade = saveLoadFade;
        break;
    case 5:
        if (saveConfirmResult == 1) {
            saveLoadAlpha = 0xff;
            fade = saveConfirmResult;
            saveLoadFade = fade;
            saveMainState[0] = 4;
        } else if (saveConfirmResult == 2) {
            fade = saveLoadFade;
            saveMainState[0] = 6;
        } else {
            fade = saveLoadFade;
        }
        break;
    case 6:
        saveLoadSnapshot(kind);
        saveLoadInitList();
        saveUtilityState = 1;
        fade = saveLoadFade;
        saveMainState[0] = 3;
        break;
    }

    if (fade == 0) {
        saveLoadAlpha += 10;
        if (saveLoadAlpha >= 0xff)
            saveLoadAlpha = 0xff;
    } else if (fade == 1) {
        s32 alpha = saveLoadAlpha - 10;
        saveLoadAlpha = alpha > 0 ? alpha : 0;
    }
    if (saveMainState[0] != 0)
        drawCmdCreateSpriteRec(&saveFadeRect, ((u32)(u8)saveLoadAlpha << 24) | 0xffffff, 0.0f, 0.0f);
    return 0;
}
#else
INCLUDE_ASM(saveLoadMain);
#endif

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

#ifdef NON_MATCHING
/* 82 of 105 words differ: nonmatch 82 of 105 (74 words vs 105): 0x9CC is saveProcC.set now typed; retail takes a fresh lui per saveUtilitySavedataWork+0x9E8/0x9CC/0x9B4/0x99C (split globals gap) and orders the work and size selection as two separate if chains with duplicated saveInitParam call tails */
void saveInitAutoLoad(void)
{
    void *work;
    SceSize size;

    if ((u32)(saveKind - 3) < 3) {
        work = saveGetDataWork(saveKind);
    } else if (saveKind == 2) {
        work = &saveSysData;
    } else {
        work = &saveGameData;
    }
    if ((u32)(saveKind - 4) < 2) {
        size = saveGetBlockSize(saveKind);
    } else if (saveKind == 2) {
        size = 1032;
    } else if ((u32)(saveKind - 3) < 3) {
        size = saveGetBlockSize(saveKind);
    } else {
        size = 21340;
    }
    saveInitParam(PSP_UTILITY_SAVEDATA_AUTOLOAD, work, size);
    sceUtilitySavedataInitStart(&saveUtilitySavedataWork.params);
    saveUtilitySavedataWork.saveProcC.set(&saveUtilitySavedataWork.saveProcC, 0, saveProcWaitAutoLoad);
    saveUtilitySavedataWork.saveProcB.set(&saveUtilitySavedataWork.saveProcB, 0, saveProcAutoLoad);
    saveStatus = 3;
    saveUtilitySavedataWork.saveProc.set(&saveUtilitySavedataWork.saveProc, 1, saveProcEndSub);
}
#else
INCLUDE_ASM(saveInitAutoLoad);
#endif

INCLUDE_DATA(lit_JtblAutoLoadMain_08bea250);
INCLUDE_DATA(saveAutoLoadFade);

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
INCLUDE_DATA(lit_JtblSaveMain_08bea268);
INCLUDE_DATA(saveSaveTimer);
INCLUDE_DATA(saveSaveAlpha);
INCLUDE_DATA(saveSaveFade);

INCLUDE_ASM(saveSaveMain);
INCLUDE_ASM(saveProcListSaveRetry);
INCLUDE_ASM(saveProcConfirmListSave);
INCLUDE_ASM(saveInitAutoSave);

static inline __attribute__((always_inline)) void saveAutoSaveInitWork(void)
{
    const saveSysFlagsBlock_t *src = sysFlags.flagBlocks;
    const saveSysFlagsBlock_t *end = D_08C11568;
    saveSysFlagsBlock_t *dest = saveSysData.flagBlocks;
    saveProcFunc *slot;
    saveProcFunc *last;
    void (*set)(saveProc_t *, s32, saveProcFunc);
    saveProcFunc (*get)(saveProc_t *, s32);
    void (*clear)(saveProc_t *, s32, saveProcFunc);
    void (*setMain)(saveProc_t *, saveProcFunc);

    do {
        *dest++ = *src++;
    } while (src != end);
    set = D_08C1156C;
    get = D_08C11570;
    clear = D_08C11574;
    setMain = D_08C11578;
    saveIcon0Size = saveIcon0FileSize;
    saveIcon1Size = saveIcon1FileSize;
    saveIcon1Buf = saveIcon1File;
    savePic1Size = savePic1FileSize[0];
    savePic1Buf = savePic1File;
    saveSysData.flagTail = sysFlags.flagTail;
    saveUtilitySavedataWork.loadOk = 0;
    saveIcon0Buf = saveIcon0File;
    saveSysData.magic = SAVE_DATA_MAGIC;

    last = lit_InitAutoSaveWait_08c1157c;
    saveUtilitySavedataWork.saveProcC.set = set;
    saveUtilitySavedataWork.saveProcC.get = get;
    saveUtilitySavedataWork.saveProcC.clear = clear;
    saveUtilitySavedataWork.saveProcC.setMain = setMain;
    slot = saveUtilitySavedataWork.saveProcC.slot;
    do {
        *slot++ = NULL;
    } while (slot != last);

    last = lit_InitAutoSaveWait_08c11580;
    saveUtilitySavedataWork.saveProcB.set = set;
    saveUtilitySavedataWork.saveProcB.get = get;
    saveUtilitySavedataWork.saveProcB.clear = clear;
    saveUtilitySavedataWork.saveProcB.setMain = setMain;
    slot = saveUtilitySavedataWork.saveProcB.slot;
    do {
        *slot++ = NULL;
    } while (slot != last);

    last = lit_InitAutoSaveWait_08c11584;
    saveUtilitySavedataWork.saveProc.set = set;
    saveUtilitySavedataWork.saveProc.get = get;
    saveUtilitySavedataWork.saveProc.clear = clear;
    saveUtilitySavedataWork.saveProc.setMain = setMain;
    slot = saveUtilitySavedataWork.saveProc.slot;
    do {
        *slot++ = NULL;
    } while (slot != last);
}

INCLUDE_DATA(D_08C11568);
INCLUDE_DATA(D_08C1156C);
INCLUDE_DATA(D_08C11570);
INCLUDE_DATA(D_08C11574);
INCLUDE_DATA(D_08C11578);
INCLUDE_DATA(lit_InitAutoSaveWait_08c1157c);
INCLUDE_DATA(lit_InitAutoSaveWait_08c11580);
INCLUDE_DATA(lit_InitAutoSaveWait_08c11584);

#ifdef NON_MATCHING
/* literal-pointer loads hoist out of state loop; register allocation and dispatch layout (578 positional words differ, 573 vs 580 words) */
void saveAutoSaveWait(saveKind_t kind, s32 flag)
{
    char detail[0x180];
    u32 length;
    u32 glyph;
    const u16 *next;
    u32 state;

retry:
    memset(detail, 0, sizeof(detail));
    length = 0;
    glyph = saveDetailStr[0];
    next = &saveDetailStr[1];
    if (glyph != 0xFFFF) {
        do {
            if (glyph == 0x04A7 || glyph == 0xFBE8) {
                length = saveDetailPutKanji(length);
                if ((const void *)next == saveAutoSaveWaitEndB) {
                    saveUtilitySavedataWork.src[length] = 0;
                    goto copyDetail;
                }
                goto nextGlyph;
            }
            if (glyph == 0x2122) {
                saveUtilitySavedataWork.src[length] = 0xE2;
                (&saveUtilitySavedataWork.src[1])[length] = 0x84;
                (&saveUtilitySavedataWork.src[2])[length] = 0xA2;
                length += 3;
            } else {
                length = saveDetailPutGlyph(length, glyph);
            }
            if ((const void *)next == saveAutoSaveWaitEndB) {
                saveUtilitySavedataWork.src[length] = 0;
                goto copyDetail;
            }
        nextGlyph:
            glyph = *next++;
        } while (glyph != 0xFFFF);
    }
    saveUtilitySavedataWork.src[length] = 0;
copyDetail:
    memcpy(detail, saveUtilitySavedataWork.src, length);
    detail[length] = '\0';
    strcpy(saveUtilitySavedataWork.detailText, detail);
    saveDialogPending = 0;

waitFrame:
    sysWaitFrame(0);
    state = saveMainState[0];
    saveKind = kind;
    if (state == 4) {
        goto finish;
    }
dispatch:
    switch (state) {
    case 1:
        saveMainState[0] = 2;
        break;
    case 2:
        saveUtilityState = 1;
        saveMainState[0] = 3;
        break;
    case 3:
        if (saveUpdateResult != 0) {
            if (saveUtilitySavedataWork.params.base.result == 2 && saveUtilitySavedataWork.params.abortStatus != 0) {
                sceKernelDelayThreadCB(200000);
                saveMainState[0] = 5;
                saveConfirmResult = 0;
                saveConfirmActive = 1;
                saveConfirmMsgId = 1;
                saveConfirmText = NULL;
                saveConfirmState[0] = 0;
            } else {
                saveUtilityState = 0;
                saveUpdateStatus = 0;
                saveMainState[0] = 4;
            }
        }
        break;
    case 5:
        if (saveConfirmResult == 1) {
            saveMainState[0] = 4;
        } else if (saveConfirmResult == 2) {
            saveMainState[0] = 6;
        }
        break;
    case 6:
        saveAutoSaveInitWork();
        saveInitAutoSave();
        saveUtilityState = 1;
        saveMainState[0] = 3;
        break;
    case 100:
        saveMainState[0] = 101;
        saveUtilityState = 1;
        break;
    case 101:
        if (saveUpdateResult != 0) {
            saveInitAutoSave();
            saveMainState[0] = 1;
            saveUpdateStatus = 0;
        }
        break;
    default: {
        s32 icon;
        u32 *pack;

        saveSavePending[0] = 1;
        sceGzipDecompress(sysFrameTexBuf, 0x83B00, saveGzipData, NULL);
        pack = (u32 *)sysFrameTexBuf;
        saveUtilitySavedataWork.autoSaveFlag = 0;
        savePackData = pack;
        if (saveKind == SAVE_KIND_QM || saveKind == SAVE_KIND_QF) {
            icon = 2;
        } else if (saveKind == SAVE_KIND_FD) {
            icon = 3;
        } else {
            icon = saveKind != SAVE_KIND_SYSI;
        }
        packGetEntry(pack, icon, &saveIcon0File, &saveIcon0FileSize);
        saveIcon1FileSize = 0;
        packGetEntry(savePackData, 4, &savePic1File, savePic1FileSize);
        drawLoadPictureFile(savePackData, 1, 5);
        saveMainState[0] = 1;
        saveAutoSaveInitWork();
        saveInitSizes();
        saveMainState[0] = 100;
        saveUpdateStatus = 0;
        break;
    }
    }
    if (saveDialogPending != 0) {
        goto waitFrame;
    }
    fontDrawStr(saveAutoSaveStrTable, 83, 120, 15, 16, 0, -1, -1, 128);
    sysWaitFrame(0);
    state = saveMainState[0];
    saveKind = kind;
    if (state != 4) {
        goto dispatch;
    }

finish:
    drawFreePicture(1);
    saveMainState[0] = 0;
    saveUtilityState = 0;
    saveUpdateStatus = 0;
    if (flag != 0 && saveUtilitySavedataWork.autoSaveFlag == 1) {
        sceKernelDelayThreadCB(200000);
        saveConfirmText = saveAutoSaveWaitTable;
        saveConfirmActive = 1;
        saveConfirmMsgId = 0;
        saveConfirmState[0] = 0;
        saveConfirmResult = 0;
        do {
            sysWaitFrame(0);
        } while (saveConfirmActive != 0);
        if (saveConfirmResult == 1) {
            goto retry;
        }
    }
    saveUtilitySavedataWork.autoSaveFlag = 0;
}
#else
INCLUDE_ASM(saveAutoSaveWait);
#endif

void saveAutoSave(saveKind_t kind)
{
    saveAutoSaveWait(kind, 0);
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
INCLUDE_DATA(saveDeleteMainResult);
INCLUDE_DATA(saveDeleteTimer);
INCLUDE_DATA(saveDeleteAlpha);
INCLUDE_DATA(saveDeleteFade);
INCLUDE_DATA(saveInstallMsgResult);
INCLUDE_DATA(saveInstallMsgState);
INCLUDE_DATA(saveInstallMsg);
INCLUDE_DATA(saveInstallParam);

INCLUDE_ASM(saveDeleteMain);

INCLUDE_DATA(lit_InitSetGameDetail_08bea284);
INCLUDE_DATA(lit_InitSetGameDetail_08bea288);
INCLUDE_DATA(lit_InitSetGameDetail_08bea290);
INCLUDE_DATA(lit_InitSetGameDetail_08bea2a0);
INCLUDE_DATA(lit_InitSetGameDetail_08bea2a8);

#ifdef NON_MATCHING
/* Inlined converter block layout, global-address scheduling and register allocation differ (929 positional words differ; 903 vs 937 words). */
void saveSetGameDetail(s32 unused)
{
    u16 minuteLabel[2];
    u16 hourLabel[3];
    u16 levelLabel[4];
    u16 locationLabel[4];
    u16 timeLabel[7];
    char detail[0x180];
    s32 pos;
    s32 len;
    const char *location;
    u32 playTime;
    u32 hours;
    u32 minutes;

    sysGameWork.modeId = fldLocation.sysModeCurrent;
    memset(detail, 0, sizeof(detail));

    menuWinResetCursorRepeatProcB(saveUtilitySavedataWork.playerName);
    pos = saveDetailAppendName(detail, saveUtilitySavedataWork.playerName, 0,
                               saveUtilitySavedataWork.playerName + sizeof(saveUtilitySavedataWork.playerName));

    memcpy(levelLabel, lit_InitSetGameDetail_08bea2a8, sizeof(levelLabel));
    len = saveDetailEncodeLabel(levelLabel, levelLabel + 3);
    memcpy(detail + pos, saveUtilitySavedataWork.src, len);
    pos += len;

    len = saveDetailEncodeNumber((s8)sysGameWork.member[0].level, 2, 0);
    memcpy(detail + pos, saveUtilitySavedataWork.src, len);
    pos += len;

    memcpy(locationLabel, lit_InitSetGameDetail_08bea2a0, sizeof(locationLabel));
    detail[pos++] = '\n';
    len = saveDetailEncodeLabel(locationLabel, locationLabel + 4);
    memcpy(detail + pos, saveUtilitySavedataWork.src, len);
    pos += len;

    if (sysGameWork.modeId == 0)
        location = mapGetCurFloorName();
    else if (sysGameWork.modeId == 1)
        location = evtGetCurPlaceLongName();
    else if (sysGameWork.modeId == 3)
        location = mmpGetLocationLabel();
    else
        location = NULL;
    if (location != NULL)
        pos += saveDetailAppendName(detail + pos, (const u8 *)location, 255, NULL);

    memcpy(timeLabel, lit_InitSetGameDetail_08bea290, sizeof(timeLabel));
    detail[pos++] = '\n';
    len = saveDetailEncodeLabel(timeLabel, timeLabel + 7);
    memcpy(detail + pos, saveUtilitySavedataWork.src, len);
    pos += len;

    playTime = sysPlayTime;
    hours = playTime / 216000;
    minutes = (playTime - hours * 216000) / 3600;
    if (hours >= 1000) {
        hours = 999;
        minutes = 59;
    }
    len = saveDetailEncodeNumber(hours, 3, 0);
    memcpy(detail + pos, saveUtilitySavedataWork.src, len);
    pos += len;

    memcpy(hourLabel, lit_InitSetGameDetail_08bea288, sizeof(hourLabel));
    len = saveDetailEncodeLabel(hourLabel, hourLabel + 3);
    memcpy(detail + pos, saveUtilitySavedataWork.src, len);
    pos += len;

    len = saveDetailEncodeNumber(minutes, 2, 1);
    memcpy(detail + pos, saveUtilitySavedataWork.src, len);
    pos += len;

    memcpy(minuteLabel, lit_InitSetGameDetail_08bea284, sizeof(minuteLabel));
    len = saveDetailEncodeLabel(minuteLabel, minuteLabel + 2);
    memcpy(detail + pos, saveUtilitySavedataWork.src, len);
    pos += len;
    detail[pos++] = '\n';
    detail[pos] = '\0';
    strcpy(saveUtilitySavedataWork.detailText, detail);
}
#else
INCLUDE_ASM(saveSetGameDetail);
#endif

#ifdef NON_MATCHING
static inline __attribute__((always_inline)) u32 saveDefaultGlyph(u8 *encoded, u8 *secondByte, u32 length, u16 glyph)
{
    const char *utf8;
    char third;
    u8 first, second;
    u32 nextLength;
    u32 offset = 0;

    if (glyph != 0x8140)
        offset = glyph * 3;
    utf8 = saveUtf8Table + offset;
    third = utf8[2];
    first = utf8[0];
    second = utf8[1];
    encoded[length] = first;
    nextLength = length + 2;
    secondByte[length] = second;
    if (third != 0) {
        encoded[nextLength] = third;
        nextLength = length + 3;
    }
    return nextLength;
}

/* Glyph dispatch, UTF-8 table addressing and duplicated copy-tail scheduling differ (96 positional words; 124 vs 126 words) */
void saveSetDefaultDetail(void)
{
    char detail[0x180];
    u32 length;
    u32 nextLength;
    u16 glyph;
    const u16 *next;
    u8 *encoded = saveUtilitySavedataWork.src;
    u8 *secondByte = &saveUtilitySavedataWork.src[1];

    memset(detail, 0, sizeof(detail));
    glyph = saveDetailStr[0];
    if (glyph == 0xFFFF) {
        nextLength = 0;
        goto done;
    }
    next = &saveDetailStr[1];
    length = 0;
    goto convert;

usualGlyph:
    if (glyph == 0xFBE8)
        goto kanji;
    if (glyph == 0x2122)
        goto trademark;
    nextLength = saveDefaultGlyph(encoded, secondByte, length, glyph);
checkEnd:
    if ((const void *)next == saveAutoSaveWaitEndB)
        goto endOfLabel;
nextGlyph:
    glyph = *next++;
    if (glyph == 0xFFFF)
        goto done;
    length = nextLength;
convert:
    if (glyph != 0x04A7)
        goto usualGlyph;
kanji:
    encoded[length] = 0xE9;
    secondByte[length] = 0x96;
    (&saveUtilitySavedataWork.src[2])[length] = 0x92;
    nextLength = length + 3;
    if ((const void *)next != saveAutoSaveWaitEndB)
        goto nextGlyph;
endOfLabel:
    encoded[nextLength] = 0;
    memcpy(detail, encoded, nextLength);
    detail[nextLength] = '\0';
    strcpy(saveUtilitySavedataWork.detailText, detail);
    return;

trademark:
    encoded[length] = 0xE2;
    secondByte[length] = 0x84;
    (&saveUtilitySavedataWork.src[2])[length] = 0xA2;
    nextLength = length + 3;
    goto checkEnd;

done:
    encoded[nextLength] = 0;
    memcpy(detail, encoded, nextLength);
    detail[nextLength] = '\0';
    strcpy(saveUtilitySavedataWork.detailText, detail);
}
#else
INCLUDE_ASM(saveSetDefaultDetail);
#endif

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

INCLUDE_DATA(lit_SINST_08c142f8);

INCLUDE_ASM(saveStartInstall);
INCLUDE_DATA(saveInstallMesAbortConfirm);
INCLUDE_DATA(saveInstallMesSleepAbort);
INCLUDE_DATA(saveInstallMesAborted);
INCLUDE_DATA(saveInstallMesDone);
INCLUDE_DATA(saveInstallMesRetry);
INCLUDE_DATA(saveStartInstallBufC);
INCLUDE_DATA(saveStartInstallBufD);
INCLUDE_DATA(saveTitleStr);
INCLUDE_DATA(saveConfirmDialogTable);
INCLUDE_DATA(saveStartInstallEndBUnused);
INCLUDE_DATA(saveStartInstallEndD);
INCLUDE_DATA(saveStartInstallBuf);
INCLUDE_DATA(saveStartInstallBufUnused);
INCLUDE_DATA(saveStartInstallBufUnusedB);
INCLUDE_DATA(saveInitParamBuf);
INCLUDE_DATA(saveConfirmDialogTable_1);
INCLUDE_DATA(saveConfirmDialogTable_0);
INCLUDE_DATA(saveDetailStr);
INCLUDE_DATA(saveDigitTable);
INCLUDE_DATA(saveUtf8Table);
INCLUDE_DATA(D_08C1A7A9);
INCLUDE_DATA(saveAutoSaveWaitEndB);
INCLUDE_DATA(saveAutoSaveWaitEndBUnused);
INCLUDE_DATA(saveAsciiTable);
INCLUDE_DATA(saveDeleteSuspendMes);
INCLUDE_DATA(saveAutoSaveStrTable);
INCLUDE_DATA(saveStatus);
INCLUDE_DATA(saveQuestIncompleteStr);
INCLUDE_DATA(saveQuestIncompleteAltStr);
INCLUDE_DATA(saveQuestCompleteStr);
INCLUDE_DATA(saveQuestCompleteAltStr);
INCLUDE_DATA(saveQuestDraftStr);
INCLUDE_DATA(saveQuestDraftAltStr);
INCLUDE_DATA(saveSystemDataStr);
INCLUDE_DATA(D_08C2070C);
INCLUDE_DATA(D_08C20718);
INCLUDE_DATA(saveMesInstallLoadFailed);
INCLUDE_DATA(saveMesParentalLock);
INCLUDE_DATA(qstMesSomeCorrupt);
INCLUDE_DATA(qstMesAllCorrupt);
INCLUDE_DATA(qstMesNoData);
INCLUDE_DATA(qstMesNoMemoryStick);
INCLUDE_DATA(saveAutoSaveWaitTable);
INCLUDE_DATA(saveMesInstallNoSpace);
INCLUDE_DATA(saveMesSaveNoSpace);
INCLUDE_DATA(saveMesSaveSleepFailed);
INCLUDE_DATA(saveCodeMapTable);
INCLUDE_DATA(D_08C20EC4);
INCLUDE_DATA(saveCodeMapTableUnused);
INCLUDE_DATA(saveInstallBuf);
INCLUDE_DATA(saveUtilitySavedataWork);
INCLUDE_DATA(D_08CCA89C);
INCLUDE_DATA(D_08CCC579);
INCLUDE_DATA(saveWriteBuf);
INCLUDE_DATA(D_08CD34A4);
INCLUDE_DATA(D_08CDC800);
INCLUDE_DATA(saveSysData);
INCLUDE_DATA(saveGameData);

INCLUDE_ASM(saveInstallUpdate);
