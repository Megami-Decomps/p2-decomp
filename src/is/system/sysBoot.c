#include "common.h"
#include "battle/btlPreload.h"
#include "casino/bngBingo.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldQuest.h"
#include "lib/libc/libc.h"
#include "movie/movPlayer.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"
#include "title/ttlScreen.h"

INCLUDE_DATA(lit_InitBnpUnpack_08c11ab0);

INCLUDE_ASM(fileBnpUnpack);

INCLUDE_DATA(fileBnpLoading);
INCLUDE_DATA(fileBnpUnpackFlag);
INCLUDE_DATA(fileBnpUnpackPtrs);
INCLUDE_DATA(D_08CE51A4);
INCLUDE_DATA(fileBnpEntrySizeTable);
INCLUDE_DATA(D_08CE51D8);
INCLUDE_DATA(fileBnpEntryTable);
INCLUDE_DATA(fileBnpUnpackIndex);
INCLUDE_DATA(fileBnpCurList);
INCLUDE_DATA(fileBnpStartLoadPackedValueC);
INCLUDE_DATA(fileBnpStartLoadPackedValueD);
INCLUDE_DATA(fileBnpRestSize);
INCLUDE_DATA(fileBnpHeadSize);
INCLUDE_DATA(fileBnpLoadBuf);
INCLUDE_DATA(fileBnpUnpackIdBuf);
INCLUDE_DATA(fileBnpFileId);

void fileBnpUpdateUnpackLoad(void)
{
    if (fileGetBnpBusy()
        && fileBnpLoading
        && fileUpdateLoadByIdAlloc(fileBnpFileId, (void **)&fileBnpUnpackIdBuf, &fileBnpLoadBuf,
                                   fileBnpHeadSize, fileBnpRestSize) == 1) {
        fileSetBnpBusy(0);
        fileBnpUnpack();
    }
}

s32 fileGetBnpUnpackFlag(void)
{
    return fileBnpUnpackFlag;
}

void *fileBnpGetEntry(s32 index)
{
    return fileBnpEntryTable[index];
}

void fileBnpFreeEntry(s32 index)
{
  void **v1;
  v1 = (void **)&fileBnpEntryTable[index];
  if (*v1)
  {
    sysMemFree(*v1);
    *v1 = NULL;
  }
}

s32 fileBnpGetEntrySize(s32 index)
{
    return fileBnpEntrySizeTable[index];
}

s32 fileGetBnpUnpackPtr(s32 a1)
{
    return fileBnpUnpackPtrs[a1];
}

INCLUDE_ASM(fileBnpStartLoadPacked);
INCLUDE_ASM(fileBnpFreeAllEntries);
INCLUDE_ASM(fileBnpStartLoadWithFunc);
INCLUDE_ASM(fileBnpStartLoadAlloc);

#ifdef NON_MATCHING
/* 14 real diffs: saved-register allocation and initialization-store scheduling */
void fileBnpStartLoad(s32 fileId, s16 *entry, fileBnpCallback_t callback)
{
    s16 index = entry[0];
    s32 rest = entry[2];
    s32 head = (u16)entry[1];
    fileBnpLoad_t *work = &fileBnpUnpackFunc;

    fileBnpStartLoadPackedValueC = entry[3];
    fileBnpCurList = NULL;
    j_memset(work, 0, sizeof(*work));
    work->count = 1;
    fileBnpStartLoadPackedValueD = fileBnpLoading = 1;
    fileBnpFileId = fileId;
    work->callback = callback;
    work->field_1c = 0;
    fileBnpUnpackFlag = 0;
    fileBnpHeadSize = head << 11;
    fileBnpRestSize = (u32)rest << 11;
    fileBnpUnpackIndex = index;
    fileBnpUnpackIdBuf = NULL;
    fileUpdateLoadByIdAlloc(fileId, &fileBnpUnpackIdBuf, &fileBnpLoadBuf,
                            fileBnpHeadSize, fileBnpRestSize);
    fileSetBnpBusy(1);
}
#else
INCLUDE_ASM(fileBnpStartLoad);
#endif

#ifdef NON_MATCHING
/* 14 real diffs: saved-register allocation and initialization-store scheduling */
void fileBnpStartLoadAt(s32 fileId, s16 *entry, fileBnpCallback_t callback, s32 offset)
{
    fileBnpLoad_t *work = &fileBnpUnpackFunc;
    u32 head = (u16)entry[1] + (u32)offset;
    s32 rest = entry[2];
    s16 index = entry[0];

    fileBnpStartLoadPackedValueC = entry[3];
    fileBnpCurList = NULL;
    j_memset(work, 0, sizeof(*work));
    work->count = 1;
    fileBnpStartLoadPackedValueD = fileBnpLoading = 1;
    fileBnpUnpackIndex = index;
    work->callback = callback;
    fileBnpFileId = fileId;
    work->field_1c = 0;
    fileBnpUnpackFlag = 0;
    fileBnpHeadSize = head << 11;
    fileBnpRestSize = (u32)rest << 11;
    fileBnpUnpackIdBuf = NULL;
    fileUpdateLoadByIdAlloc(fileId, &fileBnpUnpackIdBuf, &fileBnpLoadBuf,
                            fileBnpHeadSize, fileBnpRestSize);
    fileSetBnpBusy(1);
}
#else
INCLUDE_ASM(fileBnpStartLoadAt);
#endif

