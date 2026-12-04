#include "common.h"
#include "battle/btlAct.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEncounter.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "casino/bjBlackjack.h"
#include "contact/comCmd.h"
#include "contact/comScript.h"
#include "contact/comUnitLists.h"
#include "contact/emtEmotion.h"
#include "effect/efcBufu.h"
#include "effect/efcEclipseMirror.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSummonGuards.h"
#include "event/evtScript.h"
#include "facility/fclPersona.h"
#include "field/fldQuest.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/menuWin.h"
#include "menu/mmpAnalyzeMember.h"
#include "quest/qstEditor.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysMain.h"

static inline void comCmdNeutralizeSpot(comCmdScriptWork_t *script)
{
    script->spotGreen = 128;
    script->spotBlue = 128;
    script->r = 128;
}

INCLUDE_ASM(comInitLoadQueue);
INCLUDE_ASM(comAddLoadQueue);
INCLUDE_ASM(comClearLoadQueue);
INCLUDE_ASM(comUpdateLoadQueue);

void comClearScriptSlots(void)
{
    comScriptBank_t *bank;
    comScriptLoadQueueHead_t *queue;

    comScriptWork.curBank = 0;
    for (bank = comScriptWork.banks; bank != &comScriptWork.banks[3]; bank++) {
        bank->state = 0;
        bank->bank = 0xFF;
    }
    for (queue = comScriptWork.queue; queue != &comScriptWork.queue[3]; queue++) {
        queue->state = 0;
    }
    comScriptWork.tail = comScriptWork.queue;
    comScriptWork.head = comScriptWork.queue;
}

INCLUDE_ASM(comRequestLoadSe);
INCLUDE_ASM(comLoadScriptBank);
INCLUDE_ASM(scrSetCurrentBank);
INCLUDE_ASM(scrGetMessagePtr);
INCLUDE_ASM(comUpdateScriptLoad);

s32 j_comUpdateScriptLoad(void)
{
    return comUpdateScriptLoad();
}

INCLUDE_ASM(comScriptBankLoadEntry);
INCLUDE_ASM(scrGetLabelPtr);
INCLUDE_ASM(comInitScriptLoadQueue);
INCLUDE_ASM(comAddScriptLoadEntry);
INCLUDE_ASM(comResetSpriteWork);

void comAddScriptLoadEntryNop(void)
{
}

INCLUDE_ASM(comInitScriptLoad);
INCLUDE_ASM(comResetSpriteSlots);

s32 comSetFrameRateSet(s32 a1)
{
    s32 old = comResetSpriteWorkValueC[1];

    comResetSpriteWorkValueC[1] = a1;
    return old;
}

INCLUDE_ASM(comResetSpriteSlotsProc);
INCLUDE_ASM(comLoadPicture);
INCLUDE_ASM(comLoadPictureWait);
INCLUDE_ASM(comResetSpriteMove);

void comRequestObjectMovePreNop(s32 a1, s32 a2)
{
}

s32 comRequestObjectMove(s32 handle, s16 *rect, s32 speed, u8 *status)
{
    if (status)
        *status = 2;
    return -1;
}

s32 comRequestObjectScale(s32 handle, s16 *rect, s32 speed, u8 *status)
{
    if (status)
        *status = 2;
    return -1;
}

#ifdef NON_MATCHING
/* 4 of 6 words differ: retest */
void comInitSpriteWork(void)
{
    comSpriteWork[14] = 0;
    comSpriteWork[4] = 0;
}
#else
INCLUDE_ASM(comInitSpriteWork);
#endif

INCLUDE_ASM(comSetSpriteFlag);
INCLUDE_ASM(comSpriteReset);
INCLUDE_ASM(comResetSpriteAnims);
INCLUDE_ASM(comCmdRESETANMGet);
INCLUDE_ASM(comUpdateSpriteLoad);

void comInitSpriteWorkNop(void)
{
}

INCLUDE_ASM(comSpriteLoadEntry);
INCLUDE_ASM(comClearSpriteWork);
INCLUDE_ASM(comResetRequestQueue);
INCLUDE_ASM(comRunFadeRequests);
INCLUDE_ASM(comAddRequest);
INCLUDE_ASM(comAddRequestRun);
INCLUDE_ASM(comReqRemoveFromList);

s32 comAddRequestRet1(void)
{
    return 1;
}

INCLUDE_ASM(comAddRequestRetSet);

s32 scrSetRegPreRet1(void)
{
    return 1;
}

INCLUDE_ASM(scrSetRegPreRetSet);
INCLUDE_ASM(scrSetRegPreRetSetB);

s32 scrSetRegPreRetSetC(comReqReg_t *a1)
{
    s32 v1 = -1;

    if ((a1->flags & 0x1000) != 0) {
        a1->flags &= ~0x1000u;
        v1 = 0;
        a1->reg = 0;
    }
    return v1;
}

s32 comReqTextCreateSet(u32 *a1)
{
  if ((*a1 & 0x10000) == 0 || (*a1 & 0x1000) != 0)
    return -1;
  *a1 = (*a1 & ~0x2) | 0x1000;
  return 0;
}

s32 comReqTextCreateSetB(comReqText_t *a1)
{
    s32 v1 = -1;

    if ((a1->flags & 0x1000) != 0) {
        a1->flags &= ~0x1000u;
        v1 = 0;
        a1->valueC = 0;
    }
    return v1;
}

