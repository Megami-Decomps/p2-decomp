#include "common.h"
#include "battle/btlFusionCond.h"
#include "battle/btlText.h"
#include "section/bss_0001.h"

INCLUDE_ASM(btlFusionCondInitLayout);
INCLUDE_ASM(btlCheckAnyFusionSpellKnownGet);
INCLUDE_ASM(btlCheckAnyFusionSpellKnown);

void btlCloseFusionCondText(void)
{
    btlCloseTextWork(btlFusionCondCur);
}

void btlCloseFusionCondTextSet(void)
{
    btlFusionCondCur->flags |= 1u;
}

INCLUDE_ASM(btlCloseFusionCondTextGet);

void btlFusionCondInitListSet(u16 a1)
{
    btlFusionCondCur->value = a1;
}

s32 btlCloseFusionCondTextProc(void)
{
    return btlCloseTextWork(btlFusionCondCur->obj);
}

INCLUDE_ASM(btlCloseFusionCondTextProcB);
INCLUDE_ASM(btlFusionCondUpdatePreviewProc);
INCLUDE_ASM(btlFusionCondPreviewOn);
INCLUDE_ASM(btlFusionCondUpdatePreviewProcB);
INCLUDE_ASM(btlFusionCondPreviewSetAlpha);
INCLUDE_ASM(btlFusionBuildSpellListProc);
INCLUDE_ASM(btlFusionBuildSpellList);
INCLUDE_ASM(btlFusionCondInitProc);
INCLUDE_ASM(btlFusionCondInitProcB);
INCLUDE_ASM(btlFusionCondInitProcC);
INCLUDE_ASM(btlFusionCondInit);

void btlFusionBuildSpellListThunk(s16 a1, u16 *a2)
{
    btlFusionBuildSpellList(a1, a2);
}

INCLUDE_ASM(btlFusionCondBuildList);
