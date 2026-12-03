#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlMain.h"
#include "encount/encRoll.h"
#include "menu/menuCommon.h"
#include "menu/menuWin.h"
#include "quest/qstDraw.h"
#include "quest/qstEditor.h"
#include "quest/qstScreen.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"
#include "system/sysMain.h"

static inline s16 qstScenePanelX(void)
{
    return qstSceneTypePanel.x >> 16;
}
static inline s16 qstScenePanelY(void)
{
    return qstSceneTypePanel.y >> 16;
}
static inline s16 qstScenePanelAlpha(void)
{
    return qstSceneTypePanel.alpha >> 16;
}

INCLUDE_ASM(qstPhaseListUpdate);
INCLUDE_ASM(qstPhaseListRunWidgets);
INCLUDE_ASM(qstPhaseListResumeInit);
INCLUDE_ASM(qstPhaseListStartSlide);
INCLUDE_ASM(qstPhaseListSelectUpdate);

void j_qstResetMovesB(void)
{
    qstResetMoves();
}

void qstPhaseListCreateUpdate(void)
{
    qstNextScreen = 6;
}

void j_qstResetMovesC(void)
{
    qstResetMoves();
}

void qstPhaseListEditUpdate(void)
{
    qstNextScreen = 7;
}

INCLUDE_ASM(qstPhaseListCopyInit);
INCLUDE_ASM(qstPhaseListUpdateCopyPanels);
INCLUDE_ASM(qstPhaseListDeleteInit);
INCLUDE_ASM(qstPhaseListUpdateDeleteTimer);
INCLUDE_ASM(qstPhaseListSaveInit);

void qstPhaseListExitInit(void)
{
    qstResetMoves();
}

void qstPhaseListExitUpdate(void)
{
    qstNextScreen = 2;
}

INCLUDE_ASM(qstPhaseListResetPanels);

#ifdef NON_MATCHING
/* 2 of 29 words differ: gap closed; code matches, only the loop end reloc differs: qstPhaseListPanels+0x68 vs qstCursorFlash (same address, byte-equal after link) */
s32 qstPhaseListUpdatePanels(void)
{
    s32 moving = menuMoveUpdate(5, &qstPhaseListTitlePanel);
    s32 i;

    for (i = 0; i < 2; i++) {
        moving |= menuMoveUpdate(5, &qstPhaseListPanels[i]);
    }
    qstPhaseListPanelsMoving = moving;
    return moving;
}
#else
INCLUDE_ASM(qstPhaseListUpdatePanels);
#endif

INCLUDE_ASM(qstPhaseListUpdateSlide);
INCLUDE_ASM(qstPhaseListDrawPanels);
INCLUDE_ASM(qstPhaseListInit);
INCLUDE_ASM(qstPhaseListSaveUpdate);
INCLUDE_ASM(qstPhaseListSelectInit);
INCLUDE_ASM(qstPhaseListCopyUpdate);
INCLUDE_ASM(qstPhaseListDraw);
INCLUDE_ASM(qstPhaseListDeleteUpdate);
INCLUDE_ASM(qstGetMapEntry);
INCLUDE_ASM(qstFindMapCursor);
INCLUDE_ASM(qstPhaseCreateUpdate);
INCLUDE_ASM(qstPhaseCreateRunWidgets);

void qstPhaseCreateStartUpdate(void)
{
    qstPhaseCreateNextSub = 0;
}

INCLUDE_ASM(qstPhaseCreateMapUpdate);
INCLUDE_ASM(qstPhaseCreateFloorUpdate);

void qstPhaseCreateSubInitNopId3(void)
{
}

void qstPhaseCreateSubUpdateNopId3(void)
{
}

INCLUDE_ASM(qstPhaseCreatePosUpdate);
INCLUDE_ASM(qstDrawMapCenterMarker);

void qstPhaseCreateSubInitNopId5(void)
{
}

void qstPhaseCreateSubUpdateNopId5(void)
{
}

INCLUDE_ASM(qstSetDirArrowFlags);
INCLUDE_ASM(qstSetEditStartPos);

void qstPhaseCreateSetPosUpdate(void)
{
    qstPhaseCreateNextSub = 8;
}

INCLUDE_ASM(qstPhaseCreateConfirmUpdate);

void qstPhaseCreateSubInitNopId10(void)
{
}

void qstPhaseCreateExitUpdate(void)
{
    qstNextScreen = 7;
}

INCLUDE_ASM(qstPhaseCreateStartInit);
INCLUDE_ASM(qstPhaseCreateConfirmInit);
INCLUDE_ASM(qstPhaseCreateDirInit);
INCLUDE_ASM(qstDrawMapFloorList);

s32 qstPhaseCreateUpdatePanel(void)
{
    return menuMoveUpdate(10, &qstPhaseCreatePanel);
}

INCLUDE_ASM(qstDrawDirBox);
INCLUDE_ASM(qstDrawDirBoxDim);

void qstPhaseCreateUpdateDirPanel(void)
{
    menuMoveUpdate(5, &qstPhaseCreatePanel);
}

void qstPhaseCreateUpdateConfirmPanel(void)
{
    menuMoveUpdate(5, &qstPhaseCreatePanel);
}

INCLUDE_ASM(qstDrawDirMarker);
INCLUDE_ASM(qstPhaseCreateDirUpdate);
INCLUDE_ASM(qstPhaseCreateInit);
INCLUDE_ASM(qstPhaseCreateMapInit);
INCLUDE_ASM(qstPhaseCreateMapResumeInit);
INCLUDE_ASM(qstPhaseCreateFloorInit);
INCLUDE_ASM(qstPhaseCreatePosInit);
INCLUDE_ASM(qstPhaseCreateSetPosInit);
INCLUDE_ASM(qstPhaseCreateDraw);
INCLUDE_ASM(qstPhaseEditInit);
INCLUDE_ASM(qstPhaseEditUpdate);
INCLUDE_ASM(qstPhaseEditRunWidgets);
INCLUDE_ASM(qstPhaseEditSelectInit);
INCLUDE_ASM(qstPhaseEditSelectUpdate);
INCLUDE_ASM(qstPhaseEditStartPosInit);

void qstPhaseEditStartPosUpdate(void)
{
    qstNextScreen = 8;
}

void qstPhaseEditNpcInit(void)
{
    qstResetMoves();
}

void qstPhaseEditNpcUpdate(void)
{
    qstNextScreen = 9;
    qstInitNpcList();
}

