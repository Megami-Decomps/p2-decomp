#include "common.h"
#include "camp/cmpStatus.h"

INCLUDE_ASM(mmpAnalyzeBuildRecs);

void mmpAnalyzeBuildRecsNop(void)
{
}

INCLUDE_ASM(stsSetStatusUnit);
INCLUDE_ASM(cmpEquipUpdateListProc);
INCLUDE_ASM(stsSetPartyUnit);
INCLUDE_ASM(cmpSetStatusPersonaId);
INCLUDE_ASM(stsSetSelectedPartyUnit);

void stsSetSelectedPartyUnitNop(void)
{
}

INCLUDE_ASM(stsPreviewPartyEquip);
INCLUDE_ASM(cmpGetPersonaCompat);
INCLUDE_ASM(cmpEquipUpdateListUpdate);
INCLUDE_ASM(cmpSetStatusMember);
INCLUDE_ASM(cmpSetStatusPersona);
