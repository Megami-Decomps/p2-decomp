#include "common.h"
#include "battle/btlAct.h"
#include "battle/btlAttack.h"
#include "battle/btlCamera.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlMain.h"
#include "battle/btlMenuOp.h"
#include "battle/btlOrder.h"
#include "battle/btlPreload.h"
#include "battle/btlText.h"
#include "battle/frmForm.h"
#include "effect/efcOhm.h"
#include "field/fldAutoMap.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"

static inline btlActRecoverHpSpWork_t *btlNextSeqCmd(btlActRecoverHpSpWork_t *cmd)
{
    u8 *bytes = (u8 *)cmd;
    s32 size = cmd->seqValue;
    return (btlActRecoverHpSpWork_t *)(bytes + size + 2);
}
static inline s32 btlHasSeqOpcode(const u8 *entries, s32 opcode)
{
    u8 entry;
    u8 key = opcode;
    for (; (entry = *entries) != 255; entries++) {
        if (entry == key) {
            return 1;
        }
    }
    return 0;
}

void btlUpdateSeq(void)
{
    s32 duration;
    btlUnitWork_t *work;

    if (!(btlUnitWork->flags & 1)) {
        return;
    }

    duration = 75;
    if (!btlCheckEffectSkip()) {
        duration = 30;
        if (btlCheckEffectSkipStub()) {
            duration = 75;
        }
    }
    work = btlUnitWork;
    if (work->work8E8B104P14B != work->work8E8B104P14) {
        do {
            s32 opcode;

            btlUpdateSeqSet(&work->work8E8B104P14B);
            opcode = btlUnitWork->work8E8B104P14B->seqCmdTableIndex;
            if (btlHasSeqOpcode(btlSeqFirstCmds, opcode) && btlSeqCmdTable[opcode]() != 1) {
                goto secondPass;
            }
            {
                btlUnitWork_t *current = btlUnitWork;
                btlActRecoverHpSpWork_t *next = btlNextSeqCmd(current->work8E8B104P14B);
                work = current;
                current->work8E8B104P14B = next;
            }
        } while (work->work8E8B104P14B != work->work8E8B104P14);
    }

secondPass:
    btlClearSeqFlags();
    work = btlUnitWork;
    if (work->work8E8B104P14 != work->work8E8B104P14C) {
        do {
            const u8 *entry;
            u8 cmd;
            s32 opcode;

            btlUpdateSeqSet(&work->work8E8B104P14C);
            u8 key;
            entry = btlSeqCmds;
            opcode = btlUnitWork->work8E8B104P14C->seqCmdTableIndex;
            key = opcode;
            for (; (cmd = *entry) != 255; entry++) {
                if (cmd == key) {
                    if (btlSeqCmdTable[opcode]() != 1) {
                        goto finish;
                    }
                    break;
                }
            }
            {
                btlUnitWork_t *current = btlUnitWork;
                btlActRecoverHpSpWork_t *next = btlNextSeqCmd(current->work8E8B104P14C);
                work = current;
                current->work8E8B104P14C = next;
            }
        } while ((u32)work->work8E8B104P14 != (u32)work->work8E8B104P14C);
    }

finish:
    btlClearSeqFlags();
    if (btlInfoBarTimer[0] != 0) {
        if (++btlInfoBarTimer[0] >= duration) {
            btlInfoBarHide();
            btlInfoBarTimer[0] = 0;
        }
    }
}

s32 btlCheckInfoBarTimer(void)
{
    return btlInfoBarTimer[0] != 0;
}

void btlCheckInfoBarTimerNop(void)
{
}

INCLUDE_ASM(btlDebugInit);
INCLUDE_ASM(btlDebugUpdate);

void btlDebugUpdateNop(void)
{
}

INCLUDE_ASM(btlGetSkillTargetSide);

s32 btlGetForcedTarget(void)
{
    return -1;
}

s32 btlUnitFilter(s8 unit)
{
    return 0;
}

INCLUDE_ASM(btlCheckFilteredUnits);
INCLUDE_ASM(btlGetCursorMemory);
INCLUDE_ASM(btlSetCursorMemory);
INCLUDE_ASM(btlShowMesWait);
INCLUDE_ASM(btlClearCursorMemory);
INCLUDE_ASM(btlSelectTarget);
INCLUDE_ASM(btlMenuInit);
INCLUDE_ASM(btlMenuUpdate);
INCLUDE_ASM(btlMenuOpen);
INCLUDE_ASM(btlMenuOp_MoveVert);
INCLUDE_ASM(btlMenuOp_MoveHorz);
INCLUDE_ASM(btlMenuOp_CloseOnCheck);
INCLUDE_ASM(btlMenuOp_Back);
INCLUDE_ASM(btlMenuOp_OpenOnKey);
INCLUDE_ASM(btlMenuOp_OpenOnValue);
INCLUDE_ASM(btlMenuOp_CloseOnKey);
INCLUDE_ASM(btlMenuOp_CloseOnValue);
INCLUDE_ASM(btlSetEscapeMes);
INCLUDE_ASM(btlRollEscape);
INCLUDE_ASM(btlStartEscape);

s32 btlCheckEscapeDone(void)
{
    return btlEscapeDone;
}

void btlCheckEscapeDoneNop(void)
{
}

INCLUDE_ASM(btlPlayEscape);
INCLUDE_ASM(btlUpdateEscape);

s16 *btlGetEscapeMes(void)
{
    return &btlEscapeMes;
}

INCLUDE_ASM(btlFusionInitList);
INCLUDE_ASM(btlFusionUpdateList);
INCLUDE_ASM(btlFusionDecideList);
INCLUDE_ASM(btlFusionInitTarget);
INCLUDE_ASM(btlFusionUpdateTarget);
INCLUDE_ASM(btlFusionDecideTarget);
INCLUDE_ASM(btlFusionReleaseGroup);
INCLUDE_ASM(btlFusionReleaseMembers);

void btlResetCmdWindowSel(void)
{
    btlCmdWindowSel = 0;
}

void btlResetCmdWindowSelNop(void)
{
}

INCLUDE_ASM(btlCountPartyFlag);

void btlCountPartyFlagNop(void)
{
}

INCLUDE_ASM(btlRefreshCmdWindowCursor);

void btlRefreshCmdWindowCursorNop(void)
{
}

INCLUDE_ASM(btlCheckPartyCmd);

s32 btlShowMesWaitCb(s32 id)
{
  btlShowMesWait(id);
  return 0;
}

s32 btlCheckContactEnabled(void)
{
    frmUnit_t *unit = frmUnitWork->unit;
    frmCmdArgs_t args;
    s32 result;
    s32 i;

    for (i = 0; i < frmUnitWork->count; i++, unit++) {
        if ((unit->unitsFlags & 0x1F) == 3) {
            args.unit = i;
            args.mode = 4;
            args.skillTargetSide = 0;
            if (frmCheckUnitCmdAllowed(&args) == 1) {
                break;
            }
        }
    }
    result = i < frmUnitWork->count;
    if (fldLocation.sysBattleArea != 41 && btlCheckNoEscapeArea() == 1) {
        return 0;
    }
    return result;
}

INCLUDE_ASM(btlCmdCheck_Contact);
INCLUDE_ASM(btlCmdCheck_Escape);
INCLUDE_ASM(btlCheckEscapeEnabled);

s32 btlCmdCheck_Always(void)
{
    return 1;
}

INCLUDE_ASM(btlInitCmdWindow);

s32 btlShowCmdWindow(void)
{
    return btlLinkTextWork(btlCmdWindow->obj);
}

INCLUDE_ASM(btlSetCmdWindowCursor);
