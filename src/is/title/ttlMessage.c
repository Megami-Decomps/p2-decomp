#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "camp/cmpTop.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "debug/dbgHit.h"
#include "debug/dbgModelMenu.h"
#include "event/evtScript.h"
#include "facility/fclPersona.h"
#include "field/fldAutoMap.h"
#include "field/fldMain.h"
#include "field/fldQuest.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/menuPartyStatus.h"
#include "menu/menuWin.h"
#include "quest/qstDraw.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"
#include "title/ttlMessage.h"
#include "title/ttlMessageDraw.h"

#ifdef NON_MATCHING
static inline __attribute__((always_inline)) s32 ttlTextListCountRange(const u8 *text, s16 first, s32 base, s32 count)
{
    s32 total = 0;
    s16 code = first;

    if (code != -1) {
        do {
            u8 hi = text[2];
            u8 lo = text[3];

            total += (u16)(code - base) < count;
            code = (hi << 8) + lo;
            text += 2;
        } while (code != -1);
    }
    return total;
}

static inline __attribute__((always_inline)) void ttlTextListConvert(u8 *dest, const u8 *src, u8 hi, u8 lo, s32 base, s32 count)
{
    s16 code = (hi << 8) + lo;
    s32 i = 0;

    while (code != -1) {
        if ((u16)(code - base) < count) {
            s16 converted;

            if (base == 0xE0) {
                converted = code + 0x21;
            } else if (code < 0x15E) {
                converted = code + 0x61;
            } else {
                converted = code + 0x62;
            }
            dest[i] = converted >> 8;
            dest[i + 1] = converted;
        } else {
            dest[i] = hi;
            dest[i + 1] = lo;
        }
        hi = src[2];
        lo = src[3];
        i += 2;
        src += 2;
        code = (hi << 8) + lo;
    }
    dest[i] = hi;
    dest[i + 1] = lo;
}

static inline __attribute__((always_inline)) void ttlTextListAddKey(const u8 *key)
{
    memcpy(ttlMessageWork.sysTaskWork.tasks[ttlMessageWork.field_1c0].buf, key, sizeof(ttlMessageWork.ttlStrWork));
    ttlMessageWork.field_1c0++;
}

static inline __attribute__((always_inline)) u32 ttlTextListFindPosition(const ttlTextListIndex_t *index, u16 key)
{
    u32 pos = 0;
    s32 i = 0;

    if (index[0].keyHi != 0) {
        const ttlTextListIndex_t *entry = index;

        do {
            u16 first = ((u8)entry->keyHi << 8) | index[i].keyLo;

            i++;
            if (key >= first) {
                pos = entry->textPos;
                if (key == first) {
                    break;
                }
            }
            entry++;
        } while (index[i].keyHi != 0);
    }
    return pos;
}
#endif

static inline void ttlCopyMarkedText(char *dst, const char *src, s32 count, s32 marker)
{
    s32 i = 0;

    do {
        dst[0] = src[0];
        dst[1] = src[1];
        src += 2;
        i++;
        if (i == marker) {
            dst += 2;
            dst[0] = 0xFF;
            dst[1] = 0x2C;
        }
        dst += 2;
    } while (i != count);
}
static inline void ttlCopyMessageLines(char lines[][64], s32 rows, s32 stride)
{
    const u8 *text = ttlMessageWork.text;
    s32 pos = 0;
    s32 row = 0;

    do {
        char *dst = lines[row];
        s32 end = 0;
        s32 i = 0;

        do {
            u8 ch = text[pos++];
            *dst = ch;
            if (pos % stride == 0)
                break;
            if (ch == 0xFF) {
                if (end++ == 1)
                    break;
            } else {
                end = 0;
            }
            dst++;
            i++;
        } while (i != 64);
        row++;
    } while (row != rows);
}
static inline void ttlDrawNameBar(s16 x, s16 width)
{
    menuDrawRect(0x2C, x - 0x1B, 0x59, 0x1B, 0x10, 0, 0, 0xFF000000, 0xFF000000);
    menuDrawRect(0x2C, x, 0x59, width, 0x10, 0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000);
    menuDrawRect(0x2C, x + width, 0x59, 0x1B, 0x10, 0xFF000000, 0xFF000000, 0, 0);
}
static inline void ttlDrawNameSlots(s32 begin, s32 end, s32 x)
{
    s32 i = begin;
    s16 rectX = x;

    do {
        if (ttlMessageWork.field_58 != i || ttlMessageWork.field_14 != 0) {
            menuDrawRect(0x2C, rectX, 0x6C, 0x10, 1, -1, -1, -1, -1);
        } else {
            drawCmdCreateSprite(0xD8, 0x2C, 0xFEFFFFFF, 96.0f, 0.0f, 32.0f, 24.0f,
                                (f32)x, (f32)(ttlMessageWork.field_5e + 0x6B));
        }
        i++;
        x += 0x12;
        rectX += 0x12;
    } while (i != end);
}
static inline void ttlDrawTextSlots(s32 count, s32 columns, s32 x, s32 y)
{
    s32 i = 0;
    s32 first = 0;
    s32 rowY = 0;

    do {
        if (ttlMessageWork.field_58 != i || ttlMessageWork.field_14 != 0) {
            s32 color = y == 0x5F ? -1 : 0x7FFFFFFF;
            menuDrawRect(0x2C, (i - first) * 0xE + x, rowY + y, 0xC, 1, color, color, color, color);
        } else if (y == 0x5F) {
            drawCmdCreateSprite(0xD8, 0x2C, 0xFEFFFFFF, 96.0f, 0.0f, 32.0f, 24.0f,
                                (f32)((i - first) * 0xE + x - 2), (f32)(ttlMessageWork.field_5e + rowY + y - 1));
        } else {
            drawCmdCreateSprite(0xD8, 0x2C, 0xFEFFFFFF, 96.0f, 0.0f, 12.0f, 24.0f,
                                (f32)((i - first) * 0xE + x), (f32)(rowY + ttlMessageWork.field_5e + y - 1));
        }
        i++;
        if (i >= count)
            break;
        if (i < columns) {
            first = 0;
            rowY = 0;
        } else if (count <= columns * 2 || i < columns * 2) {
            first = columns;
            rowY = 0x13;
        } else if (count <= columns * 3 || i < columns * 3) {
            first = columns * 2;
            rowY = 0x26;
        } else {
            first = columns * 3;
            rowY = 0x39;
        }
    } while (1);
}

INCLUDE_ASM(ttlMessageInitTextBufs);

#ifdef NON_MATCHING
/* 305 of 273 words differ: nonmatch 305 of 273 words (13 reg-only), size 310 vs 273; compiles from Hex-Rays gotos against exported ttlMessageWork_t, untuned (over 150 words, more than 30% off) */
void ttlMessageUpdateInputInit(void)
{
  s32 StrLen;
  char *v1;
  char *v2;
  u8 *i;
  char v4;
  s32 v5;
  s32 v6;
  s32 v7;
  s32 v8;
  char *v9;
  char *v10;
  char v11;
  char *v12;
  s32 v13;
  char *ttlStrWork;
  s32 v15;
  s32 v16;
  u8 *text;
  s32 v18;
  s32 v19;
  s32 v20;
  u8 *v21;
  char *v22;
  u8 *m;
  char v24;
  s32 v25;
  s32 v26;
  s32 v27;
  s32 v28;
  u8 *v29;
  u8 *v30;
  u8 v31;
  u8 *v32;
  s32 v33;
  char *v34;
  s32 v35;
  s32 v36;
  char *v37;
  u8 *v38;
  s32 k;
  char *v40;
  s32 j;
  char *ttlCancelBuf;
  s32 v43;
  s32 v44;
  s32 v45;
  u8 v46[256];

  memset(v46, -1, sizeof(v46));
  if ( !ttlMessageWork.cursorIdx )
  {
    if ( ttlMessageWork.cursorSub == 1 )
    {
      ttlCancelBuf = ttlMessageWork.ttlCancelBuf;
      v43 = 2 * ttlMessageWork.field_58 - 6;
      v44 = 6;
      v45 = 6;
    }
    else if ( ttlMessageWork.cursorSub == 2 )
    {
      ttlCancelBuf = ttlMessageWork.ttlConfirmBuf;
      v43 = 2 * ttlMessageWork.field_58;
      v44 = 10;
      v45 = 10;
    }
    else
    {
      if ( ttlMessageWork.cursorSub )
      {
        v43 = 0;
        v44 = 0;
        ttlCancelBuf = NULL;
        v45 = 0;
LABEL_8:
        StrLen = menuGetStrLen((u8 *)ttlMessageWork.ttlStrWork);
        v1 = ttlCancelBuf;
        v2 = ttlCancelBuf + 1;
        for ( i = v46; ; i += 2 )
        {
          v5 = (u8)*v1;
          if ( v5 == 255 )
          {
            if ( (u8)v1[1] == 255 )
            {
              v6 = v43 + StrLen;
              v7 = v43 < v44;
              if ( v45 >= v43 + StrLen )
              {
                v7 = v43 < v44;
                if ( v6 < v45 )
                {
                  v8 = v43 + StrLen;
                  v9 = &v46[v43];
                  v10 = &ttlCancelBuf[v6];
                  do
                  {
                    v8 += 2;
                    *v10 = *v9;
                    v11 = v9[1];
                    v9 += 2;
                    v10[1] = v11;
                    v10 += 2;
                  }
                  while ( v8 < v45 );
                  v7 = v43 < v44;
                }
              }
              if ( !v7 )
                return;
              v12 = &ttlCancelBuf[v43];
              v13 = v43;
              ttlStrWork = ttlMessageWork.ttlStrWork;
              v15 = 1;
              while ( 2 )
              {
                v16 = (u8)*ttlStrWork;
                if ( v16 == 255 )
                {
                  if ( (u8)ttlStrWork[1] == 255 )
                    return;
                  *v12 = -1;
                }
                else
                {
                  *v12 = v16;
                }
                v12[1] = ttlMessageWork.ttlStrWork[v15];
                if ( ttlMessageWork.cursorSub == 1 )
                {
                  if ( ++ttlMessageWork.field_58 - 3 >= 3 )
                    ttlMessageWork.field_58 = 5;
                }
                else if ( ttlMessageWork.cursorSub == 2 )
                {
                  if ( ++ttlMessageWork.field_58 >= 5 )
                    ttlMessageWork.field_58 = 4;
                }
                else
                {
                  if ( ttlMessageWork.cursorSub )
                  {
                    v13 += 2;
                    goto LABEL_28;
                  }
                  if ( ++ttlMessageWork.field_58 >= 3 )
                    ttlMessageWork.field_58 = 2;
                }
                v13 += 2;
LABEL_28:
                ttlStrWork += 2;
                v15 += 2;
                v12 += 2;
                if ( v13 >= v44 )
                  return;
                continue;
              }
            }
            *i = -1;
          }
          else
          {
            *i = v5;
          }
          v1 += 2;
          v4 = *v2;
          v2 += 2;
          i[1] = v4;
        }
      }
      ttlCancelBuf = ttlMessageWork.ttlCursorBuf;
      v43 = 2 * ttlMessageWork.field_58;
      v44 = 6;
      v45 = 6;
    }
    if ( v43 > 0 )
    {
      v40 = ttlCancelBuf;
      for ( j = 0; j < v43; j += 2 )
      {
        if ( (u8)*v40 == 255 && (u8)v40[1] == 255 )
        {
          *v40 = -127;
          v40[1] = 64;
        }
        v40 += 2;
      }
    }
    goto LABEL_8;
  }
  text = ttlMessageWork.text;
  v18 = 2 * ttlMessageWork.field_58;
  v19 = 2 * ttlMessageWork.mode;
  if ( v18 > 0 )
  {
    v38 = ttlMessageWork.text;
    for ( k = 0; k < v18; k += 2 )
    {
      if ( *v38 == 255 && v38[1] == 255 )
      {
        *v38 = -127;
        v38[1] = 64;
      }
      v38 += 2;
    }
  }
  v20 = menuGetStrLen((u8 *)ttlMessageWork.ttlStrWork);
  v21 = text;
  v22 = (char *)(text + 1);
  for ( m = v46; ; m += 2 )
  {
    v25 = *v21;
    if ( v25 != 255 )
    {
      *m = v25;
      goto LABEL_36;
    }
    if ( v21[1] == 255 )
      break;
    *m = -1;
LABEL_36:
    v21 += 2;
    v24 = *v22;
    v22 += 2;
    m[1] = v24;
  }
  v26 = v18 + v20;
  v27 = v18 < v19;
  if ( v19 >= v18 + v20 )
  {
    v27 = v18 < v19;
    if ( v26 < v19 )
    {
      v28 = v18 + v20;
      v29 = &v46[v18];
      v30 = &text[v26];
      do
      {
        v28 += 2;
        *v30 = *v29;
        v31 = v29[1];
        v29 += 2;
        v30[1] = v31;
        v30 += 2;
      }
      while ( v28 < v19 );
      v27 = v18 < v19;
    }
  }
  if ( v27 )
  {
    v32 = &text[v18];
    v33 = v18;
    v34 = ttlMessageWork.ttlStrWork;
    v35 = 1;
    do
    {
      v36 = (u8)*v34;
      v33 += 2;
      v37 = (char *)&ttlMessageWork + v35;
      v35 += 2;
      if ( v36 == 255 )
      {
        if ( (u8)v34[1] == 255 )
          return;
        *v32 = -1;
      }
      else
      {
        *v32 = v36;
      }
      v34 += 2;
      v32[1] = v37[98];
      v32 += 2;
      if ( ++ttlMessageWork.field_58 >= ttlMessageWork.mode )
        ttlMessageWork.field_58 = LOWORD(ttlMessageWork.mode) - 1;
    }
    while ( v33 < v19 );
  }
}
#else
INCLUDE_ASM(ttlMessageUpdateInputInit);
#endif