void qstPhaseEditEventInit(void)
{
    qstResetMoves();
}

void qstPhaseEditEventUpdate(void)
{
    qstNextScreen = 15;
}

void qstPhaseEditExitInit(void)
{
    qstResetMoves();
}

void qstPhaseEditExitUpdate(void)
{
    qstNextScreen = 5;
}

void qstPhaseEditUpdateEncounterPanel(void)
{
    menuMoveUpdate(5, &qstEncounterPanel);
}

INCLUDE_ASM(qstPhaseEditEncounterInit);
INCLUDE_ASM(qstPhaseEditEncounterUpdate);
INCLUDE_ASM(qstPhaseEditDraw);
INCLUDE_ASM(qstStartEditInit);
INCLUDE_ASM(qstStartEditUpdate);
INCLUDE_ASM(qstStartEditRunWidgets);
INCLUDE_ASM(qstStartEditSelectUpdate);
INCLUDE_ASM(qstStartEditFloorUpdate);

void qstStartEditSubInitNopId2(void)
{
}

void qstStartEditSubUpdateNopId2(void)
{
}

INCLUDE_ASM(qstStartEditPosInit);
INCLUDE_ASM(qstStartEditPosUpdate);

void qstStartEditSubInitNopId4(void)
{
}

void qstStartEditSubUpdateNopId4(void)
{
}

INCLUDE_ASM(qstStartEditDraw);
INCLUDE_ASM(qstStartEditSummaryInit);
INCLUDE_ASM(qstStartEditDirUpdate);
INCLUDE_ASM(qstStartEditSummaryUpdate);

void qstStartEditExitInit(void)
{
    qstResetMoves();
}

void qstStartEditExitUpdate(void)
{
    qstNextScreen = 7;
}

INCLUDE_ASM(qstStartEditDirInit);
INCLUDE_ASM(qstStartEditFloorInit);

void qstStartEditUpdateListPanel(void)
{
    menuMoveUpdate(10, &qstStartEditListPanel);
}

void qstStartEditUpdateDirPanel(void)
{
    menuMoveUpdate(5, &qstStartEditDirPanel);
}

INCLUDE_ASM(qstStartEditSelectInit);
INCLUDE_ASM(qstStartEditMapInit);
INCLUDE_ASM(qstStartEditMapUpdate);
INCLUDE_ASM(qstClearNpcImages);
INCLUDE_ASM(qstNpcMenuUpdate);
INCLUDE_ASM(qstNpcMenuRunWidgets);
INCLUDE_ASM(qstNpcMenuSelectInit);

void qstNpcMenuCreateUpdate(void)
{
    qstNextScreen = 10;
}

void qstNpcMenuEditInit(void)
{
    qstResetMoves();
}

void qstNpcMenuEditUpdate(void)
{
    qstNextScreen = 11;
}

INCLUDE_ASM(qstNpcMenuCopyInit);
INCLUDE_ASM(qstNpcMenuDeleteInit);
INCLUDE_ASM(qstNpcMenuDeleteUpdate);
INCLUDE_ASM(qstNpcMenuDraw);

void qstNpcMenuPlaceInit(void)
{
    qstNpcPlaceReset();
    qstResetMoves();
}

void qstNpcMenuPlaceUpdate(void)
{
    qstNextScreen = 12;
}

INCLUDE_ASM(qstNpcMenuExitInit);
INCLUDE_ASM(qstNpcMenuCreateInit);

s32 qstNpcMenuUpdatePanels(void)
{
    s32 v0;
    s32 v1;

    v0 = menuMoveUpdate(5, &qstNpcListPanel);
    v1 = v0 | menuMoveUpdate(5, &qstNpcCountPanel);
    if (!v1)
        qstNpcMenuWidgets[0] = NULL;
    return v1;
}

INCLUDE_ASM(qstFreeNpcImage);
INCLUDE_ASM(qstFindNpcImage);
INCLUDE_ASM(qstDrawNpcImage);
INCLUDE_ASM(qstDrawNpcImageOnMap);
INCLUDE_ASM(qstNpcMenuInit);
INCLUDE_ASM(qstNpcMenuExitUpdate);
INCLUDE_ASM(qstFreeNpcImages);
INCLUDE_ASM(qstLoadNpcImages);
INCLUDE_ASM(qstNpcMenuSelectUpdate);
INCLUDE_ASM(qstNpcMenuCopyUpdate);
INCLUDE_ASM(qstLoadNpcImage);
INCLUDE_ASM(qstNpcCreateInit);
INCLUDE_ASM(qstNpcCreateUpdate);
INCLUDE_ASM(qstNpcCreateRunWidgets);

s32 qstNpcCreateDraw(void)
{
    return menuStripDraw();
}

void qstNpcCreatePictureInit(void)
{
}

#ifdef NON_MATCHING
/* 4 of 10 words differ: nonmatch 4: target stores qstNextScreen after the jal and before lw ra; ours moves the store after lw ra */
void qstNpcCreatePictureUpdate(void)
{
    qstSetPictureStartId(-1);
    qstNextScreen = 13;
}
#else
INCLUDE_ASM(qstNpcCreatePictureUpdate);
#endif

void qstNpcCreateSubInitNopId1(void)
{
}

void qstNpcCreateSubUpdateNopId1(void)
{
}

INCLUDE_ASM(qstNpcEditInit);
INCLUDE_ASM(qstNpcEditUpdate);
INCLUDE_ASM(qstNpcEditRunWidgets);
INCLUDE_ASM(qstNpcEditDraw);
INCLUDE_ASM(qstNpcEditRestore);
INCLUDE_ASM(qstNpcEditSelectInit);
INCLUDE_ASM(qstNpcEditSelectUpdate);

void qstNpcEditPictureInit(void)
{
}

INCLUDE_ASM(qstNpcEditPictureUpdate);

void qstNpcEditMsgInit(void)
{
}

INCLUDE_ASM(qstNpcEditMsgUpdate);

void qstNpcEditExitInit(void)
{
    qstResetMoves();
}

void qstNpcEditExitUpdate(void)
{
    qstNextScreen = 9;
}

void qstNpcPlaceReset(void)
{
    qstNpcPlaceResetUnread = -1;
    qstNpcPlaceSlotBase = 0;
    qstNpcPlaceFreeSlot = 0;
}

