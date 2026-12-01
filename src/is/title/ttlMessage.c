#include "common.h"
#include "event/evtScript.h"
#include "field/fldMain.h"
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
/* 275 of 351 words differ: nonmatch 275 of 351 words (3 reg-only), size 312 vs 351: Hex-Rays gotos compile against exported ttlMessageWork_t. Retail relocs name separate symbols ttlStrWork, ttlStrWorkCopy, ttlCursorBuf, ttlCancelBuf, ttlConfirmBuf, ttlSlotBuf, ttlSlotWork, D_08D272D4 (move +0x188) where members give ttlMessageWork+off: ~16 words are that symbol difference (proposal 02/08, exported as members). Bit test (1<<idx)&0x2115 gives srav/xori where retail has sllv/andi (u16 local did not change it); control flow 39 words short */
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
INCLUDE_ASM(ttlTextListBuild);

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
/* 1596 of 1608 words differ: nonmatch 1596 of 1608 words (32 reg-only), size 1383 vs 1608: earlier opus draft now compiles against exported headers (field_4c = 0: header has s32 field_4c, menuRunFlashSyncUpdate takes stsDrawSkillHelpWork_t * so &field_4c is a pointer type gap, ttlMessageWork_t.field_4c should be stsDrawSkillHelpWork_t, proposal 02 not covering it); 225 words short, hand structure far from retail; not tuned */
void ttlMessageUpdateInput(void)
{
    u8 *p;
    s16 c;
    s16 v;
    s32 mask;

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
            } else if (dx >= dy) {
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
                        v = ttlMessageWork.field_58 + 26;
                        if (v >= 78) {
                            v = ttlMessageWork.field_58 - 26;
                            if (v < 0) {
                                goto moveSe;
                            }
                            while (v - 26 >= 0) {
                                v -= 26;
                            }
                        }
                        ttlMessageWork.field_58 = v;
                        goto moveSe;
                    }
                    if (mask & 0x1400) {
                        v = ttlMessageWork.field_58 + 26;
                        if (v >= 104) {
                            v = ttlMessageWork.field_58 - 26;
                            if (v < 0) {
                                goto moveSe;
                            }
                            while (v - 26 >= 0) {
                                v -= 26;
                            }
                        }
                        ttlMessageWork.field_58 = v;
                        goto moveSe;
                    }
                    if (mask & 0xC0) {
                        v = ttlMessageWork.field_58 + 20;
                        if (v >= 40) {
                            v = ttlMessageWork.field_58 - 20;
                            if (v < 0) {
                                goto moveSe;
                            }
                            while (v - 20 >= 0) {
                                v -= 20;
                            }
                        }
                        ttlMessageWork.field_58 = v;
                    moveSe:
                        sndPlaySe(0, 2);
                    }
                }
            } else if ((u16)ttlMessageWork.cursorIdx < 13) {
                /* up: previous row, wrapping to the bottom row */
                mask = 1 << ttlMessageWork.cursorIdx;
                if (mask & 0xA00) {
                    if (ttlMessageWork.field_58 - 26 >= 0) {
                        ttlMessageWork.field_58 -= 26;
                    } else {
                        v = ttlMessageWork.field_58 + 26;
                        if (v < 78) {
                            while (v + 26 < 78) {
                                v += 26;
                            }
                            ttlMessageWork.field_58 = v;
                        }
                    }
                    sndPlaySe(0, 2);
                } else if (mask & 0x1400) {
                    if (ttlMessageWork.field_58 - 26 >= 0) {
                        ttlMessageWork.field_58 -= 26;
                    } else {
                        v = ttlMessageWork.field_58 + 26;
                        if (v < 104) {
                            while (v + 26 < 104) {
                                v += 26;
                            }
                            ttlMessageWork.field_58 = v;
                        }
                    }
                    sndPlaySe(0, 2);
                } else if (mask & 0xC0) {
                    if (ttlMessageWork.field_58 - 20 >= 0) {
                        ttlMessageWork.field_58 -= 20;
                    } else {
                        v = ttlMessageWork.field_58 + 20;
                        if (v < 40) {
                            while (v + 20 < 40) {
                                v += 20;
                            }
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
                    ttlMessageWork.field_60 = menuGetStrLen(ttlMessageWork.ttlStrWork) / 2;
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
                    ttlMessageSetKeyText(ttlMessageWork.ttlCancelBuf, ttlMessageWork.field_58 * 2 - 6);
                } else if (ttlMessageWork.cursorSub == 2) {
                    ttlMessageSetKeyText(ttlMessageWork.ttlConfirmBuf, ttlMessageWork.field_58 * 2);
                } else if (ttlMessageWork.cursorSub == 0) {
                    ttlMessageSetKeyText(ttlMessageWork.ttlCursorBuf, ttlMessageWork.field_58 * 2);
                }
            }
        }
    } else if (sysPadCheckTrigger(0x2000)) {
        if (ttlMessageWork.field_38) {
            ttlMessageWork.field_54 = 1;
            sndPlaySe(0, 0);
            if (ttlMessageWork.cursorIdx == 0 ||
                (ttlMessageWork.cursorIdx >= 4 && ttlMessageWork.cursorIdx <= 13)) {
                if (ttlMessageWork.field_10 != 1) {
                    u16 code;

                    if (ttlMessageWork.field_c == 0) {
                        ttlMessageWork.field_c = 1;
                    }
                    code = ttlMessageCharTable[ttlMessageWork.field_44][ttlMessageWork.field_46 + 1];
                    ttlMessageWork.ttlStrWork[ttlMessageWork.field_60 * 2 + 1] = code;
                    ttlMessageWork.ttlStrWork[ttlMessageWork.field_60 * 2] = code >> 8;
                    ttlMessageWork.field_60++;
                } else {
                    ttlMessageUpdateInputInit();
                    ttlMessageWork.field_10 = 0;
                    menuMoveStart(&ttlMessageWork.move, -98, 26, 4, 26, 1, 0, 8);
                    ttlMessageWork.field_c = 0;
                    ttlMessageWork.field_60 = 0;
                    memset(ttlMessageWork.ttlStrWork, -1, sizeof(ttlMessageWork.ttlStrWork));
                }
            }
        }
    } else if (sysPadCheckTrigger(0x8000)) {
        if (ttlMessageWork.field_34 && ttlMessageWork.field_c == 1) {
            sndPlaySe(0, 0);
            ttlMessageWork.field_10 = 1;
            ttlMessageWork.field_48 = 0;
            ttlMessageWork.field_4a = 0;
            ttlTextListBuild();
            ttlMessageCheckFieldFilled();
            while (menuMoveUpdate(0, &ttlMessageWork.move)) {
                v = ++ttlMessageWork.field_5c;
                if (ttlMessageWork.field_5c == 32) {
                    v = 0;
                    ttlMessageWork.field_5c = 0;
                }
                if (v < 8) {
                    ttlMessageWork.field_5e = 0;
                } else if (v < 16) {
                    ttlMessageWork.field_5e = 1;
                } else if (v < 24) {
                    ttlMessageWork.field_5e = 0;
                } else if (v < 32) {
                    ttlMessageWork.field_5e = -1;
                }
                sysWaitFrame(0);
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
            if (ttlMessageWork.cursorIdx != 0) {
                if (ttlMessageWork.cursorIdx >= 4 && ttlMessageWork.cursorIdx <= 13) {
                    for (p = ttlMessageWork.text; (c = (p[0] << 8) + p[1]) == (s16)0x8140; p += 2) {
                    }
                    if (c == -1) {
                        goto blank;
                    }
                }
            } else if (ttlMessageWork.cursorSub >= 0) {
                if (ttlMessageWork.cursorSub < 2) {
                    for (p = ttlMessageWork.ttlCursorBuf; (c = (p[0] << 8) + p[1]) == (s16)0x8140; p += 2) {
                    }
                    if (c == -1) {
                        goto blank;
                    }
                    for (p = ttlMessageWork.ttlCancelBuf; (c = (p[0] << 8) + p[1]) == (s16)0x8140; p += 2) {
                    }
                    if (c == -1) {
                        goto blank;
                    }
                } else if (ttlMessageWork.cursorSub == 2) {
                    for (p = ttlMessageWork.ttlConfirmBuf; (c = (p[0] << 8) + p[1]) == (s16)0x8140; p += 2) {
                    }
                    if (c == -1) {
                        goto blank;
                    }
                }
            }
            if (++ttlBufTimer < 8) {
                ttlMessageWork.field_58 = 0;
                ttlMessageWork.text = qstGetTextBuf(ttlBufTimer);
                sndPlaySe(0, 0);
            } else {
                ttlBufTimer = 7;
            blank:
                sndPlaySe(0, 4);
            }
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
            menuDialogInitYesNo(0);
            if (menuDialogRunYesNo(&ttlYesNoTitleTable, &ttlYesNoChoiceTable, 0) == 1) {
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
                        ttlMessageWork.ttlCursorBuf[2] = 0x0F;
                        ttlMessageWork.ttlCursorBuf[3] = 0xE8;
                        ttlMessageWork.ttlCancelBuf[0] = 0x0C;
                        ttlMessageWork.ttlCancelBuf[1] = 0xC2;
                        ttlMessageWork.ttlCancelBuf[2] = 0x09;
                        ttlMessageWork.ttlCancelBuf[3] = 0x86;
                        ttlMessageWork.mode = 3;
                        ttlMessageWork.cursorSub = 0;
                    } else if (ttlMessageWork.cursorSub == 2) {
                        ttlMessageWork.field_58 = 0;
                        memset(ttlMessageWork.ttlConfirmBuf, -1, sizeof(ttlMessageWork.ttlConfirmBuf));
                        ttlMessageWork.mode = 3;
                        ttlMessageWork.ttlConfirmBuf[1] = 0x9E;
                        ttlMessageWork.ttlConfirmBuf[3] = 0xA2;
                        ttlMessageWork.ttlConfirmBuf[5] = 0x3F;
                        ttlMessageWork.ttlConfirmBuf[7] = 0x61;
                        ttlMessageWork.ttlConfirmBuf[8] = 0x01;
                        ttlMessageWork.ttlConfirmBuf[9] = 0x71;
                        ttlMessageWork.ttlConfirmBuf[0] = 0x01;
                        ttlMessageWork.ttlConfirmBuf[2] = 0x01;
                        ttlMessageWork.ttlConfirmBuf[4] = 0x01;
                        ttlMessageWork.ttlConfirmBuf[6] = 0x01;
                        ttlMessageWork.cursorSub = 0;
                    }
                }
            }
        }
    } else if (sysPadCheckRepeat(0x10) && ttlMessageWork.field_10 == 1) {
        /* name list: previous entry */
        if (ttlMessageWork.sysTaskBuf > 0 && ttlMessageWork.sysTaskCount == 0) {
            ttlMessageWork.sysTaskBuf--;
            goto listSe;
        }
        ttlMessageWork.sysTaskCount = ttlMessageWork.sysTaskCount - 1;
        if (ttlMessageWork.sysTaskCount < 0) {
            if (ttlMessageWork.field_1c0 >= 5) {
                if (menuGetCursorRepeat()) {
                    ttlMessageWork.sysTaskCount = 0;
                    goto listPick;
                }
                ttlMessageWork.sysTaskCount = 4;
                ttlMessageWork.sysTaskBuf = ttlMessageWork.field_1c0 - 5;
            } else {
                if (menuGetCursorRepeat()) {
                    ttlMessageWork.sysTaskCount = 0;
                    goto listPick;
                }
                ttlMessageWork.sysTaskBuf = 0;
                ttlMessageWork.sysTaskCount = ttlMessageWork.field_1c0 - 1;
            }
        }
        goto listSe;
    } else if (sysPadGetRepeatBits(0x10) && ttlMessageWork.field_10 == 0) {
        if (ttlMessageWork.field_44 % 7) {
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
    listSe:
        sndPlaySe(0, 2);
    listPick:
        menuSetCursorRepeat(1);
        memcpy(ttlMessageWork.ttlStrWork,
               ttlMessageWork.sysTaskWork.tasks[ttlMessageWork.sysTaskCount + ttlMessageWork.sysTaskBuf].buf, 14);
        ttlMessageWork.field_60 = menuGetStrLen(ttlMessageWork.ttlStrWork) / 2;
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
            goto pageMoved;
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
        pageMoved:
            sndPlaySe(0, 2);
            memcpy(ttlMessageWork.ttlStrWork,
                   ttlMessageWork.sysTaskWork.tasks[ttlMessageWork.sysTaskCount + ttlMessageWork.sysTaskBuf].buf, 14);
            ttlMessageWork.field_60 = menuGetStrLen(ttlMessageWork.ttlStrWork) / 2;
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

    if (ttlMessageWork.field_54 == 1 && ttlMessageWork.field_10 != 1 &&
        !menuRunFlashSyncUpdate(&ttlMessageWork.field_4c, &ttlMessageWork.field_50)) {
        ttlMessageWork.field_4c = 0;
        ttlMessageWork.field_54 = 0;
        ttlMessageWork.field_50 = 0;
    }
    if (ttlMessageWork.field_10 == 0) {
        v = ++ttlMessageWork.field_48;
        if (ttlMessageWork.field_48 == 40) {
            v = 0;
            ttlMessageWork.field_48 = 0;
        }
        if (v < 10) {
            ttlMessageWork.field_4a = 0;
        } else if (v < 20) {
            ttlMessageWork.field_4a = 1;
        } else if (v < 30) {
            ttlMessageWork.field_4a = 2;
        } else if (v < 40) {
            ttlMessageWork.field_4a = 1;
        }
    }
    v = ++ttlMessageWork.field_5c;
    if (ttlMessageWork.field_5c == 32) {
        v = 0;
        ttlMessageWork.field_5c = 0;
    }
    if (v < 8) {
        ttlMessageWork.field_5e = 0;
    } else if (v < 16) {
        ttlMessageWork.field_5e = 1;
    } else if (v < 24) {
        ttlMessageWork.field_5e = 0;
    } else if (v < 32) {
        ttlMessageWork.field_5e = -1;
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

INCLUDE_ASM(ttlMessageDraw);
INCLUDE_ASM(qstClearSlot);
INCLUDE_ASM(qstResetNpcState);
INCLUDE_ASM(qstClearEntry);
