#include "common.h"
#include "battle/btlAttack.h"
#include "battle/btlBg.h"
#include "battle/btlBgTable22.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEcm.h"
#include "battle/btlMain.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "contact/comCmd.h"
#include "contact/emtEmotion.h"
#include "debug/dbgHit.h"
#include "debug/dbgModelMenu.h"
#include "effect/efcEclipseMirror.h"
#include "effect/efcGry.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcRagnarok.h"
#include "effect/efcRecarmdra.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcStagnantAir.h"
#include "effect/efcSummonGuards.h"
#include "event/eflwBranchFunc.h"
#include "field/fldBg.h"
#include "field/fldChara.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "gte/gteMatrix.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/mmpAnalyzeMember.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "shop/shopMain.h"
#include "sound/sndControl.h"
#include "system/sysMain.h"

static inline s32 frmSpPulseColor(s16 pulse, s32 angle)
{
    return ((pulse * rsinRaw(angle)) >> 12) - 128;
}

static inline u8 frmPersonaRankGain(const datChar_t *data, s32 rank, s32 byte)
{
    return frmApplyPersonaRankUpBufB[((data->sysHalfBytesB.b[1] >> 3) * 7 + rank) * 4 + byte - 8];
}
static inline s32 frmClampPersonaStat(s32 stat)
{
    return stat < 99 ? stat : 99;
}
static inline void frmApplyRankUpStats(sysGameRec_t *unit, sysGameRec_t *saved, sysGameRec_t *persona, u16 id, s16 hp, s16 sp)
{
    u16 atk, def, hit, evade;
    datSetupPersona((s16)id, persona, 1);
    datSetupUnitStats(unit->id, unit, 1);
    atk = unit->battleStats[0];
    def = unit->battleStats[1];
    hit = unit->battleStats[2];
    evade = unit->battleStats[3];
    saved->battleStats[0] = atk;
    saved->battleStats[1] = def;
    saved->battleStats[2] = hit;
    saved->battleStats[3] = evade;
    unit->hp = hp;
    unit->sp = sp;
}

INCLUDE_ASM(frmGetModelWidth);
INCLUDE_ASM(frmGetModelHeight);
INCLUDE_ASM(frmGetModelHeightDraw);
INCLUDE_ASM(frmInitUnitWork);
INCLUDE_ASM(frmInitUnitWorkProc);
INCLUDE_ASM(frmInitUnitWorkProcB);
INCLUDE_ASM(frmInitUnitWorkProcC);
INCLUDE_ASM(frmCreateUnitShadowProc);
INCLUDE_ASM(frmCreateUnitShadowUpdate);

#ifdef NON_MATCHING
/* Loop dispatch, register allocation and scheduling (118 words differ; 135 vs 132 words) */
frmDrawUnitsWorkB_t *frmCreateUnitShadow(frmUnit_t *unit, s32 mode)
{
    union { sprVramPos_t pos; s32 signedWord; u32 word; } texture, palette, vramPos;
    frmDrawUnitsWorkB_t **base = &unit->primary;
    frmDrawUnitsWorkB_t **cursor;
    s16 modelSlot = unit->modelSlot;
    s8 slotIndex = modelSlot;
    s32 count = frmCreateUnitShadowGet(modelSlot);
    s32 i;
    frmDrawUnitsWorkB_t *selected;
    frmDrawUnitsWorkB_t *empty = (frmDrawUnitsWorkB_t *)-1;

    vramPos.pos = frmGetModelSlotTexPos(slotIndex);
    texture = vramPos;
    vramPos.pos = frmGetModelSlotClutPos(slotIndex);
    palette = vramPos;
    if ((u32)count < 2) {
        goto single;
    }
    base = frmShadowObjs;
    if (*base == empty) {
        goto create;
    }
readFinish:
    selected = *base;
finish:
    unit->primary = selected;
    return selected;

create:
    if (count >= 4) {
        goto multiple;
    }
single:
    count = 1;
update:
    cursor = base;
    i = 0;
    if (__builtin_expect(mode != 0, 0)) {
        goto remove;
    }
    do {
        sprPool_t *pool = fldCharaSprPool;
        u16 *animation = frmGetModelSlotTexGet(modelSlot, i);
        btlLoadPartyModelsWorkB_t *data = frmGetModelSlotTex(slotIndex);
        sprObj_t *sprite = &pool->obj[sprObjCreate(&texture.signedWord, &palette.word, animation, data)];
        s16 id = sprite->id;
        /* The shadow table exposes the draw-unit view of the sprite record. */
        *cursor = (frmDrawUnitsWorkB_t *)sprite;
        sprObjSetAnim(id, 0, 1);
        (*cursor)->flags |= 0x18000;
        cursor++;
    } while (count != ++i);
    selected = *base;
    goto finish;

remove:
    if (mode != 1) {
        goto readFinish;
    }
    do {
        sprObjFree((*cursor)->spriteIndex);
        *cursor = empty;
        cursor++;
        if (count == ++i) {
            goto readFinish;
        }
        sprObjFree((*cursor)->spriteIndex);
        *cursor = empty;
        cursor++;
    } while (count != ++i);
    selected = *base;
    goto finish;

multiple:
    count >>= 2;
    if (count > 0) {
        goto update;
    }
    selected = *base;
    goto finish;
}
#else
INCLUDE_ASM(frmCreateUnitShadow);
#endif

void frmCreateUnitShadowArg0(frmUnit_t *unkWork8E8AF80P4, s32 a2)
{
    frmCreateUnitShadow(unkWork8E8AF80P4, 0);
}

void frmCreateUnitShadowArg1(frmUnit_t *unkWork8E8AF80P4)
{
    frmCreateUnitShadow(unkWork8E8AF80P4, 1);
}

#ifdef NON_MATCHING
/* 48 aligned diffs: table scan block layout and creation/cleanup scheduling */
void frmCreateUnitSpr(frmUnit_t *unit)
{
    s16 id = btlGetUnitRec((s8)unit->index)->gameRec.id;
    s32 found;
    s32 model;
    s16 texModel;
    union { sprVramPos_t pos; s32 signedWord; u32 word; } texture, palette, vramPos;

    if (id < 0) {
        goto negative;
    }
    {
        const frmUnitSprValueB_t *entry = frmCreateUnitSprValueB;
        u16 rawId = entry->id;
        s32 entryId = (s16)rawId;
        s32 key;

        if (entryId != -1) {
            key = id & 0x1FF;
            if (entryId != key) {
                do {
                    rawId = (++entry)->id;
                    entryId = (s16)rawId;
                    if (entryId == -1)
                        break;
                } while (entryId != key);
            }
        }
        texModel = entry->textureModel;
        model = entry->model;
        found = (s16)rawId;
    }
create:
    if (found != -1) {
        s8 slotIndex = frmFindModelSlotByStateCalc(model);
        btlLoadPartyPersonaModelsWork_t *slot = frmGetModelSlot(slotIndex);
        u16 *animation;
        btlLoadPartyModelsWorkB_t *data;
        sprPool_t *pool;
        sprObj_t *sprite;
        s16 spriteId;

        vramPos.pos = frmCreateUnitSprGet(slotIndex);
        texture = vramPos;
        vramPos.pos = frmCreateUnitSprGetB(slotIndex);
        animation = slot->modelSpriteData->animation;
        palette = vramPos;
        data = frmGetModelSlot(frmFindModelSlotByStateCalc(texModel))->modelSlotTex;
        if (unit->sprObj[0].subSprite != (sprObj_t *)-1) {
            sprObjFree(unit->sprObj[0].subSprite->id);
        }
        pool = fldCharaSprPool;
        sprite = &pool->obj[sprObjCreate(&texture.signedWord, &palette.word, animation, data)];
        spriteId = sprite->id;
        unit->sprObj[0].subSprite = sprite;
        sprObjSetAnim(spriteId, 0, 1);
        unit->sprObj[0].subSprite->unitSprValue = unit->sprObj[0].sprObj->index;
        return;
    }
clear:
    if (unit->sprObj[0].subSprite != (sprObj_t *)-1) {
        sprObjFree(unit->sprObj[0].subSprite->id);
    }
    unit->sprObj[0].subSprite = (sprObj_t *)-1;
    return;

negative:
    {
        s32 baseId = id & 0x1FF;
        const frmUnitSprIds_t *entry;
        if (__builtin_expect(baseId < 0xA0, 0)) {
            goto clear;
        }
        for (entry = frmUnitSprIds; entry->id != -1; entry++) {
            if (entry->id == baseId) {
                break;
            }
        }
        model = entry->model;
        texModel = entry->textureModel;
        found = (s16)model;
        goto create;
    }
}
#else
INCLUDE_ASM(frmCreateUnitSpr);
#endif

