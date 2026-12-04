#include "common.h"
#include "battle/btlCamera.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "contact/comCmd.h"
#include "contact/emtEmotion.h"
#include "effect/efcBufu.h"
#include "effect/efcEclipseMirror.h"
#include "effect/efcGry.h"
#include "effect/efcHolyArk.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSummonGuards.h"
#include "field/fldBg.h"
#include "field/fldQuest.h"
#include "gte/gteMatrix.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"

INCLUDE_ASM(efcExplosiveGetawayInitParticle);
INCLUDE_ASM(efcExplosiveGetawayInitMove);

#ifdef NON_MATCHING
/* 12 aligned diffs: translated-coordinate load and store scheduling; redundant zero in sound call delay slot */
s32 efcExplosiveGetawayUpdateMove(void *elem)
{
    efcExplosiveGetawayMove_t *move = elem;
    s32 frame = move->hdr.frame;
    frmUnit_t *unit = &frmUnitWork->unit[(u8)efcExplosiveGetawaySys->rec[0][0].unit];
    SVECTOR offset;
    union {
        MATRIX matrix;
        struct {
            u32 m[5];
            s32 t[3];
        } words;
    } transform;
    MATRIX *matrix = &transform.matrix;
    u16 x, y, z;
    u32 currentFrame;
    s32 result = -1;

    if (frame >= 25) {
        goto done;
    }
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = 0;
    if (move->hdr.frame < 16) {
        goto apply;
    }
    if (move->hdr.frame < 24) {
        goto curve;
    }
    {
        s16 zLimit = 1024;
        sprObj_t *sprite = unit->sprObj[0].sprObj;
        offset.vz = zLimit;
        sprite->flags &= ~2;
    }

apply:
    transform.words.m[0] = 4096;
    transform.words.m[1] = 0;
    transform.words.m[2] = 4096;
    transform.words.m[3] = 0;
    transform.words.t[0] = 0;
    transform.words.t[1] = 0;
    transform.words.t[2] = 0;
    transform.words.m[4] = 4096;
    SetRotMatrixY(efcExplosiveGetawayPool->drawFlags << 10, matrix);
    PushMatrix();
    ApplyMatrixSV(matrix, &offset, &offset);
    PopMatrix();

    x = move->pos;
    y = move->high;
    z = move->valueC;
    x += offset.vx;
    y += offset.vy;
    z += offset.vz;
    unit->homePosition.vz = z;
    unit->homePosition.vy = y;
    unit->homePosition.vx = x;

    currentFrame = (u16)move->hdr.frame;
    if ((u16)(currentFrame - 9) < 11) {
        goto alloc;
    }
testSound:
    result = 0;
    if (((s32)(currentFrame << 16) >> 16) == 8) {
        goto sound;
    }
done:
    return result;

alloc:
    utlPoolAlloc(&efcExplosiveGetawayPool->particle);
    currentFrame = (u16)move->hdr.frame;
    goto testSound;

sound:
    efcExplosiveGetawaySys->playSe(NULL);
    return result;

curve:
    offset.vz = -((4096 - rsin(((frame * 1024 - 16384) >> 3) + 1024)) * 512 >> 12);
    goto apply;
}
#else
INCLUDE_ASM(efcExplosiveGetawayUpdateMove);
#endif

INCLUDE_ASM(efcExplosiveGetawayInitHit);
INCLUDE_ASM(efcExplosiveGetawayUpdateHit);
INCLUDE_ASM(efcExplosiveGetawayInitCamera);