INCLUDE_ASM(qstNpcPlaceInit);
INCLUDE_ASM(qstNpcPlaceUpdate);
INCLUDE_ASM(qstNpcPlaceRunWidgets);
INCLUDE_ASM(qstNpcPlaceTargetInit);
INCLUDE_ASM(qstNpcPlaceShowNpc);

void qstNpcPlaceSubInitNopId1(void)
{
}

void qstNpcPlaceSubUpdateNopId1(void)
{
}

INCLUDE_ASM(qstNpcPlaceCopyInit);
INCLUDE_ASM(qstNpcPlaceDeleteInit);
INCLUDE_ASM(qstNpcPlaceSelectUpdate);
INCLUDE_ASM(qstNpcPlaceDeleteUpdate);

void qstNpcPlaceExitInit(void)
{
    qstResetMoves();
}

void qstNpcPlaceExitUpdate(void)
{
    qstNextScreen = 9;
}

s32 qstNpcPlaceUpdateListPanel(void)
{
    s32 result = menuMoveUpdate(5, &qstNpcPlaceListPanel);

    if (!result) {
        qstNpcPlaceWidgets[1] = 0;
    }
    return result;
}

s32 qstNpcPlaceUpdateNpcPanel()
{
    s32 result;

    result = menuMoveUpdate(5, &qstNpcPlaceNpcPanel);
    if (!result) {
        qstNpcPlaceWidgets[1] = 0;
    }
    return result;
}

INCLUDE_ASM(qstNpcPlaceNpcInit);
INCLUDE_ASM(qstNpcPlaceNpcUpdate);
INCLUDE_ASM(qstNpcPlaceReactInit);
INCLUDE_ASM(qstNpcPlaceReactUpdate);
INCLUDE_ASM(qstNpcPlaceDrawCursorNpc);

void qstNpcPlaceSubInitNopId7(void)
{
}

void qstNpcPlaceSubUpdateNopId7(void)
{
}

INCLUDE_ASM(qstNpcPlaceDirInit);
INCLUDE_ASM(qstNpcPlaceDirUpdate);

s32 qstNpcPlaceUpdateBoxPanel(void)
{
    return menuMoveUpdate(5, &qstNpcPlaceBoxPanel);
}

INCLUDE_ASM(qstFindPlaceAtCursor);
INCLUDE_ASM(qstFindPlaceAtCell);

s32 qstGetPlacePicked(void)
{
    return qstNpcPlacePicked;
}

INCLUDE_ASM(qstFindPlaceInRoom);
INCLUDE_ASM(qstDrawPlaceInfo);
INCLUDE_ASM(qstNpcPlaceDraw);
INCLUDE_ASM(qstNpcPlaceSelectInit);
INCLUDE_ASM(qstNpcPlaceNewInit);
INCLUDE_ASM(qstNpcPlaceNewUpdate);
INCLUDE_ASM(qstNpcPlacePosInit);
INCLUDE_ASM(qstNpcPlaceCopyUpdate);
INCLUDE_ASM(qstNpcPlacePosUpdate);
INCLUDE_ASM(qstNpcPlacePickAtCursor);
INCLUDE_ASM(qstNpcPlaceTargetUpdate);
INCLUDE_ASM(qstDrawPlaceMarks);
INCLUDE_ASM(qstGetPictureHitType);
INCLUDE_ASM(qstCheckPictureLarge);

void qstSetPictureStartId(s32 pictureId)
{
    qstPictureStartId = pictureId;
}

INCLUDE_ASM(qstGetPictureId);
INCLUDE_ASM(qstGetPictureName);

s32 qstGetPictureNameRet0(void)
{
    return 0;
}

INCLUDE_ASM(qstPictureUpdate);
INCLUDE_ASM(qstPictureRunWidgets);

void qstPictureSelectInit(void)
{
    menuSetCursorRepeat(1);
}

INCLUDE_ASM(qstCheckNoPicture);
INCLUDE_ASM(qstGetLoadedPicture);

void qstPictureDrawDialog(void)
{
    menuDialogDraw(12);
}

INCLUDE_ASM(qstPictureExitInit);

s32 qstPictureUpdatePanels(void)
{
    s32 v0;
    s32 v1;

    v0 = menuMoveUpdate(5, &qstPictureListPanel);
    v1 = v0 | menuMoveUpdate(5, &qstPicturePreviewPanel);
    if (!v1)
        qstPictureUpdateFunc[0] = 0;
    return v1;
}

INCLUDE_ASM(qstFreeChosenImage);
INCLUDE_ASM(qstLoadBnpTexture);

s32 qstGetPictureTexId()
{
  return qstPictureTexId;
}

INCLUDE_ASM(qstLoadPicture);
INCLUDE_ASM(qstPictureLoadCallback);
INCLUDE_ASM(qstLoadExtraPicture);

void qstFreePictureTex(void)
{
    drawFreePicture(287);
}

INCLUDE_ASM(qstFreeMapImage);

void qstSetMapPickMode(s32 mode)
{
    qstMapPickMode = mode;
}

INCLUDE_ASM(qstCheckCellOccupied);
INCLUDE_ASM(qstGetPictureAttr);
INCLUDE_ASM(qstFindPicture);
INCLUDE_ASM(qstPictureDraw);
INCLUDE_ASM(qstDrawPictureOnMap);
INCLUDE_ASM(qstDrawChosenImage);
INCLUDE_ASM(qstDrawMapObjects);
INCLUDE_ASM(qstPictureInit);
INCLUDE_ASM(qstExtraPictureLoadCallback);
INCLUDE_ASM(qstFreeMapImages);
INCLUDE_ASM(qstInitMapImages);
INCLUDE_ASM(qstLoadMapImages);

void qstReloadMapImages(void)
{
    qstLoadMapImages(1);
}

INCLUDE_ASM(qstPictureExitUpdate);
INCLUDE_ASM(qstCopyChosenImage);
INCLUDE_ASM(qstPictureSelectUpdate);

void qstSetMsgReturnFlag(s32 flag)
{
    qstMsgReturnFlag = flag;
}

INCLUDE_ASM(qstMsgTypeInit);
INCLUDE_ASM(qstMsgTypeUpdate);
INCLUDE_ASM(qstMsgTypeRunWidgets);
INCLUDE_ASM(qstMsgTypeDraw);
INCLUDE_ASM(qstMsgTypeSelectInit);
INCLUDE_ASM(qstMsgTypeSelectUpdate);

void qstMsgTypeExitInit(void)
{
    qstResetMoves();
}