void fileBnpLoadWait(void)
{
    do {
        while (1) {
            sysWaitFrame(0);
            if (fileGetBnpBusy()) {
                if (fileBnpLoading
                    && fileUpdateLoadByIdAlloc(fileBnpFileId, (void **)&fileBnpUnpackIdBuf, &fileBnpLoadBuf,
                                               fileBnpHeadSize, fileBnpRestSize) == 1) {
                    break;
                }
            }
            if (!fileGetBnpBusy()) {
                return;
            }
        }
        fileSetBnpBusy(0);
        fileBnpUnpack();
    } while (fileGetBnpBusy());
}

INCLUDE_ASM(fileBnpWaitUnpackLoad);

void fileBnpUpdateLoad(void)
{
    if (fileGetBnpBusy() && fileBnpLoading &&
        fileUpdateLoadByIdAlloc(fileBnpFileId, (void **)&fileBnpUnpackIdBuf, &fileBnpLoadBuf, fileBnpHeadSize, fileBnpRestSize) == 1) {
        fileSetBnpBusy(0);
        fileBnpUnpack();
    }
}

INCLUDE_ASM(fileBnpUpdateLoadCheck);
INCLUDE_ASM(fileBnpLoadWait_0);
INCLUDE_ASM(fileBnpUpdateLoad_0);
INCLUDE_ASM(fileBnpUpdateLoad_1);
INCLUDE_ASM(sysCheckMusicFlag);
INCLUDE_ASM(sysSetMusicFlag);

void sysReopenPack(void)
{
    s32 failed;

    failed = cpkReopenPack();
    if (!sysGameWork.installed) {
        if (!failed) {
            fileClearPackErrorReq();
        }
    }
    if ((!sysGameWork.installed && failed) || fileGetPackErrorReq()) {
        saveRequestMsgDialog(0xFF01);
        do {
            sysWaitFrame(0);
        } while (saveMsgDialogActive);
        sysGameWork.installed = 1;
        fileClearPackErrorReq();
        sysReopenPackSet();
    }
    if (sysGameWork.installed == 1) {
        cpkOpenPackProc();
    }
}

s32 sysReopenPackRet0(void)
{
    return 0;
}

void sysSetImageFlag(s32 id)
{
  sysFlags.data[id / 8] |= 1 << (id % 8);
}

INCLUDE_ASM(sysGameInitWorkDefaultsInit);
INCLUDE_ASM(sysGameInitWorkDefaults);

INCLUDE_DATA(sysBootSaveText);

void sysBootDrawSaveText(void)
{
    saveDrawText(sysBootSaveText, sysBootSaveTextX, sysBootSaveTextY);
}

INCLUDE_ASM(sysBootShowAutoSaveText);

void sysBootHideSaveText(void)
{
    sysCallbackRemove(sysBootDrawSaveText);
}

s32 sysCheckImageFlag(s32 id)
{
  return sysFlags.data[id / 8] & (1 << (id % 8));
}

s32 sysCheckSysFlag1(s32 id)
{
  return sysFlags.data[0x80 + id / 8] & (1 << (id % 8));
}

void sysSetSysFlag1(s32 id)
{
  sysFlags.data[id / 8 + 128] |= 1 << (id % 8);
}

void sysClearImageFlag(s32 id)
{
  sysFlags.data[id / 8] &= ~(1 << (id % 8));
}

void sysClearSysFlag1(s32 id)
{
  sysFlags.data[id / 8 + 128] &= ~(1 << (id % 8));
}

INCLUDE_ASM(sysCheckSysFlag2);
INCLUDE_ASM(sysCheckSysFlag3);

#ifdef NON_MATCHING
/* 15 of 18 words differ: sysFlags.data[0x100 + id/8] |= and = forms tried; 19 words vs 18, lui scheduled after the sra. Sibling sysCheckSysFlag1 matches with offset 0x80 */
void sysSetSysFlag2(s32 id)
{
  sysFlags.data[0x100 + id / 8] = sysFlags.data[0x100 + id / 8] | (1 << (id % 8));
}
#else
INCLUDE_ASM(sysSetSysFlag2);
#endif

void sysSetSysFlag3(s32 id)
{
    sysFlags.systemFlags23[0x80 + id / 8] |= 1 << (id % 8);
}

#ifdef NON_MATCHING
/* 17 of 19 words differ: 17 words differ: the compiler schedules the sign and shift code (sra, movz) before the lui; the read-modify-write forms (&=, = a & b) gave the same order. Check forms match (sysCheckSysFlag1 at 0x80) so the store path is the cause */
void sysClearSysFlag2(s32 id)
{
  sysFlags.data[0x100 + id / 8] = sysFlags.data[0x100 + id / 8] & ~(1 << (id % 8));
}
#else
INCLUDE_ASM(sysClearSysFlag2);
#endif