#ifdef NON_MATCHING
/* 177 of 201 words differ: nonmatch 177 of 201 words (7 reg-only), size 205 vs 201: draft follows the Hex-Rays gotos against exported ttlMessageWork_t; head matches through +0x38 (field offsets right). Retail fills delay slots with the first lbu of the cursor and confirm paths (bnezl lbu 126(a0); beql lbu 142(a0)) off one base reg; ours reloads the base per path. Swapping cursorSub<2 / >=2 arms changed nothing. Key/code flag walks use &ttlCursorBuf[2] (gap: ttlCursorBuf/ttlCancelBuf/ttlConfirmBuf are [2] but walked as 8/8/12 byte word lists) */
void ttlMessageCheckFieldFilled(void)
{
  s32 v0;
  s32 v;
  u8 *p;

  ttlMessageWork.field_2c = 1;
  if (ttlMessageWork.field_10 != 1)
  {
    if (ttlMessageWork.field_c == 1)
    {
      ttlMessageWork.field_2c = 1;
      goto LABEL_10;
    }
    if (ttlMessageWork.cursorIdx)
    {
      if (ttlMessageWork.cursorIdx < 0)
        goto LABEL_8;
      v0 = 1;
      if ((u32)(ttlMessageWork.cursorIdx - 4) > 9)
        goto LABEL_9;
      p = ttlMessageWork.text;
      v = (s16)((p[0] << 8) + p[1]);
      if (v != -1)
      {
        v0 = 1;
        if (v != -32448)
          goto LABEL_9;
        for (;;)
        {
          v = (s16)((p[2] << 8) + p[3]);
          p += 2;
          if (v == -1)
            break;
          if (v != -32448)
          {
            v0 = 1;
            goto LABEL_9;
          }
        }
      }
    }
    else
    {
      if (ttlMessageWork.cursorSub < 0)
      {
LABEL_8:
        v0 = 1;
LABEL_9:
        ttlMessageWork.field_2c = v0;
        goto LABEL_10;
      }
      if (ttlMessageWork.cursorSub >= 2)
      {
        if (ttlMessageWork.cursorSub != 2)
          goto LABEL_8;
        v = (s16)(((u8)ttlMessageWork.ttlConfirmBuf[0] << 8) + (u8)ttlMessageWork.ttlConfirmBuf[1]);
        if (v != -1)
        {
          v0 = 1;
          if (v != -32448)
            goto LABEL_9;
          p = &ttlMessageWork.ttlConfirmBuf[2];
          for (;;)
          {
            v = (s16)((p[0] << 8) + p[1]);
            p += 2;
            if (v == -1)
              break;
            if (v != -32448)
            {
              v0 = 1;
              goto LABEL_9;
            }
          }
        }
      }
      else
      {
        v = (s16)(((u8)ttlMessageWork.ttlCursorBuf[0] << 8) + (u8)ttlMessageWork.ttlCursorBuf[1]);
        if (v != -1)
        {
          if (v == -32448)
          {
            p = &ttlMessageWork.ttlCursorBuf[2];
            for (;;)
            {
              v = (s16)((p[0] << 8) + p[1]);
              p += 2;
              if (v == -1)
                break;
              if (v != -32448)
                goto LABEL_48;
            }
            v0 = 0;
            goto LABEL_9;
          }
LABEL_48:
          v = (s16)(((u8)ttlMessageWork.ttlCancelBuf[0] << 8) + (u8)ttlMessageWork.ttlCancelBuf[1]);
          if (v != -1)
          {
            v0 = 1;
            if (v != -32448)
              goto LABEL_9;
            p = &ttlMessageWork.ttlCancelBuf[2];
            for (;;)
            {
              v = (s16)((p[0] << 8) + p[1]);
              p += 2;
              if (v == -1)
                break;
              if (v != -32448)
              {
                v0 = 1;
                goto LABEL_9;
              }
            }
          }
        }
      }
    }
    v0 = 0;
    goto LABEL_9;
  }
  ttlMessageWork.field_2c = 0;
LABEL_10:
  ttlMessageWork.field_28 = 1;
  ttlMessageWork.field_28 = ttlMessageWork.field_c != 1 && ttlMessageWork.field_10 != 1;
  ttlMessageWork.field_30 = 1;
  if (ttlMessageWork.field_10 == 1)
  {
LABEL_17:
    ttlMessageWork.field_30 = 0;
    goto LABEL_18;
  }
  if (ttlMessageWork.field_c != 1)
  {
    if ((u16)(ttlMessageWork.cursorIdx - 9) < 2u)
      goto LABEL_18;
    goto LABEL_17;
  }
  ttlMessageWork.field_30 = 0;
LABEL_18:
  ttlMessageWork.field_34 = 1;
  ttlMessageWork.field_34 = ttlMessageWork.field_10 != 1 && ttlMessageWork.field_c != 0;
  ttlMessageWork.field_38 = 1;
  if (ttlMessageWork.field_10 != 1 && ttlMessageWork.field_c == 1 && ttlMessageWork.field_60 >= 6)
    ttlMessageWork.field_38 = 0;
  ttlMessageWork.field_3c = 1;
  if (ttlMessageWork.field_10 != 1 && ttlMessageWork.field_c == 1 && !ttlMessageWork.field_60)
    ttlMessageWork.field_3c = 0;
  ttlMessageWork.field_40 = 1;
  if (ttlMessageWork.field_10 == 1)
    ttlMessageWork.field_40 = 0;
}
#else
INCLUDE_ASM(ttlMessageCheckFieldFilled);
#endif

#ifdef NON_MATCHING
/* 259 of 351 words differ: nonmatch 275 of 351 words (3 reg-only), size 312 vs 351: Hex-Rays gotos compile against exported ttlMessageWork_t. Retail relocs name separate symbols ttlStrWork, ttlStrWorkCopy, ttlCursorBuf, ttlCancelBuf, ttlConfirmBuf, ttlSlotBuf, ttlSlotWork, D_08D272D4 (move +0x188) where members give ttlMessageWork+off: ~16 words are that symbol difference (proposal 02/08, exported as members). Bit test (1<<idx)&0x2115 gives srav/xori where retail has sllv/andi (u16 local did not change it); control flow 39 words short */
void ttlMessageInit(s32 a1, char *a2)
{
  menuStaffCreditWork_t *v4;
  s32 v5;
  s32 v6;
  s32 v7;
  s32 v8;
  s32 v9;
  s32 v10;
  s32 FileSize;
  s32 v12;
  u8 *v13;
  u32 v14[3];
  u16 idx;

  ttlBufTimer = 0;
  memset(&ttlMessageWork, 0, sizeof(ttlMessageWork));
  ttlMessageResult = 0;
  ttlMessageWork.savedPartyMoveState = evtGetPartyMoveState();
  ttlMessageWork.savedBgOn = menuGetBgOn();
  menuSetBgOn(1);
  menuSetPartyMoveStatusMode(0);
  ttlMessageWork.cursorIdx = a1;
  ttlMessageWork.cursorSub = 0;
  ttlMessageWork.field_54 = 0;
  memset(ttlMessageWork.ttlStrWork, -1, sizeof(ttlMessageWork.ttlStrWork));
  memset(ttlMessageWork.ttlStrWorkCopy, -1, sizeof(ttlMessageWork.ttlStrWorkCopy));
  memset(ttlMessageWork.ttlCursorBuf, -1, 8u);
  memset(ttlMessageWork.ttlCancelBuf, -1, 8u);
  memset(ttlMessageWork.ttlConfirmBuf, -1, 0xCu);
  memset(ttlMessageWork.ttlSlotBuf, -1, sizeof(ttlMessageWork.ttlSlotBuf));
  memset(ttlMessageWork.ttlSlotWork, -1, sizeof(ttlMessageWork.ttlSlotWork));
  if ( a2 )
  {
    ttlMessageWork.text = (u8 *)a2;
  }
  else
  {
    if ( a1 == 10 )
    {
      ttlMessageWork.text = qstGetTextBuf(ttlBufTimer);
      goto LABEL_5;
    }
    if ( a1 == 9 )
    {
      ttlMessageWork.speaker = qstGetSpeakerBuf();
      ttlMessageWork.text = qstGetTextBuf(ttlBufTimer);
      goto LABEL_5;
    }
  }
  if ( a1 == 11 )
    ttlMessageWork.speaker = qstGetSpeakerBuf();
LABEL_5:
  menuClearBarMoves();
  menuStartBarMoveIn();
  menuMoveStart(&ttlMessageWork.move, -98, 26, 4, 26, 1, 0, 8);
  ttlMessageCheckFieldFilled();
  sysFlushStart();
  sysReopenPack();
  idx = ttlMessageWork.cursorIdx;
  if ( idx >= 0xEu || ((1 << idx) & 0x2115) == 0 )
  {
    ttlMessageWork.field_20 = 0;
    FileSize = cpkGetFileSize(0xFA1u);
    fileLoadByIdWait(0xFA1u, (void **)&v13, v14, 0, FileSize);
    ttlMessageWork.textData = v13;
    ttlMessageWork.textSize = FileSize;
    ttlMessageWork.textPos = 0;
    sysFlushPendingFrames();
    ttlMessageWork.mode = 10;
    if ( a1 )
      goto LABEL_8;
LABEL_20:
    memset(ttlMessageWork.ttlCursorBuf, -1, 8u);
    memset(ttlMessageWork.ttlCancelBuf, -1, 8u);
    memset(ttlMessageWork.ttlConfirmBuf, -1, 0xCu);
    ttlMessageWork.mode = 3;
    ttlMessageWork.ttlCursorBuf[1] = 124;
    ttlMessageWork.ttlCursorCodeFlag = -24;
    ttlMessageWork.ttlCursorKeyFlag = 15;
    ttlMessageWork.ttlCancelBuf[1] = -62;
    ttlMessageWork.ttlCancelBuf[0] = 12;
    ttlMessageWork.ttlCancelCodeFlag = -122;
    ttlMessageWork.ttlCancelKeyFlag = 9;
    ttlMessageWork.ttlConfirmCodeFlag = -94;
    ttlMessageWork.ttlConfirmBuf[1] = -98;
    ttlMessageWork.field_95 = 97;
    ttlMessageWork.ttlCursorBuf[0] = 10;
    ttlMessageWork.field_93 = 63;
    ttlMessageWork.field_96 = 1;
    ttlMessageWork.field_97 = 113;
    ttlMessageWork.ttlConfirmBuf[0] = 1;
    ttlMessageWork.ttlConfirmKeyFlag = 1;
    ttlMessageWork.field_92 = 1;
    ttlMessageWork.field_94 = 1;
    menuSetCursorRepeat(1);
    ttlMessageWork.field_8 = 1;
    ttlMessageInitFlagB[0] = 0;
    ttlDoneFlag = 0;
    ttlStepCount[0] = 0;
    menuSetCursorRepeat(1);
    return;
  }
  ttlMessageWork.field_20 = 1;
  v12 = cpkGetFileSize(0xFA0u);
  fileLoadByIdWait(0xFA0u, (void **)&v13, v14, 0, v12);
  ttlMessageWork.textData = v13;
  ttlMessageWork.textSize = v12;
  ttlMessageWork.textPos = 0;
  sysFlushPendingFrames();
  ttlMessageWork.mode = 10;
  if ( !a1 )
    goto LABEL_20;
LABEL_8:
  switch ( a1 )
  {
    case 4:
      ttlMessageWork.mode = 10;
      goto LABEL_22;
    case 5:
      ttlMessageWork.mode = 18;
      menuSetCursorRepeat(1);
      ttlMessageWork.field_8 = 1;
      ttlMessageInitFlagB[0] = 0;
      ttlDoneFlag = 0;
      ttlStepCount[0] = 0;
      menuSetCursorRepeat(1);
      break;
    case 6:
    case 7:
      ttlMessageWork.mode = 40;
      ttlMessageInitTextBufs();
      goto LABEL_22;
    case 8:
    case 13:
      ttlMessageWork.mode = 20;
      menuSetCursorRepeat(1);
      ttlMessageWork.field_8 = 1;
      ttlMessageInitFlagB[0] = 0;
      ttlDoneFlag = 0;
      ttlStepCount[0] = 0;
      menuSetCursorRepeat(1);
      break;
    default:
      if ( a1 != 10 )
      {
        if ( a1 == 9 )
          goto LABEL_18;
        if ( a1 != 12 )
        {
          if ( a1 != 11 )
          {
LABEL_22:
            menuSetCursorRepeat(1);
            ttlMessageWork.field_8 = 1;
            ttlMessageInitFlagB[0] = 0;
            ttlDoneFlag = 0;
            ttlStepCount[0] = 0;
            menuSetCursorRepeat(1);
            return;
          }
LABEL_18:
          ttlMessageWork.mode = 78;
          ttlMessageInitTextBufs();
          goto LABEL_22;
        }
      }
      ttlMessageWork.mode = 104;
      ttlMessageInitTextBufs();
      goto LABEL_22;
  }
}
#else
INCLUDE_ASM(ttlMessageInit);
#endif

s32 ttlGetMessageWork()
{
    return ttlMessageWork.state;
}

#ifdef NON_MATCHING
/* 145 of 148 words differ: retest */
void ttlMessageDrawPrompts(s32 a1)
{
    s32 x;
    s32 icon;
    s32 arg;

    if (!a1 || ttlMessageWork.state == 1) {
        drawButtonPrompt(0x14, 383, 6, 0);
        drawButtonPrompt(0x14, 431, 6, 1);
        return;
    }
    switch (a1) {
    case 1:
        menuDrawBarButtonPrompt(0x14, 141, 6, 36, ttlMessageWork.field_40);
        menuDrawBarButtonPrompt(0x14, 202, 6, 35, ttlMessageWork.field_28);
        arg = ttlMessageWork.field_2c;
        x = 269;
        icon = 16;
        break;
    case 2:
        menuDrawBarButtonPrompt(0x14, 83, 6, 36, ttlMessageWork.field_40);
        menuDrawBarButtonPrompt(0x14, 144, 6, 35, ttlMessageWork.field_28);
        menuDrawBarButtonPrompt(0x14, 211, 6, 16, ttlMessageWork.field_2c);
        arg = ttlMessageWork.field_30;
        x = 277;
        icon = 37;
        break;
    case 3:
        menuDrawBarButtonPrompt(0x14, 141, 6, 36, ttlMessageWork.field_40);
        menuDrawBarButtonPrompt(0x14, 202, 6, 35, ttlMessageWork.field_28);
        arg = ttlMessageWork.field_2c;
        x = 269;
        icon = 34;
        break;
    case 4:
        menuDrawBarButtonPrompt(0x14, 83, 6, 36, ttlMessageWork.field_40);
        menuDrawBarButtonPrompt(0x14, 144, 6, 35, ttlMessageWork.field_28);
        menuDrawBarButtonPrompt(0x14, 211, 6, 34, ttlMessageWork.field_2c);
        arg = ttlMessageWork.field_30;
        x = 277;
        icon = 37;
        break;
    default:
        return;
    }
    menuDrawBarButtonPrompt(0x14, x, 6, icon, arg);
    menuDrawBarButtonPrompt(0x14, 335, 6, 18, ttlMessageWork.field_34);
    menuDrawBarButtonPrompt(0x14, 383, 6, 0, ttlMessageWork.field_38);
    if (ttlMessageWork.field_10) {
        menuDrawBarButtonPrompt(0x14, 431, 6, 1, ttlMessageWork.field_3c);
    } else {
        menuDrawBarButtonPrompt(0x14, 431, 6, 19, ttlMessageWork.field_3c);
    }
}
#else
INCLUDE_ASM(ttlMessageDrawPrompts);
#endif

INCLUDE_ASM(ttlMessageFree);