INCLUDE_ASM(btlEcmFreeEventObjsProc);
INCLUDE_ASM(frmGetUnitEnemyKind);
INCLUDE_ASM(frmRollUnitSpeed);
INCLUDE_ASM(frmRollUnitSpeedProc);
INCLUDE_ASM(frmFreeUnitObjs);
INCLUDE_ASM(btlResultWinQuoteCalc);
INCLUDE_ASM(btlActCmdSkillProc);
INCLUDE_ASM(frmUpdateUnitModelSlotSet);
INCLUDE_ASM(frmUpdateUnitModelSlotProc);
INCLUDE_ASM(comUpdateSpriteLoadSet);
INCLUDE_ASM(frmUpdateUnitModelSlot);
INCLUDE_ASM(frmRollUnitSpeedNopCalc);

void frmRollUnitSpeedNop(void)
{
}

INCLUDE_ASM(frmRollUnitSpeedNopProc);
INCLUDE_ASM(frmRollUnitSpeedNopCalcB);
INCLUDE_ASM(frmRollUnitSpeedNopProcB);
INCLUDE_ASM(frmRollUnitSpeedNopProcC);
INCLUDE_ASM(frmGetUnitPosGet);
INCLUDE_ASM(frmGetUnitPosSet);
INCLUDE_ASM(frmGetUnitPosSetB);
INCLUDE_ASM(frmGetUnitPosProc);
INCLUDE_ASM(frmGetUnitPosProcB);
INCLUDE_ASM(frmGetUnitPos);
INCLUDE_ASM(btlActRunTurnCalc);
INCLUDE_ASM(frmGetUnitCellPos);
INCLUDE_ASM(frmResetUnitAnim);
INCLUDE_ASM(btlGetUnitCmdNameProc);
INCLUDE_ASM(btlGetUnitCmdName);

#ifdef NON_MATCHING
/* Enemy group scan layout and saved-register allocation (47 aligned words differ) */
s32 frmGetUnitParts(s8 index, u8 *parts)
{
    enum { ENEMY_PARTS_GROUP_HALFWORDS = 10 };
    s32 unitIndex = (s32)((u32)index << 24) >> 24;
    s16 *entry = frmPartsEnemyTable;
    frmUnit_t *unit = frmUnitWork->unit + (unitIndex & 0xff);
    btlPartyRec_t *record = btlGetUnitRec((s8)unit->index);
    s32 kind = unit->unitsFlags & 0x1e;
    s32 group;
    s32 count;
    s32 i;

    switch (kind) {
    case 2:
        count = 0;
        break;
    case 0x10:
        return 0;
    default: {
        s16 *next;
        s16 *scan;
        s32 key;

        group = datGetEnemyRec((u16)record->gameRec.id & 0xfff)->flags & 0xfff;
        key = frmPartsEnemyTable[0];
        next = entry + ENEMY_PARTS_GROUP_HALFWORDS;
        scan = next;
        while (key != group) {
            if (__builtin_expect(key == -2, 1))
                return 0;
            entry = next;
            key = *scan;
            scan += ENEMY_PARTS_GROUP_HALFWORDS;
            next += ENEMY_PARTS_GROUP_HALFWORDS;
        }
        goto found;
    }
    }
    return count;

found:
    *parts = unitIndex;
    count = 1;
    parts++;
    unit = frmUnitWork->unit;
    if (frmUnitWork->count > 0) {
        for (i = 0; i < frmUnitWork->count; i++, unit++) {
            switch (unit->unitsFlags & 0x1f) {
            case 5:
                if ((u32)unit->unit == (u32)unitIndex)
                    break;
                record = btlGetUnitRec((s8)unit->index);
                group = datGetEnemyRec((u16)record->gameRec.id & 0xfff)->flags & 0xfff;
                if (group == ((u16)*entry & 0xfff)) {
                    count++;
                    *parts++ = unit->unit;
                }
                break;
            }
        }
    }
    *parts = -1;
    return count;
}
#else
INCLUDE_ASM(frmGetUnitParts);
#endif

INCLUDE_ASM(frmGetUnitPartsProc);
INCLUDE_ASM(frmResetUnitListCalc);
INCLUDE_ASM(emtFindFreePosProc);
INCLUDE_ASM(frmResetUnitListCalcB);
INCLUDE_ASM(frmResetUnitListRun);
INCLUDE_ASM(frmResetUnitList);
INCLUDE_ASM(frmSetUnitListEnd);
INCLUDE_ASM(frmSetUnitListEndSet);
INCLUDE_ASM(frmGetSideTableValue);
INCLUDE_ASM(frmCheckUnitCmdAllowed);
INCLUDE_ASM(frmGetUnitModelType);
INCLUDE_ASM(frmCheckPersonaCompat);

void frmSaveUnitCmd(frmCmdArgs_t *args)
{
    frmUnit_t *unit = &frmUnitWork->unit[args->unit];

    unit->cmdPrev = unit->cmd;
    unit->targetPrev = unit->target;
    unit->skillIdPrev = unit->skillId;
}

void frmRestoreUnitCmd(frmCmdArgs_t *args)
{
    frmUnit_t *unit = &frmUnitWork->unit[args->unit];

    unit->cmd = unit->cmdPrev;
    unit->target = unit->targetPrev;
    unit->skillId = unit->skillIdPrev;
}

#ifdef NON_MATCHING
/* 8 words differ: the four battle-stat loads rotate in both update copies */
void frmApplyPersonaRankUp(sysGameRec_t *unit, sysGameRec_t *saved, sysGameRec_t *persona, s32 rankUp)
{
    s16 sp, hp;
    u16 id;

    hp = unit->hp;
    sp = unit->sp;
    if (rankUp == 1) {
        s32 rank;
        const datChar_t *data;
        id = persona->id;
        rank = (s8)persona->statusUnitFlags;
        data = &datCharTable[id & 0xFFF];
        persona->stats[0] = frmClampPersonaStat((s8)persona->stats[0] + (frmPersonaRankGain(data, rank, 1) & 0xF));
        persona->stats[1] = frmClampPersonaStat((s8)persona->stats[1] + (frmPersonaRankGain(data, rank, 1) >> 4));
        persona->stats[2] = frmClampPersonaStat((s8)persona->stats[2] + (frmPersonaRankGain(data, rank, 2) & 0xF));
        persona->stats[3] = frmClampPersonaStat((s8)persona->stats[3] + (frmPersonaRankGain(data, rank, 2) >> 4));
        persona->stats[4] = frmClampPersonaStat((s8)persona->stats[4] + (frmPersonaRankGain(data, rank, 3) & 0xF));
    } else {
        id = persona->id;
    }
    frmApplyRankUpStats(unit, saved, persona, id, hp, sp);
}
#else
INCLUDE_ASM(frmApplyPersonaRankUp);
#endif

INCLUDE_ASM(frmCheckUnitSkill);
INCLUDE_ASM(frmGetPersonaSkillRank);
INCLUDE_ASM(frmGetPersonaRankExp);
INCLUDE_ASM(frmFindUnitByPersona);
INCLUDE_ASM(frmGetEnemySkillRank);
INCLUDE_ASM(frmGetEnemySkillParam);
INCLUDE_ASM(frmGetSkillRankBySlot);
INCLUDE_ASM(frmGetPersonaSpCost);
INCLUDE_ASM(frmCheckSpItem);
INCLUDE_ASM(frmCheckUnitSpEnough);
INCLUDE_ASM(frmCheckItemCmd);
INCLUDE_ASM(frmGetDefeatedSide);
INCLUDE_ASM(frmCheckSpecialId);
INCLUDE_ASM(frmCopyUnitPosToParts);
INCLUDE_ASM(frmSetUnitMesId);
INCLUDE_ASM(frmFindUnitByChar);
INCLUDE_ASM(frmSetUnitPos);
INCLUDE_ASM(frmSetCmdBossIndex);
INCLUDE_ASM(frmGetUnitModelId);
INCLUDE_ASM(frmSetUnitMatrix);
INCLUDE_ASM(frmFindPosNearUnit);
INCLUDE_ASM(frmBackupUnits);
INCLUDE_ASM(frmFindLivingUnitByChar);
INCLUDE_ASM(frmSaveLastCmds);
INCLUDE_ASM(frmFindFreePosDir);
INCLUDE_ASM(frmSetUnitStatus);
INCLUDE_ASM(frmSetUnitDefeated);
INCLUDE_ASM(frmCheckUnitSpecial);
INCLUDE_ASM(frmCheckSkillCmd);
INCLUDE_ASM(frmCreateUnit);
INCLUDE_ASM(frmSetUnitDir);
INCLUDE_ASM(frmSetUnitStatusAnim);
INCLUDE_ASM(frmFindNextUnit);
INCLUDE_ASM(frmFindNextUnitAll);
INCLUDE_ASM(frmGetUnitList);
INCLUDE_ASM(frmGetLivingUnitList);
INCLUDE_ASM(frmCheckUnitCmd);
INCLUDE_ASM(frmReviveUnit);
INCLUDE_ASM(frmLoadLastCmds);
INCLUDE_ASM(frmGetUnitListOrLiving);
INCLUDE_ASM(frmResetUnitObjs);

