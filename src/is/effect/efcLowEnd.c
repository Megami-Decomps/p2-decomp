#include "common.h"
#include "battle/btlAct.h"
#include "battle/btlCamera.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcGry.h"
#include "effect/efcHolyArk.h"
#include "effect/efcLowEnd.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSummonGuards.h"
#include "facility/fclPersona.h"
#include "field/fldBg.h"
#include "field/fldQuest.h"
#include "menu/menuCommon.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"

#ifdef NON_MATCHING
/* loop and allocation delay slots, register allocation (92 words differ, 24 register-only) */
s32 efcSkillAllOne(efcSys_t *sys)
{
    efcSlot_t *slot;
    efcTargetList_t *list;
    efcTargetRec_t *rec;
    efcSys_t *active;
    efcRec44_t *target;
    s16 frame;
    s16 count;
    s32 i;
    s32 offset;
    s32 slotIndex;

    efcAllOneSysCopy = sys;
    efcAllOneSlotCopy = sys->slotCur;
    efcAllOneSys = sys;
    efcAllOneSlot = sys->slotCur;
    if (__builtin_expect(efcAllOneSlot->frame == 0, 0))
        goto initialize;

update:
    slot = efcAllOneSlot;
    efcAllOneWork = slot->pool;
    list = efcAllOneTargetList;
    count = list->count;
    frame = slot->frame;
    rec = list->rec;
    if (count > 0) {
        i = 0;
        offset = 0;
        do {
            s16 hitFrame = rec++->frame;
            if ((s32)frame == hitFrame) {
                active = efcAllOneSys;
                target = (efcRec44_t *)((u8 *)active + offset + __builtin_offsetof(efcSys_t, rec[2]));
                if (target->unit != -1) {
                    if (__builtin_expect(list->mode == 0, 0))
                        goto allocate;
                    if (__builtin_expect(target->mode != 0, 0))
                        goto allocate;
                }
finishedHit:
                ++efcAllOneTargetList->done;
                list = efcAllOneTargetList;
nextHit:
                count = list->count;
            } else {
                list = efcAllOneTargetList;
                count = list->count;
            }
            offset += sizeof(efcRec44_t);
        } while (++i < count);
    }
    return list->done < count;

allocate:
    slotIndex = active->initPoolsProcB(0, list->sub);
    if (slotIndex == -1)
        goto finishedHit;
    efcAllOneSys->slotList[slotIndex].index = i;
    ++efcAllOneTargetList->done;
    list = efcAllOneTargetList;
    goto nextHit;

initialize:
    {
        efcTargetRec_t *entry;

        sys->alloc(4);
        list = efcAllOneTargetList;
        efcAllOneWork = efcAllOneSlot->pool;
        rec = list->rec;
        list->sub = efcAllOneHitMain;
        list->mode = 0;
        list->done = 0;
        list->count = 0;
        i = 0;
        entry = rec;
        do {
            ++i;
            entry++->frame = -1;
        } while (i != 16);
        target = efcAllOneSys->rec[2];
        i = 0;
        do {
            s16 hitFrame = i * 2;
            if (target++->unit == -1)
                break;
            i++;
            rec++->frame = hitFrame;
        } while (i != 16);
        list->count = i;
        goto update;
    }
}
#else
INCLUDE_ASM(efcSkillAllOne);
#endif

INCLUDE_ASM(efcAllOneDrawSprite);
INCLUDE_ASM(efcAllOneInitHit);
INCLUDE_ASM(efcAllOneHitMain);
INCLUDE_ASM(efcAllOneUpdateHit);
INCLUDE_ASM(efcLowEndBreakerInitCaster);
INCLUDE_ASM(efcSkillLowEndBreaker);

s32 efcLowEndBreakerInitHit(efcLowEndBreakerInitHitWork_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcLowEndBreakerSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 1, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcLowEndBreakerUpdateHit);
INCLUDE_ASM(efcLowEndBreakerInitImpact);
INCLUDE_ASM(efcLowEndBreakerUpdateImpact);
INCLUDE_ASM(efcLowEndBreakerHitMain);
INCLUDE_ASM(efcLowEndBreakerUpdateCaster);
INCLUDE_ASM(efcHighEndCrusherInitCaster);
INCLUDE_ASM(efcSkillHighEndCrusher);

s32 efcHighEndCrusherInitHit(efcHighEndCrusherInitHitWork_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcHighEndCrusherSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 1, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcHighEndCrusherUpdateHit);
INCLUDE_ASM(efcHighEndCrusherInitImpact);
INCLUDE_ASM(efcHighEndCrusherUpdateImpact);
INCLUDE_ASM(efcHighEndCrusherHitMain);
INCLUDE_ASM(efcHighEndCrusherUpdateCaster);
INCLUDE_ASM(efcDeathsRouletteDrawSprite);
INCLUDE_ASM(efcDeathsRouletteInitWheel);
INCLUDE_ASM(efcDeathsRouletteUpdateWheel);

