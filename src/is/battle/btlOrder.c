#include "common.h"
#include "battle/btlAct.h"
#include "battle/btlActEffect.h"
#include "battle/btlAttack.h"
#include "battle/btlBgTable22.h"
#include "battle/btlBgm.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlFusionCond.h"
#include "battle/btlMain.h"
#include "battle/btlMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "camp/cmpSkill.h"
#include "camp/cmpTop.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "contact/comCmd.h"
#include "debug/dbgHit.h"
#include "debug/dbgModelMenu.h"
#include "effect/efcBufu.h"
#include "effect/efcEclipseMirror.h"
#include "effect/efcGry.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSummonGuards.h"
#include "event/eflwBranchFunc.h"
#include "event/evtModel.h"
#include "event/evtScript.h"
#include "facility/fclPersona.h"
#include "field/fldBg.h"
#include "field/fldMain.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "gte/gteMatrix.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "lib/sceWave/sceWave.h"
#include "menu/menuCommon.h"
#include "menu/menuItem.h"
#include "menu/menuPartyStatus.h"
#include "menu/menuWin.h"
#include "menu/mmpAnalyzeMember.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "shop/shopMain.h"
#include "sound/sndControl.h"
#include "system/sysMain.h"

#ifdef NON_MATCHING
static inline s32 btlFusionOrderFindGroup(btlFusionWork_t *fusion, s32 unitId)
{
    s32 groupBase = (s32)fusion;
    s32 group = 0;

    do {
        s32 count = *(s16 *)(groupBase + (s32)__builtin_offsetof(btlFusionWork_t, group) +
                (s32)__builtin_offsetof(btlFusionGroup_t, count));
        if (count > 0) {
            if (*(u8 *)(groupBase + (s32)__builtin_offsetof(btlFusionWork_t, group) +
                    (s32)__builtin_offsetof(btlFusionGroup_t, member)) == unitId) {
                return group;
            }
            {
                s32 groupOffset = group * sizeof(fusion->group[0]);
                btlFusionGroup_t *selected = (btlFusionGroup_t *)((s32)fusion + groupOffset +
                        (s32)__builtin_offsetof(btlFusionWork_t, group));
                u8 *member = &selected->member[1];
                s32 i = 0;
                while (++i != count) {
                    if (*member++ == unitId) {
                        return group;
                    }
                }
            }
        }
        groupBase += sizeof(fusion->group[0]);
    } while (++group != 2);
    return -1;
}

static inline void btlFusionOrderBuildGroups(btlFusionWork_t *fusion)
{
    frmUnitWork_t *work;
    s32 orderCount = 1;
    s32 count;

    memset((void *)((s32)fusion + __builtin_offsetof(btlFusionWork_t, order)), 0,
           sizeof(fusion->order));
    work = frmUnitWork;
    count = work->count;
    if (count > 0) {
        u32 orderAddress = (u32)btlCmdMenuWork.order;
        s32 prev = -1;
        s32 i = 0;
        s32 orderIndex = 0;
        s32 offset = 0;

        do {
            frmUnit_t *unit = (frmUnit_t *)((u8 *)work->unit + offset);
            if ((unit->unitsFlags & 0x1F) == 3) {
                u8 unitId = *(const u8 *)orderAddress;
                s32 group = btlFusionOrderFindGroup(fusion, (u8)unitId);
                s32 row;
                btlOrderGroup_t *order;
                s32 size;

                if (group < 0 || group != prev) {
                    orderIndex += i != 0;
                }
                row = (s32)fusion + (s32)(orderIndex * sizeof(fusion->order[0]));
                order = (btlOrderGroup_t *)(row + (s32)__builtin_offsetof(btlFusionWork_t, order));
                size = (u16)order->count;
                prev = group;
                order->unit[(s32)((u32)size << 16) >> 16] = unitId;
                ++i;
                offset += sizeof(frmUnit_t);
                count = work->count;
                order->count = size + 1;
            } else {
                ++i;
                offset += sizeof(frmUnit_t);
            }
            ++orderAddress;
        } while (i < count);
        orderCount = orderIndex + 1;
    }
    fusion->orderCount = orderCount;
}
#endif

static inline void btlOrderMenuInitMove(btlOrderMenuCurMove_t *move, s32 *state)
{
    s32 x = -(432 << 16);
    s32 y = 46 << 16;
    s32 step = 5 << 16;

    btlOrderMenuCurMove = move;
    memset(&state[6], 0, 2 * sizeof(*state));
    move->valueF = 0;
    move->valueD = step;
    /* Retail clears state[0] before overwriting the same word through xFixed. */
    move->xFixed = x;
    move->yFixed = y;
    move->valueE = y;
    move->valueC = 1;
}

static inline void btlSwapFormationGroups(btlFusionWork_t *fusion, s32 index, s32 previous)
{
    btlOrderGroup_t *current = &fusion->order[index];
    btlOrderGroup_t *other = &fusion->order[previous];
    btlOrderGroup_t saved;

    memcpy(saved.unit, current->unit, sizeof(saved.unit));
    saved.count = current->count;
    current->count = other->count;
    memcpy(current->unit, other->unit, sizeof(saved.unit));
    other->count = saved.count;
    memcpy(other->unit, saved.unit, sizeof(saved.unit));
}
static inline void btlRefreshFormationPositions(btlFusionWork_t *fusion)
{
    s32 order = 0;
    s32 row = 0;
    s32 count = fusion->orderCount;
    btlOrderGroup_t *group = fusion->order;

    if (count > 0) {
        do {
            if (group->count > 0) {
                const u8 *unit = fusion->order[row].unit;
                s32 pos = order;
                s32 member = 0;

                do {
                    frmUnitWork->unit[*unit].order = order + member;
                    pos++;
                    unit++;
                } while (++member < group->count);
                count = fusion->orderCount;
                order = pos;
            }
            group++;
        } while (++row < count);
    }
}

static inline s16 btlOrderListCoord(s32 coord, s32 offset)
{
    return coord + offset;
}

static inline u8 btlBoostPopupTint(u8 channel)
{
    s32 value = channel * 2;
    return value < 255 ? value : 255;
}

static inline void gteRotMatrixStoreRow(f32 *dst, f32 x, f32 y, f32 z)
{
    if (dst != NULL) {
        dst[0] = x;
        dst[1] = y;
        dst[2] = z;
    }
}

static inline s32 btlResultUpdateExpBar(btlResultRow_t *row)
{
    s32 level = row->level;
    if (level < 99) {
        const u32 *threshold = &btlLevelExpTable[level];
        s32 before = threshold[0];
        s32 after = threshold[1];
        s32 span = after - before;
        s32 left = row->expLeft;
        if (left > 0) {
            row->barWidth = 399 - ((left >> 8) * 399) / span;
            return 0;
        }
        return 1;
    }
    row->barWidth = 399;
    return 0;
}

static inline sprAnimFrame_t *sprGetAnimFrames(sprObj_t *obj)
{
    u8 index = obj->sprAnimEntryIndex;
    sprAnimEntry_t *anim = obj->sprAnimEntry;
    s32 offset = anim[index].frameOffset;

    return (sprAnimFrame_t *)((u8 *)anim + offset);
}
static inline s32 sprGetFrameSpeed(sprPool_t *pool, sprObj_t *sprite)
{
    return sprite->speed == 255 ? (sprite->baseSpeed != 0 ? sprite->baseSpeed : pool->speed) : sprite->speed;
}
static inline void sprSetFrameCounter(sprObj_t *obj, sprPool_t *pool, sprObj_t *sprite, s32 duration)
{
    s32 counter = 1;

    if (duration / sprGetFrameSpeed(pool, sprite) > 0)
        counter = (u8)(duration / sprGetFrameSpeed(pool, sprite));
    obj->counter = counter;
}

static inline void btlOrderMenuDrawListSprite(const btlOrderMenuListSprite_t *sprite, u32 layer, s32 x, f32 y)
{
    drawCmdCreateSprite(sprite->texture, layer, -1, sprite->u, sprite->v,
                        sprite->width, sprite->height, x, y);
}

static inline void btlDrawSkillListSprite(const btlResultStatSprite_t *sprite, u32 layer, u32 color, f32 x, f32 y)
{
    drawCmdCreateSprite(sprite->pic, layer, color, sprite->u, sprite->v, sprite->width, sprite->height, x, y);
}

static inline s32 btlResultStatWinCap(s32 value)
{
    return value < 99 ? value : 99;
}

#ifdef NON_MATCHING
static inline s16 btlResultExpWinSlideY(s32 y, s32 percent)
{
    if (y < 58)
        return 58 - percent * (58 - y) / 100;
    if (y > 58)
        return 58 + percent * (y - 58) / 100;
    return y;
}

static inline void btlResultExpWinDrawLayout(const btlResultExpSprite_t *layout, s32 pic, u32 layer,
                                             s16 x, s16 y, u16 percent)
{
    s16 height = layout->height * percent / 100;
    s16 posY = btlResultExpWinSlideY(y + layout->offsetY, percent);

    drawCmdCreateSpriteRotAt(pic, layer, -1, layout->u, layout->v, layout->width, layout->height,
                             x + layout->offsetX, posY, layout->width, height);
}

static inline void btlResultExpWinDrawDigit(u32 layer, u8 digit, s16 x, s16 y, s32 height)
{
    drawCmdCreateSpriteRotAt(45, layer, -1, digit * 8, 0.0f, 8.0f, 12.0f, x, y, 8.0f, height);
}

static inline void btlResultExpWinDrawDigits(u32 layer, const char *digits, s32 count, s16 x, s16 y,
                                             s32 height, s32 showZero, s32 started)
{
    s32 i;

    for (i = 0; i != count; i++, x += 8) {
        u8 digit = digits[-i];
        if (!started && !digit) {
            if (!showZero || i != count - 1)
                continue;
        }
        btlResultExpWinDrawDigit(layer, digit, x, y, height);
        started = 1;
    }
}

static inline void btlResultExpWinDrawMoney(u32 layer, s16 x, s16 y, u16 percent)
{
    s32 height;
    u32 money = btlResultWork->totalMoney;
    s16 posY = btlResultExpWinSlideY(y + 2, btlResultWork->percent);
    const char *digits = sysSplitDigits(money);

    height = percent * 12 / 100;
    if (money >= 1000000) {
        btlResultExpWinDrawDigits(layer, digits + 8, 3, x, posY, height, 0, 0);
        drawCmdCreateSpriteRotAt(45, layer, -1, 168.0f, 0.0f, 8.0f, 12.0f, (s16)(x + 23), posY, 8.0f, height);
        btlResultExpWinDrawDigits(layer, digits + 5, 3, x + 29, posY, height, 0, 1);
        drawCmdCreateSpriteRotAt(45, layer, -1, 168.0f, 0.0f, 8.0f, 12.0f, (s16)(x + 52), posY, 8.0f, height);
        btlResultExpWinDrawDigits(layer, digits + 2, 3, x + 58, posY, height, 0, 1);
    } else if (money >= 1000) {
        btlResultExpWinDrawDigits(layer, digits + 5, 3, x + 29, posY, height, 0, 0);
        drawCmdCreateSpriteRotAt(45, layer, -1, 168.0f, 0.0f, 8.0f, 12.0f, (s16)(x + 52), posY, 8.0f, height);
        btlResultExpWinDrawDigits(layer, digits + 2, 3, x + 58, posY, height, 0, 1);
    } else {
        btlResultExpWinDrawDigits(layer, digits + 2, 3, x + 58, posY, height, 1, 0);
    }
}

static inline void btlResultExpWinDrawItem(u32 layer, s16 x, s16 y, u16 percent)
{
    s32 flags = btlResultWork->flags;
    char *name;
    s32 icon;
    s32 len;
    s32 nameX;

    if (flags < 0x1000)
        name = datGetName(12, flags & 0xFFF);
    else if (flags < 0x2000)
        name = datGetName(8, flags & 0xFFF);
    else if (flags < 0x3000)
        name = datGetName(6, flags & 0xFFF);
    else if (flags < 0x4000)
        name = datGetName(10, flags & 0xFFF);
    else
        return;  /* Result items use one of the four name tables above. */

    icon = btlResultGetItemTypeIcon(btlResultWork->flags);
    for (len = 0; len < 10; len++) {
        if ((u8)name[len * 2] == 0xFF && (u8)name[len * 2 + 1] == 0xFF)
            break;
    }
    nameX = x - len * 14;
    fontDrawIconStr(name, nameX + 466, btlResultExpWinSlideY(y, btlResultWork->percent),
                    14, 14, layer, -1, -1, 10, 100, percent);
    if (icon != 0xFF) {
        btlResultDrawExpBar(icon, nameX + 446, btlResultExpWinSlideY(y, btlResultWork->percent),
                          layer, -1, 100, percent);
    }
}

static inline void btlResultExpWinDrawLevel(btlResultRow_t *row, s16 x, s16 y)
{
    const char *digits = sysSplitDigits(row->level);
    s32 i;
    s32 started = 0;
    s32 posX = x + 203;

    for (i = 1; i >= 0; i--) {
        u8 digit = digits[i];
        if (digit || started || i == 0) {
            drawCmdCreateSprite(129, 25, 0xFF25FF7E, digit * 13, 0.0f, 13.0f, 15.0f, posX, y);
            posX += 13;
            started = 1;
        }
    }
}
#endif

INCLUDE_ASM(btlFreeBnpEntrySet);
INCLUDE_ASM(btlFreeBnpEntryCalcB);
INCLUDE_ASM(btlFreeBnpEntryGet);
INCLUDE_ASM(btlFreeBnpEntry);
INCLUDE_ASM(btlFreeBnpEntryProc);
INCLUDE_ASM(fileBnpCopyEntry);
INCLUDE_ASM(frmFindModelIndex);
INCLUDE_ASM(itemGetPersonaStockMaxPreNopSet);

void itemGetPersonaStockMaxPreNop(void)
{
}

INCLUDE_ASM(comSpriteLoadEntryProc);

void itemGetPersonaStockMaxPreNopDraw(u32 layer, btlDrawPopupDigitsWork_t *work, u32 bank, s32 clutOffset)
{
    f32 quad[4][3];
    u32 red = btlBoostPopupTint(work->tintR);
    u32 green = btlBoostPopupTint(work->tintG);
    u32 blue = btlBoostPopupTint(work->tintB);
    s32 color = red | (green << 8) | (blue << 16) | 0xFF000000;

    quad[0][0] = (s16)work->x;
    quad[1][0] = (s16)work->xB;
    quad[2][0] = work->corner2X;
    quad[3][0] = work->corner3X;
    quad[0][1] = (s16)work->y;
    quad[1][1] = (s16)work->yB;
    quad[2][1] = work->corner2Y;
    quad[3][1] = work->corner3Y;
    quad[0][2] = 0.0f;
    quad[1][2] = 0.0f;
    quad[2][2] = 0.0f;
    quad[3][2] = 0.0f;
    if (drawTexBankTable[bank].format & 0xF0) {
        u8 u = work->redB;
        u8 v = work->green;
        drawCmd_t *cmd = drawCmdCreateSpriteScaled(-83, layer, color, &quad[0][0],
                                                    work->valueI - u, work->valueJ - v, u, v);
        cmd->clutOffset = clutOffset;
        cmd->flags = bank;
    } else {
        u8 u = work->redB;
        u8 v = work->green;
        drawCmd_t *cmd = drawCmdCreateSpriteScaled(-80, layer, color, &quad[0][0],
                                                    work->valueI - u, work->valueJ - v, u, v);
        cmd->clutOffset = clutOffset;
        cmd->flags = bank;
    }
}

INCLUDE_ASM(itemGetPersonaStockMaxPreNopDrawB);
INCLUDE_ASM(itemGetPersonaStockMaxDraw);
INCLUDE_ASM(itemGetPersonaStockMax);
INCLUDE_ASM(itemGetPersonaCarryMax);
INCLUDE_ASM(itemGetPersonaCarryMaxProc);
INCLUDE_ASM(itemGetPersonaCarryMaxProcB);
INCLUDE_ASM(itemGetPersonaCarryMaxProcC);
INCLUDE_ASM(btlStartAreaPackLoadProc);
INCLUDE_ASM(btlGetSkillPower);
INCLUDE_ASM(btlDrawUnitStatusIcons);
INCLUDE_ASM(emtUpdateMesWindowGetB);
INCLUDE_ASM(btlGetUnitVoiceId);
INCLUDE_ASM(sndRemapBankId);
INCLUDE_ASM(btlClearVoiceQueue);
INCLUDE_ASM(btlUpdateVoiceQueue);
INCLUDE_ASM(btlVoiceQueueAdd);
INCLUDE_ASM(btlPlayUnitSeRandProc);
INCLUDE_ASM(btlDrawSceneWait);
INCLUDE_ASM(btlVoiceQueueAddUpdate);
INCLUDE_ASM(sysModeBattleProc);

#ifdef NON_MATCHING
/* 12 of 10 words differ: nonmatch: float clear loop, 1 register-only, lui order of end pointer */
void btlClearSeqFlags(void)
{
    float *v0;

    v0 = (float *)btlSeqFlags;
    btlSeqFlags[0] = 0;
    while (++v0 != &btlDrawSprObjScaledValueD)
        *v0 = 0.0f;
}
#else
INCLUDE_ASM(btlClearSeqFlags);
#endif

INCLUDE_ASM(btlCheckSeqFlag);
INCLUDE_ASM(btlSetSeqFlag);
INCLUDE_ASM(frmConvertModelClutToBank);
INCLUDE_ASM(btlStoreBnpEntry);
INCLUDE_ASM(btlAddLoadSlot);
INCLUDE_ASM(btlDrawSprObjScaled);
INCLUDE_ASM(btlFreeLoadBufsProc);
INCLUDE_ASM(btlFreeLoadBufs);

s32 btlFreeLoadBufsRet0(void)
{
    return 0;
}

s32 btlDbgMenuRet0Id1(void)
{
    return 0;
}

void btlAllocWork(size_t size)
{
    btlDataMem = sysMemZalloc(0x40000);
    btlWorkMem = sysMemZalloc(size);
    btlScriptBuffer = sysMemZalloc(0x40000);
    btlSceneMem = sysMemZalloc(0x15000);
    btlLoadWork = sysMemZalloc(0x490);
    btlWork = sysMemZalloc(sizeof(*btlWork));
    btlMemWork = sysMemZalloc(sizeof(*btlMemWork));
    btlFusionCutInWork = sysMemZalloc(sizeof(*btlFusionCutInWork));
    if ((u16)(fldLocation.sysBattleArea - 0x57) < 0x26)
        btlItemMenuFlag = 1;
    else
        btlItemMenuFlag = 0;
    btlFusionCutInInit();
    if (mmpCondInitFlagB[0] != 0)
        return;

    evtWorkAllocMes();
    evtMesClearChars();
    memset(btlAllocWorkFlagD, 0, sizeof(btlAllocWorkFlagD));
    memset(btlAllocWorkBufG, 0, sizeof(btlAllocWorkBufG));
    memset(btlAllocWorkBufH, 0, 100);
    memset(btlAllocWorkFlagE, 0, sizeof(btlAllocWorkFlagE));
    memset(btlAllocWorkFlagF, 0, sizeof(btlAllocWorkFlagF));
    memset(btlAllocWorkBufI, 0, sizeof(btlAllocWorkBufI));
    memset(btlAllocWorkBufJ, 0, sizeof(btlAllocWorkBufJ));
    memset(btlAllocWorkBufK, 0, sizeof(btlAllocWorkBufK));
    memset(btlAllocWorkBufL, 0, sizeof(btlAllocWorkBufL));
}

