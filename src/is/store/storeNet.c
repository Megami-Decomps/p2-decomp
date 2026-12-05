#include "common.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "contact/comCmd.h"
#include "effect/efcOhm.h"
#include "effect/efcRagnarok.h"
#include "effect/efcSealsRaid.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "section/sceStub_text.h"
#include "store/storeNet.h"

static inline u32 storeCountCartEntries(void)
{
    storePsnCartEntry_t *entry = storePsnWork.cartEntries;
    u32 count = 0;

    do {
        count += entry++->active == 1;
    } while (entry != storePsnWork.cartEntries + 16);
    return count;
}

static inline void adhocSetTransferWorkState(adhocTransferWork_t *work, s32 state)
{
    s32 previous = work->state;
    work->state = state;
    work->previousState = previous;
}
static inline void adhocReportTransferError(adhocTransferWork_t *work, s32 error)
{
    s32 result = adhocStartMsgDialog(error);
    printf(lit_SStartErrorDiarogXN_08c16fa8, result);
    if (result >= 0) {
        adhocSetTransferWorkState(work, 9);
    } else {
        adhocTermTransfer();
        if (work->sema >= 0) {
            sceKernelDeleteSema(work->sema);
            work->sema = -1;
        }
        if (adhocDisconnect() >= 0) {
            adhocSetTransferWorkState(work, 8);
        } else {
            adhocSetTransferWorkState(work, 0);
        }
    }
}

INCLUDE_ASM(dbgTransTestUpdate);
INCLUDE_ASM(adhocSetTransferState);

s32 adhocGetTransferState(void)
{
    return adhocTransferState;
}

s32 adhocGetSendSize(void)
{
    return adhocSendSize;
}

INCLUDE_ASM(adhocUpdateTransferInputProc);
INCLUDE_ASM(adhocStopTransfer);
INCLUDE_ASM(adhocInitTransfer);

#ifdef NON_MATCHING
/* Duplicated poll and error blocks are laid out in a different order, and transfer-work registers differ (113 positional words; size +1). */
s32 adhocUpdateTransfer(void)
{
    adhocTransferWork_t *work = &adhocTransferWork;
    s32 result;

    switch (work->state) {
    case 3:
        result = adhocCheckChildRequest();
        if (result < 0) {
            adhocReportTransferError(work, result);
        } else if (result == 0) {
            goto delay;
        } else if (result == 1) {
            adhocSetTransferWorkState(work, 10);
        }
        break;
    case 5:
        result = adhocGetParentList();
        if (result < 0) {
            adhocReportTransferError(work, result);
        } else if (result == 0) {
            goto delay;
        } else if (result == 1) {
            adhocTransferInitChild();
        }
        break;
    }
    return work->state == 0;

delay:
    sceKernelDelayThread(100000);
    return work->state == 0;
}
#else
INCLUDE_ASM(adhocUpdateTransfer);
#endif

INCLUDE_ASM(adhocStartSend);
INCLUDE_ASM(adhocStartReceive);
INCLUDE_ASM(adhocRunNetconf);
INCLUDE_ASM(adhocTransferAbort);
INCLUDE_ASM(adhocStartTransfer);
INCLUDE_ASM(adhocUpdateTransferState);
INCLUDE_ASM(adhocUnloadTransferModule);
INCLUDE_ASM(adhocLoadTransferModule);
INCLUDE_ASM(adhocTransferCallback);
INCLUDE_ASM(adhocCheckTransferAbort);
INCLUDE_ASM(adhocUpdateTransferStateSet);
INCLUDE_ASM(netTerm);
INCLUDE_ASM(adhocDisconnect);
INCLUDE_ASM(net_init);
INCLUDE_ASM(adhocUpdateTransferInput);
INCLUDE_ASM(ttlQuestNetSetRecvBuf);

s32 adhocDisconnectRet1(s32 a1)
{
    return 1;
}

void adhocDisconnectNop(void)
{
}

INCLUDE_ASM(adhocParentReadData);
INCLUDE_ASM(adhocChildWriteData);
INCLUDE_ASM(adhocTermTransfer);

char *adhocGetPeerName(void)
{
    return &adhocPeerName;
}

s32 adhocStartTransferParent(s32 a1)
{
    s32 inited;

    inited = sceNetAdhocTransferInitParent(1024);
    if (inited < 0
        || (inited = sceNetAdhocTransferCreateParent(0, 0), inited < 0)
        || (inited = sceNetAdhocTransferStartParent(16, 16), inited < 0)) {
        sceNetAdhocTransferStopParent();
        sceNetAdhocTransferDeleteParent();
        sceNetAdhocTransferTermParent();
    }
    return inited;
}

