#include "common.h"
#include "battle/btlMain.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/frmForm.h"
#include "effect/efcHolySword.h"
#include "effect/efcSealsRaid.h"
#include "field/fldQuest.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysBoot.h"

static inline sysGameRec_t *sysFindSetupMember(s16 id, sysGameRec_t *end)
{
    sysGameRec_t *member = sysGameWork.member;
    do {
        if (member->id == id)
            break;
        ++member;
    } while (member != end);
    return member;
}

INCLUDE_ASM(fldObjShadowSetPosDraw);
INCLUDE_ASM(btlClearEncounterProc);
INCLUDE_ASM(btlClearEncounter);
INCLUDE_ASM(btlSetEffectSeenProc);
INCLUDE_ASM(btlSetEffectSeenProcB);
INCLUDE_ASM(btlSetEffectSeen);

void j_btlClearEncounter(void)
{
    btlClearEncounter();
}

#ifdef NON_MATCHING
/* 56 aligned diffs: mode dispatch, persona scan scheduling and saved registers */
void sysSetupPartyStats(s32 mode)
{
    /* The cursor starts at the third pair's persona halfword; the first
       setup pass reads the unit IDs in the two preceding pairs. */
    enum {
        SETUP_PARTY_COUNT = 6,
        STOCK_COUNT = 10,
        INITIAL_UNIT = ((s32)__builtin_offsetof(sysGameResetUnitsData_t, statSetup[0].unit) -
                        (s32)__builtin_offsetof(sysGameResetUnitsData_t, statSetup[2].persona)) / (s32)sizeof(s16),
        ADDITIONAL_UNIT = -(s32)__builtin_offsetof(sysPartySetupEntry_t, persona) / (s32)sizeof(s16)
    };
    s32 flag = 1u << ((u32)mode & 31);
    s32 setupFlags = sysGameWork.setupPartyStatsFlags;
    const s16 *entry;
    sysGameRec_t *membersEnd;
    sysGameRec_t stats;

    if ((setupFlags & flag) != 0)
        return;
    membersEnd = &sysGameWork.member[SETUP_PARTY_COUNT];
    entry = sysSetupPartyStatsBuf;
    do {
        if (__builtin_expect(mode == 0, 0)) {
            s16 id = *(const s16 *)((u32)entry + INITIAL_UNIT * sizeof(s16));
            sysGameRec_t *member = sysFindSetupMember(id, membersEnd);
            member->flags |= 0x11;
        } else if (__builtin_expect(mode == 1, 0)) {
            sysGameRec_t *end = D_08C12A7C;
            sysGameRec_t *persona = sysGameWork.table;
            const s16 *check = sysSetupPartyStatsBuf;
            sysGameRec_t *fallbackEnd;
            s32 index;

            do {
                if (!(persona->flags & 1)) {
                    ++persona;
                } else {
                    if (((u16)persona->id & 0x1FF) == *check)
                        goto advance;
                    ++persona;
                }
                check += 2;
            } while (persona != end);

            fallbackEnd = lit_InitFuncIs088ff350_08c12a80;
            persona = sysGameWork.table;
            index = 0;
            do {
                if (!(persona->flags & 1)) {
                    sysGameRec_t *member;
                    datSetupPersona(*entry, persona, 0);
                    member = sysFindSetupMember(*(const s16 *)((u32)entry + ADDITIONAL_UNIT * sizeof(s16)),
                                                fallbackEnd);
                    member->flags |= 0x11;
                    member->persona = index;
                    datSetupUnitStats(member->id, &stats, 0);
                    goto advance;
                }
                ++persona;
            } while (++index != STOCK_COUNT);
        }
advance:
        entry += 2;
    } while (entry != sysGameResetUnitsValueBEnd);
    sysGameWork.setupPartyStatsFlags = (u32)flag | sysGameWork.setupPartyStatsFlags;
}
#else
INCLUDE_ASM(sysSetupPartyStats);
#endif

INCLUDE_ASM(btlClearEffectSeen);
INCLUDE_ASM(btlCheckEffectSeen);
INCLUDE_ASM(sysGameResetUnits);
INCLUDE_ASM(btlAreaPackLoadEntryCalc);
INCLUDE_ASM(btlAreaPackLoadEntryProc);
INCLUDE_ASM(btlAreaPackLoadEntry);
INCLUDE_ASM(btlStartAreaPackLoad);
INCLUDE_ASM(btlPreloadUpdate);
INCLUDE_ASM(btlCheckPreloadBusy);
INCLUDE_ASM(btlStartPreload);

void sysGameResetUnitsNop(void)
{
}

INCLUDE_ASM(frmLoadModelCbProc);
INCLUDE_ASM(frmLoadModelCbProcB);
INCLUDE_ASM(frmLoadModelCbProcC);
INCLUDE_ASM(btlPreloadEntry);

void sysUpdatePartyList(void)
{
    fldLocation_t *location = &fldLocation;
    sysGameRec_t *member;
    u8 count = 0;
    s32 i = 0;
    s32 changed = 0;
    drawTexBankTable_t *bank;

    if ((u32)location->sysModePrev + 2 < 2) {
        sysGameWork_t *game = &sysGameWork;
        game->flags[8] |= 0x10;
        if (!(game->flags[8] & 0x10))
            sysSetupPartyStats(0);
        game->member[0].flags |= 0x11;
    }
    btlPartyLoadBufPtr = btlPartyLoadBuf;
    member = sysGameWork.member;
    for (; i < 6; i++, member++) {
        u32 flags = member->flags;
        s16 id;
        const u8 *party;
        s32 j;

        if (!(flags & 1))
            continue;
        if (!(flags & 0x10))
            continue;
        id = member->personaChangeOldId;
        ++count;
        j = 0;
        party = fldLocation.sysPartyIds;
        for (; j < 7; j++, party++) {
            if (id == *party)
                break;
        }
        if (j == 7) {
            changed = 1;
            break;
        }
    }

    if (location->sysPartyCount != count)
        changed = 1;
    location->sysPartyCount = count;
    if (i != 6 || changed) {
        location->sysPartyCount = 0;
        bank = drawTexBankTable;
        bank->partyListValue = 0;
        bank->spriteValue = 0;
        bank->texAddr = 0;
        bank->cbp = 0;
        bank->formatWord = 0;
        memset(sysUpdatePartyListBufC, 0, sizeof(sysUpdatePartyListBufC));
        memset(sysUpdatePartyListBufD, 0, sizeof(sysUpdatePartyListBufD));
        sysModePrevWork[0] = 0;
        sysModePrevWork[1] = 0;
        sysModePrevWork[2] = 0;
        sysModePrevWork[3] = 0;
        sysModePrevWork[4] = 0;
        fileBnpStartLoadAlloc(1007, &btlPreloadBnpLoad, sysUpdatePartyListValueB, btlPreloadEntry);
    }
    btlPreloadState = 0;
}

INCLUDE_ASM(btlUpdatePreload);