INCLUDE_ASM(comReqTextCreate);
INCLUDE_ASM(comReqOpenMesWinProc);
INCLUDE_ASM(comReqOpenMesWin);
INCLUDE_ASM(comReqOpenMesWinProcB);
INCLUDE_ASM(comReqOpenMesWinLoad);

s32 comAddRequestRetProc(comReqObjectMoveUpdateWork_t *a1)
{
  s32 v1;
  s32 v3;

  v1 = -1;
  if ( (a1->flags & 0x1000) != 0 )
  {
    comResetSpriteMove(a1->pictureWait);
    v3 = a1->flags;
    a1->pictureWait = 0;
    v1 = 0;
    a1->flags = v3 & 0xFFFFEFFF;
  }
  return v1;
}

s32 comAddRequestRetSetB(u32 *a1)
{
  if ((*a1 & 0x10000) == 0 || (*a1 & 0x1000) != 0)
    return -1;
  *a1 = (*a1 & ~0x2) | 0x1040;
  return 0;
}

INCLUDE_ASM(comAddRequestRetProcB);
INCLUDE_ASM(comAddRequestRetSetC);
INCLUDE_ASM(comAddRequestRetSetD);
INCLUDE_ASM(comAddRequestRetSetE);

s32 comAddRequestRet0(void)
{
    return 0;
}

INCLUDE_ASM(comAddRequestRetDraw);
INCLUDE_ASM(comAddRequestRetProcC);
INCLUDE_ASM(comInitRequestFuncsDraw);
INCLUDE_ASM(comInitRequestFuncs);
INCLUDE_ASM(comReqAddToList);
INCLUDE_ASM(comReqSetCurWork);
INCLUDE_ASM(comReqSetCurWorkProc);
INCLUDE_ASM(comReqSetCurWorkProcB);
INCLUDE_ASM(comUpdateWinFuncsDraw);
INCLUDE_ASM(comUpdateWinFuncsProc);
INCLUDE_ASM(comUpdateWinFuncs);
INCLUDE_ASM(comResetSceneRun);

s32 comReqTextUpdate(comReqText_t *a1)
{
    comReqWork_t *state = &comReqWork;
    u32 flags;
    u32 mask;
    s32 bit;

    if (state->curWork->flags & 8) {
        a1->flags |= 8;
    }
    for (bit = 0; bit != 13; bit++) {
        flags = a1->flags;
        mask = 1u << bit;
        switch (flags & mask) {
        case 1:
            if (flags & 0x1000) {
                evtMesTextAdd(a1->text);
                a1->text = NULL;
                a1->flags &= ~0x1000;
                flags = a1->flags;
            }
            a1->flags = flags & ~mask;
            break;
        case 2: {
            s32 str = a1->str;

            if (flags & 0x1000) {
                evtMesTextAdd(a1->text);
                a1->text = NULL;
                a1->flags &= ~0x1000;
            }
            a1->str = str;
            comReqTextCreate(a1);
            a1->flags &= ~mask;
            break;
        }
        case 8:
        case 16:
        case 32:
            if (!(flags & 0x1000)) {
                break;
            }
            /* fall through */
        case 64:
            a1->flags = flags & ~mask;
            break;
        case 128:
            if (flags & 0x1000) {
                evtMesTextSetSpeed(a1->text, (u16)a1->n);
                a1->flags &= ~mask;
            }
            break;
        case 4096:
            if (flags & 0x20000) {
                comReqCurWork_t *cur = state->curWork;

                if (cur->flags & 0x20000) {
                    evtMesTextDraw(&comReqDrawLists[state->drawFlag][cur->value][cur->valueB], a1->text);
                }
            }
            break;
        }
    }
    return 0;
}

INCLUDE_ASM(comReqObjectMoveUpdate);

s32 comUpdateMesWindows(emtUpdateMesWindowWork_t *a1)
{
    comReqWork_t *work = &comReqWork;
    s32 bit;
    u32 flags;
    u32 mask;

    for (bit = 0; bit != 13; bit++) {
        flags = a1->mesFlags;
        mask = 1u << bit;
        switch (flags & mask) {
        case 1:
            if (flags & 0x1000) {
                comUpdateMesWindowsWork_t *windows;

                evtMesWinClose(a1->index);
                windows = a1->windows;
                a1->index = 0;
                if (windows != NULL) {
                    windows->flags |= 0x200;
                }
                a1->mesFlags &= ~0x1000u;
            }
            a1->mesFlags &= ~mask;
            break;
        case 2: {
            u16 *message = a1->message;

            if (flags & 0x1000) {
                comUpdateMesWindowsWork_t *windows;

                evtMesWinClose(a1->index);
                windows = a1->windows;
                a1->index = 0;
                if (windows != NULL) {
                    windows->flags |= 0x200;
                }
                flags = a1->mesFlags & ~0x1000u;
                a1->mesFlags = flags;
            }
            a1->message = message;
            if ((flags & 0x10000) && !(flags & 0x1000) && message != NULL) {
                a1->index = evtMesWinCreate(message, a1->x + work->rect[0], a1->y + work->rect[1]);
                a1->mesFlags = (a1->mesFlags & ~2u) | 0x1000;
            }
            a1->mesFlags &= ~mask;
            break;
        }
        case 0x400:
            if (flags & 0x1000) {
                emtUpdateMesWindow(a1);
            }
            break;
        case 0x800:
            if (flags & 0x1000) {
                emtSetMesKeyFlags(a1);
            }
            break;
        }
    }
    return 0;
}