INCLUDE_ASM(btlFreeWork);

void *btlGetWorkMem(void)
{
    return btlWorkMem;
}

void btlGetWorkMemNop(void)
{
}

INCLUDE_ASM(btlGetWorkMemNopGet);

s32 btlGetWorkMemRet0(void)
{
    return 0;
}

void btlGetScratchBufPreNop(s32 a1, s32 a2, s32 a3)
{
}

INCLUDE_ASM(btlGetScratchBufPreNopGet);

void SetDrawArea(void *p, void *rect)
{
}

void btlGetWorkMemNopB(void)
{
}

void SetDrawMove(void *p, void *rect, s32 x, s32 y)
{
}

void SetDrawStp(s32 a1, s32 a2)
{
}

void SetDrawTPage(void *a1, s32 a2, s32 a3, s32 a4)
{
}

void btlGetWorkMemNopC(void)
{
}

void btlGetWorkMemNopD(void)
{
}

void btlGetWorkMemNopE(void)
{
}

void btlGetWorkMemNopF(void)
{
}

void SetSprt(setDrawTPageWork_t *sprite)
{
}

#ifdef NON_MATCHING
/* 5 of 7 words differ: retail sets v0=32 (return) in the beqz delay slot and stores valueB then value; s32 result before the if gives li order differences (3 to 5 words). Try the return in the delay slot shape (beqzl) for sonnet */
s32 btlGetWorkMemNopFSet(btlGetWorkMemWork_t *a1)
{
    s32 result;

    result = 32;
    if (a1)
    {
        a1->valueB = 32;
        a1->value = 4;
    }
    return result;
}
#else
INCLUDE_ASM(btlGetWorkMemNopFSet);
#endif

void btlDrawEffectNodesSet(btlDrawEffectNodesWorkH_t *a1)
{
    if (a1) {
        a1->value = 7;
        a1->valueB = 36;
    }
}

INCLUDE_ASM(btlGetWorkMemNopFSetB);
INCLUDE_ASM(btlGetWorkMemNopFSetC);
INCLUDE_ASM(btlGetScratchBufSet);
INCLUDE_ASM(btlGetScratchBufSetB);
INCLUDE_ASM(btlGetScratchBufSetC);
INCLUDE_ASM(btlGetScratchBufSetD);

btlScratchBuf_t *btlGetScratchBuf(s32 offset)
{
    return &btlScratchBuf;
}

void btlGetScratchBufNop(void)
{
}

void sndFadePreNop(s32 a1, s32 a2)
{
}

void btlGetScratchBufNopB(s32 a)
{
}

void btlGetScratchBufNopC(s32 a1, void *a2)
{
}

void btlGetScratchBufNopD(s32 a, s32 b)
{
}

void SetDrawOffset(void *packet, s16 *offset)
{
}

s32 DsStatus(void)
{
    return 0;
}

s32 EnterCriticalSection(void)
{
    return 0;
}

void PadStartCom(void)
{
}

void ExitCriticalSection(void)
{
}

void *SetDefDispEnv(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5)
{
    return 0;
}

void *SetDefDrawEnv(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5)
{
    return 0;
}

s32 PCwrite(s32 fd, void *buf, s32 len)
{
    return 0;
}

void PCclose(s32 fd)
{
}

s32 PCinit(void)
{
    return 0;
}

s32 btlGetScratchBufRet0(void)
{
    return 0;
}

void SetTile(void *p)
{
}

void btlGetScratchBufNopE(void)
{
}

INCLUDE_ASM(btlGetScratchBufNopESet);

s32 sndFadePreRetProc(s32 a1, s32 a2)
{
  btlGetBgmStartChannelRun(a1, a2);
  return 0;
}

s32 sndFadePreRet0(void)
{
    return 0;
}

void sndFade(s32 a1, s32 a2, s32 a3)
{
}

void *PutDispEnv(void *env)
{
    return 0;
}

s32 PutDrawEnv(s32 a1)
{
    return 0;
}

void SetDispMask(s32 mask)
{
}

s32 ClearImage(RECT *rect, u8 r, u8 g, u8 b)
{
    return 0;
}

void sndFadeNop(void)
{
}

s32 sndFadeRet0(void)
{
    return 0;
}

void btlUpdatePadKeyStatePreNop(void)
{
}

s32 btlUpdatePadKeyStatePreRet0(void)
{
    return 0;
}

void sndFadeNopB(void)
{
}

#ifdef NON_MATCHING
/* 14 aligned diffs: direction byte OR scheduling, redundant extension and final result register */
s32 btlUpdatePadKeyState(void)
{
    s32 rep;
    s32 trig;
    s32 result;
    u8 dirs;

    rep = 0;
    if (sysPadCheckTriggerBits(0x10))
        rep = 6;
    trig = 0;
    if (sysPadCheckTrigger(0x10))
        trig = -128;
    btlPadKeyState[2] = rep | trig | (sysPadCheckHeld(0x10) != 0);
    rep = 0;
    if (sysPadCheckTriggerBits(0x40))
        rep = 6;
    trig = 0;
    if (sysPadCheckTrigger(0x40))
        trig = -128;
    btlPadKeyState[3] = rep | trig | (sysPadCheckHeld(0x40) != 0);
    rep = 0;
    if (sysPadCheckTriggerBits(0x80))
        rep = 6;
    trig = 0;
    if (sysPadCheckTrigger(0x80))
        trig = -128;
    btlPadKeyState[4] = rep | trig | (sysPadCheckHeld(0x80) != 0);
    rep = 0;
    if (sysPadCheckTriggerBits(0x20))
        rep = 6;
    trig = 0;
    if (sysPadCheckTrigger(0x20))
        trig = -128;
    btlPadKeyState[5] = rep | trig | (sysPadCheckHeld(0x20) != 0);
    rep = 0;
    if (sysPadCheckTriggerBits(0x2000))
        rep = 6;
    trig = 0;
    if (sysPadCheckTrigger(0x2000))
        trig = -128;
    btlPadKeyState[6] = rep | trig | (sysPadCheckHeld(0x2000) != 0);
    rep = 0;
    if (sysPadCheckTriggerBits(0x4000))
        rep = 6;
    trig = 0;
    if (sysPadCheckTrigger(0x4000))
        trig = -128;
    btlPadKeyState[7] = rep | trig | (sysPadCheckHeld(0x4000) != 0);
    rep = 0;
    if (sysPadCheckTriggerBits(0x100))
        rep = 6;
    trig = 0;
    if (sysPadCheckTrigger(0x100))
        trig = -128;
    btlPadKeyState[10] = rep | trig | (sysPadCheckHeld(0x100) != 0);
    rep = 0;
    if (sysPadCheckTriggerBits(0x200))
        rep = 6;
    trig = 0;
    if (sysPadCheckTrigger(0x200))
        trig = -128;
    btlPadKeyState[12] = rep | trig | (sysPadCheckHeld(0x200) != 0);
    rep = 0;
    if (sysPadCheckTriggerBits(0x8))
        rep = 6;
    trig = 0;
    if (sysPadCheckTrigger(0x8))
        trig = -128;
    btlPadKeyState[14] = rep | trig | (sysPadCheckHeld(0x8) != 0);
    rep = 0;
    if (sysPadCheckTriggerBits(0x1))
        rep = 6;
    trig = 0;
    if (sysPadCheckTrigger(0x1))
        trig = -128;
    result = sysPadCheckHeld(0x1) != 0;
    result |= rep | trig;
    dirs = btlPadKeyState[2] | btlPadKeyState[3] | btlPadKeyState[4] | btlPadKeyState[5];
    btlPadKeyState[0] = dirs | btlPadKeyState[6] | btlPadKeyState[7] | btlPadKeyState[10]
        | btlPadKeyState[12] | btlPadKeyState[14] | result | btlPadKeyState[8] | btlPadKeyState[9]
        | btlPadKeyState[11] | btlPadKeyState[13] | btlPadKeyState[16] | btlPadKeyState[1];
    btlPadKeyState[1] = dirs;
    btlPadKeyState[15] = result;
    return result;
}
#else
INCLUDE_ASM(btlUpdatePadKeyState);
#endif

s32 btlUpdatePadKeyStateRet0(void)
{
    return 0;
}

s32 sndStopPreRet0(void)
{
    return 0;
}

s32 btlUpdatePadKeyStateRet0B(void)
{
    return 0;
}

void btlUpdatePadKeyStateNop(void)
{
}

s32 btlUpdatePadKeyStateRet0C(void)
{
    return 0;
}

s32 ClearOTagR(s32 a1, s32 a2)
{
    return 0;
}

void DrawOTag(s32 a1)
{
}

void sndStopPreNop(void)
{
}

s32 btlUpdatePadKeyStateRet0D(void)
{
    return 0;
}

s32 btlUpdatePadKeyStateRet0E(void)
{
    return 0;
}

s32 btlUpdatePadKeyStateRet0F(void)
{
    return 0;
}

s32 VSync(s32 a1)
{
    return 0;
}

void sndStop(void)
{
}

s32 sndWait(void)
{
    return 0;
}

s32 sndWaitRet0(void)
{
    return 0;
}

void sndWaitNop(s32 a1)
{
}

void sndFadeOutPreNop(void)
{
}

void sndWaitNopB(void)
{
}

void sndFadeOut(void)
{
}

void sndFadeOutNop(void)
{
}

void btlWaitOneFramePreNop(void)
{
}

void sndFadeOutNopB(void)
{
}

void sndFadeOutNopC(s32 a1, s32 a2)
{
}

s32 PCcreat(char *name, s32 perms)
{
    return 0;
}

void sndFadeOutNopD(void *a1, s32 a2)
{
}

void sndFadeOutNopE(void)
{
}

void sndFadeOutNopF(void)
{
}

void DrawSync(u16 *rect, s32 a2, s32 a3, s32 a4, s32 a5)
{
}

#ifdef NON_MATCHING
/* 3 of 4 words differ: nonmatch: three adjacent stores (offsets 8, 0, 4) come out in a different order; tried source orders (8,0,4), (4,0,8), (0,8,4). Likely needs sw reorder idiom or a struct */
void sndFadeOutNopFSet(VECTOR *a1, s32 a2, s32 a3, s32 a4)
{
    a1->vz = a4;
    a1->vx = a2;
    a1->vy = a3;
}
#else
INCLUDE_ASM(sndFadeOutNopFSet);
#endif

INCLUDE_ASM(setVector);

s32 sndFadeOutRet0(void)
{
    return 0;
}

s32 btlWaitOneFramePreRet0(s32 a1)
{
    return 0;
}

void SsSetMarkCallback(void)
{
}

s32 sndFadeOutRet0B(void)
{
    return 0;
}

s32 sndFadeOutRet0C(void)
{
    return 0;
}

s32 sndFadeOutRet0D(void)
{
    return 0;
}

s32 sndFadeOutRet0E(void)
{
    return 0;
}

void sndFadeOutNopG(void)
{
}

void sndFadeOutNopH(void)
{
}

void sndFadeOutNopI(void)
{
}

void sndFadeOutNopJ(void)
{
}

void sndFadeOutNopK(void)
{
}

void sndFadeOutNopL(void)
{
}

s32 sndFadeOutRet0F(void)
{
    return 0;
}

void sndFadeOutNopM(void)
{
}

s32 sndFadeOutRet0G(void)
{
    return 0;
}

void sndFadeOutNopN(void)
{
}

s32 sndFadeOutRet0H(void)
{
    return 0;
}

s32 sndFadeOutRet0I(void)
{
    return 0;
}

s32 sndFadeOutRet0J(void)
{
    return 0;
}

s32 sndFadeOutRet0K(void)
{
    return 0;
}

s32 sndFadeOutRet0L(void)
{
    return 0;
}

s32 sndFadeOutRet0M(void)
{
    return 0;
}

void sndFadeOutNopO(void)
{
}

s32 sndFadeOutRet0N(void)
{
    return 0;
}

void sndFadeOutNopP(void)
{
}

void sndFadeOutNopQ(void)
{
}

s32 sndFadeOutRet0O(void)
{
    return 0;
}

s32 sndFadeOutRet0P(void)
{
    return 0;
}

s32 btlWaitOneFrame(s32 a1)
{
    sysWaitFrame(0);
    return 0;
}

INCLUDE_ASM(btlWaitOneFrameSet);
INCLUDE_ASM(btlWaitOneFrameSetB);
INCLUDE_ASM(btlWaitOneFrameSetC);
INCLUDE_ASM(btlWaitOneFrameSetD);
INCLUDE_ASM(btlWaitOneFrameSetE);
INCLUDE_ASM(btlWaitOneFrameSetF);
INCLUDE_ASM(btlWaitOneFrameSetG);
INCLUDE_ASM(btlWaitOneFrameProc);
INCLUDE_ASM(btlDbgMenuRetIdInit);
INCLUDE_ASM(btlDbgMenuRetIdInitB);
INCLUDE_ASM(btlDbgMenuRetIdProc);
INCLUDE_ASM(btlDbgMenuRetIdProcB);
INCLUDE_ASM(btlDbgMenuRetIdProcC);

s32 btlDbgMenuRet0Id5(void)
{
    return 0;
}

INCLUDE_ASM(btlDbgMenuRetIdProcD);
INCLUDE_ASM(gteRotMatrixXf);
INCLUDE_ASM(gteRotMatrixYf);
INCLUDE_ASM(gteRotMatrixZf);

#ifdef NON_MATCHING
/* float matrix-product scheduling/register allocation and literal relocation (65 words differ; 63 non-data) */
void gteRotMatrixZfProc(f32 *dst, f32 *src, gteRotMatrixZfWork_t *angles)
{
    f32 rot[9];
    f32 x0, y0, z0, x1, y1, z1, x2, y2, z2;
    f32 ox0, oy0, oz0, ox1, oy1, oz1, ox2, oy2, oz2;

    if (dst == NULL || src == NULL || angles == NULL) {
        return;
    }

    rot[0] = 1.0f;
    rot[1] = 0.0f;
    rot[2] = 0.0f;
    rot[3] = 0.0f;
    rot[4] = 1.0f;
    rot[5] = 0.0f;
    rot[6] = 0.0f;
    rot[7] = 0.0f;
    rot[8] = 1.0f;
    gteRotMatrixXf(rot, rot, angles->value);
    gteRotMatrixYf(rot, rot, angles->angle);
    gteRotMatrixZf(rot, rot, angles->angleB);

    x0 = src[0];
    y0 = src[1];
    z0 = src[2];
    x1 = src[3];
    y1 = src[4];
    z1 = src[5];
    x2 = src[6];
    y2 = src[7];
    z2 = src[8];

    ox0 = x0 * rot[0] + y0 * rot[3] + z0 * rot[6];
    oy0 = x0 * rot[1] + y0 * rot[4] + z0 * rot[7];
    oz0 = x0 * rot[2] + y0 * rot[5] + z0 * rot[8];
    ox1 = rot[0] * x1 + rot[3] * y1 + rot[6] * z1;
    oy1 = rot[1] * x1 + rot[4] * y1 + rot[7] * z1;
    oz1 = rot[2] * x1 + rot[5] * y1 + rot[8] * z1;
    ox2 = rot[0] * x2 + rot[3] * y2 + rot[6] * z2;
    oy2 = rot[1] * x2 + rot[4] * y2 + rot[7] * z2;
    oz2 = rot[2] * x2 + rot[5] * y2 + rot[8] * z2;

    gteRotMatrixStoreRow(dst, ox0, oy0, oz0);
    gteRotMatrixStoreRow(dst + 3, ox1, oy1, oz1);
    gteRotMatrixStoreRow(dst + 6, ox2, oy2, oz2);
}
#else
INCLUDE_ASM(gteRotMatrixZfProc);
#endif

INCLUDE_ASM(btlCmdMenuResetTarget);
INCLUDE_ASM(btlCmdMenuAttackTargetMove);
INCLUDE_ASM(btlCmdMenuAttackTargetDecide);
INCLUDE_ASM(btlCmdMenuAttackTargetFirst);

void btlCmdMenuMemberDecide(void)
{
  frmUnitWork->unit[(u8)btlCmdMenuWork.order[btlCmdMenuWork.orderPos]].cmd = 3;
  btlSetCmdDecided();
}

s32 btlCheckSkillBlocked(datSkill skillId)
{
    s32 v1 = (s16)skillId;
    if ((fldLocation.encGroupUnits[1] || btlCheckNoEscapeArea() == 1) && v1 == 78)
        return 16;
    if (btlValueWork[v1].flags & 0x10)
        return -1;
    return 16;
}

INCLUDE_ASM(btlCheckSkillUsable);
INCLUDE_ASM(btlRestoreSkillCursor);
INCLUDE_ASM(btlSaveSkillCursor);

void btlSetMenuSkill(u32 *a1, s16 a2)
{
    btlMenuSkillBuf = a1;
    btlMenuSkillId = a2;
}

INCLUDE_ASM(btlCmdMenuSkillTargetMove);
INCLUDE_ASM(btlCmdMenuSkillTargetDecide);
INCLUDE_ASM(btlSelectSkillTarget);
INCLUDE_ASM(btlCheckSkillSpMsg);
INCLUDE_ASM(btlCheckSkillSlot);
INCLUDE_ASM(btlUpdateSkillCursor);

s32 btlRestoreUnitOrder(void)
{
    s8 *orderPrev;
    s32 i;

    if (btlOrderMenuCursor[2] - 1 > 0) {
        orderPrev = btlCmdMenuWork.orderPrev;
        i = 0;
        do {
            frmUnitWork->unit[(u8)*orderPrev].order = i;
            i++;
            orderPrev++;
        } while (i < btlOrderMenuCursor[2] - 1);
    }
    return btlUpdatePartyOrder();
}

INCLUDE_ASM(btlApplyUnitOrder);
INCLUDE_ASM(btlOrderMenuSaveOrder);

s32 btlOrderMenuGetCursor(s32 index)
{
    return btlOrderMenuCursor[index];
}

void btlOrderMenuSetCursor(s32 cursor)
{
    btlOrderMenuCursor[0] = cursor;
}

INCLUDE_ASM(btlOrderMenuCancelSwap);
INCLUDE_ASM(btlOrderMenuInit);

void btlOrderMenuStoreCursor(void)
{
    btlStoreCursorSlot(2, btlOrderMenuCursor[0]);
}

s32 btlOrderMenuCheckEnd(void)
{
    if (btlOrderMenuSwapSel != -1 || btlOrderMenuCursor[2] - 1 != btlOrderMenuCursor[0])
        return 0;
    btlMenuSetEnd();
    return 1;
}

s32 btlOrderMenuGetSwapSel(void)
{
    return btlOrderMenuSwapSel;
}

INCLUDE_ASM(btlOrderMenuCheckChanged);
INCLUDE_ASM(btlOrderMenuUpdate);

s32 btlOrderMenuApply(void)
{
    s8 *orderPrev;
    s32 i;

    if (btlOrderMenuCursor[2] - 1 > 0) {
        orderPrev = btlCmdMenuWork.orderPrev;
        i = 0;
        do {
            frmUnitWork->unit[(u8)*orderPrev].order = i;
            i++;
            orderPrev++;
        } while (i < btlOrderMenuCursor[2] - 1);
    }
    return btlUpdatePartyOrder();
}

