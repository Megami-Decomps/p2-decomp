#include "common.h"
#include "battle/btlOrder.h"
#include "casino/bngBingo.h"
#include "debug/dbgEditSave.h"
#include "debug/dbgHit.h"
#include "debug/dbgModelMenu.h"
#include "dungeon/cmbMap.h"
#include "field/fldAutoMap.h"
#include "field/fldBg.h"
#include "field/fldCamera.h"
#include "field/fldQuest.h"
#include "lib/libc/libc.h"
#include "lib/sceGu/sceGuCallback.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysMain.h"

static inline __attribute__((always_inline)) void dbgModelEditPrint(s32 x, s32 y, s16 width, const char *text)
{
    menuDrawRect(0x12, x, y, width, 8, 0x80000000, 0x80000000, 0x80000000, 0x80000000);
    sceGuDebugPrint(x, y, -1, text);
}

INCLUDE_ASM(dbgModelMenuSetB);
INCLUDE_ASM(dbgOfsEditMenu);
INCLUDE_ASM(dbgModelMenuSetC);

#ifdef NON_MATCHING
/* 869 words differ (882 vs 889 total): switch and return block layout, scheduling/register allocation, and split literal data */
void dbgModelEditUpdate(void)
{
    dbgModelEditor_t *editor = &D_08D372E0;
    char text[256];
    s32 editingVisibility;

    dbgCameraMode.fldCameraOffsetPtr = NULL;
    switch (editor->state) {
    case 4: {
        s32 saved = 0;

        dbgModelEditPrint(20, 200, 200, "SAVE? : OK(0) / CANCEL(X)");
        if (sysPadCheckTrigger(0x2000)) {
            sndPlaySe(0, 0);
            saved = 1;
            dbgEditSaveEmk(mapModelWork);
        }
        if (sysPadCheckTrigger(0x4000)) {
            sndPlaySe(0, 1);
            editor->state = 1;
        } else if (saved) {
            editor->state = 1;
        }
        break;
    }
    case 6:
        editor->state = 1;
        break;
    case 5:
        editor->state = 6;
        break;
    case 2: {
        s32 step;

        sprintf(text, "COLOR \r B=%d \f G=%d \n R=%d", editor->preview.blue, editor->preview.green, editor->preview.red);
        dbgModelEditPrint(10, 220, strlen(text) * 8, text);
        step = sysPadCheckHeld(0x4000) ? 16 : 1;
        if (sysPadGetRepeatBits(0x20))
            editor->preview.blue += step;
        if (sysPadGetRepeatBits(0x10))
            editor->preview.green += step;
        if (sysPadGetRepeatBits(0x80))
            editor->preview.red += step;
        if (sysPadGetRepeatBits(0x8000))
            editor->preview.blue -= step;
        if (sysPadGetRepeatBits(0x1000))
            editor->preview.green -= step;
        if (sysPadGetRepeatBits(0x2000))
            editor->preview.red -= step;
        if (sysPadCheckTrigger(1))
            editor->state = 1;
        break;
    }
    case 0:
        editor->state = 1;
        editor->preview.blue = 0x70;
        editor->preview.height = 0x44;
        editor->preview.green = 0xF0;
        editor->preview.red = 0xE0;
        editor->preview.width = 0x44;
        break;
    case 7:
        dbgModelMenuState.active = 0;
        break;
    case 1:
        if (sysPadCheckTrigger(8)) {
            s8 cursor = 0;
            s32 cursorSpacing = 0;
            s32 cursorHeight = 0;

            sndPlaySe(0, 0x100);
            for (;;) {
                s32 cursorY = cursorSpacing + cursorHeight + 165;

                dbgModelEditPrint(410, 150, 80, "++ MENU ++");
                dbgModelEditPrint(410, cursorY, 64, ">      <");
                dbgModelEditPrint(410, 165, 64, " SAVE   ");
                dbgModelEditPrint(410, 175, 64, " EXIT   ");
                dbgModelEditPrint(410, 185, 64, " CANCEL ");
                if (sysPadCheckTriggerBits(0x10)) {
                    cursor--;
                    cursorSpacing = cursor * 2;
                    cursorHeight = cursor * 8;
                    if (cursor < 0) {
                        cursor = 2;
                        goto cursorWrapped;
                    }
                } else if (sysPadCheckTriggerBits(0x40)) {
                    cursor++;
                    cursorSpacing = cursor * 2;
                    cursorHeight = cursor * 8;
                    if (cursor >= 3) {
                        cursor = 0;
                        goto cursorWrapped;
                    }
                } else if (sysPadCheckTrigger(0x4000)) {
                    sndPlaySe(0, 1);
                    editor->state = 7;
                    break;
                } else if (sysPadCheckTrigger(0x2000)) {
                    sndPlaySe(0, 0);
                    switch (cursor) {
                    case 0:
                        editor->state = 4;
                        return;
                    case 1:
                        editor->state = 7;
                        return;
                    case 2:
                        goto closeMenu;
                    }
                }
                sysWaitFrame(0);
                continue;
            cursorWrapped:
                sndPlaySe(0, 2);
                cursorSpacing = cursor * 2;
                cursorHeight = cursor * 8;
                sysWaitFrame(0);
            }
        closeMenu:
            editingVisibility = 0;
        } else if (sysPadCheckHeld(1)) {
            dbgModelEditPrint(410, 150, 128, "++ Scale mode ++");
            if (sysPadCheckHeld(0x10))
                editor->preview.height += 16;
            if (sysPadCheckHeld(0x40))
                editor->preview.height -= 16;
            if (sysPadCheckHeld(0x80))
                editor->preview.width -= 16;
            if (sysPadCheckHeld(0x20))
                editor->preview.width += 16;
            editingVisibility = 0;
        } else if (sysPadCheckHeld(0x8000)) {
            evtCModelEdit_t *obj = NULL;
            s32 y;

            dbgModelEditPrint(40, 150, 152, "++ OFS / Visivle ++");
            dbgModelEditPrint(40, 165, 168, "O/X: visible = ON/OFF");
            dbgModelEditPrint(40, 175, 160, "L/R: offset  = - / +");
            for (y = -128; y < 128; y++) {
                obj = dbgModelEditUpdateProc(dbgCameraMode.dbgHitEditMenuWork[0], y, dbgCameraMode.dbgHitEditMenuWork[2]);
                if (obj != NULL)
                    break;
            }
            if (obj != NULL) {
                s8 *offset = &obj->draw.offsets[fldCameraInitValueD.viewIndex];

                editor->selected = obj;
                if (sysPadCheckTrigger(0x2000))
                    obj->modelEditFlags &= ~(1u << (fldCameraInitValueD.viewMaskIndex & 31));
                else if (sysPadCheckTrigger(0x4000))
                    obj->modelEditFlags |= 1u << (fldCameraInitValueD.viewMaskIndex & 31);
                if (sysPadCheckTriggerBits(0x80))
                    *offset = 120;
                if (sysPadCheckTriggerBits(0x20))
                    *offset = -120;
                if ((obj->modelEditFlags >> (fldCameraInitValueD.viewMaskIndex & 31)) & 1)
                    memcpy(text, "visible( OFF )", sizeof("visible( OFF )"));
                else
                    memcpy(text, "visible( O N )", sizeof("visible( O N )"));
                dbgModelEditPrint(20, 90, strlen(text) * 8, text);
                sprintf(text, "offset ( %d )", -*offset);
                dbgModelEditPrint(20, 100, strlen(text) * 8, text);
            } else {
                dbgModelEditPrint(40, 130, 152, "ERROR: hndl == NULL");
            }
            editingVisibility = 1;
        } else if (sysPadCheckHeld(0x1000)) {
            s32 dir;

            dbgModelEditPrint(40, 150, 136, "++ Rotate mode ++");
            dir = editor->preview.direction;
            dir -= sysPadCheckTriggerBits(0x80) != 0;
            dir += sysPadCheckTriggerBits(0x20) != 0;
            if (dir >= 8)
                dir = 0;
            else if (dir < 0)
                dir = 7;
            editor->preview.direction = dir;
            editingVisibility = 0;
        } else if (sysPadCheckTrigger(0x2000)) {
            sndPlaySe(0, 0);
            dbgModelEditUpdateInit(editor->preview.x, editor->preview.y, editor->preview.z, editor->preview.direction,
                                   editor->preview.width, editor->preview.height, editor->preview.blue, editor->preview.green,
                                   editor->preview.red, editor->preview.hiddenViews, editor->preview.offsets);
            editingVisibility = 0;
        } else if (sysPadCheckTrigger(0x4000)) {
            s32 y;

            for (y = -128; y < 128; y++) {
                evtCModelEdit_t *obj = dbgModelEditUpdateProc(dbgCameraMode.dbgHitEditMenuWork[0], y, dbgCameraMode.dbgHitEditMenuWork[2]);
                if (obj != NULL) {
                    sndPlaySe(0, 0x105);
                    obj->flags |= 1;
                    break;
                }
            }
            editingVisibility = 0;
        } else {
            dbgModelEditPrint(40, 150, 104, "++ Control ++");
            dbgModelEditPrint(40, 165, 168, " START : Save  / Exit");
            dbgModelEditPrint(40, 175, 184, " O / X : Enter / Delete");
            dbgModelEditPrint(40, 185, 120, "   A+  : Rotate");
            dbgModelEditPrint(40, 195, 192, "   H+  : Offset/ Visible");
            dbgModelEditPrint(40, 205, 112, "SELECT+: Scale");
            dbgGetPadMoveVec(0x10);
            editingVisibility = 0;
        }

        sprintf(text, "POS( %ld, %ld, %ld )", (long)dbgCameraMode.dbgHitEditMenuWork[0],
                (long)(dbgCameraMode.dbgHitEditMenuWork[1] - 32), (long)dbgCameraMode.dbgHitEditMenuWork[2]);
        dbgModelEditPrint(20, 260, strlen(text) * 8, text);
        sprintf(text, "dir : %ld", (long)editor->preview.direction);
        dbgModelEditPrint(20, 60, strlen(text) * 8, text);
        sprintf(text, "WH( %d, %d )", editor->preview.width, editor->preview.height);
        dbgModelEditPrint(20, 70, strlen(text) * 8, text);
        editor->preview.z = dbgCameraMode.dbgHitEditMenuWork[2];
        editor->preview.x = dbgCameraMode.dbgHitEditMenuWork[0];
        editor->preview.y = dbgCameraMode.dbgHitEditMenuWork[1] - 32;
        {
            s8 *offset = editor->preview.offsets;
            s8 *end = editor->preview.offsets + 8;

            do {
                *offset++ = 120;
            } while (offset != end);
        }
        if (!editingVisibility)
            mapDrawBgObj(&editor->preview, 4096);
        break;
    }
}
#else
INCLUDE_ASM(dbgModelEditUpdate);
#endif