INCLUDE_ASM(comInitForBattleTable);
INCLUDE_ASM(comGetBattleSetRec);

void scrSetReg(s32 index, s32 a2)
{
    scrRegs[index] = a2;
}

INCLUDE_ASM(comInitScriptWork);
INCLUDE_ASM(comCmdFindIndex);
INCLUDE_ASM(comCmd_CLS);
INCLUDE_ASM(comCmd_MES);
INCLUDE_ASM(comCmd_JMP);
INCLUDE_ASM(comCmd_RNDJMP2);
INCLUDE_ASM(comCmd_RNDJMP4);
INCLUDE_ASM(comCmd_MENUJMP);

void comCmd_REACTJMP(void)
{
    u8 *result;
    struct emtTask_tag *emtTask;

    scrSetCurrentBank(2);
    emtTask = comCmdScriptWork->emtTask;
    result = scrGetLabelPtr(-1, comCmdWork.comCmdCardLabel);
    emtTask->script = result;
}

INCLUDE_ASM(comCmd_BITJMP);
INCLUDE_ASM(comCmd_BITONJMP);
INCLUDE_ASM(comCmd_BITOFJMP);
INCLUDE_ASM(comCmd_SEXJMP);
INCLUDE_ASM(comCmd_CHRJMP);
INCLUDE_ASM(comCmd_MAPJMP);
INCLUDE_ASM(comCmd_LVJMP);
INCLUDE_ASM(comCmd_INTJMP);

#ifdef NON_MATCHING
/* 38 of 39 words differ: gcc keeps emotion (s0) and drops label after label==emotion; retail keeps label in s16; tried s32 and void, swapped compare; spurious func_08972808 in target */
void comCmd_JOYJMP(void)
{
    s32 emotion;
    s16 label;
    emtTask_t *task;

    emotion = emtGetEmotion(1);
    label = comCmdScriptWork->cardLabel;
    if (emotion == label) {
        if (label == emtGetEmotionMax()) {
            task = comCmdScriptWork->emtTask;
            btlWork->countC[1]++;
            task->script = (u8 *)scrGetLabelPtr(-1, comCmdScriptWork->x);
        } else {
            task = comCmdScriptWork->emtTask;
            task->script = (u8 *)scrGetLabelPtr(-1, comCmdScriptWork->x);
        }
    }
}
#else
INCLUDE_ASM(comCmd_JOYJMP);
#endif

#ifdef NON_MATCHING
/* 36 of 39 words differ: retest */
void comCmd_ANGJMP(void)
{
    s16 label;
    s32 max;
    comCmdScriptWork_t *work;

    if (emtGetEmotion(2) == (label = comCmdScriptWork->cardLabel)) {
        max = emtGetEmotionMax();
        work = comCmdScriptWork;
        if (label == max) {
            btlWork->countC[2]++;
            work->emtTask->script = (u8 *)scrGetLabelPtr(-1, work->x);
        } else {
            work->emtTask->script = (u8 *)scrGetLabelPtr(-1, work->x);
        }
    }
}
#else
INCLUDE_ASM(comCmd_ANGJMP);
#endif

INCLUDE_ASM(comCmd_FEARJMP);
INCLUDE_ASM(comCmd_DVLJMP);

#ifdef NON_MATCHING
/* 21 of 21 words differ: retest */
s32 comCmd_MXCNTJMP(void)
{
  s32 result;
  struct emtTask_tag *emtTask;
  result = comCmdMXCNTJMPGet();
  if (result == 1)
  {
    emtTask = comCmdScriptWork->emtTask;
    result = scrGetLabelPtr(-1, comCmdScriptWork->cardLabel);
    emtTask->script = (u8 *)result;
  }
  return result;
}
#else
INCLUDE_ASM(comCmd_MXCNTJMP);
#endif

INCLUDE_ASM(comCmd_MXCRDJMP);
INCLUDE_ASM(comCmd_ITEMJMP);

#ifdef NON_MATCHING
/* 21 of 21 words differ: nonmatch: result compare materialises li v1,1 vs move; 21 words */
s32 comCmd_MONEYJMP(void)
{
  s32 result;
  emtTask_t *emtTask;

  result = gwCheckMoneyMax();
  if ( result == 1 )
  {
    emtTask = comCmdScriptWork->emtTask;
    result = scrGetLabelPtr(-1, comCmdScriptWork->cardLabel);
    emtTask->script = (u8 *)result;
  }
  return result;
}
#else
INCLUDE_ASM(comCmd_MONEYJMP);
#endif

INCLUDE_ASM(comCmd_CALL);
INCLUDE_ASM(comCmd_RETURN);

#ifdef NON_MATCHING
/* 9 of 16 words differ: retest */
u16 *comCmd_WAIT(void)
{
  u16 *result;
  result = emtAddTask(comCmdScriptWork, 2);
  if (result)
  {
    result[5] = comCmdScriptWork->cardLabel;
  }
  return result;
}
#else
INCLUDE_ASM(comCmd_WAIT);
#endif

#ifdef NON_MATCHING
/* 10 of 16 words differ: nonmatch: extra instruction before return, branch offset 4 */
u16 *comCmd_BWAIT(void)
{
  u16 *result;
  u16 *v1;

  result = emtAddTask(comCmdScriptWork, 3);
  v1 = result;
  if ( result )
  {
    result = comCmdScriptWork;
    v1[5] = comCmdScriptWork->cardLabel;
  }
  return result;
}
#else
INCLUDE_ASM(comCmd_BWAIT);
#endif