INCLUDE_ASM(btlFormationMenuUpdate);
INCLUDE_ASM(btlResultExpWinOpen);
INCLUDE_ASM(btlResultExpWinClose);

#ifdef NON_MATCHING
/* 102 positional words differ: loop counters strength-reduced to Y/count values and later unit/row loops scheduled differently */
void btlResultInit(s32 arg)
{
    u32 *archive;
    u32 archiveSize;
    btlResultWork_t *work;
    s32 i, y;
    s32 totalY;
    s32 line;
    frmUnitWork_t *unitWork;
    frmUnit_t *unit;
    btlSlide_t *slide;
    s32 delay;

    i = 0;
    work = (btlResultWork_t *)sysMemZalloc(sizeof(btlResultWork_t));
    btlCmdMenuPersonaWork->valueF = 0xC0;
    btlResultWork = work;
    fileLoadByIdWait(0x3F4, &archive, &archiveSize, 0, 0x7260);
    do {
        work = btlResultWork;
        work->pictureSlots[i] = drawFindFreePictureSlot();
        drawLoadPictureFile(archive, btlResultWork->pictureSlots[i], i);
    } while (++i != 8);
    fileFreeBuf(archive);

    work = btlResultWork;
    line = 0;
    totalY = 33;
    do {
        s32 fixedY = (u32)totalY << 16;
        work->totalSlides[line].x = 0;
        work->totalSlides[line].y = fixedY;
        work->totalSlides[line].dstX = 0;
        work->totalSlides[line].state = 0;
        work->totalSlides[line].delay = 0;
        work->totalSlides[line].dstY = fixedY;
        totalY += 17;
    } while (++line != 3);

    work->rowCount = 0;
    work->percent = 0;
    unitWork = frmUnitWork;
    unit = unitWork->unit;
    if (unitWork->count > 0) {
        btlResultWork_t *results = btlResultWork;
        i = 0;
        do {
        scanUnit:
            if ((unit->unitsFlags & 31) == 3) {
                s32 rowIndex = results->rowCount;
                results->memberBattleIndex[rowIndex] = i++;
                results->rowCount = rowIndex + 1;
                results->members[rowIndex] = &btlPartyRec[(s8)unit->index];
                ++unit;
                if (i < unitWork->count) {
                    goto scanUnit;
                }
                break;
            }
            ++unit;
        } while (++i < unitWork->count);
    }

    work = btlResultWork;
    y = 92;
    delay = 0;
    for (i = 0; i < work->rowCount; ++i) {
        s32 fixedY = y << 16;
        slide = &work->rowSlides[i];
        slide->delay = delay;
        btlResultWork->rowSlides[i].x = 480 << 16;
        slide->dstY = fixedY;
        slide->y = fixedY;
        slide->dstX = 39 << 16;
        slide->state = 1;
        y += 36;
        delay += 3;
    }

    work = btlResultWork;
    {
        btlResultRow_t *row = work->row;
        s32 spacing = 0;
        line = 0;
        do {
            row->count = spacing;
            ++row;
            spacing += 24;
        } while (++line != 5);
    }
    work->drawCmd = 1;
}
#else
INCLUDE_ASM(btlResultInit);
#endif

s32 menuStartBarMoveInIfMovedThunk(void)
{
    return menuStartBarMoveInIfMoved();
}

INCLUDE_ASM(btlResultFree);
INCLUDE_ASM(btlResultExpWinUpdateWait);
INCLUDE_ASM(btlResultExpWinUpdateClose);
INCLUDE_ASM(btlResultCalcExpBar);

#ifdef NON_MATCHING
/* loop scheduling, saved registers and constant materialization (97 words differ) */
void btlResultSetupExpBars(void)
{
    btlResultWork_t *work = btlResultWork;
    s32 i = 0;

    if (__builtin_expect(work->rowCount > 0, 0)) {
        s32 width = 399;
        do {
            btlPartyRec_t *member = work->members[i];
            btlResultRow_t *row = &work->row[i];
            sysGameRec_t *record = fldLocation.btlMemberRecTable;
            s32 slot = btlFindMemberSlot(member->id);
            s32 sum, gain, step, level;

            row->level = (s8)member->range;
            record += slot;
            work = btlResultWork;
            row->expLeft = record->expNext << 8;
            row->shown = record->exp << 8;
            if (frmUnitWork->unit[(u8)work->memberBattleIndex[i]].unitsFlags & 0x20) {
                row->state = -1;
            } else {
                row->state = 0;
            }
            sum = record->exp + work->totalExp;
            row->scale = 0;
            row->next = sum < 99999999 ? sum : 99999999;
            gain = (u32)work->totalExp << 8;
            step = 256;
            if (gain >= 60 * 256) {
                step = gain / 60;
            }
            level = row->level;
            row->step = step;
            if (level < 99) {
                const u32 *table = btlLevelExpTable + level;
                s32 span = table[1] - table[0];
                s32 left = row->expLeft;
                if (left > 0) {
                    s32 filled = (s32)((u32)(left >> 8) * width) / span;
                    row->barWidth = (u32)width - filled;
                    continue;
                }
            }
            row->barWidth = width;
        } while (++i < work->rowCount);
    }
}
#else
INCLUDE_ASM(btlResultSetupExpBars);
#endif

#ifdef NON_MATCHING
/* Loop rotation and branch layout differ (119 positional words) */
s32 btlResultCountExp(void)
{
    s32 active = 0;
    s32 played = 0;
    s32 i = 0;
    btlResultWork_t *work = btlResultWork;

    if (work->rowCount <= 0)
        return 0;
    do {
        btlResultRow_t *row = &work->row[i];
        s32 shown, next;

        if (row->state == -1)
            continue;
        active = 1;
        if (row->state != 0)
            continue;

        shown = row->shown;
        next = row->next;
        if ((shown >> 8) < next) {
            s32 left;
            next <<= 8;
            if (shown + row->step > next)
                row->step = next - shown;
            left = row->expLeft;
            shown += row->step;
            row->shown = shown;
            left -= row->step;
            row->expLeft = left;
            if (left < 0) {
                row->shown = left + shown;
                row->expLeft = 0;
            }
        }
        if (!sysPadCheckTrigger(0x2000) && !played) {
            sndPlaySe(2, 14);
            played = 1;
        }
        if (btlResultUpdateExpBar(row)) {
            row->value = 120;
            row->timer = 0;
            row->barWidth = 399;
            row->color = 0xFFFFFF;
            row->state = 1;
            continue;
        }
        if (__builtin_expect(row->level >= 99, 0)) {
            row->state = -1;
            row->expLeft = 0;
            continue;
        }
        if ((row->shown >> 8) < row->next)
            continue;
        {
            s32 target = row->next << 8;
            row->shown = target;
            row->expLeft = (btlLevelExpTable[row->level + 1] << 8) - target;
            row->state = -1;
        }
    } while (work = btlResultWork, ++i < work->rowCount);
    return active;
}
#else
INCLUDE_ASM(btlResultCountExp);
#endif

INCLUDE_ASM(btlResultUpdateLevelUp);
INCLUDE_ASM(btlResultExpWinUpdateCount);
INCLUDE_ASM(btlResultExpWinUpdateOpen);

#ifdef NON_MATCHING
/* Expanded draw-loop block layout, register scheduling, and literal relocations (1761 words differ; 1756 vs 1782 words). */
void btlResultExpWinDraw(menuWin_t *win)
{
    btlResultWork_t *work = btlResultWork;
    s32 i;
    u32 layer;
    s32 timer;

    if (!work->drawCmd)
        return;

    work->resultExpWinCount++;
    if (sysGetFrameInterval())
        btlResultWork->resultExpWinCount++;
    work = btlResultWork;
    timer = work->expWinTimer + 3;
    work->expWinTimer = timer;
    if (timer > 24)
        work->expWinTimer = 24;

    menuDrawRect(27, 0, 0, 480, 272, 0x80000000, 0x80000000, 0x80000000, 0x80000000);

    /* Total experience, money, and the item reward occupy three animated strips. */
    for (i = 0, layer = 27; i != 3; i++, layer -= 3) {
        s16 x = btlResultWork->totalSlides[i].x >> 16;
        s16 y = btlResultWork->totalSlides[i].y >> 16;
        u16 percent = btlResultWork->percent;
        u16 currentPercent;
        s16 lineY;

        menuDrawRect(layer, x, btlResultExpWinSlideY(y, percent), 351, percent * 16 / 100,
                     0xCC000000, 0xCC000000, 0xCC000000, 0xCC000000);
        currentPercent = btlResultWork->percent;
        menuDrawRect(layer, x + 351, btlResultExpWinSlideY(y, currentPercent), 129, currentPercent * 16 / 100,
                     0xCC000000, 0xCC000000, 0xCC1010D8, 0xCC1010D8);
        btlResultExpWinDrawLayout(&btlResultExpWinDrawValueB[0], btlResultWork->resultExpWinValue,
                                  layer, x, y, btlResultWork->percent);
        btlResultExpWinDrawLayout(&btlResultExpWinDrawValueB[i + 1], btlResultWork->resultExpWinValue,
                                  layer, x, y, btlResultWork->percent);
        if (i == 1) {
            btlResultExpWinDrawLayout(&btlResultExpWinDrawValueB[4], 49, layer, x, y, btlResultWork->percent);
        }
        lineY = btlResultExpWinSlideY(y - 1, btlResultWork->percent);
        menuDrawLine(layer, x, lineY, x + 480, lineY, 0xCC1010D8, 0xCC1010D8);
        lineY = btlResultExpWinSlideY(y + 16, btlResultWork->percent);
        menuDrawLine(layer, x, lineY, x + 480, lineY, 0xCC1010D8, 0xCC1010D8);

        if (i == 0) {
            s16 numY = btlResultExpWinSlideY(y + 2, btlResultWork->percent);
            const char *digits = sysSplitDigits(btlResultWork->totalExp);
            btlResultExpWinDrawDigits(layer, digits + 8, 9, x + 394, numY, percent * 12 / 100, 1, 0);
        } else if (i == 1) {
            btlResultExpWinDrawMoney(layer, x + 384, y, percent);
        } else if (i == 2) {
            btlResultExpWinDrawItem(layer, x, y, percent);
        }
    }

    /* Draw each party member's result over the totals. */
    work = btlResultWork;
    for (i = 0; i < work->rowCount; i++, work = btlResultWork) {
        s16 x = work->rowSlides[i].x >> 16;
        s16 y = work->rowSlides[i].y >> 16;
        s32 portrait[7] = { 22, 25, 23, 24, 27, 26, 28 };
        btlResultRow_t *row = &work->row[i];
        btlPartyRec_t *member = work->members[i];
        const btlResultExpSprite_t *layout;
        s32 icon;
        const char *digits;

        row->count++;
        if (sysGetFrameInterval())
            row->count++;
        if (row->count >= 120)
            row->count = 0;

        menuDrawLineDstAlphaDraw(26, x, y, 89, 17, 0xFF3C38D7, 0xFF3C38D7, 0xFF3C38D7, 0xFF3C38D7);
        menuDrawFrameDstAlpha(25, x, y, 168, 17, 0xFF1E1AB9);
        menuDrawLineDstAlpha(25, x + 89, y, x + 89, y + 17, 0xFF1E1AB9, 0xFF1E1AB9);
        menuDrawFrameDstAlpha(25, x, y + 17, 400, 4, 0xFF1E1AB9);
        menuDrawLineDstAlphaDraw(26, x, y + 18, 401, 2, 0xFF303030, 0xFF303030, 0xFF303030, 0xFF303030);
        menuDrawLineDstAlphaDraw(26, x, y + 20, 401, 1, 0xFF212121, 0xFF212121, 0xFF212121, 0xFF212121);
        menuDrawLineDstAlphaDraw(26, x + 169, y, 232, 18, 0x4D3C38D7, 0x4D3C38D7, 0x4D3C38D7, 0x4D3C38D7);

        layout = &btlResultExpWinPosTable[0];
        drawCmdCreateSpriteDstAlpha(btlResultWork->resultExpWinValue, 24, -1,
                                   layout->u, layout->v, layout->width, layout->height,
                                   x + layout->offsetX, y + layout->offsetY);
        layout = &btlResultExpWinPosTable[1];
        drawCmdCreateSpriteDstAlpha(btlResultWork->resultExpWinValue, 24, -1,
                                   layout->u, layout->v, layout->width, layout->height,
                                   x + layout->offsetX, y + layout->offsetY);
        fontDrawStr(btlGetUnitName(member->id), x + 6, y + 1, 14, 14, 24, 0xFF080A75, -1, 10);
        icon = (u8)member->id;
        if (icon == 2 && menuGetBattlePartyStatusSetValueGet())
            icon = 7;
        drawCmdCreateSprite(58 + portrait[icon - 1], 24, -1, 0.0f, 0.0f, 78.0f, 16.0f, x + 90, y + 1);
        menuDrawRect(27, x + 90, y + 1, 78, 16, 0xFF03012E, 0xFF03012E, 0xFF03012E, 0xFF03012E);

        digits = sysSplitDigits(row->expLeft >> 8);
        btlResultExpWinDrawDigits(26, digits + 8, 9, x + 327, y + 3, 12, 1, 0);
        menuDrawRect(26, x + 1, y + 18, row->barWidth, 3, 0xFF008ECC, 0xFF9DE7FF, 0xFF008ECC, 0xFF9DE7FF);
        if (row->state <= 0) {
            s32 startX = row->barWidth - 7;
            s32 alpha;
            f32 spriteX = x + (startX > -4 ? startX : -4);
            f32 spriteY = y + 13;

            drawCmdCreateSprite(8, 25, -1, 0.0f, 0.0f, 14.0f, 14.0f, spriteX, spriteY);
            if (row->count < 40)
                alpha = row->count * 255 / 40;
            else if (row->count < 80)
                alpha = 255;
            else
                alpha = (120 - row->count) * 255 / 40;
            drawCmdCreateSprite(8, 24, -1, 0.0f, 0.0f, 14.0f, 14.0f, spriteX, spriteY);
            btlFreeBnpEntrySet(drawCmdCreateSprite(8, 24, ((u32)(u8)alpha << 24) | 0xFFFFFF,
                                                  0.0f, 0.0f, 14.0f, 14.0f, spriteX, spriteY), 0);
        }
        if (row->scale) {
            drawCmdCreateSpriteRotAt(btlResultWork->pics, 22, -1, 0.0f, 0.0f, 409.0f, 13.0f,
                                     x + (409 - row->scale) / 2 - 4, y + 13, row->scale, 13.0f);
        }
        if (row->alpha) {
            drawCmdCreateSpriteDstAlpha(104, 17, row->color, 0.0f, 40.0f, 56.0f, 16.0f,
                                       x + row->value - 4, y - 14);
            if (row->value == 0) {
                u32 tick = btlResultWork->resultExpWinCount;
                drawCmdCreateSpriteDstAlpha(104, 17, 0x4CFFFFFF, 0.0f, 40.0f, 56.0f, 16.0f, x - 4,
                                           (s32)(y - 14 + btlResultExpWinWaveTable[(tick % 40) / 10]));
            }
            btlResultExpWinDrawLevel(row, x, y);
        } else {
            btlResultExpWinDrawLevel(row, x, y);
        }
    }

    menuDrawHelpBarPlain(btlResultExpWinHelpLabel, 0, 0, lit_SSym_08c2251c);
    drawButtonPrompt(20, 431, 6, 24);
}
#else
INCLUDE_ASM(btlResultExpWinDraw);
#endif

void btlResultStatWinOpen(void)
{
    menuWinOpen(0, btlResultStatWinInit, btlResultStatWinUpdateOpen, btlResultStatWinDraw);
}

INCLUDE_ASM(btlResultFinish);
INCLUDE_ASM(btlResultStatWinInit);
INCLUDE_ASM(btlResultStatWinStartClose);
INCLUDE_ASM(btlResultStatWinUpdateOpen);
INCLUDE_ASM(btlResultStatWinUpdateIdle);
INCLUDE_ASM(btlResultDrawValue);
INCLUDE_ASM(btlResultSetStatRow);
INCLUDE_ASM(btlResultDrawStatBar);

