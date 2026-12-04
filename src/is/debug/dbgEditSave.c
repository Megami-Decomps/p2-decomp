#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "casino/bjBlackjack.h"
#include "debug/dbgEditSave.h"
#include "debug/dbgHit.h"
#include "debug/dbgMenu.h"
#include "debug/dbgModelMenu.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "event/evtScript.h"
#include "field/fldBg.h"
#include "field/fldCamera.h"
#include "field/fldChara.h"
#include "field/fldGroup.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "lib/libc/libc.h"
#include "lib/sceGu/sceGuCallback.h"
#include "menu/menuCommon.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "section/sceStub_text.h"
#include "sound/sndControl.h"
#include "system/sysMain.h"

static inline void menuStaffCreditClearAlphas(menuStaffCreditWork_t *work)
{
    s32 *alpha = work->alphas;
    s32 i = 0;

    do {
        *alpha++ = 0;
    } while (++i != 14);
}
static inline void menuStaffCreditStartPictures(menuStaffCreditWork_t *work)
{
    work->image = 1;
    work->imageState = 0;
    work->prevImage = 0;
    sysCallbackRemove(menuStaffCreditDrawCallback);
    sysCallbackAdd(menuStaffCreditDrawCallback, 0);
}
static inline const u32 *menuStaffCreditPageEntries(s32 page)
{
    s32 bytes = page * (s32)sizeof(menuStaffCreditPage_t) - (s32)sizeof(menuStaffCreditPage_t);
    const menuStaffCreditPage_t *record = (const void *)((const u8 *)&menuStaffCreditTable + bytes);
    return record->entries;
}

static inline __attribute__((always_inline)) s32 menuStaffCreditFadeIn(s32 page, s32 step)
{
    const u32 *entry = menuStaffCreditPageEntries(page);
    menuStaffCreditWork_t *work = menuStaffCreditWork;
    s32 i = 0;
    s32 busy = 0;

    do {
        s32 alpha;

        if (*entry == 0) {
            break;
        }
        alpha = work->alphas[i];
        if (alpha < 255) {
            if (i == 0 || work->alphas[i - 1] >= 65) {
                work->alphas[i] = alpha + step;
                if (alpha + step >= 256) {
                    work->alphas[i] = 255;
                }
            }
            busy = 1;
        } else if (alpha >= 256) {
            work->alphas[i] = 255;
        }
        entry++;
    } while (++i != 14);
    return busy;
}
static inline __attribute__((always_inline)) s32 menuStaffCreditFadeOut(s32 page, s32 step)
{
    const u32 *entry = menuStaffCreditPageEntries(page);
    menuStaffCreditWork_t *work = menuStaffCreditWork;
    s32 i = 0;
    s32 busy = 0;

    do {
        s32 alpha;

        if (*entry == 0) {
            break;
        }
        alpha = work->alphas[i];
        if (alpha > 0) {
            work->alphas[i] = alpha - step;
            busy = 1;
            if (alpha - step < 0) {
                work->alphas[i] = 0;
            }
        }
        entry++;
    } while (++i != 14);
    return busy;
}

static inline __attribute__((always_inline)) void dbgModelMenuPrepareDraw(void)
{
    mapLoadTexPagesNopC();
    evtStartScriptsSet();
    evtClearStartScriptsFlagCalc(0);
    evtClearStartScriptsFlagCalc(1);
    evtClearStartScriptsFlagCalcB(0);
    evtClearStartScriptsFlagCalcB(1);
    evtFadeLoadListsCalc(0);
    evtFadeLoadListsCalc(1);
}
static inline __attribute__((always_inline)) void dbgModelMenuPrintState(char *text, const char *state)
{
    sprintf(text, "STATE : %s", state);
    sceGuDebugPrint(10, 30, -1, text);
}

INCLUDE_ASM(sysScreenShotUpdate);
INCLUDE_ASM(sysScreenShotUpdateSync);
INCLUDE_ASM(sysScreenShotWaitVblank);
INCLUDE_ASM(sysScreenShotInitParam);
INCLUDE_ASM(sysScreenShotStart);
INCLUDE_ASM(menuStaffCreditSpawnParticle);
INCLUDE_ASM(menuStaffCreditDrawEntry);
INCLUDE_ASM(menuStaffCreditDraw);