INCLUDE_ASM(comCmd_PLRSET);
INCLUDE_ASM(comCmd_CMDDSP);

void comCmd_CMNDJMP(void)
{
    struct emtTask_tag *emtTask;

    if (comCmdWork.comCmdPartyCase == (s16)comCmdScriptWork->cardLabel) {
        emtTask = comCmdScriptWork->emtTask;
        emtTask->script = scrGetLabelPtr(-1, comCmdScriptWork->x);
    }
}

INCLUDE_ASM(comCmd_EQUIPJMP);
INCLUDE_ASM(comCmd_STTSJMP);
INCLUDE_ASM(comCmd_PTBLREADY);

void comCmd_WINDSP()
{
    emtCloseFaceWindow();
}

s32 comCmd_WINCLS(void)
{
    return emtShowFaceWindow();
}

void comCmd_HELPWINDSP(s32 a1)
{
    emtCloseHelpWindow();
}

s32 comCmd_HELPWINCLS(void)
{
    return emtEnableInFlag();
}

INCLUDE_ASM(comCmd_FACEDSP);
INCLUDE_ASM(comCmd_FACECLS);
INCLUDE_ASM(comCmd_FACEFADE);
INCLUDE_ASM(comCmd_BLKOUT);
INCLUDE_ASM(comCmd_BLKIN);
INCLUDE_ASM(comCmd_PLRMOVE);
INCLUDE_ASM(comCmd_PLRDIR);
INCLUDE_ASM(comCmd_OUT);
INCLUDE_ASM(comCmd_PLRANM);
INCLUDE_ASM(comCmd_DVLANM);
INCLUDE_ASM(comCmd_INTANM);

#ifdef NON_MATCHING
/* 22 of 33 words differ: returns char* of loop cursor/count (pseudocode shape, int-to-ptr cast); target rotates loop with addu v0,s0,s1 at top; tried void, result=&list[i] top */
char *comCmd_PRSDSP(void)
{
    char *result;
    s32 i;
    char count;
    u8 list[15];

    comGetTargetUnits((s16)comCmdScriptWork->cardLabel, &count, list);
    result = (char *)count;
    if (count > 0) {
        i = 0;
        result = list;
        do {
            ++i;
            comCmdPRSDSPProc(*result, NULL);
            result = &list[i];
        } while (i < count);
    }
    return result;
}
#else
INCLUDE_ASM(comCmd_PRSDSP);
#endif

void comCmd_PRSCLS(void)
{
    u8 count;
    u8 units[15];
    s32 i;

    comGetTargetUnits((s16)comCmdScriptWork->cardLabel, &count, units);
    for (i = 0; i < (s8)count; i++) {
        comResetUnitAnim(units[i], NULL);
    }
}

INCLUDE_ASM(comCmd_PRSJMP);
INCLUDE_ASM(comCmd_RESETANM);
INCLUDE_ASM(comCmd_VIEWMOVE);
INCLUDE_ASM(comCmd_DVLVOICE);
INCLUDE_ASM(comCmd_BITON);
INCLUDE_ASM(comCmd_BITOFF);

void comCmd_INTPLUS(s32 a1)
{
    emtAddEmotion(0, 1);
}

void comCmd_JOYPLUS(s32 a1)
{
    emtAddEmotion(1, 1);
}

INCLUDE_ASM(comCmd_ANGPLUS);
INCLUDE_ASM(comCmd_FEARPLUS);
INCLUDE_ASM(comCmd_STTSCHG);
INCLUDE_ASM(comCmd_REACTREC);
INCLUDE_ASM(comCmd_GETCARD);
INCLUDE_ASM(comCmd_GETITEM);
INCLUDE_ASM(comCmd_GETMNY);
INCLUDE_ASM(comCmd_CONTRACT);
INCLUDE_ASM(comCmd_HEAL);
INCLUDE_ASM(comCmd_DVLANG);
INCLUDE_ASM(comCmd_GETFOOL);
INCLUDE_ASM(comCmd_GETFREE);
INCLUDE_ASM(comCmd_DLGNGON);

u32 comCmd_DLGNGOFF(void)
{
    return comCmdWork.comCmdFlags &= ~2;
}

void comCmd_REACTEND(void)
{
    u8 *result;
    struct emtTask_tag *emtTask;

    scrSetCurrentBank(0);
    emtTask = comCmdScriptWork->emtTask;
    result = scrGetLabelPtr(-1, 8);
    emtTask->script = result;
}

void comCmd_TALKEND(void)
{
  u8 *result;
  emtTask_t *emtTask;

  scrSetCurrentBank(0);
  emtTask = comCmdScriptWork->emtTask;
  result = scrGetLabelPtr(-1, 9);
  emtTask->script = result;
}

INCLUDE_ASM(comCmd_BYE);
INCLUDE_ASM(comCmd_ESC);
INCLUDE_ASM(comCmd_DVLESC);

void comCmd_PLRTURN(void)
{
    u8 *result;
    struct emtTask_tag *emtTask;

    scrSetCurrentBank(0);
    emtTask = comCmdScriptWork->emtTask;
    result = scrGetLabelPtr(-1, 11);
    emtTask->script = result;
}

INCLUDE_ASM(comCmd_EMYTURN);