#ifdef NON_MATCHING
/* Control-flow scheduling, register allocation and literal pools (1522 words differ) */
drawCmd_t *btlResultStatWinDraw(void)
{
    btlResultStatLayout_t layout = btlResultStatWinLayout;
    u16 label[256];
    btlPartyRec_t *member;
    s16 x, y;
    s32 i;
    u32 phase, alpha;
    s16 titlePosY, titlePosX;
    f32 titleY, titleX;
    const s32 panelColor = 0xE63C38D7;
    const s32 darkColor = 0xE6000000;
    const s32 frameColor = 0xFF1E1AB9;
    const s32 gainColor = 0xFF27E072;

    btlResultWork->resultExpWinCount++;
    if (sysGetFrameInterval())
        btlResultWork->resultExpWinCount++;
    menuDrawHelpBarPlain(NULL, 0, 0, NULL);
    member = &btlPartyRec[btlResultWork->statRows[0].partyRecIndex];
    menuDrawRect(27, 0, 0, 480, 272, 0xC0000000, 0xC0000000, 0xC0000000, 0x7F000000);

    titlePosX = btlResultWork->resultStatWinValueP;
    titlePosY = btlResultWork->resultStatWinValueQ;
    phase = (u32)btlResultWork->resultExpWinCount % 120;
    if (phase < 60)
        alpha = phase * 255 / 60;
    else
        alpha = 255 - (phase * 255 - 60 * 255) / 60;
    titleY = titlePosY;
    titleX = titlePosX;
    drawCmdCreateSprite(btlResultWork->resultStatWinValueC, 22, -1, 0.0f, 0.0f, 143.0f, 26.0f, titleX, titleY);
    drawCmdCreateSpriteDstAlpha(btlResultWork->resultStatWinValueC, 22, (alpha << 24) | 0xFFFFFF,
                                0.0f, 0.0f, 143.0f, 26.0f, titleX, titleY);

    x = btlResultWork->resultStatWinValueG;
    y = btlResultWork->resultStatWinValueH;
    menuDrawRect(26, x, y, 308, 18, panelColor, panelColor, panelColor, panelColor);
    menuDrawRect(25, x + 80, y, 148, 18, darkColor, darkColor, darkColor, darkColor);
    menuDrawFrame(24, x, y, 307, 17, frameColor);
    btlCopyLabelStr(member->id, label);
    fontDrawStrCenter((char *)label, x + 154, y + 1, 14, 14, 23, -1, -1, 10);

    /* Primary stats and the segments gained on level-up. */
    {
        const s32 gridColor = 0xFF090838;
        s16 top, lineY;
        s32 barX, rowY, iconY;
        s32 *oldStat, *newStat;
        const btlResultStatSprite_t *sprite;

        y = btlResultWork->resultStatWinValueH;
        x = btlResultWork->resultStatWinValueG;
        top = y + 20;
        barX = x + 40;
        menuDrawRect(26, x, top, 40, 86, panelColor, panelColor, panelColor, panelColor);
        menuDrawFrame(24, x, top, 181, 85, gridColor);
        {
            u16 stripeX = barX;
            i = 0;
            do {
                if (i & 1)
                    menuDrawLine(26, stripeX, top + 1, stripeX, top + 86, 0xE6121212, 0xE6121212);
                else
                    menuDrawLine(26, stripeX, top + 1, stripeX, top + 86, darkColor, darkColor);
                i++;
                stripeX++;
            } while (i != 141);
        }
        oldStat = btlResultWork->statRows[0].stats;
        newStat = btlResultWork->statRows[1].stats;
        rowY = y + 20;
        iconY = y + 21;
        lineY = top + 17;
        sprite = layout.stat;
        i = 0;
        menuDrawLine(24, x, lineY, x + 182, lineY, gridColor, gridColor);
        do {
            s32 base, gained, total;
            s32 display;
            s32 barY, digitY;
            char *digits;
            s32 color;
            if (i == btlResultWork->valueZ) {
                drawCmdCreateSprite(sprite->pic, 19, gainColor, sprite->u, sprite->v, sprite->width, sprite->height, x + 1, iconY);
                menuDrawRect(26, x, top, 40, 86, panelColor, panelColor, panelColor, panelColor);
            } else {
                drawCmdCreateSprite(sprite->pic, 19, 0xFF030332, sprite->u, sprite->v, sprite->width, sprite->height, x + 2, iconY);
            }
            base = *oldStat;
            display = *newStat;
            color = base >= display ? -1 : gainColor;
            digits = sysSplitDigits(display);
            digitY = rowY + 3;
            menuDrawDigitChars((u8 *)digits + 8, 19, x - 42, digitY, 9, 0, 1, color);

            base = btlResultStatWinCap(*oldStat);
            gained = btlResultStatWinCap(base + btlResultWork->statGains[i].amount);
            total = btlResultStatWinCap(gained + btlResultWork->statGains[i].bonus);
            base = base * 141 / 99;
            gained = gained * 141 / 99;
            total = total * 141 / 99;
            barY = rowY + 7;
            if (base != 0)
                menuDrawRect(18, barX, barY, base, 4, 0xFF06074F, 0xFF06074F, 0xFF9D98F5, 0xFF9D98F5);
            if (base != gained)
                menuDrawRect(18, barX + base, barY, gained - base, 4, -1, -1, -1, -1);
            if (gained != total)
                menuDrawRect(18, barX + gained, barY, total - gained, 4, -1, -1, -1, -1);
            if (base != total) {
                s32 start = barX + base;
                f32 endY = rowY + 2;
                drawCmdCreateSpriteDstAlpha(btlResultWork->resultStatWinValueE, 17, 0xE9FFFFFF,
                                            0.0f, 0.0f, 5.0f, 14.0f, start - 5, endY);
                btlFreeBnpEntrySet(drawCmdCreateSpriteRotAt(btlResultWork->resultStatWinValueE, 17, 0xE9FFFFFF,
                                                          16.0f, 0.0f, 1.0f, 14.0f, start, endY, total - base, 14.0f), 0);
                drawCmdCreateSpriteDstAlpha(btlResultWork->resultStatWinValueE, 17, 0xE9FFFFFF,
                                            8.0f, 1.0f, 5.0f, 13.0f, barX + total, digitY);
            }
            sprite++;
            oldStat++;
            newStat++;
            rowY += 17;
            iconY += 17;
            lineY += 17;
            i++;
            if (i == 5)
                break;
            menuDrawLine(24, x, lineY, x + 182, lineY, gridColor, gridColor);
        } while (1);
    }

    /* HP and SP comparison. */
    {
        s16 left, top, dividingY;
        f32 iconX, arrowX;
        s32 color;

        y = btlResultWork->resultStatWinValueH;
        x = btlResultWork->resultStatWinValueG;
        top = y + 20;
        left = x + 183;
        menuDrawRect(26, left, top, 52, 35, 0xE6080A75, 0xE6080A75, 0xE6080A75, 0xE6080A75);
        menuDrawRect(26, left + 52, top, 73, 35, darkColor, darkColor, darkColor, darkColor);
        menuDrawFrame(25, left, top, 124, 34, frameColor);
        dividingY = top + 17;
        menuDrawLine(25, left, dividingY, left + 124, dividingY, frameColor, frameColor);
        iconX = x + 189;
        drawCmdCreateSprite(btlResultWork->resultStatWinValueB, 24, -1, 0.0f, 0.0f, 40.0f, 16.0f, iconX, y + 22);
        drawCmdCreateSprite(btlResultWork->resultStatWinValueB, 24, -1, 40.0f, 0.0f, 40.0f, 16.0f, iconX, y + 39);
        menuDrawDigitChars((u8 *)sysSplitDigits(btlResultWork->statRows[0].maxHp) + 2, 25, left + 56, top + 3, 3, 0, 1, -1);
        arrowX = x + 267;
        if (btlResultWork->statRows[0].maxHp < btlResultWork->statRows[1].maxHp) {
            drawCmdCreateSprite(45, 25, gainColor, 144.0f, 0.0f, 8.0f, 12.0f, arrowX, y + 23);
            color = gainColor;
        } else {
            drawCmdCreateSprite(45, 25, 0xFFB8B8B8, 152.0f, 0.0f, 8.0f, 12.0f, arrowX, y + 23);
            color = -1;
        }
        menuDrawDigitChars((u8 *)sysSplitDigits(btlResultWork->statRows[1].maxHp) + 2, 25, left + 96, top + 3, 3, 0, 1, color);
        menuDrawDigitChars((u8 *)sysSplitDigits(btlResultWork->statRows[0].maxSp) + 2, 25, left + 56, top + 20, 3, 0, 1, -1);
        if (btlResultWork->statRows[0].maxSp < btlResultWork->statRows[1].maxSp) {
            drawCmdCreateSprite(45, 25, gainColor, 144.0f, 0.0f, 8.0f, 12.0f, arrowX, y + 40);
            color = gainColor;
        } else {
            drawCmdCreateSprite(45, 25, 0xFFB8B8B8, 152.0f, 0.0f, 8.0f, 12.0f, arrowX, y + 40);
            color = -1;
        }
        menuDrawDigitChars((u8 *)sysSplitDigits(btlResultWork->statRows[1].maxSp) + 2, 25, left + 96, top + 20, 3, 0, 1, color);
    }

    /* Derived battle stats. */
    {
        s16 left, top, lineY;
        s32 arrowY;
        f32 arrowX, iconX;
        s32 *oldStat, *newStat;
        const btlResultStatSprite_t *sprite;

        y = btlResultWork->resultStatWinValueH;
        x = btlResultWork->resultStatWinValueG;
        left = x + 183;
        top = y + 57;
        menuDrawRect(26, left, top, 52, 69, panelColor, panelColor, panelColor, panelColor);
        menuDrawRect(26, left + 52, top, 73, 69, darkColor, darkColor, darkColor, darkColor);
        menuDrawFrame(25, left, top, 124, 68, frameColor);
        iconX = x + 184;
        arrowX = x + 267;
        arrowY = y + 60;
        lineY = top + 17;
        oldStat = btlResultWork->statRows[0].battleStats;
        newStat = btlResultWork->statRows[1].battleStats;
        for (sprite = layout.battleStat; sprite != layout.battleStat + 4; sprite++, oldStat++, newStat++, arrowY += 17, lineY += 17) {
            s16 digitY;
            menuDrawLine(25, left, lineY, left + 125, lineY, frameColor, frameColor);
            drawCmdCreateSprite(sprite->pic, 23, 0xFF080A75, sprite->u, sprite->v, sprite->width, sprite->height, iconX, arrowY - 1);
            digitY = lineY - 14;
            menuDrawDigitChars((u8 *)sysSplitDigits(*oldStat) + 2, 25, left + 56, digitY, 3, 0, 1, -1);
            if (*oldStat < *newStat) {
                drawCmdCreateSprite(45, 25, gainColor, 144.0f, 0.0f, 8.0f, 12.0f, arrowX, arrowY);
                menuDrawDigitChars((u8 *)sysSplitDigits(*newStat) + 2, 25, left + 96, digitY, 3, 0, 1, gainColor);
            } else {
                drawCmdCreateSprite(45, 25, 0xFFB8B8B8, 152.0f, 0.0f, 8.0f, 12.0f, arrowX, arrowY);
                menuDrawDigitChars((u8 *)sysSplitDigits(*newStat) + 2, 25, left + 96, digitY, 3, 0, 1, -1);
            }
        }
    }

    /* The extra gain shown underneath the stat bars. */
    {
        s16 top;
        const btlResultStatSprite_t *sprite = &layout.bonus;
        y = btlResultWork->resultStatWinValueH;
        x = btlResultWork->resultStatWinValueG;
        top = y + 108;
        menuDrawRect(26, x, top, 104, 18, panelColor, panelColor, panelColor, panelColor);
        menuDrawRect(26, x + 104, top, 78, 18, darkColor, darkColor, darkColor, darkColor);
        menuDrawFrame(25, x, top, 181, 17, frameColor);
        drawCmdCreateSprite(sprite->pic, 23, -1, sprite->u, sprite->v, sprite->width, sprite->height, x + 4, y + 110);
        if (btlResultWork->resultGiveExpValueF != 5) {
            char *digits = sysSplitDigits(btlResultWork->resultGiveExpValueG);
            char *name = &btlResultStatWinStatNames[btlResultWork->resultGiveExpValueF * 5];
            if (btlResultWork->resultGiveExpValueG < 10) {
                fontDrawStr(name, x + 123, top + 1, 14, 14, 25, 0xFF4CCEFF, -1, 2);
                btlResultDrawNumber(digits, 25, x + 144, y + 109, 1, 0, 1, 0xFF4CCEFF);
            } else {
                fontDrawStr(name, x + 116, top + 1, 14, 14, 25, 0xFF4CCEFF, -1, 2);
                btlResultDrawNumber(digits + 1, 25, x + 144, y + 109, 2, 0, 1, 0xFF4CCEFF);
            }
        }
    }

    {
        s16 top;
        y = btlResultWork->resultStatWinValueH;
        x = btlResultWork->resultStatWinValueG;
        top = y + 128;
        menuDrawRect(26, x, top, 308, 38, darkColor, darkColor, darkColor, darkColor);
        menuDrawFrame(25, x, top, 307, 37, 0xE6080A75);
        if (member->id == 1) {
            char *digits;
            s32 digitCount;
            drawButtonPrompt(20, 371, 6, 25);
            drawButtonPrompt(20, 431, 6, 0);
            digits = sysSplitDigits(btlResultWork->resultGiveExpValue);
            if (btlResultWork->resultGiveExpValue >= 100) {
                fontDrawStr(btlResultStatWinMesPoints, x + 5, top + 2, 14, 18, 25, -1, -1, 52);
                digits += 2;
                digitCount = 3;
            } else {
                fontDrawStr(btlResultStatWinMesPointsNarrow, x + 5, top + 2, 14, 18, 25, -1, -1, 52);
                digits += 1;
                digitCount = 2;
            }
            btlResultDrawNumber(digits, 25, x + 26, y + 148, digitCount, 0, 1, -1);
        } else {
            drawButtonPrompt(20, 431, 6, 24);

            /* Font glyph codes: five stat labels, suffix, separator, terminator. */
            u8 tokens[20] = {
                0x11, 0x0D, 0x0C, 0x8C, 0x07, 0x9A, 0x0C, 0x6C, 0x06, 0x1E,
                0x00, 0x3B, 0x00, 0x01, 0xFF, 0x03, 0xFF, 0xFF, 0x81, 0x40
            };
            char text[60];
            char *out = text;
            s32 count = 0;
            for (i = 0; i < 5; i++) {
                s32 gain = btlResultWork->statGains[i].amount;
                char *digits;
                if (gain <= 0)
                    continue;
                if (gain >= 100)
                    gain = 99;
                if (count == 4) {
                    out[0] = tokens[12];
                    out[1] = tokens[13];
                    out[2] = tokens[14];
                    out[3] = tokens[15];
                    out += 4;
                    count = 0;
                } else if (count != 0) {
                    out[0] = tokens[12];
                    out[1] = tokens[13];
                    out += 2;
                }
                count++;
                out[0] = tokens[i * 2];
                out[1] = tokens[i * 2 + 1];
                out[2] = tokens[10];
                out[3] = tokens[11];
                digits = sysSplitDigits(gain);
                out[4] = 0;
                if (digits[1]) {
                    out[5] = (u8)digits[1] - '1';
                    out[6] = 0;
                    out[7] = (u8)digits[0] - '1';
                    out += 8;
                } else {
                    out[5] = (u8)digits[0] - '1';
                    out += 6;
                }
            }
            out[0] = tokens[16];
            out[1] = tokens[17];
            fontDrawStr(text, x + 5, y + 131, 14, 14, 25, -1, -1, 30);
        }
    }

    /* Highlight the selected stat with a pulsing striped overlay. */
    if (btlResultWork->valueZ >= 0) {
        s16 left, right, row;
        s32 colorA, colorB;
        phase = (u32)btlResultWork->resultExpWinCount % 60;
        if (phase < 30)
            alpha = (phase << 7) / 30;
        else
            alpha = 128 - ((phase << 7) - (30 << 7)) / 30;
        x = btlResultWork->resultStatWinValueG;
        row = btlResultWork->resultStatWinValueH + btlResultWork->valueZ * 17 + 20;
        left = x + 40;
        right = x + 39;
        colorA = (alpha << 24) | 0x147532;
        colorB = (alpha << 24) | 0x11612A;
        menuDrawLineDstAlphaDraw(25, left, row + 1, 142, 17, 0x7F27E072, 0x7F27E072, 0x7F27E072, 0x7F27E072);
        menuDrawRect(23, x, row, 39, 18, darkColor, darkColor, darkColor, darkColor);
        menuDrawFrame(20, x, row, 181, 17, gainColor);
        menuDrawLine(20, left, row, right, row + 18, gainColor, gainColor);
        {
            u16 stripeY = row + 1;
            i = 0;
            do {
                if (i & 1)
                    menuDrawLine(21, x + 1, stripeY, right, stripeY, colorB, colorB);
                else
                    menuDrawLine(21, x + 1, stripeY, right, stripeY, colorA, colorA);
                i++;
                stripeY++;
            } while (i != 16);
        }
    }

    {
        s32 id = (u8)member->id;
        s32 portrait[7];
        s16 portraitX = btlResultWork->resultStatWinValueI;
        s16 portraitY = btlResultWork->resultStatWinValueJ;
        const s32 levelColor = 0xFF06074F;
        const u8 *digits;
        memcpy(portrait, btlResultStatWinDrawValueB, sizeof(portrait));
        if (id == 2 && menuGetBattlePartyStatusSetValueGet())
            id = 7;
        drawCmdCreateSprite(58 + portrait[id - 1], 26, -1, 0.0f, 0.0f, 128.0f, 256.0f, portraitX, portraitY);
        drawCmdCreateSpriteDstAlpha(btlResultWork->resultStatWinValueF, 25, -1, 0.0f, 0.0f, 178.0f, 103.0f,
                                    btlResultWork->resultStatWinValueK, btlResultWork->resultStatWinValueL);
        x = btlResultWork->resultStatWinValueM;
        y = btlResultWork->resultStatWinValueN;
        drawCmdCreateSprite(btlResultWork->resultStatWinValueD, 24, levelColor, 0.0f, 0.0f, 32.0f, 32.0f, x, y);
        digits = (u8 *)sysSplitDigits(btlResultWork->statRows[1].level);
        if (digits[1]) {
            drawCmdCreateSprite(btlResultWork->resultStatWinValue, 24, levelColor, digits[0] * 24, 0.0f, 24.0f, 32.0f, x + 45, y - 26);
            return drawCmdCreateSprite(btlResultWork->resultStatWinValue, 24, levelColor, digits[1] * 24, 0.0f, 24.0f, 32.0f, x + 28, y - 16);
        }
        return drawCmdCreateSprite(btlResultWork->resultStatWinValue, 24, levelColor, digits[0] * 24, 0.0f, 24.0f, 32.0f, x + 36, y - 21);
    }
}
#else
INCLUDE_ASM(btlResultStatWinDraw);
#endif

INCLUDE_ASM(btlFusionCutInUpdateChars);
INCLUDE_ASM(btlFusionCutInUpdate);
INCLUDE_ASM(btlFusionCutInInit);
INCLUDE_ASM(btlFusionCutInSetChars);
INCLUDE_ASM(btlFusionPlayCutIn);
INCLUDE_ASM(btlFusionCutInDraw);
INCLUDE_ASM(btlOrderMenuStart);
INCLUDE_ASM(btlOrderMenuSaveAndStart);
INCLUDE_ASM(btlSetPartySlotParam);
INCLUDE_ASM(btlSetPartyHighlight);
INCLUDE_ASM(btlSetEnemyHighlight);
INCLUDE_ASM(btlClearEnemyHighlight);

