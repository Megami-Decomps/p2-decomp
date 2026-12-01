#include "common.h"
#include "lib/sceSas/sceSas.h"
#include "lib/sceSs/sceSs.h"
#include "lib/sceSs/sceSsVoiceGetSendLevel.h"
#include "section/bss_0001.h"
#include "section/sceStub_text.h"
#include "sound/sndControl.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"
#include "title/ttlScreen.h"

INCLUDE_ASM(sndThreadSndp);
INCLUDE_ASM(sndInit);

s32 sndInitRet0(void)
{
    return 0;
}

s32 sndResetSeVolumePreRet0(void)
{
    return 0;
}

void sndResetSeVolume(void)
{
    sndSeVolume = 3200;
}

void sndSetSeVolume(s32 vol)
{
    sndSeVolume = vol;
}

s32 sndGetSeVolume(void)
{
    return sndSeVolume;
}

INCLUDE_ASM(sndCheckSe);
INCLUDE_ASM(sndBindBankData);
INCLUDE_ASM(sndFreeBank);
INCLUDE_ASM(sndCheckEventBgm);
INCLUDE_ASM(sndClearSeFades);

#ifdef NON_MATCHING
/* 62 of 59 words differ: nonmatch 62: target splits the voice chain into shared tails (func_08845944 label); tried if-else chain and nested ifs */
s32 sndStopSe(s32 slot, s32 note)
{
    u32 voice;
    s32 result = 0;

    if (slot == 0 && note >= 256) {
        note -= 256;
        slot = 1;
    }
    if (sndBankBuf[slot] == 0) {
        return result;
    }
    sndNoteKey = note + (slot << 8);
    sceKernelWaitSemaCB(sndSema, 1, NULL);
    if (slot != 0) {
        voice = 1;
        if (slot != 2) {
            voice = 2;
            if (slot != 3) {
                voice = 3;
                if ((u32)(slot - 4) >= 0xC) {
                    voice = 4;
                    if ((u32)(slot - 16) >= 0x10) {
                        voice = 0;
                    }
                }
            }
        }
    } else {
        voice = 0;
    }
    sceSsNoteOff(voice, 0x40, sndNoteKey);
    sceKernelSignalSema(sndSema, 1);
    return 1;
}
#else
INCLUDE_ASM(sndStopSe);
#endif

INCLUDE_ASM(sndEnd);
INCLUDE_ASM(sndGetBgmId);
INCLUDE_ASM(sndWaitStream);
INCLUDE_ASM(sndInitWork);
INCLUDE_ASM(sndInitSystemSe);
INCLUDE_ASM(sndLoadVelvetBank);
INCLUDE_ASM(sndLoadTimeaBank);

#ifdef NON_MATCHING
/* 78 of 79 words differ: 78 off: functionally correct; retail is a goto web (shared v8 flag, sndStreamRequestWait tail block), ours differs in layout and saved regs; tried params direct and t/c locals */
s32 sndPlayBgm(u32 track, s32 ch, s32 volume)
{
    u32 t = track;
    s32 c = ch;

    if (ch == 0) {
        if (sysGetConfig(1)) {
            if (t < 0x90) {
                t += 0x90;
            } else {
                c = 0;
            }
        } else if (t - 0x90 < 0x90) {
            t -= 0x90;
        } else {
            c = 0;
        }
    } else if (ch == 1) {
        if (track == 244) {
            t = 118;
            if (sysGetConfig(1)) {
                t = 262;
            }
            c = 0;
        } else if (track == 245) {
            t = 116;
            if (sysGetConfig(1)) {
                t = 260;
            }
            c = 0;
        } else if (track == 246) {
            c = 0;
            t = 117;
            if (sysGetConfig(1)) {
                t = 261;
            }
        } else {
            c = 1;
            if (!sysGetConfig(4)) {
                return 0;
            }
        }
    }
    sndStreamRequestWait(t, c, volume);
    return 1;
}
#else
INCLUDE_ASM(sndPlayBgm);
#endif

s32 sndPlayBgmVol(u32 track, s32 ch, s32 vol)
{
    return sndPlayBgm(track, ch, vol);
}

s32 sndPlayBgmDefault(u32 track, s32 ch)
{
    return sndPlayBgm(track, ch, 0x8000);
}

