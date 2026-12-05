#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "effect/efcAssaultDive.h"
#include "effect/efcGry.h"
#include "event/evtModel.h"
#include "gte/gteMatrix.h"
#include "section/bss_0001.h"

INCLUDE_ASM(efcAssaultDiveInitMove);

#ifdef NON_MATCHING
/* Interpolation scheduling and register allocation (61 aligned words differ) */
s32 efcAssaultDiveUpdateMove(efcAssaultDiveMove_t *obj)
{
    s16 frame = obj->hdr.frame;
    frmUnit_t *unit = &frmUnitWork->unit[(u8)efcAssaultDiveSys->rec[0][0].unit];
    s32 x, y, z;
    SVECTOR *waypoints;
    s32 result = -1;

    if (frame < 40) {
        if (frame < 32) {
            s16 curveXZ = rsin(frame * 32);
            s16 curveY = 4096 - rsin(obj->hdr.frame * 32 + 1024);
            s32 x0 = efcAssaultDiveWork[0].vx;
            waypoints = efcAssaultDiveWork;
            s32 y0 = waypoints[0].vy;
            s32 z0 = waypoints[0].vz;
            y = (s16)(y0 + (((waypoints[1].vy - y0) * curveY) >> 12));
            x = (s16)(x0 + (((waypoints[1].vx - x0) * curveXZ) >> 12));
            z = (s16)(z0 + ((curveXZ * (waypoints[1].vz - z0)) >> 12));
        } else {
            s32 lateAngle = frame * 1024 - 32;
            s16 curveY = rsin(lateAngle >> 3);
            s16 curveXZ = (frame * 4096 - 131072) >> 3;
            waypoints = efcAssaultDiveWork;
            s32 y1 = waypoints[1].vy;
            s32 z1 = waypoints[1].vz;
            s32 x1 = waypoints[1].vx;
            y = (s16)(y1 + (((waypoints[2].vy - y1) * curveY) >> 12));
            x = (s16)(x1 + (((waypoints[2].vx - x1) * curveXZ) >> 12));
            z = (s16)(z1 + ((curveXZ * (waypoints[2].vz - z1)) >> 12));
        }
        {
            u16 originZ = obj->valueC;
            u16 originX = obj->pos;
            u16 originY = obj->high;
            unit->homePosition.vx = x + originX;
            unit->homePosition.vy = y + originY;
            unit->homePosition.vz = z + originZ;
        }
        result = 0;
    }
    return result;
}
#else
INCLUDE_ASM(efcAssaultDiveUpdateMove);
#endif

INCLUDE_ASM(efcSkillAssaultDive);
INCLUDE_ASM(efcAssaultDiveInitModel);

s32 efcAssaultDiveUpdateModel(efcAssaultDiveModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcAssaultDiveInitHit);
INCLUDE_ASM(efcAssaultDiveHitMain);
INCLUDE_ASM(efcAssaultDiveUpdateHit);
INCLUDE_ASM(efcFeralBiteInitHit);
INCLUDE_ASM(efcSkillFeralBite);
INCLUDE_ASM(efcFeralBiteUpdateHit);
INCLUDE_ASM(efcVenomBiteInitHit);
INCLUDE_ASM(efcSkillVenomBite);
INCLUDE_ASM(efcVenomBiteUpdateHit);
INCLUDE_ASM(efcStunBiteInitHit);
INCLUDE_ASM(efcSkillStunBite);
INCLUDE_ASM(efcStunBiteUpdateHit);
