#include "common.h"
#include "battle/btlAct.h"
#include "battle/btlAttack.h"
#include "battle/btlBgm.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlMain.h"
#include "battle/btlMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "camp/cmpTop.h"
#include "dungeon/cmbMap.h"
#include "gte/gteMatrix.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/menuPartyStatus.h"
#include "menu/menuWin.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"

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
INCLUDE_ASM(itemGetPersonaStockMaxPreNopDraw);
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

INCLUDE_ASM(btlAllocWork);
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

void SetSprt(s32 a1)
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

void SetDrawOffset(s32 a1, s32 a2)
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

s32 ClearImage(s32 a1, s32 a2, s32 a3, s32 a4)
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
/* 43 of 191 words differ: first 0x248 bytes match; the final OR of the 16 state bytes schedules differently and is 2 words longer (tried dirs local s32/u8, result first/after [14]) */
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
    result = rep | trig | (sysPadCheckHeld(0x1) != 0);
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
INCLUDE_ASM(gteRotMatrixZfProc);
INCLUDE_ASM(btlCmdMenuResetTarget);
INCLUDE_ASM(btlCmdMenuAttackTargetMove);
INCLUDE_ASM(btlCmdMenuAttackTargetDecide);
INCLUDE_ASM(btlCmdMenuAttackTargetFirst);

void btlCmdMenuMemberDecide(void)
{
  frmUnitWork->unit[(u8)btlCmdMenuWork.order[btlCmdMenuWork.orderPos]].cmd = 3;
  btlSetCmdDecided();
}

#ifdef NON_MATCHING
/* 1 of 34 words differ: if flags&0x10 return -1; return 16 */
s32 btlCheckSkillBlocked(datSkill skillId)
{
    s32 v1 = (s16)skillId;
    if ((fldLocation.encGroupUnits[1] || btlCheckNoEscapeArea() == 1) && v1 == 78)
        return 16;
    if (btlValueWork[v1].flags & 0x10)
        return -1;
    return 16;
}
#else
INCLUDE_ASM(btlCheckSkillBlocked);
#endif

INCLUDE_ASM(btlCheckSkillUsable);
INCLUDE_ASM(func_088ED988);
INCLUDE_ASM(btlSaveSkillCursor);

void func_088EDA7C(u32 *a1, s16 a2)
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

#ifdef NON_MATCHING
/* 14 of 25 words differ: target addresses btlOrderMenuCount as 8(&btlOrderMenuCursor); header has separate externs so gcc uses two lui; layout/def order issue */
s32 btlOrderMenuCheckEnd(void)
{
    if (btlOrderMenuSwapSel != -1 || btlOrderMenuCursor[2] - 1 != btlOrderMenuCursor[0])
        return 0;
    btlMenuSetEnd();
    return 1;
}
#else
INCLUDE_ASM(btlOrderMenuCheckEnd);
#endif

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
INCLUDE_ASM(btlResultInit);

s32 menuStartBarMoveInIfMovedThunk(void)
{
    return menuStartBarMoveInIfMoved();
}

INCLUDE_ASM(btlResultFree);
INCLUDE_ASM(btlResultExpWinUpdateWait);
INCLUDE_ASM(btlResultExpWinUpdateClose);
INCLUDE_ASM(btlResultCalcExpBar);
INCLUDE_ASM(btlResultSetupExpBars);
INCLUDE_ASM(btlResultCountExp);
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
                                                  0.0f, 0.0f, 14.0f, 14.0f, spriteX, spriteY));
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
INCLUDE_ASM(btlResultStatWinDraw);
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
INCLUDE_ASM(btlOrderMenuDrawList);
INCLUDE_ASM(btlClearCmdMenuPersonaWorkProc);
INCLUDE_ASM(btlSavePartyStatsRun);

void func_088F5878(void)
{
}

INCLUDE_ASM(btlClearCmdMenuPersonaWorkProcB);
INCLUDE_ASM(btlClearCmdMenuPersonaWorkProcC);
INCLUDE_ASM(frmReviveUnitCalc);

