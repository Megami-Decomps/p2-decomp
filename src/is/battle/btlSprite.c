#include "common.h"
#include "battle/btlAttack.h"
#include "battle/btlSprite.h"

INCLUDE_ASM(btlActRunTurnSetC);

s32 btlAddSpriteEffectPreRet0(void)
{
    return 0;
}

INCLUDE_ASM(btlDrawPopupDigits);
INCLUDE_ASM(btlDamageDigitsDrawProc);
INCLUDE_ASM(btlDamageDigitsDraw);
INCLUDE_ASM(btlDamageDigitsDrawProcB);
INCLUDE_ASM(btlDamageDigitsDrawDraw);
INCLUDE_ASM(btlSeqCmdAddPersonaRankExpProc);
INCLUDE_ASM(btlAddSpriteEffectDraw);
INCLUDE_ASM(btlAddSpriteEffect);
INCLUDE_ASM(btlAddSpriteEffectSet);

s32 btlFusionCreateUnitsTaskRun(s16 a1)
{
    btlFusionCreateUnitsTaskRunValue = a1;
    return btlForEachEffect(0, btlAddSpriteEffectSet);
}

INCLUDE_ASM(btlAddSpriteEffectSetB);

s32 btlAddSpriteEffectRun(s16 a1)
{
    btlAddSpriteEffectRunValue = a1;
    return btlForEachEffect(0, btlAddSpriteEffectSetB);
}

INCLUDE_ASM(btlAddSpriteEffectDrawB);
INCLUDE_ASM(btlRayEffectDrawProc);
INCLUDE_ASM(btlRayEffectDrawDraw);
INCLUDE_ASM(btlRayEffectDrawProcB);
INCLUDE_ASM(btlRayEffectDraw);
INCLUDE_ASM(btlAddRayEffect);
INCLUDE_ASM(btlAddRayEffectDraw);
INCLUDE_ASM(btlAddRayEffectDrawB);
INCLUDE_ASM(btlFusionAddLineEffectDraw);
INCLUDE_ASM(btlFusionAddLineEffectDrawB);
INCLUDE_ASM(btlFusionAddLineEffect);
INCLUDE_ASM(btlFusionUnitUpdateProc);
INCLUDE_ASM(btlFusionUnitUpdateProcB);
INCLUDE_ASM(btlFusionCreateUnitsTaskProc);
INCLUDE_ASM(btlFusionCreateUnitsTaskProcB);
INCLUDE_ASM(btlFusionAddLineEffectDrawC);
INCLUDE_ASM(btlFusionAddLineEffectProc);
INCLUDE_ASM(btlPlayUnitSeRandDraw);
INCLUDE_ASM(btlPlayUnitSeRandProcB);
INCLUDE_ASM(btlPlayUnitSeRandDrawB);
INCLUDE_ASM(btlPlayUnitSeRandProcC);
INCLUDE_ASM(btlPlayUnitSeRandDrawC);
INCLUDE_ASM(btlPlayUnitSeRandProcD);
INCLUDE_ASM(btlPlayUnitSeRandProcE);
INCLUDE_ASM(btlPlayUnitSeRand);
