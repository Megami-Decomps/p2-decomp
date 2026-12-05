#include "common.h"
#include "battle/btlAct.h"
#include "battle/btlActEffect.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "debug/dbgHit.h"
#include "debug/dbgMenu.h"
#include "debug/dbgStoreTest.h"
#include "debug/dbgTransTest.h"
#include "debug/movTest.h"
#include "dungeon/cmbMap.h"
#include "effect/efcBufu.h"
#include "effect/efcEclipseMirror.h"
#include "effect/efcGry.h"
#include "effect/efcHolyArk.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSummonGuards.h"
#include "event/evtScript.h"
#include "field/fldAutoMap.h"
#include "field/fldBg.h"
#include "field/fldCamera.h"
#include "field/fldGroup.h"
#include "field/fldMain.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "gte/gteMatrix.h"
#include "lib/libc/libc.h"
#include "lib/sceGiq/sceGiq.h"
#include "menu/menuCommon.h"
#include "menu/mmpAnalyzeMember.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "status/stsStatus.h"
#include "store/storeNet.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"

INCLUDE_DATA_CST4();
static inline s32 btlCmdMenuUpdateFormationSlide(btlOrderMenuSlide_t *slide, btlOrderMenuCurMove_t *move)
{
    s32 state = slide->state;
    s32 x, y, toX, toY, step;
    s32 done;

    if (state == 1) {
        slide->stepY = (slide->toY - slide->y) / 5;
        slide->stepX = (slide->toX - move->xFixed) / 5;
        slide->state = 2;
        return 1;
    }
    if (state != 2) {
        return 0;
    }
    if (slide->wait != 0) {
        slide->wait--;
        return 1;
    }
    toX = slide->toX;
    x = move->xFixed;
    done = 1;
    if ((x >> 16) != (toX >> 16)) {
        step = slide->stepX;
        x += step;
        move->xFixed = x;
        done = 0;
        if (step > 0) {
            if (x > toX) {
                goto clampX;
            }
        } else if (step != 0) {
            if (x < toX) {
clampX:
                done = 1;
                slide->x = toX;
            }
        }
    }
    toY = slide->toY;
    y = slide->y;
    if ((y >> 16) == (toY >> 16)) {
        done++;
    } else {
        step = slide->stepY;
        y += step;
        slide->y = y;
        if (step > 0) {
            if (y > toY) {
                goto clampY;
            }
        } else if (step != 0) {
            if (y < toY) {
clampY:
                done++;
                slide->y = toY;
            }
        }
    }
    if (done == 2) {
        slide->x = toX;
        slide->y = toY;
        slide->state = 0;
    }
    return 1;
}

static inline u8 *dbgTimIndexSprite(dbgTimSprite_t *sprite, dbgTimSprite_t **out)
{
    u32 frame = 0;
    s32 frames = sprite->anim;
    u8 *cursor = sprite->frames;
    *out = sprite;
    if (frames != 0) {
        do {
            dbgTimDrawWork_t *entry = (dbgTimDrawWork_t *)cursor;
            cursor = (entry->flags & 0xF000) == 0
                ? cursor + __builtin_offsetof(dbgTimDrawWork_t, pad_c)
                : cursor + __builtin_offsetof(dbgTimDrawWork_t, width);
            cursor += sizeof(*entry) - __builtin_offsetof(dbgTimDrawWork_t, width);
        } while ((s32)++frame != frames);
    }
    return cursor;
}

