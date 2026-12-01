#include "common.h"
#include "field/fldQuest.h"
#include "section/bss_0001.h"

INCLUDE_ASM(fldParseQuestChunks);
INCLUDE_ASM(fldRestoreReturnLocation);

void mapRequestReload()
{
  fldLocation.evtMesArg = 1;
}

INCLUDE_ASM(fldSetupQuestPackUpdate);

u16 fldGetReturnMapFloor(void)
{
    return fldReturnMapFloor[0];
}

btlEcmWorkScrBuf_t *fldGetQuestPack(void)
{
    return utlZallocWork;
}

INCLUDE_ASM(fldGetQuestPackSet);
INCLUDE_ASM(fldCheckQuestReturn);

fldGetQuestDataWork_t *fldGetQuestData(void)
{
    return &utlDataWork;
}

s32 fldGetQuestId(void)
{
    return fldQuestId;
}

INCLUDE_ASM(fldStoreReturnPos);
INCLUDE_ASM(fldGetQuestChunkMapFloorCalc);

s32 *fldGetQuestChunkMapFloor(void)
{
    return &fldQuestChunkMapFloor;
}

INCLUDE_ASM(fldFindQuestChunkValue);

s32 qstGetBgmId(void)
{
    return qstBgmId;
}

INCLUDE_ASM(fldCheckQuestBattleChunk);
INCLUDE_ASM(fldFreeStartEvent);
INCLUDE_ASM(fldFreeStartEventProc);
INCLUDE_ASM(fldSetupQuestPackBuild);
INCLUDE_ASM(fldLoadQuest);
INCLUDE_ASM(fldSetupQuestPack);
INCLUDE_ASM(sysReturnToField);
INCLUDE_ASM(fldSetReturnLocation);
INCLUDE_ASM(fldStartQuest);
INCLUDE_ASM(fldInitQuest);
INCLUDE_ASM(fldReloadQuest);
