#include "common.h"
#include "battle/btlCamera.h"
#include "battle/btlEcm.h"
#include "battle/btlFusionUnit.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "casino/bngBingo.h"
#include "effect/efcSummonGuards.h"
#include "encount/encRoll.h"
#include "facility/fclVelvetRoom.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"
#include "sound/sndControl.h"
#include "system/sysMain.h"
#include "title/ttlScreen.h"

static inline s8 btlEcmFindOccurrence(frmUnit_t *unit, frmUnitWork_t *work, s16 *resolved)
{
    s8 result = 0;
    s32 count = work->count;

    if (count > 0) {
        s16 id = resolved[0];
        s32 index = 0;

        for (;;) {
            if (unit->unitsFlags & 1 && btlPartyRec[(s8)unit->index].id == id) {
                s16 occurrence = resolved[1];
                if (occurrence == 0)
                    break;
                ++index;
                resolved[1] = occurrence - 1;
                if (index >= count)
                    break;
                ++unit;
                continue;
            }
            if (++index >= count)
                break;
            ++unit;
        }
        result = index;
    }
    return result;
}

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
INCLUDE_ASM(func_0896B0BC);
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

#ifdef NON_MATCHING
/* Same size; occurrence-scan scheduling, register allocation and coordinate load order (22 words differ) */
s32 btlEcmCmdPcome(s32 charId, s32 personaId, s32 ctx)
{
    union {
        s32 waitArgs[8];
        struct {
            s32 charId;
            union {
                u16 resolved[2];
                s16 criteria[2];
            };
            btlVoiceLoadFuncsWork_t summon;
        } spawn;
    } args;
    frmUnit_t *summoner, *persona;
    frmUnitWork_t *work;
    s32 x, z;
    s8 index;

    /* The wait callback reads only the character ID from its argument block. */
    args.waitArgs[0] = charId;
    btlEcmAddWait(4, ctx, btlEcmWaitPcome, args.waitArgs);

    summoner = frmUnitWork->unit;
    btlEcmResolveCharId(charId, args.spawn.resolved);
    work = frmUnitWork;
    index = btlEcmFindOccurrence(summoner, work, args.spawn.criteria);
    summoner += (u8)index;

    persona = work->unit;
    btlEcmResolveCharIdRaw(personaId, args.spawn.resolved);
    index = btlEcmFindOccurrence(persona, frmUnitWork, args.spawn.criteria);
    persona += (u8)index;

    x = summoner->homePos;
    z = summoner->homePosZ;
    persona->drawFlags = summoner->drawFlags;
    persona->homePos = x;
    persona->pos = x;
    persona->skillRank = 6;
    persona->homePosZ = z;
    persona->posZWord = z;
    args.spawn.summon.fusionUnits = summoner->unit;
    summoner->personaUnit = persona->unit;
    btlEcmCmdPcomeProc(&args.spawn.summon);
    btlGetScratchBufNopB(sndFadePreRetProc(14, 5));
    sysWaitFrame(0);
    return sndFadeSe(2, 0, 0, 150);
}
#else
INCLUDE_ASM(btlEcmCmdPcome);
#endif

INCLUDE_ASM(btlEcmCmdPdel);
INCLUDE_ASM(btlEcmBankloadTask);
INCLUDE_ASM(btlEcmCmdCharaset);
INCLUDE_ASM(btlEcmSetUnitBank);
INCLUDE_ASM(btlEcmPloadTask);
