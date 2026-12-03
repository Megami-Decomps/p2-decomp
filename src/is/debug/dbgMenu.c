#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/frmForm.h"
#include "debug/dbgHit.h"
#include "debug/dbgMenu.h"
#include "debug/dbgModelMenu.h"
#include "debug/dbgStoreTest.h"
#include "debug/dbgTransTest.h"
#include "debug/movTest.h"
#include "dungeon/cmbMap.h"
#include "event/evtScript.h"
#include "facility/fclPersona.h"
#include "field/fldAutoMap.h"
#include "field/fldBg.h"
#include "field/fldCamera.h"
#include "field/fldMain.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "gte/gteMatrix.h"
#include "lib/libc/libc.h"
#include "lib/sceGiq/sceGiq.h"
#include "menu/menuCommon.h"
#include "menu/mmpAnalyzeMember.h"
#include "quest/qstDraw.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"
#include "sound/sndControl.h"
#include "status/stsStatus.h"
#include "store/storeNet.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"

static inline void dbgDungeonGlyphUv(s32 c, f32 *u, f32 *v)
{
    if (c == '>') {
        *u = 104.0f;
        *v = 88.0f;
    } else if (c == '<') {
        *u = 120.0f;
        *v = 88.0f;
    } else if (c == '_') {
        *u = 8.0f;
        *v = 88.0f;
    } else if (c == '-') {
        *u = 104.0f;
        *v = 80.0f;
    } else if (c == '.') {
        *u = 0.0f;
        *v = 88.0f;
    } else if ((u8)(c - '0') < 10) {
        *u = 8 * (c - '0') + 8;
        *v = 0.0f;
    } else if ((u8)(c - 'a') < 11) {
        *u = 8 * (c - 'a') + 40;
        *v = 16.0f;
    } else if ((u8)(c - 'l') < 15) {
        *u = 8 * (c - 'l');
        *v = 24.0f;
    } else if ((u8)(c - 'A') < 5) {
        *u = 8 * (c - 'A') + 88;
        *v = 0.0f;
    } else if ((u8)(c - 'F') < 16) {
        *u = 8 * (c - 'F');
        *v = 8.0f;
    } else if ((u8)(c - 'V') < 5) {
        *u = 8 * (c - 'V');
        *v = 16.0f;
    }
}
static inline __attribute__((always_inline)) void dbgDungeonText(const char *text, f32 x, f32 y, s32 preAdvance, drawCmdCreateSpriteRecWork_t *glyph)
{
    f32 u = 0.0f;
    f32 v = 0.0f;
    s32 c = *text;

    if (c == 0) {
        return;
    }
    do {
        while (c == ' ') {
            u = 0.0f;
            v = 0.0f;
            glyph->picture = 5;
            glyph->clut = 1;
            glyph->u = u;
            glyph->v = v;
            glyph->w = 8.0f;
            glyph->h = 8.0f;
            if (preAdvance) {
                x += 8.0f;
                drawCmdCreateSpriteRec(glyph, -1, x, y);
            } else {
                drawCmdCreateSpriteRec(glyph, -1, x, y);
                x += 8.0f;
            }
            c = *++text;
            if (c == 0) {
                return;
            }
        }
        dbgDungeonGlyphUv(c, &u, &v);
        glyph->picture = 5;
        glyph->clut = 1;
        glyph->u = u;
        glyph->v = v;
        glyph->w = 8.0f;
        glyph->h = 8.0f;
        if (preAdvance) {
            x += 8.0f;
            drawCmdCreateSpriteRec(glyph, -1, x, y);
        } else {
            drawCmdCreateSpriteRec(glyph, -1, x, y);
            x += 8.0f;
        }
        c = *++text;
    } while (c != 0);
}
static inline __attribute__((always_inline)) void dbgDrawValue(const char *text, f32 x, f32 y, s32 preAdvance, drawCmdCreateSpriteRecWork_t *glyph)
{
    f32 u = 0.0f;
    f32 v = 0.0f;
    s32 c = *text;

    while (c != '\0') {
        if (c == ' ') {
            u = 0.0f;
            v = 0.0f;
        } else {
            dbgDungeonGlyphUv(c, &u, &v);
        }
        glyph->picture = 5;
        glyph->clut = 1;
        glyph->u = u;
        glyph->v = v;
        glyph->w = 8.0f;
        glyph->h = 8.0f;
        if (preAdvance) {
            x += 8.0f;
            drawCmdCreateSpriteRec(glyph, -1, x, y);
        } else {
            drawCmdCreateSpriteRec(glyph, -1, x, y);
            x += 8.0f;
        }
        c = *++text;
    }
}
/* These fields advance the cursor before drawing each tile, including spaces. */
static inline __attribute__((always_inline)) void dbgBgmVoiceDrawValue(const char *text, f32 x, f32 y, drawCmdCreateSpriteRecWork_t *glyph)
{
    dbgDrawValue(text, x, y, 1, glyph);
}
static inline void dbgDungeonHex(char text[4], u32 num)
{
    s32 digit;

    digit = (num >> 8) & 15;
    text[0] = digit < 10 ? digit + '0' : digit + 'A' - 10;
    digit = (num >> 4) & 15;
    text[1] = digit < 10 ? digit + '0' : digit + 'A' - 10;
    digit = num & 15;
    text[2] = digit < 10 ? digit + '0' : digit + 'A' - 10;
    text[3] = 0;
}
static inline __attribute__((always_inline)) void dbgDungeonNumber(s32 value, f32 y, s32 preAdvance, char text[4], drawCmdCreateSpriteRecWork_t *glyph)
{
    char *digits;
    f32 x = 432.0f;
    s32 i;

    if (value < 0) {
        text[0] = '-';
        value = -value;
    } else {
        text[0] = ' ';
    }
    digits = sysSplitDigits(value);
    text[1] = digits[4] + '0';
    text[2] = 0;
    dbgDungeonText(text, x, y, 0, glyph);
    x += 16.0f;
    for (i = 3; i >= 0; i--) {
        text[0] = digits[i] + '0';
        text[1] = 0;
        dbgDungeonText(text, x, y, preAdvance, glyph);
        x += 8.0f;
    }
}