#ifdef NON_MATCHING
/* 706 real diffs: register allocation and branch scheduling across projection and sprite passes */
void frmDrawUnits(void)
{
    btlScratchBuf_t *buffer = btlGetScratchBuf(0);
    frmDrawUnitsScratch_t *scratch = &buffer->frmDrawUnits;
    frmUnit_t *unit;
    s32 i, j;
    s32 maskIndex = 0;  /* The default mask if no party entry has been selected yet. */
    u16 shadows[6];
    frmUnit_t **order;
    s32 orderCount;

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 2; j++) {
            scratch->orderMasks[i][j] = frmDrawUnitsBuf[i][j];
        }
    }
    PushMatrix();
    for (i = 0, unit = frmUnitWork->unit; i < frmUnitWork->count; i++, unit++) {
        if ((unit->unitsFlags & 1) && !(unit->unitsFlags & 0x20)) {
            unit->matrix = 4096;
            unit->unitMatrixValue = 0;
            unit->scaleC = 4096;
            unit->unitMatrixValueB = 0;
            unit->scaleD = 4096;
            unit->low = 0;
            unit->tz = 0;
            unit->high = 0;
            unit->drawMatrix.m[0][0] = rcosRaw((unit->drawFlags << 10) & 0xC00);
            unit->drawMatrix.m[0][2] = rsinRaw((unit->drawFlags << 10) & 0xC00);
            unit->drawMatrix.m[2][0] = -rsinRaw((unit->drawFlags << 10) & 0xC00);
            unit->drawMatrix.m[2][2] = rcosRaw((unit->drawFlags << 10) & 0xC00);
            unit->high = unit->drawPosition.vy;
            unit->low = unit->drawPosition.vx;
            unit->tz = unit->drawPosition.vz;
        }
    }
    PopMatrix();
    for (i = 0; i < 6; i++) {
        if (frmShadowObjs[i] != (frmDrawUnitsWorkB_t *)-1) {
            frmShadowObjs[i]->flags &= ~2;
        }
    }
    for (i = 0, unit = frmUnitWork->unit; i < frmUnitWork->count; i++, unit++) {
        frmUnit_t *work = &scratch->unit;
        btlPartyRec_t *rec;
        s16 id;
        VECTOR origin, shifted;
        frmDrawUnitsWorkB_t *primary;
        frmDrawUnitsWorkB_t *secondary;
        frmUnit_t *base;
        s16 group;
        s16 scale = 4096;

        if (!(unit->unitsFlags & 1)) {
            continue;
        }
        if ((unit->unitsFlags & 0x20) && unit->primary == (frmDrawUnitsWorkB_t *)-1) {
            continue;
        }
        *work = *unit;
        rec = btlGetUnitRec((s8)work->index);
        id = btlPartyRec[(s8)work->index].id;
        if (frmInitUnitWorkProcB(work, work->playerAnimsBufIndex, shadows) != -1) {
            work->primary = frmShadowObjs[(s16)shadows[0]];
        }
        gte_ldv0(&work->drawPosition);
        gte_rt();
        scratch->sample.vy = work->drawPosition.vy;
        scratch->sample.vx = work->drawPosition.vx + frmUnitDrawOfs[work->drawFlags].offsetX;
        scratch->sample.vz = work->drawPosition.vz + frmUnitDrawOfs[work->drawFlags].offsetZ;
        gte_stlvnl(&origin);
        gte_ldv0(&scratch->sample);
        gte_rt();
        scratch->direction = 0;
        work->primary->valueI = work->fusionCount;
        gte_stlvnl(&shifted);
        scratch->direction += shifted.vx - origin.vx > 0 ? 2 : 0;
        scratch->direction += shifted.vz - origin.vz > 0;
        gte_ldv0(&work->drawPosition);
        gte_rtps();
        work->playerAnimsBufIndex = scratch->direction;
        primary = work->primary;
        primary->count = 4;
        scratch->flip = frmUnitSlotPos[scratch->direction][0];
        scratch->side = frmUnitSlotPos[scratch->direction][1];
        gte_stsxy(primary->screenXY);
        gte_stsz(&scratch->depth);
        work->depth = scratch->depth;
        primary = work->primary;
        primary->count += work->depth / 4 + 256;
        if (work->unitsFlags & 0x200) {
            scale = 0x400000 / (s32)scratch->depth;
        }
        scratch->scale = scale;
        primary->valueJ = scale;
        primary->valueL = scratch->side + work->drawState * 2;
        if (scratch->flip != 0) {
            work->primary->flags |= 8;
        } else {
            work->primary->flags &= ~8;
        }
        if (rec->placeFormationUnitsFlags < 0) {
            s32 model = rec->placeFormationUnitsFlags & 0xfff;
            s32 index = ((scratch->direction >> 1) & 1) * 2;
            scratch->offsetX = frmModelOffsetTable[model][index] - 120;
            scratch->offsetY = frmModelOffsetTable[model][index + 1] - 120;
        } else if (work->statusIcon == 13) {
            scratch->offsetX = frmDrawUnitOffsets[frmDrawUnitOffsetIds[work->drawState]][0] + 8;
            scratch->offsetY = frmDrawUnitOffsets[frmDrawUnitOffsetIds[work->drawState]][1] + 8;
        } else {
            s32 index = (scratch->direction >> 1) * 2;
            scratch->offsetX = frmDrawUnitOffsets[frmDrawUnitOffsetIds[work->drawState]][index] + 8;
            scratch->offsetY = frmDrawUnitOffsets[frmDrawUnitOffsetIds[work->drawState]][index + 1] + 8;
        }
        scratch->offsetX = (scratch->offsetX * scratch->scale) >> 12;
        scratch->offsetY = (scratch->offsetY * scratch->scale) >> 12;
        if (work->drawCharaSprObj != (frmDrawUnitsWorkB_t *)-1) {
            work->drawCharaSprObj->flags &= ~2;
        }
        if (work->unitsFlags & 0x400) {
            work->overlays[0]->flags &= ~2;
            work->statusAnim -= work->statusAnim > 0;
            work->overlays[1]->flags &= ~2;
            for (j = 0; j < work->drawOverlayCount; j++) {
                if (work->statusAnim != 0) {
                    frmDrawUnitsWorkB_t *overlay = work->overlays[j];
                    frmDrawUnitsWorkB_t *main = work->primary;
                    overlay->flags |= 2;
                    overlay->count = work->depth / 4 + 259;
                    overlay->valueK = scratch->offsetY + main->valueK;
                    overlay->valueJ = main->valueJ;
                    overlay->buf = scratch->offsetX + main->buf;
                    if (j == 1 && work->statusIcon == 13) {
                        sprObjSetAnim(work->overlays[1]->spriteIndex, (scratch->direction >> 1) + 15, 0);
                        sprObjSetAnim(work->overlays[1]->spriteIndex, (scratch->direction >> 1) + 15,
                                      (s16)work->overlays[1]->count);
                    }
                }
            }
        }
        secondary = work->secondary;
        if (secondary != (frmDrawUnitsWorkB_t *)-1) {
            const s16 *entry = frmDrawUnitsValueB;
            primary = work->primary;
            secondary->valueJ = primary->valueJ;
            secondary->screenPosition = primary->screenPosition;
            secondary->valueI = work->fusionCount;
            for (; entry[0] != -1; entry += 2) {
                if (id == entry[0]) {
                    maskIndex = entry[1];
                    break;
                }
            }
            if ((scratch->orderMasks[maskIndex][scratch->side] >> (work->drawState & 31)) & 1) {
                primary->count = 6;
                secondary->count = 4;
            } else {
                primary->count = 4;
                secondary->count = 6;
            }
            primary->count += work->depth / 4 + 256;
            secondary->valueL = primary->valueL;
            secondary->count += work->depth / 4 + 256;
            if (scratch->flip != 0) {
                work->secondary->flags |= 8;
            } else {
                work->secondary->flags &= ~8;
            }
        }
        base = &frmUnitWork->unit[(u8)work->unit];
        if (!(base->unitsFlags & 0x20)) {
            u8 parts[36];
            if (frmGetUnitParts(work->unit, parts)) {
                u8 *part;
                for (part = parts + 1; *part != 0xff; part++) {
                    frmUnitWork->unit[*part].drawState = base->drawState;
                    frmUnitWork->unit[*part].drawFlags = base->drawFlags;
                }
            }
        }
        btlGetUnitRec((s8)work->index);
        group = frmInitUnitWorkProcB(work, work->playerAnimsBufIndex, shadows);
        if (group != -1 && (s16)shadows[0] != -1) {
            u16 *index;
            frmDrawUnitsWorkB_t *main = work->primary;
            for (index = shadows; (s16)*index != -1; index++) {
                frmDrawUnitsWorkB_t **slot = &frmShadowObjs[(s16)*index];
                frmDrawUnitsWorkB_t *sprite = *slot;
                u16 *tex = frmGetModelSlotTexGet(work->modelSlot,
                                              (s16)*index + group * frmUnitOrderTable[work->playerAnimsBufIndex]);
                (*slot)->sprObj = main->sprObj;
                (*slot)->valueB = main->valueB;
                (*slot)->valueC = main->valueC;
                (*slot)->valueF = main->valueF;
                (*slot)->valueG = main->valueG;
                (*slot)->valueH = main->valueH;
                sprite->texture = tex;
                (*slot)->valueK = main->valueK;
                (*slot)->valueD = main->valueD;
                (*slot)->valueE = main->valueE;
                (*slot)->valueI = main->valueI;
                (*slot)->valueJ = main->valueJ;
                (*slot)->buf = main->buf;
                (*slot)->valueM = main->valueM;
                (*slot)->valueL = main->valueL;
                (*slot)->valueP = main->valueP;
                (*slot)->count = main->count;
                (*slot)->valueN = main->valueN;
                (*slot)->valueO = main->valueO;
            }
        }
        *unit = *work;
    }
    for (i = 0, unit = frmUnitWork->unit; i < frmUnitWork->count; i++, unit++) {
        if ((unit->unitsFlags & 1) && !(unit->unitsFlags & 0x20) && (s8)unit->shadow != -1) {
            scratch->sample.vy = 0;
            scratch->sample.vx = unit->drawPosition.vx;
            scratch->sample.vz = unit->drawPosition.vz;
            fldObjShadowSetPos((s8)unit->shadow, &scratch->sample);
            fldObjShadows->rec[(s8)unit->shadow].shade = 64;
            fldObjShadows->rec[(s8)unit->shadow].valueC = btlBgInitWorkCalc() - 8;
        }
    }
    orderCount = 0;
    order = __builtin_alloca(frmUnitWork->count * sizeof(*order));
    for (i = 0, unit = frmUnitWork->unit; i < frmUnitWork->count; i++, unit++) {
        if ((unit->unitsFlags & 1) && !(unit->unitsFlags & 0x20)) {
            order[orderCount++] = unit;
        }
    }
    qsort((char *)order, orderCount, sizeof(*order), frmRollUnitSpeedNopCalc);
    for (i = 0; i < orderCount; i++) {
        u16 *index;
        unit = order[i];
        btlSetDrawOrder(i, unit->depth);
        if ((unit->unitsFlags & 0x1e) == 0x10) {
            unit->primary->count -= 8;
        } else {
            btlGetUnitRec((s8)unit->index);
            if (frmInitUnitWorkProcB(unit, unit->playerAnimsBufIndex, shadows) == -1) {
                continue;
            }
            if (!(unit->unitsFlags & 0x20)) {
                for (index = shadows; (s16)*index != -1; index++) {
                    frmDrawUnitsWorkB_t *sprite = frmShadowObjs[(s16)*index];
                    sprite->flags &= ~8;
                    sprite->flags = (sprite->flags & ~128) | 2;
                }
            } else {
                for (index = shadows; (s16)*index != -1; index++) {
                    frmDrawUnitsWorkB_t *sprite = frmShadowObjs[(s16)*index];
                    sprite->flags &= ~8;
                    sprite->flags &= ~(128 | 2);
                }
            }
        }
    }
    btlClearDrawOrder(orderCount);
}
#else
INCLUDE_ASM(frmDrawUnits);
#endif

