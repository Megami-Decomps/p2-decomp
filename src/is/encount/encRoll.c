#include "common.h"
#include "encount/encRoll.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldQuest.h"
#include "section/bss_0001.h"
#include "title/ttlScreen.h"

INCLUDE_ASM(encRollSet);

#ifdef NON_MATCHING
/* 50 real diffs: store scheduling and shared return path */
s32 encGetAreaSet(s32 a1, s32 index, s32 a3)
{
    u32 roll = sysRand() % 25600;
    encAreaEntry_t *e;
    fldGetQuestDataWork_t *quest;
    s32 flags, flagA, flagB;
    u32 bitsA, bitsB, testA, testB;
    const u8 *set;

    if (fldLocation.sysBattleArea < 80) {
        encForceSet = -1;
        encForceGroup = -1;
    }
    e = &encAreaTable[index];
    flags = e->flag;
    encAreaSetWork.rate = e->rate;
    encAreaSetWork.flagA = (flags & 0xF) | (e->flagAHi << 4);
    encAreaSetWork.flagB = ((flags << 4) & 0xF00) | e->flagBLo;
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
        set = &encAreaSetWork.set[a3];
    } else {
        u32 rate = encRateTable[encAreaSetWork.rate] / 10;
        u32 scale = (u32)a1 * a1;
        if (rate * scale < roll) {
            return -1;
        }
        flagA = encAreaSetWork.flagA;
        flagB = encAreaSetWork.flagB;
        bitsA = sysGameWork.flags[flagA / 32];
        bitsB = sysGameWork.flags[flagB / 32];
        testA = bitsA & (1U << (flagA & 31));
        testB = bitsB & (1U << (flagB & 31));
        set = &encAreaSetWork.set[(testB ? 2 : 0) | (testA != 0)];
    }
    return *set;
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
