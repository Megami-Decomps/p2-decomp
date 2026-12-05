#include "common.h"
#include "battle/btlActEffect.h"
#include "battle/btlAttack.h"
#include "battle/btlCamera.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEcm.h"
#include "battle/btlFusionUnit.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "effect/efcBufu.h"
#include "effect/efcEclipseMirror.h"
#include "effect/efcGry.h"
#include "effect/efcHolyArk.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcStagnantAir.h"
#include "effect/efcSummonGuards.h"
#include "encount/encRoll.h"
#include "event/evtScript.h"
#include "field/fldGroup.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysMain.h"
#include "title/ttlScreen.h"

static inline s16 btlEcmDecodeFormationAxis(s32 axis)
{
    s16 part = axis;
    s32 extended = part | ((part & 0x20) ? -0x40 : 0);
    s16 result = -48;
    if (axis != -31) {
        result = axis == 31 ? 48 : extended;
    }
    return result;
}

static inline s8 btlEcmFindOccurrence(frmUnit_t *unit, frmUnitWork_t *work, s16 *resolved)
{
    s8 result = 0;
    s32 count = work->count;

    if (count > 0) {
        s16 id = resolved[0];
        s32 index = 0;

        for (;;) {
            if (unit->unitsFlags & 1 && btlPartyRec[(s8)unit->index].id == id) {
                s16 occurrence = resolved[1];
                if (occurrence == 0)
                    break;
                ++index;
                resolved[1] = occurrence - 1;
                if (index >= count)
                    break;
                ++unit;
                continue;
            }
            if (++index >= count)
                break;
            ++unit;
        }
        result = index;
    }
    return result;
}

INCLUDE_ASM(btlEcmInit);

s32 btlEcmStart(void)
{
    frmUnitWork_t *units = frmUnitWork;
    frmUnit_t *unit = units->unit;
    btlEcmWork_t *ecm;
    s32 result;
    s32 i;

    if (!(btlEcmWork->flags & 1)) {
        for (i = 0; i < units->count; ++i, ++unit) {
            if (unit->unitsFlags & 1) {
                s32 side = unit->unitsFlags & 0x1E;
                if (side == 2) {
                    s16 event = btlEcmWork->eventIndex;
                    s16 charId;
                    if (event != 9)
                        goto clearSlot;
                    charId = btlPartyRec[(s8)unit->index].gameRec.id;
                    if (charId != side && charId != 6)
                        goto clearSlot;
                }
            }
nextUnit:
            units = frmUnitWork;
        }
    }
    ecm = btlEcmWork;
    evtInitScriptWork(ecm->initBuf, ecm->initSize, 1U << ecm->initShift, ecm->buf,
                      1, 1, 0, 0x100, 0, 0xF0, 2, 1);
    scrWork->cmdTableCount = 1;
    result = scrStartProcByName(lit_SSTART_08c16ab4, &btlEcmWork->procArg);
    btlEcmWork->running = 1;
    return result;

clearSlot:
    {
        s8 persona = btlPartyRec[(s8)unit->index].gameRec.persona;
        s16 modelId = fldLocation.btlGameRecs[persona].personaChangeOldId;
        frmGetModelSlot(frmFindModelSlotByStateCalc(modelId | 0xC000))->modelSlotsFlags = 0;
    }
    goto nextUnit;
}

INCLUDE_ASM(btlEcmStop);
INCLUDE_ASM(btlEcmGetStageId);
INCLUDE_ASM(btlEcmCheckBattleList);

void btlEcmCheckBattleListNop(void)
{
}

INCLUDE_ASM(btlEcmCheckRunning);
INCLUDE_ASM(btlEcmUpdate);
INCLUDE_ASM(btlEcmAddWait);
INCLUDE_ASM(btlEcmWaitInit);
INCLUDE_ASM(btlEcmWaitUpdate);
INCLUDE_ASM(btlEcmFindWait);
INCLUDE_ASM(btlEcmLookupCharId);
INCLUDE_ASM(btlEcmFindTriggers);
INCLUDE_ASM(btlEcmEnablePartyTrigger);
INCLUDE_ASM(btlEcmRequestEndEvent);
INCLUDE_ASM(btlEcmCheckPartyMask);