void comCmd_BTLEND(void)
{
    u8 *result;
    struct emtTask_tag *emtTask;

    scrSetCurrentBank(0);
    emtTask = comCmdScriptWork->emtTask;
    result = scrGetLabelPtr(-1, 13);
    emtTask->script = result;
}

INCLUDE_ASM(comCmd_ESELSET);

void comCmd_ESELDST(s32 a1)
{
    comOpenEselWinNop();
}

INCLUDE_ASM(comCmd_PSELSET);

void comCmd_PSELDST(s32 a1)
{
    btlGetPartyBufPreNop();
}

INCLUDE_ASM(comCmd_CSELSET);

void comCmd_CSELDST(s32 a1)
{
    comOpenPselWinNop();
}

INCLUDE_ASM(comCmd_PADJMP);

#ifdef NON_MATCHING
/* 16 of 22 words differ: nonmatch: 16 words, lb register order */
s32 comCmd_PLRNUMJMP(void)
{
  s32 result;
  emtTask_t *emtTask;

  result = (s16)comCmdScriptWork->cardLabel;
  if ( comCmdWork.comCmdRandFlag == result )
  {
    emtTask = comCmdScriptWork->emtTask;
    result = scrGetLabelPtr(-1, comCmdScriptWork->x);
    emtTask->script = (u8 *)result;
  }
  return result;
}
#else
INCLUDE_ASM(comCmd_PLRNUMJMP);
#endif

s32 comCmd_CMDJMP(void)
{
  s32 result;
  emtTask_t *emtTask;

  scrSetCurrentBank(1);
  emtTask = comCmdScriptWork->emtTask;
  result = scrGetLabelPtr(-1, comCmdWork.comCmdPartyCase);
  emtTask->script = (u8 *)result;
  return result;
}

INCLUDE_ASM(comCmd_DIALOGUE);

void comCmdSPRSETSet()
{
  comCmdWork.comCmdTargetBuf = 1;
}

void comCmd_UNKNOWN(s32 a1)
{
  comCmdWork.comCmdTargetBuf = 1;
}

INCLUDE_ASM(comCmd_SPRSET);

s32 comCmd_SPRRESET(void)
{
    return comResetSpriteAnims();
}

INCLUDE_ASM(comCmd_STATESET);

void comCmd_END(s32 a1)
{
}

void comCmd_ICONDSP(void)
{
    frmGetUnitPosProc(1);
}

INCLUDE_ASM(comCmd_ICONCLS);

void comCmd_ICONSET(void)
{
    s8 *id = comUnitListIds;
    s32 i;

    for (i = 0; i < comUnitLists[0]; i++) {
        comInitUnitListsProc(*id++);
    }
}

INCLUDE_ASM(comCmd_ICONRESET);
INCLUDE_ASM(comCmd_LOADEVE);
INCLUDE_ASM(comCmd_LOADSE);

void comCmd_LOADWAIT(s32 a1)
{
}

INCLUDE_ASM(comCmd_ERRORJMP);
INCLUDE_ASM(comCmd_DIRECTJMP);
INCLUDE_ASM(comCmd_FLDRESET);
INCLUDE_ASM(comCmd_INFLAGON);
INCLUDE_ASM(comCmd_INFLAGOFF);
INCLUDE_ASM(comCmd_INFLAGJMP);
INCLUDE_ASM(comCmd_NAMESET);
INCLUDE_ASM(comCmd_ITEMSET);
INCLUDE_ASM(comCmd_MNYSET);
INCLUDE_ASM(comCmd_EXPSET);
INCLUDE_ASM(comCmd_CARDSET);
INCLUDE_ASM(comCmd_NMBRSET);
INCLUDE_ASM(comCmd_FREESET);
INCLUDE_ASM(comCmd_RISASET);
INCLUDE_ASM(comCmd_ABITON);
INCLUDE_ASM(comCmd_BGMVOL);
INCLUDE_ASM(comCmd_BGBRGHT);
INCLUDE_ASM(comCmd_UNTBRGHT);

#ifdef NON_MATCHING
/* 59 aligned diffs: color dispatch layout, neutralization tails and saved registers */
void comCmd_USPOTON(void)
{
    u8 count;
    u8 ids[15];
    comCmdScriptWork_t *script;
    s32 color, messageColor;
    s32 i;
    s32 message;

    comGetTargetUnits(comCmdScriptWork->targetId, &count, ids);
    script = comCmdScriptWork;
    if (script->targetId != 0)
        goto testTargets;
    color = script->frames;
    switch (color) {
    case 0x000080:
    case 0x800000:
        if (script->r == 0)
            goto neutralize;
        break;
    }
    switch (color) {
    case 0:
        if (script->r == 128)
            goto neutralize;
        break;
    case 0x800080:
        if (script->r == 0)
            goto neutralize;
        break;
    }

testTargets:
    i = 0;
    if (__builtin_expect((s8)count > 0, 0))
        goto applyLoop;
    return;

neutralize:
    message = evtMesGetFlag();
    script = comCmdScriptWork;
    if (!message)
        goto setNeutral;
    messageColor = comCmdScriptWork->frames;
    if (messageColor == 0x000080)
        goto angerSpot;
    if (__builtin_expect(messageColor != 0x800000, 0))
        goto fearSpot;
    if (comCmdScriptWork->r == 0)
        emtAddEmotion(1, 2);
    script = comCmdScriptWork;
setNeutral:
    comCmdNeutralizeSpot(script);
neutralTargets:
    if ((s8)count <= 0)
        return;
    i = 0;
applyLoop:
    do {
        s8 id = ids[i++];
        script = comCmdScriptWork;
        comCmdUSPOTONProc(id, script->x, script->spotGreen, script->spotBlue,
                        script->r, script->framesB, NULL);
    } while (i < (s8)count);
    return;

fearSpot:
    if (messageColor != 0)
        goto setNeutral;
    if (comCmdScriptWork->r != 128)
        goto setNeutral;
    emtAddEmotion(3, 2);
    comCmdNeutralizeSpot(comCmdScriptWork);
    goto neutralTargets;

angerSpot:
    if (comCmdScriptWork->r != 0)
        goto setNeutral;
    emtAddEmotion(2, 2);
    comCmdNeutralizeSpot(comCmdScriptWork);
    goto neutralTargets;
}
#else
INCLUDE_ASM(comCmd_USPOTON);
#endif