INCLUDE_ASM(qstMsgTypeExitUpdate);

void qstMsgInputInit(void)
{
}

INCLUDE_ASM(qstMsgInputUpdate);
INCLUDE_ASM(qstEventUpdate);
INCLUDE_ASM(qstEventRunWidgets);
INCLUDE_ASM(qstEventSelectInit);
INCLUDE_ASM(qstEventSelectUpdate);

void j_qstResetMovesD()
{
    qstResetMoves();
}

void qstEventTriggerUpdate(void)
{
    qstNextScreen = 16;
}

void j_qstResetMovesE()
{
    qstResetMoves();
}

void qstEventMobUpdate(void)
{
    qstNextScreen = 18;
}

INCLUDE_ASM(qstEventSceneAddInit);
INCLUDE_ASM(qstEventSceneAddUpdate);

void qstEventSceneEditInit()
{
    qstResetMoves();
}

INCLUDE_ASM(qstEventSceneEditUpdate);
INCLUDE_ASM(qstEventSceneCopyInit);
INCLUDE_ASM(qstEventSceneCopyUpdate);
INCLUDE_ASM(qstEventSceneDeleteInit);
INCLUDE_ASM(qstEventUpdateDeleteTimer);
INCLUDE_ASM(qstEventSaveInit);

void qstEventDebugInit(void)
{
}

INCLUDE_ASM(qstEventDebugUpdate);

void qstEventExitInit()
{
    qstResetMoves();
}

void qstEventExitUpdate(void)
{
    qstNextScreen = 7;
}

s32 qstEventUpdateListPanel(void)
{
    return menuMoveUpdate(5, &qstEventListPanel);
}

s32 qstEventUpdateMenuPanel(void)
{
    return menuMoveUpdate(5, &qstEventMenuPanel);
}

INCLUDE_ASM(qstEventDraw);
INCLUDE_ASM(qstGetScene);
INCLUDE_ASM(qstEventSceneDeleteUpdate);
INCLUDE_ASM(qstEventInit);
INCLUDE_ASM(qstEventSaveUpdate);
INCLUDE_ASM(qstTriggerUpdate);
INCLUDE_ASM(qstTriggerRunWidgets);
INCLUDE_ASM(qstTriggerTypeInit);
INCLUDE_ASM(qstTriggerInit);
INCLUDE_ASM(qstTriggerTypeUpdate);
INCLUDE_ASM(qstTriggerPictureInit);

#ifdef NON_MATCHING
/* 4 of 10 words differ: nonmatch: header says s32, asm is void (proto_fixes) */
void qstTriggerPictureUpdate(void)
{
    qstSetPictureStartId(-1);
    qstNextScreen = 13;
}
#else
INCLUDE_ASM(qstTriggerPictureUpdate);
#endif

INCLUDE_ASM(qstTriggerMapInit);
INCLUDE_ASM(qstTriggerMapUpdate);
INCLUDE_ASM(qstTriggerPosInit);
INCLUDE_ASM(qstTriggerPosUpdate);
INCLUDE_ASM(qstTriggerDirInit);
INCLUDE_ASM(qstTriggerDirUpdate);

void qstTriggerExitInit(void)
{
    drawFadeInBlack(16);
}

INCLUDE_ASM(qstTriggerExitUpdate);

s32 qstTriggerUpdateTypePanel()
{
    s32 result;

    result = menuMoveUpdate(5, &qstTriggerTypePanel);
    if (!result) {
        qstTriggerWidgets[0] = 0;
    }
    return result;
}

s32 qstTriggerUpdateRoomPanel()
{
    s32 result;

    result = menuMoveUpdate(5, &qstTriggerRoomPanel);
    if (!result) {
        qstTriggerWidgets[0] = 0;
    }
    return result;
}

INCLUDE_ASM(qstGetRoomName);
INCLUDE_ASM(qstTriggerRoomUpdate);
INCLUDE_ASM(qstTriggerDraw);
INCLUDE_ASM(qstTriggerRoomInit);
INCLUDE_ASM(qstSceneInit);
INCLUDE_ASM(qstSceneUpdate);
INCLUDE_ASM(qstSceneRunWidgets);
INCLUDE_ASM(qstSceneSetIndex);

void qstSceneSetMode(s32 mode)
{
    qstSceneMode = mode;
}

void qstSceneResetInit(void)
{
}

void qstSceneResetUpdate(void)
{
    qstSceneNextSub = 0;
}

INCLUDE_ASM(qstSceneTypeInit);
INCLUDE_ASM(qstSceneTypeUpdate);
INCLUDE_ASM(qstSceneQuestListInit);
INCLUDE_ASM(qstSceneQuestListUpdate);
INCLUDE_ASM(qstSceneMsgInputInit);

void qstSceneQuestEndInit(void)
{
}

INCLUDE_ASM(qstSceneQuestEndUpdate);
INCLUDE_ASM(qstSceneWaitInit);
INCLUDE_ASM(qstSceneWaitUpdate);
INCLUDE_ASM(qstSceneDrawValuePanel);
INCLUDE_ASM(qstSceneBattleInit);

s32 qstSceneBattleInitRet38(void)
{
    return 38;
}

INCLUDE_ASM(qstSceneBattleUpdate);
INCLUDE_ASM(qstSceneBgmUpdate);
INCLUDE_ASM(qstSceneSeUpdate);
INCLUDE_ASM(qstScenePictureInit);
INCLUDE_ASM(qstScenePictureUpdate);
INCLUDE_ASM(qstSceneDrawSoundList);
INCLUDE_ASM(qstLoadPictureCB);

void qstSceneSubInitNopId14(void)
{
}

INCLUDE_ASM(qstSceneSubTableProcId14);

void qstSceneSubInitNopId9(void)
{
}

INCLUDE_ASM(qstSceneSubTableProcId9);

void qstSceneSubInitNopId10(void)
{
}

INCLUDE_ASM(qstSceneSubTableProcId10);

void qstSceneSubInitNopId15(void)
{
}

INCLUDE_ASM(qstSceneSubTableProcId15);

void qstSceneSubInitNopId16(void)
{
}

INCLUDE_ASM(qstSceneSubTableProcId16);

void qstSceneSubInitNopId7(void)
{
}

INCLUDE_ASM(qstSceneSubTableProcId7);
INCLUDE_ASM(qstSceneFadeOutInit);
INCLUDE_ASM(qstSceneFadeOutUpdate);