#ifdef NON_MATCHING
/* Camera-coordinate load scheduling and register allocation (19 aligned words differ) */
s32 efcExplosiveGetawayUpdateCamera(void *elem)
{
    const s32 *frames = efcExplosiveGetawayFrames;
    utlPoolElem_t *camera = elem;
    struct {
        efcExplosiveGetawayOffset_t offset;
        u32 position[4];
        union {
            MATRIX matrix;
            struct { s32 basis[5], translation[3]; } words;
        } transform;
    } local;
    MATRIX *matrix = &local.transform.matrix;
    u32 *position = local.position;
    u32 frame = (u16)camera->frame;
    s32 result = -1;
    frmUnit_t *unit;

    if (frames[6] < (s16)frame)
        return result;
    if ((s16)frame == frames[0]) {
        {
            s32 x, y, z;
            unit = &frmUnitWork->unit[(u8)efcExplosiveGetawaySys->rec[0][0].unit];
            z = unit->homePosition.vz;
            x = unit->homePosition.vx;
            y = unit->homePosition.vy;
            position[2] = z;
            position[0] = x;
            position[1] = y;
        }
        btlCameraMoveTo(position, 512);
        frame = (u16)camera->frame;
    }
    result = 0;
    if (((s32)(frame << 16) >> 16) == frames[3]) {
        efcSys_t *sys = efcExplosiveGetawaySys;
        u8 unitIndex = sys->rec[2][0].unit;
        efcExplosiveGetawayPools_t *pool = efcExplosiveGetawayPool;
        frmUnitWork_t *units = frmUnitWork;
        local.offset.words[1] = lit_InitExplosiveGetawayUpdateCa_08c0f9d8.words[1];
        local.transform.words.basis[0] = 4096;
        local.transform.words.basis[1] = 0;
        local.transform.words.basis[2] = 4096;
        local.transform.words.basis[3] = 0;
        local.transform.words.translation[0] = 0;
        local.transform.words.translation[1] = 0;
        local.transform.words.translation[2] = 0;
        local.transform.words.basis[4] = 4096;
        local.offset.words[0] = lit_InitExplosiveGetawayUpdateCa_08c0f9d8.words[0];
        {
            s32 angle = pool->drawFlags << 10;
            unit = &units->unit[unitIndex];
            SetRotMatrixY(angle, matrix);
        }
        PushMatrix();
        ApplyMatrixSV(matrix, &local.offset.vector, &local.offset.vector);
        PopMatrix();
        {
            s16 dy = local.offset.vector.vy;
            s16 dz = local.offset.vector.vz;
            s32 z = unit->homePosition.vz;
            s32 x = unit->homePosition.vx;
            s16 dx = local.offset.vector.vx;
            s32 y = unit->homePosition.vy;
            s32 targetZ = z + dz;
            s32 targetX = x + dx;
            s32 targetY = y + dy;
            position[0] = targetX;
            position[1] = targetY;
            position[2] = targetZ;
        }
        btlCameraMoveTo(position, 256);
    }
    return result;
}
#else
INCLUDE_ASM(efcExplosiveGetawayUpdateCamera);
#endif

s32 efcSkillExplosiveGetaway(efcSys_t *sys)
{
    efcExplosiveGetawaySysCopy = sys;
    efcExplosiveGetawaySlotCopy = sys->slotCur;
    efcExplosiveGetawaySys = sys;
    efcExplosiveGetawaySlot = sys->slotCur;
    if (efcExplosiveGetawaySlot->frame == 0) {
        sys->alloc(sizeof(*efcExplosiveGetawayPool));
        efcExplosiveGetawayPool = (efcExplosiveGetawayPools_t *)efcExplosiveGetawaySlot->pool;
        utlPoolInit(&efcExplosiveGetawayPool->move, 1, 24, efcExplosiveGetawayInitMove, efcExplosiveGetawayUpdateMove);
        utlPoolInit(&efcExplosiveGetawayPool->hit, 1, 24, efcExplosiveGetawayInitHit, efcExplosiveGetawayUpdateHit);
        utlPoolInit(&efcExplosiveGetawayPool->particle, 32, 24, efcExplosiveGetawayInitParticle, efcExplosiveGetawayUpdateParticle);
        utlPoolInit(&efcExplosiveGetawayPool->camera, 1, 24, efcExplosiveGetawayInitCamera, efcExplosiveGetawayUpdateCamera);
        utlPoolAlloc(&efcExplosiveGetawayPool->camera);
        efcExplosiveGetawayPool->drawFlags = frmUnitWork->unit[(u8)efcExplosiveGetawaySys->rec[0][0].unit].drawFlags;
    }
    efcExplosiveGetawayPool = (efcExplosiveGetawayPools_t *)efcExplosiveGetawaySlot->pool;
    if (efcExplosiveGetawaySlot->frame == efcExplosiveGetawayFrames[2]) {
        utlPoolAlloc(&efcExplosiveGetawayPool->move);
    }
    if (efcExplosiveGetawaySlot->frame == efcExplosiveGetawayFrames[4]) {
        utlPoolAlloc(&efcExplosiveGetawayPool->hit);
    }
    utlPoolUpdate(&efcExplosiveGetawayPool->move);
    utlPoolUpdate(&efcExplosiveGetawayPool->hit);
    utlPoolUpdate(&efcExplosiveGetawayPool->particle);
    utlPoolUpdate(&efcExplosiveGetawayPool->camera);
    return utlPoolCount(&efcExplosiveGetawayPool->move) || utlPoolCount(&efcExplosiveGetawayPool->hit)
        || utlPoolCount(&efcExplosiveGetawayPool->particle) || utlPoolCount(&efcExplosiveGetawayPool->camera);
}

INCLUDE_ASM(efcExplosiveGetawayUpdateParticle);
INCLUDE_ASM(efcSummonGuardsDrawTarget);