#ifdef NON_MATCHING
/* 25 aligned diffs: fade-state register allocation and store schedule; local float literals */
void menuStaffCreditDrawCallback(void)
{
    menuStaffCreditWork_t *work = menuStaffCreditWork;
    u32 image;

    switch (work->imageState) {
    case 0: {
        s32 fadingOut = 1;
        s32 alpha = work->prevAlpha - 9;

        work->prevAlpha = alpha;
        if (alpha < 0) {
            work->prevAlpha = 0;
            fadingOut = 0;
        }
        work = menuStaffCreditWork;
        alpha = work->imageAlpha + 9;
        work->imageAlpha = alpha;
        if (alpha >= 256) {
            work->imageAlpha = 255;
            if (!fadingOut) {
                s32 state = work->imageState;
                s32 next = work->image;
                s32 done = next >= 7;

                work->prevAlpha = 255;
                work->imageState = state + 1;
                work->imageTimer = 0x541;
                work->prevImage = next;
                work->imageAlpha = 0;
                if (done) {
                    sysCallbackRemove(menuStaffCreditDrawCallback);
                }
            }
        }
        break;
    }
    case 1:
        if (work->imageTimer == 0) {
            work->imageState = 0;
            work->image = work->prevImage + 1;
        } else {
            work->imageTimer--;
        }
        break;
    }

    work = menuStaffCreditWork;
    image = work->prevImage - 1;
    if (image < 6) {
        drawCmdCreateSpriteDstAlpha(work->pictures[image], 47, ((u32)(u8)work->prevAlpha << 24) | 0xFFFFFF,
                                    0.0f, 0.0f, 192.0f, 256.0f, 1.0f, 16.0f);
    }
    work = menuStaffCreditWork;
    image = work->image - 1;
    if (image < 6) {
        drawCmdCreateSpriteDstAlpha(work->pictures[image], 47, ((u32)(u8)work->imageAlpha << 24) | 0xFFFFFF,
                                    0.0f, 0.0f, 192.0f, 256.0f, 1.0f, 16.0f);
    }
}
#else
INCLUDE_ASM(menuStaffCreditDrawCallback);
#endif

