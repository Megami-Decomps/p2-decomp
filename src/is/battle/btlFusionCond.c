#include "common.h"
#include "battle/btlAct.h"
#include "battle/btlBgTable22.h"
#include "battle/btlFusionCond.h"
#include "battle/btlMain.h"
#include "battle/btlText.h"
#include "casino/bngBingo.h"
#include "facility/fclPersona.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldQuest.h"
#include "section/bss_0001.h"

INCLUDE_ASM(btlFusionCondInitLayout);
INCLUDE_ASM(btlCheckAnyFusionSpellKnownGet);
INCLUDE_ASM(btlCheckAnyFusionSpellKnown);

void btlCloseFusionCondText(void)
{
    btlCloseTextWork(btlFusionCondCur);
}

void btlCloseFusionCondTextSet(void)
{
    btlFusionCondCur->flags |= 1u;
}

INCLUDE_ASM(btlCloseFusionCondTextGet);

void btlFusionCondInitListSet(u16 a1)
{
    btlFusionCondCur->value = a1;
}

s32 btlCloseFusionCondTextProc(void)
{
    return btlCloseTextWork(btlFusionCondCur->obj);
}

INCLUDE_ASM(btlCloseFusionCondTextProcB);
INCLUDE_ASM(btlFusionCondUpdatePreviewProc);
INCLUDE_ASM(btlFusionCondPreviewOn);
INCLUDE_ASM(btlFusionCondUpdatePreviewProcB);
INCLUDE_ASM(btlFusionCondPreviewSetAlpha);
INCLUDE_ASM(btlFusionBuildSpellListProc);
INCLUDE_ASM(btlFusionBuildSpellList);

#ifdef NON_MATCHING
/* Recipe address setup, branch layout and loop register allocation differ (137 words; same size) */
void btlFusionCondInitProc(s16 index)
{
    btlFusionPart_t *part = btlFusionSpellTable[index - 256].part;
    btlFusionCondSpellList_t list;
    btlCloseFusionCondTextWork_t *text;
    s32 row = 0;

    btlFusionBuildSpellList(index, &list);
    btlFusionCondCur->flags4 |= 5;
    if (list.flags & 1) {
        btlFusionCondCur->spellName = btlGetMemberListName(0x83);
    } else {
        btlFusionCondCur->spellName = datGetSkillMesName(index);
    }
    btlFusionCondCur->flagsD |= 5;
    if (list.flags & 1) {
        btlFusionCondCur->memberListName = btlGetMemberListName(0x85);
    } else {
        btlFusionCondCur->memberListName = btlGetMemberListName(0x2D + ((sysGameWork.fusionSpellKnown[index - 256] >> 1) & 3));
    }
    text = btlFusionCondCur->valueG;
    if (!part->skill) {
        btlFusionCondCur->flagsC |= 0x100;
    } else {
        do {
            s32 more = row < 4 && part[1].skill;
            text = btlCloseFusionCondTextProcB(part, row, text, 1, more, &list.flags);
            part++;
        } while (++row < 5 && part->skill);
        btlFusionCondCur->valueG[row - 1].flagsC |= 0x100;
    }
    if (row < 5) {
        do {
            text = btlCloseFusionCondTextProcB(part, row, text, 0, 0, &list.flags);
        } while (++row != 5);
    }
}
#else
INCLUDE_ASM(btlFusionCondInitProc);
#endif

INCLUDE_ASM(btlFusionCondInitProcB);
INCLUDE_ASM(btlFusionCondInitProcC);
INCLUDE_ASM(btlFusionCondInit);

void btlFusionBuildSpellListThunk(s16 a1, btlFusionCondSpellList_t *a2)
{
    btlFusionBuildSpellList(a1, a2);
}

INCLUDE_ASM(btlFusionCondBuildList);
