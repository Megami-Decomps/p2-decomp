#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlPreload.h"
#include "battle/frmForm.h"
#include "effect/efcGry.h"
#include "effect/efcOhm.h"
#include "effect/efcPegasusStrike.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "menu/menuCommon.h"

INCLUDE_ASM(efcPegasusStrikeInitModel);
INCLUDE_ASM(efcPegasusStrikeInitHit);

s32 efcSkillPegasusStrike(efcSys_t *sys)
{
    efcSlot_t *slot;
    efcPegasusStrikePools_t *pools;
    s32 frame;

    efcPegasusStrikeSysCopy = sys;
    efcPegasusStrikeSlotCopy = sys->slotCur;
    efcPegasusStrikeSys = sys;
    efcPegasusStrikeSlot = sys->slotCur;
    if (efcPegasusStrikeSlot->frame == 0) {
        efcRec44_t *record;
        s32 i;

        sys->alloc(sizeof(*pools));
        pools = efcPegasusStrikeSlot->pool;
        record = efcPegasusStrikeSys->rec[0];
        pools->targetIndex = -1;
        efcPegasusStrikePools = pools;
        for (i = 0; i < 16; i++) {
            if (record++->unit == -1) {
                break;
            }
            pools->targetIndex = i;
        }
        if (pools->targetIndex == -1) {
            return 0;
        }
        utlPoolInit(&pools->model, 1, sizeof(efcPegasusStrikeInitModelWork_t),
                    (s32 (*)(void *))efcPegasusStrikeInitModel, (s32 (*)(void *))efcPegasusStrikeUpdateModel);
        utlPoolAlloc(&efcPegasusStrikePools->model);
        utlPoolInit(&efcPegasusStrikePools->hit, 8, 0x3c,
                    (s32 (*)(void *))efcPegasusStrikeInitHit, (s32 (*)(void *))efcPegasusStrikeUpdateHit);
        efcPegasusStrikeSys->playSe(NULL);
    }

    slot = efcPegasusStrikeSlot;
    frame = slot->frame;
    efcPegasusStrikePools = slot->pool;
    if (frame >= efcSkillPegasusStrikeTable[1]) {
        if (frame < efcSkillPegasusStrikeTable[2]) {
            utlPoolAlloc(&efcPegasusStrikePools->hit);
        }
    }
    utlPoolUpdate(&efcPegasusStrikePools->model);
    utlPoolUpdate(&efcPegasusStrikePools->hit);
    if (utlPoolCount(&efcPegasusStrikePools->model) != 0) {
        return 1;
    }
    if (utlPoolCount(&efcPegasusStrikePools->hit) != 0) {
        return 1;
    }
    return 0;
}

INCLUDE_ASM(efcPegasusStrikeUpdateHit);
INCLUDE_ASM(efcPegasusStrikeAddDebris);
INCLUDE_ASM(efcPegasusStrikeUpdateModel);
INCLUDE_ASM(efcVenomNeedleEXInitShard);
INCLUDE_ASM(efcVenomNeedleEXUpdateShard);
INCLUDE_ASM(efcVenomNeedleEXInitHit);
INCLUDE_ASM(efcSkillVenomNeedleEX);
INCLUDE_ASM(efcVenomNeedleEXUpdateHit);
INCLUDE_ASM(efcDreamNeedleEXInitShard);
INCLUDE_ASM(efcDreamNeedleEXUpdateShard);
INCLUDE_ASM(efcDreamNeedleEXInitHit);
INCLUDE_ASM(efcSkillDreamNeedleEX);
INCLUDE_ASM(efcDreamNeedleEXUpdateHit);
INCLUDE_ASM(efcVenomBiteEXInitHit);
INCLUDE_ASM(efcSkillVenomBiteEX);
INCLUDE_ASM(efcVenomBiteEXUpdateHit);
INCLUDE_ASM(efcStunBiteEXInitHit);
INCLUDE_ASM(efcSkillStunBiteEX);
INCLUDE_ASM(efcStunBiteEXUpdateHit);
