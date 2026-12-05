#include "common.h"
#include "battle/btlAct.h"
#include "battle/btlActEffect.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEcm.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "camp/cmpSkill.h"
#include "camp/cmpTop.h"
#include "casino/bngBingo.h"
#include "debug/dbgMenu.h"
#include "dungeon/cmbMap.h"
#include "effect/efcEclipseMirror.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcRagnarok.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSummonGuards.h"
#include "effect/efcSys.h"
#include "event/evtAtex.h"
#include "event/evtModel.h"
#include "event/evtModelList.h"
#include "event/evtScript.h"
#include "event/evtTkEffect.h"
#include "facility/fclPersona.h"
#include "field/fldAutoMap.h"
#include "field/fldBg.h"
#include "field/fldCamera.h"
#include "field/fldChara.h"
#include "field/fldGroup.h"
#include "field/fldMain.h"
#include "field/fldParty.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "lib/sceGzip/sceGzip.h"
#include "menu/menuCommon.h"
#include "menu/menuPartyStatus.h"
#include "menu/menuWin.h"
#include "menu/mmpAnalyzeMember.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "shop/shopMain.h"
#include "sound/sndControl.h"
#include "system/sysItemCount.h"
#include "system/sysMain.h"
#include "title/ttlScreen.h"
#include "lib/sceGu/sceGuSetCallback2.h"
#include "system/sysBoot.h"

INCLUDE_DATA(evtQuakeWork);
INCLUDE_DATA(evtQuakeMove);
static inline u16 *evtMesRankName(u16 clears)
{
    u16 *name = evtQuestRankTable[31].name;
    if (clears != 0) {
        evtQuestRankScanEntry_t *entry;
        s32 i = 0;
        if (sysGameWork.questClearCount >= 10000U) {
            sysGameWork.questClearCount = 9999;
        }
        entry = evtQuestRankFuncTable;
        do {
            if (clears >= entry++->minClears) {
                name = evtQuestRankTable[i].name;
                break;
            }
        } while (++i != 32);
    }
    return name;
}
static inline void evtMesAppendRankName(evtMesWin_t *win, cmbTextWork_t *text, u16 *name)
{
    evtMesBlock_t *tail;
    u32 x;
    s32 width;
    evtMesLink_t next;

    evtMesTextSetSpeed(text, win->speed);
    x = win->x;
    width = fontGetStrWidth2(name);
    x += width;
    tail = win->tail;
    win->tail = (evtMesBlock_t *)text;
    next = tail->next;
    win->x = x;
    text->next = next;
    text->kind = 0;
    tail->next = EVTMES_LINK_FROM_BLOCK(text);
}

static inline s32 evtPicAbsDelta(s32 delta)
{
    return delta > -delta ? delta : -delta;
}
static inline void evtPicStartSlide(evtPicCreateWork_t *pic, u16 x, u16 y)
{
    s32 oldX = (s16)pic->x;
    s32 dx = oldX - (s16)x;
    s32 dy = (s16)pic->y - (s16)y;
    s16 stepY;
    s32 remainX, remainY;

    pic->x = x;
    pic->y = y;
    if (dy > 0) {
        stepY = 64;
    } else {
        stepY = dy < 0 ? -64 : 0;
    }
    remainX = evtPicAbsDelta(dx);
    remainY = evtPicAbsDelta(dy);
    pic->dstY = y;
    pic->remainY = remainY;
    pic->stepX = (s16)remainX / 8;
    pic->stepY = stepY;
    pic->count = oldX;
    pic->remainX = remainX;
}

static inline evtMesLink_t evtMesRecycleListHead(evtMesLink_t *head, evtMesPoolInitWork_t *pool)
{
    evtMesLink_t block = *head;
    evtMesBlock_t *node = EVTMES_BLOCK_FROM_LINK(block);

    *head = node->next;
    node->next = pool->next;
    pool->next = block;
    ++pool->count;
    return block;
}

INCLUDE_ASM(evtQuakeInit);

MATRIX *evtQuakeGetCamera(void)
{
    if (evtQuakeWork->level)
        return &evtQuakeWork->data->camera;
    return NULL;
}

INCLUDE_ASM(evtQuakeSetTarget);
INCLUDE_ASM(evtQuakeSetLevel);

void evtQuakeUpdate(void)
{
    evtQuakeWork_t *work = evtQuakeWork;
    evtQuakeMove_t *move = evtQuakeMove;
    evtQuakeData_t *data;
    MATRIX *camera;
    s32 level;
    s32 range;
    s32 r;
    s32 target;

    if (work->level == 0) {
        return;
    }
    move->offsetX += move->velX;
    move->count += move->speed;
    move->offsetZ += move->velZ;
    data = work->data;
    camera = &data->camera;
    camera->t[0] = move->baseX + (move->offsetX >> 16);
    camera->t[1] = move->baseY + (s16)(move->count >> 16);
    camera->t[2] = move->baseZ + (s16)(move->offsetZ >> 16);
    data->value = 0;
    if (--move->targetTimer == 0) {
        evtQuakeSetTarget(work->level);
    }
    if (--move->bounceTimer == 0) {
        level = work->level;
        move = evtQuakeMove;
        range = level * 8;
        r = sysRand() % (range + 1);
        move->bounceTimer = 3;
        target = (range + (r - level * 4)) << 14;
        if (move->count > 0) {
            target = -target;
        }
        move->speed = (target - move->count) / 3;
    }
}

INCLUDE_ASM(evtAtexStop);
INCLUDE_ASM(evtAtexStart);
INCLUDE_DATA(evtAtexFrame);
INCLUDE_DATA(evtAtexWork);

INCLUDE_ASM(evtAtexUpdate);
INCLUDE_ASM(evtAtexSetTable);
INCLUDE_DATA(evtAtexBuf);

INCLUDE_ASM(evtAtexInit);
INCLUDE_ASM(dbgEventSelectInit);

void evtMesFadeReset(void)
{
    s32 *p = fldLocation.evtMesFadeBuf;

    do {
        *p = -1;
        p++;
    } while (p != &fldLocation.evtMesFadeOut);
}

void evtMesClearChars(void)
{
    j_memset(evtWork->chars, 255, sizeof(evtWork->chars));
}

void evtClearMesBandActive(void)
{
    fldLocation.evtMesBandActive = 0;
}

#ifdef NON_MATCHING
/* 78 of 90 words differ: struct copy codegen differs (lwl/lwr vs target lw), regalloc; not tuned */
void evtMesAddChar(ScreenChar *a1)
{
    s32 i;
    s32 col;
    u8 *row;

    if (fldLocation.evtSelectOn != 1) {
        for (i = 0; i < 255; i++) {
            if (evtWork->chars[i].code == 0xFFFF) {
                evtWork->chars[i] = *a1;
                return;
            }
        }
        return;
    }
    if (fldLocation.evtSelectTextRow == 0 && fldLocation.evtSelectTextY == 0) {
        fldLocation.evtSelectTextY = a1->y;
    } else if (fldLocation.evtSelectTextY < a1->y) {
        fldLocation.evtSelectTextY = a1->y;
        fldLocation.evtSelectTextRow++;
    }
    row = fldLocation.evtSelectTexts[fldLocation.evtSelectTextRow];
    for (col = 0; col < 128; col += 2) {
        if (row[col] == 0xFF && row[col + 1] == 0xFF) {
            row[col] = a1->code >> 8;
            row[col + 1] = a1->code;
            break;
        }
    }
    fldLocation.evtSelectTextX = a1->x;
}
#else
INCLUDE_ASM(evtMesAddChar);
#endif

#ifdef NON_MATCHING
/* 70 of 108 words differ: retest */
void evtSelectOpenMesBox(void)
{
    sysClearFlushPending();
    if ((fldLocation.sysModeRequest & ~0x1000) != 3) {
        evtSelectPanelShown = evtGetPartyMoveState();
        if (evtSelectPanelShown) {
            evtPlaceNameStartOut();
            menuSetPartyMoveStatusMode(3);
            evtSelectWaitPartyMovesProc();
            if (shopGetAltPicMode()) {
                goto open;
            }
        } else if (shopGetAltPicMode()) {
            goto open;
        }
        if (menuMesBandCheckActive() == 1) {
            do {
                sysWaitFrame(0);
                if (!menuMesBandCheckActive()) {
                    break;
                }
                sysWaitFrame(0);
            } while (menuMesBandCheckActive());
        }
        goto open;
    }
    evtSelectPanelShown = evtGetPartyMoveState();
    if (evtSelectPanelShown) {
        menuSetPartyMoveStatusMode(3);
        menuStartBarMoveOut();
        evtSelectWaitPartyMoves();
        mmpSetPartyMoveMode(1);
    }
    if (!shopGetAltPicMode() && menuMesBandCheckActive() == 1) {
        do {
            sysWaitFrame(0);
            if (!menuMesBandCheckActive()) {
                break;
            }
            sysWaitFrame(0);
        } while (menuMesBandCheckActive());
    }
open:
    menuMesBandOpen();
    do {
        sysWaitFrame(0);
    } while (menuMesBandCloseGet());
}
#else
INCLUDE_ASM(evtSelectOpenMesBox);
#endif
INCLUDE_ASM(evtPicAlloc);
INCLUDE_ASM(evtWorkFree);

void evtWorkFreeMes(void)
{
    sysCallbackRemove(evtMesDraw);
    sysMemFree(evtWork);
    evtWork = NULL;
    mapResetDrawParams();
}

INCLUDE_DATA(lit_SSTART_08c16720);

void eflwRunBranchEvent(void)
{
    s32 index;
    void *buf;
    void *work;
    s32 thread;
    u32 *file;
    u32 size[2];

    if (fldLocation.sndEventSoundOn != 0 && cmbGetExitEvent() == 0) {
        return;
    }
    index = fldLocation.eflwBranchIndex;
    sysFlushStart();
    if (fldLocation.eflwEventId != -1) {
        return;
    }
    buf = sysMemZalloc(0x19000);
    fileLoadByIdWait(0x1771, &file, size, eflwBranchScriptTable[2 * index], eflwBranchScriptTable[2 * index + 1] - eflwBranchScriptTable[2 * index]);
    sceGzipDecompress(buf, 102400, file, NULL);
    work = sysMemZalloc(0x51C);
    scrInitWork(work, buf, 0);
    scrStartProcByName(lit_SSTART_08c16720, &thread);
    while (scrRunThreads() != 0) {
    }
    fileFreeBuf(file);
    sysMemFree(buf);
    sysMemFree(work);
}

void evtMesResetFadeOut(void)
{
    fldLocation.evtMesFadeOut = 0;
    fldLocation.evtMesFadeOutCount = 0;
    fldLocation.evtMesFadeOutAlpha = 0;
}

void evtResetPartyPanelDelay(void)
{
    evtPartyPanelDelay = 0;
}

INCLUDE_ASM(evtSelectInit);
INCLUDE_ASM(evtSelectStartOpen);
INCLUDE_ASM(evtSelectStartClose);
INCLUDE_ASM(evtSelectWaitOpen);
INCLUDE_ASM(evtSelectWaitClose);
INCLUDE_ASM(evtSelectEnd);

void evtPicDrawSet(void)
{
    fldLocation.evtMesBandActive = 1;
}

void evtMesStartFadeOut()
{
  fldLocation.evtMesFadeOut = 1;
}

INCLUDE_ASM(evtMesApplyFadeOut);

void evtSelectDrawPrompt(void)
{
    if (menuMesBandCloseGetB()) {
        fontDrawStr(fldLocation.evtSelectPrompt, 54, 200, 14, 14, 0x12, 0xFFFFFFFF, -1, 255);
    }
}

INCLUDE_ASM(evtWaitReturnTitle);
INCLUDE_DATA(lit_F192_08c12880);
INCLUDE_DATA(lit_F128_08c12884);

INCLUDE_ASM(evtDrawReturnLabel);

s32 evtRequestReturnTitle(void)
{
    ttlSetReturnFlag();
    return 1;
}

void evtClearAltPicMode(void)
{
    shopSetAltPicMode(0);
    menuSetMesPicAltMode(0);
}

INCLUDE_ASM(evtSetAltPicMode);

#ifdef NON_MATCHING
/* 10 of 18 words differ: loop tried while(++p!=) and do/while; target hoists both addrs before first store */
void evtWorkAllocMes(void)
{
    s32 *p;

    evtWork = sysMemZalloc(0x1914);
    p = fldLocation.evtMesFadeBuf;
    *p = -1;
    do {
        p++;
        *p = -1;
    } while (p != &fldLocation.evtMesFadeOut);
}
#else
INCLUDE_ASM(evtWorkAllocMes);
#endif