void j_qstResetMoves_1(void)
{
    qstResetMoves();
}

void qstSceneSubTableSetId19(void)
{
    qstNextScreen = 15;
}

s32 qstSceneTypePanelUpdate(void)
{
    return menuMoveUpdate(5, &qstSceneTypePanel);
}

INCLUDE_ASM(qstSceneUpdatePanelMoves);
INCLUDE_ASM(qstSceneItemUpdateMoves);
INCLUDE_ASM(qstMeasureText);
INCLUDE_ASM(qstCopyScene);
INCLUDE_ASM(qstGetSceneModeGet);

s32 qstGetSceneMode(void)
{
    return qstSceneMode;
}

INCLUDE_ASM(qstSceneBgmInit);
INCLUDE_ASM(qstSceneSeInit);
INCLUDE_ASM(qstSceneDrawItemList);

#ifdef NON_MATCHING
/* Regalloc/scheduling and jump table/float relocations in an asm-backed data unit; 1813 vs 1824 words (1747 positional differences), same frame. */
s32 qstSceneDraw(void)
{
    switch (qstSceneCurSub) {
    case 2: {
        s32 opacity = qstScenePanelAlpha();
        u32 bgAlpha = ((u32)(opacity * 229) / 100) << 24;
        u32 fill = bgAlpha | 0x3C38D7;
        u32 fgAlpha = ((u32)(opacity * 255) / 100) << 24;
        s32 x = qstScenePanelX();
        s16 y = qstScenePanelY();
        u32 white = fgAlpha | 0xFFFFFF;
        u32 border = bgAlpha | 0x1E1AB9;
        u32 tint = fgAlpha | 0x80A75;
        s32 initValue = qstSceneTable[qstSceneListTop[0] + qstSceneListCursor[0]].initValue;
        qstSceneDrawPosTable_t positions = qstSceneSeFuncTable;
        s16 innerX = x + 1;
        s16 scrollY;
        s16 boxX;
        s32 i;
        s32 lineY;

        menuDrawRect(32, innerX, y + 1, 122, 18, fill, fill, fill, fill);
        menuDrawFrame(31, x, y, 123, 19, border);
        drawCmdCreateSprite(228, 30, tint, 176.0f, 80.0f, 48.0f, 16.0f, x + 34, y + 3);
        menuDrawRect(32, innerX, 54, 122, 18, bgAlpha, bgAlpha, bgAlpha, bgAlpha);
        menuDrawFrame(31, x, 53, 123, 19, border);
        fontDrawStrCenter(positions.text[qstSceneTimer], x + 61, 55, 14, 14, 26,
                          qstSceneQuestListInitFlagH ? white : 0xFF27E072, -1, 5);
        if (!qstSceneQuestListInitFlagH) {
            drawCmdCreateSprite(219, 26, white, 0.0f, 16.0f, 16.0f, 16.0f,
                                x + 35 - 2 * qstSceneLeftArrowShift, 55.0f);
            drawCmdCreateSprite(219, 26, white, 16.0f, 16.0f, 16.0f, 16.0f,
                                x + 73 + 2 * qstSceneRightArrowShift, 55.0f);
            qstSceneRightArrowShift = 0;
            qstSceneLeftArrowShift = 0;
        }
        menuDrawRect(32, innerX, 76, 198, 16, fill, fill, fill, fill);
        menuDrawFrame(32, x, 75, 199, 17, border);
        drawCmdCreateSprite(228, 30, tint, 0.0f, 16.0f, 32.0f, 16.0f, x + 81, 76.0f);
        menuDrawRect(30, innerX, 95, 198, 171, bgAlpha, bgAlpha, bgAlpha, bgAlpha);
        menuDrawFrame(30, x, 94, 199, 172, border);
        menuDrawLine(30, x + 196, 95, x + 196, 266, border, border);
        if (qstSceneListCursor[0] + qstSceneListTop[0] >= 101) {
            scrollY = 180;
        } else {
            scrollY = ((qstSceneListCursor[0] * 0xEF4D) >> 16) + 95;
        }
        menuDrawRect(29, x + 197, scrollY, 2, 86, fill, fill, fill, fill);
        boxX = qstScenePanelX() + 202;
        menuDrawRect(32, boxX + 1, 76, 193, 190, bgAlpha, bgAlpha, bgAlpha, bgAlpha);
        menuDrawFrame(32, boxX, 75, 194, 191, border);
        for (i = 0, lineY = 96; i < 10; i++, lineY += 17) {
            s16 nameX = qstScenePanelX() + 7;
            u32 color = white;
            if (qstSceneListTop[0] == i) {
                color = qstSceneQuestListInitFlagH ? 0xFF27E072 : white;
            }
            fontDrawMesStr(datGetName(29, qstSceneListCursor[0] + i), nameX, lineY,
                           14, 14, 26, color, -1, 24);
        }
        if (!qstSceneQuestListInitFlagH) {
            menuDrawPanelBg(30, qstScenePanelX() + 1, 54, 122, 18, qstSceneFlash, 2);
        } else {
            menuDrawPanelBg(30, qstScenePanelX() + 1, 54, 122, 18, -1, 2);
            menuDrawPanelBg(30, qstScenePanelX() + 3, qstSceneListTop[0] * 17 + 96,
                            191, 16, qstSceneFlash, 2);
            if (initValue >= 2 && qstSceneQuestListInitFlagG == 1) {
                s32 glowX = qstScenePanelX() + 204;
                s32 left = 0;
                s32 right = 0;
                if (qstSceneQuestListInitFlagF) {
                    qstSceneQuestListInitFlagF = 0;
                    left = -2;
                }
                if (qstSceneQuestListInitFlagE) {
                    qstSceneQuestListInitFlagE = 0;
                    right = 2;
                }
                menuDrawSpriteGlow(226, 32, 0, 0, 16, 16, glowX + left - 2, 164);
                menuDrawSpriteGlow(226, 32, 16, 0, 16, 16, glowX + right + 175, 164);
            }
        }
        menuUpdateCursorBlink(&qstSceneFlash);
        if ((u16)qstScenePicId && qstSceneTriggerFlag == 1) {
            menuCheckMesPicActiveProc(26, qstSceneQuestListPicSlot, qstScenePanelX() + 203, 74, white, 0);
        }
        break;
    }
    case 0: {
        qstSceneDrawEntries_t options = qstSceneDrawPtrs;
        s32 opacity = qstScenePanelAlpha();
        u32 bgAlpha = (u32)((opacity * 229) / 100) << 24;
        u32 fill = bgAlpha | 0x3C38D7;
        u32 fgAlpha = (u32)((opacity * 255) / 100) << 24;
        u32 white = fgAlpha | 0xFFFFFF;
        s16 y = qstScenePanelY();
        s16 x = qstScenePanelX();
        u32 tint = fgAlpha | 0x80A75;
        s16 innerX = x + 1;
        s16 countY = y - 20;
        s32 panelX = qstScenePanelX();
        s32 panelY = qstScenePanelY();
        u32 helpColor = fgAlpha | 0x6074F;
        u32 border;
        s16 listY;
        s16 scrollY;
        s16 helpY;
        s32 top;
        s32 i;
        s16 lineY;
        s32 iconY;

        menuDrawRect(32, innerX, countY, 111, 16, fill, fill, fill, fill);
        border = bgAlpha | 0x1E1AB9;
        menuDrawRect(32, x + 112, countY, 177, 16, bgAlpha, bgAlpha, bgAlpha, bgAlpha);
        menuDrawFrame(31, x, y - 21, 289, 17, border);
        drawCmdCreateSprite(228, 31, tint, 0.0f, 32.0f, 72.0f, 16.0f, panelX + 18, panelY - 20);
        qstSceneDrawDraw(work1411E8Ptr->rec[work1411E8Ptr->cur_rec].buf_used, 26, panelX + 229, panelY - 18, white);
        drawCmdCreateSprite(45, 26, white, 128.0f, 0.0f, 8.0f, 12.0f, panelX + 236, panelY - 17);
        qstSceneDrawDraw(10000, 26, panelX + 275, panelY - 18, white);
        menuDrawRect(32, innerX, y, 288, 16, fill, fill, fill, fill);
        menuDrawFrame(31, x, y - 1, 289, 17, border);
        menuDrawFrame(31, x, y + 18, 289, 76, border);
        listY = y + 19;
        menuDrawLine(31, x + 286, listY, x + 286, y + 94, border, border);
        menuDrawRect(32, innerX, listY, 288, 75, bgAlpha, bgAlpha, bgAlpha, bgAlpha);
        if (qstSceneTypeTop + qstSceneTypeCursor < 14) {
            s32 scroll = qstSceneTypeTop * 0x03A2E8BA;
            scrollY = scroll ? y + (scroll >> 24) + 18 : listY;
        } else {
            scrollY = y + 57;
        }
        menuDrawRect(31, x + 287, scrollY, 2, 37, fill, fill, fill, fill);
        helpY = y + 97;
        menuDrawRect(32, innerX, helpY, 288, 36, fill, fill, fill, fill);
        menuDrawFrame(31, x, y + 96, 289, 37, bgAlpha | 0x7084F);
        drawCmdCreateSprite(228, 31, tint, 72.0f, 32.0f, 72.0f, 16.0f, panelX + 102, panelY);
        top = qstSceneTypeTop;
        lineY = y + 23;
        iconY = panelY + 23;
        for (i = 0; i < 4; i++, lineY += 17, iconY += 17) {
            qstSceneDrawEntry_t *entry = &options.entry[top + i];
            s32 icon = entry->icon;
            s32 phaseLimit = 2;
            u32 color = white;
            s32 remaining;
            if (qstSceneMode == 1 && qstSceneType == 0x1008) {
                phaseLimit = 3;
            }
            if (top + i == 3 && phaseLimit < qstScenePhase + 1) {
                color = fgAlpha | 0x4B4B4B;
            }
            if (qstSceneMode == 0) {
                remaining = 10000 - work1411E8Ptr->rec[work1411E8Ptr->cur_rec].buf_used;
            } else {
                qstScene_t *scene = qstGetScene(qstSceneIndex);
                s32 size = scene->sizeBytes[0] | (scene->sizeBytes[1] << 8);
                remaining = size - work1411E8Ptr->rec[work1411E8Ptr->cur_rec].buf_used + 10002;
            }
            if (remaining < qstSceneTypeTable[top + i].size) {
                color = fgAlpha | 0x4B4B4B;
            }
            if (qstSceneTypeCursor == i) {
                s32 highlight = 1;
                if (color == white) {
                    color = 0xFF27E072;
                    highlight = 2;
                }
                menuDrawPanelBg(30, panelX + 3, panelY + qstSceneTypeCursor * 17 + 23, 281, 16, qstSceneFlash, highlight);
            }
            qstDrawIcon(icon, 26, panelX + 6, iconY, color);
            fontDrawMesStr(entry->name, x + 26, lineY, 14, 14, 26, color, -1, 18);
        }
        menuUpdateCursorBlink(&qstSceneFlash);
        fontDrawMesStr(options.entry[top + qstSceneTypeCursor].help, x + 5, helpY, 14, 14, 26, helpColor, -1, 32);
        menuDialogDrawMessage(12);
        break;
    }
    case 1: {
        s32 i;
        menuMove_t *move = qstSceneItemMoveBuf;
        for (i = 0; i < qstSceneItemCount; i++, move++) {
            s32 opacity = (s16)(move->alpha >> 16);
            s16 x = move->x >> 16;
            s16 y = move->y >> 16;
            s32 fade = qstSceneItemFlag ? 255 - opacity : opacity;
            u32 fgAlpha = ((u32)(fade * 255) / 100) << 24;
            u32 color = fgAlpha | 0x1010D8;
            s32 highlight = 3;
            if (i == qstSceneInitCountB) {
                color = fgAlpha | 0x27F490;
                highlight = 2;
            }
            menuDrawFadeBox(20, x, y, 90, 16, fade, qstSceneFlash, highlight);
            fontDrawStr(datGetName(26, i + 16), x + 2, y, 14, 14, 19, color, -1, 16);
        }
        menuUpdateCursorBlink(&qstSceneFlash);
        menuDialogDraw(12);
        break;
    }
    case 11: {
        s32 opacity = qstScenePanelAlpha();
        s32 x = qstScenePanelX();
        u32 bgAlpha = ((u32)(opacity * 229) / 100) << 24;
        u32 fill = bgAlpha | 0x3C38D7;
        u32 fgAlpha = ((u32)(opacity * 255) / 100) << 24;
        s32 y = qstScenePanelY();
        s16 innerX;
        u32 border;
        s16 listY;
        s16 scrollY;
        s16 lineY;
        s32 i;

        drawCmdCreateSprite(228, 30, fgAlpha | 0x80A75, 144.0f, 80.0f, 32.0f, 16.0f, x + 89, y);
        innerX = x + 1;
        border = bgAlpha | 0x1E1AB9;
        menuDrawRect(32, innerX, y + 1, 212, 16, fill, fill, fill, fill);
        menuDrawFrame(31, x, y, 213, 17, border);
        listY = y + 20;
        menuDrawFrame(31, x, y + 19, 213, 206, border);
        menuDrawRect(32, innerX, listY, 212, 205, bgAlpha, bgAlpha, bgAlpha, bgAlpha);
        menuDrawLine(31, x + 210, listY, x + 210, y + 225, border, border);
        if (qstSceneSoundTop + qstSceneSoundCursor >= 13) {
            scrollY = y + 124;
        } else {
            scrollY = y + (s16)(qstSceneSoundTop * 52) + 20;
        }
        menuDrawRect(31, x + 211, scrollY, 2, 101, fill, fill, fill, fill);
        for (i = 0, lineY = y + 22; i < 12; i++, lineY += 17) {
            u32 color = i == qstSceneSoundCursor ? 0xFF27E072 : fgAlpha | 0xFFFFFF;
            fontDrawMesStr(datGetName(28, qstSceneSoundTop + i), x + 7, lineY, 14, 14, 26, color, -1, 18);
        }
        menuDrawPanelBg(30, x + 3, y + qstSceneSoundCursor * 17 + 21, 205, 16, qstSceneFlash, 2);
        menuUpdateCursorBlink(&qstSceneFlash);
        break;
    }
    case 12: {
        s32 opacity = qstScenePanelAlpha();
        s32 x = qstScenePanelX();
        u32 fgAlpha = ((u32)(opacity * 255) / 100) << 24;
        s32 y = qstScenePanelY();
        u32 bgAlpha;
        u32 fill;
        u32 border;
        s16 listY;
        s16 lineY;
        s32 i;

        drawCmdCreateSprite(228, 30, fgAlpha | 0x80A75, 208.0f, 0.0f, 16.0f, 16.0f, x + 40, y);
        bgAlpha = ((u32)(opacity * 229) / 100) << 24;
        fill = bgAlpha | 0x3C38D7;
        border = bgAlpha | 0x1E1AB9;
        listY = y + 19;
        menuDrawRect(32, x, y, 97, 17, fill, fill, fill, fill);
        menuDrawFrame(31, x, y, 97, 17, border);
        menuDrawFrame(31, x, listY, 97, 129, border);
        menuDrawRect(32, x, listY, 97, 129, bgAlpha, bgAlpha, bgAlpha, bgAlpha);
        for (i = 0, lineY = y + 25; i < 7; i++, lineY += 17) {
            u32 color = i == qstSceneSoundCursor ? 0xFF27E072 : fgAlpha | 0xFFFFFF;
            fontDrawMesStr(datGetName(28, qstSceneSoundTop + i + 33), x + 8, lineY, 14, 14, 26, color, -1, 18);
        }
        menuDrawPanelBg(30, x + 3, y + qstSceneSoundCursor * 17 + 25, 92, 16, qstSceneFlash, 2);
        menuUpdateCursorBlink(&qstSceneFlash);
        break;
    }
    case 13:
        qstSceneDrawSoundList();
        break;
    case 17:
        qstSceneDrawItemList();
        break;
    case 6: {
        s32 opacity = qstScenePanelAlpha();
        s16 x = qstScenePanelX();
        s16 y = qstScenePanelY();
        u32 bgAlpha = ((u32)(opacity * 229) / 100) << 24;
        u32 fgAlpha = ((u32)(opacity * 255) / 100) << 24;
        u32 tint = fgAlpha | 0x80A75;
        u32 white = fgAlpha | 0xFFFFFF;
        f32 titleY;
        s16 scrollY;
        s32 i;
        s32 lineOffset;

        menuDrawFilledFrame(32, x, y, 278, 17, bgAlpha | 0x1E1AB9, bgAlpha | 0x3C38D7);
        titleY = y + 2;
        drawCmdCreateSprite(228, 30, tint, 0.0f, 224.0f, 48.0f, 16.0f, x + 215, titleY);
        drawCmdCreateSprite(228, 30, tint, 176.0f, 16.0f, 24.0f, 16.0f, x + 10, y + 1);
        drawCmdCreateSprite(228, 30, tint, 0.0f, 16.0f, 32.0f, 16.0f, x + 91, titleY);
        drawCmdCreateSprite(228, 30, tint, 192.0f, 32.0f, 32.0f, 16.0f, x + 176, titleY);
        menuDrawShadedPanel(32, x, y + 19, 278, 172, opacity);
        if (qstSceneBattleTop + qstSceneBattleCursor + 1 >= 38) {
            scrollY = y + 175;
        } else {
            scrollY = ((qstSceneBattleTop * 0x59B6D) >> 16) + y + 20;
        }
        menuDrawRect(30, x + 276, scrollY, 2, 16, 0xE6322DE9, 0xE6322DE9, 0xE6322DE9, 0xE6322DE9);
        for (i = 0, lineOffset = 0; i < 10; i++, lineOffset += 17) {
            char *formation = encGetFormation(qstSceneBattleTable[qstSceneBattleTop + i]);
            s32 count = (formation[0] != 0) + (formation[1] != 0) + (formation[2] != 0);
            s32 level = 0;
            s8 *name = NULL;
            s8 *race = NULL;
            u32 color;
            s16 nameX;
            s16 lineY;
            if (count > 0) {
                s32 oldFlag = btlItemMenuFlag;
                s32 j;
                for (j = 0; j < count; j++) {
                    u8 enemyId;
                    btlItemMenuFlag = 1;
                    enemyId = formation[j];
                    level = datGetEnemyRec(enemyId)->level;
                    name = datGetName(0, enemyId);
                    race = datGetName(21, (u8)datGetEnemyRec(enemyId)->field_a >> 5);
                    btlItemMenuFlag = oldFlag;
                }
            }
            color = white;
            if (qstSceneBattleCursor == i) {
                s32 arrowX = qstScenePanelX() + 204;
                s32 arrowY = qstScenePanelY() + qstSceneBattleCursor * 17 + 21;
                s32 left = 0;
                s32 right = 0;
                if (qstSceneLeftArrowShift) {
                    qstSceneLeftArrowShift = 0;
                    left = -2;
                }
                if (qstSceneRightArrowShift) {
                    qstSceneRightArrowShift = 0;
                    right = 2;
                }
                menuDrawSideArrow(26, 0, arrowX + left + 1, arrowY, 0, qstSceneLeftArrowShift);
                menuDrawSideArrow(26, 1, arrowX + right + 47, arrowY, 0, qstSceneRightArrowShift);
                color = 0xFF27E072;
            }
            nameX = qstScenePanelX();
            lineY = lineOffset + qstScenePanelY() + 20;
            qstSceneDrawDraw(level, 28, nameX + 21, lineY + 3, color);
            fontDrawMesStr(name, nameX + 37, lineY, 14, 14, 28, color, -1, 13);
            fontDrawMesStr(race, nameX + 185, lineY, 14, 14, 28, color, -1, 3);
            fontDrawMesStr(qstSceneSeTable[(s8)qstSceneBattleArgs[qstSceneBattleTop + i]], nameX + 225, lineY,
                           14, 14, 26, color, -1, 8);
        }
        menuDrawPanelBg(30, qstScenePanelX() + 3, qstScenePanelY() + 21 + qstSceneBattleCursor * 17, 270, 16, qstSceneFlash, 2);
        menuUpdateCursorBlink(&qstSceneFlash);
        break;
    }
    case 8: {
        s32 opacity = qstScenePanelAlpha();
        s32 y = qstScenePanelY();
        s32 x = qstScenePanelX();
        u32 bgAlpha = ((u32)(opacity * 229) / 100) << 24;
        u32 fill = bgAlpha | 0x3C38D7;
        u32 border = bgAlpha | 0x1E1AB9;
        u32 fgAlpha;
        u32 white;
        s16 listY;
        f32 arrowY;

        menuDrawRect(32, x, y, 124, 20, fill, fill, fill, fill);
        menuDrawFrame(31, x, y, 124, 20, border);
        fgAlpha = ((u32)(opacity * 255) / 100) << 24;
        white = fgAlpha | 0xFFFFFF;
        listY = y + 22;
        drawCmdCreateSprite(228, 30, fgAlpha | 0x80A75, 176.0f, 144.0f, 40.0f, 16.0f, x + 44, y + 2);
        menuDrawRect(32, x, listY, 124, 20, bgAlpha, bgAlpha, bgAlpha, bgAlpha);
        menuDrawFrame(31, x, listY, 124, 20, border);
        menuDrawPanelBg(30, x + 2, y + 24, 121, 17, qstSceneFlash, 2);
        menuUpdateCursorBlink(&qstSceneFlash);
        fontDrawStrCenter(datGetName(26, qstSceneFadeMode + 38), x + 65, y + 25, 14, 14, 26, 0xFF27E072, -1, 5);
        x = qstScenePanelX();
        arrowY = qstScenePanelY() + 25;
        drawCmdCreateSprite(219, 26, white, 0.0f, 16.0f, 16.0f, 16.0f, x - 2 * qstSceneLeftArrowShift + 43, arrowY);
        drawCmdCreateSprite(219, 26, white, 16.0f, 16.0f, 16.0f, 16.0f, x + 2 * qstSceneRightArrowShift + 69, arrowY);
        qstSceneRightArrowShift = 0;
        qstSceneLeftArrowShift = 0;
        break;
    }
    case 5:
        qstSceneDrawValuePanel();
        break;
    }
    return menuStripDraw();
}
#else
INCLUDE_ASM(qstSceneDraw);
#endif