#ifdef NON_MATCHING
/* 226 aligned diffs: row loop register allocation, block layout, and literal references */
void btlOrderMenuDrawList(void)
{
    s32 group;
    s32 y = 0;
    s16 panelX = btlCmdMenuPersonaWork->slide.x >> 16;
    s16 offset = panelX - 0x1BC;
    s32 i;
    s32 index;
    btlCmdMenuPersonaWorkRecs_t *rec;
    btlFusionDrawCondWork_t *slot;

    do {
        s32 next = y + 1;
        s32 end = y + 2;
        menuDrawLine(27, panelX, y, 480, next, 0x7F2E2E2E, 0x7F2E2E2E);
        menuDrawLine(27, panelX, next, 480, end, 0x7F000000, 0x7F000000);
        y = end;
    } while (y != 272);
    btlOrderMenuDrawListSprite(&btlOrderMenuListPos[0], 26, offset + 0x1BA, 46.0f);

    index = btlCmdMenuPersonaWork->recsIndex;
    group = 0x80;
    if (index != 0x80) {
        if (btlCmdMenuPersonaWork->recs[index].buf == 0)
            goto rows;
        if (btlCmdMenuPersonaWork->recs[index].buf == 6)
            goto rows;
        slot = btlCmdMenuPersonaWork->recs[index].ptr;
        if (slot != NULL && (slot->partySlotParamFlags & 0x1F) == 3 && slot->fusionIcon == 3)
            group = btlFusionFindGroup(NULL, (s8)slot->enemyHighlightValue);
    }

rows:
    i = 0;
    do {
        const btlOrderMenuListSprite_t *sprite;
        s32 color, rowGroup, highlight, flags;
        s32 percent, rest;
        s32 width, height, dx, dy;
        s32 spriteWidth, spriteHeight;

        if (btlCmdMenuPersonaWork->recs[i].buf == 0) {
            ++i;
            continue;
        }
        if (btlCmdMenuPersonaWork->recs[i].buf == 6)
            goto nextRow;
        rec = &btlCmdMenuPersonaWork->recs[i];
        slot = rec->ptr;
        color = (slot->orderMenuValue ^ 2) == 0 ? 0xFF808080 : -1;
        rowGroup = btlFusionFindGroup(NULL, (s8)slot->enemyHighlightValue);
        if (rowGroup == 0) {
            if (((sysGameWork.fusionMenuBuf[btlGetFusionWorkGetB(0)] >> 1) & 3) != 2)
                menuDrawRect(26, btlOrderListCoord(rec->x, 33), rec->y, 2, 12, -0xF3, -1, -0xF3, -1);
        } else if (rowGroup == 1) {
            if (((sysGameWork.fusionMenuBuf[btlGetFusionWorkGetB(1)] >> 1) & 3) != 2)
                menuDrawRect(26, btlOrderListCoord(rec->x, 33), rec->y, 2, 12, 0xFF2A93FA, -1, 0xFF2A93FA, -1);
        }

        if (group != -1 && group == rowGroup)
            goto markHighlight;
        highlight = 0;
        if (rec->bufC != 0) {
markHighlight:
            highlight = 1;
        }
        percent = rec->percent;
        rest = 100 - percent;
        spriteHeight = btlOrderMenuListPos[7].height;
        spriteWidth = btlOrderMenuListPos[7].width;
        dy = spriteHeight * rest / 200;
        width = spriteWidth * percent / 100;
        height = percent * spriteHeight / 100;
        dx = spriteWidth * rest / 200;
        flags = rec->flags;
        if (!(flags & 0x8000)) {
            if (flags >= 8)
                flags = 7;
            else if (flags == 2 && menuGetBattlePartyStatusSetValueGet())
                flags = 11;
            sprite = &btlOrderMenuListPos[flags];
            drawCmdCreateSpriteRotAt(sprite->texture, 26, color, sprite->u, sprite->v, sprite->width,
                                     sprite->height, dx + rec->x, dy + rec->y, width, height);
        } else {
            sprite = &btlOrderMenuListPos[7];
            drawCmdCreateSpriteRotAt(sprite->texture, 26, color, sprite->u, sprite->v, sprite->width,
                                     sprite->height, dx + rec->x, dy + rec->y, width, height);
        }

        if (highlight) {
            s32 phase = btlCmdMenuPersonaWork->orderMenuRebuildCount % 60;
            s32 intensity;
            u32 highlightColor;

            if (phase < 20)
                intensity = (phase << 9) + 0x2800;
            else
                intensity = (100 - phase) << 8;
            highlightColor = ((u32)(intensity / 100) << 24) | 0x27E072;
            menuDrawLineDstAlphaDraw(26, rec->x, rec->y, 32, 12,
                                    highlightColor, highlightColor, highlightColor, highlightColor);
        }
        if (slot->partySlotParamFlags & 0x20) {
            i++;
            menuDrawLineDstAlphaDraw(26, btlOrderListCoord(rec->x, dx), btlOrderListCoord(rec->y, dy), width, height,
                                    0xFF2900F5, 0xFF2900F5, 0xFF2900F5, 0xFF2900F5);
            continue;
        }
        if ((slot->partySlotParamFlags & 0x1F) == 3) {
            s8 icon = slot->fusionIcon;
            if (icon == 4)
                btlOrderMenuDrawListSprite(&btlOrderMenuListPos[9], 25, rec->x + 12, rec->y + 5);
            else if (icon == 3)
                btlOrderMenuDrawListSprite(&btlOrderMenuListPos[10], 25, rec->x + 12, rec->y + 5);
        }
nextRow:
        i++;
    } while (i != 11);

    index = btlCmdMenuPersonaWork->recsIndex;
    if (index < 0x80 && btlCmdMenuPersonaWork->orderMenuValue == 0) {
        s16 phase = btlCmdMenuPersonaWork->orderMenuRebuildCount % 40;
        s32 shift = 0;
        if (phase >= 10) {
            shift = 1;
            if (phase >= 20) {
                shift = 2;
                if (phase >= 30)
                    shift = 1;
            }
        }
        btlOrderMenuDrawListSprite(&btlOrderMenuListPos[8], 24, offset + shift + 0x1AA,
                                   btlCmdMenuPersonaWork->recs[index].y + 3);
        if (btlCmdMenuPersonaWork->orderMenuRebuildCount % 40 < 20) {
            rec = &btlCmdMenuPersonaWork->recs[btlCmdMenuPersonaWork->recsIndex];
            menuDrawFrame(25, btlOrderListCoord(rec->x, -1), btlOrderListCoord(rec->y, -1), 33, 13, 0xCC27E072);
            rec = &btlCmdMenuPersonaWork->recs[btlCmdMenuPersonaWork->recsIndex];
            menuDrawFrame(25, rec->x, rec->y, 31, 11, 0xCC157B35);
        }
        btlOrderMenuDrawListWait(-1);
        slot = btlCmdMenuPersonaWork->recs[btlCmdMenuPersonaWork->recsIndex].ptr;
        if ((slot->partySlotParamFlags & 0x1E) == 2)
            btlOrderMenuDrawListWait(slot->partySlot);
        return;
    }
    index = btlCmdMenuPersonaWork->index;
    if (index != -1 && btlCmdMenuPersonaWork->orderMenuRebuildCount % 40 < 20) {
        rec = &btlCmdMenuPersonaWork->recs[index];
        menuDrawFrame(25, btlOrderListCoord(rec->x, -1), btlOrderListCoord(rec->y, -1), 33, 13, 0xCC27E072);
        rec = &btlCmdMenuPersonaWork->recs[btlCmdMenuPersonaWork->index];
        menuDrawFrame(25, rec->x, rec->y, 31, 11, 0xCC157B35);
    }
}
#else
INCLUDE_ASM(btlOrderMenuDrawList);
#endif

INCLUDE_ASM(btlClearCmdMenuPersonaWorkProc);
INCLUDE_ASM(btlSavePartyStatsRun);

void cmpCondUpdateNop(void)
{
}

INCLUDE_ASM(btlClearCmdMenuPersonaWorkProcB);
INCLUDE_ASM(btlClearCmdMenuPersonaWorkProcC);
INCLUDE_ASM(frmReviveUnitCalc);

void btlClearCmdMenuPersonaWork(void)
{
    btlCmdMenuPersonaWork = 0;
}

#ifdef NON_MATCHING
/* regalloc/scheduling, shared cursor-draw suffix, and literal relocations (656 words differ) */
u32 btlOrderMenuDraw(menuWin_t *win, s32 interactive)
{
    u32 member;
    s32 fusionOffsets[6] = { 77, 69, 77, 86, 94, 103 };
    frmCmdArgs_t cmdArgs;
    s32 cursor = btlOrderMenuGetCursor(0);
    s32 swap = btlOrderMenuGetSwapSel();
    s32 x = btlOrderMenuCurMove->value;
    s32 y = btlOrderMenuCurMove->valueB;
    s32 opacity = (x * 100 + 43200) / 437;
    u32 panel = (u32)(opacity * 230 / 100) << 24;
    u32 header = panel | 0x3C38D7;
    u32 alpha, frame, white, grid, fusionAlpha, firstFusion, secondFusion, portraitBg;
    s16 bodyX, bodyY, divider, lineStart;
    u16 lineY;
    s32 headerY = y + 2;
    s32 i, orderX, rowBase, labelX;
    s8 *order;

    menuDrawRect(33, x, y, 432, 18, header, header, header, header);
    alpha = (u32)(opacity * 255 / 100) << 24;
    frame = alpha | 0x1E1AB9;
    menuDrawFrame(32, x, y, 431, 17, frame);
    white = alpha | 0xFFFFFF;
    {
        f32 spriteY = headerY;
        drawCmdCreateSprite(118, 31, white, 120.0f, 32.0f, 32.0f, 16.0f, x + 39, spriteY);
        drawCmdCreateSprite(118, 31, white, 32.0f, 48.0f, 32.0f, 16.0f, x + 165, spriteY);
        drawCmdCreateSprite(118, 31, white, 64.0f, 48.0f, 72.0f, 16.0f, x + 313, spriteY);
    }
    if (interactive) {
        s16 footerX = btlOrderMenuCurMove->value;
        s16 footerY = btlOrderMenuCurMove->valueB + 110;
        menuDrawRect(32, footerX, footerY, 432, 18, panel, panel, panel, panel);
        menuDrawFrame(32, footerX, footerY, 431, 17, frame);
    }
    bodyX = btlOrderMenuCurMove->value;
    bodyY = btlOrderMenuCurMove->valueB + 19;
    menuDrawRect(33, bodyX, bodyY, 432, 90, panel, panel, panel, panel);
    menuDrawFrame(32, bodyX, bodyY, 431, 89, frame);
    divider = bodyX + 265;
    menuDrawLine(32, divider, bodyY, divider, bodyY + 90, frame, frame);
    grid = alpha | 0x090838;
    lineStart = bodyX + 1;
    lineY = bodyY + 19;
    i = 0;
    do {
        menuDrawLine(32, lineStart, lineY, divider, lineY, grid, grid);
        i++;
        lineY += 17;
    } while (i != 4);

    orderX = btlOrderMenuCurMove->value;
    rowBase = btlOrderMenuCurMove->valueB - 46;
    fusionAlpha = (u32)(opacity * 77 / 100) << 24;
    firstFusion = fusionAlpha | 0xFFFF0D;
    secondFusion = fusionAlpha | 0x2A93FA;
    order = btlCmdMenuWork.order;
    portraitBg = alpha | 0x101160;
    labelX = orderX - 5;
    for (i = 0; i != 5; i++, order++) {
        btlCmdMenuPersonaWorkRecs_t *rec;
        s32 shown, j;
        s8 unitIndex;
        u8 index;
        frmUnit_t *unit;
        char *name, *cmdName;
        s32 allowed, group, swapped, rowY;
        s16 labelLeft, rowTop, textY;
        u32 color;
        u8 cmd;

        rec = btlCmdMenuPersonaWork->recs;
        for (shown = 0, j = 0; j != 11; j++, rec++) {
            if (rec->ptr != NULL && (rec->ptr->partySlotParamFlags & 0x1E) == 2) {
                if (i == shown) {
                    btlCmdMenuPersonaWork->recs[j].bufC = 0;
                    break;
                }
                shown++;
            }
        }
        unitIndex = *order;
        if (unitIndex == -1)
            continue;
        index = unitIndex;
        unit = &frmUnitWork->unit[index];
        name = btlGetUnitName(btlPartyRec[(s8)unit->index].gameRec.id);
        cmdArgs.unit = unitIndex;
        cmdArgs.mode = 0;
        cmdArgs.skillTargetSide = 0;
        allowed = frmCheckUnitCmdAllowed(&cmdArgs);
        group = btlFusionFindGroup(&member, unit->unit);
        swapped = swap == i;
        if ((cursor == i || swapped) && interactive) {
            rowY = rowBase + 68;
            color = alpha | 0x27E072;
            btlDrawSpriteEntry(i, 23, orderX + 3, rowY, color);
            if (swapped) {
                rec = btlCmdMenuPersonaWork->recs;
                for (shown = 0, j = 0; j != 11; j++, rec++) {
                    if (rec->ptr != NULL && (rec->ptr->partySlotParamFlags & 0x1E) == 2) {
                        if (shown == i) {
                            btlCmdMenuPersonaWork->recs[j].bufC = 1;
                            break;
                        }
                        shown++;
                    }
                }
            }
            rowTop = rowBase;
            textY = rowTop + 68;
            labelLeft = labelX;
        } else {
            labelLeft = labelX;
            rowTop = rowBase;
            textY = rowTop + 68;
            rowY = rowBase + 68;
            menuDrawRect(24, labelLeft + 8, textY, 16, 16, portraitBg, portraitBg, portraitBg, portraitBg);
            btlDrawSpriteEntry(i, 23, orderX + 3, rowY, alpha | 0x4548A0);
            color = white;
            if (!allowed)
                color = alpha | 0x4B4B4B;
        }
        fontDrawStr(name, labelLeft + 28, textY, 14, 14, 23, color, -1, 5);
        if (!interactive) {
            if (btlCmdMenuFormationUpdateValueB) {
                group = -1;
                cmd = 0;
            } else {
                cmd = frmUnitWork->unit[index].cmd;
            }
        } else {
            cmd = frmUnitWork->unit[index].cmd;
        }
        if (!allowed) {
            cmdName = btlGetMemberListName(btlGetUnitRec(frmUnitWork->unit[index].index)->gameRec.cmdMaskTableIndex + 19);
        } else if (!interactive && btlCmdMenuFormationUpdateValueB == 1) {
            cmdName = btlGetMemberListName(9);
        } else {
            cmdName = btlGetUnitCmdName(frmUnitWork->unit[index].unit);
        }
        fontDrawEventStr((u16 *)cmdName, orderX + 121, rowY, 14, 14, 29, color, 0x1101, 10);
        if (allowed) {
            if (cmd == 1)
                drawSkillIcon(frmUnitWork->unit[index].skillId, 29, orderX + 101, rowY, color);
            else if (cmd == 0)
                btlDrawLabelFrame(btlOrderMenuCharIconTable[btlPartyRec[(s8)unit->index].gameRec.id - 1], orderX + 101, rowY, 29, color);
            else if (cmd == 2)
                btlDrawItemIcon(frmUnitWork->unit[index].skillId, 29, orderX + 101, rowY, color);
            else if (cmd == 3)
                btlDrawLabelFrame(45, orderX + 101, rowY, 29, color);
        }
        if (group < 0) {
            fontDrawStr(btlCmdMenuStrTable, labelLeft + 293, textY, 14, 14, 23, white, -1, 10);
            rowBase += 17;
            continue;
        }
        if (member != 0) {
            rowBase += 17;
        } else {
            btlFusionGroup_t *fusion = &sysGameWork.fusion.group[group];
            s32 offset = fusionOffsets[fusion->count];
            u32 fusionColor;
            drawSkillIcon(fusion->skillId, 23, orderX + 268, rowBase + offset - 1, white);
            fontDrawStr(datGetName(14, fusion->skillId), labelLeft + 293, rowTop + offset - 1, 14, 14, 23, white, -1, 12);
            fusionColor = group == 0 ? firstFusion : secondFusion;
            menuDrawRect(33, labelLeft + 271, textY, 165, fusion->count * 17 - 1, fusionColor, fusionColor, fusionColor, fusionColor);
            rowBase += 17;
        }
    }
    if (interactive) {
        s16 footerX = btlOrderMenuCurMove->value + 167;
        s16 footerY = btlOrderMenuCurMove->valueB + 111;
        s32 memberSelected = cursor < 5;
        if (memberSelected)
            fontDrawStr(btlOrderMenuDrawBufB, footerX, footerY, 14, 14, 29, white, -1, 7);
        else
            fontDrawStr(btlOrderMenuDrawBufB, footerX, footerY, 14, 14, 29, alpha | 0x27E072, -1, 7);
        if (memberSelected) {
            menuDrawPanelBg(32, btlOrderMenuCurMove->value + 3, btlOrderMenuCurMove->valueB + cursor * 17 + 22,
                            260, 16, win->list.pressAnim, 2);
            return menuUpdateCursorBlink(&win->list.pressAnim);
        }
        menuDrawPanelBg(31, btlOrderMenuCurMove->value + 1, btlOrderMenuCurMove->valueB + 111,
                        430, 16, win->list.pressAnim, 2);
        return menuUpdateCursorBlink(&win->list.pressAnim);
    }
    return 5;
}
#else
INCLUDE_ASM(btlOrderMenuDraw);
#endif

s32 btlOrderMenuDrawFormation(menuWin_t *win)
{
    return btlOrderMenuDraw(win, 0);
}

s32 btlOrderMenuDrawOrder(menuWin_t *win)
{
    return btlOrderMenuDraw(win, 1);
}

INCLUDE_ASM(btlOrderMenuBuildList);

void btlOrderMenuBuildListArg0(s32 a1)
{
    btlOrderMenuBuildList(a1, 0);
}

s32 btlOrderMenuBuildListArg1(s32 a1)
{
    return btlOrderMenuBuildList(a1, 1);
}

INCLUDE_ASM(btlOrderMenuRebuild);
INCLUDE_ASM(btlOrderMenuUpdateIntroProc);

#ifdef NON_MATCHING
/* Record-loop address generation, register allocation and delay-slot scheduling (194 words differ; 244 vs. 250 words). */
void btlOrderMenuUpdateIntro(void)
{
    btlCmdMenuPersonaWork_t *work = btlCmdMenuPersonaWork;
    s32 state = work->valueF;

    switch (state) {
    case 1:
        if (!btlCmdMenuAttackTargetWaitOpenProc(4, &work->slide)) {
            btlCmdMenuPersonaWork->valueF = 2;
        }
        break;
    case 0x80: {
        s32 i;
        work->slide.x = 444 << 16;
        work->slide.dstX = 484 << 16;
        work->recsIndex = 0x80;
        work->slide.state = 1;
        work->slide.delay = 0;
        i = 0;
        do {
            if (work->recs[i].buf) {
                work->recs[i].slide.x = 444 << 16;
                work->recs[i].slide.dstX = 484 << 16;
                work->recs[i].slide.state = 1;
                work->recs[i].slide.delay = 0;
            }
        } while (++i != 11);
        work->valueF = 0x81;
        /* fall through */
    }
    case 0x81: {
        s32 i = 0;
        s32 done = !btlCmdMenuAttackTargetWaitOpenProc(4, &btlCmdMenuPersonaWork->slide);
        do {
            if (btlCmdMenuAttackTargetWaitOpenProc(3, &btlCmdMenuPersonaWork->recs[i].slide)) {
                done = 0;
            }
        } while (++i != 11);
        if (done) {
            btlCmdMenuPersonaWork->valueF = 0;
        }
        break;
    }
    case 3: {
        s32 i, rebuild, done;
        done = 1;
        i = rebuild = 0;
        do {
            btlCmdMenuPersonaWorkRecs_t *rec = &btlCmdMenuPersonaWork->recs[i++];
            s32 buf = rec->buf;
            if (buf) {
                if (buf == 6) {
                    rebuild = 1;
                }
                if (btlCmdMenuAttackTargetWaitOpenProc(3, &rec->slide)) {
                    done = 0;
                }
            }
        } while (i != 11);
        if (done) {
            if (rebuild) {
                btlOrderMenuBuildList(0, 1);
            }
        }
        work = btlCmdMenuPersonaWork;
        i = 0;
        do {
            btlCmdMenuPersonaWork_t *current = btlCmdMenuPersonaWork;
            btlFusionDrawCondWork_t *entry;
            u16 flags;
            s32 percent;
            if (current->recs[i].buf && (entry = current->recs[i].ptr)) {
                flags = entry->partySlotParamFlags;
                if ((flags & 1) && (flags & 0x20) && (percent = current->recs[i].percent)) {
                    if ((flags & 0x1E) != 2) {
                        current->recs[i].percent = percent - 10;
                        if (!current->recs[i].percent) {
                            s32 j = i + 1;
                            current->recs[i].buf = 6;
                            if (++i >= 11) {
                                break;
                            }
                            do {
                                if (work->recs[j].buf) {
                                    work->recs[j].slide.state = 1;
                                    work->recs[j].slide.dstY -= 13 << 16;
                                }
                            } while (++j != 11);
                            continue;
                        }
                    }
                }
            }
            ++i;
        } while (i < 11);
        break;
    }
    case 0xC1: {
        s32 i;
        work->slide.dstX = 484 << 16;
        work->recsIndex = 0x80;
        i = 0;
        work->slide.state = 1;
        work->slide.delay = 0;
        do {
            if (work->recs[i].buf) {
                work->recs[i].slide.dstX = 484 << 16;
                work->recs[i].slide.state = 1;
                work->recs[i].slide.delay = 0;
            }
        } while (++i != 11);
        work->valueF = 0x81;
        break;
    }
    case 2: {
        s32 done = 1;
        s32 i = 0;
        do {
            btlCmdMenuPersonaWorkRecs_t *rec = &btlCmdMenuPersonaWork->recs[i++];
            if (rec->buf && btlCmdMenuAttackTargetWaitOpenProc(3, &rec->slide)) {
                done = 0;
            }
        } while (i != 11);
        if (done) {
            btlCmdMenuPersonaWork->valueF = 3;
        }
        break;
    }
    case 0xC0: {
        s32 i;
        work->slide.x = 484 << 16;
        i = 0;
        do {
            if (work->recs[i].buf) {
                work->recs[i].slide.x = 484 << 16;
            }
        } while (++i != 11);
        work->valueF = 0;
        break;
    }
    }
    btlCmdMenuPersonaWork->orderMenuRebuildCount++;
    if (sysGetFrameInterval()) {
        btlCmdMenuPersonaWork->orderMenuRebuildCount++;
    }
}
#else
INCLUDE_ASM(btlOrderMenuUpdateIntro);
#endif