INCLUDE_ASM(adhocCheckChildRequest);
INCLUDE_ASM(adhocThreadTransferParent);
INCLUDE_ASM(adhocTransferInitParent);

s32 adhocStartTransferChild(s32 a1)
{
    s32 inited;

    inited = sceNetAdhocTransferInitChild(1024);
    if (inited < 0
        || (inited = sceNetAdhocTransferCreateChild(0, 0), inited < 0)
        || (inited = sceNetAdhocTransferStartChild(16, 16), inited < 0)) {
        sceNetAdhocTransferStopChild();
        sceNetAdhocTransferDeleteChild();
        sceNetAdhocTransferTermChild();
    }
    return inited;
}

INCLUDE_ASM(adhocGetParentList);
INCLUDE_ASM(adhocThreadTransferChild);
INCLUDE_ASM(adhocTransferInitChild);
INCLUDE_ASM(adhocStartNetconf);
INCLUDE_ASM(netUpdateNetconf);
INCLUDE_ASM(adhocStartMsgDialog);
INCLUDE_ASM(netUpdateMsgDialog);
INCLUDE_ASM(netInitOskParams);
INCLUDE_ASM(netUpdateOsk);
INCLUDE_ASM(adhocGetOskText);
INCLUDE_ASM(storeThreadDelete);
INCLUDE_ASM(storeSendMsg);
INCLUDE_ASM(storeThreadNpGuiCommerceProc);
INCLUDE_ASM(storeThreadNpGuiCommerce2);
INCLUDE_ASM(storeInit);

s32 storeStepInitRet0Id9(void)
{
    return 0;
}

INCLUDE_ASM(storeStepInitRetIdSet);

void storeStepPreUpdateNopId9(void)
{
}

void storeStepUpdateNopId9(void)
{
}

void storeCheckApctlErrorArg5(void)
{
    storeCheckApctlError(5);
}

s32 storeStepInitRet0Id6(void)
{
    return 0;
}

INCLUDE_ASM(storeDisconnectApctl);

void j_storeTermNet(void)
{
    storeTermNet();
}

INCLUDE_ASM(storeCheckApctlDisconnect);
INCLUDE_ASM(storeUnloadNetModules);
INCLUDE_ASM(storeLoadNetModules);

s32 storeStepInitRet0Id2(void)
{
    return 0;
}

void storeLoadNetModulesNop(void)
{
}

INCLUDE_ASM(storeShowErrorDialog);

void storeUpdateMsgDialog(void)
{
    s32 Status;

    Status = sceUtilityMsgDialogGetStatus();
    if (Status == 2) {
        sceUtilityMsgDialogUpdate(1);
    } else if (Status == 3) {
        sceUtilityMsgDialogShutdownStart();
    } else if (!Status) {
        storeMsgDialogDone = 1;
    }
}

INCLUDE_ASM(storeCheckMsgDialogDone);
INCLUDE_ASM(storeOpenMsgDialog);
INCLUDE_ASM(storeApctlHandler);
INCLUDE_ASM(storeGetApctlState);
INCLUDE_ASM(storeCheckApctlError);
INCLUDE_ASM(storeTermNet);

s32 storeStepInitRet0Id3(void)
{
    return 0;
}

void j_storeTermNetB(void)
{
    storeTermNet();
}

INCLUDE_ASM(storeInitNet);
INCLUDE_ASM(storeUpdateNetconf);
INCLUDE_ASM(storeCheckNetconfDone);

s32 storeGetNpSigninState(s32 a1)
{
  return storeNpSigninState;
}

s32 storeCheckNetconfDoneGetValue(void)
{
    return storeCheckNetconfDoneValue;
}

s32 storeStepInitRet0Id1(void)
{
    return 0;
}

void storeStepEnterClearValueId1()
{
  storeStepEnterValue1 = 0;
}

void storeStepPreUpdateNopId1(void)
{
}

void storeStepUpdateNopId1(void)
{
}

INCLUDE_ASM(storeReadPad);
INCLUDE_ASM(storeFormatErrorTextGet);
INCLUDE_ASM(storeFormatErrorText);
INCLUDE_ASM(storeStepInitRetIdGet);

s32 storeStepInitRet0Id11(void)
{
    return 0;
}

void storeStepInitRetIdSetB(void)
{
    D_08D34C60 = 0;
    D_08D34C5C = 0;
}