/* The debug font uses a single 8x8 tile for each character. */
static inline __attribute__((always_inline)) void dbgEventBgDrawText(const char *text, f32 x, f32 y)
{
    f32 u = 0.0f;
    f32 v = 0.0f;
    s32 c = *text;

    while (c != '\0') {
        drawCmdCreateSpriteRecWork_t glyph;
        s32 index;

        if (c == ' ') {
            u = 0.0f;
            v = 0.0f;
        } else if (c == '>') {
            u = 104.0f;
            v = 88.0f;
        } else if (c == '<') {
            u = 120.0f;
            v = 88.0f;
        } else if (c == '_') {
            u = 8.0f;
            v = 88.0f;
        } else if (c == '-') {
            u = 104.0f;
            v = 80.0f;
        } else if (c == '.') {
            u = 0.0f;
            v = 88.0f;
        } else if ((u8)(index = c - '0') < 10) {
            u = index * 8 + 8;
            v = 0.0f;
        } else if ((u8)(index = c - 'a') < 11) {
            u = index * 8 + 40;
            v = 16.0f;
        } else if ((u8)(index = c - 'l') < 15) {
            u = index * 8;
            v = 24.0f;
        } else if ((u8)(index = c - 'A') < 5) {
            u = index * 8 + 88;
            v = 0.0f;
        } else if ((u8)(index = c - 'F') < 16) {
            u = index * 8;
            v = 8.0f;
        } else if ((u8)(index = c - 'V') < 5) {
            u = index * 8;
            v = 16.0f;
        }
        glyph.picture = 5;
        glyph.clut = 1;
        glyph.u = u;
        glyph.v = v;
        glyph.w = 8.0f;
        glyph.h = 8.0f;
        drawCmdCreateSpriteRec(&glyph, 0xFFFFFFFF, x, y);
        text++;
        x += 8.0f;
        c = *text;
    }
}
static inline __attribute__((always_inline)) void dbgEventBgDrawHex(char *text, u32 value, f32 x, f32 y)
{
    s32 digit;

    digit = (value >> 8) & 0xF;
    text[0] = digit < 10 ? digit + '0' : digit + 'A' - 10;
    digit = (value >> 4) & 0xF;
    text[1] = digit < 10 ? digit + '0' : digit + 'A' - 10;
    digit = value & 0xF;
    text[2] = digit < 10 ? digit + '0' : digit + 'A' - 10;
    text[3] = '\0';
    dbgEventBgDrawText(text, x, y);
}
static inline __attribute__((always_inline)) void dbgEventBgDrawCoord(char *text, s32 value, f32 y)
{
    const char *digits;
    s32 i;
    f32 x = 432.0f;

    if (value < 0) {
        text[0] = '-';
        value = -value;
    } else {
        text[0] = ' ';
    }
    digits = sysSplitDigits(value);
    for (i = 0; i < 5; i++) {
        if (i == 0) {
            text[1] = digits[4] + '0';
            text[2] = '\0';
            dbgEventBgDrawText(text, x, y);
            x += 16.0f;
        } else {
            text[0] = digits[4 - i] + '0';
            text[1] = '\0';
            dbgEventBgDrawText(text, x, y);
            x += 8.0f;
        }
    }
}

INCLUDE_ASM(btlCmdMenuTopSlideUpdate);
INCLUDE_ASM(btlCmdMenuTopSlideUpdateProc);
INCLUDE_ASM(btlFusionCondSlideUpdateProc);
INCLUDE_ASM(btlFusionCondSlideUpdate);
INCLUDE_ASM(btlCmdMenuFusionSlideUpdate);
INCLUDE_ASM(btlCmdMenuFusionWaitOpen);
INCLUDE_ASM(btlCmdMenuOrderWaitOpen);
INCLUDE_ASM(btlCmdMenuFormationWaitOpen);
INCLUDE_ASM(comCmdPADJMPProc);
INCLUDE_ASM(dbgGetMenuShowFlagProc);

s32 dbgGetMenuShowFlag(void)
{
    return dbgMenuShowFlag;
}

INCLUDE_ASM(fileLoadPackRetry);

s32 btlLoadPictureFile(u32 *a1, s32 index, s32 a3)
{
    return drawLoadPictureFile(a1, index, a3);
}

void drawGetPictureSize(s32 *w, s32 *h, s32 index)
{
    sceGiqImage_t *image;

    image = sceGiqPictureGetImage(drawGetPictureEntry(index));
    *w = sceGiqImageGetWidth(image, 0);
    *h = sceGiqImageGetHeight(image, 0);
}

INCLUDE_ASM(dbgDrawStr);
INCLUDE_ASM(dbgGetDungeonEntry);
INCLUDE_ASM(dbgCharViewLoadEntry);
INCLUDE_ASM(dbgMenuUpdateLoad);
INCLUDE_ASM(dbgEditorUpdateDraw);
INCLUDE_ASM(dbgEditorUpdate);
INCLUDE_ASM(dbgLoadMenuPicture);
INCLUDE_ASM(dbgMenuInit);
INCLUDE_ASM(drawLoadPictureFileRetry);

#ifdef NON_MATCHING
/* Glyph-loop layout and register scheduling differ; external float pool (1517 positional words off, 1526 vs 1500 words). */
void dbgBgmVoiceUpdate(void)
{
    char text[4];
    drawCmdCreateSpriteRecWork_t glyph;
    s32 active = D_08CE35C4;
    s32 mode;
    s32 count = 144;
    s32 step;
    const char *name;

    switch (active) {
    case 1:
        mode = D_08CE35C0;
        if (mode != 0 && mode != active) {
            count = 312;
        }
        step = sysPadCheckHeld(0x200) ? 16 : 1;
        if (sysPadCheckTrigger(0x2000)) {
            if (D_08CE35C0 == 0) {
                sndStopStream(0);
                sndWaitStream(0);
                sndStreamRequestWait(dbgMenuValue, 0, 0x8000);
            } else if (D_08CE35C0 == 1) {
                sndStopStream(0);
                sndWaitStream(0);
                sndStreamRequestWait(count + dbgMenuValue, 0, 0x8000);
            } else {
                sndStopStream(1);
                sndWaitStream(1);
                sndPlayBgmDefault(dbgMenuValue, 1);
            }
        } else if (sysPadCheckTrigger(0x4000)) {
            D_08CE35C4 = 0;
        } else if (sysPadCheckTriggerBits(0x80)) {
            dbgMenuValue -= step;
            if ((s32)dbgMenuValue < 0) {
                dbgMenuValue = count - 1;
            }
        } else if (sysPadCheckTriggerBits(0x20)) {
            dbgMenuValue += step;
            if ((s32)dbgMenuValue > count - 1) {
                dbgMenuValue = 0;
            }
        }

        mode = D_08CE35C0;
        if (mode == 0) {
            name = dbgBgmNameTable[dbgMenuValue];
        } else if (mode == 1) {
            name = dbgBgmArrangeNameTable[dbgMenuValue];
        } else {
            name = dbgVoiceNameTable[dbgMenuValue];
        }
        dbgDungeonText(lit_SNO_08c16154, 204.0f, 116.0f, 0, &glyph);
        dbgDungeonText(lit_SSym_08c16160, 220.0f, 132.0f, 0, &glyph);
        dbgDungeonHex(text, dbgMenuValue);
        dbgBgmVoiceDrawValue(text, 228.0f, 132.0f, &glyph);
        dbgDungeonText(lit_SSym_08c16150, 252.0f, 132.0f, 0, &glyph);
        dbgBgmVoiceDrawValue(name, 220.0f, 140.0f, &glyph);
        break;

    case 0:
        if (sysPadCheckTrigger(0x2000)) {
            D_08CE35C4 = 1;
            dbgMenuValue = 0;
        } else if (sysPadCheckTrigger(0x4000)) {
            dbgMenuActive.active = 0;
            sndFadeEventSound(0x3167, 0, 180);
        } else if (sysPadCheckTriggerBits(0x10)) {
            if (--D_08CE35C0 < 0) {
                D_08CE35C0 = 2;
            }
        } else if (sysPadCheckTriggerBits(0x40)) {
            mode = ++D_08CE35C0;
            D_08CE35C0 = mode < 3 ? mode : 0;
        }

        dbgDungeonText(lit_SBGMORG_08c1612c, 204.0f, 116.0f, 0, &glyph);
        dbgDungeonText(lit_SBGMARG_08c16138, 204.0f, 124.0f, 0, &glyph);
        dbgDungeonText(lit_SVOICE_08c16144, 204.0f, 132.0f, 0, &glyph);
        dbgDungeonText(lit_SSym_08c16150, 196.0f, 116 + D_08CE35C0 * 8, 0, &glyph);
        break;
    }
}
#else
INCLUDE_ASM(dbgBgmVoiceUpdate);
#endif