void btlEcmSetUnitPositions(const void *formation, s32 side)
{
    const u16 *party = formation;
    s32 count = 0;
    s32 formSide = side;
    const u32 *enemy = formation;
    s32 remaining = 10;
    frmUnit_t *unit = frmUnitWork->unit;

    do {
        s32 flags = (s16)unit->unitsFlags;
        u16 flagBits = flags;
        frmSprObj_t *sprite;
        u32 kind;
        s16 x;
        s16 z;
        u8 direction;

        if (!(flagBits & 1) || (flagBits & 0x1E) != (u32)formSide)
            continue;
        if (formSide == 2) {
            kind = *party >> 14;
        } else {
            kind = (*enemy >> 14) & 7;
        }
        if (formSide == 4 && kind == 0) {
            ++count;
            ++party;
            ++enemy;
            continue;
        }

        sprite = unit->sprObj[0].sprObj;
        if (sprite != (frmSprObj_t *)-1) {
            if (fldLocation.encGroupUnits[1] != 0x31) {
                unit->unitsFlags = flags & ~0x20;
                sprite->flags &= ~0x80;
            } else if (frmGetUnitEnemyKind(unit->unit) == 0) {
                unit->unitsFlags &= ~0x20;
            }
        }
        if (formSide == 2) {
            u16 packed = *party;
            x = (packed >> 6) & 0x3F;
            direction = (packed >> 12) & 3;
            z = packed & 0x3F;
        } else {
            u32 packed = *enemy;
            x = (packed >> 6) & 0x3F;
            direction = (packed >> 12) & 3;
            z = packed & 0x3F;
        }
        unit->homePosition.vx = btlEcmDecodeFormationAxis(x) * 8;
        unit->drawFlags = direction;
        unit->homePosition.vy = 0;
        unit->homePosition.vz = btlEcmDecodeFormationAxis(z) * 8;
        ++count;
        ++party;
        ++enemy;
        unit->drawPosition = unit->homePosition;
    } while (++unit, --remaining != 0 && count < 5);
}

INCLUDE_ASM(btlEcmLoadEntry);
INCLUDE_ASM(btlEcmSetLoadBuffer);
INCLUDE_ASM(btlEcmRequestLoad);
INCLUDE_ASM(btlEcmUpdateLoad);
INCLUDE_ASM(btlEcmCheckLoading);

u16 *btlEcmGetPartyFormation()
{
  return encGetGroup(btlEcmEventTable[8 * btlEcmWork->battleId + 1]);
}

u32 *btlEcmGetEnemyFormation(void)
{
  return btlEcmGetFormationRec(btlEcmEventTable[8 * btlEcmWork->battleId + 2]);
}

INCLUDE_ASM(btlEcmGetEventEnemy);

void btlEcmGetEventEnemyNop(void)
{
}

#ifdef NON_MATCHING
/* 13 aligned differences: saved registers and single-bit test lowering */
void btlEcmFreeEventObjs(void)
{
    frmCmdArgs_t args;
    u8 units[32];
    s32 i;
    s32 count;
    btlLoadPartyPersonaModelsWork_t *slot;

    args.flag = 2;
    args.skillTargetSide = -1;
    args.list = units;
    count = frmGetLivingUnitList(&args);
    if (__builtin_expect(count > 0, 0)) {
        const u8 *list = units;
        s32 indexCursor = 0;
        do {
            u8 index = list[indexCursor];
            frmUnit_t *unit = &frmUnitWork->unit[index];
            s8 modelSlot = unit->modelSlot;
            u16 flags;
            u16 model;
            s8 slotIndex;

            indexCursor++;
            unit->unitsFlags &= ~0x80;
            slot = frmGetModelSlot(modelSlot);
            flags = slot->flags;
            if (flags & 0x4000) {
                goto unmark;
            }
            if (!(flags & 0x2000)) {
                continue;
            }
        unmark:
            slot->modelSlotsFlags = 0;
            if (!(flags & 0x2000)) {
                continue;
            }
            frmCreateUnitShadowArg1(unit);
            btlEcmFreeEventObjsProc(unit);
            slot = frmGetModelSlot(frmFindModelSlotById(btlGetUnitRec(unit->index)->gameRec.personaChangeOldId));
            model = slot->flags;
            slot->modelSlotsFlags = 1;
            unit->model = model;
            slotIndex = slot->indexD;
            unit->modelSlot = slotIndex;
            frmCreateUnitShadowArg0(unit, frmFindModelSlotByStateCalc(unit->model));
            frmCreateUnitSpr(unit);
            args.unit = unit->unit;
            frmResetUnitAnim(&args);
        } while (indexCursor != count);
    }
    slot = frmGetModelSlot(0);
    if (frmModelSlotWork->slotCount > 0) {
        i = 0;
        do {
            s32 used = slot->modelSlotsFlags & 1;
            ++i;
            if (used) {
                if (slot->flags & 0x4000) {
                    slot->modelSlotsFlags = 0;
                    continue;
                }
                if (slot->flags & 0x2000) {
                    slot->modelSlotsFlags = 0;
                }
            }
        } while (++slot, i < frmModelSlotWork->slotCount);
    }
}
#else
INCLUDE_ASM(btlEcmFreeEventObjs);
#endif