void sysClearSysFlag3(s32 id)
{
    sysFlags.systemFlags23[0x80 + id / 8] &= ~(1 << (id % 8));
}

INCLUDE_ASM(sysClearMusicFlag);

s32 sysClearMusicFlagGetValue()
{
  return sysClearMusicFlagValue;
}

s32 sysGetConfig(s32 opt)
{
    switch (opt) {
    case 0:
        return sysGameWork.mesMode;
    case 1:
        return sysGameWork.savedConfig;
    case 2:
        return sysGameWork.bgmVolume;
    case 3:
        return sysGameWork.seVolume;
    case 4:
        return sysGameWork.streamVolume;
    case 5:
        return sysGameWork.cursorReset;
    case 6:
        return sysGameWork.skipCutIn;
    case 7:
        return sysGameWork.cameraInvert;
    case 8:
        return sysGameWork.menuState;
    case 9:
        return sysGameWork.subCursor;
    case 10:
        return sysGameWork.installed;
    }
    return 0;
}

INCLUDE_DATA(sysDifficulty);
INCLUDE_DATA(sysBootSaveTextY);
INCLUDE_DATA(sysBootSaveTextX);

void sysSetDifficulty(s32 a1)
{
    sysDifficulty = a1;
}

void sysScaleMovieSize(u32 *a1, u32 *a2)
{
    if (*a1 == 320 && *a2 == 240) {
        if (sysGameWork.menuState == 1) {
            *a1 = 352;
            *a2 = 272;
        } else if (sysGameWork.menuState == 2) {
            *a1 = 480;
            *a2 = 360;
        }
    }
}

INCLUDE_ASM(sysScaleByDifficulty);
INCLUDE_ASM(sysModeNewGame);
INCLUDE_ASM(sysGameResetState);
INCLUDE_DATA(sysGameLoopFlag);
INCLUDE_DATA(sysModeRequestCur);
INCLUDE_DATA(lit_F320_08c11ab4);
INCLUDE_DATA(lit_F480_08c11ab8);
INCLUDE_DATA(lit_F360_08c11abc);
INCLUDE_DATA(lit_F240_08c11ac0);
INCLUDE_DATA(lit_F352_08c11ac4);
INCLUDE_DATA(lit_F272_08c11ac8);
INCLUDE_DATA(lit_InitGameMainLoop_08c11acc);

INCLUDE_ASM(sysGameMainLoop);

INCLUDE_DATA(sysTaskBootTextTable);
INCLUDE_DATA(ttlMovieTable);
INCLUDE_DATA(sysTaskBootMesAutoSave);
INCLUDE_DATA(sysModeTable);
INCLUDE_DATA(stsPersonaPersonality);

void sysTaskBoot(void)
{
    s32 main;
    s32 i;
    s32 n;

    do {
        sysWaitFrame(0);
        main = saveAutoLoadMain(SAVE_KIND_SYSI, 0);
    } while (!main);
    sysBootSaveText = sysTaskBootMesAutoSave;
    sysBootSaveTextX = 48;
    sysBootSaveTextY = 101;
    sysCallbackAdd(sysBootDrawSaveText, 0);
    for (i = 0; i < 150; i++) {
        sysWaitFrame(0);
    }
    sysCallbackRemove(sysBootDrawSaveText);
    if (main != 1) {
        memset(&sysFlags, 0, 0x408);
        sysFlags.data[0] |= 1;
        sysFlags.data[2] |= 8;
    }
    sysWaitFrame(0);
    drawFadeInBlack(16);
    drawFadeWait();
    n = 30;
    if (main == 1) {
        do {
            sysWaitFrame(0);
            n--;
            saveDrawText(sysTaskBootTextTable, 128, 128);
        } while (n);
    }
    drawFadeOutBlack(16);
    drawFadeWait();
    sysWaitFrame(0);
    fldLocation.sysModeTitleFlagD = 0;
    sysTaskSetMain(sysGameMainLoop);
}

void sysTaskBootNop(void)
{
}

void sysTaskBootNopB(void)
{
}

void sysTaskBootNopC(void)
{
}

void sysTaskBootNopD(void)
{
}

void sysTaskBootNopE(void)
{
}

INCLUDE_ASM(fileBnpWaitLoad);

void sysTaskBootNopF(void)
{
}

void sysTaskBootNopG(void)
{
}

void sysTaskBootNopH(void)
{
}

void sysTaskBootNopI(void)
{
}

void sysTaskBootNopJ(void)
{
}

void sysTaskBootNopK(void)
{
}

void sysTaskBootNopL(void)
{
}

void sysTaskBootNopM(void)
{
}

void sysTaskBootNopN(void)
{
}

void sysTaskBootNopO(void)
{
}

void sysTaskBootNopP(void)
{
}

void sysTaskBootNopQ(void)
{
}

void sysTaskBootNopR(s32 a1, s32 a2)
{
}