s32 efcSummonGuardsInitTarget(efcSummonGuardsInitTargetWork_t *target)
{
    union { sprVramPos_t pos; s32 signedWord; u32 word; } texture, palette, vramPos __attribute__((aligned(16)));
    MATRIX *transform = &target->transform;
    efcSys_t *sys;
    s8 modelSlot;
    btlLoadPartyModelsWork_t *animation;
    btlLoadPartyModelsWorkB_t *texData;
    s16 index;
    sprObj_t *sprites;
    sprObj_t *sprite;

    target->slot = efcSummonGuardsSlot;
    modelSlot = frmFindModelSlotByStateCalc(0x80CA);
    vramPos.pos = frmGetModelSlotTexPos(modelSlot);
    texture = vramPos;
    vramPos.pos = frmGetModelSlotClutPos(modelSlot);
    palette = vramPos;
    animation = frmGetModelSlotData(modelSlot);
    texData = frmGetModelSlotTex(modelSlot);
    index = sprObjCreate(&texture.signedWord, &palette.word, animation, texData);
    target->objIndex = index;
    sprObjSetAnim(index, 0, 0);

    sys = efcSummonGuardsSys;
    {
        s32 *translation = target->translation;
        s32 *basis = target->basisWords;
        target->matrix = 4096;
        basis[1] = 0;
        basis[2] = 4096;
        target->valueD = 0;
        basis[4] = 4096;
        target->transX = 0;
        translation[1] = 0;
        translation[2] = 0;
    }
    SetRotMatrixY(1024, transform);
    PushMatrix();
    gteSetPrimBlendProc(&sys->drawMatrix, transform, transform);
    PopMatrix();

    fldCharaSprPool->drawSummonGuards = efcSummonGuardsDrawTarget;
    efcSummonGuardsTargetState = 4;
    DrawSync(efcSummonGuardsWork, 896, 0, 128, 128);
    index = target->objIndex;
    sprites = fldCharaSprPool->obj;
    sprite = &sprites[index];
    sprite->drawMatrix = transform;
    sprite->funcIndex = efcSummonGuardsTargetState;
    efcSummonGuardsBuf = target->offsets;
    target->offsets[0] = 64;
    target->offsets[1] = 0;
    target->offsetZ = -64;
    return 0;
}

INCLUDE_ASM(efcSummonGuardsInitHit);
INCLUDE_ASM(efcSummonGuardsInitSprite);
INCLUDE_ASM(efcSummonGuardsUpdateSprite);
INCLUDE_ASM(efcSummonGuardsUpdateShard);

s32 efcSkillSummonGuards(efcSys_t *sys)
{
    efcSummonGuardsPools_t *pools;
    efcSlot_t *slot;
    s16 frame;

    efcSummonGuardsSysCopy = sys;
    efcSummonGuardsSlotCopy = sys->slotCur;
    efcSummonGuardsSys = sys;
    efcSummonGuardsSlot = sys->slotCur;
    if (!efcSummonGuardsSlot->frame) {
        sys->alloc(sizeof(*pools));
        pools = efcSummonGuardsSlot->pool;
        efcSummonGuardsPools = pools;
        utlPoolInit(&pools->target, 1, sizeof(efcSummonGuardsInitTargetWork_t), (s32 (*)(void *))efcSummonGuardsInitTarget,
                    (s32 (*)(void *))efcSummonGuardsUpdateTarget);
        utlPoolAlloc(&efcSummonGuardsPools->target);
        utlPoolInit(&efcSummonGuardsPools->sprite, 24, sizeof(efcSummonGuardsInitSpriteWork_t), (s32 (*)(void *))efcSummonGuardsInitSprite,
                    (s32 (*)(void *))efcSummonGuardsUpdateSprite);
        utlPoolInit(&efcSummonGuardsPools->shard, 8, sizeof(efcSummonGuardsShard_t), (s32 (*)(void *))efcSummonGuardsInitShard,
                    (s32 (*)(void *))efcSummonGuardsUpdateShard);
        utlPoolInit(&efcSummonGuardsPools->hit, 8, sizeof(efcSummonGuardsHit_t), (s32 (*)(void *))efcSummonGuardsInitHit,
                    (s32 (*)(void *))efcSummonGuardsUpdateHit);
        efcSummonGuardsSys->playSe(NULL);
    }

    slot = efcSummonGuardsSlot;
    frame = slot->frame;
    pools = slot->pool;
    efcSummonGuardsPools = pools;
    if (frame >= efcSummonGuardsFrames[2]) {
        if (frame < efcSummonGuardsFrames[3]) {
            utlPoolAlloc(&pools->sprite);
            utlPoolAlloc(&efcSummonGuardsPools->shard);
            if ((efcSummonGuardsSlot->frame ^ 1) & 1) {
                utlPoolAlloc(&efcSummonGuardsPools->hit);
            }
        }
    }
    utlPoolUpdate(&efcSummonGuardsPools->target);
    utlPoolUpdate(&efcSummonGuardsPools->sprite);
    utlPoolUpdate(&efcSummonGuardsPools->shard);
    utlPoolUpdate(&efcSummonGuardsPools->hit);
    return utlPoolCount(&efcSummonGuardsPools->target) ||
           utlPoolCount(&efcSummonGuardsPools->sprite) ||
           utlPoolCount(&efcSummonGuardsPools->shard) ||
           utlPoolCount(&efcSummonGuardsPools->hit);
}