void evtUpdatePartyPanel(void)
{
    s32 *p;

    if (cmbPlayerBusy[0])
        goto busy;
    if (!evtGetPartyMoveState()) {
        if (evtPartyPanelDelay > 0) {
            menuSetPartyMoveStatusMode(1);
            evtPartyPanelDelay = 0;
        } else {
            evtPartyPanelDelay++;
        }
    }
    return;

busy:
    if (evtGetPartyMoveState()) {
        for (p = fldLocation.evtMesFadeBuf; p != &fldLocation.evtMesFadeBuf[7]; p++) {
            *p = -1;
        }
        menuSetPartyMoveStatusMode(3);
        evtSelectWaitPartyMovesProc();
    }
}

void evtMesBoxClose(void)
{
    fldLocation.evtMesBandActive = 0;
    menuMesBandClose(0);
}

INCLUDE_ASM(evtMesCancelFadeOut);
INCLUDE_ASM(evtMesDrawChars);

INCLUDE_DATA(lit_F8_08c12888);
INCLUDE_DATA(lit_F30_08c1288c);
INCLUDE_DATA(lit_SFLOWENDPushSELECTKeyDNG_08c16728);

#ifdef NON_MATCHING
/* 10 real aligned diffs: reset and alpha scheduling, one redundant exit-code address load; float/string relocations */
s32 evtMain(void)
{
    s32 *p;
    s32 *lock = &evtMenuLock;

    scrRunThreads();
    if (fldObjClearFlagsGet() == 1)
        goto restoreParty;
    if (evtGetPartyMoveState()) {
        for (p = fldLocation.evtMesFadeBuf; p != &fldLocation.evtMesFadeOut; p++) {
            *p = -1;
        }
        evtPlaceNameStartOut();
        menuSetPartyMoveStatusMode(3);
        evtSelectWaitPartyMovesProc();
    }
startScripts:
    evtMainProcB(0);
    if (!*lock) {
        *lock = evtStartScripts();
    }
    evtPicUpdateLoad();
    evtSelectUpdate();
    evtRunFade(0);
    fldRequestShopProc();
    if (!shopGetAltPicMode() && fldLocation.evtMesFadeOut) {
        if (fldLocation.evtMesFadeOutCount < 5) {
            fldLocation.evtMesFadeOutCount++;
        } else {
            menuAddMesBandCount(-20);
            fldLocation.evtMesFadeOutAlpha += 51;
        }
    }
    evtMesUpdateTexts();
    evtMesWinUpdate(0);
    if (sysRunRequest()) {
        dbgDrawStr("FLOW END push SELECT key DNG ", 0.0f, 8.0f);
        fldLocation.evtMesBandActive = 0;
        menuMesBandClose(0);
        sysWaitFrame(0);
        if (!drawGetFadeBusy()) {
            drawFadeOutBlack(16);
            drawFadeWait();
        }
        sysGuSetFov(30.0);
        return 0;
    }
    if (cmpExitCode == 3) {
        fldFreeStartEvent();
        cmpExitCode = 0;
        return 0;
    }
    *lock = fldObjClearFlagsGet() == 1 ? 0 : *lock;
    if (sysPadCheckTrigger(0x1000) && !sysPadCheckHeld(0x8000) && !sysPadCheckHeld(0x2000)
        && !sysPadCheckHeld(0x4000) && !evtMenuLock && fldObjClearFlagsGet()
        && !fldFadeCheckBusy(0) && !fldFadeCheckBusy(1)) {
        evtMenuLock = 1;
        evtMainProc();
        evtMainProcB(0);
        evtPlaceNameSetMode(2);
        cmpStart();
        for (;;) {
            menuWinUpdateAll();
            switch (menuCheckFirstWinActive()) {
            case 0:
                goto menuDone;
            default:
                sysWaitFrame(0);
                break;
            }
        }
menuDone:
        menuCheckFirstWinActiveProc();
        s32 code = cmpExitCode;
        switch (code) {
        case 1:
            fldLocation.sysModeRequest = -4;
            cmpExitCode = 0;
            return 0;
        case 2:
            fldLocation.sysModeRequest = 4;
            fldFreeStartEventProc();
            cmpExitCode = 0;
            return 0;
        default:
            evtMainSet();
            break;
        }
    } else if (sysPadCheckTrigger(0x8000) && !sysPadCheckHeld(0x1000) && !sysPadCheckHeld(0x2000)
               && !sysPadCheckHeld(0x4000) && !evtMenuLock && fldObjClearFlagsGet()
               && !fldFadeCheckBusy(0) && !fldFadeCheckBusy(1)) {
        evtMenuLock = 1;
        eflwRequestExitMap();
    }
    sysWaitFrame(0);
    fldDrawObjPrimsNop();
    return 1;

restoreParty:
    if (!evtGetPartyMoveState()) {
        s32 delay = evtWork->moveStatusDelay;
        if (delay > 0) {
            menuSetPartyMoveStatusMode(1);
            evtWork->moveStatusDelay = 0;
        } else {
            evtWork->moveStatusDelay = delay + 1;
        }
    }
    fldLocation.evtMesFadeOut = 0;
    fldLocation.evtMesFadeOutAlpha = 0;
    fldLocation.evtMesFadeOutCount = 0;
    goto startScripts;
}
#else
INCLUDE_ASM(evtMain);
#endif

INCLUDE_DATA(evtAtexEmptyTable);
INCLUDE_DATA(lit_F15_08c12890);

INCLUDE_ASM(evtWorkInit);
void sysModeEvent(void)
{
    evtWorkInit();
    while (evtMain()) {
    }
    fldLocation.cmpSystemWin = 0;
    evtWorkFree();
}

INCLUDE_DATA(dbgEventSelectMax);
INCLUDE_DATA(evtSelectPanelShown);
INCLUDE_DATA(evtWorkBuf);
INCLUDE_DATA(evtMenuLock);
INCLUDE_DATA(evtWork);
INCLUDE_DATA(evtPartyPanelDelay);
INCLUDE_DATA(evtScriptProc);
INCLUDE_DATA(dbgEventSelectRun);
INCLUDE_DATA(dbgEventSelectInitUnread);

s32 dbgEventSelect(void)
{
    char text[256];
    s32 result;
    f32 x;

    if (dbgEventSelectRun == 0) {
        dbgEventSelectMax = 399;
        j_memset(text, 0, 255);
        if (sysPadCheckTrigger(0x2000)) {
            dbgEventSelectRun = 1;
            result = 1;
        } else if (sysPadCheckTrigger(1)) {
            fldLocation.sysModeRequest = -1;
            result = 0;
        } else if (dbgCheckPadTrigger(0x10)) {
            s16 id = --fldLocation.eflwEventId;
            if (id < 0) {
                fldLocation.eflwEventId = dbgEventSelectMax - 1;
            }
            result = 1;
        } else if (dbgCheckPadTrigger(0x40)) {
            s16 id = ++fldLocation.eflwEventId;
            if (id >= dbgEventSelectMax) {
                fldLocation.eflwEventId = 0;
            }
            result = 1;
        } else if (dbgCheckPadTrigger(0x80)) {
            s16 id = (fldLocation.eflwEventId -= 10);
            if (id < 0) {
                fldLocation.eflwEventId = dbgEventSelectMax - 1;
            }
            result = 1;
        } else if (dbgCheckPadTrigger(0x20)) {
            s16 id = (fldLocation.eflwEventId += 10);
            if (id >= dbgEventSelectMax) {
                fldLocation.eflwEventId = 0;
            }
            result = 1;
        } else {
            result = 1;
        }
        x = 16.0f;
        dbgDrawStr(text, x, 126.0f);
        dbgDrawStr(" EVENT SELECT : PUSH UP/DOWN KEY", x, 136.0f);
        dbgDrawStr(" EVENT EXE    : PUSH O KEY", x, 146.0f);
        return result;
    }

    evtWorkInit();
    do {
    } while (evtMain());
    fldLocation.cmpSystemWin = 0;
    evtWorkFree();
    dbgEventSelectRun = 0;
    return !~fldLocation.sysModeRequest;
}

#ifdef NON_MATCHING
/* 14 aligned diffs: map argument loads and encoded glyph byte scheduling */
void evtDraw(void)
{
    ScreenChar *c;
    s32 n;
    s32 i;
    u16 code;
    sysWordBytes_t str;

    if (menuGetBgOn()) {
        return;
    }
    evtAtexStopByIdUpdate();
    if (!dbgCameraMode.mode) {
        fldCameraUpdate();
    } else {
        fldCameraCalcRotY();
    }
    evtSetCameraYawDeg(45 * (dbgCameraMode.fldCameraRotY / 512) + 90);
    mapMakeRotMatrixPreNop();
    mapDrawModel(evtWork->arc_file[2].data, evtWork->arc_file[3].data);
    evtAtexUpdate();
    fldDrawSpotlight();
    str.w = evtDrawReturnLabelValueB;
    for (n = 0, i = 0; n != 255; n++, i++) {
        c = &evtWork->chars[i];
        code = c->code;
        if (code == 0xFFFF) {
            break;
        }
        if (n == 0 && fldLocation.evtMesFadeOut) {
            fldLocation.evtMesFadeOut = 0;
            fldLocation.evtMesFadeOutCount = 0;
            fldLocation.evtMesFadeOutAlpha = 0;
            menuAddMesBandCount(100);
            code = c->code;
        }
        if (!fldLocation.evtMesArg) {
            str.b[0] = code >> 8;
            str.b[1] = c->code;
        } else {
            str.b[1] = code >> 8;
            str.b[0] = c->code;
        }
        fontDrawStr(str.b, c->x, c->y, 14, 14, 25, c->r | (c->g << 8) | (c->b << 16) | 0xFF000000, -1, 255);
    }
    evtPicDraw(0);
    evtDrawProc();
    evtDrawDraw(0);
    fldGroupDrawPictures(0);
    evtQuakeUpdate();
    evtDrawInit();
    efcUpdateFieldSys(0);
    evtDrawModels();
    evtModelListDraw();
    evtDrawBgObjs();
    evtDrawTkEffects();
    fldSpriteDrawAll();
}
#else
INCLUDE_ASM(evtDraw);
#endif

#ifdef NON_MATCHING
/* 78 of 83 words differ: separate externs evtMesFadeOut and evtMesArg vs retail fldLocation+0x2324 base (header gap); buf init from evtDrawReturnLabelValueB */
void evtMesDraw()
{
    s32 i;
    s32 n;
    ScreenChar *c;
    u16 code;
    sysWordBytes_t buf;

    i = 0;
    n = 0;
    buf.w = evtDrawReturnLabelValueB;
    do {
        c = &evtWork->chars[i];
        code = evtWork->chars[i].code;
        if (code == 0xFFFF) {
            break;
        }
        if (!n && fldLocation.evtMesFadeOut) {
            fldLocation.evtMesFadeOut = 0;
            fldLocation.evtMesFadeOutCount = 0;
            fldLocation.evtMesFadeOutAlpha = 0;
            menuAddMesBandCount(100);
            code = c->code;
        }
        if (fldLocation.evtMesArg) {
            buf.b[1] = code >> 8;
            buf.b[0] = c->code;
        } else {
            buf.b[0] = code >> 8;
            buf.b[1] = c->code;
        }
        n++;
        i++;
        fontDrawStr((char *)&buf, c->x, c->y, 14, 14, 0x19, c->r | (c->g << 8) | (c->b << 16) | 0xFF000000, -1, 255);
    } while (n != 255);
    evtPicDraw(0);
}
#else
INCLUDE_ASM(evtMesDraw);
#endif

INCLUDE_ASM(evtSelectYesNo);
INCLUDE_ASM(evtSelectList);

