#include "common.h"
#include "menu/menuCommon.h"
#include "quest/qstDraw.h"
#include "section/bss_0001.h"

INCLUDE_ASM(qstOverviewDrawMap);
INCLUDE_ASM(qstDrawSceneNameSprite);
INCLUDE_ASM(qstSceneDrawDraw);
INCLUDE_ASM(qstDrawSceneName);
INCLUDE_ASM(qstDrawNpcList);
INCLUDE_ASM(qstDrawPosPanel);

void qstResetSceneBlink(void)
{
    qstSceneBlinkTimer = 0;
    qstSceneBlinkOn = 0;
}

INCLUDE_ASM(qstResetSceneHover);

s32 qstGetItemSceneAllowed(void)
{
    return qstItemSceneAllowed;
}

INCLUDE_ASM(qstDrawEventListFrame);
INCLUDE_ASM(qstDrawDecimal);
INCLUDE_ASM(qstDrawSceneHelp);
INCLUDE_ASM(qstDrawIcon);
INCLUDE_ASM(qstDrawSceneIcon);
INCLUDE_ASM(qstCountSlots);
INCLUDE_ASM(qstCountSlotValues);
INCLUDE_ASM(qstSetSlotValue);
INCLUDE_ASM(qstGetSlotValue);
INCLUDE_ASM(qstSumSlotValues);
INCLUDE_ASM(qstGetEntry);

void *qstGetCurEntry(void)
{
    return qstCurEntry;
}

INCLUDE_ASM(qstDeletePhase);
INCLUDE_ASM(qstCheckPanelIdle);
INCLUDE_ASM(qstGetMapRoomName);
INCLUDE_ASM(qstGetDirName);
INCLUDE_ASM(qstGetSpeakerBuf);
INCLUDE_ASM(qstGetTextBuf);
INCLUDE_ASM(qstCheckHasEndScene);
INCLUDE_ASM(qstBuildSaveData);
INCLUDE_ASM(qstCalcPrice);
INCLUDE_ASM(qstCalcLevel);
INCLUDE_ASM(qstCountItemScenes);
INCLUDE_ASM(qstFlashHelpBar);

s32 qstFlashValue(s32 *value)
{
    s32 result;

    result = menuRunFlashSync((menuRunFlashSyncWork_t *)value);
    *value = 0;
    return result;
}

INCLUDE_ASM(qstFreeStartImage);
INCLUDE_ASM(qstFormatNumber);
INCLUDE_ASM(qstLoadPhaseImages);
INCLUDE_ASM(qstLoadRoomImages);
INCLUDE_ASM(qstInitNpcList);
INCLUDE_ASM(qstSelectEntry);
INCLUDE_ASM(qstClearSlots);
INCLUDE_ASM(qstClearEntries);
INCLUDE_ASM(qstFreeRoomImages);
INCLUDE_ASM(qstUpdateItemSceneAllowed);
INCLUDE_ASM(qstDrawSceneSummary);
INCLUDE_ASM(qstDrawSceneDetail);
INCLUDE_ASM(qstDrawTriggerPanel);
INCLUDE_ASM(qstDrawNpcCount);
INCLUDE_ASM(qstDrawStartPanel);
INCLUDE_ASM(qstDrawPhasePanels);
INCLUDE_ASM(qstDrawPhaseTitle);
INCLUDE_ASM(qstDrawEventSummary);
INCLUDE_ASM(qstDrawSceneList);
INCLUDE_ASM(qstDrawSpriteDecimal);
INCLUDE_ASM(qstDrawSpriteFraction);
INCLUDE_ASM(qstDrawSpriteNumUnit);
INCLUDE_ASM(qstGetWork);
