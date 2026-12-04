#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "contact/comCmd.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcGry.h"
#include "effect/efcOhm.h"
#include "effect/efcRagnarok.h"
#include "effect/efcSealsRaid.h"
#include "facility/fclPersona.h"
#include "field/fldAutoMap.h"
#include "gte/gteMatrix.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"
#include "title/ttlScreen.h"

static inline efcRec44_t *efcBlackHoleGetRec(efcRec44_t (*rec)[16], efcSlot_t *slot)
{
    s16 group = slot->group;
    s16 index = slot->index;
    s32 offset = index * (s32)sizeof((*rec)[0]) + group * (s32)sizeof(*rec);
    return (efcRec44_t *)((u8 *)rec + offset);
}

INCLUDE_ASM(efcBlackHoleInitParticle);
INCLUDE_ASM(efcBlackHoleUpdateParticle);
INCLUDE_ASM(efcBlackHoleInitHole);
INCLUDE_ASM(efcBlackHoleUpdateHole);

s32 efcBlackHoleInitLight(efcSlotElem_t *elem)
{
    elem->slot = efcBlackHoleSlot;
    return -1;
}

INCLUDE_ASM(efcBlackHoleUpdateLight);
INCLUDE_ASM(efcSkillBlackHole);
INCLUDE_ASM(efcBlackHoleDrawSprite);

s32 efcBlackHoleInitPull(efcBlackHolePull_t *obj)
{
    efcSlot_t *slot = efcBlackHoleSlot;
    efcRec44_t (*records)[16] = efcBlackHoleSys->rec;
    efcRec44_t *rec;
    s32 result = -1;

    obj->slot = slot;
    rec = efcBlackHoleGetRec(records, slot);
    if (rec->unit != -1) {
        s8 mode = rec->mode;
        if (mode != 0) {
            if (mode != 127) {
                frmUnit_t *unit;
                frmSprObj_t *sprite;
                s32 i = 0;
                s8 spriteMode;
                s32 dx, dy, dz;
                u16 baseX, baseY;
                s16 baseZ;

                fldCharaSprPool->drawTarget = efcBlackHoleDrawSprite;
                efcBlackHoleDrawMode.mode = 4;
                DrawSync(efcBlackHoleVramRect, 896, 0, 128, 128);

                records = efcBlackHoleSys->rec;
                unit = &frmUnitWork->unit[(u8)efcBlackHoleGetRec(records, obj->slot)->unit];
                spriteMode = efcBlackHoleDrawMode.spriteMode;
                sprite = unit->sprObj[0].sprObj;
                for (;;) {
                    i++;
                    sprite->drawMode = spriteMode;
                    sprite->scaleStep = -128;
                    sprite->scale = 4096;
                    if (i == 2) {
                        break;
                    }
                    if (i == 1) {
                        sprite = unit->sprObj[0].subSprObj;
                        if (sprite == (frmSprObj_t *)-1) {
                            break;
                        }
                    }
                }

                rec = efcBlackHoleGetRec(records, obj->slot);
                dy = rec->countB - efcBlackHoleCenter[6];
                dx = rec->obj - efcBlackHoleCenter[5];
                dz = rec->serialB - efcBlackHoleCenter[7];
                baseX = efcBlackHoleOfs[0];
                baseY = efcBlackHoleOfs[1];
                baseZ = efcBlackHoleOfs[2];
                obj->offset.vx = baseX;
                obj->offset.vy = baseY;
                obj->offset.vz = baseZ + SquareRoot0(dx * dx + dy * dy + dz * dz);
                obj->rotation.vx = 0;
                obj->rotation.vy = ratan2(dx, dz);
                obj->rotation.vz = 0;
                result = 0;
            }
        }
    }
    return result;
}

INCLUDE_ASM(efcBlackHoleUpdatePull);
INCLUDE_ASM(efcBlackHoleHitMain);
INCLUDE_ASM(efcDevilsReelsStepStart);
INCLUDE_ASM(efcDevilsReelsStepWait);
INCLUDE_ASM(efcDevilsReelsStepAddReel);
INCLUDE_ASM(efcDevilsReelsStepHideReel);
INCLUDE_ASM(efcDevilsReelsStepHit);
INCLUDE_ASM(efcDevilsReelsStepEndHits);
INCLUDE_ASM(efcDevilsReelsStepClose);
INCLUDE_ASM(efcDevilsReelsStepCamera);
INCLUDE_ASM(efcDevilsReelsInitFrame);
INCLUDE_ASM(efcDevilsReelsUpdateFrame);
INCLUDE_ASM(efcDevilsReelsInitReel);
INCLUDE_ASM(efcDevilsReelsUpdateReel);
INCLUDE_ASM(efcDevilsReelsInitHit);
INCLUDE_ASM(efcSkillDevilsReels);
INCLUDE_ASM(efcDevilsReelsUpdateHit);
INCLUDE_ASM(efcTrimurtiInitModel);
INCLUDE_ASM(efcTrimurtiInitSprite);
INCLUDE_ASM(efcTrimurtiUpdateSprite);
INCLUDE_ASM(efcSkillTrimurti);
INCLUDE_ASM(efcTrimurtiUpdateModel);