void btlEcmFreeEventObjsNop(void)
{
}

INCLUDE_ASM(btlEcmGetBossIndex);
INCLUDE_ASM(btlEcmCheckGuestUnit);
INCLUDE_ASM(btlEcmAddGuestUnits);
INCLUDE_ASM(btlEcmCheckGuestEvent);
INCLUDE_ASM(btlEcmCheckTriggerEnemy);
INCLUDE_ASM(btlEcmCheckStartTrigger);
INCLUDE_ASM(btlEcmCheckTriggers);
INCLUDE_ASM(btlEcmResolveCharId);
INCLUDE_ASM(btlEcmResolveCharIdRaw);
INCLUDE_ASM(btlEcmMakeObjId);
INCLUDE_ASM(btlEcmCmdSetview);

s32 btlEcmCheckFileBusy(void)
{
    return j_fileGetBnpBusy();
}

INCLUDE_ASM(btlEcmMatchWaitKey);
INCLUDE_ASM(btlEcmCmdPload);

s32 btlEcmCheckLoadDone(void *args)
{
  return btlEffectLoadNext() != 1;
}

INCLUDE_ASM(btlEcmCmdMload);
INCLUDE_ASM(btlEcmPlayDemonSe);
INCLUDE_ASM(btlEcmCheckSeLoaded);
INCLUDE_ASM(btlEcmWaitSeLoaded);
INCLUDE_ASM(btlEcmStopDemonSe);
INCLUDE_ASM(btlEcmCmdEvent);

s32 btlEcmCheckCameraMove(void *args)
{
    return btlCameraCheckBusy() == 1;
}

s32 btlEcmCheckCameraTurn(void *args)
{
    return btlEcmCheckCameraTurnGet() == 1;
}

INCLUDE_ASM(btlEcmCmdHiki);
INCLUDE_ASM(btlEcmCmdCamera);
INCLUDE_ASM(btlEcmCmdCenter);
INCLUDE_ASM(btlEcmCmdScr);

s32 btlEcmCheckCameraBusy(void *args)
{
    return btlCameraCheckBusy() == 1;
}