INCLUDE_ASM(btlOrderMenuIntroStartRun);
INCLUDE_ASM(cmpOrderUpdateRun);
INCLUDE_ASM(btlOrderMenuIntroStart);

#ifdef NON_MATCHING
/* 12 aligned diffs: move-state setup schedule and the clear overwritten through xFixed */
void btlOrderMenuInitWork(void)
{
    size_t size = 0x80000;
    btlCmdMenuPersonaWork_t *work = &cmpOrderWork;
    s32 i = 0;

    mmpCondInitFlagB[0] = 1;
    btlAllocWork(size);
    btlInitPartyWork();
    itemGetPersonaCarryMaxProcC();
    btlReloadUnitCmds();
    btlOrderMenuInitMove(&btlOrderMenuMove, btlOrderMenuWork);
    itemGetPersonaCarryMaxProcC();
    btlOrderMenuSaveOrder();
    btlOrderMenuInit();
    work->slide.x = 482 << 16;
    work->recsIndex = 0x80;
    work->slide.dstX = 444 << 16;
    work->slide.stepX = 0;
    work->slide.stepY = 0;
    work->slide.y = 0;
    work->slide.dstY = 0;
    work->slide.state = 1;
    work->slide.delay = 0;
    work->valueF = 1;
    work->orderMenuRebuildCount = 0;
    work->orderMenuValue = 1;
    btlCmdMenuPersonaWork = work;
    btlOrderMenuBuildList(1, 1);
    sysCallbackAdd(btlOrderMenuUpdateIntro, 0);
    sysCallbackAdd(btlOrderMenuDrawList, 0);
    menuSetPartyStatusShown(1);
    menuInitOrderPartyPanels();
    menuPartyPanelsStartMoveIn();
    btlFusionSetGroupProc(0);
    btlFusionSetGroupProc(1);

    btlCmdMenuPersonaWork->index = -1;
    do {
        btlFusionDrawCondWork_t *rec = btlCmdMenuPersonaWork->recs[i].ptr;
        if (rec == NULL) {
            continue;
        }
        if ((rec->partySlotParamFlags & 0x1e) != 2) {
            continue;
        }
        if (btlGetUnitRec(rec->partySlot)->gameRec.id != -1) {
            continue;
        }
        btlCmdMenuPersonaWork->index = i;
        return;
    } while (++i != 11);
    btlCmdMenuPersonaWork->index = -1;
}
#else
INCLUDE_ASM(btlOrderMenuInitWork);
#endif

INCLUDE_ASM(btlCmdMenuRestoreSkillCursor);

#ifdef NON_MATCHING
/* 228 aligned diffs: render setup scheduling, spills, loop layout */
s32 btlCmdMenuSkillDrawList(menuWin_t *win)
{
    struct {
        u8 usable[8];
        btlSkillListPos_t rows[8];
        btlSkillListPos_t cursor[8];
    } layout;
    btlResultStatSprite_t sprite[12];
    btlPartyRec_t *unit;
    s32 slide = (s16)(btlWork->itemX >> 16);
    s32 dstY = (s16)(btlWork->itemDstY >> 16);
    s32 dstX = (s16)(btlWork->itemDstX >> 16);
    s32 fade = (slide * 100 + 43200) / 432;
    s32 top = btlWork->itemY - dstY;
    s32 x = slide - dstX;
    u32 alpha = (u32)(fade * 255 / 100) << 24;
    u32 bgAlpha = (u32)(fade * 230 / 100) << 24;
    u32 white = alpha | 0xFFFFFF;
    u32 description = alpha | 0x06074F;
    u32 selected = alpha | 0x27E072;
    u32 disabled = alpha | 0x4B4B4B;
    u32 descriptionFrame = bgAlpha | 0x07084F;
    u32 heading;
    u32 border;
    u32 separator;
    f32 bannerY;
    f32 labelY;
    s8 order;
    s16 textX;
    s16 textY;
    s16 panelX;
    s16 panelY;
    s16 lineX;
    s16 skill;
    s32 persona;
    s32 member;
    s32 compat;
    s32 row;
    s32 cursor;
    u8 *usableSlot;
    const btlSkillListPos_t *pos;
    s16 *slot;

    memcpy(sprite, btlSkillListLayout_2, sizeof(sprite));
    memcpy(layout.rows, btlSkillListLayout_1, sizeof(layout.rows));
    memcpy(layout.cursor, btlSkillListLayout_0, sizeof(layout.cursor));
    order = btlCmdMenuWork.order[btlCmdMenuWork.orderPos];
    textY = top;
    textX = x;
    unit = btlGetUnitRec(frmUnitWork->unit[(u8)order].unit);
    persona = fldLocation.btlGameRecs[unit->gameRec.persona].id;
    menuDrawRect(33, 0, 0, 480, 272, 0x80000000, 0x80000000, 0x80000000, 0x80000000);

    bannerY = top + 32;
    btlDrawSkillListSprite(&sprite[9], 33, bgAlpha | 0xFFFFFF, x + 55, bannerY);
    labelY = top + 33;
    persona &= 0xFFF;
    btlDrawSkillListSprite(&sprite[0], 32, white, x + 56, labelY);
    fontDrawStr(datGetName(2, persona), textX + 111, textY + 33, 14, 14, 32, white, -1, 10);
    btlDrawSkillListSprite(&sprite[10], 33, bgAlpha | 0xFFFFFF, x + 257, bannerY);
    row = 0;
    btlDrawSkillListSprite(&sprite[1], 32, white, x + 263, labelY);
    menuDrawDigitChars((u8 *)sysSplitDigits(frmGetPersonaSpCost(order)) + 2, 32, textX + 313, textY + 35, 3, 0, 1, white);
    btlDrawSkillListSprite(&sprite[11], 33, bgAlpha | 0xFFFFFF, x + 343, bannerY);
    btlDrawSkillListSprite(&sprite[2], 32, white, x + 353, labelY);

    member = unit->gameRec.id - 1;
    compat = (datCharTable[persona].compat[member >> 1] >> ((member & 1) * 4)) & 0xF;
    btlDrawSkillListSprite(&sprite[compat + 4], 30, white, x + 404, top + 35);

    panelX = textX + 55;
    panelY = textY + 54;
    heading = bgAlpha | 0x3C38D7;
    border = bgAlpha | 0x1E1AB9;
    menuDrawRect(33, panelX, panelY, 370, 18, heading, heading, heading, heading);
    menuDrawFrame(32, panelX, panelY, 369, 17, border);
    btlDrawSkillListSprite(&sprite[3], 32, white, x + 219, top + 55);
    panelY = textY + 73;
    menuDrawRect(33, panelX, panelY, 370, 77, bgAlpha, bgAlpha, bgAlpha, bgAlpha);
    menuDrawFrame(32, panelX, panelY, 369, 76, border);
    panelY = textY + 74;
    lineX = textX + 421;
    menuDrawLine(32, lineX, panelY, lineX, textY + 149, border, border);
    separator = alpha | 0x322DE9;
    menuDrawRect(32, textX + 422, panelY, 2, 75, separator, separator, separator, separator);

    pos = layout.rows;
    slot = unit->gameRec.skill;
    usableSlot = layout.usable;
    do {
        char *name;
        u32 color;
        s32 rowX;
        s32 rowY;
        *usableSlot = 0;
        color = disabled;
        if (*slot == 0) {
            usableSlot++;
            slot++;
            continue;
        }
        name = datGetName(14, *slot);
        if (btlCheckSkillBlocked(*slot) == -1) {
            color = row != btlWork->pos ? white : selected;
            *usableSlot = 1;
        }
        rowY = pos->y;
        rowX = pos->x;
        usableSlot++;
        fontDrawStr(name, textX + rowX, textY + rowY - 1, 14, 14, 31, color, -1, 10);
        drawSkillIcon(*slot, 31, x + rowX - 18, top + rowY - 1, color);
        row++;
        pos++;
        slot++;
    } while (usableSlot != &layout.usable[8]);
    cursor = btlWork->pos;
    menuDrawPanelBg(32, x + layout.cursor[cursor].x + 1, top + layout.cursor[cursor].y + 1, 162, 16,
                    win->list.pressAnim, layout.usable[cursor] ? 2 : 1);
    menuUpdateCursorBlink(&win->list.pressAnim);
    panelY = textY + 151;
    menuDrawRect(33, panelX, panelY, 370, 38, heading, heading, heading, heading);
    menuDrawFrame(32, panelX, panelY, 369, 37, descriptionFrame);
    skill = unit->gameRec.skill[btlWork->pos];
    if (skill >= 368) {
        return fontDrawStr(datGetName(17, skill - 368), textX + 60, textY + 152, 14, 18, 32, description, -1, 255);
    }
    return fontDrawStr(datGetName(15, skill), textX + 60, textY + 152, 14, 18, 32, description, -1, 255);
}
#else
INCLUDE_ASM(btlCmdMenuSkillDrawList);
#endif

INCLUDE_ASM(btlSetSkillCursor);
INCLUDE_ASM(btlCmdMenuMemberSlideOutProcB);
INCLUDE_ASM(btlSetSkillCursorInit);
INCLUDE_ASM(btlCmdMenuMemberCloseProc);
INCLUDE_ASM(btlDrawConditionList);
INCLUDE_ASM(btlCmdMenuAnalyzeAllocBuf);
INCLUDE_ASM(btlCmdMenuAnalyzeFreeBuf);
INCLUDE_ASM(btlOrderMenuAdjustSprYGet);
INCLUDE_ASM(btlOrderMenuAdjustSprY);

void btlOrderMenuSetRecWork(frmUnit_t *unkWork8E8AF80P4)
{
  btlOrderMenuRecWork = (btlOrderMenuRec_t *)unkWork8E8AF80P4;
}

#ifdef NON_MATCHING
/* Four scan block layouts and register scheduling (85 aligned diffs) */
void sprPoolUpdateObjsCore(void)
{
    btlOrderMenuRec_t *work = btlOrderMenuRecWork;
    sprPool_t *pool;
    sprObj_t *obj;
    s32 count;
    s16 first;
    frmDrawUnitsWorkB_t *second;
    u8 encounter;
    s32 i;
    s16 id, other, priority;
    s32 best;

    if (work == NULL) {
        return;
    }
    pool = fldCharaSprPool;
    count = pool->count;
    obj = pool->obj;
    sprPoolUpdateObjsValueB = 4096;
    if (count <= 0) {
        return;
    }
    first = work->drawPrimary->spriteIndex;
    second = work->drawSecondary;
    encounter = fldLocation.encGroupUnits[1];
    if (__builtin_expect(second != (frmDrawUnitsWorkB_t *)-1, 0)) {
        goto two;
    }
    if (__builtin_expect(encounter == 0x31, 0)) {
        goto oneSpecial;
    }
    best = 4096;
    for (i = 0; i < count; obj++, i++) {
        if (obj->id == first && obj->prio < best) {
            best = obj->prio;
        }
    }
    sprPoolUpdateObjsValueB = best;
    return;

two:
    best = 4096;
    if (__builtin_expect(encounter == 0x31, 0)) {
        goto twoSpecial;
    }
    other = second->spriteIndex;
    i = 0;
    do {
        id = obj->id;
        if (__builtin_expect(first == id, 0)) {
            priority = obj->prio;
            if (priority < best) {
                best = priority;
            }
        }
        if (__builtin_expect(other == id, 0)) {
            priority = obj->prio;
            if (priority < best) {
                best = priority;
                obj++;
                ++i;
                continue;
            }
        }
        ++i;
        obj++;
    } while (count != i);
    sprPoolUpdateObjsValueB = best;
    return;

oneSpecial:
    i = 0;
    best = 4096;
    do {
        id = obj->id;
        if (first == id || (work->value == 5 && id == 0x1D)) {
            goto oneSpecialPriority;
        }
nextOneSpecial:
        ++i;
nextOneSpecialObj:
        obj++;
    } while (count != i);
    sprPoolUpdateObjsValueB = best;
    return;

oneSpecialPriority:
    priority = obj->prio;
    if (priority < best) {
        best = priority;
        goto nextOneSpecial;
    }
    ++i;
    goto nextOneSpecialObj;

twoSpecial:
    other = second->spriteIndex;
    i = 0;
    do {
        id = obj->id;
        if (first == id) {
            goto twoSpecialPriority;
        }
        if (work->value == 5) {
            goto twoSpecialTest;
        }
secondSpecialTest:
        ++i;
        if (other == id) {
            s32 prio = obj->prio;
            best = prio < best ? prio : best;
        }
        obj++;
    } while (i != count);
    sprPoolUpdateObjsValueB = best;
    return;

twoSpecialTest:
    if (id == 0x1D) {
        s32 prio = obj->prio;
        best = prio < best ? prio : best;
    }
    goto secondSpecialTest;

twoSpecialPriority:
    priority = obj->prio;
    if (priority < best) {
        best = priority;
        goto secondSpecialTest;
    }
    goto secondSpecialTest;
}
#else
INCLUDE_ASM(sprPoolUpdateObjsCore);
#endif

INCLUDE_ASM(btlCheckOrderUnitSpecial);
INCLUDE_ASM(stsCheckUnitValid);
INCLUDE_ASM(btlFusionCondCreate);
INCLUDE_ASM(btlFusionCondInitWinProc);
INCLUDE_ASM(btlFusionCondInitWin);
INCLUDE_ASM(btlFusionCondReset);

void btlFusionCondWorkFree(void)
{
    sysMemFree(btlFusionCondWork);
}

INCLUDE_ASM(btlFusionCondDraw);
INCLUDE_ASM(btlFusionCondResetLayoutProc);
INCLUDE_ASM(btlFusionCondResetLayout);
INCLUDE_ASM(mmpCondInitInit);