INCLUDE_ASM(sndChangeBgm);

s32 sndChangeBgmVol(u32 track, s32 ch, s32 vol)
{
    return sndChangeBgm(track, ch, vol);
}

s32 sndChangeBgmDefault(u32 track, s32 ch)
{
    return sndChangeBgm(track, ch, 0x8000);
}

INCLUDE_ASM(sndPlaySe);
INCLUDE_ASM(sndPlayExtraVoice);
INCLUDE_ASM(sndPlayEventBankSe);
INCLUDE_ASM(sndPlayEventSe);

s32 sndPlayTimeaSe(s32 note)
{
    return sndPlaySe(16, note);
}

s32 sndPlayVelvetSe(s32 note)
{
    return sndPlaySe(16, note);
}

INCLUDE_ASM(sndPlayCasinoSe);
INCLUDE_ASM(func_08846654);
INCLUDE_ASM(sndPlayUnitSe);
INCLUDE_ASM(sndPlayVoice);
INCLUDE_ASM(sndApplySeVolume);
INCLUDE_ASM(sndCheckVoice);
INCLUDE_ASM(sndCheckUnitSe);
INCLUDE_ASM(sndCheckCasinoSe);

#ifdef NON_MATCHING
/* 115 of 125 words differ: nonmatch 115 of 125: target uses s0 as zero/result var set in branch delay slots and shared tails (func_08846F38/F28); tried plain returns and a zero var */
s32 sndCheckEventSound(s32 id)
{
    s32 bgm;
    s32 next;
    s32 cur;
    s32 v;
    s32 i;
    s32 slot;
    u32 voice;
    s32 result;
    s32 none = 0;

    if (sndEventSoundOn) {
        return none;
    }
    if (id < 0) {
        return none;
    }
    if ((u32)(id - 4096) < 0x803) {
        return none;
    }
    if ((id & 0x1FF) >= 0x171) {
        return none;
    }
    bgm = sndEventBgmTable[id & 0x1FF];
    if (bgm >= 0) {
        next = sndStreamGetNextIndex(0);
        if (sysGetConfig(1)) {
            v = bgm + 144;
            if ((u32)bgm >= 0x90) {
                v = bgm;
            }
        } else {
            v = bgm - 144;
            if ((u32)(bgm - 144) >= 0x90) {
                v = bgm;
            }
        }
        if (v == next) {
            return 1;
        }
        cur = sndStreamGetIndex(0);
        if (sysGetConfig(1)) {
            if ((u32)bgm < 0x90) {
                bgm += 144;
            }
        } else if ((u32)(bgm - 144) < 0x90) {
            bgm -= 144;
        }
        if (bgm == cur) {
            return sndStreamCheckActive(0);
        }
        return none;
    }
    for (i = 0; i < 32; i++) {
        if (sndEventSeSlots[i] != NULL && id == sndBankLoadedId[33 + i]) {
            break;
        }
    }
    if (i == 32) {
        return none;
    }
    slot = i + 33;
    if (slot < 0) {
        return none;
    }
    sndNoteKey = slot << 8;
    sceKernelWaitSemaCB(sndSema, 1, NULL);
    if (slot == 0) {
        voice = 0;
    } else if (slot == 2) {
        voice = 1;
    } else if (slot == 3) {
        voice = 2;
    } else if ((u32)(slot - 4) < 0xC) {
        voice = 3;
    } else if ((u32)(slot - 16) < 0x10) {
        voice = 4;
    } else {
        voice = 0;
    }
    result = sceSsGetVoice(voice, sndNoteKey);
    sceKernelSignalSema(sndSema, 1);
    return result;
}
#else
INCLUDE_ASM(sndCheckEventSound);
#endif

