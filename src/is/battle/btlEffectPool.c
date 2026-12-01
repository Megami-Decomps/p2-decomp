#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlEffectPool.h"

INCLUDE_ASM(btlInitEffectPoolRun);
INCLUDE_ASM(btlInitEffectPool);
INCLUDE_ASM(btlSetEffectPoolTable);
INCLUDE_ASM(btlSetEffectPoolTableNopSet);

void btlSetEffectPoolTableNop(s32 a1)
{
}

void btlSetEffectPoolTableNopProc(void)
{
    btlSetEffectTable(btlEffectPoolWork->table);
}

void btlSetEffectPoolTableNopSetB(void)
{
    btlBaseCount = btlEffectPoolWork->base;
}

INCLUDE_ASM(btlSetEffectPoolTableNopRun);
INCLUDE_ASM(btlDebugRunActTestProc);
INCLUDE_ASM(btlSetEffectPoolTableNopProcB);
INCLUDE_ASM(btlUpdateFrameDraw);
INCLUDE_ASM(btlResetEffectTable);
INCLUDE_ASM(btlDebugRunActTestProcB);
INCLUDE_ASM(btlMenuSetEndProc);
