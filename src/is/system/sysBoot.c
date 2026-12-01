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
INCLUDE_ASM(fileBnpLoadWait);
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

INCLUDE_ASM(sysCheckSysFlag1);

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
INCLUDE_ASM(sysSetSysFlag2);
INCLUDE_ASM(sysSetSysFlag3);
INCLUDE_ASM(sysClearSysFlag2);
INCLUDE_ASM(sysClearSysFlag3);
INCLUDE_ASM(sysClearMusicFlag);

s32 sysClearMusicFlagGetValue()
{
  return sysClearMusicFlagValue;
}

INCLUDE_ASM(sysGetConfig);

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