static inline __attribute__((always_inline)) void dbgMmpDrawText(
    const char *text, f32 x, f32 y, s32 rightArrow, drawCmdCreateSpriteRecWork_t *glyph)
{
    f32 u = 0.0f;
    f32 v = 0.0f;
    s8 c;

    if (rightArrow) {
        /* The fixed right-arrow label starts on this atlas tile. */
        u = 104.0f;
        v = 88.0f;
        goto drawGlyph;
    }
    while ((c = *text) != '\0') {
        s32 index;
        f32 nextU = u;
        f32 nextV = v;

        if (c == ' ') {
            nextU = 0.0f;
            nextV = 0.0f;
        } else if (c == '>') {
            nextU = 104.0f;
            nextV = 88.0f;
        } else if (c == '<') {
            nextU = 120.0f;
            nextV = 88.0f;
        } else if (c == '_') {
            nextU = 8.0f;
            nextV = 88.0f;
        } else if (c == '-') {
            nextU = 104.0f;
            nextV = 80.0f;
        } else if (c == '.') {
            nextU = 0.0f;
            nextV = 88.0f;
        } else if ((u8)(index = c - '0') < 10) {
            nextU = index * 8 + 8;
            nextV = 0.0f;
        } else if ((u8)(index = c - 'a') < 11) {
            nextU = index * 8 + 40;
            nextV = 16.0f;
        } else if ((u8)(index = c - 'l') < 15) {
            nextU = index * 8;
            nextV = 24.0f;
        } else if ((u8)(index = c - 'A') < 5) {
            nextU = index * 8 + 88;
            nextV = 0.0f;
        } else if ((u8)(index = c - 'F') < 16) {
            nextU = index * 8;
            nextV = 8.0f;
        } else if ((u8)(index = c - 'V') < 5) {
            nextU = index * 8;
            nextV = 16.0f;
        }
        u = nextU;
        v = nextV;
drawGlyph:
        glyph->picture = 5;
        glyph->clut = 1;
        glyph->u = u;
        glyph->v = v;
        glyph->w = 8.0f;
        glyph->h = 8.0f;
        drawCmdCreateSpriteRec(glyph, -1, x, y);
        text++;
        x += 8.0f;
    }
}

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

/* Share the atlas loop while keeping the pen locals in each label run. */
#define DBG_EVENT_BG_DRAW_TEXT_LOOP(text, x, y, uvU, uvV, glyph,             \
                                    tileSize, upperRowV) do {                \
    s8 c;                                                                    \
                                                                             \
    while ((c = *(text)) != '\0') {                                          \
        s32 index;                                                           \
                                                                             \
        if (c == ' ') {                                                      \
            (uvU) = 0.0f;                                                    \
            (uvV) = 0.0f;                                                    \
        } else if (c == '>') {                                               \
            (uvU) = 104.0f;                                                  \
            (uvV) = 88.0f;                                                   \
        } else if (c == '<') {                                               \
            (uvU) = 120.0f;                                                  \
            (uvV) = 88.0f;                                                   \
        } else if (c == '_') {                                               \
            (uvU) = 8.0f;                                                    \
            (uvV) = 88.0f;                                                   \
        } else if (c == '-') {                                               \
            (uvU) = 104.0f;                                                  \
            (uvV) = 80.0f;                                                   \
        } else if (c == '.') {                                               \
            (uvU) = 0.0f;                                                    \
            (uvV) = 88.0f;                                                   \
        } else if ((u8)(index = c - '0') < 10) {                             \
            (uvU) = index * 8 + 8;                                           \
            (uvV) = 0.0f;                                                    \
        } else if ((u8)(index = c - 'a') < 11) {                             \
            (uvU) = index * 8 + 40;                                          \
            (uvV) = 16.0f;                                                   \
        } else if ((u8)(index = c - 'l') < 15) {                             \
            (uvU) = index * 8;                                               \
            (uvV) = 24.0f;                                                   \
        } else if ((u8)(index = c - 'A') < 5) {                              \
            (uvU) = index * 8 + 88;                                          \
            (uvV) = 0.0f;                                                    \
        } else if ((u8)(index = c - 'F') < 16) {                             \
            (uvU) = index * 8;                                               \
            (uvV) = (upperRowV);                                             \
        } else if ((u8)(index = c - 'V') < 5) {                              \
            (uvU) = index * 8;                                               \
            (uvV) = 16.0f;                                                   \
        }                                                                    \
        (glyph)->picture = 5;                                                \
        (glyph)->clut = 1;                                                   \
        (glyph)->u = (uvU);                                                  \
        (glyph)->v = (uvV);                                                  \
        (glyph)->w = (tileSize);                                             \
        (glyph)->h = (tileSize);                                             \
        drawCmdCreateSpriteRec((glyph), 0xFFFFFFFF, (x), (y));               \
        (text)++;                                                            \
        (x) += (tileSize);                                                   \
    }                                                                        \
} while (0)