#ifdef NON_MATCHING
/* Occurrence scan base registers and cursor update schedule (11 words differ) */
void btlEcmCmdCharatoumei(s32 charId, s32 mode)
{
    union {
        u16 ids[2];
        s16 criteria[2];
    } resolved;
    frmUnit_t *unit = frmUnitWork->unit;
    frmUnitWork_t *work;
    s8 index;

    btlEcmResolveCharId(charId, resolved.ids);
    work = frmUnitWork;
    index = btlEcmFindOccurrence(unit, work, resolved.criteria);
    unit = &work->unit[(u8)index];

    if (mode == 0) {
        s16 primary = unit->sprObj[0].sprObj->index;
        frmSprObj_t *secondary = unit->sprObj[0].subSprObj;
        sprObj_t *sprites = fldCharaSprPool->obj;
        sprites[primary].flags &= ~0x80;
        if (secondary != (frmSprObj_t *)-1) {
            sprites[secondary->index].flags &= ~0x80;
        }
    } else {
        s16 primary = unit->sprObj[0].sprObj->index;
        sprObj_t *sprites = fldCharaSprPool->obj;
        sprObj_t *sprite = &sprites[primary];
        u32 flags = sprite->flags;
        u32 blend;
        frmSprObj_t *secondary;

        flags |= 0x80;
        flags &= ~0x300;
        blend = ((u32)mode - 1) << 8;
        secondary = unit->sprObj[0].subSprObj;
        flags |= blend;
        sprite->flags = flags;
        if (secondary != (frmSprObj_t *)-1) {
            sprite = &sprites[secondary->index];
            flags = sprite->flags | 0x80;
            sprite->flags = blend | (flags & ~0x300);
        }
    }
}
#else
INCLUDE_ASM(btlEcmCmdCharatoumei);
#endif

INCLUDE_ASM(btlEcmClearVars);
INCLUDE_ASM(btlEcmCmdBukiparg);
INCLUDE_ASM(btlEcmCmdBankload);
INCLUDE_ASM(btlEcmFindUnitByChar);
INCLUDE_ASM(btlEcmWaitHoldColor);
INCLUDE_ASM(btlEcmCmdFocus);
INCLUDE_ASM(btlEcmCmdBukiset);
INCLUDE_ASM(btlEcmWaitPcome);
INCLUDE_ASM(btlEcmCmdCharawait);
INCLUDE_ASM(btlEcmCmdAnime);

#ifdef NON_MATCHING
/* 16 aligned differences: occurrence-loop pointer advance and animation setup register allocation */
s32 btlEcmSetCharAnim(btlEcmSetCharAnimWork_t *args)
{
    struct {
        union {
            u16 ids[2];
            s16 criteria[2];
        } resolved;
        frmCmdArgs_t anim;
    } local;
    frmUnit_t *unit = frmUnitWork->unit;
    frmUnitWork_t *work;
    frmSprObj_t *sprite;
    s8 index;
    u8 state;
    const sprAnimEntry_t *entries;
    const sprAnimFrame_t *frame;
    s32 entryIndex, frameIndex, offset;
    s16 animation;

    btlEcmResolveCharId(args->charId, local.resolved.ids);
    work = frmUnitWork;
    index = btlEcmFindOccurrence(unit, work, local.resolved.criteria);
    unit = &work->unit[(u8)index];
    sprite = unit->sprObj[0].sprObj;
    state = sprite->ecmState;
    if (state == 3)
        goto restart;
    if (__builtin_expect(state == 0, 0))
        goto restart;
    entryIndex = sprite->unitAnimFlags;
    entries = sprite->animEntries;
    frameIndex = sprite->ecmSetCharAnimValue;
    offset = entries[entryIndex].frameOffset;
    frame = &((const sprAnimFrame_t *)((const u8 *)entries + offset))[frameIndex];
    if (__builtin_expect((frame->attributes[0] >> 4) == 3, 0))
        goto check_complete;
    return 1;

restart:
    if (--args->value <= 0)
        return 0;
    local.anim.unit = unit->unit;
    animation = unit->drawState;
    sprite = unit->sprObj[0].sprObj;
    local.anim.animId = animation;
    sprite->ecmState = 1;
    frmSetUnitAnim(&local.anim);
    return 1;

check_complete:
    if (sprite->ecmCharValue != 0)
        return 1;
    if (--args->value > 0)
        return 1;
    return 0;
}
#else
INCLUDE_ASM(btlEcmSetCharAnim);
#endif

INCLUDE_ASM(btlEcmCmdBankparg);
INCLUDE_ASM(btlEcmCmdMove);
INCLUDE_ASM(btlEcmWaitMove);
INCLUDE_ASM(btlEcmCmdMuki);
INCLUDE_ASM(btlEcmCmdAnimeoff);
INCLUDE_ASM(btlEcmCmdPanime);

