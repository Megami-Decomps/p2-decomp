#include "common.h"
#include "casino/bngBingo.h"
#include "dungeon/cmbMap.h"
#include "section/bss_0001.h"

INCLUDE_DATA(casMesBackToTown);
INCLUDE_DATA(casMesQuestPlay);
INCLUDE_DATA(casMesTheater);

INCLUDE_ASM(casRunModePrompt);

s32 fldPlayEncounterTransitionArg0Arg1(void)
{
    return fldPlayEncounterTransition(0, 1);
}

INCLUDE_ASM(casUpdateWipe);
INCLUDE_ASM(casLoadTextures);
INCLUDE_ASM(casFreeTextures);

s32 casGetTexture(s32 index)
{
    return casTextures[index];
}

INCLUDE_ASM(casDrawWipe);
INCLUDE_DATA(lit_F8_08c1218c);
INCLUDE_DATA(lit_F16_08c12190);

INCLUDE_ASM(casDrawNumber);
INCLUDE_ASM(casDrawBanner);
INCLUDE_DATA(lit_F96_08c12194);
INCLUDE_DATA(lit_F32_08c12198);
INCLUDE_DATA(lit_F40_08c1219c);
INCLUDE_DATA(lit_F8_08c121a0);

INCLUDE_ASM(casDrawCountBox);
INCLUDE_DATA(lit_F96_08c121a4);
INCLUDE_DATA(lit_F32_08c121a8);
INCLUDE_DATA(lit_F40_08c121ac);
INCLUDE_DATA(lit_F72_08c121b0);
INCLUDE_DATA(lit_F8_08c121b4);
INCLUDE_DATA(lit_F80_08c121b8);
INCLUDE_DATA(lit_F16_08c121bc);

INCLUDE_ASM(casDrawRateBox);
INCLUDE_DATA(lit_F96_08c121c0);
INCLUDE_DATA(lit_F32_08c121c4);
INCLUDE_DATA(lit_F80_08c121c8);
INCLUDE_DATA(lit_F144_08c121cc);
INCLUDE_DATA(lit_F8_08c121d0);

INCLUDE_ASM(casDrawCoinBox);
INCLUDE_DATA(lit_F8_08c121d4);
INCLUDE_DATA(lit_F9_08c121d8);
INCLUDE_DATA(lit_F380_08c121dc);

INCLUDE_ASM(casDrawButtonPrompts);
INCLUDE_ASM(casDrawPromptIcon);
INCLUDE_ASM(casDrawPromptIconAt);
INCLUDE_ASM(casResetScreen);