/* The debug font uses a single 8x8 tile for each character. */
static inline __attribute__((always_inline)) void dbgEventBgDrawTextTo(const char *text, f32 x, f32 y,
                                                                       drawCmdCreateSpriteRecWork_t *glyph)
{
    f32 tileSize = 8.0f;
    f32 upperRowV = 8.0f;
    f32 u = 0.0f;
    f32 v = 0.0f;

    DBG_EVENT_BG_DRAW_TEXT_LOOP(text, x, y, u, v, glyph, tileSize, upperRowV);
}

static inline __attribute__((always_inline)) void dbgEventBgDrawModeLabels(drawCmdCreateSpriteRecWork_t *glyph)
{
    f32 tileSize = 8.0f;
    f32 upperRowV = 8.0f;

    {
        const char *text = "PSP NEW  ";
        f32 u = 0.0f;
        f32 x = 204.0f;
        f32 v = 0.0f;
        f32 y = 116.0f;

        DBG_EVENT_BG_DRAW_TEXT_LOOP(text, x, y, u, v, glyph, tileSize, upperRowV);
    }
    {
        const char *text = "PS  ORG  ";
        f32 x = 204.0f;
        f32 v = 0.0f;
        f32 u = 0.0f;
        f32 y = 124.0f;

        DBG_EVENT_BG_DRAW_TEXT_LOOP(text, x, y, u, v, glyph, tileSize, upperRowV);
    }
}

#undef DBG_EVENT_BG_DRAW_TEXT_LOOP

