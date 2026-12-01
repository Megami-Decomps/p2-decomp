#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcSleepingSpell.h"

s32 efcSkillSleepingSpell(efcSys_t *sys)
{
    efcSlot_t *slot = sys->slotCur;

    efcSleepingSpellSysCopy = sys;
    efcSleepingSpellSlotCopy = slot;
    efcSleepingSpellSlot = slot;
    efcSleepingSpellSys = sys;
    if (slot->frame == 0) {
        btlCheckEffectSlotUsedSet(btlDebugFuncTableProcId0(slot->valueB, (u32 *)slot->ptrC,
            ((slot->tpageY & 0x100) >> 4) | ((slot->tpageX >> 6) & 0xF) | ((slot->tpageY & 0x200) << 2) | 0xC0,
            (slot->clutY << 6) | ((slot->clutX >> 4) & 0x3F),
            &(sys->rec[slot->group] + slot->index)->efcRec44P4, 0));
        efcSleepingSpellSys->playSe(0);
    }
    return btlCheckEffectSlotUsedCalc();
}

INCLUDE_ASM(efcSkillHypnoticWaves);
INCLUDE_ASM(efcHypnoticWavesHitMain);