INCLUDE_ASM(comCmd_USPOTOFF);
INCLUDE_ASM(comCmd_FSPOTON);
INCLUDE_ASM(comCmd_FSPOTOFF);
INCLUDE_ASM(comCmd_ESPOTON);
INCLUDE_ASM(comCmd_ESPOTOFF);
INCLUDE_ASM(comCmd_CMPRJMP);

void comCmd_FRAMERATE2(void)
{
    comSetFrameRate(2);
}

void comCmd_FRAMERATE1(void)
{
    comSetFrameRate(1);
}

INCLUDE_ASM(comCmd_BOSOSET);
INCLUDE_ASM(comCmd_Dispatch);
INCLUDE_ASM(comCmd_CANCEL);
INCLUDE_ASM(comCmd_REGISTER);
INCLUDE_ASM(comCmd_RNDMES3);
INCLUDE_ASM(comCmd_INTMES);
INCLUDE_ASM(comCmd_JOYMES);
INCLUDE_ASM(comCmd_ANGMES);
INCLUDE_ASM(comCmd_FEARMES);
INCLUDE_ASM(comCmd_CONTJMP);
INCLUDE_ASM(comClearCmdWork);
INCLUDE_ASM(comResetCmdFlags);
INCLUDE_ASM(comCheckTargetListed);

s32 comCheckTargetListedCalc(const void *a, const void *b)
{
    u32 v2 = *(const u16 *)a;
    u32 v3 = *(const u16 *)b;

    if (v2 < v3) {
        return 1;
    }
    if (v2 > v3) {
        return -1;
    }
    return 0;
}

INCLUDE_ASM(comCheckTargetListedLoad);
INCLUDE_ASM(comCmdDVLANGProc);
INCLUDE_ASM(comSortTargetList);
INCLUDE_ASM(comInitPlayerAnimWork);
INCLUDE_ASM(comStartPlayerAnim);
INCLUDE_ASM(comCmdUSPOTONProc);
INCLUDE_ASM(comResetUnitAnimProc);
INCLUDE_ASM(comResetUnitAnimProcB);
INCLUDE_ASM(comCmdPRSDSPProc);
INCLUDE_ASM(comResetUnitAnim);
INCLUDE_ASM(comCreatePersonaSpr);
INCLUDE_ASM(comPlayerAnimCmd_SetDir);
INCLUDE_ASM(comPlayerAnimCmd_SetAnim);
INCLUDE_ASM(comPlayerAnimCmdTableProcId3);
INCLUDE_ASM(comPlayerAnimCmdTableProcId4);
INCLUDE_ASM(comPlayerAnimCmd_End);
INCLUDE_ASM(comClearPlayerAnimWork);
INCLUDE_ASM(comClearPlayerAnimWorkProc);
INCLUDE_ASM(comClearPlayerAnimWorkProcB);
INCLUDE_ASM(comRunPlayerAnimCmdsProc);
INCLUDE_ASM(comRunPlayerAnimCmdsProcB);
INCLUDE_ASM(comRunPlayerAnimCmds);
INCLUDE_ASM(comUpdatePlayerAnims);
INCLUDE_ASM(comInitUnitMoves);