void storeStepPreUpdateNopId11(void)
{
}

void storeStepUpdateNopId11(void)
{
}

void storeCheckApctlErrorArg5_0(void)
{
    storeCheckApctlError(5);
}

INCLUDE_ASM(storeTermNp);
INCLUDE_ASM(storeInitNp);

s32 storeStepInitRet0Id4(void)
{
    return 0;
}

void netTermNp(void)
{
    storeTermNp();
}

INCLUDE_ASM(storeEnterNpSignin);
INCLUDE_ASM(storeUpdateNpSignin);
INCLUDE_ASM(storeCheckSignIn);

s32 storeStepInitRet0Id5(void)
{
    return 0;
}

void storeStepTermNopId5(void)
{
}

void storeStepEnterNopId5(void)
{
}

void j_storeTermNp(void)
{
    storeTermNp();
}

void storeChangeStepArg6(void)
{
    storeChangeStep(6);
}

INCLUDE_ASM(storeSetPsnRequest);

s32 storeStepInitRet0Id15(void)
{
    return 0;
}

void storeSetPsnRequestNop(void)
{
}

INCLUDE_ASM(storeInitPsn);
INCLUDE_ASM(storeFreePsnBuf);
INCLUDE_ASM(storeUpdatePsn);
INCLUDE_ASM(storeCheckParentalControl);
INCLUDE_ASM(storeSetPsnFieldcSet);
INCLUDE_ASM(storeSetPsnField9c);

s32 storeStepInitRet0Id0(void)
{
    return 0;
}

void storeStepEnterNopId0(void)
{
}

void storeStepPreUpdateNopId0(void)
{
}

void storeStepUpdateNopId0(void)
{
}

INCLUDE_ASM(storeDebugPrintf);
INCLUDE_ASM(storeDebugPrintAt);
INCLUDE_ASM(storeDebugPrintField);
INCLUDE_ASM(storeDrawCartCount);
INCLUDE_ASM(sysDebugPrintf);
INCLUDE_ASM(storeDumpProductInfo);
INCLUDE_ASM(storeClearPsnWork);

s32 storeClearPsnWorkRet0(void)
{
    return 0;
}

INCLUDE_ASM(storeClearPsnWorkRetProc);
INCLUDE_ASM(storeClearPsnWorkRetCalc);
INCLUDE_ASM(storeDrawCartCountCalc);
INCLUDE_ASM(storeStepInitRetIdInit);

s32 storeStepInitRet0Id12(void)
{
    return 0;
}

INCLUDE_ASM(storeStepInitRetIdSetC);

void storeStepPreUpdateNopId12(void)
{
}

void storeStepUpdateNopId12(void)
{
}

void storeCheckApctlErrorArg5_1(void)
{
    storeCheckApctlError(5);
}

#ifdef NON_MATCHING
/* 62 aligned differences: cart scan and memcpy loop scheduling */
s32 storeCheckApctlErrorArgInit(u32 index)
{
    u32 last = storeCountCartEntries() - 1;
    u32 clearIndex = index;
    u32 count;

    if (index < last)
        goto shift;
clear:
    memset(&storePsnWork.cartEntries[clearIndex], 0, sizeof(storePsnCartEntry_t));
    count = storeCountCartEntries();
    if ((u32)storePsnWork.cartCursor >= count)
        storePsnWork.cartCursor = storeCountCartEntries() - 1;
    return 0;

shift:
    {
        u32 offset = index * sizeof(storePsnCartEntry_t);
        u8 *dst = (u8 *)&storePsnWork.cartEntries + offset;
        const storePsnCartEntry_t *src = &storePsnWork.cartEntries[index + 1];
        u32 remaining = last - index;
        u32 i = 0;

        do {
            memcpy(dst, src, sizeof(*src));
            ++src;
            dst += sizeof(*src);
        } while (++i != remaining);
        clearIndex = index + remaining;
    }
    goto clear;
}
#else
INCLUDE_ASM(storeCheckApctlErrorArgInit);
#endif

INCLUDE_ASM(storeChangeStepProc);
INCLUDE_ASM(storeChangeStep);

s32 storeGetPsnField2034()
{
  return storePsnWork.psnField2034Value;
}

void storeSetPsnField2034(s32 a1)
{
  storePsnWork.psnField2034Value = a1;
}

INCLUDE_ASM(storeUpdate);
INCLUDE_ASM(storeRunStartFuncs);
INCLUDE_ASM(storeStart);