#ifdef NON_MATCHING
/* 94 of 101 words differ: 94 of 101: retail ORs two constants into flags[36], [16], [38] separately (0xDCE60110 then 0x20000000, 0xF then 0xE000000, 0xF000000 then 0x80000000), gcc merges them when written as consecutive statements; retail also zeroes 0x2F18 and 0x2F1A as two u16 (flags[52] is u32 in header). Header member gap: sysGameWork u16 pair at 0x2F18/0x2F1A. fldLocation field_1170/1171 now exist */
void eflwInitFlags(void)
{
    memset(sysGameWork.flags, 0, 0xD0);
    sysGameWork.flags[2] |= 1;
    sysGameWork.flags[34] |= 0xFFC002A0;
    sysGameWork.flags[35] |= 3;
    sysGameWork.flags[36] |= 0xDCE60110;
    sysGameWork.flags[36] |= 0x20000000;
    sysGameWork.flags[31] |= 0x28000;
    sysGameWork.flags[15] |= 0x80000000;
    sysGameWork.flags[30] |= 0x80;
    sysGameWork.flags[37] |= 0x81;
    sysGameWork.flags[16] |= 0xF;
    sysGameWork.flags[16] |= 0xE000000;
    sysGameWork.flags[38] |= 0xF000000;
    sysGameWork.flags[38] |= 0x80000000;
    sysGameWork.flags[39] |= 0xFF;
    sysGameWork.flags[40] |= 2;
    sysGameWork.flagsInitFlagsValueG = 0;
    sysGameWork.flagsValue = 0;
    sysGameWork.flagsInitFlagsValue = 0;
    sysGameWork.flagsInitFlagsValueB = 0;
    sysGameWork.flagsInitFlagsValueC = 0;
    sysGameWork.flagsInitFlagsValueD = 0;
    sysGameWork.flagsInitFlagsValueE = 0;
    sysGameWork.flagsInitFlagsValueF = 0;
    sysGameWork.flags[47] |= 0x400000;
    sysGameWork.flags[52] = 0;
    sysGameWork.flags[46] |= 0x40000;
    sysGameWork.flags[45] |= 0x100;
    fldLocation.field_1171 = 0;
    fldLocation.field_1170 = 0;
    sysGameWork.flags[53] = sysRand();
    sysGameWork.track = -1;
    sysGameWork.flagsInitFlagsValueH = 0;
}
#else
INCLUDE_ASM(eflwInitFlags);
#endif

INCLUDE_ASM(eflwRestoreEventId);
INCLUDE_DATA(evtPicWork);

INCLUDE_ASM(evtPicInit);

void *evtPicRequestLoad(s16 id, u8 *status)
{
    evtPicWork_t *work = evtPicWork;

    work->loadTail->next = evtPoolAlloc(1, &work->loadPool, 20);
    work->loadTail = work->loadTail->next;
    work->loadTail->next = NULL;
    work->loadTail->value = -1;
    work->loadTail->valueB = -1;
    work->loadTail->state = 0;
    work->loadTail->id = id;
    work->loadTail->status = status;
    work->loadTail->index = drawFindFreePictureSlot();
    *status = 2;
    return work->loadTail;
}

void evtPicUpdateLoad(void)
{
    evtPicWork_t *work = evtPicWork;
    evtPicRequestLoadWork_t *prev = (evtPicRequestLoadWork_t *)work->pad_8;
    evtPicRequestLoadWork_t *cur;

    for (cur = work->loadHead; cur != NULL; prev = cur, cur = cur->next) {
        switch (cur->state) {
        case 0:
            evtLoadPic((s16)cur->id, cur->index);
            cur->state = 4;
            cur->pad_3[0] = 3;
            *cur->status = 3;
            break;
        case 5:
            evtPoolFree(&cur, &work->loadTail, &work->loadPool, prev, 20);
            break;
        }
    }
}

#ifdef NON_MATCHING
/* RGB fade register allocation and slide narrowing/scheduling (105 words differ; 132 vs 130 words) */
void fldCmdTableProcId32Core(evtPicCreateWork_t *pic, u32 rgb, s32 fade, u8 *status)
{
    u8 red = pic->colorR;
    u8 green = pic->colorG;
    u8 blue = pic->colorB;
    u8 r = rgb;
    u8 g = rgb >> 8;
    u8 b = rgb >> 16;
    s32 dr = (u32)(r - red) << 12;
    s32 dg = (u32)(g - green) << 12;
    s32 db = (u32)(b - blue) << 12;

    pic->fadeStatus = status;
    if (!fade || !(db | (dr | dg))) {
        *status = 3;
        return;
    }
    *status = 2;
    pic->flags |= 4;
    if (rgb == 0) {
        if (pic->valueY != 0) {
            pic->stepG = dg / 8;
            pic->stepR = dr / 8;
            pic->stepB = db / 8;
            fldLocation.evtMesFadeOut = 0;
        } else {
            pic->stepR = dr;
            pic->stepG = dg;
            pic->stepB = db;
        }
        pic->remainR = evtPicAbsDelta(dr);
        pic->remainG = evtPicAbsDelta(dg);
        pic->remainB = evtPicAbsDelta(db);
        pic->dstR = r;
        pic->dstG = g;
        pic->dstB = b;
        if (pic->flag == 1) {
            goto slide;
        }
        return;
    } else {
        s32 remainR, remainB, remainG;
        pic->stepB = db / 8;
        remainR = evtPicAbsDelta(dr);
        pic->stepR = dr / 8;
        remainB = evtPicAbsDelta(db);
        pic->stepG = dg / 8;
        remainG = evtPicAbsDelta(dg);
        pic->remainR = remainR;
        pic->remainG = remainG;
        pic->remainB = remainB;
        pic->dstR = r;
        pic->dstG = g;
        pic->dstB = b;
        if (pic->flag != 1) {
            return;
        }
    }
slide:
    evtPicStartSlide(pic, (s32)pic->x - 64, pic->y);
}
#else
INCLUDE_ASM(fldCmdTableProcId32Core);
#endif

INCLUDE_DATA(evtPicCreateTable);

evtPicCreateWork_t *evtPicCreate(evtPicCreateWorkB_t *request, s16 x, s16 y, u32 rgb,
                                  u16 value, u8 blend, u8 mode)
{
    evtPicWork_t *work = evtPicWork;
    evtPicCreateWork_t *last = work->createTail;
    evtPicCreateWork_t **tail = &work->createTail;
    evtPicCreateWork_t *pic;
    const s16 *position = evtPicPosTable;
    s32 i = 0;
    s16 picX;
    s32 image;
    s32 oldImage;
    s32 cacheIndex;

    last->next = evtPoolAlloc(1, &work->createPool, sizeof(*last));
    work->createTail = work->createTail->next;
    work->createTail->next = NULL;
    work->createTail->id = request->id;
    pic = work->createTail;
    pic->colorR = rgb;
    pic->x = x;
    work->createTail->colorG = rgb >> 8;
    pic->y = y;
    work->createTail->colorB = rgb >> 16;
    pic = work->createTail;
    pic->blend = blend;
    pic->valueB = value;
    work->createTail->valueD = mode;
    pic = work->createTail;
    picX = pic->x;
    pic->slot = request->slot;
    pic->flags = 0;

    do {
        s32 tableX = *position;
        position += 2;
        if (tableX == picX) {
            goto found;
        }
    } while (++i != 7);
    i = 1;

found:
    last = *tail;
    pic->posIndex = i;
    last->initX = x;
    last->initY = y;
    cacheIndex = last->posIndex;
    oldImage = fldLocation.evtMesFadeBuf[cacheIndex];
    image = evtPicCreateTable[(s16)request->index];
    if (oldImage != image) {
        fldLocation.evtMesFadeBuf[cacheIndex] = image;
        last->flag = 1;
    } else {
        last->flag = 0;
    }
    last->valueX = 0;
    request->status = 5;
    pic = *tail;
    pic->valueY = 0;
    return pic;
}

INCLUDE_ASM(fldMovePicToPos);
INCLUDE_ASM(evtPicDraw);
INCLUDE_ASM(evtGetQuestRankName);
INCLUDE_ASM(evtGetQuestRank);

void evtMesCtrl_None(void *ctx, void *buf, s32 *flush)
{
}

INCLUDE_ASM(evtMesCtrl_Result);
INCLUDE_ASM(evtMesCtrl_SetAttr);
INCLUDE_ASM(evtMesCtrl_LineSpace);
INCLUDE_ASM(evtMesCtrl_Color);

#ifdef NON_MATCHING
/* Cursor and tail stores exchanged (2 aligned diffs) */
void evtMesCtrl_Icon(evtMesWin_t *win, void *buf, s32 *flush)
{
    s32 code = win->code->value;
    s32 index;
    evtMesIconTable_t table;
    u16 *name;
    s32 draw;
    s16 x;
    cmbTextWork_t *text;

    if (code >= 0x60) {
        code -= 36;
    } else if (code >= 0x50) {
        code -= 30;
    } else if (code >= 0x40) {
        code -= 24;
    } else if (code >= 0x30) {
        code -= 18;
    } else if (code >= 0x20) {
        code -= 12;
    } else if (code >= 0x10) {
        code -= 6;
    }
    index = code - 1;
    table = evtMesIconTable;
    if (index == 0x41) {
        fldLocation.evtMesFlag = 1;
        draw = 0;
    } else if (index == 0x42) {
        fldLocation.evtMesFlag = 0;
        draw = 0;
    } else if (index < 0x23) {
        name = table.glyphs[index];
        draw = 1;
    } else {
        name = (u16 *)evtMesSetSkillIconText(table.glyphs[index][0]);
        draw = 1;
    }
    *flush = 1;
    if (!draw) {
        return;
    }
    x = win->x;
    if (fldLocation.evtMesArg == 0) {
        text = evtMesTextCreateSwap(name, x, win->y, win->color, win->attr);
    } else {
        text = evtMesTextCreate(name, x, win->y, win->color, win->attr);
    }
    evtMesAppendRankName(win, text, name);
}
#else
INCLUDE_ASM(evtMesCtrl_Icon);
#endif

INCLUDE_ASM(evtMesCtrl_ColorCode);
INCLUDE_ASM(evtMesCtrl_Speed);

void evtMesCtrl_Space(evtMesWin_t *win)
{
    u8 widths[3];

    memcpy(widths, evtMesSpaceWidths, sizeof(widths));
    win->x += widths[win->code->op - 31];
}

INCLUDE_ASM(evtMesCtrl_SetPos);

s32 evtMesGetFlag(void)
{
    return fldLocation.evtMesFlag;
}

void evtMesCtrl_NewLine(evtMesWin_t *win, u32 *a2)
{
    if (sysGameWork.mesMode != 2) {
        *a2 = 1;
    }
    if (win->color == 0x32) {
        win->color = 0x12;
        win->x += 8;
        evtMesSetColor(0x12);
    }
    u16 y = win->y;
    u16 height = win->lineHeight;
    u16 x = win->originX;

    win->x = x;
    win->y = y + height;
}

INCLUDE_ASM(evtMesCtrl_NewPage);
INCLUDE_ASM(evtMesCtrl_End);

void evtMesCtrl_Wait(evtMesWin_t *win, void *buf, s32 *flush)
{
    evtMesCmd_t *cmd;
    evtMesBlock_t *tail;
    evtMesLink_t next;
    s32 wait;

    if (sysGameWork.mesMode == 2) {
        return;
    }
    wait = win->code->regsIndex;
    if (wait == 0) {
        return;
    }
    *flush = 1;
    cmd = evtMesPoolAlloc();
    tail = win->tail;
    cmd->value = wait;
    next = tail->next;
    win->tail = (evtMesBlock_t *)cmd;
    cmd->next = next;
    cmd->kind = 5;
    tail->next = EVTMES_LINK_FROM_BLOCK(cmd);
}