INCLUDE_ASM(frmSetUnitMapCells);
INCLUDE_ASM(frmAddUnit);
INCLUDE_ASM(frmAddUnitArgArgProc);
INCLUDE_ASM(frmAddUnitArg1Arg0);
INCLUDE_ASM(frmAddUnitArg0Arg0);
INCLUDE_ASM(frmAddPersonaRankExp);
INCLUDE_ASM(btlInitPartyWorkProc);

#ifdef NON_MATCHING
static inline btlPartyRec_t *btlInitPartyWriteVitals(btlPartyRec_t *party, s16 *memberHP, s16 *memberSP,
                                                   s32 hp, s16 sp)
{
    s16 spValue = sp;
    party->gameRec.sp = spValue;
    ++party;
    *memberHP = hp;
    *memberSP = spValue;
    return party;
}

/* Vital-stat halfword extensions, address materialization, and saved-register assignment (22 aligned words differ) */
void btlInitPartyWork(void)
{
    btlPartyRec_t *party = btlPartyRec;
    sysGameRec_t *member;
    u8 *slots;
    u8 *modelData;
    s32 remaining = 6;

    do {
        party->gameRec.flags = 0;
    } while ((void *)++party != D_08E89990);
    btlInitAllUnitStatus();
    party = btlPartyRec;

    frmInitUnitWork((frmUnitWork_t *)(btlGetWorkBase() + BTL_PARTY_ARENA_UNITS), 16);
    btlInitDrawOrder((s32 *)(btlGetWorkBase() + BTL_PARTY_ARENA_DRAW_ORDER), 16, 256, 8);
    frmInitEnableMap(0, (u32 *)(btlGetWorkBase() + BTL_PARTY_ARENA_ENABLE_MAP), 141, 141);
    frmInitTaskList((frmTaskList_t *)(btlGetWorkBase() + BTL_PARTY_ARENA_TASK_LIST), 80);
    slots = btlGetWorkBase();
    modelData = btlGetWorkBase();
    frmInitModelSlots((frmModelSlotWork_t *)(slots + BTL_PARTY_ARENA_MODEL_SLOTS), 14,
                      modelData + BTL_PARTY_ARENA_MODEL_DATA, 0x2bc00);

    member = fldLocation.btlMemberRecTable;
    do {
        if (member->flags & 1) {
            u32 flags;
            btlUpdateEquipByFlag(member);
            flags = member->flags;
            if ((flags & 1) && (flags & 0x10)) {
                if (btlEcmCheckGuestUnit(member) == 1) {
                    s16 hp = member->hp;
                    s16 sp = member->sp;
                    s16 *memberHP;
                    s16 *memberSP;

                    datSetupUnitStats(member->id, &party->gameRec, 0);
                    member->battleStats[0] = party->gameRec.battleStats[0];
                    memberHP = &member->hp;
                    memberSP = &member->sp;
                    if (hp == 0) {
                        party->gameRec.hp = party->gameRec.hpMax;
                        party = btlInitPartyWriteVitals(party, memberHP, memberSP, 0, sp);
                    } else {
                        party->gameRec.hp = hp;
                        party = btlInitPartyWriteVitals(party, memberHP, memberSP, hp, sp);
                    }
                }
            }
        }
        ++member;
    } while (--remaining != 0);
    btlInitFormationPositions();
}
#else
INCLUDE_ASM(btlInitPartyWork);
#endif

#ifdef NON_MATCHING
/* Loop layout, argument scheduling and register allocation (62 aligned words differ) */
void frmSetUnitAnim(frmCmdArgs_t *args)
{
    enum { SHADOW_COUNT = 6 };
    frmUnit_t *unit = &frmUnitWork->unit[args->unit];
    frmDrawUnitsWorkB_t **shadow = frmShadowObjs;
    s32 i = 0;
    s32 count;
    s32 anim;
    frmSprObj_t *sprite;
    frmSprObj_t *sub;
    frmDrawUnitsWorkB_t *shadowSprite;
    s32 facing;
    s32 baseAnim;
    s32 subAnim;

    for (i = 0; i < SHADOW_COUNT; ++i) {
        shadowSprite = *shadow++;
        if (shadowSprite == (frmDrawUnitsWorkB_t *)-1)
            continue;
        if (shadowSprite == unit->primary)
            break;
    }
    count = i == SHADOW_COUNT ? 1 : SHADOW_COUNT;

    shadow = frmShadowObjs;
    i = 0;
    anim = args->animId;
    if (count <= 1)
        goto primary;
    goto shadowUpdate;

shadowHide:
    sub->flags = (sub->flags & ~2) | 4;
shadowNext:
    ++i;
    ++shadow;
    if (i == count)
        goto done;
shadowUpdate:
    baseAnim = (s16)anim * 2;
    shadowSprite = *shadow;
    if (shadowSprite == (frmDrawUnitsWorkB_t *)-1)
        goto shadowNext;
    facing = shadowSprite->valueL & 1;
    sprObjSetAnim(shadowSprite->spriteIndex, facing + baseAnim, 0);
    sub = unit->sprObj[0].subSprObj;
    anim = args->animId;
    if (sub == (frmSprObj_t *)-1)
        goto shadowNext;
    subAnim = (s16)anim * 2 + facing;
    if ((s16)anim >= 26)
        goto shadowHide;
    sprObjSetAnim(sub->index, subAnim, 0);
    anim = args->animId;
    goto shadowNext;
done:
    unit->drawState = anim;
    frmGetUnitPartsProc((s8)args->unit);
    return;

primaryHide:
    sub->flags = (sub->flags & ~2) | 4;
primaryNext:
    i++;
    if (i == count)
        goto done;
primary:
    baseAnim = (s16)anim * 2;
    sprite = unit->sprObj[0].sprObj;
    if (sprite == (frmSprObj_t *)-1)
        goto primaryNext;
    facing = sprite->unitAnimFlags & 1;
    sprObjSetAnim(sprite->index, facing + baseAnim, 0);
    sub = unit->sprObj[0].subSprObj;
    anim = args->animId;
    if (sub == (frmSprObj_t *)-1)
        goto primaryNext;
    if ((s16)anim >= 26)
        goto primaryHide;
    sprObjSetAnim(sub->index, facing + (s16)anim * 2, 0);
    anim = args->animId;
    goto primaryNext;
}
#else
INCLUDE_ASM(frmSetUnitAnim);
#endif

