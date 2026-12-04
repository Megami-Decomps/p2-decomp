#include "common.h"
#include "battle/btlCamera.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlText.h"
#include "casino/bngBingo.h"
#include "effect/efcOhm.h"
#include "field/fldBg.h"
#include "field/fldQuest.h"
#include "menu/menuCommon.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"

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

void btlGetDemonSeSet(s16 flags, s32 index, u8 value)
{
    btlDemonSeTable[40 * (flags & 0x1FF) + 416 + 2 * index] = value;
}

s32 btlGetDemonSeGet(s16 a1, s32 a2)
{
    return btlDemonSeTable[40 * (a1 & 0x1FF) + 417 + 2 * a2];
}

void btlGetDemonSeSetB(s16 flags, s32 index, u8 bank)
{
    btlDemonSeTable[40 * (flags & 0x1FF) + 417 + 2 * index] = bank;
}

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
INCLUDE_DATA(lit_JtblFuncIs0891d38c_08bffc5c);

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
INCLUDE_DATA(evtMesTextCreateTable);
INCLUDE_DATA(lit_JtblFuncIs0891d92c_08bffcb8);

INCLUDE_ASM(btlTextWorkUpdate);
INCLUDE_ASM(btlTextWorkUpdateProcD);
INCLUDE_ASM(btlRetLayoutArgAddProc);
INCLUDE_ASM(btlRetLayoutArgAddProcB);

btlTextListWinRec_t *btlRetLayoutArgAddSet(btlTextListWinCursor_t *a1)
{
    return ++a1->ptr;
}

INCLUDE_ASM(btlRetLayoutArgAddProcC);

btlTextWorkUpdateWorkF_t *btlRetLayoutArgAddSetB(btlTextWorkUpdateWork_t *a1)
{
    return ++a1->ptr;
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

btlRetLayoutArgAddProcWorkB_t *btlRetLayoutArgAddSetC(btlRetLayoutArgAddProcWork_t *a1)
{
    return ++a1->ptr;
}

INCLUDE_ASM(btlRetLayoutArgAddSetD);

btlTextListWinRec_t *btlRetLayoutArgAddSetE(btlTextListWinCursor_t *a1)
{
    return ++a1->ptr;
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

btlFusionCondLayout_t *btlRetLayoutArgAddSetI(s32 a1, char a2, char a3, char a4, s16 a5, s16 a6, s16 a7, s16 a8, btlFusionCondLayout_t *a9)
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
  return a9 + 1;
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
INCLUDE_DATA(btlInitTextWorkUnread);
INCLUDE_DATA(btlInitTextWorkUnused);
INCLUDE_DATA(lit_STrem_08c168cc);
INCLUDE_DATA(lit_SHeader_08c168d8);
INCLUDE_DATA(lit_SSprt_08c168e4);
INCLUDE_DATA(lit_SDrTpage_08c168f0);
INCLUDE_DATA(lit_STile_08c168fc);
INCLUDE_DATA(lit_SLineF2_08c16908);
INCLUDE_DATA(lit_SSNum_08c16914);
INCLUDE_DATA(lit_SPolyG4_08c16920);
INCLUDE_DATA(lit_SFont_08c1692c);
INCLUDE_DATA(lit_SMes_08c16938);
INCLUDE_DATA(lit_SOffset_08c16944);
INCLUDE_DATA(lit_SWindow_08c16950);
INCLUDE_DATA(lit_SExFont_08c1695c);
INCLUDE_DATA(lit_SListWin_08c16968);
INCLUDE_DATA(lit_SCursor_08c16974);
INCLUDE_DATA(lit_SMagicN_08c16980);
INCLUDE_DATA(lit_SJp_08c16988);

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

s32 btlLoadBnpEntry(evtAtexStopByIdWork_t *request, unkWorkEp89A7EC4A1_t *entry)
{
    s32 bank;
    void *data;
    btlLoadWork_t *work;
    s32 index = (s16)request->state - 1;

    switch (index) {
    case 0:
        fileBnpFreeEntry(0);
        break;
    case 7:
        fileBnpFreeEntry(7);
        break;
    case 6:
        entry->modelSlotData = (void *)(((u32)btlQueueUpdateValueJ.high << 16) | btlQueueUpdateValueJ.low);
        btlStoreBnpEntry(6);
        bank = btlLoadWork->bnpEntryPtr + 72;
        data = fileBnpGetEntry(6);
        frmConvertModelClutSetC(bank, (s32)data);
        break;
    case 5:
        entry->modelSlotData = (void *)(((u32)btlQueueUpdateValueI.high << 16) | btlQueueUpdateValueI.low);
        btlStoreBnpEntry(5);
        bank = btlLoadWork->bnpEntryPtr + 72;
        data = fileBnpGetEntry(5);
        frmConvertModelClutSetB(bank, (s32)data, 1);
        break;
    case 4:
        entry->modelSlotData = btlQueueUpdatePtrG;
        fileBnpCopyEntry(entry, 4);
        fileBnpFreeEntry(4);
        break;
    case 3:
        entry->modelSlotData = btlQueueUpdatePtrH;
        fileBnpCopyEntry(entry, 3);
        fileBnpFreeEntry(3);
        break;
    case 2:
        work = btlLoadWork;
        entry->modelSlotData = btlQueueUpdatePtrE;
        bank = work->bnpEntryPtr + 72;
        data = (u8 *)btlGetWorkMem() + 0x13D680;
        frmConvertModelClutSetE(bank, (s32)data);
        fileBnpCopyEntry(entry, 2);
        fileBnpFreeEntry(2);
        break;
    case 1:
        work = btlLoadWork;
        entry->modelSlotData = btlQueueUpdatePtrF;
        bank = work->bnpEntryPtr + 72;
        data = (u8 *)btlGetWorkMem() + 0x13D000;
        frmConvertModelClutSetD(bank, (s32)data);
        fileBnpCopyEntry(entry, 1);
        fileBnpFreeEntry(1);
        break;
    default:
        fileBnpFreeEntry(index);
        break;
    }
    return 0;
}

INCLUDE_ASM(btlQueueStoreBnpEntry);
INCLUDE_ASM(btlQueueFree);
INCLUDE_ASM(btlQueuePushProc);
INCLUDE_ASM(btlSeqCmdFusionActionSet);
INCLUDE_ASM(btlQueuePush);
INCLUDE_ASM(btlQueuePushProcB);
INCLUDE_ASM(btlEffectLoadNextSet);
INCLUDE_DATA(btlQueueUpdateValueF);
INCLUDE_DATA(btlQueueUpdateValueG);
INCLUDE_DATA(btlActTurnResult);

INCLUDE_ASM(btlQueueUpdate);
INCLUDE_ASM(btlQueueWaitDrain);
INCLUDE_ASM(btlQueueInit);
INCLUDE_DATA(lit_JtblFuncIs0891f214_08bffcf4);

INCLUDE_ASM(btlEffectLoadData);