#ifdef NON_MATCHING
/* Occurrence loop scheduling and register choices for work base and timer (12 aligned words differ) */
s32 btlEcmWaitPanime(btlEcmWaitPanimeWork_t *args)
{
    union {
        u16 ids[2];
        s16 criteria[2];
    } resolved;
    frmUnit_t *unit;
    frmUnitWork_t *work;
    frmSprObj_t *sprite;
    const sprAnimEntry_t *entries;
    const sprAnimFrame_t *frame;
    s32 entryIndex, frameIndex, offset, state;
    s32 *frames = &args->buf;
    s32 remaining = *frames;
    s8 index;

    unit = frmUnitWork->unit;
    btlEcmResolveCharId(args->charId, resolved.ids);
    work = frmUnitWork;
    index = btlEcmFindOccurrence(unit, work, resolved.criteria);
    unit = &work->unit[(u8)index];

    if (remaining == -1) {
        return 0;
    }
    sprite = unit->sprObj[0].sprObj;
    entryIndex = sprite->unitAnimFlags;
    entries = sprite->animEntries;
    frameIndex = sprite->ecmSetCharAnimValue;
    offset = entries[entryIndex].frameOffset;
    frame = &((const sprAnimFrame_t *)((const u8 *)entries + offset))[frameIndex];
    state = sprite->ecmState;
    if (state != 3 && state != 0) {
        goto checkFrame;
    }
    --remaining;
update:
    if (remaining > 0) {
        *frames = remaining;
        return 1;
    }
    sprite->flags |= 4;
    return 0;

checkFrame:
    if ((frame->attributes[0] >> 4) == 3) {
        --remaining;
        if (sprite->ecmCharValue == 0) {
            goto update;
        }
    }
    return 1;
}
#else
INCLUDE_ASM(btlEcmWaitPanime);
#endif

INCLUDE_ASM(btlEcmCmdCharadel);
INCLUDE_ASM(btlEcmCmdPatack);
INCLUDE_ASM(btlEcmPatackTask);

#ifdef NON_MATCHING
/* Same size; occurrence-scan scheduling, register allocation and coordinate load order (22 words differ) */
s32 btlEcmCmdPcome(s32 charId, s32 personaId, s32 ctx)
{
    union {
        s32 waitArgs[8];
        struct {
            s32 charId;
            union {
                u16 resolved[2];
                s16 criteria[2];
            };
            btlVoiceLoadFuncsWork_t summon;
        } spawn;
    } args;
    frmUnit_t *summoner, *persona;
    frmUnitWork_t *work;
    s32 x, z;
    s8 index;

    /* The wait callback reads only the character ID from its argument block. */
    args.waitArgs[0] = charId;
    btlEcmAddWait(4, ctx, btlEcmWaitPcome, args.waitArgs);

    summoner = frmUnitWork->unit;
    btlEcmResolveCharId(charId, args.spawn.resolved);
    work = frmUnitWork;
    index = btlEcmFindOccurrence(summoner, work, args.spawn.criteria);
    summoner += (u8)index;

    persona = work->unit;
    btlEcmResolveCharIdRaw(personaId, args.spawn.resolved);
    index = btlEcmFindOccurrence(persona, frmUnitWork, args.spawn.criteria);
    persona += (u8)index;

    x = summoner->homePos;
    z = summoner->homePosZ;
    persona->drawFlags = summoner->drawFlags;
    persona->homePos = x;
    persona->pos = x;
    persona->skillRank = 6;
    persona->homePosZ = z;
    persona->posZWord = z;
    args.spawn.summon.fusionUnits = summoner->unit;
    summoner->personaUnit = persona->unit;
    btlEcmCmdPcomeProc(&args.spawn.summon);
    btlGetScratchBufNopB(sndFadePreRetProc(14, 5));
    sysWaitFrame(0);
    return sndFadeSe(2, 0, 0, 150);
}
#else
INCLUDE_ASM(btlEcmCmdPcome);
#endif

INCLUDE_ASM(btlEcmCmdPdel);
INCLUDE_ASM(btlEcmBankloadTask);
INCLUDE_ASM(btlEcmCmdCharaset);
INCLUDE_ASM(btlEcmSetUnitBank);
INCLUDE_ASM(btlEcmPloadTask);
