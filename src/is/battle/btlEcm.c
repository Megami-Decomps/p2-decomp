#include "common.h"
#include "battle/btlCamera.h"
#include "battle/btlEcm.h"
#include "battle/btlProject.h"
#include "encount/encRoll.h"
#include "section/bss_0001.h"
#include "title/ttlScreen.h"

INCLUDE_ASM(btlEcmInit);
INCLUDE_ASM(btlEcmStart);
INCLUDE_ASM(btlEcmStop);
INCLUDE_ASM(btlEcmGetStageId);
INCLUDE_ASM(btlEcmCheckBattleList);

void btlEcmCheckBattleListNop(void)
{
}

INCLUDE_ASM(btlEcmCheckRunning);
INCLUDE_ASM(btlEcmUpdate);
INCLUDE_ASM(btlEcmAddWait);
INCLUDE_ASM(btlEcmWaitInit);
INCLUDE_ASM(btlEcmWaitUpdate);
INCLUDE_ASM(btlEcmFindWait);
INCLUDE_ASM(btlEcmLookupCharId);
INCLUDE_ASM(btlEcmFindTriggers);
INCLUDE_ASM(btlEcmEnablePartyTrigger);
INCLUDE_ASM(btlEcmRequestEndEvent);
INCLUDE_ASM(btlEcmCheckPartyMask);
INCLUDE_ASM(btlEcmSetUnitPositions);
INCLUDE_ASM(btlEcmLoadEntry);
INCLUDE_ASM(btlEcmSetLoadBuffer);
INCLUDE_ASM(btlEcmRequestLoad);
INCLUDE_ASM(btlEcmUpdateLoad);
INCLUDE_ASM(btlEcmCheckLoading);

u16 *btlEcmGetPartyFormation()
{
  return encGetGroup(btlEcmEventTable[8 * btlEcmWork->battleId + 1]);
}

u32 *btlEcmGetEnemyFormation(void)
{
  return btlEcmGetFormationRec(btlEcmEventTable[8 * btlEcmWork->battleId + 2]);
}

INCLUDE_ASM(btlEcmGetEventEnemy);

void btlEcmGetEventEnemyNop(void)
{
}

INCLUDE_ASM(btlEcmFreeEventObjs);

void btlEcmFreeEventObjsNop(void)
{
}

INCLUDE_ASM(btlEcmGetBossIndex);
INCLUDE_ASM(btlEcmCheckGuestUnit);
INCLUDE_ASM(btlEcmAddGuestUnits);
INCLUDE_ASM(btlEcmCheckGuestEvent);
INCLUDE_ASM(btlEcmCheckTriggerEnemy);
INCLUDE_ASM(btlEcmCheckStartTrigger);
INCLUDE_ASM(btlEcmCheckTriggers);
INCLUDE_ASM(btlEcmResolveCharId);
INCLUDE_ASM(btlEcmResolveCharIdRaw);
INCLUDE_ASM(btlEcmMakeObjId);
INCLUDE_ASM(btlEcmCmdSetview);

s32 btlEcmCheckFileBusy(void)
{
    return j_fileGetBnpBusy();
}

INCLUDE_ASM(btlEcmMatchWaitKey);
INCLUDE_ASM(btlEcmCmdPload);

s32 btlEcmCheckLoadDone(void *args)
{
  return btlEffectLoadNext() != 1;
}

INCLUDE_ASM(btlEcmCmdMload);
INCLUDE_ASM(btlEcmPlayDemonSe);
INCLUDE_ASM(btlEcmCheckSeLoaded);
INCLUDE_ASM(btlEcmWaitSeLoaded);
INCLUDE_ASM(btlEcmStopDemonSe);
INCLUDE_ASM(btlEcmCmdEvent);

s32 btlEcmCheckCameraMove(void *args)
{
    return btlCameraCheckBusy() == 1;
}

s32 btlEcmCheckCameraTurn(void *args)
{
    return btlEcmCheckCameraTurnGet() == 1;
}

INCLUDE_ASM(btlEcmCmdHiki);
INCLUDE_ASM(btlEcmCmdCamera);
INCLUDE_ASM(btlEcmCmdCenter);
INCLUDE_ASM(btlEcmCmdScr);

s32 btlEcmCheckCameraBusy(void *args)
{
    return btlCameraCheckBusy() == 1;
}

INCLUDE_ASM(btlEcmCmdCharatoumei);
INCLUDE_ASM(btlEcmClearVars);
INCLUDE_ASM(btlEcmCmdBukiparg);
INCLUDE_ASM(btlEcmCmdBankload);
INCLUDE_ASM(btlEcmFindUnitByChar);
INCLUDE_ASM(btlEcmWaitHoldColor);
INCLUDE_ASM(btlEcmCmdFocus);
INCLUDE_ASM(btlEcmCmdBukiset);
INCLUDE_ASM(btlEcmWaitPcome);
INCLUDE_ASM(btlEcmCmdCharawait);
INCLUDE_ASM(btlEcmCmdAnime);
INCLUDE_ASM(btlEcmSetCharAnim);
INCLUDE_ASM(btlEcmCmdBankparg);
INCLUDE_ASM(btlEcmCmdMove);
INCLUDE_ASM(btlEcmWaitMove);
INCLUDE_ASM(btlEcmCmdMuki);
INCLUDE_ASM(btlEcmCmdAnimeoff);
INCLUDE_ASM(btlEcmCmdPanime);
INCLUDE_ASM(btlEcmWaitPanime);
INCLUDE_ASM(btlEcmCmdCharadel);
INCLUDE_ASM(btlEcmCmdPatack);
INCLUDE_ASM(btlEcmPatackTask);
INCLUDE_ASM(btlEcmCmdPcome);
INCLUDE_ASM(btlEcmCmdPdel);
INCLUDE_ASM(btlEcmBankloadTask);
INCLUDE_ASM(btlEcmCmdCharaset);
INCLUDE_ASM(btlEcmSetUnitBank);
INCLUDE_ASM(btlEcmPloadTask);