#ifdef NON_MATCHING
/* Dynamic frame register allocation, split table symbols and parser block layout (691 words differ, 32 words shorter) */
void ttlTextListBuild(void)
{
    s32 keySize = sizeof(ttlMessageWork.ttlStrWork);
    u8 *key = __builtin_alloca(keySize);
    u8 *converted = __builtin_alloca(keySize);
    u8 *alternate = __builtin_alloca(keySize);
    s32 length;
    s32 count;
    u8 hi, lo;
    s16 first;
    s32 pos;
    u32 keyCode;
    u8 *data;
    const u8 *entry;
    const u8 *query;
    s32 endBytes;
    s32 i;

    ttlMessageWork.field_1c0 = 0;
    memset(&ttlMessageWork.sysTaskCount, 0,
           sizeof(ttlMessageWork.sysTaskCount) + sizeof(ttlMessageWork.sysTaskBuf)
           + sizeof(ttlMessageWork.field_1c0) + sizeof(ttlMessageWork.ttlMessageCursorBlink)
           + sizeof(ttlMessageWork.sysTaskWork));
    memset(&ttlMessageWork.sysTaskWork, -1, sizeof(ttlMessageWork.sysTaskWork));
    memset(key, -1, keySize);
    memset(converted, -1, keySize);
    memcpy(key, ttlMessageWork.ttlStrWork, keySize);
    memcpy(ttlMessageWork.ttlStrWorkCopy, ttlMessageWork.ttlStrWork, keySize);
    ttlTextListAddKey(key);

    length = menuGetStrLen(key);
    hi = key[0];
    lo = key[1];
    first = (hi << 8) + lo;
    count = ttlTextListCountRange(key, first, 0x11F, 0x53);
    if (count == length || count != 0) {
        ttlTextListConvert(converted, key, hi, lo, 0x11F, 0x53);
        ttlTextListAddKey(converted);
    }
    length = menuGetStrLen(key);
    hi = key[0];
    lo = key[1];
    first = (hi << 8) + lo;
    count = ttlTextListCountRange(key, first, 0xE0, 0x1A);
    if (count == length || count != 0) {
        ttlTextListConvert(converted, key, hi, lo, 0xE0, 0x1A);
        ttlTextListAddKey(converted);
        length = menuGetStrLen(key);
        hi = key[0];
        first = (hi << 8) + key[1];
        count = ttlTextListCountRange(key, first, 0x11F, 0x53);
        if (length == count || count != 0) {
            memset(alternate, -1, keySize);
            hi = key[0];
            lo = key[1];
            ttlTextListConvert(alternate, key, hi, lo, 0x11F, 0x53);
            ttlTextListAddKey(alternate);
            hi = key[0];
        }
        lo = key[1];
    }

    keyCode = (hi << 8) | lo;
    if (ttlMessageWork.field_20 == 1) {
        ttlMessageWork.textPos = ttlTextListFindPosition(ttlTextAltListBuf, keyCode);
    } else {
        ttlMessageWork.textPos = ttlTextListFindPosition(ttlTextListBuf, keyCode);
    }
    while ((u32)ttlMessageWork.textPos < (u32)ttlMessageWork.textSize) {
        pos = ttlMessageWork.textPos;
        data = ttlMessageWork.textData;
        if (!(pos & 1) && data[pos] == 0 && data[pos + 1] == 0x57) {
            goto readKey;
        }
        do {
            pos = ttlMessageWork.textPos;
            data = ttlMessageWork.textData;
            if (!(pos & 1) && data[pos] == '\r' && data[pos + 1] == '\n') {
                ttlMessageWork.textPos = pos + 2;
                break;
            }
            ttlMessageWork.textPos = pos + 1;
        } while (1);
        continue;

    readKey:
        pos += 2;
        ttlMessageWork.textPos = pos;
        if (keyCode < ((data[pos] << 8) | data[pos + 1])) {
            return;
        }
        memset(ttlEntryBuf, -1, sizeof(ttlEntryBuf));
        data = ttlMessageWork.textData;
        for (i = 0; i != sizeof(ttlEntryBuf); i++) {
            pos = ttlMessageWork.textPos;
            if (!(pos & 1) && data[pos] == '\r' && data[pos + 1] == '\n') {
                ttlMessageWork.textPos = pos + 2;
                break;
            }
            ttlEntryBuf[i] = data[pos];
            ttlMessageWork.textPos++;
        }
        entry = ttlEntryBuf;
        query = key;
        endBytes = 0;
        while (*entry == *query) {
            if (*query == 0xFF) {
                if (++endBytes == 2) {
                    goto readResults;
                }
            } else {
                endBytes = 0;
            }
            entry++;
            query++;
        }
    }
    return;

readResults:
    do {
        s8 *result = ttlMessageWork.sysTaskWork.tasks[ttlMessageWork.field_1c0].buf;

        pos = ttlMessageWork.textPos;
        i = 0;
        do {
            data = ttlMessageWork.textData + pos;
            if (pos & 1) {
                result[i] = data[0];
                pos = ttlMessageWork.textPos + 1;
                ttlMessageWork.textPos = pos;
            } else {
                u8 byte = data[0];

                if (byte == '\r' && data[1] == '\n') {
                    ttlMessageWork.textPos = pos + 2;
                    break;
                }
                result[i] = byte;
                pos = ttlMessageWork.textPos + 1;
                ttlMessageWork.textPos = pos;
            }
            i++;
        } while (i != sizeof(ttlMessageWork.sysTaskWork.tasks[0].buf));
        ttlMessageWork.field_1c0++;
        if (ttlMessageWork.field_1c0 >= 512) {
            return;
        }
        pos = ttlMessageWork.textPos;
        if ((u32)pos >= (u32)ttlMessageWork.textSize) {
            return;
        }
        data = ttlMessageWork.textData + pos;
        if (data[0] == 0xFF && data[1] == 0xFF) {
            return;
        }
        if (!(pos & 1) && data[0] == 0 && data[1] == 0x57) {
            return;
        }
    } while (1);
}
#else
INCLUDE_ASM(ttlTextListBuild);
#endif

#ifdef NON_MATCHING
/* 611 of 602 words differ: nonmatch 611 of 602 words (20 reg-only), frame 336 vs retail 320; compiles against exported ttlMessageWork_t from Hex-Rays gotos, untuned (over 150 words, more than 30% off) */
void ttlNameEntryConfirm(void)
{
  u8 *p_ttlCursorCodeFlag;
  u16 *v1;
  s16 v2;
  s16 v3;
  s32 v4;
  u8 *p_ttlCancelCodeFlag;
  u16 *v6;
  s16 v7;
  s16 v8;
  s32 v9;
  u8 *p_ttlConfirmCodeFlag;
  u16 *v11;
  s16 v12;
  s16 v13;
  s32 v14;
  u8 *ttlCursorBuf;
  u8 *v16;
  s32 v17;
  u8 *ttlCancelBuf;
  u8 *v19;
  s32 v20;
  char *ttlConfirmBuf;
  u8 *v22;
  char *v23;
  s32 v24;
  char *v25;
  s32 v26;
  char *v27;
  s32 v28;
  char *v29;
  s32 v30;
  char *Name;
  s32 v32;
  s32 *v33;
  s32 *v34;
  u32 *v35;
  u32 *v36;
  u32 *v37;
  u32 v38;
  u32 v39;
  u32 v40;
  s32 v41;
  u32 v42;
  char *v43;
  u32 v44;
  u32 *TextBuf;
  u32 *v46;
  u32 *v47;
  u32 v48;
  u32 v49;
  u32 v50;
  s32 v51;
  s32 v52;
  char *v53;
  s32 v54;
  u8 v55;
  char *v56;
  char *v57;
  char *v58;
  char *v59;
  u8 v60;
  s32 v61;
  char *v62;
  u32 v63;
  u32 v64;
  u32 v65;
  u32 v66;
  u32 v67;
  u32 v68;
  char *v69;
  char *v70;
  char *v71;
  char v72;
  char *v73;
  u8 *v74;
  u8 *v75;
  s32 v76;
  s32 v77;
  s32 v78;
  s32 v79;
  s32 v80;
  s32 v81;
  s32 SceneMode;
  u8 *text;
  s32 v84;
  s32 v85;
  s32 v86;
  s16 v87;
  s32 v88;
  s16 v89;
  u32 v90[3];
  u8 v91[256];

  if ( !ttlMessageWork.field_2c )
    return;
  sndPlaySe(0, 0);
  memset(sysGameWork.heroLastName, -1, 4u);
  memset(sysGameWork.heroFirstName, -1, 4u);
  memset(sysGameWork.heroNickname, -1, 4u);
  sysGameWork.heroLastName[0] = (u8)ttlMessageWork.ttlCursorBuf[0]
                              + ((u8)ttlMessageWork.ttlCursorBuf[1] << 8);
  if ( (s16)sysGameWork.heroLastName[0] != -1 )
  {
    p_ttlCursorCodeFlag = &ttlMessageWork.ttlCursorCodeFlag;
    v1 = &sysGameWork.heroLastName[1];
    do
    {
      v2 = *p_ttlCursorCodeFlag;
      v3 = *(p_ttlCursorCodeFlag - 1);
      p_ttlCursorCodeFlag += 2;
      v4 = (s16)(v3 + (v2 << 8));
      *v1++ = v4;
    }
    while ( v4 != -1 );
  }
  sysGameWork.heroFirstName[0] = (u8)ttlMessageWork.ttlCancelBuf[0]
                               + ((u8)ttlMessageWork.ttlCancelBuf[1] << 8);
  if ( (s16)sysGameWork.heroFirstName[0] != -1 )
  {
    p_ttlCancelCodeFlag = &ttlMessageWork.ttlCancelCodeFlag;
    v6 = &sysGameWork.heroFirstName[1];
    do
    {
      v7 = *p_ttlCancelCodeFlag;
      v8 = *(p_ttlCancelCodeFlag - 1);
      p_ttlCancelCodeFlag += 2;
      v9 = (s16)(v8 + (v7 << 8));
      *v6++ = v9;
    }
    while ( v9 != -1 );
  }
  sysGameWork.heroNickname[0] = (u8)ttlMessageWork.ttlConfirmBuf[0]
                              + ((u8)ttlMessageWork.ttlConfirmBuf[1] << 8);
  if ( (s16)sysGameWork.heroNickname[0] != -1 )
  {
    p_ttlConfirmCodeFlag = &ttlMessageWork.ttlConfirmCodeFlag;
    v11 = &sysGameWork.heroNickname[1];
    do
    {
      v12 = *p_ttlConfirmCodeFlag;
      v13 = *(p_ttlConfirmCodeFlag - 1);
      p_ttlConfirmCodeFlag += 2;
      v14 = (s16)(v13 + (v12 << 8));
      *v11++ = v14;
    }
    while ( v14 != -1 );
  }
  switch ( ttlMessageWork.cursorIdx )
  {
    case 0:
      if ( ttlMessageWork.cursorSub < 0 )
        return;
      if ( ttlMessageWork.cursorSub < 2 )
      {
        ttlMessageWork.field_14 = 1;
        *(u32 *)ttlMessageWork.pad_4 = 0;
        Name = datGetName(21, 22);
        v32 = evtSelectYesNo(Name);
        ttlMessageWork.field_14 = 0;
        *(u32 *)&ttlMessageWork.pad_18[4] = 0;
        *(u32 *)ttlMessageWork.pad_4 = 1;
        if ( v32 == 1 )
        {
          ttlMessageWork.mode = 5;
          ttlMessageWork.cursorSub = 2;
          ttlMessageWork.field_58 = 0;
        }
      }
      else if ( ttlMessageWork.cursorSub == 2 )
      {
        ttlMessageWork.field_14 = 1;
        *(u32 *)ttlMessageWork.pad_4 = 0;
        v23 = datGetName(21, 23);
        v24 = evtSelectYesNo(v23);
        ttlMessageWork.field_14 = 0;
        *(u32 *)&ttlMessageWork.pad_18[4] = 0;
        *(u32 *)ttlMessageWork.pad_4 = 1;
        if ( v24 == 1 )
        {
          *(u32 *)ttlMessageWork.pad_18 = 1;
          ttlMessageWork.field_14 = 1;
          *(u32 *)ttlMessageWork.pad_4 = 0;
          v25 = datGetName(21, 24);
          v26 = evtSelectYesNo(v25);
          ttlMessageWork.field_14 = 0;
          *(u32 *)&ttlMessageWork.pad_18[4] = 0;
          *(u32 *)ttlMessageWork.pad_4 = 1;
          if ( v26 == 1 )
          {
            v86 = -401638390;
            ttlCursorBuf = (u8 *)ttlMessageWork.ttlCursorBuf;
            v87 = -1;
            v16 = (u8 *)&v86;
            v88 = -2046180852;
            v89 = -1;
            v90[0] = -1576952319;
            v90[1] = 1627471617;
            v90[2] = -36607;
            do
            {
              v17 = *ttlCursorBuf++;
              if ( v17 != *v16 )
              {
LABEL_23:
                sysGameWork.flags[34] |= 0x200000u;
                goto LABEL_24;
              }
              ++v16;
            }
            while ( ttlCursorBuf != ttlMessageWork.ttlNameEntryConfirmEndC );
            ttlCancelBuf = (u8 *)ttlMessageWork.ttlCancelBuf;
            v19 = (u8 *)&v88;
            do
            {
              v20 = *ttlCancelBuf++;
              if ( v20 != *v19 )
                goto LABEL_23;
              ++v19;
            }
            while ( ttlCancelBuf != ttlMessageWork.ttlNameEntryConfirmEndD );
            ttlConfirmBuf = ttlMessageWork.ttlConfirmBuf;
            v22 = (u8 *)v90;
            do
            {
              if ( (u8)*ttlConfirmBuf != *v22 )
                goto LABEL_23;
              ++ttlConfirmBuf;
              ++v22;
            }
            while ( ttlConfirmBuf != (char *)ttlMessageWork.ttlSlotBuf );
            sysGameWork.flags[34] &= ~0x200000u;
            ttlMessageWork.state = 1;
          }
          else
          {
            ttlMessageWork.field_58 = 0;
            ttlMessageWork.cursorSub = 0;
            memset(ttlMessageWork.ttlCursorBuf, -1, 8u);
            memset(ttlMessageWork.ttlCancelBuf, -1, 8u);
            memset(ttlMessageWork.ttlConfirmBuf, -1, 0xCu);
            ttlMessageWork.ttlCursorBuf[0] = 10;
            ttlMessageWork.ttlCursorBuf[1] = 124;
            ttlMessageWork.ttlCursorKeyFlag = 15;
            ttlMessageWork.ttlCursorCodeFlag = -24;
            ttlMessageWork.ttlCancelBuf[0] = 12;
            ttlMessageWork.ttlCancelBuf[1] = -62;
            ttlMessageWork.ttlCancelKeyFlag = 9;
            ttlMessageWork.ttlCancelCodeFlag = -122;
            ttlMessageWork.ttlConfirmBuf[1] = -98;
            ttlMessageWork.ttlConfirmCodeFlag = -94;
            ttlMessageWork.field_93 = 63;
            ttlMessageWork.field_95 = 97;
            ttlMessageWork.field_96 = 1;
            ttlMessageWork.field_97 = 113;
            ttlMessageWork.mode = 3;
            *(u32 *)ttlMessageWork.pad_18 = 0;
            ttlMessageWork.ttlConfirmBuf[0] = 1;
            ttlMessageWork.ttlConfirmKeyFlag = 1;
            ttlMessageWork.field_92 = 1;
            ttlMessageWork.field_94 = 1;
          }
        }
      }
      return;
    case 1:
LABEL_24:
      ttlMessageWork.state = 1;
      return;
    case 4:
    case 5:
    case 8:
    case 0xD:
      if ( ttlMessageWork.cursorIdx == 8 )
      {
        text = ttlMessageWork.text;
        SceneMode = qstGetSceneMode();
        if ( !ttlNameEntryConfirmProc(text, SceneMode) )
          goto LABEL_75;
      }
      *(u32 *)ttlMessageWork.pad_18 = 1;
      ttlMessageWork.field_14 = 1;
      *(u32 *)ttlMessageWork.pad_4 = 0;
      v27 = datGetName(21, 34);
      v28 = evtSelectYesNo(v27);
      *(u32 *)ttlMessageWork.pad_4 = 1;
      ttlMessageWork.field_14 = 0;
      *(u32 *)&ttlMessageWork.pad_18[4] = 0;
      if ( v28 == 1 )
        ttlMessageWork.state = 1;
      return;
    case 6:
    case 7:
    case 9:
    case 0xA:
    case 0xB:
    case 0xC:
      if ( (u16)(ttlMessageWork.cursorIdx - 9) >= 2u )
        goto LABEL_35;
      v33 = (s32 *)&ttlNameBuf;
      v34 = (s32 *)&ttlNameBuf;
      do
      {
        v33 += 64;
        memset(v34, -1, sizeof(s32));
        v34 = v33;
      }
      while ( v33 != &ttlStepCount[0] );
      v35 = (u32 *)ttlMessageWork.text;
      v36 = (u32 *)v91;
      v37 = (u32 *)(ttlMessageWork.text + 256);
      if ( ((s32)ttlMessageWork.text & 3) != 0 )
      {
        do
        {
          v38 = v35[1];
          v39 = v35[2];
          v40 = v35[3];
          *v36 = *v35;
          v35 += 4;
          v36[1] = v38;
          v36 += 4;
          *(v36 - 2) = v39;
          *(v36 - 1) = v40;
        }
        while ( v35 != v37 );
      }
      else
      {
        do
        {
          v63 = v35[1];
          v64 = v35[2];
          v65 = v35[3];
          *v36 = *v35;
          v35 += 4;
          v36 += 4;
          *(v36 - 3) = v63;
          *(v36 - 2) = v64;
          *(v36 - 1) = v65;
        }
        while ( v35 != v37 );
      }
      v41 = 0;
      if ( (u32)(ttlMessageWork.cursorIdx - 9) > 1 )
        goto LABEL_68;
      v42 = ttlBufTimer;
      v43 = (char *)&ttlNameBuf;
      v44 = 0;
      break;
    default:
      return;
  }
  do
  {
    TextBuf = (u32 *)qstGetTextBuf(v44);
    ttlMessageWork.text = (u8 *)TextBuf;
    v46 = (u32 *)v91;
    v47 = TextBuf + 64;
    if ( ((u8)TextBuf & 3) != 0 )
    {
      do
      {
        v48 = TextBuf[1];
        v49 = TextBuf[2];
        v50 = TextBuf[3];
        *v46 = *TextBuf;
        TextBuf += 4;
        v46[1] = v48;
        v46 += 4;
        *(v46 - 2) = v49;
        *(v46 - 1) = v50;
      }
      while ( TextBuf != v47 );
      v51 = 0;
    }
    else
    {
      do
      {
        v66 = TextBuf[1];
        v67 = TextBuf[2];
        v68 = TextBuf[3];
        *v46 = *TextBuf;
        TextBuf += 4;
        v46 += 4;
        *(v46 - 3) = v66;
        *(v46 - 2) = v67;
        *(v46 - 1) = v68;
      }
      while ( TextBuf != v47 );
      v51 = 0;
    }
    v52 = 0;
    v53 = v91;
    v54 = 0;
    while ( 1 )
    {
      v61 = (u8)*v53;
      if ( v61 == 255 && (u8)v53[1] == 255 )
        break;
      if ( v51 == 26 * (v51 / 26) )
      {
        if ( v51 )
        {
          v56 = &v43[2 * v52];
          v57 = v56;
          v58 = v56 - 2;
          if ( (u8)*(v56 - 2) == 129 )
          {
            v79 = 2 * v52 - 2;
            if ( *(v56 - 1) == 64 )
            {
              while ( 1 )
              {
                --v52;
                v80 = v79;
                v57 = v58;
                if ( (u8)*(v58 - 2) != 129 )
                  break;
                v81 = (u8)*(v58 - 1);
                v58 -= 2;
                v79 -= 2;
                if ( v81 != 64 )
                {
                  v56 = &v43[v80];
                  goto LABEL_52;
                }
              }
              v56 = &v43[v79];
            }
          }
LABEL_52:
          *v56 = -1;
          ++v52;
          v57[1] = 3;
          v59 = &v43[2 * v52];
          v60 = v53[1];
          *v59 = *v53;
          v59[1] = v60;
          goto LABEL_53;
        }
        v55 = v53[1];
      }
      else
      {
        v55 = v53[1];
      }
      v62 = &v43[2 * v52];
      v62[1] = v55;
      *v62 = v61;
LABEL_53:
      ++v51;
      ++v52;
      v53 += 2;
      v54 += 2;
      if ( v51 == 128 )
        goto LABEL_66;
    }
    v69 = (char *)&v84 + v54;
    if ( v51 )
    {
      v70 = &v43[2 * v52];
      v70[1] = -3;
      v71 = &v43[2 * v52 + 2];
      *v70 = -1;
      v52 += 2;
      v71[1] = -2;
      *v71 = -1;
      v69 = (char *)&v84 + v54;
    }
    v72 = v69[32];
    v73 = &v43[2 * v52];
    v73[1] = v91[v54 + 1];
    *v73 = v72;
LABEL_66:
    ttlBufTimer = v42;
    ttlMessageWork.text = qstGetTextBuf(v42);
    ++v44;
    v43 += 256;
  }
  while ( v44 != 8 );
  v41 = 0;
LABEL_68:
  v74 = (u8 *)&ttlNameBuf;
  while ( ((*v74 << 8) | v74[1]) != 0xFFFF )
  {
    ++v41;
    v74 += 256;
    if ( v41 == 8 )
    {
      v75 = (u8 *)&ttlNameBuf;
      goto LABEL_72;
    }
  }
  v77 = 0;
  if ( v41 <= 0 )
    goto LABEL_74;
  v75 = (u8 *)&ttlNameBuf;
LABEL_72:
  v76 = 0;
  v77 = 0;
  do
  {
    qstMeasureText(v75, &v84, &v85);
    ++v76;
    v75 += 256;
    v77 += 4 + v84 + v85;
  }
  while ( v76 != v41 );
LABEL_74:
  v78 = qstGetSceneMode();
  if ( ttlNameEntryConfirmProcB(v77, v78) )
  {
LABEL_35:
    *(u32 *)ttlMessageWork.pad_18 = 1;
    ttlMessageWork.field_14 = 1;
    *(u32 *)ttlMessageWork.pad_4 = 0;
    v29 = datGetName(21, 34);
    v30 = evtSelectYesNo(v29);
    *(u32 *)ttlMessageWork.pad_4 = 1;
    ttlMessageWork.field_14 = 0;
    *(u32 *)&ttlMessageWork.pad_18[4] = 0;
    if ( v30 == 1 )
    {
      ttlDoneFlag = 1;
      ttlMessageWork.state = 1;
    }
  }
  else
  {
LABEL_75:
    ttlMessageInitFlagB[0] = 1;
    menuDialogReset();
    menuDialogRunMessage(&ttlMessageTable, 0);
    ttlMessageInitFlagB[0] = 0;
  }
}
#else
INCLUDE_ASM(ttlNameEntryConfirm);
#endif