s32 efcDeathsRouletteInitDeath(efcDeathsRouletteDeath_t *death)
{
    efcSlot_t *slot = efcDeathsRouletteSlot;
    frmUnit_t *unit;
    frmSprObj_t *sub;
    s16 sprite;
    s32 i;
    s8 mode;

    death->slot = slot;
    sprite = sprObjCreate(&slot->x, &slot->attr, slot->anim, slot->animData);
    death->valueB = sprite;
    sprObjSetAnim(sprite, 0, 0);
    death->scale = 4096;
    unit = &frmUnitWork->unit[(u8)efcDeathsRouletteSys->rec[2][efcDeathsRoulettePools->targetIndex].unit];
    i = 0;
    do {
        death->targetSprites[i] = -1;
    } while (++i != 2);

    fldCharaSprPool->drawDeathsRoulette = efcDeathsRouletteDrawSprite;
    efcDeathsRouletteDrawMode.word = 4;
    DrawSync(efcDeathsRouletteVramRect, 896, 0, 128, 128);
    sprite = btlDrawSprObjsProc(unit->sprObj[0].sprObj->index);
    sub = unit->sprObj[0].subSprObj;
    death->targetSprites[0] = sprite;
    if (sub != (frmSprObj_t *)-1) {
        death->targetSprites[1] = btlDrawSprObjsProc(sub->index);
    }
    mode = efcDeathsRouletteDrawMode.bytes[0];

    i = 0;
    do {
        s16 index = death->targetSprites[i];
        if (index != -1) {
            sprPool_t *pool;
            sprObj_t *sprites;
            sprObj_t *entry;
            s16 *fade;
            s32 flags;

            fldCharaSprPool->obj[(s8)index].funcIndex = mode;
            index = death->targetSprites[i];
            pool = fldCharaSprPool;
            sprites = pool->obj;
            entry = sprites + index;
            flags = entry->flags;
            fade = (s16 *)((u8 *)pool + index * sizeof(*sprites) + __builtin_offsetof(sprPool_t, obj[0].fade));
            *fade = 0;
            flags &= ~2;
            flags |= 0x80;
            flags &= ~0x300;
            flags |= 0x100;
            entry->flags = flags;
        }
    } while (++i != 2);
    return 0;
}

INCLUDE_ASM(efcDeathsRouletteUpdateDeath);

s32 efcSkillDeathsRoulette(efcSys_t *sys)
{
    efcDeathsRoulettePools_t *pools;
    s32 active;

    efcDeathsRouletteSysCopy = sys;
    efcDeathsRouletteSlotCopy = sys->slotCur;
    efcDeathsRouletteSys = sys;
    efcDeathsRouletteSlot = sys->slotCur;
    if (efcDeathsRouletteSlot->frame == 0) {
        s32 i;
        s8 *target;
        u32 position[3];
        efcRec44_t *source;
        s16 (*offsets)[4];
        s32 x;
        s16 xOffset, yOffset, zOffset;

        sys->alloc(sizeof(*pools));
        pools = efcDeathsRouletteSlot->pool;
        efcDeathsRoulettePools = pools;
        target = (s8 *)efcDeathsRouletteSys + __builtin_offsetof(efcSys_t, rec[2][0].unit);
        pools->targetIndex = 0;
        for (i = 0; i < 16; i++, target += sizeof(efcRec44_t)) {
            s8 mode;
            if (*target == -1)
                continue;
            mode = target[__builtin_offsetof(efcRec44_t, mode) - __builtin_offsetof(efcRec44_t, unit)];
            if (mode == 0)
                continue;
            if (mode != 127)
                goto found;
        }
        return 0;

found:
        pools->targetIndex = i;
        utlPoolInit(&pools->wheel, 1, sizeof(efcDeathsRouletteInitWheelWork_t),
                    (s32 (*)(void *))efcDeathsRouletteInitWheel,
                    (s32 (*)(void *))efcDeathsRouletteUpdateWheel);
        utlPoolAlloc(&efcDeathsRoulettePools->wheel);
        utlPoolInit(&efcDeathsRoulettePools->death, 1, sizeof(efcDeathsRouletteDeath_t),
                    (s32 (*)(void *))efcDeathsRouletteInitDeath,
                    (s32 (*)(void *))efcDeathsRouletteUpdateDeath);
        source = &efcDeathsRouletteSys->recEnd[2];
        offsets = efcDeathsRouletteOfs;
        x = source->obj;
        xOffset = offsets[1][0];
        yOffset = offsets[1][1];
        zOffset = offsets[1][2];
        position[0] = x + xOffset;
        position[1] = source->countB + yOffset;
        position[2] = source->serialB + zOffset;
        btlCameraMoveTo(position, 512);
        btlCloseMemberTextWorks();
    }
    pools = efcDeathsRouletteSlot->pool;
    efcDeathsRoulettePools = pools;
    utlPoolUpdate(&pools->wheel);
    utlPoolUpdate(&efcDeathsRoulettePools->death);
    active = utlPoolCount(&efcDeathsRoulettePools->wheel) != 0;
    if (utlPoolCount(&efcDeathsRoulettePools->death) != 0)
        active = 1;
    else if (!active) {
        btlLinkMemberTextWorks();
        efcSetEffectId(4096);
    }
    return active;
}
