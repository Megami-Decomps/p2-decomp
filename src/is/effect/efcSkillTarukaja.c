#include "common.h"
#include "battle/btlEffectCalc.h"
#include "effect/efcSkillTarukaja.h"

s32 efcSkillTarukaja(efcSys_t *sys)
{
    efcSlot_t *slot = sys->slotCur;

    efcTarukajaSysB = sys;
    efcTarukajaSlotCurB = slot;
    efcTarukajaSlotCur = slot;
    efcTarukajaSys = sys;
    if (slot->frame == 0) {
        btlCheckEffectSlotUsedSet(btlDebugFuncTableProcId0(slot->valueB, (u32 *)slot->ptrC,
            ((slot->tpageY & 0x100) >> 4) | ((slot->tpageX >> 6) & 0xF) | ((slot->tpageY & 0x200) << 2) | 0xC0,
            (slot->clutY << 6) | ((slot->clutX >> 4) & 0x3F),
            &(sys->rec[slot->group] + slot->index)->efcRec44P4, efcSkillTarukajaSprParams));
        efcTarukajaSys->playSe(0);
    }
    return btlCheckEffectSlotUsedCalc();
}