INCLUDE_ASM(ttlMessageSetKeyText);

#ifdef NON_MATCHING
/* Jump tables in a non-data unit and register allocation/block scheduling (1562 words differ; 1606 vs 1608 words). */
void ttlMessageUpdateInput(void)
{
    u8 *p;
    s16 c;
    s16 v;
    s32 mask;
    s32 next;

    ttlMessageCheckFieldFilled();
    if (fldCheckAnalogTilt()) {
        if (ttlStepCount[0] < 3) {
            ttlStepCount[0]++;
        } else {
            u32 x;
            u32 y;
            s32 dx;
            s32 dy;

            ttlStepCount[0] = 0;
            x = sysPadGetAnalogX();
            y = sysPadGetAnalogY();
            dx = 128 - x;
            if (dx < 0) {
                dx = x - 128;
            }
            dy = 128 - y;
            if (dy < 0) {
                dy = y - 128;
            }
            if (dx < 49 && dy < 49) {
                goto updateAnimation;
            }
            if (dx >= dy) {
                if (x < 128) {
                    if (ttlMessageWork.field_40) {
                        sndPlaySe(0, 2);
                        switch (ttlMessageWork.cursorIdx) {
                        case 0:
                            ttlMessageWork.field_58--;
                            if (ttlMessageWork.cursorSub == 1) {
                                if (ttlMessageWork.field_58 < 3) {
                                    ttlMessageWork.cursorSub = 0;
                                }
                            } else if (ttlMessageWork.cursorSub == 2) {
                                if (ttlMessageWork.field_58 < 0) {
                                    ttlMessageWork.field_58 = 4;
                                }
                            } else if (ttlMessageWork.cursorSub == 0) {
                                if (ttlMessageWork.field_58 >= 3) {
                                    ttlMessageWork.cursorSub = 1;
                                } else if (ttlMessageWork.field_58 < 0) {
                                    ttlMessageWork.cursorSub = 1;
                                    ttlMessageWork.field_58 = 5;
                                }
                            }
                            break;
                        case 4:
                            if (--ttlMessageWork.field_58 < 0) {
                                ttlMessageWork.field_58 = 9;
                            }
                            break;
                        case 5:
                            if (--ttlMessageWork.field_58 < 0) {
                                ttlMessageWork.field_58 = 17;
                            }
                            break;
                        case 6:
                        case 7:
                            if (--ttlMessageWork.field_58 < 0) {
                                ttlMessageWork.field_58 = 39;
                            }
                            break;
                        case 8:
                        case 13:
                            if (--ttlMessageWork.field_58 < 0) {
                                ttlMessageWork.field_58 = 19;
                            }
                            break;
                        case 9:
                        case 11:
                            if (--ttlMessageWork.field_58 < 0) {
                                ttlMessageWork.field_58 = 77;
                            }
                            break;
                        case 10:
                        case 12:
                            if (--ttlMessageWork.field_58 < 0) {
                                ttlMessageWork.field_58 = 103;
                            }
                            break;
                        }
                    }
                } else if (ttlMessageWork.field_40) {
                    sndPlaySe(0, 2);
                    switch (ttlMessageWork.cursorIdx) {
                    case 0:
                        ttlMessageWork.field_58++;
                        if (ttlMessageWork.cursorSub == 1) {
                            if (ttlMessageWork.field_58 >= 6) {
                                ttlMessageWork.field_58 = 0;
                                ttlMessageWork.cursorSub = 0;
                            }
                            if (ttlMessageWork.field_58 < 3) {
                                ttlMessageWork.cursorSub = 0;
                            }
                        } else if (ttlMessageWork.cursorSub == 2) {
                            if (ttlMessageWork.field_58 >= 5) {
                                ttlMessageWork.field_58 = 0;
                            }
                        } else if (ttlMessageWork.cursorSub == 0) {
                            if (ttlMessageWork.field_58 >= 6) {
                                ttlMessageWork.field_58 = 0;
                                ttlMessageWork.cursorSub = 0;
                            }
                            if (ttlMessageWork.field_58 >= 3) {
                                ttlMessageWork.cursorSub = 1;
                            }
                        }
                        break;
                    case 4:
                        if (++ttlMessageWork.field_58 >= 10) {
                            ttlMessageWork.field_58 = 0;
                        }
                        break;
                    case 5:
                        if (++ttlMessageWork.field_58 >= 18) {
                            ttlMessageWork.field_58 = 0;
                        }
                        break;
                    case 6:
                    case 7:
                        if (++ttlMessageWork.field_58 >= 40) {
                            ttlMessageWork.field_58 = 0;
                        }
                        break;
                    case 8:
                    case 13:
                        if (++ttlMessageWork.field_58 >= 20) {
                            ttlMessageWork.field_58 = 0;
                        }
                        break;
                    case 9:
                    case 11:
                        if (++ttlMessageWork.field_58 >= 78) {
                            ttlMessageWork.field_58 = 0;
                        }
                        break;
                    case 10:
                    case 12:
                        if (++ttlMessageWork.field_58 >= 104) {
                            ttlMessageWork.field_58 = 0;
                        }
                        break;
                    }
                }
            } else if (y >= 128) {
                /* down: next row, wrapping to the top row */
                if ((u16)ttlMessageWork.cursorIdx < 13) {
                    mask = 1 << ttlMessageWork.cursorIdx;
                    if (mask & 0xA00) {
                        next = ttlMessageWork.field_58 + 26;
                        if (next < 78) {
                            ttlMessageWork.field_58 = next;
                        } else {
                            next = ttlMessageWork.field_58 - 26;
                            if (next >= 0) {
                                do {
                                    v = next;
                                    next = v - 26;
                                } while (next >= 0);
                                ttlMessageWork.field_58 = v;
                            }
                        }
                        sndPlaySe(0, 2);
                    } else if (mask & 0x1400) {
                        next = ttlMessageWork.field_58 + 26;
                        if (next < 104) {
                            ttlMessageWork.field_58 = next;
                        } else {
                            next = ttlMessageWork.field_58 - 26;
                            if (next >= 0) {
                                do {
                                    v = next;
                                    next = v - 26;
                                } while (next >= 0);
                                ttlMessageWork.field_58 = v;
                            }
                        }
                        sndPlaySe(0, 2);
                    } else if (mask & 0xC0) {
                        next = ttlMessageWork.field_58 + 20;
                        if (next < 40) {
                            ttlMessageWork.field_58 = next;
                        } else {
                            next = ttlMessageWork.field_58 - 20;
                            if (next >= 0) {
                                do {
                                    v = next;
                                    next = v - 20;
                                } while (next >= 0);
                                ttlMessageWork.field_58 = v;
                            }
                        }
                        sndPlaySe(0, 2);
                    }
                }
            } else if ((u16)ttlMessageWork.cursorIdx < 13) {
                /* up: previous row, wrapping to the bottom row */
                mask = 1 << ttlMessageWork.cursorIdx;
                if (mask & 0xA00) {
                    next = ttlMessageWork.field_58 - 26;
                    if (next >= 0) {
                        ttlMessageWork.field_58 = next;
                    } else {
                        next = ttlMessageWork.field_58 + 26;
                        if (next < 78) {
                            do {
                                v = next;
                                next = v + 26;
                            } while (next < 78);
                            ttlMessageWork.field_58 = v;
                        }
                    }
                    sndPlaySe(0, 2);
                } else if (mask & 0x1400) {
                    next = ttlMessageWork.field_58 - 26;
                    if (next >= 0) {
                        ttlMessageWork.field_58 = next;
                    } else {
                        next = ttlMessageWork.field_58 + 26;
                        if (next < 104) {
                            do {
                                v = next;
                                next = v + 26;
                            } while (next < 104);
                            ttlMessageWork.field_58 = v;
                        }
                    }
                    sndPlaySe(0, 2);
                } else if (mask & 0xC0) {
                    next = ttlMessageWork.field_58 - 20;
                    if (next >= 0) {
                        ttlMessageWork.field_58 = next;
                    } else {
                        next = ttlMessageWork.field_58 + 20;
                        if (next < 40) {
                            do {
                                v = next;
                                next = v + 20;
                            } while (next < 40);
                            ttlMessageWork.field_58 = v;
                        }
                    }
                    sndPlaySe(0, 2);
                }
            }
        }
    } else if (sysPadCheckTriggerBits(0x4000)) {
        if (ttlMessageWork.field_3c) {
            sndPlaySe(0, 1);
            if ((u16)ttlMessageWork.cursorIdx < 14 && ((1 << ttlMessageWork.cursorIdx) & 0x3FF1)) {
                if (ttlMessageWork.field_10 == 1) {
                    ttlMessageWork.field_10 = 0;
                    memcpy(ttlMessageWork.ttlStrWork, ttlMessageWork.ttlStrWorkCopy, 14);
                    ttlMessageWork.field_60 = menuGetStrLen((u8 *)ttlMessageWork.ttlStrWork) / 2;
                    menuMoveStart(&ttlMessageWork.move, -98, 26, 4, 26, 1, 0, 8);
                } else if (ttlMessageWork.field_c == 1) {
                    if (--ttlMessageWork.field_60 <= 0) {
                        ttlMessageWork.field_c = 0;
                        ttlMessageWork.field_60 = 0;
                    } else {
                        ttlMessageWork.ttlStrWork[ttlMessageWork.field_60 * 2] = 0xFF;
                        ttlMessageWork.ttlStrWork[ttlMessageWork.field_60 * 2 + 1] = 0xFF;
                    }
                } else if (ttlMessageWork.cursorIdx != 0) {
                    ttlMessageSetKeyText(ttlMessageWork.text, ttlMessageWork.field_58 * 2);
                } else if (ttlMessageWork.cursorSub == 1) {
                    ttlMessageSetKeyText((u8 *)ttlMessageWork.ttlCancelBuf, ttlMessageWork.field_58 * 2 - 6);
                } else if (ttlMessageWork.cursorSub == 2) {
                    ttlMessageSetKeyText((u8 *)ttlMessageWork.ttlConfirmBuf, ttlMessageWork.field_58 * 2);
                } else if (ttlMessageWork.cursorSub == 0) {
                    ttlMessageSetKeyText((u8 *)ttlMessageWork.ttlCursorBuf, ttlMessageWork.field_58 * 2);
                }
            }
        }
    } else if (sysPadCheckTrigger(0x2000)) {
        if (ttlMessageWork.field_38) {
            ttlMessageWork.field_54 = 1;
            sndPlaySe(0, 0);
            if (ttlMessageWork.cursorIdx == 0) {
                if (ttlMessageWork.field_10 == 1) {
                    ttlMessageUpdateInputInit();
                    ttlMessageWork.field_10 = 0;
                    menuMoveStart(&ttlMessageWork.move, -98, 26, 4, 26, 1, 0, 8);
                    ttlMessageWork.field_c = 0;
                    ttlMessageWork.field_60 = 0;
                    memset(ttlMessageWork.ttlStrWork, -1, sizeof(ttlMessageWork.ttlStrWork));
                } else {
                    s16 code;
                    char *dst;

                    if (ttlMessageWork.field_c == 0) {
                        ttlMessageWork.field_c = 1;
                    }
                    code = ttlMessageCharTable[ttlMessageWork.field_44][ttlMessageWork.field_46 + 1];
                    dst = &ttlMessageWork.ttlStrWork[ttlMessageWork.field_60 * 2];
                    dst[1] = code;
                    ttlMessageWork.field_60++;
                    dst[0] = code >> 8;
                }
            } else if (ttlMessageWork.cursorIdx >= 0) {
                if ((u32)(ttlMessageWork.cursorIdx - 4) <= 9) {
                    if (ttlMessageWork.field_10 == 1) {
                        ttlMessageUpdateInputInit();
                        ttlMessageWork.field_10 = 0;
                        menuMoveStart(&ttlMessageWork.move, -98, 26, 4, 26, 1, 0, 8);
                        ttlMessageWork.field_c = 0;
                        ttlMessageWork.field_60 = 0;
                        memset(ttlMessageWork.ttlStrWork, -1, sizeof(ttlMessageWork.ttlStrWork));
                    } else {
                        s16 code;
                        char *dst;

                        if (ttlMessageWork.field_c == 0) {
                            ttlMessageWork.field_c = 1;
                        }
                        code = ttlMessageCharTable[ttlMessageWork.field_44][ttlMessageWork.field_46 + 1];
                        dst = &ttlMessageWork.ttlStrWork[ttlMessageWork.field_60 * 2];
                        dst[1] = code;
                        ttlMessageWork.field_60++;
                        dst[0] = code >> 8;
                    }
                }
            }
        }
    } else if (sysPadCheckTrigger(0x8000)) {
        if (ttlMessageWork.field_34) {
            s32 editing = ttlMessageWork.field_c;

            if (editing == 1) {
                ttlMessageWork_t *work = &ttlMessageWork;
                menuMove_t *move = &work->move;

                sndPlaySe(0, 0);
                work->field_10 = editing;
                work->field_48 = 0;
                work->field_4a = 0;
                ttlTextListBuild();
                ttlMessageCheckFieldFilled();
            advanceListMove:
                if (menuMoveUpdate(0, move)) {
                    v = ++work->field_5c;
                    if (v == 32) {
                        v = 0;
                        work->field_5c = 0;
                    }
                    if (v < 8) {
                        work->field_5e = 0;
                    } else if (v < 16) {
                        work->field_5e = 1;
                    } else if (v < 24) {
                        work->field_5e = 0;
                    } else if (v < 32) {
                        work->field_5e = -1;
                    }
                    sysWaitFrame(0);
                    goto advanceListMove;
                }
            }
        }
    } else if (sysPadCheckTriggerBits(0x100)) {
        if (ttlMessageWork.field_30) {
            if (ttlBufTimer > 0) {
                ttlMessageWork.field_58 = 0;
                ttlMessageWork.text = qstGetTextBuf(--ttlBufTimer);
                sndPlaySe(0, 0);
            } else {
                sndPlaySe(0, 4);
            }
        }
    } else if (sysPadCheckTriggerBits(0x200)) {
        /* next page only when the current text is not blank (0xFFFF end, 0x8140 space) */
        if (ttlMessageWork.field_30) {
            if (ttlMessageWork.cursorIdx == 0) {
                if (ttlMessageWork.cursorSub >= 0) {
                    if (ttlMessageWork.cursorSub < 2) {
                        p = (u8 *)ttlMessageWork.ttlCursorBuf;
                        c = (p[0] << 8) + p[1];
                        if (c == -1) {
                            goto blank;
                        }
                        if (c == (s16)0x8140) {
                            do {
                                p += 2;
                                c = (p[0] << 8) + p[1];
                                if (c == -1) {
                                    sndPlaySe(0, 4);
                                    goto updateAnimation;
                                }
                            } while (c == (s16)0x8140);
                        }
                        p = (u8 *)ttlMessageWork.ttlCancelBuf;
                        c = (p[0] << 8) + p[1];
                        if (c == -1) {
                            goto blank;
                        }
                        if (c == (s16)0x8140) {
                            do {
                                p += 2;
                                c = (p[0] << 8) + p[1];
                                if (c == -1) {
                                    sndPlaySe(0, 4);
                                    goto updateAnimation;
                                }
                            } while (c == (s16)0x8140);
                        }
                    } else if (ttlMessageWork.cursorSub == 2) {
                        p = (u8 *)ttlMessageWork.ttlConfirmBuf;
                        c = (p[0] << 8) + p[1];
                        if (c == -1) {
                            goto blank;
                        }
                        if (c == (s16)0x8140) {
                            do {
                                p += 2;
                                c = (p[0] << 8) + p[1];
                                if (c == -1) {
                                    goto blank;
                                }
                            } while (c == (s16)0x8140);
                        }
                    }
                }
            } else if (ttlMessageWork.cursorIdx >= 0) {
                if ((u32)(ttlMessageWork.cursorIdx - 4) <= 9) {
                    p = ttlMessageWork.text;
                    c = (p[0] << 8) + p[1];
                    while (c != -1) {
                        if (c != (s16)0x8140) {
                            goto nextPage;
                        }
                        p += 2;
                        c = (p[0] << 8) + p[1];
                    }
                    goto blank;
                }
            }
        nextPage:
            if (++ttlBufTimer < 8) {
                ttlMessageWork.field_58 = 0;
                ttlMessageWork.text = qstGetTextBuf(ttlBufTimer);
                sndPlaySe(0, 0);
            } else {
                ttlBufTimer = 7;
                sndPlaySe(0, 4);
            }
            goto updateAnimation;
        blank:
            sndPlaySe(0, 4);
        }
    } else if (sysPadCheckTrigger(8)) {
        if (ttlMessageWork.field_c == 1 && ttlMessageWork.field_2c == 1) {
            ttlMessageUpdateInputInit();
            sndPlaySe(0, 0);
            ttlMessageWork.field_c = 0;
            ttlMessageWork.field_60 = 0;
            memset(ttlMessageWork.ttlStrWork, -1, sizeof(ttlMessageWork.ttlStrWork));
        } else {
            ttlNameEntryConfirm();
        }
    } else if (sysPadCheckTrigger(1)) {
        if (ttlMessageWork.field_28) {
            s32 answer;

            menuDialogInitYesNo(0);
            answer = menuDialogRunYesNo(&ttlYesNoTitleTable, &ttlYesNoChoiceTable, 0);
            if (answer == 1) {
                if (ttlMessageWork.cursorIdx != 0) {
                    if (ttlMessageWork.cursorIdx >= 4 && ttlMessageWork.cursorIdx <= 13) {
                        ttlMessageResult = 1;
                        ttlMessageWork.state = 1;
                    }
                } else if (ttlMessageWork.cursorSub >= 0) {
                    if (ttlMessageWork.cursorSub < 2) {
                        ttlMessageWork.field_58 = 0;
                        memset(ttlMessageWork.ttlCursorBuf, -1, sizeof(ttlMessageWork.ttlCursorBuf));
                        memset(ttlMessageWork.ttlCancelBuf, -1, sizeof(ttlMessageWork.ttlCancelBuf));
                        ttlMessageWork.ttlCursorBuf[0] = 0x0A;
                        ttlMessageWork.ttlCursorBuf[1] = 0x7C;
                        ttlMessageWork.ttlCursorKeyFlag = 0x0F;
                        ttlMessageWork.ttlCursorCodeFlag = 0xE8;
                        ttlMessageWork.ttlCancelBuf[0] = 0x0C;
                        ttlMessageWork.ttlCancelBuf[1] = 0xC2;
                        ttlMessageWork.ttlCancelKeyFlag = 0x09;
                        ttlMessageWork.ttlCancelCodeFlag = 0x86;
                        ttlMessageWork.mode = 3;
                        ttlMessageWork.cursorSub = 0;
                    } else if (ttlMessageWork.cursorSub == 2) {
                        ttlMessageWork.field_58 = 0;
                        memset(ttlMessageWork.ttlConfirmBuf, -1, sizeof(ttlMessageWork.ttlConfirmBuf));
                        ttlMessageWork.mode = 3;
                        ttlMessageWork.ttlConfirmBuf[1] = -0x62;
                        ttlMessageWork.ttlConfirmCodeFlag = 0xA2;
                        ttlMessageWork.field_93 = 0x3F;
                        ttlMessageWork.field_95 = 0x61;
                        ttlMessageWork.field_96 = answer;
                        ttlMessageWork.field_97 = 0x71;
                        ttlMessageWork.ttlConfirmBuf[0] = answer;
                        ttlMessageWork.ttlConfirmKeyFlag = answer;
                        ttlMessageWork.field_92 = answer;
                        ttlMessageWork.field_94 = answer;
                        ttlMessageWork.cursorSub = 0;
                    }
                }
            }
        }
    } else if (sysPadCheckRepeat(0x10) && ttlMessageWork.field_10 == 1) {
        /* name list: previous entry */
        if (ttlMessageWork.sysTaskBuf > 0 && ttlMessageWork.sysTaskCount == 0) {
            ttlMessageWork.sysTaskBuf--;
            goto prevSe;
        }
        ttlMessageWork.sysTaskCount = ttlMessageWork.sysTaskCount - 1;
        if (ttlMessageWork.sysTaskCount < 0) {
            if (ttlMessageWork.field_1c0 >= 5) {
                if (menuGetCursorRepeat()) {
                    ttlMessageWork.sysTaskCount = 0;
                    goto prevPick;
                }
                ttlMessageWork.sysTaskCount = 4;
                ttlMessageWork.sysTaskBuf = ttlMessageWork.field_1c0 - 5;
            } else {
                if (menuGetCursorRepeat()) {
                    ttlMessageWork.sysTaskCount = 0;
                    goto prevPick;
                }
                ttlMessageWork.sysTaskBuf = 0;
                ttlMessageWork.sysTaskCount = ttlMessageWork.field_1c0 - 1;
            }
        }
    prevSe:
        sndPlaySe(0, 2);
    prevPick:
        menuSetCursorRepeat(1);
        memcpy(ttlMessageWork.ttlStrWork,
               ttlMessageWork.sysTaskWork.tasks[ttlMessageWork.sysTaskCount + ttlMessageWork.sysTaskBuf].buf, 14);
        ttlMessageWork.field_60 = menuGetStrLen((u8 *)ttlMessageWork.ttlStrWork) / 2;
    } else if (sysPadGetRepeatBits(0x10) && ttlMessageWork.field_10 == 0) {
        if ((s16)(ttlMessageWork.field_44 % 7) != 0) {
            ttlMessageWork.field_44--;
            sndPlaySe(0, 2);
        } else if (!menuGetCursorRepeat()) {
            ttlMessageWork.field_44 += 6;
            sndPlaySe(0, 2);
        }
        menuSetCursorRepeat(1);
    } else if (sysPadCheckRepeat(0x40) && ttlMessageWork.field_10 == 1) {
        /* name list: next entry */
        if (++ttlMessageWork.sysTaskCount >= ttlMessageWork.field_1c0) {
            if (menuGetCursorRepeat()) {
                ttlMessageWork.sysTaskCount = ttlMessageWork.field_1c0 - 1;
                goto listPick;
            }
            ttlMessageWork.sysTaskBuf = 0;
            ttlMessageWork.sysTaskCount = 0;
        } else if (ttlMessageWork.sysTaskCount >= 5) {
            ttlMessageWork.sysTaskCount = 4;
            if (ttlMessageWork.field_1c0 >= 6) {
                if (ttlMessageWork.sysTaskBuf + 5 >= ttlMessageWork.field_1c0) {
                    if (menuGetCursorRepeat()) {
                        goto listPick;
                    }
                    ttlMessageWork.sysTaskCount = 0;
                    ttlMessageWork.sysTaskBuf = 0;
                } else {
                    ttlMessageWork.sysTaskBuf++;
                }
            }
        }
        sndPlaySe(0, 2);
    listPick:
        menuSetCursorRepeat(1);
        memcpy(ttlMessageWork.ttlStrWork,
               ttlMessageWork.sysTaskWork.tasks[ttlMessageWork.sysTaskCount + ttlMessageWork.sysTaskBuf].buf, 14);
        ttlMessageWork.field_60 = menuGetStrLen((u8 *)ttlMessageWork.ttlStrWork) / 2;
    } else if (sysPadGetRepeatBits(0x40) && ttlMessageWork.field_10 == 0) {
        if ((s16)(ttlMessageWork.field_44 % 7) == 6) {
            if (!menuGetCursorRepeat()) {
                sndPlaySe(0, 2);
                ttlMessageWork.field_44 -= 6;
            }
        } else {
            sndPlaySe(0, 2);
            ttlMessageWork.field_44++;
        }
        menuSetCursorRepeat(1);
    } else if (sysPadCheckRepeat(0x80) && ttlMessageWork.field_10 == 1) {
        if (menuListMovePage(5, ttlMessageWork.field_1c0, &ttlMessageWork.sysTaskCount,
                             &ttlMessageWork.sysTaskBuf, 0) == 1) {
            sndPlaySe(0, 2);
            memcpy(ttlMessageWork.ttlStrWork,
                   ttlMessageWork.sysTaskWork.tasks[ttlMessageWork.sysTaskCount + ttlMessageWork.sysTaskBuf].buf, 14);
            ttlMessageWork.field_60 = menuGetStrLen((u8 *)ttlMessageWork.ttlStrWork) / 2;
        }
    } else if (sysPadGetRepeatBits(0x80) && ttlMessageWork.field_10 == 0) {
        if (--ttlMessageWork.field_46 < 0) {
            if (ttlMessageWork.field_44 >= 7) {
                sndPlaySe(0, 2);
                ttlMessageWork.field_46 = 4;
                ttlMessageWork.field_44 -= 7;
            } else if (menuGetCursorRepeat()) {
                ttlMessageWork.field_46 = 0;
            } else {
                sndPlaySe(0, 2);
                ttlMessageWork.field_46 = 4;
                ttlMessageWork.field_44 += 21;
            }
        } else {
            sndPlaySe(0, 2);
        }
        menuSetCursorRepeat(1);
    } else if (sysPadCheckRepeat(0x20) && ttlMessageWork.field_10 == 1) {
        if (menuListMovePage(5, ttlMessageWork.field_1c0, &ttlMessageWork.sysTaskCount,
                             &ttlMessageWork.sysTaskBuf, 1) == 1) {
            sndPlaySe(0, 2);
            memcpy(ttlMessageWork.ttlStrWork,
                   ttlMessageWork.sysTaskWork.tasks[ttlMessageWork.sysTaskCount + ttlMessageWork.sysTaskBuf].buf, 14);
            ttlMessageWork.field_60 = menuGetStrLen((u8 *)ttlMessageWork.ttlStrWork) / 2;
        }
    } else if (sysPadGetRepeatBits(0x20) && ttlMessageWork.field_10 == 0) {
        if (++ttlMessageWork.field_46 >= 5) {
            if (ttlMessageWork.field_44 < 21) {
                ttlMessageWork.field_44 += 7;
                ttlMessageWork.field_46 = 0;
                sndPlaySe(0, 2);
            } else if (menuGetCursorRepeat()) {
                ttlMessageWork.field_46 = 4;
            } else {
                ttlMessageWork.field_44 -= 21;
                ttlMessageWork.field_46 = 0;
                sndPlaySe(0, 2);
            }
        } else {
            sndPlaySe(0, 2);
        }
        menuSetCursorRepeat(1);
    } else {
        ttlStepCount[0] = 0;
        menuUpdateCursorRepeat();
    }

updateAnimation:
    if (ttlMessageWork.field_54 == 1 && ttlMessageWork.field_10 != 1 &&
        !menuRunFlashSyncUpdate(&ttlMessageWork.field_4c, &ttlMessageWork.field_50)) {
        ttlMessageWork.field_50 = 0;
        ttlMessageWork.field_54 = 0;
        ttlMessageWork.field_4c.anim = 0;
    }
    if (ttlMessageWork.field_10 == 0) {
        v = ++ttlMessageWork.field_48;
        if (ttlMessageWork.field_48 == 40) {
            v = 0;
            ttlMessageWork.field_48 = 0;
        }
        if (v < 10) {
            ttlMessageWork.field_4a = 0;
        } else if (v >= 20) {
            if (v < 30) {
                ttlMessageWork.field_4a = 2;
            } else if (v < 40) {
                goto setKeyPhaseOne;
            }
        } else {
        setKeyPhaseOne:
            ttlMessageWork.field_4a = 1;
        }
    }
    v = ++ttlMessageWork.field_5c;
    if (ttlMessageWork.field_5c == 32) {
        v = 0;
        ttlMessageWork.field_5c = 0;
    }
    if (v >= 8) {
        if (v < 16) {
            ttlMessageWork.field_5e = 1;
        } else {
            if (v < 24) {
                ttlMessageWork.field_5e = 0;
                return;
            }
            if (v < 32) {
                ttlMessageWork.field_5e = -1;
            }
        }
    } else {
        ttlMessageWork.field_5e = 0;
    }
}
#else
INCLUDE_ASM(ttlMessageUpdateInput);
#endif

