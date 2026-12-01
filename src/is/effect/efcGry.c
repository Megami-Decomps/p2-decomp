#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcGry.h"
#include "lib/libc/libc.h"
#include "section/bss_0001.h"

INCLUDE_ASM(efcSkillZan);
INCLUDE_ASM(efcSkillGry);

#ifdef NON_MATCHING
/* 6 of 54 words differ: header gap: efcGrySprite_t.slotCur void * aliases the void * anim load, so gcc keeps the sw above the loads (inline-args form, as efcKingFrostInitShard which matches with an s32 slot); locals form also 6 */
s32 efcGryInitSprite(efcGrySprite_t *a1)
{
    efcSlot_t *slot = efcGrySpriteSlotCur;
    s16 id;
    s32 x;

    a1->slotCur = slot;
    id = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    a1->sprObj = id;
    sprObjSetAnim(id, 0, 0);
    a1->scale = 4096;
    x = rand();
    a1->offsetY = 0;
    a1->offsetX = x % 24 - 12;
    a1->offsetZ = rand() % 24 + 12;
    return 0;
}
#else
INCLUDE_ASM(efcGryInitSprite);
#endif

INCLUDE_ASM(efcGryUpdateSprite);
INCLUDE_ASM(efcGryHitMain);
INCLUDE_ASM(efcSkillGryva);
INCLUDE_ASM(efcGryvaInitSprite);

#ifdef NON_MATCHING
/* 34 of 49 words differ: 34 of 49 off, 12 register-only: retail keeps a0 in t0 (p_offsetX = a0+14) and object in a3; ours swaps them. Object pointer taken once (v3->sprObjCreateState) fixed the index reloads */
s32 efcGryvaUpdateSprite(efcGryvaSprite_t *a1)
{
    s32 sprObj;
    sprObj_t *v3;
    u16 *p_offsetX;
    s16 *slotCur;
    efcSys_t *v6;

    sprObj = a1->sprObj;
    v3 = &fldCharaSprPool->obj[sprObj];
    if (!v3->sprObjCreateState
        || (p_offsetX = &a1->offsetX, v3->sprObjCreateState == 3)) {
        sprObjFree(sprObj);
        return -1;
    } else {
        slotCur = a1->slotCur;
        v6 = efcGryvaSpriteSys;
        v3->flags |= 0x80000000;
        v6->checkRunningNop(v3, &v6->rec[16 * slotCur[2] + slotCur[3]], p_offsetX);
        return 0;
    }
}
#else
INCLUDE_ASM(efcGryvaUpdateSprite);
#endif

INCLUDE_ASM(efcGryvaHitMain);
INCLUDE_ASM(efcSkillGrydyne);
INCLUDE_ASM(efcGrydyneInitSprite);
INCLUDE_ASM(efcGrydyneUpdateSprite);
INCLUDE_ASM(efcGrydyneHitMain);