static inline __attribute__((always_inline)) void dbgCharViewDrawHex(char *text, u32 value, f32 x, f32 y)
{
    text[0] = (value >> 8) & 0xf;
    if (text[0] < 10) {
        text[0] += '0';
    } else {
        text[0] += 'A' - 10;
    }
    text[1] = (value >> 4) & 0xf;
    if (text[1] < 10) {
        text[1] += '0';
    } else {
        text[1] += 'A' - 10;
    }
    text[2] = value & 0xf;
    if (text[2] < 10) {
        text[2] += '0';
    } else {
        text[2] += 'A' - 10;
    }
    text[3] = '\0';
    dbgEventBgDrawText(text, x, y);
}

#ifdef NON_MATCHING
/* glyph and load loop scheduling, register allocation, block layout, literal pools (2384 positional words differ; 2321 vs 2401 words) */
void dbgCharViewUpdate(void)
{
    char text[4];
    s32 state = dbgCharViewFlag;
    s32 step;
    s32 limit;
    s32 i;
    s32 index;
    u32 picture;
    s16 **banks;
    char **data;
    s16 *sprites;
    u32 *cluts;

    if (state == 0) {
        if (sysPadCheckTrigger(0x2000)) {
            dbgMenuValue = 1;
            dbgCharViewFlag = 1;
        } else if (sysPadCheckTrigger(0x4000)) {
            dbgMenuActive.active = 0;
            sysMemFree(sprPool);
            for (i = 0; i < 32; i++) {
                sysMemFree(dbgCharViewBufs_1[i]);
                sysMemFree(dbgCharViewBufs_0[i]);
                picture = dbgCharViewClutTable[i];
                if (picture != 0) {
                    drawFreePicture(picture);
                }
            }
        } else if (sysPadCheckTriggerBits(0x10)) {
            if (--dbgMenuState < 0) {
                dbgMenuState = 2;
            }
        } else if (sysPadCheckTriggerBits(0x40)) {
            if (++dbgMenuState >= 3) {
                dbgMenuState = 0;
            }
        }
        dbgEventBgDrawText("DNG SPR  ", 204.0f, 116.0f);
        dbgEventBgDrawText("EVT SPR  ", 204.0f, 124.0f);
        dbgEventBgDrawText("DVL SPR  ", 204.0f, 132.0f);
        dbgEventBgDrawText(">", 196.0f, 116 + dbgMenuState * 8);
        return;
    }
    if (state == 1) {
        step = sysPadCheckHeld(0x200) ? 16 : 1;
        limit = state;
        if (dbgMenuState == 1) {
            limit = 455;
        } else if (dbgMenuState == 2) {
            limit = 255;
        } else if (dbgMenuState == 0) {
            limit = 406;
        }
        if (sysPadCheckTrigger(0x2000)) {
            dbgCharViewCount = 0;
            if (dbgMenuState == 1) {
                fileBnpStartLoad(7000, sysFileTable[dbgMenuActive.fileIndex], dbgCharViewLoadEntry);
            } else if (dbgMenuState == 2) {
                fileBnpStartLoad(1010, &dbgCharViewFuncTable[dbgMenuActive.fileIndex * 4], dbgCharViewLoadEntry);
            } else if (dbgMenuState == 0) {
                fileBnpStartLoad(7001, cmbBankFiles[dbgMenuActive.fileIndex], dbgCharViewLoadEntry);
            }
            fileBnpLoadWait();
            dbgCharViewState = 0;
            dbgMenuActive.spriteIndex = 0;
            banks = dbgCharViewBufs_1;
            data = dbgCharViewBufs_0;
            sprites = dbgCharViewUpdateBufB;
            cluts = dbgCharViewClutTable;
            for (i = 0; i < (u32)dbgCharViewCount; i++, banks++, data++, sprites++, cluts++) {
                index = cmbCreateSprObj(D_08CE35C8.pos, D_08CE35C8.attr, *banks, *data);
                *sprites = index;
                if (dbgCharViewCount == 1 || i == dbgMenuActive.spriteIndex) {
                    fldCharaSprPool->obj[index].x = 240;
                } else {
                    fldCharaSprPool->obj[index].x = 400;
                }
                fldCharaSprPool->obj[*sprites].y = 136;
                fldCharaSprPool->obj[*sprites].scale = 4096;
                fldCharaSprPool->obj[*sprites].slot = *cluts;
                sprObjSetAnim(*sprites, dbgMenuActive.animIndex, 0);
            }
            dbgCharViewFlag = 2;
        } else if (sysPadCheckTrigger(0x4000)) {
            dbgCharViewFlag = 0;
        } else if (sysPadCheckTriggerBits(0x80)) {
            dbgMenuActive.fileIndex -= step;
            if (dbgMenuActive.fileIndex <= 0) {
                dbgMenuActive.fileIndex = limit - 1;
            }
        } else if (sysPadCheckTriggerBits(0x20)) {
            dbgMenuActive.fileIndex += step;
            if (dbgMenuActive.fileIndex > limit - 1) {
                dbgMenuActive.fileIndex = 1;
            }
        }
        dbgEventBgDrawText("NO       ", 204.0f, 116.0f);
        dbgEventBgDrawText("<", 220.0f, 132.0f);
        dbgCharViewDrawHex(text, dbgMenuActive.fileIndex, 228.0f, 132.0f);
        dbgEventBgDrawText(">", 252.0f, 132.0f);
        return;
    }

    if (sysPadCheckTrigger(0x4000)) {
        dbgCharViewFlag = 1;
        sprites = dbgCharViewUpdateBufB;
        cluts = dbgCharViewClutTable;
        for (i = 0; i < (u32)dbgCharViewCount; i++, sprites++, cluts++) {
            sprObjFree(*sprites);
            picture = *cluts;
            if (picture != 0) {
                drawFreePicture(picture);
                *cluts = 0;
            }
        }
    } else {
        if (sysPadCheckTriggerBits(0x80) && dbgCharViewState == 0) {
            if (--dbgMenuActive.animIndex < 0) {
                dbgMenuActive.animIndex = 127;
            }
            goto rebuild;
        }
        if (sysPadCheckTriggerBits(0x20) && dbgCharViewState == 0) {
            if (++dbgMenuActive.animIndex >= 128) {
                dbgMenuActive.animIndex = 0;
            }
        rebuild:
            banks = dbgCharViewBufs_1;
            data = dbgCharViewBufs_0;
            sprites = dbgCharViewUpdateBufB;
            cluts = dbgCharViewClutTable;
            for (i = 0; i < (u32)dbgCharViewCount; i++, banks++, data++, sprites++, cluts++) {
                sprObjFree(*sprites);
                *sprites = cmbCreateSprObj(D_08CE35C8.pos, D_08CE35C8.attr, *banks, *data);
                fldCharaSprPool->obj[*sprites].scale = 4096;
                fldCharaSprPool->obj[*sprites].slot = *cluts;
                sprObjSetAnim(*sprites, dbgMenuActive.animIndex, 0);
            }
        } else if (sysPadCheckTriggerBits(0x10)) {
            if (--dbgMenuActive.spriteIndex < 0) {
                dbgMenuActive.spriteIndex = dbgCharViewCount - 1;
            }
        } else if (sysPadCheckTriggerBits(0x40)) {
            if ((u32)++dbgMenuActive.spriteIndex > (u32)(dbgCharViewCount - 1)) {
                dbgMenuActive.spriteIndex = 0;
            }
        } else if (sysPadCheckTrigger(0x1000)) {
            dbgCharViewState = dbgCharViewState == 0;
        } else if (sysPadCheckTrigger(0x8000)) {
            sndThreadBgmNop(1, 0, 0, 480, 272);
            dbgCharViewMode = 2;
        } else if (sysPadCheckTrigger(0x200) && dbgCharViewState != 0) {
            dbgCharViewState = 2;
        }
    }
    if (dbgCharViewCount == 1) {
        fldCharaSprPool->obj[dbgCharViewUpdateBufB[0]].x = 240;
        fldCharaSprPool->obj[dbgCharViewUpdateBufB[0]].y = 136;
    } else {
        for (i = 0; i < dbgCharViewCount; i++) {
            index = dbgCharViewUpdateBufB[i];
            if (i != dbgMenuActive.spriteIndex) {
                fldCharaSprPool->obj[index].x = 400;
            } else {
                fldCharaSprPool->obj[index].x = 240;
            }
            fldCharaSprPool->obj[dbgCharViewUpdateBufB[i]].y = 136;
        }
    }
    dbgCharViewDrawHex(text, dbgMenuActive.fileIndex, 164.0f, 8.0f);
    dbgCharViewDrawHex(text, dbgMenuActive.animIndex, 228.0f, 8.0f);
    dbgCharViewDrawHex(text, dbgMenuActive.spriteIndex, 228.0f, 16.0f);
    dbgCharViewDrawHex(text, fldCharaSprPool->obj[dbgCharViewUpdateBufB[dbgMenuActive.spriteIndex]].counter, 228.0f, 24.0f);
    if (dbgCharViewState == 0) {
        sprPoolUpdateObjs();
    } else if (dbgCharViewState == 2) {
        sprPoolUpdateObjs();
        dbgCharViewState = 1;
    }
    cmbDrawSprObjs();
}
#else
INCLUDE_ASM(dbgCharViewUpdate);
#endif

