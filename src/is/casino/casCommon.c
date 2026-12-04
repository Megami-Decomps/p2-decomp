#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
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

s32 casUpdateWipe(s32 kind)
{
    s32 oldKind = casWipeKind;

    if (oldKind != kind) {
        casWipeKind = kind;
        casWipeBusy = 1;
        switch (kind) {
        case 1: {
            casWipeValue_t *wipe = &casWipeValue;
            wipe->bottomY = 272;
            wipe->topHeight = 0;
            wipe->rightX = 480;
            wipe->leftWidth = 0;
            return 1;
        }
        case 0:
            casWipeValue.bottomY = 136;
            casWipeValue.rightX = 240;
            casWipeValue.topHeight = 136;
            casWipeValue.leftWidth = 240;
            break;
        case 3:
            casWipeValue.topHeight = 152;
            break;
        case 2:
            casWipeValue.bottomY = 0;
            casWipeValue.rightX = 0;
            casWipeValue.topHeight = 0;
            casWipeValue.leftWidth = 0;
            break;
        }
        return 1;
    }

    if (casWipeBusy != 0) {
        s32 edge;
        switch (oldKind) {
        case 3:
            edge = casWipeValue.topHeight -= 19;
            if (edge > 0) {
                break;
            }
            casWipeBusy = 0;
            casWipeValue.topHeight = 0;
            break;
        case 1:
            edge = casWipeValue.bottomY - 17;
            casWipeValue.topHeight += 17;
            casWipeValue.leftWidth += 30;
            casWipeValue.rightX -= 30;
            casWipeValue.bottomY = edge;
            if (edge > 136) {
                break;
            }
finish:
            casWipeBusy = 0;
            break;
        case 2:
            edge = casWipeValue.topHeight += 19;
            if (edge >= 152) {
                casWipeBusy = 0;
                casWipeValue.topHeight = 152;
            }
            break;
        case 0:
            edge = casWipeValue.topHeight - 17;
            casWipeValue.leftWidth -= 30;
            casWipeValue.rightX += 30;
            casWipeValue.bottomY += 17;
            casWipeValue.topHeight = edge;
            if (edge <= 0) {
                goto finish;
            }
            break;
        }
    }
    return casWipeBusy;
}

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
