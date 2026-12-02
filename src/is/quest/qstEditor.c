#include "common.h"
#include "menu/menuCommon.h"
#include "quest/qstDraw.h"
#include "quest/qstEditor.h"
#include "quest/qstScreen.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"
#include "system/sysMain.h"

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
INCLUDE_ASM(qstSceneDraw);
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