#ifdef NON_MATCHING
/* Glyph-loop layout and regalloc/scheduling differ; float pool is external (2766 positional words off; 2824 vs 2757 words). */
void dbgDungeonViewUpdate(void)
{
    drawCmdCreateSpriteRecWork_t glyph;
    char text[4];
    s16 playerScreen[2];

    if (!dbgDungeonViewUpdateFlagB) {
        if (sysPadCheckTrigger(0x2000)) {
            s32 index = dbgMenuValue;
            dbgDungeonEntry_t *entry = &dbgDungeonTable[index];

            fldLocation.map = index;
            fldLocation.floor = entry->floor;
            fldLocation.x = entry->x;
            fldLocation.y = entry->y;
            fldLocation.dir = entry->dir;
            fldAllocMapWorkLarge();
            cmbLoadMapFiles();
            fileBnpLoadWait();
            sysFlushPendingFrames();
            fldMapViewInit(1);
            dbgDungeonViewUpdateFlagB = 1;
            sysWaitFrame(0);
        } else if (sysPadCheckTrigger(0x4000)) {
            dbgMenuActive.active = 0;
        } else if (sysPadCheckTriggerBits(0x80)) {
            dbgMenuValue--;
        } else if (sysPadCheckTriggerBits(0x20)) {
            dbgMenuValue++;
        }
        if ((s32)dbgMenuValue < 0) {
            dbgMenuValue = 44;
        } else if ((s32)dbgMenuValue >= 45) {
            dbgMenuValue = 0;
        }
        dbgDungeonText(lit_SDNGNO_08c16188, 204.0f, 116.0f, 0, &glyph);
        dbgDungeonText(lit_SSym_08c16160, 220.0f, 132.0f, 0, &glyph);
        dbgDungeonHex(text, dbgMenuValue);
        dbgDungeonText(text, 228.0f, 132.0f, 1, &glyph);
        dbgDungeonText(lit_SSym_08c16150, 252.0f, 132.0f, 0, &glyph);
        return;
    }

    btlUpdatePadKeyState();
    if (sysPadCheckTrigger(1)) {
        fldEndMapView(1);
        drawFreeScenePictures();
        dbgDungeonViewUpdateFlagB = 0;
        return;
    }
    if (sysPadCheckTrigger(0x1000)) {
        dbgDungeonViewToggle = (dbgDungeonViewToggle + 1) & 1;
    } else if (sysPadCheckTrigger(0x8000)) {
        fldChangeFloor(1);
    } else {
        fldPlayerInput(1);
        fldUpdatePlayerTurn();
        fldUpdatePlayerTile(0);
    }
    if (!dbgDungeonViewToggle) {
        fldDrawObjPrimsNop();
        return;
    }

    cmbGetPlayerCell(dbgDungeonViewWork);
    dbgDungeonText(lit_SNO_08c16194, 408.0f, 8.0f, 0, &glyph);
    dbgDungeonHex(text, dbgMenuValue);
    dbgDungeonText(text, 432.0f, 8.0f, 1, &glyph);
    dbgDungeonText(lit_SFL_08c16198, 408.0f, 16.0f, 0, &glyph);
    dbgDungeonHex(text, fldLocation.floor);
    dbgDungeonText(text, 432.0f, 16.0f, 0, &glyph);
    dbgDungeonText(lit_SX_08c1619c, 408.0f, 24.0f, 0, &glyph);
    dbgDungeonText(lit_SY_08c161a0, 408.0f, 32.0f, 0, &glyph);
    dbgDungeonText(lit_SZ_08c161a4, 408.0f, 40.0f, 0, &glyph);
    dbgDungeonNumber(cmbCellToPos(dbgDungeonViewWork[0]), 24.0f, 0, text, &glyph);
    dbgDungeonNumber(dbgDungeonViewWork[1], 32.0f, 1, text, &glyph);
    dbgDungeonNumber(-cmbCellToPos(dbgDungeonViewWork[2]), 40.0f, 0, text, &glyph);
    cmbGetPlayerScreenPos(playerScreen);
    menuDrawRect(20, 224, 120, 32, 32, 0x800000FF, 0x800000FF, 0x800000FF, 0x800000FF);
    fldDrawObjPrimsNop();
}
#else
INCLUDE_ASM(dbgDungeonViewUpdate);
#endif