INCLUDE_ASM(efcSummonGuardsUpdateTarget);
INCLUDE_ASM(efcSummonGuardsInitShard);
INCLUDE_ASM(efcSummonGuardsUpdateHit);
INCLUDE_ASM(efcWhateverDrillInitHit);
INCLUDE_ASM(efcWhateverDrillInitFade);
INCLUDE_ASM(efcWhateverDrillUpdateFade);

s32 efcSkillWhateverDrill(efcSys_t *sys)
{
    efcSlot_t *slot;
    efcWhateverDrillPools_t *pools;
    s16 frame;
    s32 start;

    efcWhateverDrillSysCopy = sys;
    efcWhateverDrillSlotCopy = sys->slotCur;
    efcWhateverDrillSys = sys;
    efcWhateverDrillSlot = sys->slotCur;
    if (!efcWhateverDrillSlot->frame) {
        sys->alloc(sizeof(*pools));
        pools = efcWhateverDrillSlot->pool;
        efcWhateverDrillPools = pools;
        utlPoolInit(&pools->hit, 8, sizeof(efcWhateverDrillHit_t),
                    (s32 (*)(void *))efcWhateverDrillInitHit, (s32 (*)(void *))efcWhateverDrillUpdateHit);
        utlPoolInit(&efcWhateverDrillPools->fade, 1, sizeof(efcWhateverDrillFade_t),
                    (s32 (*)(void *))efcWhateverDrillInitFade, (s32 (*)(void *))efcWhateverDrillUpdateFade);
        utlPoolAlloc(&efcWhateverDrillPools->fade);
    }
    slot = efcWhateverDrillSlot;
    efcWhateverDrillPools = slot->pool;
    if (slot->frame == efcSkillWhateverDrillTable[1]) {
        efcWhateverDrillSys->playSe(NULL);
    }
    start = efcSkillWhateverDrillTable[1];
    frame = efcWhateverDrillSlot->frame;
    if (frame >= start) {
        if (frame < efcSkillWhateverDrillTable[2]) {
            if (!(frame & 3)) {
                utlPoolAlloc(&efcWhateverDrillPools->hit);
            }
        }
    }
    utlPoolUpdate(&efcWhateverDrillPools->hit);
    utlPoolUpdate(&efcWhateverDrillPools->fade);
    if (!utlPoolCount(&efcWhateverDrillPools->hit) && !utlPoolCount(&efcWhateverDrillPools->fade)) {
        frmCmdArgs_t args;
        efcRec44_t *actor = efcWhateverDrillSys->rec[0];
        args.unit = actor->unit;
        args.skillTargetSide = frmUnitWork->unit[(u8)actor->unit].drawState;
        frmSetUnitAnim(&args);
        return 0;
    }
    return 1;
}

INCLUDE_ASM(efcWhateverDrillUpdateHit);

s32 efcChillDrillInitSprite(efcChillDrillSprite_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcChillDrillSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 0, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcChillDrillUpdateSprite);
INCLUDE_ASM(efcChillDrillInitHit);
INCLUDE_ASM(efcChillDrillUpdateHit);

s32 efcChillDrillInitFlash(efcChillDrillFlash_t *a1)
{
  efcSlot_t *v2;
  s16 v5;

  v2 = efcChillDrillSlot;
  a1->slot = v2;
  v5 = sprObjCreate(&v2->x, &v2->attr, (s16 *)v2->anim, v2->animData);
  a1->sprObj = v5;
  sprObjSetAnim(v5, 2, 0);
  a1->scale = 4096;
  return 0;
}

INCLUDE_ASM(efcChillDrillUpdateFlash);
INCLUDE_ASM(efcChillDrillInitAttack);

s32 efcChillDrillUpdateAttack(efcObj_t *obj)
{
    frmUnit_t *unit = &frmUnitWork->unit[(u8)efcChillDrillSys->rec[0][0].unit];

    if (unit->sprObj[0].sprObj->ecmState == 0 || unit->sprObj[0].sprObj->ecmState == 3) {
        return -1;
    }
    return 0;
}

INCLUDE_ASM(efcSkillChillDrill);
