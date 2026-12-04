#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "contact/emtEmotion.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcGigaCyclone.h"
#include "effect/efcGry.h"
#include "effect/efcHolyArk.h"
#include "effect/efcOhm.h"
#include "effect/efcRagnarok.h"
#include "effect/efcSealsRaid.h"
#include "facility/fclPersona.h"
#include "field/fldQuest.h"
#include "gte/gteMatrix.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"
#include "system/sysMain.h"
#include "title/ttlScreen.h"

INCLUDE_ASM(efcThunderCrushInitModel);

s32 efcThunderCrushUpdateModel(efcThunderCrushModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillThunderCrush);

s32 efcThunderCrushInitHit(efcThunderCrushHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcThunderCrushSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcThunderCrushUpdateHit);
INCLUDE_ASM(efcThunderCrushHitMain);
INCLUDE_ASM(efcMeltdownInitModel);
INCLUDE_ASM(efcSkillMeltdown);

s32 efcMeltdownInitSprite(efcMeltdownSprite_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcMeltdownSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

s32 efcMeltdownInitHit(efcObj_t *a1)
{
  efcSlot_t *v1;
  efcSys_t *v2;

  v1 = efcMeltdownSlot;
  v2 = efcMeltdownSys;
  a1->slot = efcMeltdownSlot;
  v2->checkRunningNopCB(v1->group, v1->index);
  return -1;
}

INCLUDE_ASM(efcMeltdownUpdateUnit);
INCLUDE_ASM(efcMeltdownHitMain);
INCLUDE_ASM(efcMeltdownEmitParticle);
INCLUDE_ASM(efcMeltdownUpdateSprite);

s32 efcMeltdownUpdateModel(efcMeltdownModel_t *model)
{
    s32 result = -1;
    if (btlCheckEffectSlotUsed(model->sprObj)) {
        if ((u16)(model->hdr.frame - 2) < 38) {
            struct {
                efcMeltdownColor_t color;
                SVECTOR size;
                SVECTOR offset;
                union {
                    void *ptr[2];
                    s32 words[2];
                } textures;
                u16 rect[6];
            } params;
            s32 i = 0;

            params.size = lit_InitMeltdownUpdateModel_08c0ff60;
            params.offset = lit_InitMeltdownUpdateModel_08c0ff58;
            if (efcMeltdownEmitter == -1) {
                efcSys_t *sys = efcMeltdownSys;
                efcMeltdownModelSlot_t *slot = model->slot;
                u16 tx = slot->x;
                s32 ty = slot->y + 216;
                u32 colorFirst = lit_InitMeltdownUpdateModel_08c0ff50.words.firstTwo;
                s16 clutX = slot->attr;
                s16 clutY = slot->clutY;
                void *textureA = sys->ptrG[0];
                u16 colorLast = lit_InitMeltdownUpdateModel_08c0ff50.words.last;
                void *textureB = sys->ptrG[1];
                tx += 108;
                params.textures.ptr[0] = textureA;
                params.textures.ptr[1] = textureB;
                params.rect[0] = tx;
                params.rect[1] = ty;
                params.rect[2] = 16;
                params.rect[3] = 16;
                params.rect[4] = clutX;
                params.rect[5] = clutY;
                params.color.words.firstTwo = colorFirst;
                params.color.words.last = colorLast;
                efcMeltdownEmitter = btlEffectInitProc(params.textures.words, params.color.channels, params.rect, NULL, 0xDB0);
            }
            do {
                s32 random = sysRand();
                s16 size = random % 8 + 8;
                s16 angle = ((u32)model->hdr.frame + i) << 10;
                s16 spread = model->scale >> 5;
                const void *position = &efcMeltdownSys->recEnd[2].efcRec44P4;
                ++i;
                params.size.vy = size;
                params.size.vx = size;
                efcMeltdownEmitParticle(efcMeltdownEmitter, 512, 512, angle, 1024, spread, spread, -256, -320,
                                        &params.offset, position, &params.size);
            } while (i != 4);
        }
        result = 0;
    }
    return result;
}

INCLUDE_ASM(efcTidalWaveInitModel);

s32 efcTidalWaveUpdateModel(efcTidalWaveModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillTidalWave);

s32 efcTidalWaveInitSprite(efcTidalWaveSprite_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcTidalWaveSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

s32 efcTidalWaveInitHit(efcObj_t *a1)
{
    efcSlot_t *v1;
    efcSys_t *v2;

    v1 = efcTidalWaveSlot;
    v2 = efcTidalWaveSys;
    a1->slot = efcTidalWaveSlot;
    v2->checkRunningNopCB(v1->group, v1->index);
    return -1;
}

INCLUDE_ASM(efcTidalWaveUpdateUnit);
INCLUDE_ASM(efcTidalWaveHitMain);
INCLUDE_ASM(efcTidalWaveEmitParticle);
INCLUDE_ASM(efcTidalWaveUpdateSprite);
INCLUDE_ASM(efcGigaCycloneInitModel);

s32 efcGigaCycloneUpdateModel(efcGigaCycloneModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->sprObj);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcGigaCycloneUpdateShard);
INCLUDE_ASM(efcGigaCycloneInitShardRing);
INCLUDE_ASM(efcGigaCycloneUpdateShardRing);
INCLUDE_ASM(efcSkillGigaCyclone);

s32 efcGigaCycloneInitHit(efcObj_t *a1)
{
    efcSlot_t *v1;
    efcSys_t *v2;

    v1 = efcGigaCycloneSlot;
    v2 = efcGigaCycloneSys;
    a1->slot = efcGigaCycloneSlot;
    v2->checkRunningNopCB(v1->group, v1->index);
    return -1;
}

INCLUDE_ASM(efcGigaCycloneUpdateUnit);
INCLUDE_ASM(efcGigaCycloneHitMain);
INCLUDE_ASM(efcGigaCycloneInitShard);

s32 efcHellishDesertInitModel(efcObj_t *obj)
{
    efcSlot_t *slot;
    s16 index;
    s32 tpage;
    s16 clut;

    slot = efcHellishDesertSlot;
    tpage = ((slot->tpageY & 0x100) >> 4) | ((slot->tpageX & 0x3FF) >> 6) | ((slot->tpageY & 0x200) << 2) | 0xC0;
    clut = (slot->clutY << 6) | ((slot->clutX >> 4) & 0x3F);
    obj->slot = slot;
    index = btlDebugFuncTableProcId0(slot->valueB, slot->ptrC, tpage, clut, &efcHellishDesertWork, 0);
    obj->sprObjB = index;
    btlCheckEffectSlotUsedSet(index);
    return 0;
}

s32 efcHellishDesertUpdateModel(efcHellishDesertModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcSkillHellishDesert);

s32 efcHellishDesertInitHit(efcHellishDesertHit_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcHellishDesertSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

#ifdef NON_MATCHING
/* 23 aligned diffs: record-index shift scheduling and coordinate projection register allocation */
s32 efcHellishDesertInitTarget(efcHellishDesertTarget_t *target)
{
    efcSlot_t *slot = efcHellishDesertSlot;
    efcRec44_t (*records)[3][16] = &efcHellishDesertSys->rec;
    s32 offset = slot->index * sizeof((*records)[0][0]) + slot->group * sizeof((*records)[0]);
    const efcRec44_t *rec = (const efcRec44_t *)((const u8 *)records + offset);
    s32 mode;
    s32 result = -1;

    target->slot = slot;
    if (rec->unit != -1) {
        mode = rec->mode;
        if (mode != 0 && mode != 127) {
            const MATRIX *center = &efcHellishDesertWork;
            s32 dz = rec->serialB - center->t[2];
            s32 dx = rec->obj - center->t[0];
            s32 dy = rec->countB - center->t[1];
            frmUnit_t *unit;
            frmSprObj_t *main;
            frmSprObj_t *sub;
            sprObj_t *sprites;
            s16 index;

            target->dx = 0;
            target->dy = 64;
            target->dz = SquareRoot0((dx * dx + dz * dz) + dy * dy);
            target->posX = 0;
            target->posY = ratan2(dx, dz);
            target->posZ = 0;
            result = 0;
            slot = target->slot;
            offset = slot->index * sizeof((*records)[0][0]) + slot->group * sizeof((*records)[0]);
            rec = (const efcRec44_t *)((const u8 *)efcHellishDesertSys + offset + __builtin_offsetof(efcSys_t, rec));
            unit = &frmUnitWork->unit[(u8)rec->unit];
            main = unit->sprObj[0].sprObj;
            sub = unit->sprObj[0].subSprObj;
            sprites = fldCharaSprPool->obj;
            index = main->index;
            sprites[index].flags = (sprites[index].flags & ~0x300) | 0x180;
            if (sub != (frmSprObj_t *)-1) {
                index = sub->index;
                sprites[index].flags = (sprites[index].flags & ~0x300) | 0x180;
            }
        }
    }
    return result;
}
#else
INCLUDE_ASM(efcHellishDesertInitTarget);
#endif

INCLUDE_ASM(efcHellishDesertUpdateTarget);
INCLUDE_ASM(efcHellishDesertHitMain);
INCLUDE_ASM(efcHellishDesertUpdateHit);