INCLUDE_ASM(qstSceneEditMsgCopy);
INCLUDE_ASM(qstSceneMsgInputUpdate);
INCLUDE_ASM(ttlNameEntryConfirmProc);
INCLUDE_ASM(ttlNameEntryConfirmProcB);
INCLUDE_ASM(qstSceneYesNoInit);
INCLUDE_ASM(qstSceneYesNoUpdate);
INCLUDE_ASM(qstSceneItemInit);
INCLUDE_ASM(qstSceneItemUpdate);
INCLUDE_ASM(qstScreenTableProcId18);
INCLUDE_ASM(qstPictureRunState);
INCLUDE_ASM(qstRunPictureHelpFuncs);
INCLUDE_ASM(qstPictureUpdateEdit);

void j_qstResetMovesF(void)
{
    qstResetMoves();
}

void qstPictureInitPlace(void)
{
    qstSceneItemIdIndex = -1;
    qstResetMoves();
}

void qstPictureInitItem(void)
{
    qstPictureItemIndex = -1;
    qstResetMoves();
}

INCLUDE_ASM(qstPictureScreenInit);
INCLUDE_ASM(qstPictureSaveEdit);

void qstPictureStateInitNopId3(void)
{
}

void qstPictureStateUpdateNopId3(void)
{
}

