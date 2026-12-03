#include "common.h"
#include "effect/efcFadeEntry.h"

INCLUDE_ASM(btlBgTableDrawId25);
INCLUDE_ASM(sysModeBattleInitB);

void efcSetFadeEntries(efcFadeEntries_t *btlWork8CF73F4)
{
    efcFadeEntries = btlWork8CF73F4;
}

INCLUDE_ASM(efcSetFadeEntriesSet);
INCLUDE_ASM(efcSetFadeEntryRgb);
INCLUDE_ASM(sysModeBattleSet);
INCLUDE_ASM(comRunFadeRequestsGet);
INCLUDE_ASM(btlDrawFadeEntries);
INCLUDE_ASM(efcSetFadeEntryPreRetArg2);
INCLUDE_ASM(efcSetFadeEntry);