INCLUDE_ASM(frmCompareUnitDistCalc);
INCLUDE_ASM(frmCompareUnitDist);
INCLUDE_ASM(frmResetShadowSlots);
INCLUDE_ASM(frmCreateShadowObj);
INCLUDE_ASM(frmFreeUnitEffectSprs);
INCLUDE_ASM(frmFreeUnitEffectSprsDraw);

#ifdef NON_MATCHING
/* Distance-loop scheduling and sort exit differ (33 words off) */
s32 frmCalcMoveNearPos(frmCmdArgs_t *args)
{
    s32 distances[4];
    s32 order[4];
    s32 targetWidth = frmGetModelWidth(frmUnitWork->unit[args->target].model);
    s32 unitWidth = frmGetModelWidth(frmUnitWork->unit[args->unit].model);
    frmUnit_t *target = &frmUnitWork->unit[args->target];
    frmUnit_t *unit = &frmUnitWork->unit[args->unit];
    s32 targetX = (s16)target->enablePos[0] + 70;
    s32 targetY = (s16)target->enablePos[1] + 70;
    s32 unitX = (s16)unit->enablePos[0] + 70;
    s32 unitY = (s16)unit->enablePos[1] + 70;
    s32 step = (((s16)(targetWidth / 8) + (s16)(unitWidth / 8)) >> 1) + args->approachDist;
    s16 (*direction)[2] = frmCalcMoveNearPosBuf;
    s32 i;
    s32 passes;

    for (i = 0; i < 4; i++, direction++) {
        s32 *distance;
        s32 x, y, dx, dy;
        order[i] = i;
        distance = &distances[i];
        x = targetX + (*direction)[0] * step;
        y = targetY + step * (*direction)[1];
        dy = unitY - y;
        dx = unitX - x;
        *distance = (u32)dx * dx + (u32)dy * dy;
    }

    for (passes = 3; passes >= 0; --passes) {
        if (passes > 0) {
            s32 *distance = distances;
            s32 *entry = order + 1;
            i = 0;
            do {
                s32 first = distance[0];
                s32 second = distance[1];
                if (second < first) {
                    s32 next = entry[0];
                    s32 prev = entry[-1];
                    distance[1] = first;
                    distance[0] = second;
                    entry[0] = prev;
                    entry[-1] = next;
                }
                distance++;
                entry++;
            } while (++i != passes);
        }
    }
    return order[0];
}
#else
INCLUDE_ASM(frmCalcMoveNearPos);
#endif

void frmCompareUnitDistNop(void)
{
}

#ifdef NON_MATCHING
/* 2 aligned diffs: local direction-table and axis stack stores are exchanged */
void frmCompareUnitDistNopProc(s32 index, frmUnit_t *unit)
{
    enum { GRID_SIZE = 5, GRID_X, GRID_Z };
    struct {
        frmNopDirections_t directions;
        s16 candidate[20];
    } work;
    s32 attempts = 0;
    s32 step = 0;
    s32 axis;
    s16 baseZ, baseX;
    const s16 *offset, *direction;
    s16 z, x, dz, dx;

    work.directions.words[1] = lit_InitFuncIs08911d78_08bffb7c.words[1];
    work.directions.words[0] = lit_InitFuncIs08911d78_08bffb7c.words[0];
    axis = index & 1;
    baseZ = unit->enablePos[1];
    baseX = unit->enablePos[0];
    work.candidate[GRID_SIZE] = frmGetModelWidth(unit->model) / 8;
    offset = frmCompareUnitDistNopProcBuf[index];
    z = baseZ;
    {
        s32 displacement = axis * sizeof(work.directions.axes[0]);
        direction = (const s16 *)(displacement + (s32)work.directions.axes);
    }
    dz = direction[1];
    dx = direction[0];
    x = baseX;

    for (;;) {
        work.candidate[GRID_X] = x + 70;
        work.candidate[GRID_Z] = z + 70;
        if (axis == 0) {
            if ((u16)(x + 40) <= 80)
                goto findCandidate;
        } else if ((u16)(z + 40) <= 80) {
findCandidate:
            if (emtFindFreePosProc(work.candidate) == 1)
                break;
            attempts++;
        }
        step++;
        if (attempts < 80) {
            dx = -dx;
            dz = -dz;
        } else {
            if (offset[0] != 0)
                baseX += (u32)offset[0];
            if (offset[1] != 0)
                baseZ += offset[1];
            dx = -dx;
            dz = -dz;
            z = baseZ;
            x = baseX;
            attempts = 0;
            step = 0;
        }
        s16 nextX = x + step * dx;
        s16 nextZ = z + step * dz;
        x = nextX;
        z = nextZ;
    }
    unit->enablePos[0] = x;
    unit->enablePos[1] = z;
}
#else
INCLUDE_ASM(frmCompareUnitDistNopProc);
#endif

#ifdef NON_MATCHING
/* 9 words off: saved sort count and global work address use swapped registers. */
void frmCompareUnitDistNopRun(frmCmdArgs_t *args)
{
    frmCmdArgsList_t work;
    char *ids = (char *)work.list;
    char *cursor;
    s16 z = args->z;
    s16 y = args->dir;
    s16 x = args->x;
    frmUnitWork_t *unitWork;
    s32 count;
    char id;
    frmUnit_t *unit;
    s32 side;

    work.args.flag = 2;
    work.args.skillTargetSide = -1;
    work.args.list = work.list;
    count = frmGetLivingUnitList(&work.args);
    frmClearEnableMap();

    id = *ids;
    if (id != -1) {
        frmUnit_t *units = frmUnitWork->unit;
        cursor = ids;
        do {
            s32 nextX, nextY, nextZ;
            unit = &units[(u8)id];
            nextX = (u16)unit->homePosition.vx;
            nextY = (u16)unit->homePosition.vy;
            nextZ = (u16)unit->homePosition.vz;
            nextX -= x;
            nextY -= y;
            nextZ -= z;
            unit->homePosition.vx = nextX;
            unit->homePosition.vy = nextY;
            unit->homePosition.vz = nextZ;
            ++cursor;
            unit->drawPosition = unit->homePosition;
            id = *cursor;
        } while (id != -1);
    }
    qsort(ids, count, sizeof(*ids), frmCompareUnitDist);

    id = (s8)work.list[0];
    cursor = ids;
    while (id != -1) {
activeUnit:
        unitWork = frmUnitWork;
        unit = &unitWork->unit[(u8)id];
        frmSetUnitListEndSet(unit->unit, unit->enablePos);
        side = -1;
        if ((s16)unit->enablePos[1] > 40) {
            unit->enablePos[1] = 40;
            side = 2;
        }
        if ((s16)unit->enablePos[1] < -40) {
            unit->enablePos[1] = -40;
            side = 0;
        }
        if ((s16)unit->enablePos[0] > 40) {
            unit->enablePos[0] = 40;
            side = 3;
        }
        if ((s16)unit->enablePos[0] < -40) {
            side = 1;
            unit->enableX = -40;
        }
        if (side != -1)
            goto reposition;
        if (frmGetUnitEnemyKind(unit->unit) != 0)
            goto skipUnit;
markArea:
        ++cursor;
        frmMarkEnableArea(unit->enableX, unit->enableZ, unit->modelWidth);
        frmCopyUnitPosToParts(unit->unit);
        id = *cursor;
    }
    return;
reposition:
    frmCompareUnitDistNopProc(side, unit);
    frmGetUnitCellPos(unit->unit, &unit->homePosition);
    unit->drawPosition = unit->homePosition;
    if (__builtin_expect(frmGetUnitEnemyKind(unit->unit) == 0, 0))
        goto markArea;
skipUnit:
    id = *++cursor;
    if (id != -1)
        goto activeUnit;
}
#else
INCLUDE_ASM(frmCompareUnitDistNopRun);
#endif