INCLUDE_ASM(evtMesCtrl_KeyWait);
INCLUDE_DATA(evtMesCtrlTable);
INCLUDE_DATA(evtQuestRankTable);
INCLUDE_DATA(evtQuestRankFuncTable);
INCLUDE_DATA(evtQuestRankDefault);
INCLUDE_DATA(D_08C53A50);
INCLUDE_DATA(evtQuestRankDefaultData);
INCLUDE_DATA(evtQuestRankName_BlackRaspberry);
INCLUDE_DATA(evtQuestRankName_WhiteGlove);
INCLUDE_DATA(evtQuestRankName_BronzeMan);
INCLUDE_DATA(evtQuestRankName_SilverPalm);
INCLUDE_DATA(evtQuestRankName_GoldenBear);
INCLUDE_DATA(evtQuestRankName_PlatinumLion);
INCLUDE_DATA(evtQuestRankName_ReserveId22);
INCLUDE_DATA(evtQuestRankName_ReserveId21);
INCLUDE_DATA(evtQuestRankName_ReserveId20);
INCLUDE_DATA(evtQuestRankName_ReserveId19);
INCLUDE_DATA(evtQuestRankName_ReserveId18);
INCLUDE_DATA(evtQuestRankName_ReserveId17);
INCLUDE_DATA(evtQuestRankName_ReserveId16);
INCLUDE_DATA(evtQuestRankName_ReserveId15);
INCLUDE_DATA(evtQuestRankName_ReserveId14);
INCLUDE_DATA(evtQuestRankName_ReserveId13);
INCLUDE_DATA(evtQuestRankName_ReserveId12);
INCLUDE_DATA(evtQuestRankName_ReserveId11);
INCLUDE_DATA(evtQuestRankName_ReserveId10);
INCLUDE_DATA(evtQuestRankName_ReserveId9);
INCLUDE_DATA(evtQuestRankName_ReserveId8);
INCLUDE_DATA(evtQuestRankName_ReserveId7);
INCLUDE_DATA(evtQuestRankName_ReserveId6);
INCLUDE_DATA(evtQuestRankName_ReserveId5);
INCLUDE_DATA(evtQuestRankName_ReserveId4);
INCLUDE_DATA(evtQuestRankName_ReserveId3);
INCLUDE_DATA(evtQuestRankName_ReserveId2);
INCLUDE_DATA(evtQuestRankName_ReserveId1);
INCLUDE_DATA(evtQuestRankName_ReserveId0);
INCLUDE_DATA(evtQuestRank_Rizaabu);

INCLUDE_ASM(evtMesCtrl_Select);
INCLUDE_ASM(evtMesCtrl_RegStr);

#ifdef NON_MATCHING
/* 67 of 76 words differ: best variant earlier was 23 words (no return); retail returns *tail loaded before store; branch polarity/Create vs Swap block layout and x+width order differ; name is sysGameWork+0x4170+id*0xA8 via table[2*id+7].battleStats[2] */
s32 evtMesCtrl_PartyName(evtMesWin_t *win, s32 a2, u32 *a3)
{
    s32 arg;
    s32 id;
    u16 *name;
    cmbTextWork_t *text;
    evtMesBlock_t *tail;
    u16 x;

    arg = fldLocation.evtMesArg;
    id = win->code->op;
    *a3 = 1;
    name = &sysGameWork.table[2 * id + 7].battleStats[2];
    if (arg) {
        text = evtMesTextCreate(name, win->x, win->y, win->color, win->attr);
    } else {
        text = evtMesTextCreateSwap(name, win->x, win->y, win->color, win->attr);
    }
    evtMesTextSetSpeed(text, win->speed);
    x = win->x;
    x += fontGetStrWidth2(name);
    tail = win->tail;
    win->tail = (evtMesBlock_t *)text;
    win->x = x;
    text->next = tail->next;
    text->kind = 0;
    tail->next = EVTMES_LINK_FROM_BLOCK(text);
    return text->next;
}
#else
INCLUDE_ASM(evtMesCtrl_PartyName);
#endif

INCLUDE_ASM(evtMesCtrl_DemonName);
INCLUDE_ASM(evtMesCtrl_Money);
INCLUDE_ASM(evtMesCtrl_ArgStr);

#ifdef NON_MATCHING
/* 4 aligned diffs: tail pointer and X stores exchanged in both text append paths */
void evtMesCtrl_Rank(evtMesWin_t *win, s32 a2, u32 *a3)
{
    u32 color = (win->code->value + 0x10) & 0xff;
    win->color = color;
    if (color != 0x33) {
        if (color == 0x32) {
            win->x -= 8;
        }
        evtMesSetColor(win->color);
    } else {
        u16 clears = sysGameWork.questClearCount;
        u16 *name;
        s16 y;
        cmbTextWork_t *text;

        *a3 = 1;
        name = evtMesRankName(clears);
        y = win->y;
        if (fldLocation.evtMesArg == 0) {
            text = evtMesTextCreateSwap(name, win->x, y, win->color, win->attr);
        } else {
            text = evtMesTextCreate(name, win->x, y, win->color, win->attr);
        }
        evtMesAppendRankName(win, text, name);
    }
}
#else
INCLUDE_ASM(evtMesCtrl_Rank);
#endif

INCLUDE_ASM(evtMesCtrl_Glyph);
INCLUDE_ASM(evtDbufInit);
INCLUDE_ASM(evtDbufSwap);
INCLUDE_ASM(evtDbufAlloc);
INCLUDE_ASM(evtMesPoolInit);

#ifdef NON_MATCHING
/* 9 of 8 words differ: register order: retail keeps count-1 in v0 (the return) and moves free through v1; gcc does the reverse and adds a move v0,v1. Tried free local and direct forms */
s32 evtPoolPop(u32 *a1, evtPoolPopWork_t *a2)
{
    s32 *v3;
    s32 result;

    *a1 = a2->free;
    v3 = (s32 *)*a2->free;
    result = a2->count - 1;
    a2->count = result;
    a2->free = v3;
    return result;
}
#else
INCLUDE_ASM(evtPoolPop);
#endif

INCLUDE_ASM(evtPoolPush);

#ifdef NON_MATCHING
/* 9 of 8 words differ: nonmatch 9: retail keeps the count in v0 and stores the free pointer in the jr delay slot; gcc moves result to v0 before the store and uses v1 for the free pointer. Sonnet: try count and free order with result as the return value of a separate store */
s32 evtPoolPopNode(u32 *a1, evtPoolPopNodeWork_t *a2)
{
    s32 *free;
    s32 *v3;
    s32 result;

    free = a2->free;
    *a1 = a2->free;
    v3 = (s32 *)*free;
    result = a2->count - 1;
    a2->free = v3;
    a2->count = result;
    return result;
}
#else
INCLUDE_ASM(evtPoolPopNode);
#endif

void evtMesSetGlyphSpacing(s32 spacing)
{
    evtMesGlyphSpacing = spacing;
}

s32 evtMesGetRunLength(u16 *str)
{
    s32 n = 0;
    s32 first = *str & 0x1000;
    str++;
    if (!first) {
        do {
            n++;
        } while (!((*str++ >> 12) & 1));
    }
    return n;
}

INCLUDE_ASM(evtMesGetStrLength);
INCLUDE_ASM(evtMesSetTextMode);

void evtMesTextSetSpeed(cmbTextWork_t *text, u16 n)
{
    text->speed = n;
}

void evtMesTextSetDelay(cmbTextWork_t *text, s16 n)
{
    text->delay = n;
}

#ifdef NON_MATCHING
/* 63 real diffs: free-list pool base scheduling and register allocation */
s32 evtMesTextAppend(cmbTextWork_t *dst, cmbTextWork_t *src)
{
    evtMesLink_t heads[4];
    evtMesLink_t tails[4];
    evtMesPoolInitWork_t *pool;
    evtMesLink_t *tailIt;
    evtMesLink_t *headIt;
    evtMesLink_t block;
    s32 i;

    dst->count += src->count;
    for (i = 0; i < 2; i++) {
        evtMesLink_t *head = &src->head[i];

        *EVTMES_SLOT_FROM_LINK(src->tail[i]) = *EVTMES_SLOT_FROM_LINK(dst->tail[i]);
        *EVTMES_SLOT_FROM_LINK(dst->tail[i]) = src->head[i];
        dst->tail[i] = src->tail[i];
        *head = EVTMES_LINK_END;
        src->tail[i] = EVTMES_LINK_FROM_SLOT(head);
    }
    for (i = 0; i < 2; i++) {
        heads[i] = EVTMES_LINK_FROM_SLOT(&src->head[i]);
        heads[i + 2] = EVTMES_LINK_FROM_SLOT(&src->glyphHead[i]);
        tails[i] = src->tail[i];
        tails[i + 2] = src->glyphTail[i];
    }
    pool = &evtMesPool;
    tailIt = tails;
    headIt = heads;
    do {
        evtMesLink_t *head = EVTMES_SLOT_FROM_LINK(*headIt);
        block = *head;
        if (block != EVTMES_LINK_END) {
            block = evtMesRecycleListHead(head, pool);
            if (block != *tailIt) {
                do {
                    block = evtMesRecycleListHead(EVTMES_SLOT_FROM_LINK(*headIt), pool);
                } while (*tailIt != block);
            }
        }
        ++headIt;
        ++tailIt;
    } while (headIt != heads + 4);
    for (i = 0; i < 2; i++) {
        block = src->block[i];
        if (block != EVTMES_LINK_END) {
            EVTMES_BLOCK_FROM_LINK(block)->next = pool->next;
            pool->next = src->block[i];
            pool->count++;
        }
    }
    src->next = pool->next;
    pool->next = EVTMES_LINK_FROM_BLOCK(src);
    return ++pool->count;
}
#else
INCLUDE_ASM(evtMesTextAppend);
#endif

s32 evtMesTextCheckDone(cmbTextWork_t *text)
{
    return text->count == text->shown;
}

INCLUDE_ASM(evtMesTextShowGlyph);
INCLUDE_ASM(evtMesFormatNumber);

void evtMesPoolFree(evtMesBlock_t *block)
{
    block->next = evtMesPool.next;
    evtMesPool.next = EVTMES_LINK_FROM_BLOCK(block);
    evtMesPool.count++;
}

#ifdef NON_MATCHING
/* 3 of 9 words differ: 6 words: retail stores flag before the global store; header gap, evtMesTextList is s32 in retail (pointer type lets gcc hoist the store) */
void evtMesTextAdd(cmbTextWork_t *text)
{
    if (text != NULL) {
        text->active = 1;
        text->next = evtMesTextList;
        evtMesTextList = (s32)text;
    }
}
#else
INCLUDE_ASM(evtMesTextAdd);
#endif

INCLUDE_DATA(evtMesColor);

void evtMesSetColor(u8 color)
{
    evtMesColor[0] = color;
}

INCLUDE_ASM(evtMesGetEntry);

#ifdef NON_MATCHING
/* 13 of 13 words differ: nonmatch: retail has a 16-byte frame and sw result,0(sp) with no reload (an addressed local, not volatile); source of it unknown, rest is head/count pop */
void *evtMesPoolAlloc(void)
{
    evtMesBlock_t *block = evtMesPool.next;

    evtMesPool.count--;
    evtMesPool.next = block->next;
    return block;
}
#else
INCLUDE_ASM(evtMesPoolAlloc);
#endif

INCLUDE_DATA(lit_InitMesTextCreateAscii_08c128a4);

INCLUDE_ASM(evtMesTextCreateAscii);

#ifdef NON_MATCHING
/* 40 of 43 words differ: prologue scheduling (s0/s1 saves, andi/seh order) differs; body equal */
void evtMesInit(void *mem, u32 size, u16 clutX, s16 clutY)
{
    u32 x = clutX;

    evtMesPoolInit(&evtMesPool, mem, size, 0x48);
    evtMesTextList = -1;
    evtMesClut = ((s16)(clutY + 15) << 6) | ((x >> 4) & 0x3F);
    evtMesColor[0] = 1;
    evtMesBufIndex = 0;
    evtMesClutX[1] = clutY;
    evtMesGlyphSpacing = 0;
    evtMesTPage = 0;
    evtMesClutX[0] = x;
}
#else
INCLUDE_ASM(evtMesInit);
#endif

s32 fontGetStrWidth2(u16 *a1)
{
    s32 n = 0;

    if (*a1 <= 0xFEFF) {
        do {
            a1++;
            n++;
        } while (*a1 <= 0xFEFF);
        n *= 14;
    }
    return n;
}

s32 fontGetEventStrWidth2(u16 *a1)
{
    s32 n = 0;
    s32 width = 0;
    s32 first = *a1 & 0x1000;

    a1++;
    if (!first) {
        n = 0;
        do {
            n++;
        } while (!((*a1++ >> 12) & 1));
        width = n * 14;
    }
    return width;
}

INCLUDE_ASM(evtMesUpdateTexts);