#ifdef NON_MATCHING
/* Typed clear callback dispatch plus loop induction and scheduling (132 positional words differ; 144 vs 140 words) */
void comUpdateUnitMoves(void)
{
    comUnitMove_t *move = comUnitMoves;

    do {
        comUnitMovePayload_t *payload = &move->payload;
        u8 *active = &move->active;
        u8 index = payload->index;
        frmUnit_t *unit = &frmUnitWork->unit[index];
        u8 state = *active;
        comUnitMoveUpdateFn update;
        comUnitMoveEndFn end;

        if (state == 1) {
            s32 *busy = comUnitMoveBusy;
            union {
                btlVoiceLoadFuncsWork_t voice;
                btlEncounterResClearField2Work_t clear;
            } args;
            s32 frames, x, z, y, pad;
            u8 type;
            comUnitMoveStartEntry_t *entry;
            s32 finished;

            if (busy[0] & (s32)(1u << (index & 31)))
                continue;
            frames = payload->frames * busy[1];
            type = move->type;
            entry = &comUnitMoveStartTable[type];
            z = payload->target.z * 8;
            x = payload->target.x * 8;
            pad = unit->drawPosition.pad;
            y = unit->drawPosition.vy;
            args.voice.fusionUnits = index;
            args.voice.movePosition.pad = pad;
            args.voice.movePosition.vy = y;
            args.voice.movePosition.vz = -z;
            args.voice.movePosition.vx = x;
            args.voice.moveFrames = frames;
            if (type == 4) {
                /* The clear thunk leaves the nonzero call target in v0. */
                entry->clear(&args.clear);
                finished = 1;
            } else {
                finished = entry->start(&args.voice);
            }
            if (finished)
                unit->unitsFlags |= 0x80;
            comUnitMoveBusy[0] |= 1u << (payload->index & 31);
            move->active = 2;
        } else if (state != 2) {
            continue;
        }

        if (!(unit->unitsFlags & 0x80)) {
            update = comUnitMoveUpdateTable[move->type];
            if (update != NULL)
                update(move);
        } else {
            u8 *status;
            s32 busy;

            end = comUnitMoveEndTable[move->type];
            if (end != NULL)
                end(move);
            unit->unitsFlags &= ~0x80;
            busy = comUnitMoveBusy[0];
            status = move->status;
            memcpy(&unit->w, &payload->target, sizeof(unit->w));
            comUnitMoveBusy[0] = busy & ~(1u << (payload->index & 31));
            if (status != NULL) {
                *status = 2;
                move->status = NULL;
            }
            *active = 0;
        }
    } while (++move != &comUnitMoves[10]);
}
#else
INCLUDE_ASM(comUpdateUnitMoves);
#endif

s32 comSetUnitMoveSpeed(s32 speed)
{
    s32 old = comUnitMoveBusy[1];

    comUnitMoveBusy[1] = speed;
    return old;
}

INCLUDE_ASM(comSetUnitMoveSpeedProc);

s32 comUnitMoveStartId0(btlVoiceLoadFuncsWork_t *work)
{
    return btlVoiceLoadFuncsProcId0(work);
}

s32 comUnitMoveStartId1(btlVoiceLoadFuncsWork_t *work)
{
    return btlVoiceLoadFuncsProcId1(work);
}

s32 comUnitMoveStartId2(btlVoiceLoadFuncsWork_t *work)
{
    return btlVoiceLoadFuncsProcId2(work);
}

s32 comUnitMoveStartId3(btlVoiceLoadFuncsWork_t *work)
{
    return btlVoiceLoadFuncsProcId3(work);
}

void comUnitMoveStartId4(btlEncounterResClearField2Work_t *work)
{
    btlFreeEncounterResClearField2(work);
}

INCLUDE_ASM(comUpdateUnitWalkStep);
INCLUDE_ASM(comEndUnitWalk);

#ifdef NON_MATCHING
/* 13 of 15 words differ: still open: comUnitMoveBusy[1]/comUnitMoveSpeed separate externs, retail sw 4(Busy base); 13 off with typed loop */
void comClearUnitMoves(void)
{
    comUnitMove_t *p;

    comUnitMoveSpeed = 1;
    comUnitMoveBusy[0] = 0;
    for (p = comUnitMoves; p != &comUnitMoves[10]; p++) {
        p->active = 0;
    }
}
#else
INCLUDE_ASM(comClearUnitMoves);
#endif

INCLUDE_ASM(comAddSpotEffect);
INCLUDE_ASM(comResetSelWinProc);
INCLUDE_ASM(comResetSelWin);

#ifdef NON_MATCHING
/* 12 of 11 words differ: nonmatch: needs struct for 0x8CFC9F0 globals (header_gaps.tsv) and void return (proto_fixes.tsv); bool removed */
s32 comClearSelWin(void)
{
    u8 *p = comSelWinState.entryResult;

    comSelWinState.resetFlag = 0;
    comSelWinState.cur->flags = 0;
    if (p != NULL) {
        *p = 2;
    }
    comSelWinState.entryResult = NULL;
}
#else
INCLUDE_ASM(comClearSelWin);
#endif

INCLUDE_ASM(comUpdateSelWin);
INCLUDE_ASM(comSelWinRunEntryProc);
INCLUDE_ASM(comSelWinRunEntry);
INCLUDE_ASM(comSelWinPlayMoveSe);
INCLUDE_ASM(comSelWinDecide);

s32 comSelWinUndo(void)
{
    comSelWinState.result = 2;
    comSelWinState.cur->flags |= 0x40;
    return sndPlaySe(0, 1);
}

s32 comSelWinCancel(void)
{
    comSelWinState.result = 3;
    comSelWinState.cur->flags |= 0x40;
    return sndPlaySe(0, 1);
}

void comSelWinDecideNop(void)
{
}

INCLUDE_ASM(comGetSelWinResult);
INCLUDE_ASM(comGetSelWinResultCalc);
INCLUDE_ASM(comSetPartyCaseMes);
INCLUDE_ASM(comCselWinSetChoices);

void comGetSelWinResultNopSet(s16 flags)
{
    btlWork->personality = (sysGameWork.demonAnalyzed[flags & 0x7FFF] >> 4) & 1;
}

void comGetSelWinResultNop(s32 a1)
{
}

void btlDrawTargetPersonalityPreNop(s32 a1)
{
}

void comGetSelWinResultNopB(s32 a1, s32 a2, s32 a3)
{
}