#ifdef NON_MATCHING
/* 174 of 187 words differ: retest */
void sndUpdateSeFades(void)
{
    sndSeFade_t *fade;
    s32 vol;
    s32 done;
    s32 voices;
    s32 voice;
    s32 bank;
    s32 note;
    s32 sendL;
    s32 sendR;

    for (fade = sndSeFadeList; fade != &sndSeFadeList[16]; fade++) {
        if (!fade->step)
            continue;
        vol = fade->vol + fade->step;
        fade->vol = vol;
        if (fade->step > 0 ? vol < fade->target : vol > fade->target) {
            done = 0;
        } else {
            vol = fade->target;
            done = 1;
        }
        sceKernelWaitSemaCB(sndSema, 1, NULL);
        voices = sceSsGetVoice(sndGetSsBank(fade->bank), fade->note + (fade->bank << 8));
        sceKernelSignalSema(sndSema, 1);
        for (voice = 0; voice != 32; voice++) {
            if (!(voices & (1 << voice)))
                continue;
            sceKernelWaitSemaCB(sndSema, 1, NULL);
            sceSsVoiceGetSendLevel(voice, &sendL, &sendR);
            sceKernelSignalSema(sndSema, 1);
            sceKernelWaitSemaCB(sndSema, 1, NULL);
            sceSasSetVolume(voice, vol, vol, vol, vol);
            sceKernelSignalSema(sndSema, 1);
        }
        if (!done)
            continue;
        if (!fade->target) {
            bank = fade->bank;
            note = fade->note;
            if (bank == 0 && note >= 256) {
                note -= 256;
                bank = 1;
            }
            if (sndBankBuf[bank]) {
                sndNoteKey = note + (bank << 8);
                sceKernelWaitSemaCB(sndSema, 1, NULL);
                sceSsNoteOff(sndGetSsBank(bank), 0x40, sndNoteKey);
                sceKernelSignalSema(sndSema, 1);
            }
        }
        fade->step = 0;
        fade->vol = 0;
        fade->target = 0;
        fade->bank = 0;
        fade->note = 0;
    }
}
#else
INCLUDE_ASM(sndUpdateSeFades);
#endif

INCLUDE_ASM(sndFadeSe);
INCLUDE_ASM(sndFadeEventBankSe);
INCLUDE_ASM(sndFadeOutTimeaSe);
INCLUDE_ASM(sndStopCasinoSe);
INCLUDE_ASM(sndStopVelvetSe);
INCLUDE_ASM(sndStopAllEventSe);
INCLUDE_ASM(sndStopFirstEventSe);
INCLUDE_ASM(sndStopVoice);
INCLUDE_ASM(sndBindSeBank);
INCLUDE_ASM(sndLoadExtraVoiceBank);
INCLUDE_ASM(sndLoadCasinoBank);
INCLUDE_ASM(sndLoadFieldBank);
INCLUDE_ASM(sndLoadVoiceBank);
INCLUDE_ASM(sndBindBank);
INCLUDE_ASM(sndLoadBtlBank);
INCLUDE_ASM(sndFreeBanks);
INCLUDE_ASM(sndFreeAllBanks);
INCLUDE_ASM(sndLoadUnitBank);
INCLUDE_ASM(sndLoadComBank);
INCLUDE_ASM(sndLoadBtlBanks);
INCLUDE_ASM(sndFreeFieldBank);
INCLUDE_ASM(sndFreeSubBanks);

#ifdef NON_MATCHING
/* 26 of 22 words differ: nonmatch: 26 vs 22 words, bank index arithmetic not hoisted */
void sndFreeSubBank(void)
{
  if ( sndBankBuf[16] )
  {
    sceSsUnbindSoundData(sndBankSsId[16]);
    if ( sndBankBuf[16] )
      sysMemFree_0((void *)sndBankBuf[16]);
    sndBankBuf[16] = 0;
    sndBankLoadedId[16] = 0;
  }
}
#else
INCLUDE_ASM(sndFreeSubBank);
#endif

INCLUDE_ASM(sndLoadEventBanks);
INCLUDE_ASM(sndRequestEventSound);

void sndPlayEventSoundVol(s32 id, s32 vol)
{
    sndRequestEventSound(id, vol);
}

void sndPlayEventSound(s32 id)
{
    sndRequestEventSound(id, 0x8000);
}

INCLUDE_ASM(sndControlEventSound);
INCLUDE_ASM(sndFadeEventSound);
INCLUDE_ASM(sndStopEventSound);
INCLUDE_ASM(sndFreeSeBank);
INCLUDE_ASM(sndLoadEventBank);
INCLUDE_ASM(sndLoadCommonEventBanks);