#ifdef NON_MATCHING
static inline __attribute__((always_inline)) void evtMesShiftTextGlyphs(cmbTextWork_t *text, s32 idx, s32 dx, s32 dy)
{
    struct {
        evtMesLink_t heads[4];
        evtMesLink_t tails[4];
    } positionLists;
    u32 bytes = 0;
    evtMesLink_t *head = positionLists.heads;

    positionLists.heads[0] = EVTMES_LINK_FROM_SLOT(&text->head[idx]);
    positionLists.heads[1] = EVTMES_LINK_FROM_SLOT(&text->glyphHead[idx]);
    positionLists.tails[1] = text->glyphTail[idx];
    positionLists.tails[0] = text->tail[idx];
    do {
        evtMesLink_t curr = *EVTMES_SLOT_FROM_LINK(*head);
        if (curr != EVTMES_LINK_END) {
            evtMesLink_t tail = positionLists.tails[bytes / sizeof(*head)];
            do {
                ScreenChar *ch = (ScreenChar *)curr;
                u8 kind = (u8)ch->evtMesAddCharValue;
                if (kind == 0x64 || kind == 0x66) {
                    ch->x += dx;
                    ch->y += dy;
                }
                if (curr == tail)
                    break;
                curr = EVTMES_BLOCK_FROM_LINK(curr)->next;
            } while (1);
        }
        ++head;
    } while ((bytes += sizeof(*head)) != 2 * sizeof(*head));
}

/* 124 real positional diffs: position-list setup and reveal-loop branch layout (154 vs 149 words). */
void evtMesTextDraw(void **list, cmbTextWork_t *text)
{
    evtMesLink_t *pending;
    evtMesLink_t *slot;
    evtMesLink_t link;
    ScreenChar *glyph;
    u16 delay;
    s32 i;
    s32 empty, moved, emitted;
    u8 kind;

    if (text == NULL)
        return;

    delay = text->delay;
    pending = text->head;
    if (__builtin_expect(delay == 0, 0))
        goto advance;
tick:
    text->delay = delay - 1;
position:
    {
        s32 idx = evtMesBufIndex;
        ScreenChar *last = (ScreenChar *)text->glyphTail[idx];
        s32 dx = (s16)(text->x - last->x);
        s32 dy = (s16)(text->y - last->y);
        evtMesLink_t drawHead;

        if ((dx | dy) != 0)
            evtMesShiftTextGlyphs(text, idx, dx, dy);
        drawHead = text->glyphHead[idx];
        if (drawHead != EVTMES_LINK_END) {
            *(void **)text->glyphTail[idx] = *list;
            *list = (void *)drawHead;
            *(void **)text->block[idx] = (void *)drawHead;
            *list = (void *)text->block[idx];
        }
        return;
    }

nextPage:
    ++i;
    emitted = 0;
    if (i != 2)
        goto page;
    if (empty == -1)
        goto position;
    delay = text->delay;
    text->shown++;
    if (delay != 0)
        goto tick;
advance:
    moved = 0;
    empty = 0;
    i = 0;
    text->delay = text->speed;
    emitted = 0;
page:
    slot = &pending[i];
    link = *slot;
    if (link == EVTMES_LINK_END)
        goto emptyPage;
    glyph = (ScreenChar *)link;
    kind = (u8)glyph->evtMesAddCharValue;
dispatch:
    switch (kind) {
    case 0x66:
    case 0x64:
        moved = 1;
        if (emitted)
            goto nextPage;
        if (i == 0)
            evtMesAddChar(glyph);
        emitted = 1;
        break;
    case 0xA0:
        break;
    default:
        /* Pending entries are only valid for the three render kinds above. */
        goto dispatch;
    }
    *slot = EVTMES_BLOCK_FROM_LINK(link)->next;
    moved = 1;
    slot = text->glyphHead + i;
    EVTMES_BLOCK_FROM_LINK(link)->next = *slot;
    *slot = link;
    goto page;

emptyPage:
    empty = 0;
    if (moved)
        goto nextPage;
    empty = -1;
    goto nextPage;
}
#else
INCLUDE_ASM(evtMesTextDraw);
#endif

INCLUDE_DATA(evtMesGlyphTemplate);
INCLUDE_DATA(evtMesGlyphSpacing);
INCLUDE_DATA(evtMesTextMode);
INCLUDE_DATA(evtMesClut);
INCLUDE_DATA(evtMesTPage);
INCLUDE_DATA(evtMesClutX);
INCLUDE_DATA(evtMesBufIndex);
INCLUDE_DATA(evtMesTextList);
INCLUDE_DATA(evtMesPool);

INCLUDE_ASM(evtMesTextCreate);
INCLUDE_ASM(evtMesTextCreateEvent);
INCLUDE_ASM(evtMesTextCreateSwap);

#ifdef NON_MATCHING
/* 10 of 16 words differ: retail computes 1<<bit before the table address and the range check; hoisted mask and &table[win] locals gave 10 (scheduling order); early-return form 15 */
s32 evtMesWinCheckFlag(s32 win, u8 bit)
{
    s32 mask = 1 << bit;
    evtMesWin_t **p = &evtMesWinTable[win];

    if (bit < 32) {
        return ((*p)->flags & mask) != 0;
    }
    return -1;
}
#else
INCLUDE_ASM(evtMesWinCheckFlag);
#endif

INCLUDE_ASM(evtMesWinInit);

#ifdef NON_MATCHING
/* 15 of 13 words differ: same as SetFlags: active byte at evtMesWinTable+0x28; win+8/+0xC are written as ot/otB (names look wrong, they take x,y) */
void evtMesWinSetPos(s32 index, s32 x, s32 y)
{
    if (evtMesWinIdList[index] != 0) {
        evtMesWinTable[index]->ot = x;
        evtMesWinTable[index]->otB = y;
    }
}
#else
INCLUDE_ASM(evtMesWinSetPos);
#endif

INCLUDE_DATA(evtMesWinCreateValueB);
INCLUDE_DATA(evtMesWinCount);

#ifdef NON_MATCHING
/* 89 of 89 words differ: retest */
s32 evtMesWinCreate(u16 *str, s16 x, s16 y)
{
    evtMesWin_t *win;
    s32 i;
    s32 id;

    win = evtMesPoolAlloc();
    win->ot = evtMesWinMem[0];
    win->kind = -1;
    win->otB = evtMesWinMem[1];
    win->lineHeight = 18;
    win->b = 0x80;
    win->flag35 = 1;
    win->color = 1;
    win->r = 0x80;
    win->g = 0x80;
    win->attr = 1;
    win->originX = x;
    win->originY = y;
    win->speed = evtMesWinCount;
    evtMesWinCreateValueB = 0;
    win->next = -1;
    win->code = str;
    win->tail = win;
    win->flags = 0;
    win->setFlags = 0;
    win->x = x;
    win->y = y;
    fldLocation.field_1618 = 0;
    for (i = 0; i < 200; i++) {
        if (str[i] == 0x1208) {
            fldLocation.field_1618 = 1;
        } else if (str[i] == 0x1103) {
            break;
        }
    }
    for (id = 0; id < 10; id++) {
        if (evtMesWinIdList[id] == 0) {
            break;
        }
    }
    evtMesWinIdList[id] = 1;
    evtMesWinTable[id] = win;
    return id;
}
#else
INCLUDE_ASM(evtMesWinCreate);
#endif

#ifdef NON_MATCHING
/* 38 of 40 words differ: retest */
void evtMesWinClose(s32 index)
{
    evtMesWin_t *win;
    evtMesBlock_t *tail;
    s32 i;

    if (evtMesWinIdList[index] != 1) {
        return;
    }
    evtMesWinIdList[index] = 0;
    win = evtMesWinTable[index];
    tail = win->tail;
    if (win != (evtMesWin_t *)tail) {
        for (i = 0; i < 10; i++) {
            if (evtMesWinIdList[i] == 0) {
                break;
            }
        }
        evtMesWinBuf[i] = 1;
        evtMesWinSaveTable[i] = win->next;
        win->tail = win;
        win->next = tail->next;
    }
    evtMesPoolFree(evtMesWinTable[index]);
}
#else
INCLUDE_ASM(evtMesWinClose);
#endif

#ifdef NON_MATCHING
/* 18 of 16 words differ: nonmatch by addressing: retail reads the active byte at evtMesWinTable+0x28 (same symbol base), draft uses evtMesWinIdList (separate symbol, +0x28 from table): evtMesWinTable and evtMesWinIdList must be one object in the header */
s32 evtMesWinSetFlags(s32 index, u8 a2)
{
    if (evtMesWinIdList[index] == 0) {
        return -1;
    }
    evtMesWinTable[index]->setFlags |= a2;
    return 1;
}
#else
INCLUDE_ASM(evtMesWinSetFlags);
#endif

INCLUDE_ASM(emtUpdateMesWindowGet);
INCLUDE_ASM(evtMesWinClearFlagBit);

INCLUDE_DATA(evtMesWinFlag);
INCLUDE_DATA(evtMesWinMem);
INCLUDE_DATA(evtMesWinSaveTable);
INCLUDE_DATA(evtMesWinBuf);
INCLUDE_DATA(D_08CEDEAE);
INCLUDE_DATA(evtMesWinTable);
INCLUDE_DATA(evtMesWinIdList);
ALIGN_DATA_STR4();
INCLUDE_DATA(lit_SErrorFont0xXN_08c16788);