#ifdef NON_MATCHING
/* 190 aligned diffs: particle and alpha loop layout; generated state table */
void menuStaffCreditMain(void)
{
    void *file;
    u32 fileSize;
    s32 i;
    menuStaffCreditWork_t *work;
    s32 page;

    scePowerSetClockFrequency350(266, 266, 133);
    drawFreeScenePictures();
    work = (menuStaffCreditWork_t *)sysMemZalloc(sizeof(*work));
    menuStaffCreditWork = work;
    work->state = 0;
    do {
        sysWaitFrame(0);
    } while (fileUpdateLoadByIdAlloc(3000, &file, &fileSize, 0, 0x81240) != 1);

    i = 0;
    do {
        menuStaffCreditWork->pictures[i] = drawFindFreePictureSlot();
        drawLoadPictureFile(file, menuStaffCreditWork->pictures[i], i);
    } while (++i != 18);
    fileFreeBuf(file);
    sysWaitFrame(18);
    sndStopStream(0);
    while (btlStreamCheckActive(0)) {
    }
    sndPlayBgmDefault(7, 0);

    work = menuStaffCreditWork;
    work->flags = 255;
    work->spriteAlpha = 0.0f;
    work = menuStaffCreditWork;
    work->spriteX = lit_F547_08c13524;
    work->animTimer = 0;
    work->spriteY = lit_F57_08c13528;
    work->pathDone = 0;
    i = 0;
    do {
        work->particles[i].scaleStep = 100;
        work->particles[i].percent = 0.0f;
        work->particles[i].scale = 1;
    } while (++i != 164);
    {
        menuStaffCreditWork_t *current = menuStaffCreditWork;
        work->flag = 0;
        work->pathIndex = 0;
        work->valueO = 0;
        work = current;
    }
    menuStaffCreditClearAlphas(work);
    work->prevAlpha = 0;
    work->drawCmd = 0;
    work->wait = 0;
    work->fadeAlpha = 0;
    work->prevImage = 0;
    work->image = 0;
    work->imageAlpha = 0;
    sysCallbackRemove(menuStaffCreditDraw);
    sysCallbackAdd(menuStaffCreditDraw, 0);
    sysCallbackRemove(menuStaffCreditUpdateParticles);
    sysCallbackAdd(menuStaffCreditUpdateParticles, 0);

    for (;;) {
        sysWaitFrame(0);
        work = menuStaffCreditWork;
        switch (work->state) {
        case 0:
            menuSetBgOn(1);
            drawFadeInBlack(8);
            drawFadeWait();
            menuStripInit(1);
            menuStripBaseX = 432;
            menuStaffCreditWork->state = 1;
            break;

        case 1:
            if (work->pathDone) {
                work->state = 2;
                work = menuStaffCreditWork;
                work->drawCmd++;
                menuStaffCreditClearAlphas(work);
                if (work->drawCmd >= 61) {
                    work->drawCmd = 0;
                } else if (work->drawCmd == 2) {
                    menuStaffCreditStartPictures(work);
                }
            }
            break;

        case 2:
            page = work->drawCmd;
            if (page && menuStaffCreditFadeIn(page, 64)) {
                goto checkSkip;
            }
            work = menuStaffCreditWork;
            work->wait = 90;
            work->state = 3;
            if (sysPadCheckTrigger(8)) {
                menuStaffCreditWork->state = 13;
            }
            break;

        case 4:
            page = work->drawCmd;
            if (page && menuStaffCreditFadeOut(page, 32)) {
                goto checkSkip;
            }
            work = menuStaffCreditWork;
            work->state = 5;
            work->wait = 30;
            goto checkSkip;

        case 5:
            if (work->wait != 0) {
                work->wait--;
                goto checkSkip;
            }
            work = menuStaffCreditWork;
            work->drawCmd++;
            menuStaffCreditClearAlphas(work);
            if (work->drawCmd >= 61) {
                work->state = 6;
                work->drawCmd = 0;
            } else {
                if (work->drawCmd == 2) {
                    menuStaffCreditStartPictures(work);
                    work = menuStaffCreditWork;
                }
                work->state = 2;
            }
            goto checkSkip;

        case 6:
            if (work->fadeAlpha < 255) {
                work->fadeAlpha += 2;
                if (work->fadeAlpha >= 256) {
                    work->fadeAlpha = 255;
                }
            } else {
                menuSetBgOn(0);
                work = menuStaffCreditWork;
                work->state = 7;
                work->drawCmd = 61;
                work->alphas[0] = 0;
            }
            goto checkSkip;

        case 7:
            page = work->drawCmd;
            if (page && menuStaffCreditFadeIn(page, 2)) {
                goto checkSkip;
            }
            work = menuStaffCreditWork;
            work->state = 8;
            work->wait = 90;
            goto checkSkip;

        case 3:
            if (work->wait == 0) {
                work->state = 4;
            } else {
                work->wait--;
            }
            goto checkSkip;

        case 10:
            page = work->drawCmd;
            if (page && menuStaffCreditFadeIn(page, 2)) {
                goto checkSkip;
            }
            work = menuStaffCreditWork;
            work->state = 11;
            work->wait = 150;
            goto checkSkip;

        case 11:
            if (work->wait == 0) {
                work->state = 13;
            } else {
                work->wait--;
            }
            if (sysPadCheckTrigger(0x2000) || sysPadCheckTrigger(0x4000)) {
                menuStaffCreditWork->state = 13;
            }
            break;

        case 13:
            drawFadeOutBlack(2);
            drawFadeWait();
            menuStaffCreditWork->state = 14;
            break;

        case 8:
            if (work->wait == 0) {
                work->state = 9;
            } else {
                work->wait--;
            }
            goto checkSkip;

        case 9:
            page = work->drawCmd;
            if (page && menuStaffCreditFadeOut(page, 2)) {
                goto checkSkip;
            }
            work = menuStaffCreditWork;
            work->state = 10;
            work->drawCmd = 62;
            goto checkSkip;

        case 14:
            goto done;
        }
        continue;

checkSkip:
        if (sysPadCheckTrigger(8)) {
            menuStaffCreditWork->state = 13;
        }
    }

done:
    sysCallbackRemove(menuStaffCreditDrawCallback);
    sysCallbackRemove(menuStaffCreditUpdateParticles);
    sysCallbackRemove(menuStaffCreditDraw);
    sysMemFree(menuStaffCreditWork);
    drawFreeScenePictures();
}
#else
INCLUDE_ASM(menuStaffCreditMain);
#endif