INCLUDE_ASM(btlInitUnits);
INCLUDE_ASM(frmClearEnableMap);
INCLUDE_ASM(frmClearEnableMapGet);
INCLUDE_ASM(frmMarkEnableAreaProc);
INCLUDE_ASM(frmMarkEnableArea);
INCLUDE_ASM(frmUnmarkEnableArea);
INCLUDE_ASM(frmUnmarkEnableAreaProc);
INCLUDE_ASM(frmFindPosNearUnitProc);
INCLUDE_ASM(frmInitEnableMap);
INCLUDE_ASM(frmInitEnableMapProc);
INCLUDE_ASM(frmEnableList);
INCLUDE_ASM(frmEnableListSet);
INCLUDE_ASM(frmEnableListRun);
INCLUDE_ASM(frmFindUnitTask);

void frmFindUnitTaskNop(void)
{
}

void btlSetEscapeFlag(s32 a1, s32 a2, s32 a3)
{
    btlEscapeFlag = a1;
}

INCLUDE_ASM(btlSetEscapeFlagRun);
INCLUDE_ASM(frmCheckTaskFunc);
INCLUDE_ASM(frmInitTaskList);
INCLUDE_ASM(frmInitTaskListRun);
INCLUDE_ASM(btlUpdateFrameRun);

#ifdef NON_MATCHING
/* 66 aligned differences: loop/append block layout, register allocation and scheduling */
void frmInitTaskListProc(btlVoiceLoadFuncsWork_t *work)
{
    frmTaskList_t *list = frmTaskList;
    frmInitEnableMapWork_t *node = &list->nodes[1];
    frmInitEnableMapWork_t *last;
    s32 count = list->count;
    u32 i;

    for (i = 0; (s32)i < count; ++i, ++node) {
        u8 index = node->voice.fusionUnits;
        void *task;

        if (index == 0xFF || work->fusionUnits != index)
            continue;
        task = node->voice.task;
        if (task != work->task)
            continue;
        if (list->flag == 1)
            return;
        node = list->nodes[0].next;
        if (node != NULL) {
            if (task == frmUpdateHpChangeRunC) {
                s32 (*hpTask)(frmUpdateHpChangeWorkB_t *) = task;

                for (; node != NULL; node = node->next) {
                    if (node->payload.index != index)
                        continue;
                    if (node->payload.hpChangeFunc != hpTask)
                        continue;
                    if (&node->voice != work)
                        continue;
                    goto remove;
                }
            } else {
                do {
                    if (node->voice.fusionUnits == index && node->voice.task == task)
                        goto remove;
                    node = node->next;
                } while (node != NULL);
                frmTaskList->flag = 1;
                list = frmTaskList;
                goto insert;
            }
        }
        goto replacing;
    }
    if (count > 0)
        goto exhausted;

insert:
    count = list->count;
    last = list->tail;
    node = &list->nodes[1];
    if (count > 0) {
    scanFree:
        for (i = 0; (s32)i < count; ++i, ++node) {
            if (node->voice.fusionUnits == 0xFF)
                break;
        }
    }
    list = frmTaskList;
    node->next = NULL;
append:
    node->unitTaskNop = last;
    last->next = node;
    list->tail = node;
    node->voice = *work;
    return;

exhausted:
    list = frmTaskList;
    count = list->count;
    last = list->tail;
    node = &list->nodes[1];
    if (count > 0)
        goto scanFree;
    node->next = NULL;
    goto append;

remove:
    if (__builtin_expect(node == list->tail, 0))
        list->tail = node->unitTaskNop;
    {
        frmInitEnableMapWork_t *next = node->next;
        node->voice.fusionUnits = 0xFF;
        if (next != NULL)
            next->unitTaskNop = node->unitTaskNop;
        node->unitTaskNop->next = next;
    }
replacing:
    list = frmTaskList;
    list->flag = 1;
    goto insert;
}
#else
INCLUDE_ASM(frmInitTaskListProc);
#endif

INCLUDE_ASM(frmUpdateHpChangeRun);
INCLUDE_ASM(frmUpdateHpChangeRunB);
INCLUDE_ASM(frmUpdateHpChangeRunC);
INCLUDE_ASM(frmUpdateHpChange);
INCLUDE_ASM(frmUpdateSpChange);

#ifdef NON_MATCHING
/* Saved-register allocation, address scheduling and reset back-edge relocation (27 words differ) */
void frmUpdateSpChangeProc(frmUpdateSpChangeWorkB_t *work)
{
    s32 i = 0;
    s32 j;
    frmUnit_t *unit = &frmUnitWork->unit[work->index];
    s32 time = work->time + 256;
    frmSprObj_t *sprite;
    s32 angle;
    frmTaskList_t *list;
    frmInitEnableMapWork_t *node;

    time = time < 4096 ? time : 4096;
    work->time = time;
    angle = time >> 1;
    sprite = unit->sprObj[0].sprObj;
    do {
        ++i;
        if (sprite != (frmSprObj_t *)-1) {
            sprite->pulseR = frmSpPulseColor(work->pulseR, angle);
            sprite->pulseG = frmSpPulseColor(work->pulseG, angle);
            sprite->pulseB = frmSpPulseColor(work->pulseB, angle);
        }
        if (__builtin_expect(i == 2, 1))
            break;
        if (i == 1)
            sprite = unit->sprObj[0].subSprObj;
    } while (1);

    if (work->time < 4096)
        return;

    sprite = unit->sprObj[0].sprObj;
    j = 0;
    do {
        ++j;
        if (sprite != (frmSprObj_t *)-1)
            sprite->pulseR = sprite->pulseG = sprite->pulseB = -128;
        if (__builtin_expect(j == 2, 1))
            break;
        if (j == 1)
            sprite = unit->sprObj[0].subSprObj;
    } while (1);

    list = frmTaskList;
    for (node = list->nodes[0].next; node != NULL; node = node->next) {
        if (node->payload.index == work->index && node->taskListFunc == work->func &&
            (node->payload.hpChangeFunc != frmUpdateHpChangeRunC || (void *)&node->payload == (void *)work)) {
            frmInitEnableMapWork_t *next;
            if (list->tail == node)
                list->tail = node->unitTaskNop;
            next = node->next;
            node->payload.index = 0xFF;
            if (next != NULL)
                next->unitTaskNop = node->unitTaskNop;
            node->unitTaskNop->next = next;
            break;
        }
    }
}
#else
INCLUDE_ASM(frmUpdateSpChangeProc);
#endif

INCLUDE_ASM(frmUpdateSpChangeRun);
INCLUDE_ASM(frmUpdateSpChangeUpdate);
INCLUDE_ASM(frmStartHpChangeLoad);
INCLUDE_ASM(btlPlayEscapeProc);
INCLUDE_ASM(frmStartHpChangeProc);

#ifdef NON_MATCHING
/* 18 aligned diffs: merged exhausted scan and remaining free-slot cursor scheduling */
void frmStartHpChangeRun(u8 unitId, s16 targetScale, s16 show)
{
    frmTaskPayload_t payload;
    frmUnit_t *unit = &frmUnitWork->unit[unitId];
    frmInitEnableMapWork_t *node, *last;
    frmTaskList_t *list;
    s32 count;
    u32 i;
    s32 freeIndex;

    if (unit->scale == targetScale)
        return;

    list = frmTaskList;
    list->flag = 0;
    payload.hpChange.index = unitId;
    payload.hpChange.time = 0;
    payload.hpChange.baseScale = unit->scale;
    payload.hpChange.scaleAmp = targetScale - unit->scale;
    payload.hpChangeFunc = frmUpdateHpChangeRunC;
    payload.hpChange.show = show;

    count = list->count;
    node = &list->nodes[1];
    i = 0;
    while (count > (s32)i) {
        u8 index = node->payload.index;
        if (index != 0xFF && index == payload.index && node->payload.hpChangeFunc == payload.hpChangeFunc) {
            if (list->flag == 1)
                return;

            for (node = list->nodes[0].next; node != NULL; node = node->next) {
                if (node->payload.index == payload.index &&
                    node->payload.hpChangeFunc == frmUpdateHpChangeRunC &&
                    ((u32)&node->payload ^ (u32)&payload) == 0) {
                    frmInitEnableMapWork_t *next;
                    if (list->tail == node)
                        list->tail = node->unitTaskNop;
                    next = node->next;
                    node->payload.index = 0xFF;
                    if (next != NULL)
                        next->unitTaskNop = node->unitTaskNop;
                    node->unitTaskNop->next = next;
                    break;
                }
            }
            frmTaskList->flag = 1;
            break;
        }
        ++node;
        ++i;
    }

    list = frmTaskList;
    count = list->count;
    last = list->tail;
    node = &list->nodes[1];
    if (count > 0) {
        frmInitEnableMapWork_t *next = &list->nodes[2];
        freeIndex = 1;
        if (node->payload.index != 0xFF) {
            u8 index;
            do {
                ++node;
                if (count == freeIndex)
                    break;
                index = next++->payload.index;
                ++freeIndex;
            } while (index != 0xFF);
        }
    }
    node->next = NULL;
    node->unitTaskNop = last;
    last->next = node;
    frmTaskList->tail = node;
    node->payload = payload;
}
#else
INCLUDE_ASM(frmStartHpChangeRun);
#endif