#ifdef NON_MATCHING
/* Inlined font loop layout, register allocation, and literal relocations (3156 positional words differ; 3059 vs. 3180 total) */
void dbgEventBgUpdate(void)
{
    s32 state = dbgEventBgUpdateValueB;
    s32 pos;
    s16 cursor[2];
    char text[4];
    s32 rotated[4];
    s16 p0[2], p1[2], p2[2], p3[2];
    s32 movement[4];

    if (state == 0) {
        goto selectType;
    }
    if (state == 1) {
        goto selectRoom;
    }
    {
        static const s32 initialMovement[4] = {0, 0, 0, 0};
        s32 speed;
        s16 rotY;

        memcpy(movement, initialMovement, sizeof(movement));
        speed = sysPadCheckHeld(0x4000) ? 8 : 1;
        if (sysPadCheckHeld(0x80)) {
            movement[0] = -8;
        }
        movement[0] = sysPadCheckHeld(0x20) ? 8 : movement[0];
        if (sysPadCheckHeld(0x40)) {
            movement[2] = -8;
        }
        movement[2] = sysPadCheckHeld(0x10) ? 8 : movement[2];

        if (sysPadCheckTrigger(0x1)) {
            if (!dbgEventBgLoaded) {
                mapFreeAll();
            } else {
                mapFreeAllBgPack();
            }
            drawFreeScenePictures();
            dbgEventBgUpdateValueB = 1;
            return;
        }
        if (sysPadCheckTrigger(0x1000)) {
            dbgEventBgInfoToggle = (dbgEventBgInfoToggle + 1) & 1;
        } else if (sysPadCheckHeld(0x200)) {
            dbgEventBgRotateCamera();
        } else if (sysPadCheckHeld(0x100)) {
            dbgEventBgRotateCamera();
        }
        rotY = dbgCameraMode.fldCameraRotY;
        dbgRotVecY(movement, rotated, rotY);
        movement[0] *= speed;
        movement[2] *= speed;
        dbgRotVecY(movement, rotated, rotY);
        if (movement[0] || movement[2]) {
            dbgClipWork[2] += rotated[2];
            dbgClipWork[0] += rotated[0];
        }
        if (dbgEventBgInfoToggle) {
            mapAreaData_t *areas;

            dbgEventBgDrawText("NO", 408.0f, 8.0f);
            dbgEventBgDrawHex(text, dbgMenuValue, 432.0f, 8.0f);
            dbgEventBgDrawText("X>", 408.0f, 24.0f);
            dbgEventBgDrawText("Y>", 408.0f, 32.0f);
            dbgEventBgDrawText("Z>", 408.0f, 40.0f);
            dbgEventBgDrawCoord(text, dbgClipWork[0], 24.0f);
            dbgEventBgDrawCoord(text, dbgClipWork[1], 32.0f);
            dbgEventBgDrawCoord(text, dbgClipWork[2], 40.0f);
            areas = mapGetAreaData();
            if (areas != NULL) {
                s32 count = areas->count;
                mapArea_t *area = areas->entries;
                s32 i;

                if (count != 0) {
                    i = 0;
                    do {
                        GuVertexCV16 poly[4];

                        gteRtpsMapClip(area->rect[0].vx, 0.0f, area->rect[0].vz);
                        gte_stsxy(p0);
                        gteRtpsMapClip(area->rect[1].vx, 0.0f, area->rect[1].vz);
                        gte_stsxy(p1);
                        gteRtpsMapClip(area->rect[2].vx, 0.0f, area->rect[2].vz);
                        gte_stsxy(p2);
                        gteRtpsMapClip(area->rect[3].vx, 0.0f, area->rect[3].vz);
                        gte_stsxy(p3);
                        pos = ((u32)(u16)dbgClipWork[2] << 16) | (u16)dbgClipWork[0];
                        if (mapCheckInArea(area->rect, &pos)) {
                            poly[3].color = 0x800000FF;
                            poly[2].color = 0x800000FF;
                            poly[1].color = 0x800000FF;
                            poly[0].color = 0x800000FF;
                        } else {
                            poly[3].color = 0x8000FF00;
                            poly[2].color = 0x8000FF00;
                            poly[1].color = 0x8000FF00;
                            poly[0].color = 0x8000FF00;
                        }
                        poly[0].x = p0[0];
                        poly[0].y = p0[1];
                        poly[0].z = 0;
                        poly[1].x = p3[0];
                        poly[1].y = p3[1];
                        poly[1].z = 0;
                        poly[2].x = p1[0];
                        poly[2].y = p1[1];
                        poly[2].z = 0;
                        poly[3].x = p2[0];
                        poly[3].y = p2[1];
                        poly[3].z = 0;
                        drawCmdCreatePolyG4(20, poly);
                        area++;
                        i++;
                    } while (i != count);
                }
            }
            gteRtpsMapClip(dbgClipWork[0], dbgClipWork[1], dbgClipWork[2]);
            gte_stsxy(cursor);
            menuDrawRect(20, cursor[0] - 12, cursor[1] - 12, 24, 24,
                         0x800000FF, 0x800000FF, 0x800000FF, 0x800000FF);
        }
        fldDrawObjPrimsNop();
        return;
    }

selectRoom:
    {
        s32 increment = sysPadCheckHeld(0x200) ? 16 : 1;

        if (sysPadCheckTrigger(0x2000)) {
            dbgClipWork[0] = 0;
            dbgClipWork[1] = 0;
            dbgClipWork[2] = 0;
            sysFlushStart();
            if (dbgEventBgLoaded) {
                mapLoadBgPack(dbgMenuValue);
            } else {
                mapLoadRoom(dbgMenuValue);
            }
            sysFlushPendingFrames();
            mapInitDraw();
            fldCameraSetOffset(dbgClipWork);
            if (dbgMenuValue == 0x118) {
                mapGetModelRec(0x3B)->flags &= ~1;
                mapGetModelRec(0x3C)->flags &= ~1;
                mapGetModelRec(0x3D)->flags &= ~1;
                mapGetModelRec(0x3E)->flags &= ~1;
                mapGetModelRec(0x3F)->flags &= ~1;
                mapGetModelRec(0x40)->flags &= ~1;
                mapGetModelRec(0x41)->flags &= ~1;
                mapGetModelRec(0x42)->flags &= ~1;
                mapGetModelRec(0x43)->flags &= ~1;
                mapGetModelRec(0x44)->flags &= ~1;
            }
            dbgEventBgUpdateValueB = 2;
            sysWaitFrame(0);
            return;
        }
        if (sysPadCheckTrigger(0x4000)) {
            dbgEventBgUpdateValueB = 0;
        } else if (sysPadCheckTriggerBits(0x80)) {
            dbgMenuValue -= increment;
        } else if (sysPadCheckTriggerBits(0x20)) {
            dbgMenuValue += increment;
        }
        if ((s32)dbgMenuValue < 0) {
            dbgMenuValue = 0x1FF;
        } else if (dbgMenuValue >= 0x200) {
            dbgMenuValue = 0;
        }
        dbgEventBgDrawText("EBG NO   ", 204.0f, 116.0f);
        dbgEventBgDrawText("<", 220.0f, 132.0f);
        dbgEventBgDrawHex(text, dbgMenuValue, 228.0f, 132.0f);
        dbgEventBgDrawText(">", 252.0f, 132.0f);
        return;
    }

selectType:
    if (sysPadCheckTrigger(0x2000)) {
        dbgEventBgUpdateValueB = 1;
        dbgMenuValue = 0;
    } else if (sysPadCheckTrigger(0x4000)) {
        dbgMenuActive.active = 0;
    } else if (sysPadCheckTriggerBits(0x10)) {
        dbgEventBgLoaded--;
    } else if (sysPadCheckTriggerBits(0x40)) {
        dbgEventBgLoaded++;
        if ((u32)dbgEventBgLoaded >= 2) {
            dbgEventBgLoaded = 0;
        }
    }
    dbgEventBgDrawText("PSP NEW  ", 204.0f, 116.0f);
    dbgEventBgDrawText("PS  ORG  ", 204.0f, 124.0f);
    dbgEventBgDrawText(">", 196.0f, (f32)((u32)dbgEventBgLoaded * 8 + 116));
}
#else
INCLUDE_ASM(dbgEventBgUpdate);
#endif