#ifdef NON_MATCHING
/* 635 of 606 words differ: nonmatch 642 of 606 words (26 reg-only), frame 304 vs retail 288; compiles from Hex-Rays gotos against exported ttlMessageWork_t, untuned (over 150 words, more than 30% off) */
void ttlMessageEnd(void)
{
  menuStaffCreditWork_t *v0;
  s32 v1;
  s32 v2;
  s32 v3;
  s32 v4;
  s32 v5;
  s32 v6;
  u32 *text;
  u32 *v8;
  u32 *v9;
  u32 v10;
  u32 v11;
  u32 v12;
  s32 v13;
  u32 *v14;
  u32 v15;
  u32 i;
  u32 *TextBuf;
  u32 *v18;
  u32 *v19;
  u32 v20;
  u32 v21;
  u32 v22;
  s32 v23;
  s32 v24;
  u8 *v25;
  s32 v26;
  u8 *v27;
  u8 *v28;
  s32 v29;
  s32 v30;
  u32 v31;
  u32 v32;
  u32 v33;
  u32 *v34;
  u32 *v35;
  u32 v36;
  u32 v37;
  u32 v38;
  s32 v39;
  s32 v40;
  u32 *v41;
  u32 *v42;
  u32 v43;
  u32 v44;
  u32 v45;
  s32 v46;
  s32 v47;
  u8 *v48;
  s32 v49;
  u8 *v50;
  u8 *v51;
  s32 v52;
  s32 v53;
  u32 v54;
  u32 v55;
  u32 v56;
  s32 v57;
  u8 *v58;
  s32 v59;
  u8 *v60;
  s32 v61;
  u32 *v62;
  u32 *v63;
  u32 *v64;
  u32 v65;
  u32 v66;
  u32 v67;
  s32 v68;
  s32 v69;
  u8 *v70;
  s32 v71;
  u8 *v72;
  u8 *v73;
  s32 v74;
  s32 v75;
  u32 v76;
  u32 v77;
  u32 v78;
  u32 *v79;
  u32 *v80;
  u32 v81;
  u32 v82;
  u32 v83;
  u32 v84;
  u32 v85;
  u32 v86;
  s32 v87;
  u8 *v88;
  s32 v89;
  u8 *v90;
  s32 v91;
  s32 v92;
  s32 v93;
  s32 v94;
  u8 *v95;
  s32 v96;
  u8 *v97;
  s32 v98;
  u8 v99[256];

  if ( !ttlMessageWork.cursorIdx )
  {
    ttlMessageWork.field_2c = 1;
    ttlMessageWork.field_3c = 1;
  }
  while ( menuUpdateBarMoves() )
    sysWaitFrame(0);
  ttlMessageUpdateInput();
  while ( ttlMessageWork.state != 1 )
  {
    sysWaitFrame(0);
    ttlMessageUpdateInput();
  }
  drawFadeOutBlack(16);
  drawFadeWait();
  if ( !ttlDoneFlag )
    goto LABEL_8;
  text = (u32 *)ttlMessageWork.text;
  v8 = (u32 *)v99;
  v9 = (u32 *)(ttlMessageWork.text + 256);
  if ( ((s32)ttlMessageWork.text & 3) != 0 )
  {
    do
    {
      v31 = text[1];
      v32 = text[2];
      v33 = text[3];
      *v8 = *text;
      v34 = text + 4;
      v8[1] = v31;
      v35 = v8 + 4;
      *(v35 - 2) = v32;
      *(v35 - 1) = v33;
      if ( v34 == v9 )
        break;
      v36 = v34[1];
      v37 = v34[2];
      v38 = v34[3];
      *v35 = *v34;
      text = v34 + 4;
      v35[1] = v36;
      v8 = v35 + 4;
      *(v8 - 2) = v37;
      *(v8 - 1) = v38;
    }
    while ( text != v9 );
  }
  else
  {
    do
    {
      v10 = text[1];
      v11 = text[2];
      v12 = text[3];
      *v8 = *text;
      text += 4;
      v8 += 4;
      *(v8 - 3) = v10;
      *(v8 - 2) = v11;
      *(v8 - 1) = v12;
    }
    while ( text != v9 );
  }
  if ( (u16)ttlMessageWork.cursorIdx >= 0xDu )
  {
    ttlDoneFlag = 0;
    goto LABEL_8;
  }
  v13 = 1 << ttlMessageWork.cursorIdx;
  if ( ((1 << ttlMessageWork.cursorIdx) & 0xC0) != 0 )
  {
    v14 = (u32 *)ttlMessageWork.text;
    v41 = (u32 *)v99;
    v42 = (u32 *)(ttlMessageWork.text + 256);
    if ( ((s32)ttlMessageWork.text & 3) != 0 )
    {
      do
      {
        v54 = v14[1];
        v55 = v14[2];
        v56 = v14[3];
        *v41 = *v14;
        v14 += 4;
        v41[1] = v54;
        v41 += 4;
        *(v41 - 2) = v55;
        *(v41 - 1) = v56;
      }
      while ( v14 != v42 );
      v46 = 0;
    }
    else
    {
      do
      {
        v43 = v14[1];
        v44 = v14[2];
        v45 = v14[3];
        *v41 = *v14;
        v14 += 4;
        v41 += 4;
        *(v41 - 3) = v43;
        *(v41 - 2) = v44;
        *(v41 - 1) = v45;
      }
      while ( v14 != v42 );
      v46 = 0;
    }
    v47 = 0;
    v48 = v99;
    v49 = 1;
    while ( 1 )
    {
      v53 = *v48;
      if ( v53 == 255 && v48[1] == 255 )
      {
        ttlMessageWork.text[2 * v47] = -1;
        ttlMessageWork.text[2 * v47 + 1] = v99[v49];
        ttlDoneFlag = 0;
        goto LABEL_8;
      }
      if ( v46 == 20 * (v46 / 20) )
      {
        if ( v46 )
        {
          v51 = &ttlMessageWork.text[2 * v47];
          v52 = 2 * v47;
          if ( *(v51 - 2) == 129 )
          {
            v57 = 2 * v47 - 2;
            v58 = &ttlMessageWork.text[2 * v47];
            if ( *(v51 - 1) == 64 )
            {
              while ( 1 )
              {
                v59 = *(v58 - 4);
                v60 = v58;
                --v47;
                v58 -= 2;
                v61 = v57;
                v52 = v57;
                if ( v59 != 129 )
                  break;
                v57 -= 2;
                if ( *(v60 - 3) != 64 )
                {
                  v51 = &ttlMessageWork.text[v61];
                  goto LABEL_49;
                }
              }
              v51 = &ttlMessageWork.text[v57];
            }
          }
LABEL_49:
          *v51 = -1;
          ++v47;
          ttlMessageWork.text[v52 + 1] = 3;
          ttlMessageWork.text[2 * v47] = *v48;
          ttlMessageWork.text[2 * v47 + 1] = v48[1];
          goto LABEL_50;
        }
        v50 = ttlMessageWork.text;
      }
      else
      {
        v50 = ttlMessageWork.text;
      }
      v50[2 * v47] = v53;
      ttlMessageWork.text[2 * v47 + 1] = v48[1];
LABEL_50:
      ++v46;
      ++v47;
      v48 += 2;
      v49 += 2;
      if ( v46 == 128 )
        goto LABEL_41;
    }
  }
  if ( (v13 & 0x600) == 0 )
  {
    if ( (v13 & 0x1800) == 0 )
    {
      ttlDoneFlag = 0;
      goto LABEL_8;
    }
    v62 = (u32 *)ttlMessageWork.text;
    v63 = (u32 *)v99;
    v64 = (u32 *)(ttlMessageWork.text + 256);
    if ( ((s32)ttlMessageWork.text & 3) != 0 )
    {
      do
      {
        v65 = v62[1];
        v66 = v62[2];
        v67 = v62[3];
        *v63 = *v62;
        v62 += 4;
        v63[1] = v65;
        v63 += 4;
        *(v63 - 2) = v66;
        *(v63 - 1) = v67;
      }
      while ( v62 != v64 );
      v68 = 0;
    }
    else
    {
      do
      {
        v84 = v62[1];
        v85 = v62[2];
        v86 = v62[3];
        *v63 = *v62;
        v62 += 4;
        v63 += 4;
        *(v63 - 3) = v84;
        *(v63 - 2) = v85;
        *(v63 - 1) = v86;
      }
      while ( v62 != v64 );
      v68 = 0;
    }
    v69 = 0;
    v70 = v99;
    v71 = 0;
    while ( 1 )
    {
      v75 = *v70;
      if ( v75 == 255 && v70[1] == 255 )
      {
        if ( v68 )
        {
          v92 = 2 * v69;
          ttlMessageWork.text[2 * v69] = -1;
          v93 = 2 * (v69 + 1);
          v69 += 2;
          ttlMessageWork.text[v92 + 1] = -3;
          ttlMessageWork.text[v93] = -1;
          ttlMessageWork.text[v93 + 1] = -2;
        }
        ttlMessageWork.text[2 * v69] = v99[v71];
        ttlMessageWork.text[2 * v69 + 1] = v99[v71 + 1];
LABEL_91:
        ttlMessageWork.field_58 = 0;
        ttlDoneFlag = 0;
        goto LABEL_8;
      }
      if ( v68 == 26 * (v68 / 26) )
      {
        if ( v68 )
        {
          v73 = &ttlMessageWork.text[2 * v69];
          v74 = 2 * v69;
          if ( *(v73 - 2) == 129 )
          {
            v94 = 2 * v69 - 2;
            v95 = &ttlMessageWork.text[2 * v69];
            if ( *(v73 - 1) == 64 )
            {
              while ( 1 )
              {
                v96 = *(v95 - 4);
                v97 = v95;
                --v69;
                v95 -= 2;
                v98 = v94;
                v74 = v94;
                if ( v96 != 129 )
                  break;
                v94 -= 2;
                if ( *(v97 - 3) != 64 )
                {
                  v73 = &ttlMessageWork.text[v98];
                  goto LABEL_72;
                }
              }
              v73 = &ttlMessageWork.text[v94];
            }
          }
LABEL_72:
          *v73 = -1;
          ++v69;
          ttlMessageWork.text[v74 + 1] = 3;
          ttlMessageWork.text[2 * v69] = *v70;
          ttlMessageWork.text[2 * v69 + 1] = v70[1];
          goto LABEL_73;
        }
        v72 = ttlMessageWork.text;
      }
      else
      {
        v72 = ttlMessageWork.text;
      }
      v72[2 * v69] = v75;
      ttlMessageWork.text[2 * v69 + 1] = v70[1];
LABEL_73:
      ++v68;
      ++v69;
      v70 += 2;
      v71 += 2;
      if ( v68 == 128 )
        goto LABEL_91;
    }
  }
  v15 = ttlBufTimer;
  for ( i = 0; i != 8; ++i )
  {
    TextBuf = (u32 *)qstGetTextBuf(i);
    ttlMessageWork.text = (u8 *)TextBuf;
    v18 = (u32 *)v99;
    v19 = TextBuf + 64;
    if ( ((u8)TextBuf & 3) != 0 )
    {
      do
      {
        v20 = TextBuf[1];
        v21 = TextBuf[2];
        v22 = TextBuf[3];
        *v18 = *TextBuf;
        TextBuf += 4;
        v18[1] = v20;
        v18 += 4;
        *(v18 - 2) = v21;
        *(v18 - 1) = v22;
      }
      while ( TextBuf != v19 );
    }
    else
    {
      while ( 1 )
      {
        v76 = TextBuf[1];
        v77 = TextBuf[2];
        v78 = TextBuf[3];
        *v18 = *TextBuf;
        v79 = TextBuf + 4;
        v80 = v18 + 4;
        *(v80 - 3) = v76;
        *(v80 - 2) = v77;
        *(v80 - 1) = v78;
        if ( v79 == v19 )
          break;
        v81 = v79[1];
        v82 = v79[2];
        v83 = v79[3];
        *v80 = *v79;
        TextBuf = v79 + 4;
        v18 = v80 + 4;
        *(v18 - 3) = v81;
        *(v18 - 2) = v82;
        *(v18 - 1) = v83;
        if ( TextBuf == v19 )
        {
          v23 = 0;
          goto LABEL_22;
        }
      }
    }
    v23 = 0;
LABEL_22:
    v24 = 0;
    v25 = v99;
    v26 = 0;
    while ( 1 )
    {
      v30 = *v25;
      if ( v30 == 255 && v25[1] == 255 )
        break;
      if ( v23 == 26 * (v23 / 26) )
      {
        if ( v23 )
        {
          v28 = &ttlMessageWork.text[2 * v24];
          v29 = 2 * v24;
          if ( *(v28 - 2) == 129 )
          {
            v87 = 2 * v24 - 2;
            v88 = &ttlMessageWork.text[2 * v24];
            if ( *(v28 - 1) == 64 )
            {
              while ( 1 )
              {
                v89 = *(v88 - 4);
                v90 = v88;
                --v24;
                v88 -= 2;
                v91 = v87;
                v29 = v87;
                if ( v89 != 129 )
                  break;
                v87 -= 2;
                if ( *(v90 - 3) != 64 )
                {
                  v28 = &ttlMessageWork.text[v91];
                  goto LABEL_26;
                }
              }
              v28 = &ttlMessageWork.text[v87];
            }
          }
LABEL_26:
          *v28 = -1;
          ++v24;
          ttlMessageWork.text[v29 + 1] = 3;
          ttlMessageWork.text[2 * v24] = *v25;
          ttlMessageWork.text[2 * v24 + 1] = v25[1];
          goto LABEL_27;
        }
        v27 = ttlMessageWork.text;
      }
      else
      {
        v27 = ttlMessageWork.text;
      }
      v27[2 * v24] = v30;
      ttlMessageWork.text[2 * v24 + 1] = v25[1];
LABEL_27:
      ++v23;
      ++v24;
      v25 += 2;
      v26 += 2;
      if ( v23 == 128 )
        goto LABEL_39;
    }
    if ( v23 )
    {
      v39 = 2 * v24;
      ttlMessageWork.text[2 * v24] = -1;
      v40 = 2 * (v24 + 1);
      v24 += 2;
      ttlMessageWork.text[v39 + 1] = -3;
      ttlMessageWork.text[v40] = -1;
      ttlMessageWork.text[v40 + 1] = -2;
    }
    ttlMessageWork.text[2 * v24] = v99[v26];
    ttlMessageWork.text[2 * v24 + 1] = v99[v26 + 1];
LABEL_39:
    ;
  }
  ttlMessageWork.field_58 = 0;
  ttlBufTimer = v15;
  ttlMessageWork.text = qstGetTextBuf(v15);
LABEL_41:
  ttlDoneFlag = 0;
LABEL_8:
  sysMemFree(ttlMessageWork.textData);
  if ( !ttlMessageWork.savedBgOn )
    menuSetBgOn(0);
  menuSetPartyMoveStatusMode(ttlMessageWork.savedPartyMoveState);
  memset(&ttlMessageWork, 0, sizeof(ttlMessageWork));
  drawFadeInBlack(16);
  drawFadeWait();
}
#else
INCLUDE_ASM(ttlMessageEnd);
#endif