INCLUDE_ASM(frmStartHpChange);

#ifdef NON_MATCHING
/* 46 aligned diffs: callback materialization, duplicate allocation paths and register scheduling */
void frmStartSpChange(s8 index, s16 delta)
{
    frmTaskPayload_t payload;
    u8 unitId = index;
    frmUnit_t *unit = &frmUnitWork->unit[unitId];
    frmTaskList_t *list;
    frmTaskList_t *allocList;
    frmInitEnableMapWork_t *node, *last;
    frmInitEnableMapWork_t *freeNode;
    s32 count;
    s32 freeIndex;
    u32 i;

    unit->spSp = unit->sp;
    list = frmTaskList;
    node = &list->nodes[1];
    payload.spChange.delta = delta;
    payload.spChange.time = 0;
    payload.spChangeFunc = frmUpdateSpChange;
    count = list->count;
    if (count > 0) {
        i = 0;
        do {
            u8 occupied = node->payload.index;
            ++i;
            if (occupied != 0xFF && unitId == occupied && node->payload.spChangeFunc == payload.spChangeFunc) {
                if (list->flag == 1)
                    return;

                for (node = list->nodes[0].next; node != NULL; node = node->next) {
                    if (node->payload.index == unitId && node->payload.spChangeFunc == frmUpdateSpChange) {
                        frmInitEnableMapWork_t *next;
                        if (node == list->tail)
                            list->tail = node->unitTaskNop;
                        next = node->next;
                        node->payload.index = 0xFF;
                        if (next != NULL)
                            next->unitTaskNop = node->unitTaskNop;
                        node->unitTaskNop->next = next;
                        break;
                    }
                }
                frmTaskList->flag = 1;
                break;
            }
            ++node;
            if (i == (u32)count)
                goto exhausted;
        } while (1);
    }

    allocList = frmTaskList;
    count = allocList->count;
    last = allocList->tail;
    freeNode = &allocList->nodes[1];
    if (count > 0) {
scan:
        ;
        u8 *next = (u8 *)allocList->nodes + 2 * sizeof(*freeNode) +
            __builtin_offsetof(frmInitEnableMapWork_t, payload.index);
        freeIndex = 1;
        if (freeNode->payload.index != 0xFF) {
            u8 occupied;
            do {
                ++freeNode;
                if (freeIndex == count)
                    break;
                occupied = *next;
                next += sizeof(*freeNode);
                ++freeIndex;
            } while (occupied != 0xFF);
        }
    }
    allocList = frmTaskList;
append:
    freeNode->next = NULL;
    freeNode->unitTaskNop = last;
    last->next = freeNode;
    allocList->tail = freeNode;
    payload.spChange.index = unitId;
    freeNode->payload = payload;
    return;

exhausted:
    allocList = frmTaskList;
    count = allocList->count;
    last = allocList->tail;
    freeNode = &allocList->nodes[1];
    if (count > 0)
        goto scan;
    allocList = frmTaskList;
    goto append;
}
#else
INCLUDE_ASM(frmStartSpChange);
#endif

#ifdef NON_MATCHING
/* 42 aligned diffs: task-list branch layout and temporary register allocation */
void frmStartSpChangeRun(s8 unitId, const u8 *color)
{
    frmTaskPayload_t payload;
    u8 index = unitId;
    frmTaskList_t *list;
    frmTaskList_t *allocList;
    frmInitEnableMapWork_t *node;
    frmInitEnableMapWork_t *last, *freeNode;
    s32 count;
    s32 i;
    u32 freeIndex;
    void (*callback)(frmUpdateSpChangeWorkB_t *) = frmUpdateSpChangeProc;

    payload.spPulse.pulseR = color[0] - 128;
    payload.spPulse.pulseG = color[1] - 128;
    payload.spPulse.pulseB = color[2] - 128;
    payload.spPulse.time = 0;
    list = frmTaskList;
    node = &list->nodes[1];
    count = list->count;
    if (count <= 0) {
        allocList = frmTaskList;
        goto findFree;
    }
    i = 0;
    do {
        u8 occupied = node->payload.index;
        ++i;
        if (occupied != 0xFF && index == occupied && node->payload.spPulseFunc == callback) {
            if (list->flag == 1)
                return;

            for (node = list->nodes[0].next; node != NULL; node = node->next) {
                if (node->payload.index == index && node->payload.spPulseFunc == frmUpdateSpChangeProc) {
                    frmInitEnableMapWork_t *next;
                    if (node == list->tail)
                        list->tail = node->unitTaskNop;
                    next = node->next;
                    node->payload.index = 0xFF;
                    if (next != NULL)
                        next->unitTaskNop = node->unitTaskNop;
                    node->unitTaskNop->next = next;
                    break;
                }
            }
            allocList = frmTaskList;
            allocList->flag = 1;
            goto findFree;
        }
        if (i == count)
            goto exhausted;
        ++node;
    } while (1);

findFree:
    count = allocList->count;
    last = allocList->tail;
    freeNode = &allocList->nodes[1];
    if (count > 0) {
scan:
        ;
        frmInitEnableMapWork_t *next = &allocList->nodes[2];
        freeIndex = 1;
        if (freeNode->payload.index != 0xFF) {
            u8 occupied;
            do {
                ++freeNode;
                if (freeIndex == (u32)count)
                    break;
                occupied = next++->payload.index;
                ++freeIndex;
            } while (occupied != 0xFF);
        }
    }
append:
    allocList = frmTaskList;
    freeNode->next = NULL;
    freeNode->unitTaskNop = last;
    last->next = freeNode;
    payload.spPulseFunc = callback;
    allocList->tail = freeNode;
    payload.spPulse.index = index;
    freeNode->payload = payload;
    return;

exhausted:
    allocList = frmTaskList;
    count = allocList->count;
    last = allocList->tail;
    freeNode = &allocList->nodes[1];
    if (count > 0)
        goto scan;
    goto append;
}
#else
INCLUDE_ASM(frmStartSpChangeRun);
#endif

INCLUDE_ASM(frmInitModelSlotsRun);
INCLUDE_ASM(btlPlayDefeatRun);
INCLUDE_ASM(frmInitModelSlots);

void frmInitModelSlotsNop(void)
{
}