#ifdef NON_MATCHING
/* Glyph-loop layout, register scheduling, and external float pool (677 positional words differ; 682 vs 675 words) */
void dbgMmpUpdate(void)
{
    char text[4];
    drawCmdCreateSpriteRecWork_t glyph;
    dbgMenuActive_t *menu = &dbgMenuActive;
    u32 index;

    if (sysPadCheckTrigger(0x2000)) {
        drawFadeOutBlack(16);
        drawFadeWait();
        fldLocation.dbgMmpValue = dbgMenuValue;
        sysFlushStart();
        mmpStartLoadDistrict();
        fileBnpLoadWait();
        sysFlushPendingFrames();
        fileBnpFreeAllEntries();
        mmpEnterDebug();
        return;
    }
    if (!sysPadCheckTrigger(0x4000)) {
        goto checkLeft;
    }
    menu->active = 0;
checkIndex:
    if (menu->fileIndex < 0) {
        goto wrapToLast;
    }
checkUpper:
    if (menu->fileIndex >= 6) {
        menu->fileIndex = 0;
    }
draw:
    dbgDungeonText(lit_SSELECTNO_08c161cc, 204.0f, 116.0f, 0, &glyph);
    dbgDrawValue(lit_SSym_08c16160, 220.0f, 132.0f, 0, &glyph);

    index = menu->fileIndex;
    text[0] = (index >> 8) & 15;
    if (text[0] < 10) {
        text[0] += '0';
    } else {
        text[0] += 'A' - 10;
    }
    text[1] = (index >> 4) & 15;
    if (text[1] < 10) {
        text[1] += '0';
    } else {
        text[1] += 'A' - 10;
    }
    text[2] = index & 15;
    if (text[2] < 10) {
        text[2] += '0';
    } else {
        text[2] += 'A' - 10;
    }
    text[3] = '\0';
    dbgDrawValue(text, 228.0f, 132.0f, 1, &glyph);
    dbgDungeonText(lit_SSym_08c16150, 252.0f, 132.0f, 0, &glyph);
    return;

checkLeft:
    if (sysPadCheckTriggerBits(0x80)) {
        if (--menu->fileIndex >= 0) {
            goto checkUpper;
        }
wrapToLast:
        menu->fileIndex = 5;
        goto draw;
    }
    if (sysPadCheckTriggerBits(0x20)) {
        menu->fileIndex++;
    }
    goto checkIndex;
}
#else
INCLUDE_ASM(dbgMmpUpdate);
#endif

static inline __attribute__((always_inline)) void dbgMenuDrawDungeonNumber(void)
{
    drawCmdCreateSpriteRecWork_t glyph;
    char text[4];

    if (dbgMenuActive.fileIndex < 0) {
        dbgMenuActive.fileIndex = 44;
    } else if (dbgMenuActive.fileIndex >= 45) {
        dbgMenuActive.fileIndex = 0;
    }
    dbgDungeonText(lit_SDNGNO_08c16188, 204.0f, 116.0f, 0, &glyph);
    dbgDungeonText(lit_SSym_08c16160, 220.0f, 132.0f, 0, &glyph);
    dbgEventBgDrawHex(text, dbgMenuActive.fileIndex, 228.0f, 132.0f);
    dbgDungeonText(lit_SSym_08c16150, 252.0f, 132.0f, 0, &glyph);
}