INCLUDE_ASM(menuStaffCreditUpdateParticles);
INCLUDE_ASM(dbgEditorFree);
INCLUDE_ASM(dbgEditorInit);

#ifdef NON_MATCHING
/* 903 words differ (927 vs 947 total): GCC merges the shared camera setup suffix; block layout and split literal/jump-table data differ */
s32 dbgModelMenu(void)
{
    dbgModelMenuState_t *menu = &dbgModelMenuState;
    char text[256];
    s32 exit = 0;
    u16 displayFlags;

    if (sysPadCheckHeld(0x4000) && sysPadCheckHeld(0x200)) {
        fldLocation.field_248c = 0;
        D_08D3719C = 0;
        return 0;
    }

    if (dbgCameraMode.mode != 0)
        goto updateDebugCamera;
    fldCameraUpdate();
    dbgModelMenuPrepareDraw();
    displayFlags = menu->displayFlags;
    if (displayFlags & 1)
        goto drawModel;
    if (!(displayFlags & 2))
        goto afterModelLoop;

drawModelLoop:
    {
        mapModel_t *work;
        s32 i;

        sprintf(text, "CFC(%d):loop", 107);
        sceGuDebugPrint(10, 20, -1, text);
        work = mapModelWork;
        for (i = 0; i < work->modelCount; i++)
            dbgModelPrintLoop(&work->modelValue[i]);
    }
afterModelLoop:
    if (menu->displayFlags & 4) {
        sprintf(text, "CFC(%d):loop", 108);
        sceGuDebugPrint(10, 20, -1, text);
    }
    mapLoadTexPagesNopC();
    fldObjClearFlags(2);
    fldObjClearFlags(1);

    switch ((s8)menu->active) {
    case 1: {
        s32 cursor;

        dbgModelMenuPrintState(text, "MENU_DRAW_SWITCH");
        cursor = menu->displayCursor;
        {
            char labels[3][16] __attribute__((aligned(4))) = { "TEXTURE", "WIRE", "GLOU" };
            char (*label)[16];
            s32 i, y;

            if (sysPadGetRepeatBits(0x10))
                cursor--;
            else
                cursor += sysPadGetRepeatBits(0x40) != 0;
            if (cursor >= 3)
                cursor = 0;
            else if (cursor < 0)
                cursor = 2;
            if (sysPadCheckTrigger(0x2000)) {
                if ((menu->displayFlags >> cursor) & 1)
                    menu->displayFlags &= ~(1 << cursor);
                else
                    menu->displayFlags |= 1 << cursor;
            }
            if (sysPadCheckTrigger(0x4000)) {
                menu->active = 15;
                cursor = 0;
            }
            menu->displayCursor = cursor;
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
                i++;
                sceGuDebugPrint(x, y, color, *label);
                y += 8;
                label++;
            } while (i != 3);
        }
        break;
    }
    case 11:
        dbgModelMenuPrintState(text, "MENU_EVENT_HIT");
        break;
    case 10:
        dbgModelMenuPrintState(text, "MENU_STOP_HIT");
        dbgHitEditMenu();
        break;
    case 9:
        dbgModelMenuPrintState(text, "MENU_TEX_ANM_EDIT_INIT");
        menu->active = 8;
        /* fallthrough */
    case 8:
        dbgModelMenuPrintState(text, "MENU_TEX_ANM_EDIT");
        break;
    case 7:
        dbgModelMenuPrintState(text, "MENU_ATTR_EDIT_INIT");
        dbgModelMenuSet();
        menu->active = 6;
        /* fallthrough */
    case 6:
        dbgModelMenuPrintState(text, "MENU_ATTR_EDIT");
        if (menu->hitListIndex == 1)
            menu->active = 15;
        else
            dbgAttrEditMenu();
        break;
    case 5:
        dbgModelMenuPrintState(text, "MENU_OFFS_EDIT_INIT");
        dbgModelMenuSetB();
        D_08D3719C = 1;
        menu->active = 4;
        /* fallthrough */
    case 4:
        dbgModelMenuPrintState(text, "MENU_OFFS_EDIT");
        if (menu->hitListIndex == 1)
            menu->active = 15;
        else
            dbgOfsEditMenu();
        break;
    case 15: {
        s32 cursor;

        dbgModelMenuPrintState(text, "MENU_SELECT");
        cursor = menu->menuCursor;
        {
            char labels[13][16] __attribute__((aligned(4))) = {
                "-Free Ctrl-", "Draw mode", "Disp:NO/OFF", "Rotate", "HIT disp", "EDT Offset", "EDT Attr",
                "EDT AnmTex", "EDT Hit Set", "EDT Evt Set", "EDT Exitmk", "SnapShot", "-Exit-",
            };
            char (*label)[16];
            s32 i, y;
            s32 moved = 1;

            if (sysPadGetRepeatBits(0x10)) {
                cursor--;
            } else {
                moved = 0;
                if (sysPadGetRepeatBits(0x40)) {
                    cursor++;
                    moved = 1;
                }
            }
            if (cursor >= 13)
                cursor = 0;
            else if (cursor < 0)
                cursor = 12;

            if (sysPadCheckTrigger(0x4000)) {
                sndPlaySe(0, 1);
                menu->menuCursor = 0;
                menu->active = 0;
            } else if (sysPadCheckTrigger(0x2000)) {
                sndPlaySe(0, 0);
                switch (cursor) {
                case 0:
                    menu->active = 0;
                    break;
                case 1:
                    menu->active = 1;
                    break;
                case 2:
                    menu->active = 2;
                    break;
                case 3:
                    menu->active = 3;
                    break;
                case 4:
                    menu->active = 14;
                    break;
                case 5:
                    menu->active = 5;
                    break;
                case 6:
                    menu->active = 7;
                    break;
                case 7:
                    menu->active = 9;
                    break;
                case 8:
                    menu->active = 10;
                    break;
                case 9:
                    menu->active = 11;
                    break;
                case 10:
                    menu->active = 12;
                    break;
                case 11:
                    menu->active = 17;
                    break;
                case 12:
                    menu->active = 19;
                    break;
                }
                cursor = 0;
            }
            menu->menuCursor = cursor;
            if (moved)
                sndPlaySe(0, 2);
            menuDrawRect(0x12, 0, 0, 480, 272, 0x80000000, 0x80000000, 0x80000000, 0x80000000);
            label = labels;
            sceGuDebugPrint(300, 70, -1, "+:EDITOR MENU:+");
            i = 0;
            y = 80;
            do {
                s32 x = 290;
                u32 color = 0xFF00FF00;
                if (cursor != i) {
                    x = 300;
                    color = -1;
                }
                i++;
                sceGuDebugPrint(x, y, color, *label);
                y += 8;
                label++;
            } while (i != 13);
        }
        break;
    }
    case 14: {
        s16 cursor;

        dbgModelMenuPrintState(text, "MENU_HIT_DRAW_SWITCH");
        cursor = menu->hitDrawCursor;
        menuDrawRect(0x12, 10, 90, 120, 8, 0x80000000, 0x80000000, 0x80000000, 0x80000000);
        sceGuDebugPrint(10, 90, -1, "disp : draw Hit");
        if (sysPadCheckTrigger(0x4000)) {
            sndPlaySe(0, 1);
            menu->active = 15;
            cursor = 0;
        }
        menu->hitDrawCursor = cursor;
        break;
    }
    case 12:
        dbgModelMenuPrintState(text, "MENU_EXIT_MARK_EDIT_INIT");
        dbgModelMenuSetC();
        menu->active = 13;
        /* fallthrough */
    case 13:
        dbgModelMenuPrintState(text, "MENU_EXIT_MARK_EDIT");
        if (menu->hitListIndex == 1)
            menu->active = 15;
        else
            dbgModelEditUpdate();
        break;
    case 18:
        dbgModelMenuPrintState(text, "MENU_SNAP");
        menu->snapFrames = 0;
        menu->active = 0;
        break;
    case 17:
        dbgModelMenuPrintState(text, "MENU_SNAP_INIT");
        if (++menu->snapFrames == 3)
            menu->active = 18;
        break;
    case 3: {
        s32 cursor;

        dbgModelMenuPrintState(text, "MENU_ROT_SWITCH");
        cursor = menu->rotationCursor;
        {
            char labels[3][12] __attribute__((aligned(4))) = { " 8 ROT(y)", "360ROT(y)", "360ROT(x)" };
            char (*label)[12];
            s32 i, y;

            if (sysPadGetRepeatBits(0x10))
                cursor--;
            else
                cursor += sysPadGetRepeatBits(0x40) != 0;
            if (cursor >= 3)
                cursor = 0;
            else if (cursor < 0)
                cursor = 2;
            if (sysPadCheckTrigger(0x4000)) {
                menu->active = 15;
                cursor = 0;
            }
            if (sysPadCheckTrigger(0x2000)) {
                if (cursor == menu->rotationMode) {
                    menu->active = 15;
                    cursor = 0;
                }
                menu->rotationMode = cursor;
            }
            menu->rotationCursor = cursor;
            menuDrawRect(0x12, 0, 0, 480, 272, 0x80000000, 0x80000000, 0x80000000, 0x80000000);
            sceGuDebugPrint(300, 70, -1, "+:ROTATE MENU:+");
            label = labels;
            i = 0;
            y = 80;
            do {
                s32 x = 290;
                u32 color = 0xFF00FF00;
                if (cursor != i) {
                    x = 300;
                    color = -1;
                }
                sceGuDebugPrint(x, y, color, *label);
                sprintf(text, "%s( %d )", "ROTx", dbgCameraMode.rotX);
                sceGuDebugPrint(300, 10, -1, text);
                sprintf(text, "%s( %d )", "ROTy", dbgCameraMode.fldCameraRotY);
                sceGuDebugPrint(300, 20, -1, text);
                i++;
                y += 8;
                label++;
            } while (i != 3);
        }
        break;
    }
    case 2:
        dbgModelMenuPrintState(text, "MENU_ALL_OFF_SWITCH");
        menu->active = 0;
        break;
    case 0:
        dbgModelMenuPrintState(text, "MENU_NOP");
        D_08D3719C = 0;
        if (sysPadCheckTrigger(8))
            menu->active = 15;
        evtSelectUpdate();
        fldObjSetFlags(1);
        dbgGetPadMoveVec(0x20);
        break;
    case 19:
        exit = 1;
        break;
    }

    if (!sysPadCheckHeld(1)) {
        switch (menu->rotationMode) {
        case 0:
            fldObjSetFlags(2);
            dbgEventBgRotateCamera();
            break;
        case 1:
            if (sysPadCheckHeld(0x200))
                dbgCameraMode.fldCameraRotY += 16;
            if (sysPadCheckHeld(0x100))
                dbgCameraMode.fldCameraRotY -= 16;
            break;
        case 2:
            if (sysPadCheckHeld(0x200))
                dbgCameraMode.rotX += 16;
            if (sysPadCheckHeld(0x100))
                dbgCameraMode.rotX -= 16;
            break;
        }
    }
    return !exit;

updateDebugCamera:
    fldCameraCalcRotY();
    dbgModelMenuPrepareDraw();
    displayFlags = menu->displayFlags;
    if (!(displayFlags & 1)) {
        if (displayFlags & 2)
            goto drawModelLoop;
        goto afterModelLoop;
    }
drawModel:
    mapDrawModel(D_08D371A0->arc_file[2].data, D_08D371A0->arc_file[3].data);
    evtDrawBgObjs();
    if (menu->displayFlags & 2)
        goto drawModelLoop;
    goto afterModelLoop;
}
#else
INCLUDE_ASM(dbgModelMenu);
#endif

INCLUDE_ASM(dbgAttrEditMenuGet);
INCLUDE_ASM(dbgOfsEditMenuGet);
INCLUDE_ASM(dbgEditSaveEmk);
INCLUDE_ASM(dbgEditSaveAtr);
INCLUDE_ASM(dbgEditSaveOfs);
INCLUDE_ASM(dbgEditSaveHit);
INCLUDE_ASM(dbgEditorLoadEvent);
