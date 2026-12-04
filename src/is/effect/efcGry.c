#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/frmForm.h"
#include "contact/emtEmotion.h"
#include "debug/dbgHit.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcGry.h"
#include "effect/efcSealsRaid.h"
#include "facility/fclPersona.h"
#include "field/fldQuest.h"
#include "gte/gteMatrix.h"
#include "lib/libc/libc.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"

#ifdef NON_MATCHING
/* 23 words differ (6 register-only): aiming record base bias, texture page/CLUT register allocation, and model argument scheduling */
s32 efcSkillZan(efcSys_t *sys)
{
    efcZanAngles_t rotation;
    efcZanFrames_t frames = lit_InitSkillZan_08c0e854;
    union {
        MATRIX matrix;
        struct {
            s32 basis[5];
            s32 translation[3];
        } words;
    } transform;
    efcSlot_t *slot;

    efcZanSysB = sys;
    efcZanSlotCurB = sys->slotCur;
    efcZanSys = sys;
    efcZanSlotCur = sys->slotCur;
    if (efcZanSlotCur->frame == frames.frame[0]) {
        efcRec44_t (*records)[16];
        efcRec44_t *target, *origin;
        efcSys_t *system;
        s32 group, index, offset;
        s32 dx, dz;
        s32 tpageY;
        u32 tpageX;
        s16 tpage, clut, clutY, clutX;
        s32 tpageLow, tpageHigh, tpageColumn, clutColumn;
        s32 tx, ty, tz;
        MATRIX *matrix;
        const u8 *options;

        slot = efcZanSlotCur;
        sys->checkRunningNopCB(slot->group, slot->index);
        efcZanSys->playSe(NULL);

        slot = efcZanSlotCur;
        system = efcZanSys;
        group = slot->group;
        index = slot->index;
        offset = index * (s32)sizeof(**records) + group * (s32)sizeof(*records);
        target = (efcRec44_t *)((u8 *)system + offset + __builtin_offsetof(efcSys_t, rec));
        origin = &system->rec[0][0];
        dx = target->obj - origin->obj;
        dz = target->serialB - origin->serialB;
        rotation = lit_InitSkillZan_08c0e84c;
        rotation.axis[1] = ratan2((s16)dx, (s16)dz);
        transform.words.basis[0] = 4096;
        transform.words.basis[2] = 4096;
        transform.words.basis[4] = 4096;
        transform.words.basis[1] = 0;
        transform.words.basis[3] = 0;
        transform.words.translation[0] = 0;
        transform.words.translation[1] = 0;
        transform.words.translation[2] = 0;
        gteLoadRotMatrixZYX(rotation.axis, &transform.matrix);

        matrix = &transform.matrix;
        slot = efcZanSlotCur;
        records = efcZanSys->rec;
        index = slot->index;
        group = slot->group;
        offset = index * (s32)sizeof(**records) + group * (s32)sizeof(*records);
        target = (efcRec44_t *)((u8 *)records + offset);
        tx = target->obj;
        tpageY = slot->tpageY;
        tpageX = slot->tpageX;
        matrix->t[0] = tx;
        tpageColumn = (tpageX >> 6) & 0xF;
        ty = target->countB;
        clutY = slot->clutY;
        clutX = slot->clutX;
        matrix->t[1] = ty;
        tpageLow = (tpageY & 0x100) >> 4;
        tpageHigh = (tpageY & 0x200) << 2;
        tz = target->serialB;
        clutColumn = (clutX >> 4) & 0x3F;
        tpage = tpageLow | tpageColumn | tpageHigh | 0xC0;
        clut = (clutY << 6) | clutColumn;
        options = efcSkillZanBufB;
        matrix->t[2] = tz;
        btlCheckEffectSlotUsedSet(btlDebugFuncTableProcId0(slot->valueB, slot->ptrC, tpage, clut, matrix, (s32)options));
    }
    return btlCheckEffectSlotUsedCalc();
}
#else
INCLUDE_ASM(efcSkillZan);
#endif

INCLUDE_ASM(efcSkillGry);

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

INCLUDE_ASM(efcGryUpdateSprite);
INCLUDE_ASM(efcGryHitMain);
INCLUDE_ASM(efcSkillGryva);
INCLUDE_ASM(efcGryvaInitSprite);

s32 efcGryvaUpdateSprite(efcGryvaSprite_t *sprite)
{
    s16 index = sprite->sprObj;
    sprObj_t *obj = &fldCharaSprPool->obj[index];
    efcSlot_t *slot;
    efcSys_t *sys;

    if (!obj->sprObjCreateState || obj->sprObjCreateState == 3) {
        sprObjFree(index);
        return -1;
    }

    slot = sprite->slotCur;
    sys = efcGryvaSpriteSys;
    obj->flags |= 0x80000000;
    sys->checkRunningNop(obj, &(sys->rec[slot->group] + slot->index)->efcRec44P4, &sprite->offsetX);
    return 0;
}

INCLUDE_ASM(efcGryvaHitMain);
INCLUDE_ASM(efcSkillGrydyne);
INCLUDE_ASM(efcGrydyneInitSprite);
INCLUDE_ASM(efcGrydyneUpdateSprite);
INCLUDE_ASM(efcGrydyneHitMain);