s32 efcDeathSpiritInitModel(void *elem)
{
    efcObj_t *obj = elem;
    efcSlot_t *slot;
    s16 index;
    s32 tpage;
    s16 clut;

    slot = efcDeathSpiritSlot;
    tpage = ((slot->tpageY & 0x100) >> 4) | ((slot->tpageX & 0x3FF) >> 6) | ((slot->tpageY & 0x200) << 2) | 0xC0;
    clut = (slot->clutY << 6) | ((slot->clutX >> 4) & 0x3F);
    obj->slot = slot;
    index = btlDebugFuncTableProcId0(slot->valueB, slot->ptrC, tpage, clut, &efcDeathSpiritSys->recEnd[2].efcRec44P4, 0);
    obj->sprObjB = index;
    btlCheckEffectSlotUsedSet(index);
    obj->index = 0x1000;
    efcDeathSpiritSys->playSe(0);
    return 0;
}

INCLUDE_ASM(efcDeathSpiritUpdateSprite);
INCLUDE_ASM(efcDeathSpiritInitSpirit);
INCLUDE_ASM(efcDeathSpiritUpdateSpirit);

#ifdef NON_MATCHING
/* Target-loop control flow, register allocation and delay-slot scheduling (239 words differ; 244 vs. 250 words). */
s32 efcSkillDeathSpirit(efcSys_t *sys)
{
    s32 split;
    s16 frame;
    efcDeathSpiritPools_t *pools;
    efcTargetList_t *list;
    efcTargetRec_t *rec;
    s32 i;
    s16 count;

    efcDeathSpiritSysCopy = sys;
    efcDeathSpiritSlotCopy = sys->slotCur;
    efcDeathSpiritSys = sys;
    efcDeathSpiritSlot = sys->slotCur;
    if (efcDeathSpiritSlot->frame == 0) {
        goto initialize;
    }

begin:
    split = efcDeathSpiritFrames[1];
    frame = efcDeathSpiritSlot->frame;
    efcDeathSpiritPools = efcDeathSpiritSlot->pool;
    if (frame >= split) {
        goto spiritPhase;
    }
    if ((frame ^ 1) & 1) {
        goto spritePhase;
    }

update:
    list = efcDeathSpiritTargetList;
    pools = efcDeathSpiritPools;
    frame = efcDeathSpiritSlot->frame;
    count = list->count;
    rec = list->rec;
    if (count > 0) {
        i = 0;
        do {
            s16 hitFrame = rec++->frame;
            if (hitFrame == frame) {
                efcRec44_t *target = efcDeathSpiritSys->rec[2] + i;
                if (target->unit != -1 && (list->mode == 0 || target->mode != 0)) {
                    s32 index = efcDeathSpiritSys->initPoolsProcB(0, list->sub);
                    if (index != -1) {
                        efcDeathSpiritSys->slotList[index].index = i;
                    }
                }
                efcDeathSpiritTargetList->done++;
            }
            list = efcDeathSpiritTargetList;
            count = list->count;
        } while (++i < count);
    }
    pools->targetsPending = list->done < count;
    utlPoolUpdate(&efcDeathSpiritPools->model);
    utlPoolUpdate(&efcDeathSpiritPools->sprite);
    utlPoolUpdate(&efcDeathSpiritPools->spirit);
    if (efcDeathSpiritPools->targetsPending) {
        return 1;
    }
    if (utlPoolCount(&efcDeathSpiritPools->model) || utlPoolCount(&efcDeathSpiritPools->sprite)) {
        return 1;
    }
    if (utlPoolCount(&efcDeathSpiritPools->spirit)) {
        return 1;
    }
    return 0;

spritePhase:
    i = 4;
    do {
        --i;
        utlPoolAlloc(&efcDeathSpiritPools->sprite);
    } while (i != 0);
    split = efcDeathSpiritFrames[1];
    frame = efcDeathSpiritSlot->frame;
    if (frame < split) {
        goto update;
    }
spiritPhase:
    if (frame < split + 16 && ((frame ^ 1) & 1)) {
        i = 4;
        do {
            --i;
            utlPoolAlloc(&efcDeathSpiritPools->spirit);
        } while (i != 0);
    }
    goto update;

initialize:
    sys->alloc(sizeof(*efcDeathSpiritPools));
    pools = efcDeathSpiritSlot->pool;
    pools->targetsPending = 1;
    efcDeathSpiritPools = pools;
    utlPoolInit(&pools->model, 1, 32, efcDeathSpiritInitModel, efcDeathSpiritUpdateModel);
    utlPoolAlloc(&efcDeathSpiritPools->model);
    utlPoolInit(&efcDeathSpiritPools->sprite, 32, 32, efcDeathSpiritInitSprite, efcDeathSpiritUpdateSprite);
    utlPoolInit(&efcDeathSpiritPools->spirit, 32, 32, efcDeathSpiritInitSpirit, efcDeathSpiritUpdateSpirit);
    {
        u16 hitFrame = efcDeathSpiritFrames[1] + 4;
        efcRec44_t *target;
        s32 filled = 0;
        list = efcDeathSpiritTargetList;
        list->sub = efcDeathSpiritHitMain;
        rec = list->rec;
        list->mode = 0;
        list->done = 0;
        list->count = 0;
        i = 0;
        do {
            rec++->frame = -1;
        } while (++i != 16);
        rec = list->rec;
        target = efcDeathSpiritSys->rec[2];
        do {
            if (target++->unit == -1) {
                break;
            }
            ++filled;
            rec++->frame = hitFrame;
            hitFrame = (u16)(hitFrame + 2);
        } while (filled != 16);
        list->count = filled;
    }
    goto begin;
}
#else
INCLUDE_ASM(efcSkillDeathSpirit);
#endif