void btlClearCmdMenuPersonaWork(void)
{
    btlCmdMenuPersonaWork = 0;
}

INCLUDE_ASM(btlOrderMenuDraw);

s32 func_088F66B4(saveKind_t kind)
{
    return btlOrderMenuDraw(kind, 0);
}

s32 func_088F66BC(drawCmd_t *a1)
{
    return btlOrderMenuDraw(a1, 1);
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
INCLUDE_ASM(btlOrderMenuUpdateIntro);
INCLUDE_ASM(btlOrderMenuIntroStartRun);
INCLUDE_ASM(cmpOrderUpdateRun);
INCLUDE_ASM(btlOrderMenuIntroStart);
INCLUDE_ASM(btlOrderMenuInitWork);
INCLUDE_ASM(btlCmdMenuRestoreSkillCursor);
INCLUDE_ASM(btlCmdMenuSkillDrawList);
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

INCLUDE_ASM(func_088F898C);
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
INCLUDE_ASM(btlFusionDrawCond);
INCLUDE_ASM(func_088FA5D4);

void func_088FA5DC(void)
{
    btlFusionDrawCond(1);
}

INCLUDE_ASM(btlFusionFindGroup);
INCLUDE_ASM(func_088FA66C);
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

INCLUDE_ASM(btlFormationSwapDown);
INCLUDE_ASM(btlFormationSwapUp);
INCLUDE_ASM(btlFormationMoveUp);
INCLUDE_ASM(btlFormationMoveDown);
INCLUDE_ASM(btlFusionCheckAnyReady);
INCLUDE_ASM(btlFusionSetGroup);
INCLUDE_ASM(btlFusionSetGroupProc);
INCLUDE_ASM(btlOrderHelpDrawFusionCond);
INCLUDE_ASM(btlFusionBuildOrder);
INCLUDE_ASM(btlFusionBuildOrderProc);
INCLUDE_ASM(btlFusionOrderStart);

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
s32 *sprObjFuncTableSetId1(sprObjFuncTableWorkE_t *a1)
{
    sprObj_t *result;
    u32 flags;

    result = a1->obj;
    flags = result->flags;
    result->sprObjCreateState = 3;
    result->flags = flags | 4;
    return (s32 *)result;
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

void sprSetDrawMode(s32 a1, s32 a2, s32 a3)
{
    sprDrawMode = a1;
}

INCLUDE_ASM(btlDrawSceneProc);

void *sprGetDefaultAnim(void)
{
    return &sprDefaultAnim;
}

INCLUDE_ASM(btlDrawSprObj);
INCLUDE_ASM(sprObjSetAnimPreNopDraw);

void sprObjSetAnimPreNop(void)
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
s32 sprObjSetAnim(s16 index, s32 a2, s16 a3)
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
    obj->pad_1b[0] = 0;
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

#ifdef NON_MATCHING
/* 2 of 16 words differ: retest */
s32 sprObjFuncTableProcId8(sprObjFuncTableWorkH_t *a1)
{
    sprObj_t *obj = a1->obj;
    s16 fade;

    fade = obj->fade - 0x400;
    obj->fade = fade;
    if (fade < 0) {
        obj->sprObjCreateState = 3;
        obj->flags = (obj->flags & ~2) | 4;
    } else {
        obj->sprObjCreateState = 1;
    }
}
#else
INCLUDE_ASM(sprObjFuncTableProcId8);
#endif

INCLUDE_ASM(sprPoolInitProc);
INCLUDE_ASM(sprPoolInit);
INCLUDE_ASM(btlDrawSprObjs);
INCLUDE_ASM(btlDrawSprObjsProc);
INCLUDE_ASM(sprObjFuncTableUpdateId6);
INCLUDE_ASM(sprObjFuncTableUpdateId10);
INCLUDE_ASM(sprObjFuncTableInitId11);
INCLUDE_ASM(sprObjFuncTableUpdateId12);
INCLUDE_ASM(sprObjFuncTableUpdateId13);
INCLUDE_ASM(sprObjFuncTableUpdateId14);
INCLUDE_ASM(sprObjFuncTableProcId15);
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