static inline __attribute__((always_inline)) void dbgEventBgDrawText(const char *text, f32 x, f32 y)
{
    drawCmdCreateSpriteRecWork_t glyph;

    dbgEventBgDrawTextTo(text, x, y, &glyph);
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

INCLUDE_DATA(D_08CE17A0);
INCLUDE_DATA(D_08CE347C);
INCLUDE_DATA(fontDrawStrCharsUnread);
INCLUDE_DATA(D_08CE3484);
INCLUDE_DATA(btlCmdHeaderMode);
INCLUDE_DATA(btlCmdVoiceId);
INCLUDE_DATA(btlCmdVoiceBank);
INCLUDE_DATA(btlMesFadeCount);
INCLUDE_DATA(btlMesFadeState);
INCLUDE_DATA(btlEffectSkipOn);
INCLUDE_DATA(btlWaitIconWork);
INCLUDE_DATA(btlWaitIconShow);
INCLUDE_DATA(btlTargetInfoRects);

INCLUDE_ASM(btlCmdMenuTopSlideUpdate);
INCLUDE_ASM(btlCmdMenuTopSlideUpdateProc);
INCLUDE_ASM(btlFusionCondSlideUpdateProc);
INCLUDE_ASM(btlFusionCondSlideUpdate);
INCLUDE_ASM(btlCmdMenuFusionSlideUpdate);
INCLUDE_ASM(btlCmdMenuFusionWaitOpen);
INCLUDE_ASM(btlCmdMenuOrderWaitOpen);

#ifdef NON_MATCHING
/* Slide setup division scheduling and coordinate register allocation (51 aligned diffs) */
void btlCmdMenuFormationWaitOpen(menuWin_t *win)
{
    s32 opening = menuWinUpdateOpenUpdate(win, 5);
    btlOrderMenuCurMove_t *move = btlOrderMenuCurMove;
    s32 busy = btlCmdMenuUpdateFormationSlide(&move->slide, move);

    busy |= opening;
    busy |= menuUpdateBarMoves();
    if (busy == 0) {
        menuWinSetUpdate(win->index, btlCmdMenuFormationUpdate);
    }
}
#else
INCLUDE_ASM(btlCmdMenuFormationWaitOpen);
#endif

INCLUDE_ASM(comCmdDIALOGUEProc);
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

void dbgDrawStr(const char *text, f32 x, f32 y)
{
    dbgEventBgDrawText(text, x, y);
}

INCLUDE_DATA(dbgDungeonTable);

INCLUDE_ASM(dbgGetDungeonEntry);
INCLUDE_ASM(dbgCharViewLoadEntry);
INCLUDE_ASM(dbgMenuUpdateLoad);
INCLUDE_ASM(dbgEditorUpdateDraw);
INCLUDE_ASM(dbgEditorUpdate);
INCLUDE_ASM(dbgLoadMenuPicture);
INCLUDE_ASM(dbgMenuInit);
INCLUDE_ASM(drawLoadPictureFileRetry);

INCLUDE_DATA(dbgVoiceNameTable);
INCLUDE_DATA(lit_F204_08c116c0);
INCLUDE_DATA(lit_F88_08c116c4);
INCLUDE_DATA(lit_F104_08c116c8);
INCLUDE_DATA(lit_F120_08c116cc);
INCLUDE_DATA(lit_F8_08c116d0);
INCLUDE_DATA(lit_F80_08c116d4);
INCLUDE_DATA(lit_F16_08c116d8);
INCLUDE_DATA(lit_F24_08c116dc);
INCLUDE_DATA(lit_F116_08c116e0);
INCLUDE_DATA(lit_F124_08c116e4);
INCLUDE_DATA(lit_F132_08c116e8);
INCLUDE_DATA(lit_F196_08c116ec);
INCLUDE_DATA(lit_F220_08c116f0);
INCLUDE_DATA(lit_F252_08c116f4);
INCLUDE_DATA(lit_F228_08c116f8);
INCLUDE_DATA(lit_F140_08c116fc);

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

INCLUDE_DATA(sprPool);
INCLUDE_DATA(D_08CE35BC);
INCLUDE_DATA(D_08CE35C0);
INCLUDE_DATA(D_08CE35C4);
INCLUDE_DATA(D_08CE35C8);
INCLUDE_DATA(D_08CE35E8);
INCLUDE_DATA(dbgCharViewSizeTable);
INCLUDE_DATA(dbgCharViewBufs_0);
INCLUDE_DATA(dbgCharViewBufs_1);
INCLUDE_DATA(dbgCharViewUpdateBufB);
INCLUDE_DATA(dbgCharViewClutTable);
INCLUDE_DATA(dbgCharViewCount);
INCLUDE_DATA(dbgCharViewState);
INCLUDE_DATA(dbgMenuState);
INCLUDE_DATA(dbgCharViewFlag);
INCLUDE_DATA(lit_F204_08c11700);
INCLUDE_DATA(lit_F88_08c11704);
INCLUDE_DATA(lit_F104_08c11708);
INCLUDE_DATA(lit_F120_08c1170c);
INCLUDE_DATA(lit_F8_08c11710);
INCLUDE_DATA(lit_F80_08c11714);
INCLUDE_DATA(lit_F16_08c11718);
INCLUDE_DATA(lit_F24_08c1171c);
INCLUDE_DATA(lit_F116_08c11720);
INCLUDE_DATA(lit_F124_08c11724);
INCLUDE_DATA(lit_F132_08c11728);
INCLUDE_DATA(lit_F196_08c1172c);
INCLUDE_DATA(lit_F220_08c11730);
INCLUDE_DATA(lit_F252_08c11734);
INCLUDE_DATA(lit_F228_08c11738);
INCLUDE_DATA(lit_F164_08c1173c);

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

INCLUDE_DATA(lit_F204_08c11740);
INCLUDE_DATA(lit_F88_08c11744);
INCLUDE_DATA(lit_F104_08c11748);
INCLUDE_DATA(lit_F120_08c1174c);
INCLUDE_DATA(lit_F8_08c11750);
INCLUDE_DATA(lit_F80_08c11754);
INCLUDE_DATA(lit_F16_08c11758);
INCLUDE_DATA(lit_F24_08c1175c);
INCLUDE_DATA(lit_F116_08c11760);
INCLUDE_DATA(lit_F220_08c11764);
INCLUDE_DATA(lit_F132_08c11768);
INCLUDE_DATA(lit_F252_08c1176c);
INCLUDE_DATA(lit_F228_08c11770);
INCLUDE_DATA(lit_F408_08c11774);
INCLUDE_DATA(lit_F432_08c11778);
INCLUDE_DATA(lit_F32_08c1177c);
INCLUDE_DATA(lit_F40_08c11780);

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

INCLUDE_DATA(lit_InitEventBgUpdate_08bed764);
INCLUDE_DATA(dbgClipWork);
INCLUDE_DATA(dbgEventBgLoaded);
INCLUDE_DATA(dbgEventBgInfoToggle);
INCLUDE_DATA(dbgEventBgUpdateValueB);
INCLUDE_DATA(dbgDungeonViewWork);
INCLUDE_DATA(dbgDungeonViewToggle);
INCLUDE_DATA(dbgDungeonViewUpdateFlagB);
INCLUDE_DATA(dbgMenuShowFlag);
INCLUDE_DATA(dbgMenuSpriteIndex);
INCLUDE_DATA(dbgMenuFlag);
INCLUDE_DATA(dbgMenuInitUnread);
INCLUDE_DATA(lit_F204_08c11784);
INCLUDE_DATA(lit_F88_08c11788);
INCLUDE_DATA(lit_F104_08c1178c);
INCLUDE_DATA(lit_F120_08c11790);
INCLUDE_DATA(lit_F8_08c11794);
INCLUDE_DATA(lit_F80_08c11798);
INCLUDE_DATA(lit_F16_08c1179c);
INCLUDE_DATA(lit_F24_08c117a0);
INCLUDE_DATA(lit_F116_08c117a4);
INCLUDE_DATA(lit_F124_08c117a8);
INCLUDE_DATA(lit_F196_08c117ac);
INCLUDE_DATA(lit_F220_08c117b0);
INCLUDE_DATA(lit_F132_08c117b4);
INCLUDE_DATA(lit_F252_08c117b8);
INCLUDE_DATA(lit_F228_08c117bc);
INCLUDE_DATA(lit_F408_08c117c0);
INCLUDE_DATA(lit_F432_08c117c4);
INCLUDE_DATA(lit_F32_08c117c8);
INCLUDE_DATA(lit_F40_08c117cc);

#ifdef NON_MATCHING
/* 3149 real positional diffs: missing f27 save, render layout and movement scratch slots */
void dbgEventBgUpdate(void)
{
    s32 state = dbgEventBgUpdateValueB;
    s32 pos;
    s16 cursor[2];
    char text[4];
    s16 p0[2], p1[2], p2[2], p3[2];

    if (state == 0) {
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
        {
            drawCmdCreateSpriteRecWork_t glyph;

            dbgEventBgDrawModeLabels(&glyph);
            dbgEventBgDrawTextTo(">", 196.0f, (f32)((u32)dbgEventBgLoaded * 8 + 116), &glyph);
        }
    } else if (state == 1) {
        s32 increment = sysPadCheckHeld(0x200) ? 16 : 1;

        if (sysPadCheckTrigger(0x2000)) {
            dbgClipWork[0] = 0;
            dbgClipWork[1] = 0;
            dbgClipWork[2] = 0;
            sysFlushStart();
            if (dbgEventBgLoaded == 0) {
                mapLoadRoom(dbgMenuActive.fileIndex);
            } else {
                mapLoadBgPack(dbgMenuActive.fileIndex);
            }
            sysFlushPendingFrames();
            mapInitDraw();
            fldCameraSetOffset(dbgClipWork);
            if (dbgMenuActive.fileIndex == 0x118) {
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
            dbgMenuActive.fileIndex -= increment;
        } else if (sysPadCheckTriggerBits(0x20)) {
            dbgMenuActive.fileIndex += increment;
        }
        if (dbgMenuActive.fileIndex < 0) {
            dbgMenuActive.fileIndex = 0x1FF;
        } else if (dbgMenuActive.fileIndex >= 0x200) {
            dbgMenuActive.fileIndex = 0;
        }
        {
            drawCmdCreateSpriteRecWork_t glyph;

            dbgEventBgDrawTextTo("EBG NO   ", 204.0f, 116.0f, &glyph);
            dbgEventBgDrawTextTo("<", 220.0f, 132.0f, &glyph);
        }
        dbgEventBgDrawHex(text, dbgMenuActive.fileIndex, 228.0f, 132.0f);
        dbgEventBgDrawText(">", 252.0f, 132.0f);
    } else {
        s32 movement[4] = {0, 0, 0, 0};
        s32 rotated[4];
        s32 speed;
        s16 rotY;
        s32 held;
        s32 delta;

        speed = sysPadCheckHeld(0x4000) ? 8 : 1;
        if (sysPadCheckHeld(0x80)) {
            movement[0] = -8;
        }
        held = sysPadCheckHeld(0x20);
        delta = movement[0];
        if (held) {
            delta = 8;
        }
        movement[0] = delta;
        if (sysPadCheckHeld(0x40)) {
            movement[2] = -8;
        }
        held = sysPadCheckHeld(0x10);
        delta = movement[2];
        if (held) {
            delta = 8;
        }
        movement[2] = delta;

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
        movement[0] *= (u32)speed;
        movement[2] *= speed;
        dbgRotVecY(movement, rotated, rotY);
        if (movement[0] || movement[2]) {
            u16 x = dbgClipWork[0];
            u16 z = dbgClipWork[2];

            x += rotated[0];
            z += rotated[2];
            dbgClipWork[2] = z;
            dbgClipWork[0] = x;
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
    }
}
#else
INCLUDE_ASM(dbgEventBgUpdate);
#endif

INCLUDE_DATA(lit_F204_08c117d0);
INCLUDE_DATA(lit_F88_08c117d4);
INCLUDE_DATA(lit_F104_08c117d8);
INCLUDE_DATA(lit_F120_08c117dc);
INCLUDE_DATA(lit_F8_08c117e0);
INCLUDE_DATA(lit_F80_08c117e4);
INCLUDE_DATA(lit_F16_08c117e8);
INCLUDE_DATA(lit_F24_08c117ec);
INCLUDE_DATA(lit_F116_08c117f0);
INCLUDE_DATA(lit_F220_08c117f4);
INCLUDE_DATA(lit_F132_08c117f8);
INCLUDE_DATA(lit_F252_08c117fc);
INCLUDE_DATA(lit_F228_08c11800);

#ifdef NON_MATCHING
/* 572 real positional diffs: glyph register allocation and cold block order */
void dbgMmpUpdate(void)
{
    char text[4];
    drawCmdCreateSpriteRecWork_t glyph;
    dbgMenuActive_t *menu = &dbgMenuActive;
    u32 index;
    s32 digit;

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
    if (sysPadCheckTrigger(0x4000)) {
        menu->active = 0;
    } else if (sysPadCheckTriggerBits(0x80)) {
        menu->fileIndex--;
    } else if (sysPadCheckTriggerBits(0x20)) {
        menu->fileIndex++;
    }
    if (menu->fileIndex < 0) {
        menu->fileIndex = 5;
    } else if (menu->fileIndex >= 6) {
        menu->fileIndex = 0;
    }

    dbgMmpDrawText("SELECT NO", 204.0f, 116.0f, 0, &glyph);
    dbgMmpDrawText("<", 220.0f, 132.0f, 0, &glyph);

    index = menu->fileIndex;
    digit = (index >> 8) & 15;
    text[0] = digit;
    if (digit < 10) {
        text[0] = digit + '0';
    } else {
        text[0] = digit + 'A' - 10;
    }
    digit = (index >> 4) & 15;
    text[1] = digit;
    if (digit < 10) {
        text[1] = digit + '0';
    } else {
        text[1] = digit + 'A' - 10;
    }
    digit = index & 15;
    text[2] = digit;
    if (digit < 10) {
        text[2] = digit + '0';
    } else {
        text[2] = digit + 'A' - 10;
    }
    text[3] = '\0';
    if (text[0] != '\0') {
        goto drawDigits;
    }

drawArrow:
    dbgMmpDrawText(lit_SSym_08c16150, 252.0f, 132.0f, 1, &glyph);
    return;

drawDigits:
    dbgMmpDrawText(text, 228.0f, 132.0f, 0, &glyph);
    goto drawArrow;
}
#else
INCLUDE_ASM(dbgMmpUpdate);
#endif

typedef struct dbgMenuGlyphWork {
    char text[4];
    drawCmdCreateSpriteRecWork_t glyph;
} dbgMenuGlyphWork_t;

static inline void dbgMenuFormatHex(char *text, u32 index)
{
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
}

static inline __attribute__((always_inline)) void dbgMenuDrawDungeonNumber(dbgMenuGlyphWork_t *work)
{
    if (dbgMenuActive.fileIndex < 0) {
        dbgMenuActive.fileIndex = 44;
    } else if (dbgMenuActive.fileIndex >= 45) {
        dbgMenuActive.fileIndex = 0;
    }
    dbgDungeonText(lit_SDNGNO_08c16188, 204.0f, 116.0f, 0, &work->glyph);
    dbgDungeonText(lit_SSym_08c16160, 220.0f, 132.0f, 0, &work->glyph);
    dbgMenuFormatHex(work->text, dbgMenuActive.fileIndex);
    dbgEventBgDrawTextTo(work->text, 228.0f, 132.0f, &work->glyph);
    dbgDungeonText(lit_SSym_08c16150, 252.0f, 132.0f, 0, &work->glyph);
}

INCLUDE_DATA(lit_JtblMenuUpdate_08bed774);
INCLUDE_DATA(lit_JtblMenuUpdate_08bed7c4);
INCLUDE_DATA(evtPicOffsetTable);
INCLUDE_DATA(menuMesPicTable);
INCLUDE_DATA(drawPictureGzOffsets);
INCLUDE_DATA(lit_F16_08c11804);
INCLUDE_DATA(lit_F80_08c11808);
INCLUDE_DATA(lit_F96_08c1180c);
INCLUDE_DATA(lit_F104_08c11810);
INCLUDE_DATA(lit_F112_08c11814);
INCLUDE_DATA(lit_F120_08c11818);
INCLUDE_DATA(lit_F128_08c1181c);
INCLUDE_DATA(lit_F136_08c11820);
INCLUDE_DATA(lit_F144_08c11824);
INCLUDE_DATA(lit_F152_08c11828);
INCLUDE_DATA(lit_F160_08c1182c);
INCLUDE_DATA(lit_F168_08c11830);
INCLUDE_DATA(lit_F176_08c11834);
INCLUDE_DATA(lit_F184_08c11838);
INCLUDE_DATA(lit_F192_08c1183c);
INCLUDE_DATA(lit_F200_08c11840);
INCLUDE_DATA(lit_F208_08c11844);
INCLUDE_DATA(lit_F216_08c11848);
INCLUDE_DATA(lit_F224_08c1184c);
INCLUDE_DATA(lit_F232_08c11850);
INCLUDE_DATA(lit_F240_08c11854);
INCLUDE_DATA(lit_F248_08c11858);
INCLUDE_DATA(lit_F4_08c1185c);
INCLUDE_DATA(lit_F8_08c11860);
INCLUDE_DATA(lit_F88_08c11864);
INCLUDE_DATA(lit_F24_08c11868);
INCLUDE_DATA(lit_F256_08c1186c);
INCLUDE_DATA(lit_F204_08c11870);
INCLUDE_DATA(lit_F116_08c11874);
INCLUDE_DATA(lit_F220_08c11878);
INCLUDE_DATA(lit_F132_08c1187c);
INCLUDE_DATA(lit_F252_08c11880);
INCLUDE_DATA(lit_F228_08c11884);

#ifdef NON_MATCHING
/* 1840 positional code diffs: glyph loop layout, dispatch scheduling and literal pools (2068 words vs. 2072) */
void dbgMenuUpdate(void)
{
    dbgMenuGlyphWork_t glyphWork;

    if (dbgMenuActive.active != 0) {
        switch (dbgMenuActive.active) {
        case 2:
            if (!movTestMenuUpdate()) {
                drawFadeInBlack(16);
                drawFadeWait();
            }
            break;
        case 5:
            if (!dbgTimUpdate()) {
                dbgMenuActive.active = 0;
            }
            break;
        case 4:
            dbgMenuUpdateLoad();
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
            dbgMenuDrawDungeonNumber(&glyphWork);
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
                goto updateDungeonPosition;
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
            dbgMenuDrawDungeonNumber(&glyphWork);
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
        dbgMenuFormatHex(glyphWork.text, dbgMenuSpriteIndex);
        dbgEventBgDrawTextTo(glyphWork.text, 160.0f, 8.0f, &glyphWork.glyph);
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
    return;

updateDungeonPosition:
    if (!fldDebugPosSelect()) {
        fldLeaveMap(1);
        drawFadeInBlack(16);
        drawFadeWait();
        drawFreeScenePictures();
        dbgDungeonViewUpdateFlagB = 0;
    }
}
#else
INCLUDE_ASM(dbgMenuUpdate);
#endif

INCLUDE_DATA(lit_F104_08c11888);
INCLUDE_DATA(lit_F88_08c1188c);
INCLUDE_DATA(lit_F120_08c11890);
INCLUDE_DATA(lit_F8_08c11894);
INCLUDE_DATA(lit_F80_08c11898);
INCLUDE_DATA(lit_F16_08c1189c);
INCLUDE_DATA(dbgBattleMenuTable);

INCLUDE_ASM(dbgBattleMenuDraw);
INCLUDE_DATA(D_08C118A8);
INCLUDE_DATA(D_08C118B0);
INCLUDE_DATA(D_08C118B8);
INCLUDE_DATA(D_08C118BC);

INCLUDE_ASM(dbgTimLoadFileDraw);
INCLUDE_DATA(lit_F104_08c118c0);
INCLUDE_DATA(lit_F88_08c118c4);
INCLUDE_DATA(lit_F120_08c118c8);
INCLUDE_DATA(lit_F8_08c118cc);
INCLUDE_DATA(lit_F80_08c118d0);
INCLUDE_DATA(lit_F16_08c118d4);
INCLUDE_DATA(lit_F24_08c118d8);

INCLUDE_ASM(dbgTimLoadFileDrawB);
INCLUDE_DATA(dbgTimWork);
INCLUDE_DATA(D_08CE38F0);

INCLUDE_ASM(dbgTimLoadFile);
INCLUDE_ASM(dbgTimUpdate);
INCLUDE_ASM(dbgTimDrawSpriteDraw);
INCLUDE_ASM(dbgTimDrawSprite);
INCLUDE_ASM(dbgTimDrawSpriteDrawB);

#ifdef NON_MATCHING
/* Directory and format bases use opposite saved registers (6 words differ) */
void dbgTimInit(void)
{
    char path[256];
    char *file;
    u32 size;
    dbgTimWork_t *work;
    dbgDrawUpdate_t *animation;
    u8 *cursor;
    s32 count;
    s32 entryCount;
    s32 i;

    drawFadeOutBlack(16);
    drawFadeWait();
    drawFreeScenePictures();
    work = (dbgTimWork_t *)sysMemZalloc(sizeof(*work));
    work->fileCount = 21;
    work->fileIndex = 0;
    dbgTimWork = work;
    dbgTimLoadFile(dbgTimFileTable[0].firstTim, 0);
    dbgTimLoadFile(dbgTimFileTable[dbgTimWork->fileIndex].secondTim, 1);
    sprintf(path, lit_SSS_08c16510, dbgTimList, dbgTimFileTable[dbgTimWork->fileIndex].animation);
    fileLoadRetry(path, &file, &size);

    animation = (dbgDrawUpdate_t *)file;
    entryCount = animation->duration;
    count = animation->index;
    work = dbgTimWork;
    cursor = (u8 *)(animation->animationEntries + entryCount);
    work->update = animation;
    if (count > 0) {
        dbgTimSprite_t **sprites = work->count;
        i = 0;
        do {
            cursor = dbgTimIndexSprite((dbgTimSprite_t *)cursor, sprites);
            count = animation->index;
            ++sprites;
        } while (++i < count);
    }
    work->index = count;
    work->valueB = 0;
    sprintf(path, lit_SSS_08c16510, dbgTimList, dbgTimFileTable[work->fileIndex].sequence);
    fileLoadRetry(path, &file, &size);
    work = dbgTimWork;
    work->drawUpdate = (dbgDrawUpdate_t *)file;
    work->drawIndex = 0;
    work->frameTimer = work->drawUpdate->ticks * 2;
    sysCallbackAdd(dbgTimDraw, 0);
    drawFadeInBlack(16);
    drawFadeWait();
}
#else
INCLUDE_ASM(dbgTimInit);
#endif

INCLUDE_DATA(lit_F8_08c118dc);
INCLUDE_DATA(lit_F360_08c118e0);
INCLUDE_DATA(lit_F232_08c118e4);
INCLUDE_DATA(lit_F240_08c118e8);
INCLUDE_DATA(lit_F248_08c118ec);
INCLUDE_DATA(lit_F256_08c118f0);
INCLUDE_DATA(lit_F128_08c118f4);
INCLUDE_DATA(lit_F32_08c118f8);
INCLUDE_DATA(lit_F16_08c118fc);
INCLUDE_DATA(lit_F160_08c11900);
INCLUDE_DATA(lit_F144_08c11904);
INCLUDE_DATA(lit_F129_08c11908);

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
