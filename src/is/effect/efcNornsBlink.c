#include "common.h"
#include "battle/btlCamera.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcGry.h"
#include "effect/efcNornsBlink.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "field/mapRoom.h"
#include "menu/menuCommon.h"

#ifdef NON_MATCHING
/* 22 aligned diffs: saved registers, sentinel loop and coordinate/return load scheduling (122 words) */
s32 efcSkillOneOnOne(efcSys_t *sys)
{
    efcSlot_t *slot;
    u32 *state;

    efcOneOnOneSysCopy = sys;
    efcOneOnOneSlotCopy = sys->slotCur;
    efcOneOnOneSys = sys;
    efcOneOnOneSlot = sys->slotCur;
    if (efcOneOnOneSlot->frame == 0) {
        sys->alloc(sizeof(*state));
        state = efcOneOnOneSlot->pool;
        *state = 1;
        efcOneOnOneBuf = state;
        efcOneOnOneSys->playSe(NULL);
    }
    slot = efcOneOnOneSlot;
    state = slot->pool;
    efcOneOnOneBuf = state;
    if (*state != 0) {
        efcSys_t *current = efcOneOnOneSys;
        efcRec44_t *firstGroup = current->rec[0];
        s32 index = 0;
        s32 offset = 0;
        efcRec44_t *first;
        efcRec44_t *second;
        u32 position[3];
        s32 midY;

        if (firstGroup[1].unit != -1) {
            const s8 *scan = (const s8 *)current + __builtin_offsetof(efcSys_t, rec[0][2].unit);
            s32 unit;
            do {
                unit = *scan;
                ++index;
                scan += sizeof(*firstGroup);
            } while (unit != -1);
            offset = index * (s32)sizeof(*firstGroup);
        }
        first = (efcRec44_t *)((u8 *)firstGroup + offset);
        if (first->unit != -1) {
            s32 hit = current->initPoolsProcB(0, efcOneOnOneHitMain);
            efcSlot_t *hitSlot = &efcOneOnOneSys->slotList[hit];

            hitSlot->group = 0;
            hitSlot->index = index;
        }
        current = efcOneOnOneSys;
        second = &current->rec[2][0];
        if (second->unit != -1) {
            s32 hit = current->initPoolsProcB(0, efcOneOnOneHitMain);
            efcSlot_t *hitSlot = &efcOneOnOneSys->slotList[hit];

            hitSlot->index = 0;
            hitSlot->group = 2;
        }
        position[0] = (first->obj + second->obj) >> 1;
        midY = (first->countB + second->countB) >> 1;
        *efcOneOnOneBuf = 0;
        position[1] = midY;
        position[2] = (first->serialB + second->serialB) >> 1;
        btlCameraMoveTo(position, 512);
    }
    return *efcOneOnOneBuf;
}
#else
INCLUDE_ASM(efcSkillOneOnOne);
#endif

INCLUDE_ASM(efcOneOnOneInitModel);

s32 efcOneOnOneUpdateModel(efcOneOnOneModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcOneOnOneHitMain);
INCLUDE_ASM(efcNornsBlinkInitModel);
INCLUDE_ASM(efcNornsBlinkInitSprite);
INCLUDE_ASM(efcNornsBlinkUpdateSprite);
INCLUDE_ASM(efcSkillNornsBlink);
INCLUDE_ASM(efcNornsBlinkEmitParticle);
INCLUDE_ASM(efcNornsBlinkUpdateModel);