INCLUDE_ASM(efcDeathSpiritInitHit);
INCLUDE_ASM(efcDeathSpiritInitHitSpirit);
INCLUDE_ASM(efcDeathSpiritUpdateHitSpirit);
INCLUDE_ASM(efcDeathSpiritHitMain);
INCLUDE_ASM(efcDeathSpiritInitSprite);
INCLUDE_ASM(efcEmitParticle);
INCLUDE_ASM(efcDeathSpiritUpdateHit);

#ifdef NON_MATCHING
/* 15 words differ (8 register-only): optional emitter setup load/store order and register allocation */
s32 efcDeathSpiritUpdateModel(void *elem)
{
    efcObj_t *obj = elem;
    s32 result = -1;
    if (btlCheckEffectSlotUsed(obj->sprObjB)) {
        s32 frame = obj->hdr.frame;
        obj->index = 4096 - frame * 4096 / 20;
        if (frame < 16) {
            struct {
                efcDeathSpiritColor_t color;
                SVECTOR offset;
                SVECTOR size;
                union {
                    void *ptr[2];
                    s32 words[2];
                } textures;
                u16 rect[6];
            } params;
            s32 i = 0;

            params.offset = lit_InitDeathSpiritUpdateModel_08c0fcf4;
            params.size = lit_InitDeathSpiritUpdateModel_08c0fcec;
            if (efcDeathSpiritEmitter == -1) {
                efcSlot_t *slot = obj->slot;
                efcSys_t *sys = efcDeathSpiritSys;
                u16 tx = slot->tpageX;
                s32 ty = slot->tpageY;
                s32 clutY = slot->clutY;
                s32 clutX = slot->clutX;
                void *textureA = sys->ptrG[0];
                u16 colorLast = lit_InitDeathSpiritUpdateModel_08c0fce4.words.last;
                void *textureB = sys->ptrG[1];
                u32 colorFirst = lit_InitDeathSpiritUpdateModel_08c0fce4.words.firstTwo;
                params.textures.ptr[0] = textureA;
                params.textures.ptr[1] = textureB;
                params.rect[1] = ty + 216;
                params.rect[0] = tx + 108;
                params.rect[4] = clutX;
                params.rect[5] = clutY;
                params.color.words.firstTwo = colorFirst;
                params.color.words.last = colorLast;
                params.rect[3] = params.rect[2] = 16;
                efcDeathSpiritEmitter = btlEffectInitProc(params.textures.words, params.color.channels, params.rect, NULL, 0xDB0);
            }
            do {
                s32 random = sysRand();
                s32 scale = obj->index;
                s32 size = (s32)((u32)(random % 8 + 8) * scale) >> 12;
                s16 spread = scale >> 4;
                s16 angle = ((u32)obj->hdr.frame + i) << 10;
                const void *position = &efcDeathSpiritSys->recEnd[2].efcRec44P4;
                params.size.vy = size;
                params.size.vx = size;
                params.size.vz = 0;
                ++i;
                efcEmitParticle(efcDeathSpiritEmitter, 0, 0, angle, 1024, spread, spread, -768, 0,
                                &params.offset, position, &params.size);
            } while (i != 4);
        }
        result = 0;
    }
    return result;
}
#else
INCLUDE_ASM(efcDeathSpiritUpdateModel);
#endif

INCLUDE_ASM(efcRagnarokInitModel);

s32 efcRagnarokUpdateModel(efcObj_t *obj)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(obj->sprObjB);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcRagnarokInitSprite);
INCLUDE_ASM(efcRagnarokUpdateSprite);
INCLUDE_ASM(efcRagnarokInitFlame);
INCLUDE_ASM(efcRagnarokUpdateFlame);
INCLUDE_ASM(efcRagnarokInitFade);
INCLUDE_ASM(efcRagnarokUpdateFade);
INCLUDE_ASM(efcSkillRagnarok);

s32 efcRagnarokInitHit(efcObj_t *obj)
{
  efcSlot_t *v1;
  efcSys_t *v2;

  v1 = efcRagnarokSlot;
  v2 = efcRagnarokSys;
  obj->slot = efcRagnarokSlot;
  v2->checkRunningNopCB(v1->group, v1->index);
  return 0;
}

s32 efcRagnarokUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcRagnarokHitMain);
