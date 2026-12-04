#include "common.h"
#include "battle/btlPreload.h"
#include "encount/encRoll.h"
#include "facility/fclVelvetRoom.h"
#include "field/fldQuest.h"
#include "quest/qstDraw.h"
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

s32 encRollEncounter(s32 kind)
{
    u32 index = 0;
    u8 set;
    u8 rate;
    s32 count;
    u32 baseRate;
    s32 scale;
    u32 scaledRate;

    if ((u32)(fldLocation.sysModePrev + 2) >= 2 && !(sysGameWork.flags[24] & 0x400)) {
        goto done;
    }
    encGetAreaSet(fldLocation.encCount / 512, fldLocation.sysBattleArea, fldLocation.encAreaSetIndex);
    if (fldLocation.encAreaSetIndex != -1) {
        set = encAreaSetWork.set[fldLocation.encAreaSetIndex];
    } else {
        s32 flagA = encAreaSetWork.flagA;
        s32 flagB = encAreaSetWork.flagB;
        u32 bitsA = sysGameWork.flags[flagA / 32];
        u32 bitsB = sysGameWork.flags[flagB / 32];
        u32 testA = bitsA & (1U << (flagA & 31));
        u32 testB = bitsB & (1U << (flagB & 31));
        set = encAreaSetWork.set[(testB ? 2 : 0) | (testA != 0)];
    }
    if (!set) {
        goto zero;
    }
    rate = encAreaSetWork.rate;
    if (!rate) {
        goto zero;
    }
    count = fldLocation.encCount;
    if (!count) {
        goto zero;
    }
    baseRate = encRateTable[rate] / 10;
    scale = count / 512;
    scaledRate = baseRate * (scale * scale);
    if ((u8)(rate - 7) < 2) {
        goto max;
    }
    index = scaledRate * 100 / (25600 / baseRate);
    if (index != 0) {
        index = index / 25 + 1;
    }
    if (index < 5) {
        goto done;
    }
max:
    index = 4;
    goto done;
zero:
    index = 0;
done:
    return encRollEncounterTable[index] | ((u32)kind << 24);
}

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