#ifdef NON_MATCHING
/* 637 real diffs: branch layout, merge and scheduling differences; two jump-table relocation diffs */
void evtMesWinUpdate(char mode)
{
    u8 *pending;
    evtMesWin_t **slot;
    u8 *active;
    evtMesLink_t *saved;

    evtMesWinFlag[0] = mode;
    slot = evtMesWinTable;
    pending = evtMesWinBuf;
    active = evtMesWinIdList;
    saved = evtMesWinSaveTable;

    do {
        evtMesWin_t *win;
        evtMesCmd_t *node;
        evtMesLink_t *prev;
        evtMesLink_t link;

        if (*pending == 1) {
            evtMesCmd_t *head;
            evtMesCmd_t *next;

            *pending = 0;
            head = (evtMesCmd_t *)EVTMES_BLOCK_FROM_LINK(*saved);
            while (head->next != EVTMES_LINK_END) {
                next = (evtMesCmd_t *)EVTMES_BLOCK_FROM_LINK(head->next);
                if (next->kind == 0) {
                    head->next = next->next;
                    evtMesTextAdd((cmbTextWork_t *)next);
                } else {
                    head->next = next->next;
                    evtMesPoolFree((evtMesBlock_t *)next);
                }
            }
            if (head->kind == 0) {
                evtMesTextAdd((cmbTextWork_t *)head);
            } else {
                evtMesPoolFree((evtMesBlock_t *)head);
            }
        }
        if (*active != 1) {
            goto nextWindow;
        }
        win = *slot;
        if (win->flag35 != *active) {
            goto nextWindow;
        }
        if (!(win->flags & 8) && !(win->flags & 4)) {
            s32 stop = 0;
            s32 flush = win->flag35;
            cmbTextWork_t *text = NULL;
            u16 *code = (u16 *)win->code;

            do {
                if (fldLocation.evtMesArg == 0) {
                    if (*code >> 12 == 1) {
                        evtMesCtrlTable[*code & 0xFF](win, &stop, &flush);
                        code = (u16 *)win->code;
                        code += (*code >> 8) & 0xF;
                        win->code = (evtMesCode_t *)code;
                    } else {
                        s32 x;

                        if (flush == 1) {
                            evtMesBlock_t *tail;
                            evtMesLink_t next;

                            flush = 0;
                            text = evtMesTextCreateEvent(code, win->x, win->y, win->color, win->attr);
                            evtMesTextSetSpeed(text, win->speed);
                            tail = win->tail;
                            text->kind = 0;
                            next = tail->next;
                            win->tail = (evtMesBlock_t *)text;
                            text->next = next;
                            tail->next = EVTMES_LINK_FROM_BLOCK(text);
                        } else {
                            evtMesTextAppend(text, evtMesTextCreateEvent(code, win->x, win->y, win->color, win->attr));
                        }
                        x = win->x;
                        win->x = x + fontGetEventStrWidth2((u16 *)win->code);
                        code = (u16 *)win->code;
                        code += evtMesGetRunLength(code);
                        win->code = (evtMesCode_t *)code;
                        continue;
                    }
                } else {
                    u16 wideCode = *code;

                    if (wideCode > 0xFEFF) {
                        switch (wideCode) {
                        case 0xFF03: *code = 0x1101; break;
                        case 0xFF10: *code = 0x1112; break;
                        case 0xFF11: *code = 0x1113; break;
                        case 0xFF12: *code = 0x1114; break;
                        case 0xFF13: *code = 0x1130; break;
                        case 0xFF20: *code = 0x1134; break;
                        case 0xFF21: *code = 0x1135; break;
                        case 0xFF22: *code = 0x1136; break;
                        case 0xFF23: *code = 0x1137; break;
                        case 0xFF24: *code = 0x1138; break;
                        case 0xFF25: *code = 0x1139; break;
                        case 0xFF26: *code = 0x113A; break;
                        case 0xFF27: *code = 0x113B; break;
                        case 0xFF28: *code = 0x113C; break;
                        case 0xFF29: *code = 0x113D; break;
                        case 0xFF2A: *code = 0x113E; break;
                        case 0xFF2B: *code = 0x113F; break;
                        case 0xFF2C: *code = 0x1140; break;
                        case 0xFFFD: *code = 0x1106; break;
                        case 0xFFFE: *code = 0x1102; break;
                        case 0xFFFF: *code = 0x1103; break;
                        default:
                            printf("error font=0x%x\n", wideCode);
                            for (;;) {
                                sysWaitFrame(0);
                            }
                        }
                        evtMesCtrlTable[(u8)*code](win, &stop, &flush);
                        code = (u16 *)win->code;
                        *code++ = wideCode;
                        win->code = (evtMesCode_t *)code;
                    } else {
                        s32 x;

                        if (flush == 1) {
                            evtMesBlock_t *tail;
                            evtMesLink_t next;

                            flush = 0;
                            text = evtMesTextCreateSwap(code, win->x, win->y, win->color, win->attr);
                            evtMesTextSetSpeed(text, win->speed);
                            tail = win->tail;
                            text->kind = 0;
                            next = tail->next;
                            win->tail = (evtMesBlock_t *)text;
                            text->next = next;
                            tail->next = EVTMES_LINK_FROM_BLOCK(text);
                        } else {
                            evtMesTextAppend(text, evtMesTextCreateSwap(code, win->x, win->y, win->color, win->attr));
                        }
                        x = win->x;
                        win->x = x + fontGetStrWidth2((u16 *)win->code);
                        code = (u16 *)win->code;
                        code += evtMesGetStrLength(code);
                        win->code = (evtMesCode_t *)code;
                        continue;
                    }
                }
                if (stop) {
                    break;
                }
            } while (1);
            win = *slot;
        }

        prev = &win->next;
        link = *prev;
        while (link != EVTMES_LINK_END) {
            node = (evtMesCmd_t *)EVTMES_BLOCK_FROM_LINK(link);
            switch (node->kind) {
            case 0:
                if ((win->flags & 0x100) || (win->setFlags & 0x40)) {
                    evtMesTextSetSpeed((cmbTextWork_t *)node, 0);
                }
                if (win->setFlags & 0x20) {
                    evtMesTextSetSpeed((cmbTextWork_t *)node, 0);
                    evtMesTextSetDelay((cmbTextWork_t *)node, 0);
                } else {
                    switch (sysGameWork.mesMode) {
                    case 0:
                        evtMesTextSetSpeed((cmbTextWork_t *)node, win->speed);
                        break;
                    case 1:
                        evtMesTextSetSpeed((cmbTextWork_t *)node, 1);
                        break;
                    default:
                        evtMesTextSetSpeed((cmbTextWork_t *)node, 0);
                        break;
                    }
                }
                evtMesTextDraw(win->drawLists[evtMesWinFlag[0]], (cmbTextWork_t *)node);
                if (evtMesTextCheckDone((cmbTextWork_t *)node) != 1) {
                    goto clearInput;
                }
                prev = &node->next;
                link = node->next;
                break;
            case 2: {
                s32 i;

                win->flags &= ~4;
                for (i = 0; i < 10 && evtMesWinIdList[i] != 0; i++) {
                }
                evtMesWinBuf[i] = 1;
                win->tail = (evtMesBlock_t *)win;
                evtMesWinSaveTable[i] = win->next;
                win->next = node->next;
                evtMesClearChars();
                evtMesStartFadeOut();
                goto clearInput;
            }
            case 3: {
                s32 i;

                win->flags |= 0x10;
                for (i = 0; i < 10 && evtMesWinIdList[i] != 0; i++) {
                }
                evtMesWinBuf[i] = 1;
                win->tail = (evtMesBlock_t *)win;
                evtMesWinSaveTable[i] = win->next;
                win->next = node->next;
                evtMesClearChars();
                goto clearInput;
            }
            case 5: {
                s32 wait = node->value;

                if (wait == 0xFFFF) {
                    if (win->flags & 0x8000) {
                        win->flags &= ~0x8020;
                        *prev = node->next;
                        if ((evtMesBlock_t *)node == win->tail) {
                            goto removeTail;
                        }
                        evtMesPoolFree((evtMesBlock_t *)node);
                        link = *prev;
                        break;
                    }
                } else {
                    if (!(win->setFlags & 0x60)) {
                        node->value = wait - 1;
                        if (wait > 0) {
                            win->setFlags = 0;
                            win->flags |= 0x20;
                            goto nextWindow;
                        }
                    }
                    win->flags &= ~0x20;
                    goto removeNode;
                }
                win->flags |= 0x20;
                goto clearInput;
            }
            case 6: {
                u32 flags = win->flags;

                if (flags & 0x100) {
                    if (fldLocation.field_1e60 == 0) {
                        s32 oldMode;

                        evtSelectStartOpen(fldLocation.evtSelectCount);
                        evtSelectWaitOpen();
                        oldMode = evtMesWinCreateValueB;
                        evtMesWinCreateValueB = 0;
                        sysGameWork.mesMode = oldMode;
                    }
                    flags = win->flags;
                }
                if (!(flags & 0x40)) {
                    win->flags = flags | 0x40;
                    goto clearInput;
                }
                if (!(win->setFlags & 0x10)) {
                    goto clearInput;
                }
                win->setFlags &= ~0x10;
                win->flags = flags & ~0x40;
                *prev = node->next;
                if ((evtMesBlock_t *)node == win->tail) {
                    win->tail = EVTMES_BLOCK_FROM_LINK(EVTMES_LINK_FROM_SLOT(prev));
                }
                evtMesPoolFree((evtMesBlock_t *)node);
                if (win->flags & 0x100) {
                    win->flags = (win->flags & ~0x100) | 0x200;
                    evtSelectStartClose(fldLocation.evtSelectCount);
                    evtSelectWaitClose();
                    evtSelectEnd();
                    link = *prev;
                    emtReaction = win->result;
                } else {
                    link = *prev;
                }
                break;
            }
            case 7:
                if (win->setFlags & 0x80) {
                    win->setFlags &= ~0x80;
                    win->flags &= ~0x80;
                    goto removeNode;
                }
                win->setFlags = 0;
                win->flags |= 0x80;
                goto nextWindow;
            case 8: {
                u32 input;

                if (fldLocation.field_1618 != 0) {
                    evtMesWinCreateValueB = sysGameWork.mesMode;
                    sysGameWork.mesMode = 2;
                }
                input = win->setFlags;
                fldLocation.field_1618 = 0;
                fldLocation.evtSelectOn = 1;
                win->flags |= 0x100;
                if (input & 1) {
                    if (--fldLocation.evtSelectCursor >= 0) {
                        goto cursorMoved;
                    }
                    if (!menuGetCursorRepeat()) {
                        fldLocation.evtSelectCursor = fldLocation.evtSelectCount - 1;
                        sndPlaySe(0, 2);
                    } else {
                        fldLocation.evtSelectCursor = 0;
                    }
                    goto setRepeat;
                }
                if (input & 2) {
                    if (++fldLocation.evtSelectCursor < fldLocation.evtSelectCount) {
                    cursorMoved:
                        sndPlaySe(0, 2);
                    } else if (!menuGetCursorRepeat()) {
                        fldLocation.evtSelectCursor = 0;
                        sndPlaySe(0, 2);
                    } else {
                        fldLocation.evtSelectCursor = fldLocation.evtSelectCount - 1;
                    }
                setRepeat:
                    menuSetCursorRepeat(1);
                } else if (input & 4) {
                    if (fldLocation.evtSelectCursor != 0) {
                        fldLocation.evtSelectCursor = 0;
                        sndPlaySe(0, 2);
                    }
                } else if (input & 8) {
                    s32 last = fldLocation.evtSelectCount - 1;

                    if (fldLocation.evtSelectCursor != last) {
                        fldLocation.evtSelectCursor = last;
                        sndPlaySe(0, 2);
                    }
                } else {
                    menuUpdateCursorRepeat();
                }
                prev = &node->next;
                win->result = node->choiceValues[fldLocation.evtSelectCursor];
                link = node->next;
                break;
            }
            case 11:
            case 12:
            case 13: {
                evtMesBlock_t *tail;
                win->flags |= 1U << node->kind;
                tail = win->tail;
                win->result = node->value;
                link = node->next;
                *prev = link;
                if ((evtMesBlock_t *)node == tail) {
                    goto removeTail;
                }
                evtMesPoolFree((evtMesBlock_t *)node);
                link = *prev;
                break;
            }
            removeNode:
                link = node->next;
                *prev = link;
                if ((evtMesBlock_t *)node == win->tail) {
                removeTail:
                    win->tail = EVTMES_BLOCK_FROM_LINK(EVTMES_LINK_FROM_SLOT(prev));
                    evtMesPoolFree((evtMesBlock_t *)node);
                    link = *prev;
                    break;
                }
                evtMesPoolFree((evtMesBlock_t *)node);
                link = *prev;
                break;
            default:
                /* Unsupported nodes block the window at the current link. */
                break;
            }
        }
    clearInput:
        win->setFlags = 0;
    nextWindow:
        pending++;
        slot++;
        active++;
        saved++;
    } while (pending != evtMesWinBuf + 10);
}
#else
INCLUDE_ASM(evtMesWinUpdate);
#endif

INCLUDE_DATA(evtSelectInitWorkFlagB);
INCLUDE_DATA(evtSelectWork);


#ifdef NON_MATCHING
/* 7 of 35 words differ: nonmatch 7: current header gap closed (nodes/items/itemsEnd exist); proto fix a2 s32 * (proto_fixes). Remaining: addu operand order (a2+a3*4) and gcc stores items (+0x18) early instead of last; local end var untested */
void evtSelectInitWork(evtSelectPool_t *a1, s32 *a2, s32 a3)
{
    s32 *end = a2 + a3;

    evtSelectWork = a1;
    a1->freeList = evtPoolInit(a1->nodes, 0x40, 16);
    a1->initDone = 1;
    a1->pressed = 0;
    a1->itemsEnd = end;
    evtSelectResult = -1;
    evtSelectInitWorkFlagB = 0;
    a1->head = NULL;
    a1->tail = (evtSelectNode_t *)a1;
    a1->items = a2;
}
#else
INCLUDE_ASM(evtSelectInitWork);
#endif

INCLUDE_ASM(evtSelectInitWorkInit);

void evtSelectUpdateSet(void)
{
    evtSelectInitWorkFlagB = 1;
}

#ifdef NON_MATCHING
/* 266 of 272 words differ: nonmatch 266: compiles against evtSelectPool_t, fldLocation.field_233c is evtSelectMode; 233 vs 272 words, goto-rebuilt structure far off */
void evtSelectUpdate(void)
{
    evtSelectPool_t *pool = evtSelectWork;
    evtSelectNode_t *prev = (evtSelectNode_t *)pool;
    evtSelectNode_t *n;
    s32 done = 0;

    for (n = pool->head; n != NULL; prev = n, n = n->next) {
        s32 isMenu;
        s32 finish;

        if (evtMesWinCheckFlag(n->win, 4) || n->closing == 1) {
            evtMesWinClose(n->win);
            *n->owner = 3;
            evtPoolFree(&n, &pool->tail, &pool->freeList, prev, 16);
            continue;
        }
        if (evtMesWinCheckFlag(n->win, 7) && !pool->initDone) {
            evtMesWinSetFlags(n->win, 0x80);
            pool->initDone = 1;
        }
        if (!evtMesWinCheckFlag(n->win, 6)) {
            if (pool->pressed) {
                if (sysPadCheckHeld(0x2000)) {
                    pool->pressed--;
                }
            } else if (sysPadCheckHeld(0x2000)) {
                evtMesWinSetFlags(n->win, 0x20);
            }
            continue;
        }
        if (evtSelectInitWorkFlagB == 1) {
            evtSelectInitWorkFlagB = 0;
            cmpPlayFlashWipe(1);
        }
        isMenu = evtMesWinCheckFlag(n->win, 8);
        if (isMenu) {
            if (sysPadCheckRepeat(0x10)) {
                evtMesWinSetFlags(n->win, 1);
            } else if (sysPadCheckRepeat(0x40)) {
                evtMesWinSetFlags(n->win, 2);
            } else if (sysPadCheckRepeat(0x80)) {
                evtMesWinSetFlags(n->win, 4);
            } else if (sysPadCheckRepeat(0x20)) {
                evtMesWinSetFlags(n->win, 8);
            }
        } else if (!n->npcSet) {
            qstSetNpcFlag(1);
            n->npcSet = 1;
        }
        finish = 0;
        if (sysPadCheckTrigger(0x2000) || (!isMenu && sysPadCheckTrigger(0x4000))) {
            s32 se = -1;

            if (!(fldLocation.field_233c == 1 && isMenu && shopGetReturnMode())) {
                if (menuGetMoneyDelta()) {
                    if (!isMenu) {
                        se = 3;
                    }
                } else {
                    se = isMenu ? 0 : 3;
                }
            }
            if (se == -1) {
                if (fldLocation.evtSelectCursor) {
                    se = 0;
                } else {
                    se = menuCheckCanPay(0) ? 261 : 0;
                }
            }
            sndPlaySe(0, se);
            done = 1;
            evtSelectResult = -1;
            finish = 1;
        } else if (evtSelectResult != -1 && sysPadCheckTrigger(0x4000)) {
            sndPlaySe(0, 1);
            fldLocation.evtSelectCancelled = 1;
            done = 1;
            finish = 1;
        } else if (done) {
            finish = 1;
        }
        if (finish) {
            evtMesWinSetFlags(n->win, 0x10);
            pool->pressed = 1;
            if (n->npcSet) {
                qstSetNpcFlag(0);
                n->npcSet = 0;
            }
        }
    }
}
#else
INCLUDE_ASM(evtSelectUpdate);
#endif

