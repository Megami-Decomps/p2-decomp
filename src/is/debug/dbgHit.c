#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "casino/bjBlackjack.h"
#include "debug/dbgHit.h"
#include "debug/dbgModelMenu.h"
#include "event/evtModelList.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldAutoMap.h"
#include "field/fldCamera.h"
#include "field/fldGroup.h"
#include "field/fldQuest.h"
#include "lib/libc/libc.h"
#include "lib/sceGu/sceGuCallback.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "store/storeNet.h"
#include "system/sysMain.h"

INCLUDE_ASM(dbgEditorResetWork);

#ifdef NON_MATCHING
/* 15 of 14 words differ: retest */
void dbgHitDrawLineUpdate(void)
{
    if (storePsnWork.hitState != 347) {
        storePsnWork.hitState = 347;
        storePsnWork.hitCount = 0;
    }
    if ((s32)storePsnWork.hitCount < 10) {
        ++storePsnWork.hitCount;
    }
}
#else
INCLUDE_ASM(dbgHitDrawLineUpdate);
#endif

INCLUDE_ASM(dbgHitDrawLine);
INCLUDE_ASM(dbgHitDrawRectDraw);

#ifdef NON_MATCHING
/* 15 of 14 words differ: retest */
void dbgHitDrawRectUpdate(void)
{
  if ( storePsnWork.hitState != 342 )
  {
    storePsnWork.hitState = 342;
    storePsnWork.hitCount = 0;
  }
  if ( (s32)storePsnWork.hitCount < 10 )
    ++storePsnWork.hitCount;
}
#else
INCLUDE_ASM(dbgHitDrawRectUpdate);
#endif

INCLUDE_ASM(dbgHitDrawRect);
INCLUDE_ASM(dbgHitDrawRectList);
INCLUDE_ASM(dbgHitDrawBox);

void dbgHitDrawCursorUpdate()
{
  if (D_08D3726C != 0x15C)
  {
    D_08D3726C = 0x15C;
    D_08D37268 = 0;
  }
  if (D_08D37268 < 10)
    D_08D37268++;
}

void dbgHitDrawCursorUpdateB(void)
{
  if (D_08D3726C != 0x15D)
  {
    D_08D3726C = 0x15D;
    D_08D37268 = 0;
  }
  if (D_08D37268 < 10)
    D_08D37268++;
}

void dbgHitDrawCursorUpdateC(void)
{
  if (D_08D3726C != 0x15E)
  {
    D_08D3726C = 0x15E;
    D_08D37268 = 0;
  }
  if (D_08D37268 < 10)
    D_08D37268++;
}

void dbgHitDrawCursorUpdateD(void)
{
  if (D_08D3726C != 0x15F)
  {
    D_08D3726C = 0x15F;
    D_08D37268 = 0;
  }
  if (D_08D37268 < 10)
    D_08D37268++;
}

INCLUDE_ASM(dbgHitDrawCursorProc);
INCLUDE_ASM(dbgHitDrawCursor);
INCLUDE_ASM(dbgEditCollectHits);
INCLUDE_ASM(dbgHitDrawAll);
INCLUDE_ASM(dbgHitDrawHeights);
INCLUDE_ASM(dbgHitEditBox);

