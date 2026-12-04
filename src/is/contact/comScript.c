#include "common.h"
#include "battle/btlBg.h"
#include "battle/btlPreload.h"
#include "battle/frmForm.h"
#include "contact/comCmd.h"
#include "contact/comScript.h"
#include "contact/comUnitLists.h"
#include "contact/emtEmotion.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "system/sysMain.h"

INCLUDE_ASM(comInitForBattle);
INCLUDE_ASM(comUpdateFrame);
INCLUDE_ASM(btlUpdateFrameProcC);
INCLUDE_ASM(comInit);

void j_comAddScriptLoadEntry(void)
{
    comAddScriptLoadEntry();
}

INCLUDE_ASM(btlPlayIntroProcC);

char *j_comInitScriptLoad(void)
{
    return comInitScriptLoad();
}

void comInitNop(void)
{
}

void j_comSetSpriteFlag(void)
{
    comSetSpriteFlag();
}

INCLUDE_ASM(comStartScriptTask);
INCLUDE_ASM(comUpdateScriptTask);
INCLUDE_ASM(comSetFrameRate);

void comResetScene(void)
{
    switch (comCmdWork.comCmdTargetBuf) {
    case 1:
    case 2:
    case 3:
    case 4: {
        u8 count;
        u8 units[15];
        const u8 *entry;
        s32 i;

        comResetSpriteAnims();
        emtMoveCamera(NULL, 1024, 16);
        entry = units;
        btlBgFreeEffectProcB(4096, 4096, 4096, 128);
        comGetTargetUnits(-1, &count, units);
        for (i = 0; i < (s8)count; i++, entry++) {
            comResetUnitAnimProcB((s8)*entry, 4096, 32, NULL);
            comResetUnitAnimProc((s8)*entry, 32, NULL);
        }
        emtFreeSpots(32);
    }
    /* fall through */
    case 5:
    case 7:
        comResetSpriteAnims();
        comResetSceneRun();
        break;
    }
    sndStreamFadeVolume(32768, 8, 0);
    comClearLoadQueue();
    comResetSpriteSlots();
    comClearPlayerAnimWork();
    comClearUnitMoves();
    comClearSpriteWork();
    comInitScriptLoadQueue();
    emtClearTaskPool();
    comClearSelWin_0();
    frmRollUnitSpeedNopProc(1);
    frmSetUnitMapCells();
    comSetFrameRate(1);
    comCmd_ICONRESET();
    comCmd_ICONDSP();
}