INCLUDE_ASM(evtSelectClearFlag);
INCLUDE_ASM(scrInitWork);

s32 scrSetProcFlagGet(void)
{
    return scrPack->procCount;
}

INCLUDE_ASM(scrSetProcFlagGetB);

INCLUDE_DATA(scrProcFlag);

void scrSetProcFlag(s32 a1)
{
    scrProcFlag = a1;
}

#ifdef NON_MATCHING
/* Dispatch layout, saved status constant, and scheduling (120 words differ) */
s32 scrRunThreads(void)
{
    scrWork_t *list = scrWork;
    scrThread_t *prev = &list->threadHead;
    scrThread_t *cur = list->scrThread;
    scrThread_t *thread;
    s32 result = 0;

    if (cur == NULL)
        return result;
    result = 1;
    thread = cur;
    if ((list->flags ^ 1) & 1)
        return result;
    list->currentThread = cur;
    do {
        scrWork_t *work = scrWork;
        fldCmdTable_t **pcp = &thread->pc;
        fldCmdTable_t *pc = *pcp;
        fldCmdEntry_t *table = work->fldCmdEntry;
        fldCmdEntry_t *entry;
        s32 (*func)(btlEcmWorkScrBuf_t *, u16 *);
        btlEcmWorkScrBuf_t *args;
        fldCmdTable_t *next;

    decode:
        args = (btlEcmWorkScrBuf_t *)((u8 *)scrPack + pc->cmdPicValue);
        entry = &table[(u16)pc->cmdEntryIndex];
        func = entry->func;
        next = pc + 1;
        if (func == NULL)
            goto skip;
    dispatch:
        switch (entry->kind) {
        case 0:
            func(args, &pc->operand);
            ++*pcp;
            /* fall through */
        default:
            if (*thread->status != 3)
                goto readNext;
            break;
        case 1:
            func(args, &pc->operand);
            if ((*pcp)->cmdCWAITValue == 3) {
                ++*pcp;
                if (*thread->status != 3)
                    goto readNext;
            }
            break;
        case 2:
            func(args, &pc->operand);
            ++*pcp;
            if (*cur->status != 3)
                goto advance;
            goto freeThread;
        }
        if (*cur->status == 3) {
        freeThread:
            cur->proc->ptr = NULL;
            evtPoolFree(&cur, &list->tail, &list->free, prev, sizeof(*cur));
        }
    advance:
        thread = cur->scrThread;
        prev = cur;
        cur = thread;
        list->currentThread = thread;
        continue;
    readNext:
        pc = *pcp;
        table = work->fldCmdEntry;
        args = (btlEcmWorkScrBuf_t *)((u8 *)scrPack + pc->cmdPicValue);
        next = pc + 1;
        entry = &table[(u16)pc->cmdEntryIndex];
        func = entry->func;
        if (func != NULL)
            goto dispatch;
    skip:
        *pcp = pc = next;
        goto decode;
    } while (thread != NULL);
    return result;
}
#else
INCLUDE_ASM(scrRunThreads);
#endif

#ifdef NON_MATCHING
/* 0 real diffs in this function: exposing its body changes three register words in the matched fldCmd_SetReg caller */
u32 scrGetArgValue(s32 index)
{
    if (index >= 0) {
        u32 bits = index;
        return (bits & 0x7FFFFFFF) | ((bits << 1) & 0x80000000);
    }
    return scrWork->bank.vars[index];
}
#else
INCLUDE_ASM(scrGetArgValue);
#endif

void scrWorkFree(void)
{
    sysMemFree(scrWork);
}

INCLUDE_ASM(scrWorkFreeInit);
INCLUDE_ASM(scrSetWorkReg);
INCLUDE_ASM(scrGetWorkReg);

s32 btlEcmUpdateGet(void)
{
    return scrWork->scrThread != NULL;
}

s32 scrGetProcFlag(void)
{
    return scrProcFlag;
}

INCLUDE_ASM(scrStartProcByIndex);

INCLUDE_DATA(scrStartProcName);

#ifdef NON_MATCHING
/* 98 of 80 words differ: correct C; reg alloc s2/s3 swapped and epilogue/early-return placement differ (target returns via shared tail at top); buf[1]/buf[2] s32 cast to pointer = header gap btlEcmWorkScrBuf_t; fldCmdTableWorkN_t.ptr missing? (exists) */
s32 scrStartProcByName(const char *a1, void *a2)
{
    s32 count;
    s32 i;
    s32 ret;
    fldCmdTableWorkN_t *entry;
    scrWork_t *work;
    scrThread_t *thread;
    fldCmdTableWorkL_t *tail;
    fldCmdTableWorkL_t *proc;
    fldCmdTable_t *pc;

    count = scrPack->procCount;
    if (count > 0) {
        entry = scrPack->procs;
        i = 0;
        while (1) {
            i++;
            if (!strcmp(a1, entry->name)) {
                break;
            }
            entry++;
            if (count == i) {
                scrStartProcName = (s32)a1;
                return 0;
            }
        }
        work = scrWork;
        scrProcFlag = 0;
        thread = work->scrThread;
        if (thread) {
            while (1) {
                ret = 0;
                if ((fldCmdTableWorkN_t *)thread->proc == entry) {
                    break;
                }
                thread = thread->scrThread;
                if (!thread) {
                    tail = work->tail;
                    goto alloc;
                }
            }
        } else {
            tail = work->tail;
alloc:
            tail->next = (fldCmdTableWorkL_t *)evtPoolAlloc(1, &work->free, 28);
            ret = 1;
            proc = work->tail->next;
            pc = &scrPack->cmdTable[entry->index];
            work->tail = proc;
            proc->next = 0;
            proc = work->tail;
            entry->ptr = proc;
            proc->valueC = 0;
            proc->status = a2;
            proc->pc = pc;
            proc->proc = (s32)entry;
            proc->valueB = 0;
            *(u8 *)work->tail->status = 2;
        }
    } else {
        scrStartProcName = (s32)a1;
        return 0;
    }
    return ret;
}
#else
INCLUDE_ASM(scrStartProcByName);
#endif

void scrStartProcByNameNop(void)
{
}

void fldCmdWaitBgmStreamPreNop(void)
{
}

void scrStartProcByNameNopB(void)
{
}

void scrStartProcByNameNopC(void)
{
}

void scrStartProcByNameResult3(s32 a1, u8 *a2)
{
    *a2 = 3;
}

void scrStartProcByNameNopD(void)
{
}

INCLUDE_DATA(fclSavedBgmId);

INCLUDE_ASM(fclSaveBgm);
INCLUDE_ASM(fclRestoreBgm);

void scrStartProcByNameNopE(void)
{
}

void scrStartProcByNameNopF(void)
{
}

void scrStartProcByNameNopG(void)
{
}

INCLUDE_ASM(fldCmdWaitBgmStream);

s32 fldCmdWaitBgmStreamRetM1(void)
{
    return -1;
}

u32 fldCmd_CAMERA_t1(s32 *a1, s32 a2)
{
  s32 ArgValue;
  ArgValue = scrGetArgValue(*a1);
  return btlEcmCmdCamera(ArgValue, a1[1], a2);
}

s32 fldCmd_CENTER_t1(s32 *a1, s32 a2)
{
    return btlEcmCmdCenter(*a1, a1[1], a1[2], 4096 / a1[3], a2);
}

s32 fldCmd_SCR_t1(s32 *a1, s32 a2)
{
    return btlEcmCmdScr(*a1, a1[1], a1[2], 4096 / a1[3], a2);
}

INCLUDE_ASM(fldCmd_HIKI_t1);

s32 fldCmd_FOCUS_t1(u32 *a1, s32 a2)
{
    return btlEcmCmdFocus(*a1, a1[1], a1[2], a2);
}

void fldCmd_SETVIEW_t1(s32 *a1, u8 *a2)
{
    btlEcmCmdSetview(a1[1], a1[2], a1[3]);
    *a2 = 3;
}

void fldCmd_CHARACAMERA_t1(s32 *a1, u8 *a2)
{
}

INCLUDE_ASM(fldCmd_BANKSET_t1);

void fldCmd_BANKPARG_t1(s16 *a1, u8 *a2)
{
    btlEcmCmdBankparg(*a1);
    *a2 = 3;
}

void **fldCmd_BANKLOAD_t1(s16 *a1, s32 a2)
{
    return btlEcmCmdBankload(*a1, a2);
}

INCLUDE_ASM(fldCmd_CHARASET_t1);

void fldCmd_CHARADEL_t1(s32 *a1, u8 *a2)
{
    btlEcmCmdCharadel(a1[0], a1[1]);
    *a2 = 3;
}

void fldCmd_CHARAPAL_t1(s32 *a1, u8 *a2)
{
}

INCLUDE_ASM(fldCmd_MOVE_t1);

s32 fldCmd_FindUnitByChar(s32 *a1, s32 a2)
{
    return btlEcmFindUnitByChar(a1[0], a1[1], a1[2], a2);
}

INCLUDE_ASM(fldCmd_ANIME_t1);

s32 fldCmd_PANIME_t1(s32 *a1)
{
    return btlEcmCmdPanime(*a1, a1[1], a1[2]);
}

void fldCmd_ANIMEOFF_t1(u32 *a1, u8 *a2)
{
  btlEcmCmdAnimeoff(*a1);
  *a2 = 3;
}

void fldCmd_MUKI_t1(s32 *a1, u8 *a2)
{
    btlEcmCmdMuki(a1[0], a1[1]);
    *a2 = 3;
}

void fldCmd_MUKI8_t1(s32 *a1, u8 *a2)
{
}

void fldCmd_KAO_t1(s32 *a1, u8 *a2)
{
}

INCLUDE_ASM(fldCmd_CHARAWAIT_t1);

void fldCmd_MUKI2CHAR_t1(s32 *a1, u8 *a2)
{
}

void fldCmd_MUKI4CHAR_t1(s32 *a1, u8 *a2)
{
}

void fldCmd_BUKISET(s32 *a1, u8 *a2)
{
  btlEcmCmdBukiset(*a1);
  *a2 = 3;
}

void fldCmd_BUKIPARG(u32 *a1, u8 *a2)
{
  btlEcmCmdBukiparg(*a1);
  *a2 = 3;
}

void fldCmd_CHARATOUMEI_t1(u32 *a1)
{
    btlEcmCmdCharatoumei(*a1, a1[1]);
}

INCLUDE_ASM(fldCmd_EVENT_t1);
INCLUDE_ASM(fldCmd_FADESET_t1);

void fldCmd_FADEINSIDE(s32 a1, u8 *a2)
{
    drawResetFadeScale();
    drawFadeInBlack(16);
    *a2 = 3;
}

void fldCmd_FADEOUTSIDE_t1(s32 a1, u8 *a2)
{
    *a2 = 3;
}