INCLUDE_ASM(ttlMessageRun);
INCLUDE_ASM(ttlRunMessageFaded);

s32 ttlNameEntryRun(void)
{
    drawFadeOutBlack(16);
    drawFadeWait();
    ttlMessageInit(0, NULL);
    drawFadeInBlack(16);
    drawFadeWait();
    ttlMessageEnd();
    return ttlMessageResult;
}

#ifdef NON_MATCHING
/* Dispatch layout, loop scheduling and register allocation (2434 words differ; 5-word size difference) */
void ttlMessageDraw(void)
{
    union {
        s32 value;
        char bytes[4];
    } keyText;
    char markedText[256];
    char lines[4][64];
    char listText[256];
    s32 keyboardX;
    u16 rowX;
    s32 buttonX;
    s16 panelX, panelY;
    s32 y, col, row, i;
    s32 lineFirst, lineY;
    s16 highlightX, highlightY, highlightWidth, textX, textY, charWidth;
    u32 alpha, frameAlpha, selectedColor, listColor, frameColor;
    s32 marker;
    char *title;
    s32 cursor;
    u16 (*table)[6];

    if (ttlMessageWork.field_8 == 0)
        return;

    if (ttlMessageInitFlagB[0] == 1)
        menuDialogDrawMessage(0xC);
    else
        menuDialogDraw(0xC);
    memset(lines[0], 0xFF, sizeof(lines[0]));
    memset(lines[1], 0xFF, sizeof(lines[1]));
    memset(lines[2], 0xFF, sizeof(lines[2]));
    memset(lines[3], 0xFF, sizeof(lines[3]));
    keyText.value = ttlMessageDrawValueB[0];

    if (ttlMessageWork.cursorIdx == 0)
        drawCmdCreateSpriteDstAlpha(0xD7, 0x2D, -1, 0.0f, 0.0f, 256.0f, 256.0f, 224.0f, 16.0f);

    cursor = ttlMessageWork.cursorIdx;
    if (cursor == 0) goto drawHelp;
    if (cursor == 4) goto drawHelp;
    if (cursor == 5) goto drawHelp;
    if (cursor == 6) goto drawHelp;
    if (cursor == 7) goto drawHelp;
    if (cursor == 8) goto drawHelp;
    if (cursor == 13) goto drawHelp;
    if (cursor == 10) goto drawPagedHelp;
    if (cursor == 12) goto drawHelp;
    if (cursor == 9) goto drawPagedHelp;
    if (cursor != 11) goto drawHeader;

drawHelp:
    menuDrawHelpBarArg24(ttlMessageHelpLabel, 0, 0, NULL, -8, 0, 1);
    if (ttlMessageWork.field_14 != 0)
        goto drawDisabledPrompt;
    if (ttlMessageWork.field_c == 1)
        ttlMessageDrawPrompts(3);
    else
        ttlMessageDrawPrompts(1);
    goto drawHeader;

drawPagedHelp:
    menuDrawHelpBarArg24(ttlMessageHelpLabel, 0, 0, NULL, -8, 0, 1);
    if (ttlMessageWork.field_14 != 0)
        goto drawDisabledPrompt;
    if (ttlMessageWork.field_c == 1)
        ttlMessageDrawPrompts(4);
    else
        ttlMessageDrawPrompts(2);
    goto drawHeader;

drawDisabledPrompt:
    ttlMessageDrawPrompts(0);
drawHeader:
    menuDrawRect(0x2B, 0x72, 0x23, 0xFC, 4, 0x7F000000, 0x7F0000FF, 0x7F000000, 0x7F0000FF);
    menuDrawRect(0x2C, 0x72, 0x27, 0xFC, 0xA, 0x7F000000, 0x7F000000, 0x7F000000, 0x7F000000);
    menuDrawRect(0x2B, 0x72, 0x31, 0xFC, 4, 0x7F0000FF, 0x7F000000, 0x7F0000FF, 0x7F000000);
    cursor = ttlMessageWork.cursorIdx;
    if (cursor == 0) {
        s32 sub = ttlMessageWork.cursorSub;
        if (sub != 1) {
            if (sub != 2) {
                if (sub != 0)
                    goto drawInput;
                i = 0x10;
            } else {
                i = 0x12;
            }
        } else {
            i = 0x11;
        }
        title = datGetName(0x15, i);
        menuStrCat((u8 *)listText, (u8 *)title, (u8 *)datGetName(0x15, 0x14));
        title = listText;
    } else {
        if (cursor == 4) {
            title = datGetName(0x15, 0x1C);
        } else if (cursor == 5) {
            title = datGetName(0x15, 0x1D);
        } else if (cursor == 6) {
            title = datGetName(0x15, 0x1E);
        } else if (cursor == 7) {
            title = datGetName(0x15, 0x1F);
        } else if (cursor == 8 || cursor == 13) {
            title = datGetName(0x15, 0x21);
        } else {
            if (cursor == 10) goto drawTabs;
            if (cursor == 12) goto drawMessageTitle;
            if (cursor == 9) goto drawTabs;
            if (cursor != 11) goto drawInput;
            goto drawMessageTitle;

        drawTabs:
            drawCmdCreateSprite(0xEC, 0x20, 0xCCFFFFFF, 0.0f, 0.0f, 64.0f, 16.0f, 377.0f, 37.0f);
            drawCmdCreateSprite(0xEC, 0x1F, -1, 64.0f, 0.0f, 40.0f, 16.0f, 390.0f, 37.0f);
            drawCmdCreateSprite(0x2D, 0x1F, 0xFF1010D8, (f32)(ttlBufTimer * 8 + 8), 0.0f, 8.0f, 12.0f, 385.0f, 39.0f);
        drawMessageTitle:
            title = datGetName(0x15, 0x1B);
        }
    }
    fontDrawStrCenter(title, 0xF0, 0x24, 0xE, 0xE, 0x2A, 0xFF322DE9, -1, 0xFF);

drawInput:
    /* Draw the name or message being edited above the on-screen keyboard. */
    cursor = ttlMessageWork.cursorIdx;
    if (cursor == 0) {
        if ((u16)ttlMessageWork.cursorSub < 2) {
            ttlDrawNameBar(0xAF, 0x81);
            ttlDrawNameSlots(0, 3, 0xB2);
            ttlDrawNameSlots(3, 6, 0xFA);
            fontDrawMesStr(ttlMessageWork.ttlCursorBuf, 0xB2, 0x59, 0x12, 0xE, 0x2A, 0xFF322DE9, -1, 0xFF);
            fontDrawMesStr(ttlMessageWork.ttlCancelBuf, 0xFA, 0x59, 0x12, 0xE, 0x2A, 0xFF322DE9, -1, 0xFF);
            if (ttlMessageWork.field_60 > 0) {
                if (ttlMessageWork.field_58 < 3) {
                    marker = 3 - ttlMessageWork.field_58;
                    highlightX = ttlMessageWork.field_58 * 0x12 + 0xB1;
                } else {
                    marker = 6 - ttlMessageWork.field_58;
                    highlightX = ttlMessageWork.field_58 * 0x12 + 0xC3;
                }
                ttlCopyMarkedText(markedText, ttlMessageWork.ttlStrWork, 7, marker);
                menuDrawRect(0x29, highlightX, 0x59, ttlMessageWork.field_60 * 0x12, 0x10, 0xFF27E072, 0xFF27E072, 0xFF27E072, 0xFF27E072);
                textX = highlightX + 1;
                textY = 0x59;
                charWidth = 0x12;
                goto drawPreview;
            }
        } else if (ttlMessageWork.cursorSub == 2) {
            ttlDrawNameBar(0xC1, 0x60);
            ttlDrawNameSlots(0, 5, 0xC4);
            fontDrawMesStr(ttlMessageWork.ttlConfirmBuf, 0xC4, 0x59, 0x12, 0xE, 0x2A, 0xFF322DE9, -1, 0xFF);
            if (ttlMessageWork.field_60 > 0) {
                highlightX = ttlMessageWork.field_58 * 0x12 + 0xC3;
                ttlCopyMarkedText(markedText, ttlMessageWork.ttlStrWork, 7, 5 - ttlMessageWork.field_58);
                textX = highlightX + 1;
                goto drawNamePreview;
            }
        }
    } else if (cursor == 4) {
        ttlDrawNameBar(0x94, 0xB8);
        ttlDrawNameSlots(0, 0xA, 0x97);
        fontDrawMesStr((char *)ttlMessageWork.text, 0x97, 0x59, 0x12, 0xE, 0x2A, 0xFF322DE9, -1, 0xFF);
        if (ttlMessageWork.field_60 > 0) {
            highlightX = ttlMessageWork.field_58 * 0x12 + 0x96;
            ttlCopyMarkedText(markedText, ttlMessageWork.ttlStrWork, 7, 0xA - ttlMessageWork.field_58);
            textX = highlightX + 1;
            goto drawNamePreview;
        }
    } else if (cursor == 5) {
        ttlDrawNameBar(0x4C, 0x147);
        ttlDrawNameSlots(0, 0x12, 0x4F);
        fontDrawMesStr((char *)ttlMessageWork.text, 0x4F, 0x59, 0x12, 0xE, 0x2A, 0xFF322DE9, -1, 0xFF);
        if (ttlMessageWork.field_60 > 0) {
            highlightX = ttlMessageWork.field_58 * 0x12 + 0x4E;
            ttlCopyMarkedText(markedText, ttlMessageWork.ttlStrWork, 7, 0x12 - ttlMessageWork.field_58);
            textX = highlightX + 1;
            goto drawNamePreview;
        }
    } else if (cursor == 6) {
        menuDrawRect(0x2C, 0x34, 0x4A, 0x178, 0x2D, 0xCC000000, 0xCC000000, 0xCC000000, 0xCC000000);
        ttlDrawTextSlots(0x28, 0x14, 0x65, 0x5E);
        ttlCopyMessageLines(lines, 2, 40);
        for (row = 0, y = 0x4C; y != 0x98; row++, y += 0x13)
            fontDrawMesStr(lines[row], 0x65, y, 0xE, 0xE, 0x2A, 0xFF322DE9, -1, 0xFF);
        if (ttlMessageWork.field_60 > 0) {
            lineFirst = 0;
            lineY = 0;
            if (ttlMessageWork.field_58 >= 0x14) {
                lineFirst = 0x14;
                lineY = 0x13;
            }
            i = ttlMessageWork.field_58 - lineFirst;
            ttlCopyMarkedText(markedText, ttlMessageWork.ttlStrWork, 7, 0x28 - ttlMessageWork.field_58);
            highlightX = i * 0xE + 0x64;
            highlightY = lineY + 0x4D;
            highlightWidth = ttlMessageWork.field_60 * 0xE;
            textX = highlightX + 1;
            textY = lineY + 0x4C;
            goto drawTextPreview;
        }
    } else if (cursor == 7) {
        menuDrawRect(0x2C, 0x34, 0x4A, 0x178, 0x2D, 0xCC000000, 0xCC000000, 0xCC000000, 0xCC000000);
        ttlDrawTextSlots(0x28, 0x14, 0x65, 0x5F);
        ttlCopyMessageLines(lines, 2, 40);
        for (row = 0, y = 0x4D; y != 0x99; row++, y += 0x13)
            fontDrawMesStr(lines[row], 0x65, y, 0xE, 0xE, 0x2A, 0xFF322DE9, -1, 0xFF);
        if (ttlMessageWork.field_60 > 0) {
            lineFirst = 0;
            lineY = 0;
            if (ttlMessageWork.field_58 >= 0x14) {
                lineFirst = 0x14;
                lineY = 0x13;
            }
            highlightX = (ttlMessageWork.field_58 - lineFirst) * 0xE + 0x64;
            ttlCopyMarkedText(markedText, ttlMessageWork.ttlStrWork, 7, 0x28 - ttlMessageWork.field_58);
            highlightY = lineY + 0x4C;
            highlightWidth = ttlMessageWork.field_60 * 0xE;
            textX = highlightX + 1;
            textY = lineY + 0x4D;
            menuDrawRect(0x29, highlightX, highlightY, highlightWidth, 0x10, 0xFF27E072, 0xFF27E072, 0xFF27E072, 0xFF27E072);
            charWidth = 0xE;
            goto drawPreview;
        }
    } else if (cursor == 8 || cursor == 13) {
        ttlDrawNameBar(0x3A, 0x16B);
        ttlDrawNameSlots(0, 0x14, 0x3D);
        fontDrawMesStr((char *)ttlMessageWork.text, 0x3D, 0x59, 0x12, 0xE, 0x2A, 0xFF322DE9, -1, 0xFF);
        if (ttlMessageWork.field_60 > 0) {
            highlightX = ttlMessageWork.field_58 * 0x12 + 0x3C;
            ttlCopyMarkedText(markedText, ttlMessageWork.ttlStrWork, 7, 0x14 - ttlMessageWork.field_58);
            textX = highlightX + 1;
            goto drawNamePreview;
        }
    } else if (cursor == 10 || cursor == 12) {
        menuDrawRect(0x2C, 0x34, 0x37, 0x178, 0x53, 0xCC000000, 0xCC000000, 0xCC000000, 0xCC000000);
        ttlDrawTextSlots(0x68, 0x1A, 0x3B, 0x4B);
        ttlCopyMessageLines(lines, 4, 52);
        for (row = 0, y = 0x3A; y != 0x86; row++, y += 0x13)
            fontDrawMesStr(lines[row], 0x3B, y, 0xE, 0xE, 0x2A, 0xFF322DE9, -1, 0xFF);
        if (ttlMessageWork.field_60 > 0) {
            lineFirst = 0;
            lineY = 0;
            if (ttlMessageWork.field_58 >= 0x1A) {
                lineFirst = 0x1A;
                lineY = 0x13;
                if (ttlMessageWork.field_58 >= 0x34) {
                    lineFirst = 0x34;
                    lineY = 0x26;
                    if (ttlMessageWork.field_58 >= 0x4E) {
                        lineFirst = 0x4E;
                        lineY = 0x39;
                    }
                }
            }
            highlightX = (ttlMessageWork.field_58 - lineFirst) * 0xE + 0x3A;
            ttlCopyMarkedText(markedText, ttlMessageWork.ttlStrWork, 7, 0x68 - ttlMessageWork.field_58);
            highlightY = lineY + 0x3B;
            highlightWidth = ttlMessageWork.field_60 * 0xE;
            textX = highlightX + 1;
            textY = lineY + 0x3A;
            menuDrawRect(0x29, highlightX, highlightY, highlightWidth, 0xE, 0xFF27E072, 0xFF27E072, 0xFF27E072, 0xFF27E072);
            charWidth = 0xE;
            goto drawPreview;
        }
    } else if (cursor == 9 || cursor == 11) {
        menuDrawRect(0x2C, 0x34, 0x37, 0x178, 0x53, 0xCC000000, 0xCC000000, 0xCC000000, 0xCC000000);
        ttlDrawTextSlots(0x4E, 0x1A, 0x3B, 0x5E);
        ttlCopyMessageLines(lines, 3, 52);
        fontDrawMesStr((char *)ttlMessageWork.speaker, 0x3B, 0x38, 0xE, 0xE, 0x2A, 0xFF00FF99, -1, 0xFF);
        for (row = 0, y = 0x4C; y != 0x85; row++, y += 0x13)
            fontDrawMesStr(lines[row], 0x3B, y, 0xE, 0xE, 0x2A, 0xFF322DE9, -1, 0xFF);
        if (ttlMessageWork.field_60 > 0) {
            lineFirst = 0;
            lineY = 0;
            if (ttlMessageWork.field_58 >= 0x1A) {
                lineFirst = 0x1A;
                lineY = 0x13;
                if (ttlMessageWork.field_58 >= 0x34) {
                    lineFirst = 0x34;
                    lineY = 0x26;
                }
            }
            ttlCopyMarkedText(markedText, ttlMessageWork.ttlStrWork, 7, 0x4E - ttlMessageWork.field_58);
            highlightX = (ttlMessageWork.field_58 - lineFirst) * 0xE + 0x3A;
            highlightY = lineY + 0x4D;
            highlightWidth = ttlMessageWork.field_60 * 0xE;
            textX = highlightX + 1;
            textY = lineY + 0x4C;
            goto drawTextPreview;
        }
    }
    goto drawKeyboard;

drawNamePreview:
    menuDrawRect(0x29, highlightX, 0x59, ttlMessageWork.field_60 * 0x12, 0x10, 0xFF27E072, 0xFF27E072, 0xFF27E072, 0xFF27E072);
    textY = 0x59;
    charWidth = 0x12;
    goto drawPreview;

drawTextPreview:
    menuDrawRect(0x29, highlightX, highlightY, highlightWidth, 0xE, 0xFF27E072, 0xFF27E072, 0xFF27E072, 0xFF27E072);
    charWidth = 0xE;
drawPreview:
    fontDrawMesStr(markedText, textX, textY, charWidth, 0xE, 0x28, 0xFF000000, -1, 0xFF);

drawKeyboard:
    keyboardX = ttlMessageWork.cursorIdx != 0 ? 0x1C : 0;
    menuDrawRect(0x2C, keyboardX + 8, 0x8E, 0x197, 0x7E, 0xCC000000, 0xCC000000, 0xCC000000, 0xCC000000);
    table = ttlMessageCharTable;
    rowX = keyboardX + 0xE;
    buttonX = keyboardX + 0x12;
    col = 0;
    do {
        u16 (*keyRow)[6] = table;
        s16 rowLeft = rowX;
        s32 rowOffset = 0;
        s16 rowTop = 0x92;

        do {
            s32 active;
            u32 color;
            u16 *code = *keyRow;
            s32 cellX = buttonX;
            s32 offset = 0;

            if ((s16)(*keyRow)[0] != ttlMessageWork.field_44 || ttlMessageWork.field_14 != 0) {
                u32 shade = lit_InitMessageDraw_08c13170;
                menuDrawLineDstAlphaDraw(0x2B, rowLeft, rowTop, 0x62, 0x10, shade, shade, shade, 0x4C1010D8);
                color = 0xFF322DE9;
                active = 0;
            } else {
                s32 shade = lit_InitMessageDraw_08c1316c;
                menuDrawRect(0x2B, rowLeft, rowTop, 0x62, 0x10, shade, shade, shade, 0xFF27E072);
                active = 1;
                color = 0xFF000000;
            }
            for (i = 0; i != 5; i++, offset += 0x12, cellX += 0x12) {
                s32 width;
                keyText.bytes[1] = code[1];
                keyText.bytes[0] = (s16)code[1] >> 8;
                code++;
                if (active == 1 && i == ttlMessageWork.field_46 && ttlMessageWork.field_14 == 0) {
                    if (ttlMessageWork.field_10 == 0)
                        menuDrawPanelBg(0x29, cellX, rowOffset + 0x92, 0x12, 0x10, ttlMessageWork.field_4c.anim, 2);
                    else
                        menuDrawPanelBg(0x29, cellX, rowOffset + 0x92, 0x12, 0x10, -1, 2);
                    if (ttlMessageWork.field_54 == 0) {
                        menuUpdateCursorBlink(&ttlMessageWork.field_4c.anim);
                    } else if (ttlMessageWork.field_10 == 0) {
                        width = ttlMessageDrawCalc(*code);
                        fontDrawStr(keyText.bytes, keyboardX + offset + col - width / 2 + 0x1B, rowTop, 0xE, 0xE, 0x28, 0xFF000000, -1, 0xFF);
                        continue;
                    }
                    width = ttlMessageDrawCalc(*code);
                    fontDrawStr(keyText.bytes, keyboardX + offset + col - width / 2 + 0x1B, rowTop, 0xE, 0xE, 0x28, 0xFF27E072, -1, 0xFF);
                } else {
                    width = ttlMessageDrawCalc(*code);
                    fontDrawStr(keyText.bytes, keyboardX + col + offset - width / 2 + 0x1B, rowTop, 0xE, 0xE, 0x2A, color, -1, 0xFF);
                }
            }
            rowTop += 0x11;
            keyRow++;
            rowOffset += 0x11;
        } while (rowTop != 0x109);
        col += 0x63;
        rowX += 0x63;
        table += 7;
        buttonX += 0x63;
    } while (col != 0x18C);
    if (ttlMessageWork.field_14 == 0) {
        drawCmdCreateSprite(0xD8, 0x25, -1, (f32)((s16)ttlMessageWork.field_4a * 32), 0.0f, 32.0f, 24.0f,
                            (f32)(keyboardX + (ttlMessageWork.field_44 / 7) * 0x63 + ttlMessageWork.field_46 * 0x12 + 0xC),
                            (f32)((ttlMessageWork.field_44 % 7) * 0x11 + 0x8E));
    }

    /* Candidate list and its scrollbar. */
    panelX = ttlMessageWork.move.x >> 16;
    panelY = ttlMessageWork.move.y >> 16;
    alpha = (u32)(((ttlMessageWork.move.alpha >> 16) * 0xE5) / 100) << 24;
    frameAlpha = (u32)(((ttlMessageWork.move.alpha >> 16) * 0xFF) / 100) << 24;
    selectedColor = alpha | 0x27E072;
    listColor = alpha | 0xFFFFFF;
    frameColor = alpha | 0x3C38D7;
    menuDrawRect(0x27, panelX, panelY, 0x62, 0x11, frameColor, frameColor, frameColor, frameColor);
    frameColor = frameAlpha | 0x1E1AB9;
    menuDrawFrame(0x26, panelX, panelY, 0x62, 0x11, frameColor);
    drawCmdCreateSprite(0xD9, 0x25, frameAlpha | 0x322DE9, 0.0f, 0.0f, 59.0f, 11.0f, (f32)(panelX + 0x13), (f32)(panelY + 4));
    y = panelY + 0x13;
    menuDrawRect(0x27, panelX, y, 0x63, 0x58, alpha, alpha, alpha, alpha);
    alpha |= 0x322DE9;
    if (ttlMessageWork.field_1c0 >= 6) {
        s32 scale = 0x2D0000 / (ttlMessageWork.field_1c0 - 5);
        s16 thumbY = panelY + 0x41;
        if (ttlMessageWork.field_1c0 - 1 != ttlMessageWork.sysTaskBuf + ttlMessageWork.sysTaskCount)
            thumbY = y + ((scale * ttlMessageWork.sysTaskBuf) >> 16);
        menuDrawRect(0x26, panelX + 0x60, thumbY, 2, 0x2B, alpha, alpha, alpha, alpha);
    } else {
        menuDrawRect(0x26, panelX + 0x60, y, 2, 0x58, alpha, alpha, alpha, alpha);
    }
    menuDrawFrame(0x26, panelX, y, 0x5F, 0x58, frameColor);
    menuDrawFrame(0x24, panelX + 0x5F, y, 3, 0x58, frameColor);
    menuDrawPanelBg(0x22, panelX + 3, panelY + ttlMessageWork.sysTaskCount * 0x11 + 0x15, 0x5A, 0x10,
                    ttlMessageWork.ttlMessageCursorBlink, 2);
    menuUpdateCursorBlink(&ttlMessageWork.ttlMessageCursorBlink);
    if (ttlMessageWork.cursorIdx == 0 && ttlMessageWork.cursorSub == 1)
        marker = ttlMessageWork.mode - ttlMessageWork.field_58 + 3;
    else if (ttlMessageWork.cursorIdx != 0 || ttlMessageWork.cursorSub == 0 || ttlMessageWork.cursorSub == 2)
        marker = ttlMessageWork.mode - ttlMessageWork.field_58;
    else
        marker = 0;
    for (i = 0, y = panelY + 0x15; i < 5 && i < ttlMessageWork.field_1c0; i++, y += 0x11) {
        u32 color = i == ttlMessageWork.sysTaskCount ? selectedColor : listColor;
        const s8 *task = ttlMessageWork.sysTaskWork.tasks[i + ttlMessageWork.sysTaskBuf].buf;
        ttlCopyMarkedText(listText, (const char *)task, 0xA, marker);
        fontDrawMesStr(listText, panelX + 6, y, 0xE, 0xE, 0x21, color, -1, 0xFF);
    }
    evtSelectDrawPrompt();
}
#else
INCLUDE_ASM(ttlMessageDraw);
#endif

INCLUDE_ASM(qstClearSlot);
INCLUDE_ASM(qstResetNpcState);
INCLUDE_ASM(qstClearEntry);
