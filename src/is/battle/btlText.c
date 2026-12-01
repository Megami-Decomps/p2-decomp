#include "common.h"
#include "battle/btlCamera.h"
#include "battle/btlText.h"

INCLUDE_ASM(btlPlayIntroProc);
INCLUDE_ASM(btlPlayIntroProcB);
INCLUDE_ASM(btlEcmPlaySeRetProc);
INCLUDE_ASM(btlGetDemonSeTableSet);
INCLUDE_ASM(btlGetDemonSeTableProc);

u8 *btlGetDemonSeTable(void)
{
    return &btlDemonSeTable;
}

INCLUDE_ASM(btlGetSeIdIndex);
INCLUDE_ASM(btlGetSeId);

s32 btlGetDemonSe(s16 flags, s32 a2)
{
    return btlDemonSeTable[40 * (flags & 0x1FF) + 416 + 2 * a2];
}

#ifdef NON_MATCHING
/* 2 of 11 words differ: nonmatch 2: sll a0 scheduled after lui instead of after addiu; tried grouped index (x*20+a2)*2, pointer local (worse); likely needs a struct type for btlDemonSeTable (u8[10912] in btlCamera.h, 40-byte rows of u8 pairs at +0x1A0) */
u8 *btlGetDemonSeSet(s16 a1, s32 a2, u8 a3)
{
    btlDemonSeTable[40 * (a1 & 0x1FF) + 416 + 2 * a2] = a3;
    return btlDemonSeTable;
}
#else
INCLUDE_ASM(btlGetDemonSeSet);
#endif

s32 btlGetDemonSeGet(s16 a1, s32 a2)
{
    return btlDemonSeTable[40 * (a1 & 0x1FF) + 417 + 2 * a2];
}

#ifdef NON_MATCHING
/* 2 of 11 words differ: nonmatch 2: same scheduling as btlGetDemonSeSet; needs struct type for btlDemonSeTable */
u8 *btlGetDemonSeSetB(s16 a1, s32 a2, u8 a3)
{
    btlDemonSeTable[40 * (a1 & 0x1FF) + 417 + 2 * a2] = a3;
    return btlDemonSeTable;
}
#else
INCLUDE_ASM(btlGetDemonSeSetB);
#endif

INCLUDE_ASM(btlGetDemonSeSetC);
INCLUDE_ASM(btlGetDemonSeGetB);
INCLUDE_ASM(btlGetDemonSeProc);
INCLUDE_ASM(btlGetDemonSeGetC);
INCLUDE_ASM(btlGetDemonSeSetD);
INCLUDE_ASM(btlGetDemonSeCalc);
INCLUDE_ASM(btlGetDemonSeGetD);
INCLUDE_ASM(btlGetDemonSeCalcB);
INCLUDE_ASM(btlGetDemonSeNopGet);
INCLUDE_ASM(btlGetDemonSeNopProc);
INCLUDE_ASM(btlGetDemonSeNopProcB);
INCLUDE_ASM(btlGetDemonSeNopProcC);
INCLUDE_ASM(btlSeqCmdLoadUnitVoiceProc);
INCLUDE_ASM(btlGetDemonSeNopSet);

void btlGetDemonSeNop(void)
{
}

INCLUDE_ASM(func_0891D4B4);
INCLUDE_ASM(btlLinkTextWork);
INCLUDE_ASM(btlCloseTextWork);
INCLUDE_ASM(btlCloseTextWorkSet);
INCLUDE_ASM(btlCloseTextWorkProc);
INCLUDE_ASM(btlCloseTextWorkProcB);
INCLUDE_ASM(btlCloseTextWorkSetB);
INCLUDE_ASM(btlCloseTextWorkProcC);
INCLUDE_ASM(btlTextWorkUpdateProc);
INCLUDE_ASM(btlTextWorkUpdateProcB);
INCLUDE_ASM(btlTextWorkUpdateUpdate);
INCLUDE_ASM(btlTextWorkUpdateProcC);
INCLUDE_ASM(btlTextWorkUpdate);
INCLUDE_ASM(btlTextWorkUpdateProcD);
INCLUDE_ASM(btlRetLayoutArgAddProc);
INCLUDE_ASM(btlRetLayoutArgAddProcB);

s32 btlRetLayoutArgAddSet(s32 *a1)
{
    s32 result;

    result = *a1 + 24;
    *a1 = result;
    return result;
}

INCLUDE_ASM(btlRetLayoutArgAddProcC);

s32 btlRetLayoutArgAddSetB(s32 *a1)
{
    s32 result;

    result = *a1 + 28;
    *a1 = result;
    return result;
}

