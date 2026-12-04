#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlPersona.h"
#include "casino/bngBingo.h"
#include "dungeon/cmbMap.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"
#include "system/sysMain.h"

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

void casDrawRateBox(s32 value, s32 x, s32 y)
{
    s16 rectY = y + 1;
    s16 rectX = x + 3;
    s32 digitY = y + 11;
    s32 decimalTexture = casTextures[4];
    s32 labelTexture = casTextures[0];
    f32 spriteY = y;
    s32 boxTexture = casTextures[10];
    s32 fraction;

    menuDrawRect(16, rectX, rectY, 89, 27, 0xCC000000, 0xCC000000, 0xCC000000, 0xCC000000);
    menuDrawRect(16, rectX, rectY, 89, 8, 0xFF686868, 0xFF686868, 0x5C000000, 0x5C000000);
    drawCmdCreateSprite(boxTexture, 16, -1, 0.0f, 0.0f, 96.0f, 32.0f, (f32)x, spriteY);
    drawCmdCreateSprite(labelTexture, 16, -1, 40.0f, 0.0f, 72.0f, 8.0f, (f32)(x + 8), spriteY);
    casDrawNumber(value / 100, x + 52, digitY);
    drawCmdCreateSprite(decimalTexture, 16, -1, 80.0f, 0.0f, 8.0f, 16.0f, (f32)(x + 61), (f32)digitY);
    fraction = value % 100;
    if (fraction < 10) {
        casDrawNumber(0, x + 70, digitY);
    }
    casDrawNumber(fraction, x + 79, digitY);
}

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