INCLUDE_ASM(fldCmd_FADEWAIT_t1);

void fldCmd_SE(s32 *a1, u8 *a2)
{
}

INCLUDE_ASM(fldCmd_BGM);
INCLUDE_ASM(fldCmd_BGMLOAD);
INCLUDE_ASM(fldCmd_SNDFADE);
INCLUDE_ASM(fldCmd_SNDFADEOUT);
INCLUDE_ASM(fldCmd_SNDSTOP);
INCLUDE_ASM(fldCmd_SNDWAIT);

void fldCmd_GETSNDREQ(s32 *a1, u8 *a2)
{
}

void fldCmd_NGPG(s32 *a1, u8 *a2)
{
}

s32 fldCmd_PCOME(s32 *a1, s32 a2)
{
    return btlEcmCmdPcome(*a1, a1[1], a2);
}

INCLUDE_ASM(fldCmd_PATACK);
INCLUDE_ASM(fldCmd_PDEL);
INCLUDE_ASM(fldCmd_PLOAD);
INCLUDE_ASM(fldCmd_MLOAD);

void fldCmd_Nop(s32 *a1, u8 *a2)
{
}

void fldCmd_JumpIfTrue(s32 *a1, u8 *a2)
{
    fldCmdTable_t *target;

    target = &scrPack->cmdTable[a1[1] - 1];
    if (scrGetArgValue(*a1)) {
        scrWork->current->pc = target;
    }
    *a2 = 3;
}

INCLUDE_ASM(fldCmd_JumpIfFalse);
INCLUDE_ASM(fldCmd_JumpIfEqual);
INCLUDE_ASM(fldCmd_JumpIfNotEqual);
INCLUDE_ASM(fldCmd_JumpIfInRange);
INCLUDE_ASM(fldCmdTableProcId6);

void fldCmdTableSetId7(u32 *a1, u8 *a2)
{
    scrWork_t *work;
    fldCmdTable_t *target;

    target = &scrPack->cmdTable[*a1 - 1];
    work = scrWork;
    work->current->pc = (s32)target;
    *a2 = 3;
}

void fldCmd_SetReg(u32 *a1, u8 *a2)
{
    s32 *v3;

    v3 = &scrWork->bank.vars[*a1];
    *v3 = scrGetArgValue(a1[1]);
    *a2 = 3;
}

INCLUDE_ASM(fldCmd_AddReg);
INCLUDE_ASM(fldCmd_Sub);
INCLUDE_ASM(fldCmd_PUSH);
INCLUDE_ASM(fldCmd_POP);

void fldCmdTableProcId13(u32 *a1, void *a2)
{
    scrWorkFreeInit(&scrPack->procs[*a1], a2);
}

INCLUDE_ASM(fldCmdTableSetId14);
INCLUDE_ASM(fldCmdTableSetId15);
INCLUDE_ASM(fldCmd_Rand);
INCLUDE_ASM(fldCmdTableSetId17);

void fldCmd_CWAIT(u32 *a1, u8 *a2)
{
    fldCmdTable_t *cmd = &scrPack->cmdTable[*a1];

    *a2 = cmd->cmdCWAITValue;
    if (scrWork->fldCmdEntry[(u16)cmd->cmdEntryIndex].func == NULL) {
        *a2 = 3;
    }
}

void fldCmdTableProcId19(u32 *a1, u8 *a2)
{
    u16 *text = (u16 *)(scrPack->text + *a1);
    fldCmdJumpIfTrueWork_t *current = scrWork->current;
    s16 position[2] __attribute__((aligned(4)));

    memcpy(position, lit_InitFuncIs088dc1d8_08bfe458, sizeof(position));
    current->cmdTableValue = evtSelectInitWorkInit(text, position, 1, a2)->win;
}

INCLUDE_ASM(fldCmdTableProcId20);

void fldCmd_GetItemName(u32 *a1, u8 *a2)
{
    char *name;

    name = datGetName(8, scrGetArgValue(a1[1]));
    scrRegs[*a1] = (s32)name;
    *a2 = 3;
}

INCLUDE_ASM(fldCmd_GetCatName);
INCLUDE_ASM(fldCmd_GetDemonName);

void fldCmdTableProcId24(u32 *a1, u8 *a2)
{
    char *name;

    name = datGetName(2, scrGetArgValue(a1[1]));
    scrRegs[*a1] = (s32)name;
    *a2 = 3;
}

void fldCmdTableProcId25(u32 *a1, u8 *a2)
{
    char *name;

    name = datGetName(14, scrGetArgValue(a1[1]));
    scrRegs[*a1] = (s32)name;
    *a2 = 3;
}

INCLUDE_ASM(fldCmdTableProcId26);
INCLUDE_ASM(fldCmd_FormatNumber);

void fldCmd_MesPicStart(fldCmdMesPicStartWork_t *a1, u8 *a2)
{
    if (shopGetAltPicMode()) {
        if (!menuCheckMesPicActive()) {
            menuMesPicStart(a1->id);
        }
        *a2 = 3;
    } else {
        a1->value = (s32)evtPicRequestLoad(a1->id, a2);
    }
}

INCLUDE_DATA(fldCmdPicPosTable);
INCLUDE_DATA(evtPicPosTable);
INCLUDE_DATA(D_08C53C06);
INCLUDE_DATA(fldCmdTable);
INCLUDE_DATA(fldCmdTable3);
INCLUDE_DATA(D_08C54CB8);
INCLUDE_DATA(fldCmdTable1);
INCLUDE_DATA(D_08C55510);
INCLUDE_DATA(fldCmdTable2);
INCLUDE_DATA(D_08C55D68);
INCLUDE_DATA(fldGroupBnpTable);

INCLUDE_ASM(fldCmd_PicStart);
INCLUDE_ASM(fldCmdTableProcId30);
INCLUDE_ASM(fldCmd_MovePicToPos);
INCLUDE_ASM(fldCmdTableProcId32);

void fldCmdTableProcId33(u32 *a1, u8 *a2)
{
    if (shopGetAltPicMode()) {
        *a2 = 3;
    } else {
        *a2 = scrPack->cmdTable[*a1].cmdCWAITValue;
    }
}

void fldCmd_InvertPicturePalette(u32 *a1, u8 *a2)
{
    btlEcmWorkScrBuf_t *pack;
    scrPackPRCRecP_t *rec;
    s32 index;

    if (shopGetAltPicMode()) {
        *a2 = 3;
        return;
    }
    pack = scrPack;
    rec = ((scrPackPicRec_t *)((u8 *)pack + pack->cmdTable[*a1].cmdPicValue))->pic;
    index = rec->cmdInvertPictureIndex;
    rec->invert = a1[1];
    drawInvertPicturePalette(index);
    *a2 = 3;
}

void fldCmd_OpenMesBox(void)
{
    evtMesResetFadeOut();
    evtSelectOpenMesBox();
}

void fldCmd_MesBoxClose(s32 a1, u8 *a2)
{
    if (shopGetAltPicMode()) {
        *a2 = 3;
        return;
    }
    evtMesBoxClose();
    *a2 = 3;
}

void fldCmdTableSetId92(s32 a1, u8 *a2)
{
    scrWork->current->cmdTableCount = 0;
    *a2 = 3;
}

void fldCmdTableUpdateId93(s32 *a1, u8 *a2)
{
    fldCmdJumpIfTrueWork_t *current = scrWork->current;

    current->cmdTableCount += scrWork->cmdTableCount;
    *a2 = 2;
    if (current->cmdTableCount >= *a1) {
        *a2 = 3;
    }
    if (scrGetProcFlag() == 1 && sysPadCheckTrigger(0x2000)) {
        *a2 = 3;
    }
}

void fldCmd_SetFlag(s32 *a1, u8 *a2)
{
    sysGameWork.flags[*a1 / 32] |= 1 << (*a1 & 31);
    *a2 = 3;
}

INCLUDE_ASM(fldCmd_ClearFlag);

#ifdef NON_MATCHING
/* 28 of 34 words differ: proto fix s32 *a1 (signed /32); if/else store of 1/0 shape; 8 reg-only (li 1 hoisted into t0) */
void fldCmd_GETBIT(s32 *a1, u8 *a2)
{
    s32 bit;

    bit = a1[1];
    if (sysGameWork.flags[bit / 32] & (1 << (bit & 31))) {
        scrWork->bank.vars[*a1] = 1;
    } else {
        scrWork->bank.vars[*a1] = 0;
    }
    *a2 = 3;
}
#else
INCLUDE_ASM(fldCmd_GETBIT);
#endif

INCLUDE_ASM(fldCmd_SetLocalFlag);
INCLUDE_ASM(fldCmd_ClearLocalFlag);
INCLUDE_ASM(fldCmd_CheckLocalFlag);
INCLUDE_ASM(fldCmd_CheckMemberFlag);

void fldCmdTableProcId101(s16 *a1, u8 *a2)
{
    sysGameRec_t *rec;

    rec = fldGetMemberRec(*a1);
    *a2 = 3;
    if (rec) {
        rec->flags &= ~0x10;
    }
}

INCLUDE_ASM(fldCmd_RTNNKM);
INCLUDE_ASM(fldCmd_EQP2ITM);
INCLUDE_ASM(fldCmdTableSetId104);
INCLUDE_ASM(fldCmd_GETHP);
INCLUDE_ASM(fldCmdTableSetId106);
INCLUDE_ASM(fldCmd_CheckPersona);
INCLUDE_ASM(fldCmd_PUTPERSONA);
INCLUDE_ASM(fldCmdTableProcId109);
INCLUDE_ASM(fldCmdTableProcId110);
INCLUDE_ASM(fldCmdTableProcId111);
INCLUDE_ASM(fldCmd_CheckItemFull);
INCLUDE_ASM(fldCmd_CheckStockFull);
INCLUDE_ASM(fldCmd_AddMoney);
INCLUDE_ASM(fldCmdTableProcId115);
INCLUDE_ASM(fldCmdTableProcId116);
INCLUDE_ASM(fldCmd_RemoveItem);
INCLUDE_ASM(fldCmd_RemovePersona);
INCLUDE_ASM(fldCmd_AddPersona);
INCLUDE_ASM(fldCmd_PERSONAOUT);
INCLUDE_ASM(fldCmd_DamageParty);

void fldCmd_HPREC(s16 *a1, u8 *a2)
{
    sysGameRec_t *MemberRec;

    MemberRec = fldGetMemberRec(*a1);
    MemberRec->hp = fldGetMemberRecCalc(*a1, 4);
    *a2 = 3;
}

INCLUDE_ASM(fldCmdTableProcId123);

void fldCmd_SPREC(s16 *a1, u8 *a2)
{
    sysGameRec_t *MemberRec;

    MemberRec = fldGetMemberRec(*a1);
    MemberRec->sp = fldGetMemberRecCalc(*a1, 6);
    *a2 = 3;
}

INCLUDE_ASM(fldCmd_STCHG);
INCLUDE_ASM(fldCmd_STREC);
INCLUDE_ASM(fldCmd_EQUIP);

void fldCmd_Result3Id128(s32 a1, u8 *a2)
{
    *a2 = 3;
}

void fldCmd_Result3Id129(s32 a1, u8 *a2)
{
    *a2 = 3;
}

void fldCmd_Result3Id130(s32 a1, u8 *a2)
{
    *a2 = 3;
}

void fldCmd_Result3Id131(s32 a1, u8 *a2)
{
    *a2 = 3;
}

void fldCmd_Result3Id132(s32 a1, u8 *a2)
{
    *a2 = 3;
}

void fldCmd_NopId133(s32 *a1, u8 *a2)
{
}

void fldCmd_NopId134(s32 *a1, u8 *a2)
{
}

void fldCmd_NopId135(s32 *a1, u8 *a2)
{
}

void fldCmdTableSetId150(s32 *a1, u8 *a2)
{
    if (a1[0] == 0) {
        fldLocation.eflwEventId = a1[1];
    } else {
        fldLocation.eflwEventId = a1[1] + 249;
    }
    sysGameWork.eventId = fldLocation.eflwEventId;
    *a2 = 3;
}

INCLUDE_ASM(fldCmd_GETDGNINF);
INCLUDE_ASM(fldCmd_PlayBgm);

void fldCmd_NopId162(s32 *a1, u8 *a2)
{
}

void fldCmd_TAIKIONALL(s32 a1, u8 *a2)
{
  sndStopStream(1);
  *a2 = 3;
}
