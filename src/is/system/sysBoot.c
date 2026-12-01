#include "common.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"

INCLUDE_ASM(fileBnpUnpack);

#ifdef NON_MATCHING
/* 1 of 30 words differ: only lui/lo addend words differ (6), instruction stream same; symbols placement */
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
#else
INCLUDE_ASM(fileBnpUpdateUnpackLoad);
#endif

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
INCLUDE_ASM(fileBnpStartLoad);
INCLUDE_ASM(fileBnpStartLoadAt);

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
INCLUDE_ASM(fileBnpUpdateLoad);
INCLUDE_ASM(fileBnpUpdateLoadCheck);
INCLUDE_ASM(fileBnpLoadWait_0);
INCLUDE_ASM(fileBnpUpdateLoad_0);
INCLUDE_ASM(fileBnpUpdateLoad_1);
INCLUDE_ASM(sysCheckMusicFlag);
INCLUDE_ASM(sysSetMusicFlag);
INCLUDE_ASM(sysReopenPack);

s32 sysReopenPackRet0(void)
{
    return 0;
}

void sysSetImageFlag(s32 id)
{
  sysFlags[id / 8] |= 1 << (id % 8);
}

INCLUDE_ASM(sysGameInitWorkDefaultsInit);
INCLUDE_ASM(sysGameInitWorkDefaults);
INCLUDE_ASM(sysBootDrawSaveText);
INCLUDE_ASM(sysBootShowAutoSaveText);

void sysBootHideSaveText(void)
{
    sysCallbackRemove(sysBootDrawSaveText);
}

s32 sysCheckImageFlag(s32 id)
{
  return (u8)sysFlags[id / 8] & (1 << (id % 8));
}

s32 sysCheckSysFlag1(s32 id)
{
  return (u8)sysFlags[0x80 + id / 8] & (1 << (id % 8));
}

void sysSetSysFlag1(s32 id)
{
  sysFlags[id / 8 + 128] |= 1 << (id % 8);
}

void sysClearImageFlag(s32 id)
{
  sysFlags[id / 8] &= ~(1 << (id % 8));
}

void sysClearSysFlag1(s32 id)
{
  sysFlags[id / 8 + 128] &= ~(1 << (id % 8));
}

INCLUDE_ASM(sysCheckSysFlag2);
INCLUDE_ASM(sysCheckSysFlag3);

#ifdef NON_MATCHING
/* 15 of 18 words differ: sysFlags[0x100 + id/8] |= and = forms tried; 19 words vs 18, lui scheduled after the sra. Sibling sysCheckSysFlag1 matches with offset 0x80 */
void sysSetSysFlag2(s32 id)
{
  sysFlags[0x100 + id / 8] = sysFlags[0x100 + id / 8] | (1 << (id % 8));
}
#else
INCLUDE_ASM(sysSetSysFlag2);
#endif

#ifdef NON_MATCHING
/* 3 of 19 words differ: 3 words differ: asm adds 0x80 to the index then loads at +0x100; folded constant 0x180 gives addiu 384 (not 128), pointer and local forms tried */
void sysSetSysFlag3(s32 id)
{
  sysFlags[0x180 + id / 8] |= 1 << (id % 8);
}
#else
INCLUDE_ASM(sysSetSysFlag3);
#endif

#ifdef NON_MATCHING
/* 17 of 19 words differ: 17 words differ: the compiler schedules the sign and shift code (sra, movz) before the lui; the read-modify-write forms (&=, = a & b) gave the same order. Check forms match (sysCheckSysFlag1 at 0x80) so the store path is the cause */
void sysClearSysFlag2(s32 id)
{
  sysFlags[0x100 + id / 8] = sysFlags[0x100 + id / 8] & ~(1 << (id % 8));
}
#else
INCLUDE_ASM(sysClearSysFlag2);
#endif

#ifdef NON_MATCHING
/* 3 of 20 words differ: 3 words differ: asm is index id/8+0x80 with the load at +0x100; 0x180 folds to addiu 384. Same as sysSetSysFlag3 */
void sysClearSysFlag3(s32 id)
{
  sysFlags[0x180 + id / 8] &= ~(1 << (id % 8));
}
#else
INCLUDE_ASM(sysClearSysFlag3);
#endif

INCLUDE_ASM(sysClearMusicFlag);

s32 sysClearMusicFlagGetValue()
{
  return sysClearMusicFlagValue;
}

#ifdef NON_MATCHING
/* 1 of 54 words differ: only the switch jump table reloc (lit_JtblGetConfig vs .rodata): needs sysBoot as a data unit */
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
#else
INCLUDE_ASM(sysGetConfig);
#endif

void sysSetDifficulty(s32 a1)
{
    sysDifficulty = a1;
}

INCLUDE_ASM(sysScaleMovieSize);
INCLUDE_ASM(sysScaleByDifficulty);
INCLUDE_ASM(sysModeNewGame);
INCLUDE_ASM(sysGameResetState);
INCLUDE_ASM(sysGameMainLoop);
INCLUDE_ASM(sysTaskBoot);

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