#ifdef NON_MATCHING
/* control-flow and register scheduling; float literal relocations (891 words differ, 947 vs 958 words) */
void btlFusionDrawCond(s32 a1)
{
    btlFusionCondSpellList_t spellList;
    btlFusionCondWork_t *work = btlFusionCondWork;
    s32 spellFade;
    s16 spellIndex;
    u16 flags;
    s32 spellX, spellY;
    s32 condFade;
    s16 condX, condY;
    u32 condAlpha, frameColor, textAlpha;
    u32 spellColor;
    s32 spellKnown, showMembers;
    s32 offset;
    s32 nameX, skillX, boxX, iconX, memberSkillX, memberIconX;
    s32 rowY, textY;
    s32 i;
    btlFusionPart_t *part;
    u8 *members;
    s32 pulse, count;

    work->count++;
    spellFade = (work->spellX * 100 + 37000) / 425;
    spellIndex = work->index;
    flags = work->flags;
    if (sysGetFrameInterval() != 0) {
        work = btlFusionCondWork;
        work->count++;
    }
    spellX = btlFusionCondWork->spellX;
    spellY = btlFusionCondWork->spellY;
    if (a1 == 0) {
        u32 alpha = (u32)(spellFade * 230 / 100) << 24;
        menuDrawRect(33, spellX, spellY, 370, 20, alpha, alpha, alpha, alpha);
        menuDrawFrame(32, spellX, spellY, 369, 19, alpha | 0x1E1AB9);
        spellY = btlFusionCondWork->spellY + 3;
        spellX = btlFusionCondWork->spellX + 25;
    }
    spellKnown = (flags >> 3) & 1;
    if (spellKnown) {
        showMembers = (flags & 1) == 0;
        spellColor = ((u32)(spellFade * 255 / 100) << 24) | 0xFFFFFF;
    } else {
        showMembers = 0;
        spellColor = ((u32)(spellFade * 255 / 100) << 24) | 0x4B4B4B;
    }
    if (a1 != 0) {
        condX = btlFusionCondWork->condX;
        showMembers = 0;
        condFade = (condX * 100 + 37000) / 425;
        condAlpha = (u32)(condFade * 230 / 100) << 24;
        frameColor = condAlpha | 0x1E1AB9;
        textAlpha = (u32)(condFade * 255 / 100) << 24;
    } else {
        s32 textTop = spellY - 1;
        s16 x, y;
        u32 color, alpha;

        if ((flags & 1) == 0) {
            s32 skill = spellIndex + 256;
            s32 state;
            drawSkillIcon(skill, 23, spellX - 20, textTop, spellColor);
            fontDrawStr(datGetName(14, skill), spellX, textTop, 14, 14, 23, spellColor, -1, 10);
            state = (sysGameWork.fusionSpellKnown[spellIndex] >> 1) & 3;
            fontDrawStr(btlFusionCondStateNames[state], btlFusionCondWork->spellX + 316,
                        btlFusionCondWork->spellY + 2, 14, 14, 23, spellColor, -1, 2);
        } else {
            fontDrawStr(btlFusionCondMesUnknown, spellX, textTop, 14, 14, 23, spellColor, -1, 10);
        }
        x = btlFusionCondWork->spellX;
        y = btlFusionCondWork->spellY + 21;
        color = ((u32)(spellFade * 230 / 100) << 24) | 0x3C38D7;
        menuDrawRect(33, x, y, 370, 38, color, color, color, color);
        alpha = (u32)(spellFade * 255 / 100) << 24;
        menuDrawFrame(32, x, y, 369, 37, alpha | 0x7084F);
        x = btlFusionCondWork->spellX;
        y = btlFusionCondWork->spellY;
        fontDrawStr(datGetName(16, spellIndex), x + 5, y + 23, 14, 18, 31, alpha | 0x6074F, -1, 255);

        condX = btlFusionCondWork->condX;
        condFade = (condX * 100 + 37000) / 425;
        y = btlFusionCondWork->condY + 63;
        condAlpha = (u32)(condFade * 230 / 100) << 24;
        color = condAlpha | 0x3C38D7;
        menuDrawRect(33, condX, y, 370, 20, color, color, color, color);
        frameColor = condAlpha | 0x1E1AB9;
        menuDrawFrame(32, condX, y, 369, 19, frameColor);
        if (showMembers) {
            textAlpha = (u32)(condFade * 255 / 100) << 24;
            drawCmdCreateSprite(118, 31, textAlpha | 0xFFFFFF, 56.0f, 64.0f, 48.0f, 16.0f,
                                btlFusionCondWork->condX + 34, btlFusionCondWork->condY + 65);
            drawCmdCreateSprite(118, 31, textAlpha | 0xFFFFFF, 168.0f, 48.0f, 56.0f, 16.0f,
                                btlFusionCondWork->condX + 257, btlFusionCondWork->condY + 65);
        } else {
            textAlpha = (u32)(condFade * 255 / 100) << 24;
            drawCmdCreateSprite(118, 31, textAlpha | 0xFFFFFF, 168.0f, 48.0f, 56.0f, 16.0f,
                                btlFusionCondWork->condX + 69, btlFusionCondWork->condY + 65);
            drawCmdCreateSprite(118, 31, textAlpha | 0xFFFFFF, 0.0f, 64.0f, 56.0f, 16.0f,
                                btlFusionCondWork->condX + 267, btlFusionCondWork->condY + 65);
        }
    }

    condY = btlFusionCondWork->condY;
    condX = btlFusionCondWork->condX;
    condY += a1 != 0 ? 152 : 84;
    menuDrawRect(33, condX, condY, 370, 90, condAlpha, condAlpha, condAlpha, condAlpha);
    menuDrawFrame(31, condX, condY, 369, 89, frameColor);
    for (offset = 0; offset != 68; offset += 17) {
        s16 lineY = condY + 19 + offset;
        u32 lineColor = textAlpha | 0x090838;
        menuDrawLine(32, condX, lineY, condX + 369, lineY, lineColor, lineColor);
    }

    condX = btlFusionCondWork->condX;
    part = btlFusionSpellTable[spellIndex].part;
    condY = btlFusionCondWork->condY;
    nameX = condX + 23;
    skillX = condX + 47;
    rowY = condY + 87;
    boxX = condX + 3;
    textY = condY + 88;
    memberIconX = condX + 205;
    memberSkillX = condX + 225;
    iconX = condX + 27;
    if (a1 != 0) {
        rowY = condY + 155;
        textY = condY + 156;
        members = btlFusionCombos[0];
    } else {
        members = btlFusionCombos[btlFusionCondWork->combo];
        btlCmdMenuPersonaClearRecs();
    }
    if (flags & 0x10)
        return;

    btlFusionBuildSpellListThunk(spellIndex + 256, &spellList);
    /* The active combo shows its members; the other layout shows recipe requirements. */
    if (showMembers) {
        u32 boxColor = textAlpha | 0x101160;
        u32 textColor = textAlpha | 0xFFFFFF;
        u16 rectY = rowY;
        u16 nameY = textY - 1;
        u16 skillY = textY - 1;
        s32 iconY = rowY;

        for (i = 0; i != 5 && *members != 0xFF; i++, members++, part++) {
            frmUnit_t *unit;
            s16 memberSkill;
            menuDrawRect(24, boxX, rectY, 16, 16, boxColor, boxColor, boxColor, boxColor);
            btlDrawSpriteEntry(i, 23, boxX, rowY, textAlpha | 0x4548A0);
            unit = &frmUnitWork->unit[*members];
            rowY += 17;
            fontDrawStr(btlGetUnitName(btlGetUnitRec((s8)unit->index)->id), nameX, nameY,
                        14, 14, 28, textColor, -1, 5);
            memberSkill = btlFusionFindMemberSkill(part->skill, *members);
            fontDrawStr(datGetName(14, memberSkill), memberSkillX, skillY, 14, 14, 23, textColor, -1, 10);
            drawSkillIcon(memberSkill, 28, memberIconX, iconY, textColor);
            iconY += 17;
            if (a1 == 0)
                menuStartBarMoveInIfMovedProc(unit->unit);
            rectY += 17;
            nameY += 17;
            skillY += 17;
        }
    } else {
        u32 textColor = textAlpha | (spellKnown ? 0xFFFFFF : 0x4B4B4B);
        u16 skillY = textY - 1;
        u16 personaY = textY - 1;
        u16 rectY = rowY;
        s32 iconY = rowY;

        for (i = 0; i != 5 && part->skill != 0; i++, part++) {
            u32 boxColor = textAlpha | 0x101160;
            menuDrawRect(24, boxX, rectY, 16, 16, boxColor, boxColor, boxColor, boxColor);
            btlDrawSpriteEntry(i, 23, boxX, rowY, textAlpha | 0x4548A0);
            if (spellList.part[i].skill != 0xFFFF) {
                fontDrawStr(datGetName(14, part->skill), skillX, skillY, 14, 14, 28, textColor, -1, 10);
                drawSkillIcon(part->skill, 28, iconX, iconY, textColor);
                if (part->persona == 0)
                    fontDrawStr(mmpCondTable, memberSkillX, personaY, 14, 14, 28, textColor, -1, 10);
                else
                    fontDrawStr(datGetName(2, part->persona), memberSkillX, personaY, 14, 14, 28, textColor, -1, 255);
            } else {
                fontDrawStr(btlFusionCondMesUnknown, skillX, skillY, 14, 14, 28, textColor, -1, 10);
            }
            skillY += 17;
            rowY += 17;
            iconY += 17;
            personaY += 17;
            rectY += 17;
        }
    }

    work = btlFusionCondWork;
    count = work->count;
    if ((u32)count >= 61) {
        count = 0;
        work->count = 0;
    }
    if ((u32)count < 20)
        pulse = count * 4;
    else
        pulse = 120 - count * 2;
    if (work->comboCount == 0)
        work->valueBJ = 0;
    else
        work->comboCount--;

    if (a1 == 0 && btlFusionGetComboCount() >= 2 && condFade == 100) {
        s32 arrow = btlFusionCondWork->valueBJ;
        s32 leftX, rightX;
        f32 left, right;
        u32 glow;
        if (arrow == 1) {
            leftX = 35;
            rightX = 425;
        } else {
            leftX = 37;
            rightX = arrow == 2 ? 427 : 425;
        }
        left = leftX;
        drawCmdCreateSprite(104, 21, -1, 0.0f, 16.0f, 24.0f, 24.0f, left, 143.0f);
        right = rightX;
        glow = ((u32)(pulse * 255 / 100) << 24) | 0xFFFFFF;
        drawCmdCreateSpriteDstAlpha(104, 21, glow, 0.0f, 16.0f, 24.0f, 24.0f, left, 143.0f);
        drawCmdCreateSprite(104, 21, -1, 24.0f, 16.0f, 24.0f, 24.0f, right, 143.0f);
        drawCmdCreateSpriteDstAlpha(104, 21, glow, 24.0f, 16.0f, 24.0f, 24.0f, right, 143.0f);
    }
}
#else
INCLUDE_ASM(btlFusionDrawCond);
#endif

INCLUDE_ASM(btlFusionDrawCondHelp);

void btlFusionDrawCondMmp(void)
{
    btlFusionDrawCond(1);
}

INCLUDE_ASM(btlFusionFindGroup);
INCLUDE_ASM(btlOrderMenuInitFusion);
INCLUDE_ASM(btlFusionRestoreGroups);
INCLUDE_ASM(btlGetFusionWorkGet);
INCLUDE_ASM(btlGetFusionWorkGetB);

#ifdef NON_MATCHING
/* 6 of 8 words differ: nonmatch: compiler folds sysGameWork+0x52FC into hi/lo twice; target shares the base reg with return value; tried local w ptr */
btlFusionWork_t *btlGetFusionWork(s32 a1)
{
    btlFusionWork_t *w = &sysGameWork.fusion;
    w->group[a1].count = 0;
    return w;
}
#else
INCLUDE_ASM(btlGetFusionWork);
#endif

#ifdef NON_MATCHING
/* Copy and loop scheduling, wrap path and register allocation (111 positional words differ; 141 vs 138 words) */
s32 btlFormationSwapDown(s32 index, s32 *cursor, s32 wrap)
{
    s32 next = index + 1;
    btlFusionWork_t *fusion = &sysGameWork.fusion;

    if (next >= 5)
        goto pastEnd;
    if (fusion->order[next].count != 0) {
        btlOrderGroup_t *first = &fusion->order[index];
        btlOrderGroup_t *second = &fusion->order[next];
        btlOrderGroup_t old;
        s32 row, order;
        btlOrderGroup_t *group;

        old.count = first->count;
        first->count = second->count;
        memcpy(old.unit, first->unit, sizeof(old.unit));
        memcpy(first->unit, second->unit, sizeof(first->unit));
        second->count = old.count;
        memcpy(second->unit, old.unit, sizeof(old.unit));
        order = 0;
        group = fusion->order;
        for (row = 0; row < fusion->orderCount; row++, group++) {
            if (group->count > 0) {
                const u8 *unit = fusion->order[row].unit;
                s32 pos = order;
                s32 member = 0;

                do {
                    frmUnitWork->unit[*unit].order = order + member;
                    pos++;
                    unit++;
                } while (++member < group->count);
                order = pos;
            }
        }
        btlUpdatePartyOrder();
        btlRestoreActOrder();
        btlOrderMenuBuildListArg1(0);
        return 1;
    }
    if (wrap && menuGetCursorRepeat() == 0) {
        s32 initial = *cursor;
        while (*cursor != 0) {
            if (btlFormationSwapUp(index, cursor, 0)) {
                index = *cursor - 1;
                *cursor = index;
            }
        }
        if (initial != 0)
            sndPlaySe(0, 2);
    }
    return 0;

pastEnd:
    menuGetCursorRepeat();
    return 0;
}
#else
INCLUDE_ASM(btlFormationSwapDown);
#endif

