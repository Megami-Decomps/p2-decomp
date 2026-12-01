#include "common.h"
#include "debug/movTest.h"
#include "menu/menuCommon.h"

INCLUDE_ASM(movTestInit);
INCLUDE_ASM(movTestDrawProc);
INCLUDE_ASM(movTestDraw);
INCLUDE_ASM(movTestMenuUpdate);
INCLUDE_ASM(movTestSetMovieEntryValue);
INCLUDE_ASM(movTestUpdateBlink);
INCLUDE_ASM(movTestDrawMovieEntry);
INCLUDE_ASM(movTestDrawPlayerPanel);
INCLUDE_ASM(movTestDrawScrollBar);
INCLUDE_ASM(movTestMoviePageInit);

s32 movTestMoviePageUpdateMove(s32 a1)
{
    return menuMoveUpdate(5, &movTestMovieListMove);
}

INCLUDE_ASM(movTestFreePictures);
INCLUDE_ASM(movTestInitTrigger);
INCLUDE_ASM(movTestUpdateTrigger);
INCLUDE_ASM(movTestDrawMovieList);
INCLUDE_ASM(movTestInitBgm);
INCLUDE_ASM(movTestDrawBgmEntry);
INCLUDE_ASM(movTestDrawPlayer);
INCLUDE_ASM(movTestBgmPageInit);
INCLUDE_ASM(movTestBgmPageUpdateMoves);
INCLUDE_ASM(movTestSetBgmEntryValue);
INCLUDE_ASM(movTestBgmUpdate);
INCLUDE_ASM(dbgAdhocTestInit);
