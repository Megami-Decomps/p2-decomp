#include "common.h"
#include "effect/efcSummonGuards.h"
#include "section/bss_0001.h"

INCLUDE_ASM(efcExplosiveGetawayInitParticle);
INCLUDE_ASM(efcExplosiveGetawayInitMove);
INCLUDE_ASM(efcExplosiveGetawayUpdateMove);
INCLUDE_ASM(efcExplosiveGetawayInitHit);
INCLUDE_ASM(efcExplosiveGetawayUpdateHit);
INCLUDE_ASM(efcExplosiveGetawayInitCamera);
INCLUDE_ASM(efcExplosiveGetawayUpdateCamera);
INCLUDE_ASM(efcSkillExplosiveGetaway);
INCLUDE_ASM(efcExplosiveGetawayUpdateParticle);
INCLUDE_ASM(efcSummonGuardsDrawTarget);
INCLUDE_ASM(efcSummonGuardsInitTarget);
INCLUDE_ASM(efcSummonGuardsInitHit);
INCLUDE_ASM(efcSummonGuardsInitSprite);
INCLUDE_ASM(efcSummonGuardsUpdateSprite);
INCLUDE_ASM(efcSummonGuardsUpdateShard);
INCLUDE_ASM(efcSkillSummonGuards);
INCLUDE_ASM(efcSummonGuardsUpdateTarget);
INCLUDE_ASM(efcSummonGuardsInitShard);
INCLUDE_ASM(efcSummonGuardsUpdateHit);
INCLUDE_ASM(efcWhateverDrillInitHit);
INCLUDE_ASM(efcWhateverDrillInitFade);
INCLUDE_ASM(efcWhateverDrillUpdateFade);
INCLUDE_ASM(efcSkillWhateverDrill);
INCLUDE_ASM(efcWhateverDrillUpdateHit);
INCLUDE_ASM(efcChillDrillInitSprite);
INCLUDE_ASM(efcChillDrillUpdateSprite);
INCLUDE_ASM(efcChillDrillInitHit);
INCLUDE_ASM(efcChillDrillUpdateHit);
INCLUDE_ASM(efcChillDrillInitFlash);
INCLUDE_ASM(efcChillDrillUpdateFlash);
INCLUDE_ASM(efcChillDrillInitAttack);

s32 efcChillDrillUpdateAttack(efcObj_t *obj)
{
    frmUnit_t *unit = &frmUnitWork->unit[(u8)efcChillDrillSys->rec[0].unit];

    if (unit->sprObj[0].sprObj->ecmState == 0 || unit->sprObj[0].sprObj->ecmState == 3) {
        return -1;
    }
    return 0;
}

INCLUDE_ASM(efcSkillChillDrill);