#ifdef NON_MATCHING
/* 57 aligned diffs: packed unit-copy scheduling and nested-loop induction/register allocation */
s32 btlFormationSwapUp(s32 index, s32 *cursor, s32 wrap)
{
    s32 previous = index - 1;
    if (previous >= 0) {
        btlFusionWork_t *fusion = &sysGameWork.fusion;

        btlSwapFormationGroups(fusion, index, previous);
        btlRefreshFormationPositions(fusion);
        btlUpdatePartyOrder();
        btlRestoreActOrder();
        btlOrderMenuBuildListArg1(0);
        return 1;
    }
    if (wrap) {
        if (menuGetCursorRepeat() == 0) {
            s32 initial = *cursor;
            while (btlFormationSwapDown(index, cursor, 0)) {
                *cursor = index = *cursor + 1;
            }
            if (initial != *cursor) {
                sndPlaySe(0, 2);
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM(btlFormationSwapUp);
#endif

#ifdef NON_MATCHING
/* Group-copy addressing/scheduling and loop register allocation (69 words differ, 28 register-only; size exact) */
s32 btlFormationMoveUp(s32 index, s32 *cursor, s32 repeat)
{
    s32 previous = index - 1;
    if (index == 0) {
        return 0;
    }
    if (repeat == 0) {
        btlFusionWork_t *fusion = &sysGameWork.fusion;
        btlOrderGroup_t *current = &fusion->order[index];
        btlOrderGroup_t *other = &fusion->order[previous];
        btlOrderGroup_t saved;
        btlOrderGroup_t *group;
        s32 row, order;

        memcpy(saved.unit, current->unit, sizeof(saved.unit));
        saved.count = current->count;
        current->count = other->count;
        memcpy(current->unit, other->unit, sizeof(current->unit));
        other->count = saved.count;
        memcpy(other->unit, saved.unit, sizeof(saved.unit));

        order = 0;
        group = fusion->order;
        for (row = 0; row < fusion->orderCount; row++, group++) {
            if (group->count > 0) {
                const u8 *unit = fusion->order[row].unit;
                s32 start = order;
                s32 member = 0;
                do {
                    frmUnitWork->unit[*unit].order = start + member;
                    order++;
                    unit++;
                } while (++member < group->count);
            }
        }
        btlUpdatePartyOrder();
        btlRestoreActOrder();
        btlOrderMenuBuildListArg1(0);
        return 1;
    }
    if (menuGetCursorRepeat() == 0) {
        s32 initial = *cursor;
        while (*cursor != 0) {
            if (btlFormationSwapUp(index, cursor, 0)) {
                *cursor = index = *cursor - 1;
            }
        }
        if (initial != 0) {
            sndPlaySe(0, 2);
        }
    }
    return 0;
}
#else
INCLUDE_ASM(btlFormationMoveUp);
#endif

#ifdef NON_MATCHING
/* group-copy addressing, loop induction and scheduling (85 words differ) */
s32 btlFormationMoveDown(s32 index, s32 *cursor, s32 repeat)
{
    btlFusionWork_t *fusion = &sysGameWork.fusion;
    s32 next = index + 1;
    s16 nextCount = fusion->order[next].count;

    if (!nextCount) {
        return 0;
    }
    if (repeat == 0) {
        btlOrderGroup_t *current = &fusion->order[index];
        btlOrderGroup_t *other = &fusion->order[next];
        btlOrderGroup_t saved;
        btlOrderGroup_t *group;
        s32 row, order;

        memcpy(saved.unit, current->unit, sizeof(saved.unit));
        saved.count = current->count;
        current->count = nextCount;
        memcpy(current->unit, other->unit, sizeof(current->unit));
        other->count = saved.count;
        memcpy(other->unit, saved.unit, sizeof(saved.unit));

        order = 0;
        group = fusion->order;
        for (row = 0; row < fusion->orderCount; row++, group++) {
            if (group->count > 0) {
                const u8 *unit = fusion->order[row].unit;
                s32 pos = order;
                s32 member = 0;
                do {
                    frmUnitWork->unit[*unit].order = order + member;
                    pos++;
                    unit++;
                } while (++member < group->count);
                order = pos;
            }
        }
        btlUpdatePartyOrder();
        btlRestoreActOrder();
        btlOrderMenuBuildListArg1(0);
        return 1;
    }
    if (menuGetCursorRepeat() == 0) {
        s32 initial = *cursor;
        while (btlFormationSwapDown(index, cursor, 0)) {
            index = *cursor + 1;
            *cursor = index;
        }
        if (initial != *cursor) {
            sndPlaySe(0, 2);
        }
    }
    return 0;
}
#else
INCLUDE_ASM(btlFormationMoveDown);
#endif

INCLUDE_ASM(btlFusionCheckAnyReady);
INCLUDE_ASM(btlFusionSetGroup);
INCLUDE_ASM(btlFusionSetGroupProc);

#ifdef NON_MATCHING
/* register allocation, branch scheduling and float literal pools (593 words differ) */
u32 btlOrderHelpDrawFusionCond(btlOrderHelpFusionCond_t *win)
{
    s32 offsets[6];
    frmCmdArgs_t args;
    s32 fade = (btlFusionCondWork->helpX * 100 + 43500) / 440;
    s32 cursor;
    s16 x, y;
    u32 opacity, frame, color, alpha, white;
    f32 top, height, labelV;
    s16 divider, gridY;
    u32 grid;
    s32 i;
    s16 orderX, rowBase;
    s32 labelX;
    u32 fusionAlpha, firstFusion, secondFusion;
    s8 *order;

    __builtin_memcpy(offsets, btlCmdMenuSkillTable, sizeof(offsets));
    cursor = btlOrderMenuGetCursor(0);
    x = btlFusionCondWork->helpX;
    y = btlFusionCondWork->helpY;
    opacity = (u32)(fade * 230 / 100) << 24;
    color = opacity | 0x3C38D7;
    frame = opacity | 0x1E1AB9;
    menuDrawRect(33, x, y, 432, 18, color, color, color, color);
    menuDrawFrame(32, x, y, 431, 17, frame);

    labelV = 32.0f;
    top = y + 2;
    height = 16.0f;
    alpha = (u32)(fade * 255 / 100) << 24;
    white = alpha | 0xFFFFFF;
    drawCmdCreateSprite(118, 31, white, 120.0f, labelV, labelV, height, x + 39, top);
    drawCmdCreateSprite(118, 31, white, labelV, 48.0f, labelV, height, x + 165, top);
    drawCmdCreateSprite(118, 31, white, 64.0f, 48.0f, 72.0f, height, x + 313, top);

    x = btlFusionCondWork->helpX;
    y = btlFusionCondWork->helpY + 19;
    menuDrawRect(33, x, y, 432, 90, opacity, opacity, opacity, opacity);
    menuDrawFrame(32, x, y, 431, 89, frame);
    divider = x + 265;
    menuDrawLine(32, divider, y, divider, y + 90, frame, frame);
    grid = alpha | 0x090838;
    gridY = y + 19;
    i = 0;
    do {
        menuDrawLine(32, x + 1, gridY, divider, gridY, grid, grid);
        i++;
        gridY += 17;
    } while (i != 4);

    orderX = btlFusionCondWork->helpX;
    rowBase = btlFusionCondWork->helpY - 46;
    btlCmdMenuPersonaClearRecs();
    fusionAlpha = (u32)(fade * 77 / 100) << 24;
    firstFusion = fusionAlpha | 0xFFFF0D;
    order = btlCmdMenuWork.order;
    secondFusion = fusionAlpha | 0x2A93FA;
    labelX = orderX - 5;

    for (i = 0; i != 5; i++, order++) {
        s8 unitIndex = *order;
        u8 index;
        frmUnit_t *unit;
        btlPartyRec_t *rec;
        char *name;
        char *cmdName;
        s32 allowed, group, member;
        btlFusionGroup_t *entry;
        u8 id;
        s16 labelLeft, textY;
        s32 rowY;

        if (unitIndex == -1)
            continue;
        index = unitIndex;
        unit = &frmUnitWork->unit[index];
        rec = btlGetUnitRec((s8)unit->index);
        name = btlGetUnitName(btlPartyRec[(s8)unit->index].gameRec.id);
        args.unit = unitIndex;
        args.mode = 0;
        args.skillTargetSide = 0;
        allowed = frmCheckUnitCmdAllowed(&args);
        id = unit->unit;
        entry = btlOrderHelpDrawFusionCondValueB->group;
        for (group = 0; group != 2; group++, entry++) {
            s16 count = entry->count;
            if (count <= 0)
                continue;
            if (entry->member[0] == id) {
                member = 0;
                goto groupFound;
            }
            {
                const u8 *members = sysGameWork.fusion.group[group].member + 1;
                for (member = 1; member != count; member++, members++) {
                    if (*members == id)
                        goto groupFound;
                }
            }
        }
        group = -1;
    groupFound:
        if (group != sysGameWork.fusion.sel) {
            u32 bg = alpha | 0x101160;
            labelLeft = labelX;
            textY = rowBase + 68;
            menuDrawRect(24, labelLeft + 8, textY, 15, 15, bg, bg, bg, bg);
            rowY = rowBase + 68;
            btlDrawSpriteEntry(i, 23, orderX + 3, rowY, alpha | 0x4548A0);
            color = white;
        } else {
            rowY = rowBase + 68;
            menuStartBarMoveInIfMovedProc(id);
            color = alpha | 0x27E072;
            btlDrawSpriteEntry(i, 23, orderX + 3, rowY, color);
            textY = rowBase + 68;
            labelLeft = labelX;
        }
        if (!allowed)
            color = alpha | 0x4B4B4B;
        fontDrawStr(name, labelLeft + 28, textY, 14, 14, 23, color, -1, 5);
        if (allowed)
            cmdName = btlGetUnitCmdName(unit->unit);
        else
            cmdName = btlGetMemberListName((s8)rec->gameRec.cmdMaskTableIndex + 19);
        fontDrawEventStr((u16 *)cmdName, orderX + 121, rowBase + 69, 14, 14, 23, color, 0x1101, 10);
        if (allowed) {
            frmUnit_t *cmdUnit = &frmUnitWork->unit[index];
            switch (cmdUnit->cmd) {
            case 1:
                drawSkillIcon(cmdUnit->skillId, 23, orderX + 101, rowY, color);
                break;
            case 0:
                btlDrawLabelFrame(btlFusionOrderCharIconTable[(u8)cmdUnit->unit], orderX + 101, rowY, 23, color);
                break;
            case 2:
                btlDrawItemIcon(cmdUnit->skillId, 29, orderX + 101, rowY, color);
                break;
            case 3:
                btlDrawLabelFrame(45, orderX + 101, rowY, 29, color);
                break;
            }
        }
        if (group < 0) {
            fontDrawStr(btlCmdMenuStrTable, labelLeft + 293, textY, 14, 14, 23, color, -1, 10);
        } else if (member == 0) {
            btlFusionGroup_t *fusion = &sysGameWork.fusion.group[group];
            s32 offset = offsets[fusion->count];
            u32 fusionColor;
            drawSkillIcon(fusion->skillId, 23, orderX + 268, rowBase + offset - 1, color);
            fontDrawStr(datGetName(14, fusion->skillId), labelLeft + 293, rowBase + offset - 1,
                        14, 14, 23, color, -1, 10);
            fusionColor = group == 0 ? firstFusion : secondFusion;
            menuDrawRect(33, labelLeft + 271, textY, 165, fusion->count * 17 - 1,
                         fusionColor, fusionColor, fusionColor, fusionColor);
        }
        rowBase += 17;
    }

    if (cursor > 0) {
        btlOrderGroup_t *group = sysGameWork.fusion.order;
        s32 rows = 0;
        for (i = 0; i != cursor; i++, group++)
            rows += group->count;
        menuDrawPanelBg(28, btlFusionCondWork->helpX + 3, btlFusionCondWork->helpY + rows * 17 + 22,
                        426, sysGameWork.fusion.order[i].count * 17 - 1, win->buf, 2);
        return menuUpdateCursorBlink(&win->buf);
    }
    menuDrawPanelBg(28, btlFusionCondWork->helpX + 3, btlFusionCondWork->helpY + 22,
                    426, sysGameWork.fusion.order[0].count * 17 - 1, win->buf, 2);
    return menuUpdateCursorBlink(&win->buf);
}
#else
INCLUDE_ASM(btlOrderHelpDrawFusionCond);
#endif

INCLUDE_ASM(btlFusionBuildOrder);
INCLUDE_ASM(btlFusionBuildOrderProc);

#ifdef NON_MATCHING
/* Fusion table base materialization, group scan strength reduction, and register scheduling (46 aligned words differ) */
void btlFusionOrderStart(void)
{
    btlFusionCondWork_t *work;
    s32 helpY = 46 * 65536;
    s32 helpTargetX = 5 * 65536;

    memset((u8 *)btlFusionCondWork + __builtin_offsetof(btlFusionCondWork_t, helpMove),
           0, sizeof(btlFusionCondWork->helpMove));
    work = btlFusionCondWork;
    work->helpMove.x = -435 * 65536;
    work->helpDstX = helpTargetX;
    work->helpMove.y = helpY;
    work->helpDstY = helpY;
    work->helpState = 1;
    work->helpDelay = 0;
    btlOrderMenuSaveOrder();
    btlOrderMenuInit();
    btlOrderMenuSetCursor(0);
    btlFusionOrderBuildGroups(&sysGameWork.fusion);
    btlRestoreActOrder();
    btlOrderMenuBuildListArg1(0);
}
#else
INCLUDE_ASM(btlFusionOrderStart);
#endif

void btlFusionOrderStartNop(void)
{
}

void sprObjCreatePreNop(void)
{
}

void btlFusionOrderStartNopB(void)
{
}

void btlFusionOrderStartNopC(void)
{
}

void btlFusionOrderStartNopD(void)
{
}

void btlFusionOrderStartNopE(void)
{
}

INCLUDE_ASM(btlVoiceIdPairsProcId62);

void btlFusionOrderStartNopEProc(s32 a1)
{
    sprObj_t *obj;
    s32 i;

    obj = fldCharaSprPool->obj;
    for (i = 0; i < fldCharaSprPool->count; i++) {
        obj->flags &= ~1;
        obj++;
    }
}

INCLUDE_ASM(sprObjCreate);

#ifdef NON_MATCHING
/* 12 of 13 words differ: retest */
sprObj_t *sprObjFree(s16 a1)
{
    sprObj_t *obj = &fldCharaSprPool->obj[a1];

    obj->flags = 0;
    return obj;
}
#else
INCLUDE_ASM(sprObjFree);
#endif

#ifdef NON_MATCHING
/* 8 of 7 words differ: retail keeps obj in v1 (lw v1,0(a0)) and returns it by move v0,v1 after the stores; gcc keeps it in v0 and loads flags via v0. Draft has (s32 *) return cast. Tried 2 shapes (result local, flags via result) */
s32 sprObjFuncTableSetId1(sprObjFuncTableWorkE_t *a1)
{
    sprObjFuncTablePtrE_t *result;
    u32 flags;

    result = a1->obj;
    flags = result->flags;
    result->flagsUnused[2] = 3;
    result->flags = flags | 4;
    return (s32)result;
}
#else
INCLUDE_ASM(sprObjFuncTableSetId1);
#endif

s32 sprObjFuncTableSetId2(sprObjFuncTableWorkE_t *a1)
{
    sprObj_t *obj = a1->obj;
    u32 flags = obj->flags;

    obj->sprObjCreateState = 0;
    obj->flags = flags | 4;
    return obj->flags;
}

INCLUDE_ASM(sprObjFuncTableSetId4);
INCLUDE_ASM(sprObjFuncTableProcId9);

void sprSetDrawMode(s32 mode)
{
    sprDrawMode = mode;
}

INCLUDE_ASM(btlDrawSceneProc);

void *sprGetDefaultAnim(void)
{
    return &sprDefaultAnim;
}

INCLUDE_ASM(btlDrawSprObj);
INCLUDE_ASM(sprObjSetAnimPreNopDraw);

void sprObjSetAnimPreNop(sprDrawArgs_t *args)
{
}

void sprObjSetAnimPreNopCalc(s32 a1)
{
    fldCharaSprPool->speed = (a1 < 2) ? a1 : 2;
}

INCLUDE_ASM(sprObjSetAnimPreNopSet);
INCLUDE_ASM(sprObjSetAnimPreNopSetB);
INCLUDE_ASM(sprObjSetAnimCalc);

#ifdef NON_MATCHING
/* 101 of 109 words differ: correct C; duplicated speed fallback (base speed twice) as retail; load/schedule order differs 101 words; sprAnimEntry read via u8 * (layout unknown) */
s32 sprObjSetAnim(s16 index, s32 a2, s32 a3)
{
    sprObj_t *obj = &fldCharaSprPool->obj[index];
    sprPool_t *pool;
    sprObj_t *base;
    u8 *entry;
    s32 flags;
    s32 off;
    s32 speed;
    s32 anim;
    s32 frames;
    u8 steps;

    if (index < 0) {
        return -2;
    }
    if (index >= fldCharaSprPool->count) {
        return -2;
    }
    flags = obj->flags;
    if (!(flags & 1)) {
        return -1;
    }
    entry = (u8 *)obj->sprAnimEntry;
    off = 4 * a2;
    if ((flags & 2) && a2 == obj->sprAnimEntryIndex && !obj->sprObjCreateState) {
        if (obj->frame < *(u16 *)&entry[off] - 1) {
            obj->flags = (flags & ~0x14) | 0x10;
            return 0;
        }
    }
    pool = fldCharaSprPool;
    base = &pool->obj[obj->id];
    obj->sprObjCreateState = 1;
    obj->timer = 0;
    obj->fade = 4096;
    obj->bright = 4096;
    anim = *(s16 *)&entry[off + 2];
    speed = base->speed;
    obj->flags = (flags & ~0x806) | 0x802;
    frames = entry[anim + 2];
    if (speed == 255) {
        speed = base->baseSpeed;
        if (!speed) {
            speed = pool->speed;
        }
    }
    steps = 0;
    if (frames / speed >= 0) {
        s32 speedB = base->speed;

        if (speedB == 255) {
            speedB = base->baseSpeed;
            if (!speedB) {
                speedB = pool->speed;
            }
        }
        steps = frames / speedB;
    }
    obj->counter = steps;
    obj->prio = a3;
    obj->frameFunc = entry[anim + 3];
    obj->sprAnimEntryIndex = a2;
    obj->frame = 0;
    return 0;
}
#else
INCLUDE_ASM(sprObjSetAnim);
#endif

INCLUDE_ASM(sprPoolUpdateObjs);

#ifdef NON_MATCHING
/* 38 of 63 words differ: register allocation of frame address chain; sprObj_t *o = &pool->obj[id] tried */
s32 sprObjFuncTableUpdateId0(sprObjFuncTableWorkE_t *a1)
{
    sprObj_t *obj = a1->obj;
    sprPool_t *pool;
    sprAnimEntry_t *anim;
    u8 *frame;
    s32 id;
    s32 dur;
    s32 speed;
    s32 n;
    sprObj_t *o;

    n = 1;
    obj->frame++;
    pool = fldCharaSprPool;
    obj->flags &= ~0x10;
    obj = a1->obj;
    id = obj->id;
    anim = obj->sprAnimEntry;
    frame = (u8 *)anim + anim[obj->sprAnimEntryIndex].frameOffset + obj->frame * 8;
    a1->frameEntry = frame;
    dur = frame[2];
    o = &pool->obj[id];
    speed = o->speed;
    if (speed == 255) {
        speed = o->baseSpeed;
        if (!speed) speed = pool->speed;
    }
    if (dur / speed > 0) {
        speed = o->speed;
        if (speed == 255) {
            speed = o->baseSpeed;
            if (!speed) speed = pool->speed;
        }
        n = dur / speed;
    }
    obj->counter = n;
    a1->obj->sprObjCreateState = 1;
    return 1;
}
#else
INCLUDE_ASM(sprObjFuncTableUpdateId0);
#endif

#ifdef NON_MATCHING
/* 44 of 55 words differ: retest */
s32 sprObjFuncTableProcId3(sprObjFuncTableWorkE_t *a1)
{
    sprObj_t *obj;
    sprPool_t *pool;
    sprObj_t *rec;
    u8 *frame;
    s32 speed;
    s32 base;
    s32 v;
    s32 count = 1;

    a1->obj->frame = 0;
    obj = a1->obj;
    pool = fldCharaSprPool;
    frame = (u8 *)obj->sprAnimEntry + obj->sprAnimEntry[obj->sprAnimEntryIndex].frameOffset;
    rec = &pool->obj[obj->id];
    a1->frameEntry = frame;
    speed = rec->speed;
    v = frame[2];
    base = speed;
    if (speed == 255) {
        base = rec->baseSpeed;
        if (!rec->baseSpeed) {
            base = pool->speed;
        }
    }
    if (v / base > 0) {
        base = rec->speed;
        if (speed == 255) {
            base = rec->baseSpeed;
            if (!rec->baseSpeed) {
                base = pool->speed;
            }
        }
        count = v / base;
    }
    obj->counter = count;
    a1->obj->sprObjCreateState = 1;
    return 1;
}
#else
INCLUDE_ASM(sprObjFuncTableProcId3);
#endif

void sprObjFuncTableProcId8(sprObjFuncTableWorkE_t *work)
{
    sprObj_t *obj = work->obj;
    s32 fade = (u16)obj->fade - 0x400;

    obj->fade = fade;
    if (((s32)((u32)fade << 16) >> 16) < 0) {
        obj->sprObjCreateState = 3;
        obj->flags = (obj->flags & ~2) | 4;
    } else {
        obj->sprObjCreateState = 1;
    }
}

INCLUDE_ASM(sprPoolInitProc);
INCLUDE_ASM(sprPoolInit);
INCLUDE_ASM(btlDrawSprObjs);

#ifdef NON_MATCHING
/* 34 aligned diffs: pool reloads, saved temporaries and aggregate-copy scheduling */
s32 btlDrawSprObjsProc(s16 index)
{
    s32 srcOffset = index * (s32)sizeof(sprObj_t);
    sprPool_t *pool = fldCharaSprPool;
    sprObj_t *dst = pool->obj;
    sprObj_t *src = (sprObj_t *)((u8 *)dst + srcOffset);
    sprAnimEntry_t *entry = src->sprAnimEntry;
    const sprVramPos_t *tex = &src->tex;
    const sprVramPos_t *clut = &src->clut;
    u16 *anim = src->anim;
    s32 count = pool->count;
    s32 i;
    sprObj_t *base;
    s32 dstOffset;
    s16 id;

    for (i = 0; i < count; i++, dst++) {
        if (!(dst->flags & 1)) {
            break;
        }
    }
    dst->scale = dst->baseScale = 4096;
    dst->tintB = 128;
    dst->colorB = 128;
    dst->tintG = 128;
    dst->colorG = 128;
    dst->tintR = 128;
    dst->colorR = 128;
    dst->speed = -1;
    dst->id = i;
    dst->funcIndex = 0;
    dst->sprObjCreateState = 0;
    dst->x = 0;
    dst->y = 0;
    dst->counter = 0;
    dst->frameFunc = 0;
    dst->frame = 0;
    dst->sprAnimEntryIndex = 0;
    dst->flags = 5;
    *anim &= 0x7fff;
    dst->sprAnimEntry = entry;
    dst->anim = anim;
    dst->tex = *tex;
    dst->clut = *clut;
    dst->slot = 0;
    dst->sprFlag = 0;
    dst->sprObjCreateFlag = 0;
    dst->pad_13[0] = 0;
    dst->animEnabled = 0;
    dst->baseSpeed = 0;
    dst->timer = 0;
    dst->pictureAttr = 0;

    pool = fldCharaSprPool;
    count = pool->count;
    if (count > 0) {
        sprObj_t *scan = pool->obj;
        u32 scanned = 0;
        do {
            ++scanned;
            if (scan != dst && (scan->flags & 1) && scan->anim == dst->anim) {
                goto clearSharedFlag;
            }
            ++scan;
        } while (scanned != (u32)count);
        pool = fldCharaSprPool;
    }
copySprite:
    id = dst->id;
    base = pool->obj;
    src = (sprObj_t *)((u8 *)base + srcOffset);
    dstOffset = id * (s32)sizeof(sprObj_t);
    dst->sprObjCreateValueH = 0;
    dst->hookArg = 0;
    *(sprObj_t *)((u8 *)base + dstOffset) = *src;
    ((sprObj_t *)((u8 *)fldCharaSprPool->obj + dstOffset))->id = id;
    return id;

clearSharedFlag:
    *anim &= 0x7fff;
    pool = fldCharaSprPool;
    goto copySprite;
}
#else
INCLUDE_ASM(btlDrawSprObjsProc);
#endif

INCLUDE_ASM(sprObjFuncTableUpdateId6);
INCLUDE_ASM(sprObjFuncTableUpdateId10);
INCLUDE_ASM(sprObjFuncTableInitId11);
INCLUDE_ASM(sprObjFuncTableUpdateId12);
INCLUDE_ASM(sprObjFuncTableUpdateId13);
INCLUDE_ASM(sprObjFuncTableUpdateId14);

void sprObjFuncTableProcId15(sprObjFuncTableWorkE_t *work)
{
    sprObj_t *obj = work->obj;
    sprAnimFrame_t *frames = sprGetAnimFrames(obj);
    const sprAnimFrame_t *cursor = frames;
    u32 index = 0;
    sprPool_t *pool;
    sprObj_t *sprite;
    u32 action = frames->attributes[0] >> 4;

    while (action != 14) {
        if (action == 1 || action == 4) {
            obj->frame = 0;
            obj = work->obj;
            pool = fldCharaSprPool;
            frames = sprGetAnimFrames(obj);
            sprite = &pool->obj[obj->id];
            work->animFrame = frames;
            sprSetFrameCounter(obj, pool, sprite, frames->duration);
            work->obj->sprObjCreateState = 1;
            return;
        }
        ++cursor;
        ++index;
        action = cursor->attributes[0] >> 4;
    }

    obj->frame = index;
    obj = work->obj;
    obj->frame++;
    pool = fldCharaSprPool;
    obj->flags &= ~0x10;
    obj = work->obj;
    frames = sprGetAnimFrames(obj) + obj->frame;
    sprite = &pool->obj[obj->id];
    work->animFrame = frames;
    sprSetFrameCounter(obj, pool, sprite, frames->duration);
    work->obj->sprObjCreateState = 1;
}

INCLUDE_ASM(utlPoolInit);
INCLUDE_ASM(utlPoolAlloc);
INCLUDE_ASM(utlPoolUpdate);
INCLUDE_ASM(utlPoolCount);

void fldObjShadowsInit(fldObjShadowTable_t *table, s32 count, s32 buf0, s32 buf1)
{
    fldObjShadow_t *rec;
    s32 i;

    fldObjShadows = table;
    rec = table->rec;
    table->buf[0] = buf0;
    table->buf[1] = buf1;
    table->count = count;
    for (i = 0; i < count; i++, rec++) {
        rec->flags = 0;
    }
}

#ifdef NON_MATCHING
/* 99 of 120 words differ: retest */
s32 fldObjShadowAdd(s32 a1, s32 a2)
{
    fldObjShadow_t *rec = fldObjShadows->rec;
    fldObjShadow_t *p_buf;
    s16 idx;
    s32 i;
    s16 ang;
    s16 vec[3];
    efcField06Particle_t mat;

    for (idx = 0; idx < fldObjShadows->count; idx++) {
        if (!(rec->flags & 1)) {
            break;
        }
        rec++;
    }
    rec->flags = 33;
    p_buf = (fldObjShadow_t *)&rec->bufC;
    rec->shade = 128;
    rec->value = a1;
    rec->valueC = 0;
    rec->pos.vx = 0;
    rec->pos.vy = 0;
    rec->pos.vz = 0;
    PushMatrix();
    vec[2] = a2;
    vec[0] = 0;
    vec[1] = 0;
    if (a1 > 0) {
        ang = 0;
        for (i = 0; i != a1; i++) {
            *(s32 *)&mat.rec44P4 = 4096;
            *(s32 *)&mat.valueB = 0;
            *(s32 *)&mat.valueD = 4096;
            *(s32 *)&mat.valueF = 0;
            *(s32 *)&mat.valueH = 4096;
            memset(&mat.pos, 0, 12);
            SetRotMatrixY(ang, (s32 *)&mat.rec44P4);
            ApplyMatrixSV(&mat, vec, (efcAsteroidBombShard_t *)p_buf);
            p_buf = (fldObjShadow_t *)((u8 *)p_buf + 8);
            ang += 4096 / a1;
        }
    }
    PopMatrix();
    return idx;
}
#else
INCLUDE_ASM(fldObjShadowAdd);
#endif

void fldObjShadowSetFlags(s16 index, s16 flags)
{
    fldObjShadow_t *rec;

    rec = fldObjShadows->rec;
    rec[index].flags |= flags;
}

INCLUDE_ASM(fldObjShadowClearFlags);

void fldObjShadowReset(s16 index)
{
    fldObjShadows->rec[index].flags = 0;
}

void fldObjShadowSetParam(s16 index, s32 *value, s32 slot)
{
    fldObjShadow_t *rec = &fldObjShadows->rec[index];

    rec->param[slot] = value;
    rec->flags |= 4;
}

INCLUDE_ASM(cmbUpdateSpritesSet);
INCLUDE_ASM(fldObjShadowSetPosSet);

void fldObjShadowSetPos(s16 a1, SVECTOR *a2)
{
    fldObjShadows->rec[a1].pos = *a2;
}