#ifdef NON_MATCHING
/* 923 real positional diffs: larger retail frame, remaining case layout and scheduling; literal and jump-table relocations also differ */
void dbgHitEditMenu(void)
{
    dbgHitEditor_t *edit = &D_08D371AC;
    char text[256];

    dbgCameraMode.fldCameraOffsetPtr = NULL;
    edit->cursor.pos.vz = dbgCameraMode.dbgHitEditMenuWork[2];
    edit->cursor.pos.vx = dbgCameraMode.dbgHitEditMenuWork[0];
    if (sysPadCheckHeld(0x4000) && sysPadCheckHeld(0x8000)) {
        if (sysPadGetRepeatBits(0x10)) {
            dbgCameraMode.dbgHitEditMenuWork[1] += 16;
        } else if (sysPadGetRepeatBits(0x40)) {
            dbgCameraMode.dbgHitEditMenuWork[1] -= 16;
        }
    }
    edit->cursor.pos.vy = dbgCameraMode.dbgHitEditMenuWork[1];
    edit->cursorBlink = (edit->cursorBlink + 1) % 2;

    switch (edit->mode) {
    case 11:
        if (D_08D3726C != 0x140) {
            D_08D3726C = 0x140;
            D_08D37268 = 0;
        }
        if (D_08D37268 < 10) {
            D_08D37268++;
        }
        break;
    case 13:
        dbgModelMenuState.active = 0;
        edit->mode = edit->previousMode;
        break;
    case 12:
        dbgEditCollectHits();
        edit->mode = edit->previousMode;
        break;
    case 10: {
        s32 cursor = edit->strokeCursor;
        s32 moved = 1;
        sprintf(text, "%s( %d )", "one-stroke mode", cursor);
        sceGuDebugPrint(10, 90, -1, text);
        if (sysPadGetRepeatBits(0x10)) {
            cursor--;
        } else {
            moved = 0;
            if (sysPadGetRepeatBits(0x40)) {
                cursor++;
                moved = 1;
            }
        }
        if (cursor > 0) {
            cursor = 0;
        } else if (cursor < 0) {
            cursor = 0;
        }
        if (sysPadCheckTrigger(0x2000)) {
            sndPlaySe(0, 0);
            if ((edit->flags >> cursor) & 1) {
                if (edit->flags & 1) {
                    if (edit->pendingPointCount != 0) {
                        edit->pendingPointCount = 0;
                    }
                }
                edit->flags &= ~(1 << cursor);
            } else {
                edit->flags |= 1 << cursor;
            }
        }
        if (sysPadCheckTrigger(0x4000)) {
            edit->mode = 7;
            cursor = 0;
        }
        if (moved) {
            sndPlaySe(0, 2);
        }
        edit->strokeCursor = cursor;
        break;
    }
    case 9: {
        s32 cursor = dbgModelMenuState.rotationCursor;
        char labels[3][12] = { " 8 ROT(y)", "360ROT(y)", "360ROT(x)" };
        char (*label)[12];
        s32 i, y;

        if (!sysPadGetRepeatBits(0x10))
            goto moveRotationDown;
        cursor--;
    wrapRotationCursor:
        if (cursor >= 3) {
            cursor = 0;
        } else if (cursor < 0) {
            cursor = 2;
        }
        if (sysPadCheckTrigger(0x4000)) {
            edit->mode = 7;
        }
        if (sysPadCheckTrigger(0x2000)) {
            if (cursor == dbgModelMenuState.rotationMode) {
                cursor = 0;
                edit->mode = 7;
            }
            dbgModelMenuState.rotationMode = cursor;
        }
        dbgModelMenuState.rotationCursor = cursor;
        menuDrawRect(0x12, 0, 0, 480, 272, 0x80000000, 0x80000000, 0x80000000, 0x80000000);
        label = labels;
        i = 0;
        sceGuDebugPrint(300, 70, -1, "+:ROTATE MENU:+");
        y = 80;
        do {
            s32 x = 290;
            u32 color = 0xFF00FF00;
            if (cursor != i) {
                x = 300;
                color = -1;
            }
            ++i;
            sceGuDebugPrint(x, y, color, *label);
            y += 8;
            ++label;
        } while (i != 3);
        break;

    moveRotationDown:
        cursor += sysPadGetRepeatBits(0x40) != 0;
        goto wrapRotationCursor;
    }
    case 8: {
        s32 cursor = dbgModelMenuState.displayCursor;
        char labels[3][16] = { "TEXTURE", "WIRE", "GLOU" };
        char (*label)[16];
        s32 i, y;

        if (!sysPadGetRepeatBits(0x10))
            goto moveDisplayDown;
        cursor--;
    wrapDisplayCursor:
        if (cursor >= 3) {
            cursor = 0;
        } else if (cursor < 0) {
            cursor = 2;
        }
        if (sysPadCheckTrigger(0x2000)) {
            if ((dbgModelMenuState.displayFlags >> cursor) & 1) {
                dbgModelMenuState.displayFlags &= ~(1 << cursor);
            } else {
                dbgModelMenuState.displayFlags |= 1 << cursor;
            }
        }
        if (sysPadCheckTrigger(0x4000)) {
            edit->mode = 7;
            cursor = 0;
        }
        dbgModelMenuState.displayCursor = cursor;
        menuDrawRect(0x12, 0, 0, 480, 272, 0x80000000, 0x80000000, 0x80000000, 0x80000000);
        label = labels;
        i = 0;
        sceGuDebugPrint(300, 70, -1, "+:MODEL MENU:+");
        y = 80;
        do {
            s32 x = 290;
            u32 color = 0xFF00FF00;
            if (cursor != i) {
                x = 300;
                color = -1;
            }
            ++i;
            sceGuDebugPrint(x, y, color, *label);
            y += 8;
            ++label;
        } while (i != 3);
        break;

    moveDisplayDown:
        cursor += sysPadGetRepeatBits(0x40) != 0;
        goto wrapDisplayCursor;
    }
    case 7: {
        s32 cursor = edit->menuCursor;
        char labels[6][32] = { "mode_DRAW", "mode_ROT", "mode_LINE", "CONFIG", "SAVE", "EXIT" };
        char (*label)[32];
        s32 moved = 1;
        s32 i, y;

        if (sysPadGetRepeatBits(0x10)) {
            cursor--;
        } else {
            moved = 0;
            if (sysPadGetRepeatBits(0x40)) {
                cursor++;
                moved = 1;
            }
        }
        if (cursor >= 6) {
            cursor = 0;
        } else if (cursor < 0) {
            cursor = 5;
        }
        if (sysPadCheckTrigger(0x4000)) {
            sndPlaySe(0, 1);
            edit->mode = edit->previousMode;
        } else if (sysPadCheckTrigger(0x2000)) {
            sndPlaySe(0, 0);
            switch (cursor) {
            case 0:
                edit->mode = 8;
                break;
            case 1:
                edit->mode = 9;
                break;
            case 2:
                edit->mode = 10;
                break;
            case 3:
                edit->mode = 11;
                break;
            case 4:
                edit->mode = 12;
                break;
            case 5:
                edit->mode = 13;
                break;
            }
            cursor = 0;
        }
        edit->menuCursor = cursor;
        if (moved) {
            sndPlaySe(0, 2);
        }
        menuDrawRect(0x12, 0, 0, 480, 272, 0x80000000, 0x80000000, 0x80000000, 0x80000000);
        label = labels;
        sceGuDebugPrint(300, 70, -1, "+:HIT EDT MENU:+");
        i = 0;
        y = 80;
        do {
            s32 x = 290;
            u32 color = 0xFF00FF00;
            if (cursor != i) {
                x = 300;
                color = -1;
            }
            ++i;
            sceGuDebugPrint(x, y, color, *label);
            y += 8;
            ++label;
        } while (i != 6);
        break;
    }
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5: {
        s16 mode;
        evtInitFadeWorkB_t *line;
        evtInitFadeWorkD_t *rect;

        sprintf(text, "%s( %d )", "X", edit->cursor.pos.vx);
        sceGuDebugPrint(10, 60, -1, text);
        sprintf(text, "%s( %d )", "Y", edit->cursor.pos.vy);
        sceGuDebugPrint(10, 70, -1, text);
        sprintf(text, "%s( %d )", "Z", edit->cursor.pos.vz);
        sceGuDebugPrint(10, 80, -1, text);
        if (sysPadCheckTrigger(8)) {
            edit->previousMode = edit->mode;
            edit->mode = 7;
            mode = 7;
        } else {
            mode = edit->mode;
        }
        if (mode == 0) {
            s32 speed = edit->movementSpeed * 32;
            menuDrawRect(0x12, 10, 90, 120, 8, 0x80000000, 0x80000000, 0x80000000, 0x80000000);
            sceGuDebugPrint(10, 90, -1, "mode : Line Hit");
            switch (D_08D371A8) {
            case 0:
                menuDrawRect(0x12, 10, 120, 152, 8, 0x80000000, 0x80000000, 0x80000000, 0x80000000);
                sceGuDebugPrint(10, 120, -1, "(O):put start point");
                menuDrawRect(0x12, 10, 130, 104, 8, 0x80000000, 0x80000000, 0x80000000, 0x80000000);
                sceGuDebugPrint(10, 130, -1, "(H):line take");
                menuDrawRect(0x12, 10, 140, 120, 8, 0x80000000, 0x80000000, 0x80000000, 0x80000000);
                sceGuDebugPrint(10, 140, -1, "(A):mode switch");
                menuDrawRect(0x12, 10, 150, 168, 8, 0x80000000, 0x80000000, 0x80000000, 0x80000000);
                sceGuDebugPrint(10, 150, -1, "(SELECT): delete line");
                break;
            case 1:
                if (edit->pendingPointCount % 2 != D_08D371A8) {
                    menuDrawRect(0x12, 10, 130, 96, 8, 0x80000000, 0x80000000, 0x80000000, 0x80000000);
                    sceGuDebugPrint(10, 130, -1, "(O):put line");
                } else {
                    menuDrawRect(0x12, 10, 120, 136, 8, 0x80000000, 0x80000000, 0x80000000, 0x80000000);
                    sceGuDebugPrint(10, 120, -1, "(O):put end point");
                }
                break;
            case 2:
                menuDrawRect(0x12, 10, 120, 96, 8, 0x80000000, 0x80000000, 0x80000000, 0x80000000);
                sceGuDebugPrint(10, 120, -1, "(O):line set");
                break;
            }
            if (sysPadCheckHeld(0x8000)) {
                speed = edit->movementSpeed;
            }
            switch (edit->dragging) {
            case 1: {
                s16 dx = edit->cursor.pos.vx - edit->drag.origin.pos.vx;
                s16 dz = edit->cursor.pos.vz - edit->drag.origin.pos.vz;
                evtInitFadeWork_t *point = edit->selectedLine->p0;
                point->pos.vz = dz + edit->drag.endpoint[0].pos.vz;
                point->pos.vx = dx + edit->drag.endpoint[0].pos.vx;
                point = edit->selectedLine->p1;
                point->pos.vz = dz + edit->drag.endpoint[1].pos.vz;
                point->pos.vx = dx + edit->drag.endpoint[1].pos.vx;
                if (sysPadCheckTrigger(0x2000)) {
                    edit->dragging = 0;
                }
                break;
            }
            case 0:
                edit->selectedLine = fldObjCheckHitInRangeProcC(&edit->cursor.pos.vx, 0, dbgModelMenuState.hitListIndex);
                if (sysPadCheckTrigger(0x2000)) {
                    evtFadeWork_t *fade;
                    evtInitFadeWork_t **pointTail;
                    evtInitFadeWork_t *point;
                    s32 pointCount;
                    s32 index;

                    sndPlaySe(0, 0);
                    index = dbgModelMenuState.hitListIndex;
                    fade = evtGetFadeWork();
                    pointTail = &fade->cur0[index];
                    (*pointTail)->next = evtPoolAlloc(1, &fade->free0, sizeof(evtInitFadeWork_t));
                    *pointTail = (*pointTail)->next;
                    (*pointTail)->next = NULL;
                    point = *pointTail;
                    pointCount = edit->pendingPointCount + 1;
                    edit->pendingPoint[edit->pendingPointCount] = point;
                    edit->pendingPointCount = pointCount;
                    point->coords.xWord = edit->cursor.pos.vx;
                    point->coords.zWord = edit->cursor.pos.vz;
                    if (D_08D371A8 != 1) {
                        D_08D371A8 = 1;
                    } else {
                        D_08D371A8 = 0;
                    }
                    if (pointCount % 2 == 0) {
                        evtInitFadeWorkB_t **lineTail;
                        index = dbgModelMenuState.hitListIndex;
                        edit->pendingPointCount = 0;
                        fade = evtGetFadeWork();
                        lineTail = &fade->cur1[index];
                        (*lineTail)->next = evtPoolAlloc(1, &fade->free1, sizeof(evtInitFadeWorkB_t));
                        *lineTail = (*lineTail)->next;
                        (*lineTail)->next = NULL;
                        (*lineTail)->p0 = edit->pendingPoint[0];
                        (*lineTail)->d8.w[0].b[0] = 255;
                        (*lineTail)->p1 = edit->pendingPoint[1];
                        (*lineTail)->d8.w[0].b[1] = 255;
                        (*lineTail)->d8.w[0].b[2] = 0;
                        (*lineTail)->d8.w[0].b[3] = 3;
                        (*lineTail)->d8.w[1].b[0] = 0;
                        if (edit->flags & 1) {
                            edit->pendingPointCount++;
                            edit->pendingPoint[0] = edit->pendingPoint[1];
                        }
                    }
                }
                if (edit->pendingPointCount % 2 != 1) {
                    if (sysPadCheckTrigger(0x1000)) {
                        edit->mode = (edit->mode + 1) % 6;
                    } else if (sysPadCheckTrigger(1)) {
                        evtInitFadeWorkB_t *selected = edit->selectedLine;
                        if (selected != NULL) {
                            evtFadeWork_t *fade = evtGetFadeWork();
                            evtInitFadeWork_t *p0 = selected->p0;
                            evtInitFadeWork_t *p1 = selected->p1;
                            evtInitFadeWorkB_t *prev = &fade->head1[dbgModelMenuState.hitListIndex];
                            evtInitFadeWorkB_t *cur = prev->next;

                            for (; cur != NULL; cur = prev->next) {
                                if (cur == selected) {
                                    evtPoolFree(&cur, &fade->cur1[dbgModelMenuState.hitListIndex], &fade->free1, prev, sizeof(*cur));
                                    prev = cur;
                                } else {
                                    if (p0 != NULL && (cur->p0 == p0 || cur->p1 == p0)) {
                                        p0 = NULL;
                                    }
                                    if (p1 != NULL && (cur->p0 == p1 || cur->p1 == p1)) {
                                        p1 = NULL;
                                    }
                                    prev = cur;
                                }
                            }
                            if (p0 != NULL) {
                                evtInitFadeWork_t *prevPoint, *curPoint;
                                fade = evtGetFadeWork();
                                prevPoint = &fade->head0[dbgModelMenuState.hitListIndex];
                                for (curPoint = prevPoint->next; curPoint != NULL; curPoint = curPoint->next) {
                                    if (curPoint == p0) {
                                        evtPoolFree(&curPoint, &fade->cur0[dbgModelMenuState.hitListIndex], &fade->free0, prevPoint, sizeof(*curPoint));
                                        break;
                                    }
                                    prevPoint = curPoint;
                                }
                            }
                            if (p1 != NULL) {
                                evtInitFadeWork_t *prevPoint, *curPoint;
                                fade = evtGetFadeWork();
                                prevPoint = &fade->head0[dbgModelMenuState.hitListIndex];
                                for (curPoint = prevPoint->next; curPoint != NULL; curPoint = curPoint->next) {
                                    if (curPoint == p1) {
                                        evtPoolFree(&curPoint, &fade->cur0[dbgModelMenuState.hitListIndex], &fade->free0, prevPoint, sizeof(*curPoint));
                                        break;
                                    }
                                    prevPoint = curPoint;
                                }
                            }
                        }
                    } else if (sysPadCheckTrigger(0x8000) && edit->selectedLine != NULL) {
                        evtInitFadeWork_t *p0 = edit->selectedLine->p0;
                        edit->drag.origin = edit->cursor;
                        edit->dragging = 1;
                        edit->drag.endpoint[0] = p0->coords;
                        D_08D371A8 = 2;
                        edit->drag.endpoint[1] = edit->selectedLine->p1->coords;
                    }
                } else {
                    struct {
                        evtInitFadeWork_t point;
                        evtHitEndpoints_t endpoints;
                    } preview;
                    preview.point.coords = edit->cursor;
                    preview.endpoints.p0 = edit->pendingPoint[0];
                    preview.endpoints.p1 = &preview.point;
                    dbgHitDrawLine(&preview.endpoints, 0x800000FF);
                }
                break;
            }
            if (!sysPadCheckHeld(0x4000)) {
                dbgGetPadMoveVec(speed);
            }
            dbgHitDrawHeights();
            dbgHitDrawCursor();
            if (edit->selectedLine != NULL) {
                dbgHitDrawLine(&edit->selectedLine->endpoints, 0xFF40FF80);
            }
        } else {
            switch (mode) {
            case 1:
                edit->mode = 2;
                break;
            case 2:
                dbgHitEditBox();
                break;
            case 3:
                edit->mode = 0;
                break;
            }
        }
        for (line = evtGetFadeWork()->head1[0].next; line != NULL; line = line->next) {
            dbgHitDrawLine(&line->endpoints, 0xFF0000FF);
        }
        for (line = evtGetFadeWork()->head1[1].next; line != NULL; line = line->next) {
            dbgHitDrawLine(&line->endpoints, 0xFF0000FF);
        }
        for (rect = evtGetFadeWork()->head3[0].next; rect != NULL; rect = rect->next) {
            dbgHitDrawRect(&rect->rect, 0x80800000);
        }
        for (rect = evtGetFadeWork()->head3[1].next; rect != NULL; rect = rect->next) {
            dbgHitDrawRect(&rect->rect, 0x80800000);
        }
        break;
    }
    }
}
#else
INCLUDE_ASM(dbgHitEditMenu);
#endif

INCLUDE_ASM(dbgHitEditMenuNopInit);

void dbgHitEditMenuNop(void)
{
}

INCLUDE_ASM(dbgModelPrintLoop);

void dbgAttrEditMenuUpdate(void)
{
  if (D_08D372A4 != 0x19A)
  {
    D_08D372A4 = 0x19A;
    D_08D372A0 = 0;
  }
  if (D_08D372A0 < 10)
    D_08D372A0++;
}

void dbgAttrEditMenuUpdateB(void)
{
  if (D_08D372A4 != 0x1A4)
  {
    D_08D372A4 = 0x1A4;
    D_08D372A0 = 0;
  }
  if (D_08D372A0 < 10)
    D_08D372A0++;
}

void dbgAttrEditMenuUpdateC(void)
{
  if (D_08D372A4 != 0x1C2)
  {
    D_08D372A4 = 0x1C2;
    D_08D372A0 = 0;
  }
  if (D_08D372A0 < 10)
    D_08D372A0++;
}

INCLUDE_ASM(dbgModelMenuSet);
INCLUDE_ASM(dbgAttrEditMenu);