#ifdef NON_MATCHING
/* personality flag loads and counted-loop scheduling (18 aligned differences) */
void btlDrawTargetPersonality(s32 shown, s32 x, s32 y, s16 id, u32 layer, u32 color)
{
    u16 index = id;
    stsDemonPersonalityRec_t *demon;
    u16 flags;
    char *name;
    s16 drawX;

    if (shown == 0) {
        goto hidden;
    }
    demon = &stsDemonPersonality[index & 0x7FFF];
    flags = demon->value;
    if ((s16)flags < 0) {
        goto special;
    }
    if (flags == 0) {
        goto empty;
    }
    {
        s32 i = 0;
        s32 count = 8;
        s32 limit = 255;
        do {
            s32 which = i++;
            if (((s32)demon->value >> which) & 1) {
                s32 width = fontDrawMesStr(datGetName(22, which + 61), x, y, 14, 19, layer, color, -1, limit);
                x = x + width * 14 + 14;
            }
        } while (i != count);
    }
    return;

hidden:
    name = datGetName(21, 11);
    drawX = x + 63;
drawPlain:
    fontDrawStr(name, drawX, y, 14, 19, layer, color, -1, 255);
    return;

empty:
    name = datGetName(22, 100);
    drawX = x;
    goto drawPlain;

special:
    name = datGetName(22, ((flags >> 8) & 0x7F) + 113);
    fontDrawMesStr(name, x, y, 14, 19, layer, color, -1, 255);
}
#else
INCLUDE_ASM(btlDrawTargetPersonality);
#endif

s32 comEselWinFuncIdSet(s16 a1)
{
    btlWork->personality = (sysGameWork.demonAnalyzed[a1 & 0x7FFF] >> 4) & 1;
}

#ifdef NON_MATCHING
/* Instruction scheduling in the state and cursor initialization */
void *comResetSelWin_0(void)
{
    comCurSelWin_t *buf = &comSelWinBuf;

    comSelWinState.cur = buf;
    comSelWinState.resetFlag = 0;
    comSelWinState.result = 0;
    comSelWinState.entryResult = 0;
    return buf;
}
#else
INCLUDE_ASM(comResetSelWin_0);
#endif

INCLUDE_ASM(comOpenSelWin);

#ifdef NON_MATCHING
/* 12 of 11 words differ: nonmatch: needs struct for 0x8CFC9F0 globals (header_gaps.tsv) and void return (proto_fixes.tsv); bool removed */
s32 comClearSelWin_0(void)
{
    u8 *p = comSelWinState.entryResult;

    comSelWinState.resetFlag = 0;
    comSelWinState.cur->flags = 0;
    if (p != NULL) {
        *p = 2;
    }
    comSelWinState.entryResult = NULL;
}
#else
INCLUDE_ASM(comClearSelWin_0);
#endif

#ifdef NON_MATCHING
/* 12 of 11 words differ: nonmatch: needs struct for 0x8CFC9F0 globals (header_gaps.tsv) and void return (proto_fixes.tsv); bool removed */
s32 comClearSelWin_1(void)
{
    u8 *p = comSelWinState.entryResult;

    comSelWinState.resetFlag = 0;
    comSelWinState.cur->flags = 0;
    if (p != NULL) {
        *p = 2;
    }
    comSelWinState.entryResult = NULL;
}
#else
INCLUDE_ASM(comClearSelWin_1);
#endif

INCLUDE_ASM(comOpenEselWin);

void comOpenEselWinNop(void)
{
}

INCLUDE_ASM(comEselWinFuncId0);

s32 comEselWinFuncId1(void)
{
    return comSelWinPlayMoveSe();
}

INCLUDE_ASM(comEselWinDecideConfig);
INCLUDE_ASM(comEselWinFuncTableProcId3);
INCLUDE_ASM(comEselWinFuncId4);

#ifdef NON_MATCHING
/* 1 of 2 words differ: template j_rand */
void comEselWinFuncId5(void)
{
    comSelWinDecideNop();
}
#else
INCLUDE_ASM(comEselWinFuncId5);
#endif

INCLUDE_ASM(comEselWinFuncTableProcId6);

void btlGetPartyBufPreNop(void)
{
}

INCLUDE_ASM(comPselWinMove);
INCLUDE_ASM(comPselWinCancel);
INCLUDE_ASM(comPselWinConfirm);
INCLUDE_ASM(comPselWinClose);

btlGetPartyBufWork_t *btlGetPartyBuf(void)
{
    return &btlPartyBuf;
}

INCLUDE_ASM(comPselWinReset);
INCLUDE_ASM(comOpenPselWin);
INCLUDE_ASM(comPselWinOpen);
INCLUDE_ASM(comPselWinDecide);
INCLUDE_ASM(comPselWinUndo);

void comOpenPselWinNop(void)
{
}

s32 comCselWinFuncId0(s32 a1)
{
    return comSelWinRunEntry(a1);
}

INCLUDE_ASM(comCselWinSetPos);
INCLUDE_ASM(comCselWinFuncTableProcId2);
INCLUDE_ASM(comCselWinFuncTableProcId3);
INCLUDE_ASM(comCselWinFuncId4);

#ifdef NON_MATCHING
/* 1 of 2 words differ: template j_rand */
void comCselWinFuncId5(void)
{
    comSelWinDecideNop();
}
#else
INCLUDE_ASM(comCselWinFuncId5);
#endif

void comCselWinFuncTableProcId6(void)
{
    comClearSelWin_1();
    comOpenPartyChoiceWinWait();
}

s16 *comGetCselWinFlags(void)
{
    return &comCselWinFlags;
}

INCLUDE_ASM(comOpenCselWin);