#ifdef NON_MATCHING
/* 16 aligned differences: redundant halfword masks and scan register allocation */
s32 frmAllocModelSlot(s32 dataSize, s32 texSize, s8 modelIndex)
{
    s32 dataCapacity, texCapacity;
    s32 count;
    s32 i;
    s32 space, needed;
    s32 candidate = modelIndex;
    s8 index;
    frmModelSlotWork_t *work = frmModelSlotWork;
    btlLoadPartyPersonaModelsWork_t *slot = work->slots;

    space = work->heapSize;
    needed = work->heapUsed + (dataSize + texSize);
    if (space >= needed) {
        count = work->slotCount;
        for (i = 0; i < count; i++, slot++) {
            if (!slot->modelSlotsFlags)
                break;
        }
        dataCapacity = slot->modelSlotsValue;
        texCapacity = slot->modelSlotsValueB;
    } else {
        count = work->slotCount;
        if (count > 0) {
            u32 checked = 0;
            do {
                checked++;
                if (!slot->modelSlotsFlags) {
                    dataCapacity = slot->modelSlotsValue;
                    if ((u16)dataCapacity >= dataSize) {
                        texCapacity = slot->modelSlotsValueB;
                        if ((u16)texCapacity >= texSize)
                            goto found;
                    }
                }
                slot++;
            } while (count != (s32)checked);
        }
        dataCapacity = slot->modelSlotsValue;
        texCapacity = slot->modelSlotsValueB;
    }
found:
    slot->modelSlotsFlags = 1;
    slot->allocModelSlotFlags = 0;
    slot->state = 1;
    index = slot->indexD;
    if ((u16)dataCapacity == 0) {
        frmModelSlotWork_t *alloc = frmModelSlotWork;
        s32 used;
        btlLoadPartyModelsWork_t *data;

        slot->modelSlotsValue = dataSize;
        used = alloc->heapUsed;
        data = (btlLoadPartyModelsWork_t *)(alloc->heap + used);
        alloc->heapUsed = dataSize + used;
        slot->allocModelSlotValue = data;
        slot->modelSlotData = data;
    } else {
        slot->modelSlotData = slot->allocModelSlotValue;
    }
    if ((u16)texCapacity == 0) {
        frmModelSlotWork_t *alloc = frmModelSlotWork;
        s32 used;
        btlLoadPartyModelsWorkB_t *tex;

        slot->modelSlotsValueB = texSize;
        used = alloc->heapUsed;
        tex = (btlLoadPartyModelsWorkB_t *)(alloc->heap + used);
        slot->modelSlotTex = tex;
        slot->allocModelSlotValueB = tex;
        alloc->heapUsed = texSize + used;
    } else {
        slot->modelSlotTex = slot->allocModelSlotValueB;
    }
    if (candidate != -1) {
        slot->modelTableIndex = candidate;
    } else if ((s8)slot->modelTableIndex == candidate) {
        btlLoadPartyPersonaModelsWork_t *base = frmModelSlotWork->slots;

        count = frmModelSlotWork->slotCount;
        candidate = 0;
        do {
            btlLoadPartyPersonaModelsWork_t *other = base;
            for (i = 0; i < count; i++, other++) {
                if ((other->modelSlotsFlags & 1) && (s8)other->indexD != index &&
                    (u32)(s8)other->modelTableIndex == (u32)candidate)
                    break;
            }
            if (count == i) {
                slot->modelTableIndex = candidate;
                break;
            }
        } while (++candidate != 14);
    }
    slot->count = 0;
    slot->allocModelSlotBufC = slot->modelSlotData;
    return index;
}
#else
INCLUDE_ASM(frmAllocModelSlot);
#endif

btlLoadPartyModelsWork_t *frmGetModelSlotData(char index)
{
  return frmModelSlotWork->slots[index].modelSlotData;
}

INCLUDE_ASM(frmAllocModelSlotData);

s32 frmCreateUnitShadowGet(s16 index)
{
  return frmModelSlotWork->slots[(s8)index].count;
}

INCLUDE_ASM(frmGetModelSlotTexGet);

btlLoadPartyModelsWorkB_t *frmGetModelSlotTex(char index)
{
  return frmModelSlotWork->slots[index].modelSlotTex;
}

INCLUDE_ASM(frmGetModelSlotTexPos);
INCLUDE_ASM(frmGetModelSlotClutPos);
INCLUDE_ASM(frmCreateUnitSprGet);
INCLUDE_ASM(frmCreateUnitSprGetB);
INCLUDE_ASM(frmGetModelSlot);
INCLUDE_ASM(frmFindAllocModelSlot);
INCLUDE_ASM(frmFindModelSlotByOwner);
INCLUDE_ASM(frmFindFreeModelSlot);
INCLUDE_ASM(frmCountModelSlotsByOwner);
INCLUDE_ASM(frmFindModelSlotByState);
INCLUDE_ASM(frmFindModelSlotByStateCalc);
INCLUDE_ASM(frmFindModelSlotById);
INCLUDE_ASM(sysModeBattleProcB);
INCLUDE_ASM(btlLoadPartyModelsProc);
INCLUDE_ASM(btlLoadPartyModels);

void frmFindModelSlotByIdNop(void)
{
}

INCLUDE_ASM(frmLoadModelCb);

s32 frmGetModelLoaded(s32 a1, s32 a2)
{
    return frmModelLoaded;
}

INCLUDE_ASM(frmLoadModelEntry);
INCLUDE_ASM(btlAllocPersonaModel);
INCLUDE_ASM(btlSetIntroBgmIdLoad);
INCLUDE_ASM(btlSetIntroBgmIdCalc);
INCLUDE_ASM(btlSetIntroBgmIdGet);
INCLUDE_ASM(btlSetIntroBgmId);

void btlFreeEncounterPictures(void)
{
    s32 i;
    u32 *p = btlEncounterPictures;

    for (i = 305; i < 310; i++, p++) {
        *p = 0;
        drawFreePicture(i);
    }
    drawFreePicture(310);
    drawFreePicture(311);
    drawFreePicture(312);
    drawFreePicture(313);
}

INCLUDE_ASM(fclLoadEffectBnpEntry);

void frmClearModelLoadAddr()
{
  frmModelLoadAddr = 0;
}

INCLUDE_ASM(frmSetupModelSlot);

#ifdef NON_MATCHING
static inline __attribute__((always_inline)) void btlCopyAreaModelData(void *dst, const void *src, size_t size)
{
    const u8 *end = (const u8 *)src + size;
    if (((u32)src | (u32)dst) & 3) {
        const u16 *from = src;
        u16 *to = dst;
        do {
            u16 h0 = from[0], h1 = from[1], h2 = from[2], h3 = from[3];
            to[0] = h0;
            to[1] = h1;
            to[2] = h2;
            to[3] = h3;
            from += 4;
            to += 4;
        } while ((u32)from != (u32)end);
    } else {
        const u32 *from = src;
        u32 *to = dst;
        do {
            u32 w0 = from[0], w1 = from[1], w2 = from[2], w3 = from[3];
            to[0] = w0;
            to[1] = w1;
            to[2] = w2;
            to[3] = w3;
            from += 4;
            to += 4;
        } while ((u32)from != (u32)end);
    }
}

/* Copy loop expansion, frame and scheduling differ (123 positional words; 120 vs 125 words) */
void btlInitUnitsInit(void)
{
    enum { AREA_PACK_OFFSET = 0x138000 };
    frmSetupModelSlotWork_t slot;
    s32 bank = 18;
    s32 modelFlag = -0x8000;
    btlAreaPackWork_t *entry = (btlAreaPackWork_t *)((u8 *)btlGetWorkMem() + AREA_PACK_OFFSET);

    for (; bank < 21; bank++, entry++) {
        frmSetupModelSlot(&slot, entry->flags | modelFlag, -1, entry->valueC + 10, 0);
        frmAllocModelSlotData(frmFindModelSlotByStateCalc(entry->flags | 0x8000), 0x2000);
        btlCopyAreaModelData(slot.modelSlotData, entry->ptr, 0x2000);
        frmConvertModelClutSetD(bank, slot.modelSlotData);
        btlCopyAreaModelData(slot.modelSlotTex, entry->ptrB, 0x1200);
        frmConvertModelClutSetE(bank, slot.modelSlotTex);
    }
}
#else
INCLUDE_ASM(btlInitUnitsInit);
#endif

INCLUDE_ASM(btlSetupPloadModelSlotProc);
INCLUDE_ASM(btlSetupPloadModelSlot);
INCLUDE_ASM(frmLoadModel);
INCLUDE_ASM(frmLoadPersonaModel);

void btlFreeEncounterRes(void)
{
    u32 *picture = btlEncounterPictures;
    s32 id = 0x131;

    do {
        *picture = 0;
        drawFreePicture(id);
        picture++;
    } while (++id != 0x136);
    drawFreePicture(0x136);
    drawFreePicture(0x137);
    drawFreePicture(0x138);
    drawFreePicture(0x139);

    sndFreeBank(2, 1);
    sndFreeBank(3, 1);
    sndFreeBank(5, 1);
    sndFreeBank(7, 1);
    sndFreeBank(9, 1);
    sndFreeBank(0xB, 1);
    sndFreeBank(0xD, 1);
    sndFreeBank(0xF, 1);

    id = 0xF2;
    do {
        drawFreePicture(id);
    } while (++id != 0x113);
    drawFreePicture(0xF1);
    drawFreePicture(0x120);
    drawFreePicture(0x121);
    drawFreePicture(0x122);
    drawFreePicture(0x123);
    drawFreePicture(0x124);
    drawFreePicture(0x125);
    drawFreePicture(0x126);
    drawFreePicture(0x127);
    drawFreePicture(0x128);
    drawFreePicture(0x129);
    drawFreePicture(0x12A);
    drawFreePicture(0x12B);
    drawFreePicture(0x12C);
    drawFreePicture(0x12D);
    drawFreePicture(0x12E);
    drawFreePicture(0x12F);
    drawFreePicture(0x130);
    drawFreePicture(0x131);
    drawFreePicture(0x132);
    drawFreePicture(0x133);
    drawFreePicture(0x134);
    drawFreePicture(0x135);
    drawFreePicture(0x13A);
    drawFreePicture(0x13B);
    drawFreePicture(0x13C);
    drawFreePicture(0x13D);
    drawFreePicture(0x136);
    drawFreePicture(0x137);
    drawFreePicture(0x138);
    drawFreePicture(0x139);
    fldLocation.sysPartyCount = 0;
}