INCLUDE_ASM(qstPictureUpdateStartSelect);
INCLUDE_ASM(qstPictureStateDraw);

s32 qstPictureDirMoveUpdate(void)
{
    return menuMoveUpdate(5, &qstPictureDirMove);
}

INCLUDE_ASM(qstPictureSetHelp);
INCLUDE_ASM(qstDrawInfoPanel);

s32 qstGetSceneItemIdIndex(void)
{
    return qstSceneItemIdIndex;
}

INCLUDE_ASM(qstFindAreaAtPos);
INCLUDE_ASM(qstPictureInitEdit);
INCLUDE_ASM(qstPicturePlaceItem);
INCLUDE_ASM(qstPictureUpdatePlace);
INCLUDE_ASM(qstPictureMobDelete);
INCLUDE_ASM(saveGetBlockSize);
INCLUDE_ASM(saveGetDataWork);
INCLUDE_ASM(saveGetMagic);
INCLUDE_ASM(saveMakeQuestDetailText);
INCLUDE_ASM(saveMakeDetailText);
INCLUDE_ASM(saveSetDataBuf);

void saveSetSlot(s32 a1)
{
    saveSlot = a1;
}

s32 saveGetSlot(void)
{
    return saveSlot;
}

INCLUDE_ASM(saveGetSlotProc);
INCLUDE_ASM(qstShopLoadUpdateProc);

void saveSetDataBufNop(void)
{
}

void evtClearMesArg()
{
  fldLocation.evtMesArg = 0;
}

INCLUDE_ASM(qstExitQuest);
