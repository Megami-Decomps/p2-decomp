#include "common.h"
#include "battle/btlPreload.h"
#include "battle/frmForm.h"
#include "effect/efcSealsRaid.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"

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

INCLUDE_ASM(sysSetupPartyStats);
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