#ifdef NON_MATCHING
/* 9 of 11 words differ: nonmatch 9: flags loaded with lb (s8 member, header u8, header_gaps.tsv); our tail duplicates (bnez + early jr) where retail branches over the then-block; direct-field form was worse */
s32 btlRetLayoutArgAddProcD(btlRetLayoutArgAddProcDWork_t *a1)
{
    btlRetLayoutArgAddProcDWorkB_t *ptr = a1->ptr;
    u8 flags = ptr->flags;
    btlRetLayoutArgAddProcDWorkB_t *v3 = ptr + 1;
    s32 result = flags & 2;

    if (result) {
        result = -1;
        ptr->valueB = -1;
        ptr->flags = flags & 0xFD;
    }
    a1->ptr = v3;
    return result;
}
#else
INCLUDE_ASM(btlRetLayoutArgAddProcD);
#endif

s32 btlRetLayoutArgAddSetC(s32 *a1)
{
    s32 result;

    result = *a1 + 28;
    *a1 = result;
    return result;
}

INCLUDE_ASM(btlRetLayoutArgAddSetD);

s32 btlRetLayoutArgAddSetE(s32 *a1)
{
    s32 result;

    result = *a1 + 24;
    *a1 = result;
    return result;
}

#ifdef NON_MATCHING
/* 9 of 11 words differ: nonmatch 9: flags loaded with lb (s8 member, header u8, header_gaps.tsv); our tail duplicates (bnez + early jr) where retail branches over the then-block; direct-field form was worse */
s32 btlRetLayoutArgAddProcE(btlRetLayoutArgAddProcEWork_t *a1)
{
    btlRetLayoutArgAddProcEWorkB_t *ptr = a1->ptr;
    u8 flags = ptr->flags;
    btlRetLayoutArgAddProcEWorkB_t *v3 = ptr + 1;
    s32 result = flags & 2;

    if (result) {
        result = -1;
        ptr->valueB = -1;
        ptr->flags = flags & 0xFD;
    }
    a1->ptr = v3;
    return result;
}
#else
INCLUDE_ASM(btlRetLayoutArgAddProcE);
#endif

INCLUDE_ASM(btlRetLayoutArgAddSetF);
INCLUDE_ASM(btlRetLayoutArgAddSetG);
INCLUDE_ASM(btlRetLayoutArgAddSetH);
INCLUDE_ASM(btlRetLayoutArg4Add8);

s32 btlRetLayoutArgAddSetI(s32 a1, char a2, char a3, char a4, s16 a5, s16 a6, s16 a7, s16 a8, btlFusionCondLayout_t *a9)
{
  a9->value = (a1 << 8) | 4;
  a9->valueE = 96;
  a9->valueB = a2;
  a9->valueC = a3;
  a9->valueD = a4;
  a9->valueF = a5;
  a9->valueG = a6;
  a9->valueH = a7;
  a9->valueI = a8;
  return (s32)&a9[1];
}

s32 btlRetLayoutArgAddSetJ(s32 a1, char a2, char a3, char a4, s16 a5, s16 a6, s16 a7, s16 a8, btlFusionCondLayout_t *a9)
{
  a9->value = (a1 << 8) | 5;
  a9->valueE = 64;
  a9->valueB = a2;
  a9->valueC = a3;
  a9->valueD = a4;
  a9->valueF = a5;
  a9->valueG = a6;
  a9->valueH = a7;
  a9->valueI = a8;
  return (s32)&a9[1];
}

INCLUDE_ASM(btlRetLayoutArgAddSetK);
INCLUDE_ASM(btlRetLayoutArgAddProcF);
INCLUDE_ASM(btlInitTextWorkSet);
INCLUDE_ASM(btlInitTextWorkSetB);
INCLUDE_ASM(btlInitTextWork);
INCLUDE_ASM(btlInitTextWorkRetProc);
INCLUDE_ASM(btlInitTextWorkRetCalc);

s32 btlInitTextWorkRet1(s32 a1)
{
    return 1;
}

INCLUDE_ASM(btlInitTextWorkRetCalcB);

s32 btlInitTextWorkRet0(void)
{
    return 0;
}

INCLUDE_ASM(btlInitTextWorkRetProcB);
INCLUDE_ASM(btlInitTextWorkRetProcC);

void btlInitTextWorkNop(void)
{
}

INCLUDE_ASM(sysModeBattleProcC);
INCLUDE_ASM(btlQueueClear);
INCLUDE_ASM(btlQueueSetEnable);
INCLUDE_ASM(func_0891E904);
INCLUDE_ASM(btlQueuePeek);

void btlQueuePeekNop(void)
{
}

INCLUDE_ASM(btlLoadBnpEntry);
INCLUDE_ASM(btlQueueStoreBnpEntry);
INCLUDE_ASM(btlQueueFree);
INCLUDE_ASM(btlQueuePushProc);
INCLUDE_ASM(btlSeqCmdFusionActionSet);
INCLUDE_ASM(btlQueuePush);
INCLUDE_ASM(btlQueuePushProcB);
INCLUDE_ASM(btlEffectLoadNextSet);
INCLUDE_ASM(btlQueueUpdate);
INCLUDE_ASM(btlQueueWaitDrain);
INCLUDE_ASM(btlQueueInit);
INCLUDE_ASM(btlEffectLoadData);
