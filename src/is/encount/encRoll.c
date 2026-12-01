#include "common.h"
#include "encount/encRoll.h"
#include "field/fldQuest.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"
#include "title/ttlScreen.h"

INCLUDE_ASM(encRollSet);

#ifdef NON_MATCHING
/* 67 of 134 words differ: retest */
s32 encGetAreaSet(s32 a1, s32 index, s32 a3)
{
    u32 roll = sysRand() % 25600;
    encAreaEntry_t *e;
    fldGetQuestDataWork_t *quest;
    s32 i;

    if (fldLocation.sysBattleArea < 80) {
        encForceSet = -1;
        encForceGroup = -1;
    }
    e = &encAreaTable[index];
    encAreaSetWork.rate = e->rate;
    encAreaSetWork.flagA = (e->flag & 0xF) | (e->flagAHi << 4);
    encAreaSetWork.flagB = ((e->flag << 4) & 0xF00) | e->flagBLo;
    encAreaSetWork.set[0] = e->set[0];
    encAreaSetWork.set[1] = e->set[1];
    encAreaSetWork.set[2] = e->set[2];
    encAreaSetWork.set[3] = e->set[3];
    if (fldLocation.sndEventSoundOn) {
        quest = fldGetQuestData();
        encAreaSetWork.rate = quest->rate;
        if (!quest->battleArea) {
            encAreaSetWork.rate = 0;
        }
    }
    if (a3 != -1) {
        return encAreaSetWork.set[a3];
    }
    if (encRateTable[encAreaSetWork.rate] / 10 * a1 * a1 < roll) {
        return -1;
    }
    i = (sysGameWork.flags[encAreaSetWork.flagB / 32] & (1 << (encAreaSetWork.flagB & 31))) ? 2 : 0;
    i |= (sysGameWork.flags[encAreaSetWork.flagA / 32] & (1 << (encAreaSetWork.flagA & 31))) != 0;
    return encAreaSetWork.set[i];
}
#else
INCLUDE_ASM(encGetAreaSet);
#endif

INCLUDE_ASM(encRollEncounter);
INCLUDE_ASM(encGetArea);
INCLUDE_ASM(encGetSet);
INCLUDE_ASM(encGetFormation);
INCLUDE_ASM(encGetGroup);
INCLUDE_ASM(encGetGroupGet);
INCLUDE_ASM(btlEcmGetFormationRec);
INCLUDE_ASM(fldSetBattleFieldId);
INCLUDE_ASM(btlGetFieldId);
INCLUDE_ASM(encCheckStep);
INCLUDE_ASM(btlInitLoadDisp);
INCLUDE_ASM(btlDrawLoadFrameDraw);
INCLUDE_ASM(btlDrawLoadFrame);
INCLUDE_ASM(btlExitLoadMap);