#ifdef NON_MATCHING
/* Two external jump tables, literal relocations, and glyph loop layout/stack allocation (1993 positional words differ; 2035 vs. 2072 total) */
void dbgMenuUpdate(void)
{
    if (dbgMenuActive.active != 0) {
        switch (dbgMenuActive.active) {
        case 2:
            if (!movTestMenuUpdate()) {
                drawFadeInBlack(16);
                drawFadeWait();
            }
            break;
        case 4:
            dbgMenuUpdateLoad();
            break;
        case 5:
            if (!dbgTimUpdate()) {
                dbgMenuActive.active = 0;
            }
            break;
        case 6:
            if (sysPadCheckTrigger(0x2000)) {
                dbgDungeonEntry_t *entry;
                s32 index;
                u32 flags22, flags24, flags26, flags10, flags25;
                u32 flags0E, flags11, flags09, flags28, flags23;
                u32 flags1F, flags0F, flags1E, flags27;

                memset(&fldLocation, 0, sizeof(fldLocation));
                sysGameResetState(0);
                index = dbgMenuActive.fileIndex;
                entry = &dbgDungeonTable[index];
                flags22 = sysGameWork.flags[0x22];
                flags24 = sysGameWork.flags[0x24];
                flags26 = sysGameWork.flags[0x26];
                flags10 = sysGameWork.flags[0x10];
                flags25 = sysGameWork.flags[0x25];
                flags0E = sysGameWork.flags[0x0E];
                flags11 = sysGameWork.flags[0x11];
                flags09 = sysGameWork.flags[0x09];
                flags28 = sysGameWork.flags[0x28];
                flags23 = sysGameWork.flags[0x23];
                flags1F = sysGameWork.flags[0x1F];
                flags0F = sysGameWork.flags[0x0F];
                flags1E = sysGameWork.flags[0x1E];
                flags27 = sysGameWork.flags[0x27];
                sysGameWork.flags[0x27] = flags27 | 0xFF;
                sysGameWork.flags[0x0E] = flags0E | 0x10;
                sysGameWork.flags[0x11] = flags11 | 0x20;
                sysGameWork.flags[0x09] = flags09 | 4;
                sysGameWork.flags[0x28] = flags28 | 2;
                sysGameWork.flags[0x22] = flags22 | 0xFFC00000 | 0x2E0;
                sysGameWork.flags[0x23] = flags23 | 3;
                sysGameWork.flags[0x24] = flags24 | 0xDCE60110 | 0x20000000;
                sysGameWork.flags[0x10] = flags10 | 0xF | 0x0E000000;
                sysGameWork.flags[0x26] = flags26 | 0x0F000000 | 0x80000000;
                fldLocation.floor = entry->floor;
                sysGameWork.flags[0x1F] = flags1F | 0x28000;
                sysGameWork.flags[0x0F] = flags0F | 0x80000000;
                sysGameWork.flags[0x1E] = flags1E | 0x80;
                sysGameWork.flags[0x25] = flags25 | 0x81;
                fldLocation.map = index;
                fldLocation.x = entry->x;
                fldLocation.dir = entry->dir;
                fldLocation.y = entry->y;
                fldAllocMapWorkLarge();
                cmbLoadMapFiles();
                fileBnpLoadWait();
                dbgMenuUpdateProc();
                return;
            }
            if (sysPadCheckTrigger(0x4000)) {
                dbgMenuActive.active = 0;
            } else if (sysPadCheckTriggerBits(0x80)) {
                dbgMenuActive.fileIndex--;
            } else if (sysPadCheckTriggerBits(0x20)) {
                dbgMenuActive.fileIndex++;
            }
            dbgMenuDrawDungeonNumber();
            break;
        case 8:
            if (!dbgEventSelect()) {
                dbgMenuActive.active = 0;
            }
            break;
        case 9:
            dbgMmpUpdate();
            break;
        case 11:
            adhocDrawNoPeerText();
            break;
        case 12:
            dbgEventBgUpdate();
            break;
        case 13:
            dbgDungeonViewUpdate();
            break;
        case 14:
            dbgStoreTestUpdate();
            break;
        case 15:
            dbgTransTestUpdate();
            break;
        case 16:
            dbgCharViewUpdate();
            break;
        case 17:
            dbgBgmVoiceUpdate();
            break;
        case 18:
            if (dbgDungeonViewUpdateFlagB) {
                if (!fldDebugPosSelect()) {
                    fldLeaveMap(1);
                    drawFadeInBlack(16);
                    drawFadeWait();
                    drawFreeScenePictures();
                    dbgDungeonViewUpdateFlagB = 0;
                }
                return;
            }
            if (sysPadCheckTrigger(0x2000)) {
                dbgDungeonEntry_t *entry = &dbgDungeonTable[dbgMenuActive.fileIndex];

                fldEnterMap(dbgMenuActive.fileIndex, entry->floor, entry->x, entry->y, entry->dir, 1);
                fldSetNpcPlaceModeSet(0, NULL, NULL);
                fldStartAutoMapDraw(1);
                dbgDungeonViewUpdateFlagB = 1;
            } else if (sysPadCheckTrigger(0x4000)) {
                dbgMenuActive.active = 0;
            } else if (sysPadCheckTriggerBits(0x80)) {
                dbgMenuActive.fileIndex--;
            } else if (sysPadCheckTriggerBits(0x20)) {
                dbgMenuActive.fileIndex++;
            }
            dbgMenuDrawDungeonNumber();
            break;
        case 19:
            dbgEditorUpdate();
            break;
        }
        return;
    }

    if (sysPadCheckTrigger(0x2000)) {
        switch (dbgMenuActive.selection + 1) {
        case 1:
            sysTaskSetMain(sysGameMainLoop);
            return;
        case 2:
            movTestInit();
            dbgMenuActive.active = dbgMenuActive.selection + 1;
            break;
        case 5:
            dbgTimInit();
            dbgMenuActive.active = dbgMenuActive.selection + 1;
            break;
        case 6:
            fldLocation.sysModePrev = -1;
            dbgMenuActive.active = dbgMenuActive.selection + 1;
            dbgMenuActive.fileIndex = 0;
            break;
        case 7:
            dbgBattleInit();
            return;
        case 8:
            dbgEventSelectInit();
            dbgMenuActive.active = dbgMenuActive.selection + 1;
            return;
        case 9:
            fldLocation.sysModePrev = 3;
            dbgMenuActive.active = dbgMenuActive.selection + 1;
            dbgMenuActive.fileIndex = 0;
            break;
        case 11:
            dbgAdhocTestInit();
            dbgMenuActive.active = dbgMenuActive.selection + 1;
            break;
        case 12:
            dbgEventBgInfoToggle = 1;
            dbgEventBgLoaded = 0;
            dbgEventBgUpdateValueB = 0;
            dbgClipWork[2] = 0;
            dbgMenuActive.active = dbgMenuActive.selection + 1;
            dbgMenuActive.fileIndex = 0;
            dbgClipWork[0] = 0;
            dbgClipWork[1] = 0;
            break;
        case 13:
            dbgDungeonViewToggle = 1;
            dbgDungeonViewUpdateFlagB = 0;
            dbgMenuActive.active = dbgMenuActive.selection + 1;
            dbgMenuActive.fileIndex = 0;
            break;
        case 14:
            dbgStoreTestInit();
            dbgMenuActive.active = dbgMenuActive.selection + 1;
            break;
        case 15:
            dbgTransTestInit();
            dbgMenuActive.active = dbgMenuActive.selection + 1;
            break;
        case 16: {
            s32 i;

            dbgMenuActive.fileIndex = 0;
            dbgMenuState = 0;
            dbgCharViewFlag = 0;
            sprPool = (sprPool_t *)sysMemZalloc(sizeof(*sprPool) + 31 * sizeof(sprObj_t));
            for (i = 0; i < 32; i++) {
                dbgCharViewBufs_1[i] = (s16 *)sysMemZalloc(0x4000);
                dbgCharViewBufs_0[i] = sysMemZalloc(0x4000);
                dbgCharViewClutTable[i] = 0;
            }
            sprPoolInit(sprPool, 32, &D_08CE35C8, 0x800);
            sprObjSetAnimPreNopCalc(1);
            dbgMenuActive.active = dbgMenuActive.selection + 1;
            break;
        }
        case 17:
            D_08CE35C4 = 0;
            D_08CE35C0 = 0;
            dbgMenuActive.active = dbgMenuActive.selection + 1;
            dbgMenuActive.fileIndex = 0;
            break;
        case 18:
            dbgDungeonViewToggle = 1;
            dbgDungeonViewUpdateFlagB = 0;
            dbgMenuActive.fileIndex = 39;
            dbgMenuActive.active = dbgMenuActive.selection + 1;
            break;
        case 19:
            dbgMenuActive.fileIndex = 0;
            dbgMenuActive.active = dbgMenuActive.selection + 1;
            dbgMenuActive.animIndex = 0;
            dbgMenuActive.spriteIndex = 0;
            break;
        }
    } else if (dbgCheckPadTrigger(0x10)) {
        sndPlaySe(0, 2);
        dbgMenuActive.selection--;
        if (dbgMenuActive.selection < 0) {
            dbgMenuActive.selection = 19;
        }
    } else if (dbgCheckPadTrigger(0x40)) {
        sndPlaySe(0, 2);
        dbgMenuActive.selection++;
        if (dbgMenuActive.selection >= 20) {
            dbgMenuActive.selection = 0;
        }
    } else if (dbgCheckPadTrigger(0x80) || dbgCheckPadTrigger(0x20)) {
        if (dbgMenuActive.selection == 0) {
            sndPlaySe(0, 2);
            dbgMenuShowFlag ^= 1;
        }
    } else if (sysPadCheckTrigger(8)) {
        dbgMenuFlag = (dbgMenuFlag + 1) & 1;
    }

    if (dbgMenuActive.active != 0) {
        return;
    }
    drawSetCmdFlag(0);
    dbgDrawStr("MODE SELECT", 16.0f, 80.0f);
    dbgDrawStr("GAME START      ", 16.0f, 96.0f);
    dbgDrawStr("MOVIE TEST      ", 16.0f, 104.0f);
    dbgDrawStr("SOUND NO DISP   ", 16.0f, 112.0f);
    dbgDrawStr("________        ", 16.0f, 120.0f);
    dbgDrawStr("TIM TEST        ", 16.0f, 128.0f);
    dbgDrawStr("DNG TEST        ", 16.0f, 136.0f);
    dbgDrawStr("BATTLE          ", 16.0f, 144.0f);
    dbgDrawStr("EVENT           ", 16.0f, 152.0f);
    dbgDrawStr("MMP TEST        ", 16.0f, 160.0f);
    dbgDrawStr("________        ", 16.0f, 168.0f);
    dbgDrawStr("ADHOC TEST      ", 16.0f, 176.0f);
    dbgDrawStr("EVENT BG VIEW   ", 16.0f, 184.0f);
    dbgDrawStr("DUNGEON VIEW    ", 16.0f, 192.0f);
    dbgDrawStr("PS STORE        ", 16.0f, 200.0f);
    dbgDrawStr("TRANS TEST      ", 16.0f, 208.0f);
    dbgDrawStr("CHAR VIEW       ", 16.0f, 216.0f);
    dbgDrawStr("BGM_VOICE PLAY  ", 16.0f, 224.0f);
    dbgDrawStr("AMAP VIEW       ", 16.0f, 232.0f);
    dbgDrawStr("EDITOR          ", 16.0f, 240.0f);
    dbgDrawStr("MC TEST         ", 16.0f, 248.0f);
    dbgDrawStr(">", 4.0f, 96.0f + dbgMenuActive.selection * 8.0f);
    if (dbgMenuShowFlag) {
        dbgDrawStr("LOG ON", 120.0f, 96.0f);
    } else {
        dbgDrawStr("LOG OFF", 120.0f, 96.0f);
    }
    if (dbgMenuFlag) {
        char text[4];

        dbgEventBgDrawHex(text, dbgMenuSpriteIndex, 160.0f, 8.0f);
        drawCmdCreateSprite(dbgMenuSpriteIndex + 13, 0x100, -1, 0.0f, 0.0f,
                            256.0f, 256.0f, 192.0f, 8.0f);
        if (sysPadCheckTrigger(0x80)) {
            dbgMenuSpriteIndex--;
            if (dbgMenuSpriteIndex < 0) {
                dbgMenuSpriteIndex = 31;
            }
        } else if (sysPadCheckTrigger(0x20)) {
            dbgMenuSpriteIndex++;
            if (dbgMenuSpriteIndex >= 32) {
                dbgMenuSpriteIndex = 0;
            }
        }
    }
}
#else
INCLUDE_ASM(dbgMenuUpdate);
#endif

INCLUDE_ASM(dbgBattleMenuDraw);
INCLUDE_ASM(dbgTimLoadFileDraw);
INCLUDE_ASM(dbgTimLoadFileDrawB);
INCLUDE_ASM(dbgTimLoadFile);
INCLUDE_ASM(dbgTimUpdate);
INCLUDE_ASM(dbgTimDrawSpriteDraw);
INCLUDE_ASM(dbgTimDrawSprite);
INCLUDE_ASM(dbgTimDrawSpriteDrawB);
INCLUDE_ASM(dbgTimInit);
INCLUDE_ASM(dbgTimDraw);
INCLUDE_ASM(sndStopStreamDraw);
INCLUDE_ASM(sndStopStreamProc);
INCLUDE_ASM(sndStopStreamCalc);

void sndStopStream(s32 ch)
{
    sndStreamStop(ch);
}

void sndStopStreamFade(s32 ch)
{
    sndStreamStopFade(ch);
}

s32 btlStreamCheckActive(s32 ch)
{
    return sndStreamCheckActive(ch);
}
