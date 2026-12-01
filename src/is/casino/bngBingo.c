#include "common.h"
#include "casino/bngBingo.h"
#include "dungeon/cmbMap.h"
#include "section/bss_0001.h"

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
INCLUDE_ASM(casDrawNumber);
INCLUDE_ASM(casDrawBanner);
INCLUDE_ASM(casDrawCountBox);
INCLUDE_ASM(casDrawRateBox);
INCLUDE_ASM(casDrawCoinBox);
INCLUDE_ASM(casDrawButtonPrompts);
INCLUDE_ASM(casDrawPromptIcon);
INCLUDE_ASM(casDrawPromptIconAt);
INCLUDE_ASM(casResetScreen);
INCLUDE_ASM(bngInitCards);
INCLUDE_ASM(bngSetReelTarget);
INCLUDE_ASM(bngDrawCardCell);
INCLUDE_ASM(bngDrawGroupPanel);
INCLUDE_ASM(bngDrawPanels);
INCLUDE_ASM(bngDrawCardFrame);
INCLUDE_ASM(bngDrawBall);
INCLUDE_ASM(bngDrawReelBall);
INCLUDE_ASM(bngSetPanelLayout);
INCLUDE_ASM(bngDrawBingoText);
INCLUDE_ASM(bngDrawCards);
INCLUDE_ASM(bngUpdateRoundEnd);
INCLUDE_ASM(bngUpdateCall);
INCLUDE_ASM(bngStartRound);
INCLUDE_ASM(bngDrawWindows);
INCLUDE_ASM(bngDraw);
INCLUDE_ASM(bngUpdateGameEnd);
INCLUDE_ASM(bngUpdateGroupSelect);
INCLUDE_ASM(bngMainLoop);
INCLUDE_ASM(bngMain);
INCLUDE_ASM(pkrStepDiscard);
INCLUDE_ASM(pkrInitDiscard);
INCLUDE_ASM(pkrStepCardFlip);
INCLUDE_ASM(pkrInitCardFlip);
INCLUDE_ASM(pkrStepDeal);
INCLUDE_ASM(pkrShuffleDeck);
INCLUDE_ASM(pkrDrawCardFrame);
INCLUDE_ASM(pkrDrawDigits);
INCLUDE_ASM(pkrStartDeal);
INCLUDE_ASM(pkrInitDeal);
INCLUDE_ASM(pkrInitHand);
INCLUDE_ASM(pkrCheckHand);
INCLUDE_ASM(pkrMainLoop);
INCLUDE_ASM(pkrMain);
INCLUDE_ASM(pkrDrawCard);
INCLUDE_ASM(pkrDraw);
