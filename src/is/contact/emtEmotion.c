#include "common.h"
#include "battle/btlAct.h"
#include "battle/frmForm.h"
#include "contact/emtEmotion.h"
#include "section/bss_0001.h"

INCLUDE_ASM(emtInitTaskPool);

#ifdef NON_MATCHING
/* 4 of 4 words differ: nonmatch 4: retail has a dead lw of emtTaskSpeed into v0 before the sw (a read with no use, not written in C without a dummy); header is s32[1], wrote [0] */
void emtSetTaskSpeed(s32 speed)
{
    emtTaskSpeed[0] = speed;
}
#else
INCLUDE_ASM(emtSetTaskSpeed);
#endif

INCLUDE_ASM(emtAddTask);
INCLUDE_ASM(emtUpdateTasks);

void emtUpdateTasksNop(void)
{
}

void emtClearTaskPoolPreNop(void)
{
}

s32 emtUpdateTasksRet0(void)
{
    return 0;
}

void emtUpdateTasksNopB(void)
{
}

#ifdef NON_MATCHING
/* 2 of 18 words differ: gap closed; only diff: &emtTaskPool[8] vs retail emtTaskSpeed, same address 0x08CFCAA0 (check compares names); likely prx match */
void emtClearTaskPool(void)
{
    emtTask_t *task;

    emtTaskSpeed[0] = 1;
    for (task = emtTaskPool; task != &emtTaskPool[8]; task++) {
        task->next = NULL;
        task->prev = NULL;
        task->done = 0;
        task->type = 0;
        task->timer = 0;
    }
    comTaskList = NULL;
}
#else
INCLUDE_ASM(emtClearTaskPool);
#endif

INCLUDE_ASM(emtFreeTasks);
INCLUDE_ASM(emtCheckTasksActive);
INCLUDE_ASM(emtClearEmotions);
INCLUDE_ASM(emtAddEmotion);
INCLUDE_ASM(emtGetEmotion);

void emtGetEmotionNop(void)
{
}

s32 emtGetEmotionRet0(void)
{
    return 0;
}

void emtGetEmotionRatioPreNop(void)
{
}

INCLUDE_ASM(emtGetEmotionRatio);
INCLUDE_ASM(emtGetEmotionMax);
INCLUDE_ASM(emtInitEmotions);

void emtInitEmotionsNop(void)
{
}

INCLUDE_ASM(emtOpenMes);
INCLUDE_ASM(emtCloseFaceWindow);
INCLUDE_ASM(emtShowFaceWindow);

s32 emtGetReaction(void)
{
    return emtReaction;
}

INCLUDE_ASM(emtSetMesKeyFlags);
INCLUDE_ASM(emtCloseMes);
INCLUDE_ASM(emtUpdateMesWindow);
INCLUDE_ASM(emtSetThresholdTable);
INCLUDE_ASM(emtCallBtlFunc);

void emtCallBtlFuncNop(s32 a1)
{
}

s32 emtEnableInFlag(void)
{
    return btlHideTextWork(1);
}

void emtCloseHelpWindow(void)
{
}

INCLUDE_ASM(emtInitStage);
INCLUDE_ASM(emtUpdateSpot);
INCLUDE_ASM(emtSetSpotSpeed);

void emtOpenHelpWindow(void)
{
    frmClearEnableMap();
}

INCLUDE_ASM(func_0897D8E0);
INCLUDE_ASM(emtFindFreePos);
INCLUDE_ASM(emtGetCirclePos);
INCLUDE_ASM(emtGetStageOffset);
INCLUDE_ASM(emtAddDirOffset);
INCLUDE_ASM(emtGetStageCenter);
INCLUDE_ASM(emtGetStageDir);
INCLUDE_ASM(emtConvertDir);
INCLUDE_ASM(func_0897DDE8);
INCLUDE_ASM(func_0897DE28);
INCLUDE_ASM(emtCreateSpotModels);
INCLUDE_ASM(emtUpdateSpotModels);
INCLUDE_ASM(emtFreeSpotModels);
INCLUDE_ASM(emtGetStagePos);
INCLUDE_ASM(emtFreeSpots);
INCLUDE_ASM(emtSetStageMatrix);
INCLUDE_ASM(emtSetFSpot);
INCLUDE_ASM(emtSetESpot);

void emtResetCameraSpeed(void)
{
    emtCameraSpeed = 1;
}

INCLUDE_ASM(emtMoveCamera);

s32 emtSetCameraSpeed(s32 speed)
{
    s32 old = emtCameraSpeed;

    emtCameraSpeed = speed;
    return old;
}

INCLUDE_ASM(emtGetItemParam);

void emtGetItemParamNop(void)
{
}

s32 emtGetItemParamRet0(void)
{
    return 0;
}

void emtFindPartyCasePreNop(void)
{
}

INCLUDE_ASM(emtFindPartyCase);
