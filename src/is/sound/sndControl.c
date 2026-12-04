#include "common.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/frmForm.h"
#include "contact/comCmd.h"
#include "contact/emtEmotion.h"
#include "dungeon/cmbMap.h"
#include "effect/efcAtomicDestruction.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSummonGuards.h"
#include "facility/fclPersona.h"
#include "field/fldGroup.h"
#include "field/fldMain.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "lib/sceSas/sceSas.h"
#include "lib/sceSs/sceSs.h"
#include "lib/sceSs/sceSsKeyOffByID.h"
#include "lib/sceSs/sceSsVoiceGetSendLevel.h"
#include "lib/sceWave/sceWave.h"
#include "menu/menuCommon.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "section/sceStub_text.h"
#include "sound/sndControl.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"
#include "title/ttlScreen.h"

static inline s32 sndStopEventBankNote(s32 note)
{
    sndNoteKey = (33 << 8) + note;
    sceKernelWaitSemaCB(sndSema, 1, NULL);
    sceSsNoteOff(0, 0x40, sndNoteKey);
    return sceKernelSignalSema(sndSema, 1);
}

static inline s16 sndVoiceBankSlot(s16 bank, s32 pos)
{
    return bank + pos * 2 - 2;
}

static inline s16 sndFindUnitVoiceIndex(s16 id)
{
    s16 i;
    s32 count;
    s16 found;

    if ((u16)(id - 1) >= 510) {
        return 0;
    }
    count = sndUnitIdCount[0];
    if (count <= 0) {
        return 0;
    }
    found = 1;
    if (sndUnitIdList[0] != id) {
        i = 0;
        while (++i != count && sndUnitIdList[i] != id) {
        }
        if (i == count) {
            return 0;
        }
        found = i + 1;
    }
    return found;
}
static inline s32 sndRegisterUnitVoiceIndex(s16 id)
{
    s32 index = 0;
    if ((u16)(id - 1) < 510) {
        s16 found = sndFindUnitVoiceIndex(id);
        if (found != 0) {
            index = found - 1;
        } else {
            sndUnitIdList[sndUnitIdCount[0]] = id;
            index = sndUnitIdCount[0];
            sndUnitIdCount[0]++;
        }
    }
    return index;
}

static inline s32 sndFadeKeyAvailable(s32 key)
{
    sndSeFade_t *scan = sndSeFadeList;

    while (!scan->step || scan->note + (scan->bank << 8) != key) {
        if (++scan == &sndSeFadeList[16]) {
            return 1;
        }
    }
    return 0;
}

static inline s32 sndFadeReadVoiceLevel(u32 voices, sndSeFade_t *fade)
{
    s32 bit = 0;
    s32 level;
    s32 levelR;

    do {
        if (voices & (1U << bit)) {
            sceKernelWaitSemaCB(sndSema, 1, NULL);
            sceSsVoiceGetLevel(bit, &level, &levelR);
            sceKernelSignalSema(sndSema, 1);
            fade->vol = level;
            break;
        }
    } while (++bit != 32);
    return fade->vol;
}

static inline sndSeFade_t *sndFadeFindFree(void)
{
    sndSeFade_t *scan = sndSeFadeList;

    do {
        if (scan->step == 0) {
            return scan;
        }
    } while (++scan != &sndSeFadeList[16]);
    return NULL;
}

static inline u32 sndFadeNonzeroVoiceBank(s32 slot)
{
    if (slot == 2) {
        return 1;
    }
    if (slot == 3) {
        return 2;
    }
    if ((u32)(slot - 4) < 12) {
        return 3;
    }
    if ((u32)(slot - 16) < 16) {
        return 4;
    }
    return 0;
}

static inline u32 sndFadeVoiceBank(s32 slot)
{
    return slot == 0 ? 0 : sndFadeNonzeroVoiceBank(slot);
}

static inline void sndFadeStopNote(s32 slot, s32 note)
{
    if (!sndBankBuf[slot]) {
        return;
    }
    sndNoteKey = note + (slot << 8);
    sceKernelWaitSemaCB(sndSema, 1, NULL);
    sceSsNoteOff(sndFadeVoiceBank(slot), 0x40, sndNoteKey);
    sceKernelSignalSema(sndSema, 1);
}


#ifdef NON_MATCHING
/* 53 of 54 words differ: retest */
s32 sndThreadSndp(void)
{
    SceUID sema;
    s32 half;

    half = 0;
    if (sndThreadRun[0]) {
        sema = sndSema;
        do {
            sceKernelWaitSemaCB(sema, 1, NULL);
            sceSsSynthesis(sndOutBuf + 1024 * half);
            sceKernelSignalSema(sndSema, 1);
            sceWaveAudioWriteBlocking(2, 0x8000, 0x8000, sndOutBuf + 1024 * half);
            half ^= 1;
            sema = sndSema;
        } while (sndThreadRun[0]);
    }
    sceKernelExitThread(0);
    return 0;
}
#else
INCLUDE_ASM(sndThreadSndp);
#endif

#ifdef NON_MATCHING
/* 71 of 81 words differ: retest */
void sndInit(void)
{
    SceUID sema;
    u32 i;
    s32 thread;

    sema = sceKernelCreateSema("PSN1_SND_SEMA", 0, 1, 1, NULL);
    if (sema >= 0) {
        sndSema = sema;
        sndThreadRun[0] = 1;
        sndInitUnreadB = -1;
        sndLastBgmId = -1;
        sndInitUnread = 0;
        if (!sceWaveInit()) {
            for (i = 0; i < 8; i++) {
                sceWaveSetVolume(i, 0x7F, 0x7F);
            }
            sceWaveAudioSetVolume(0, 0x7FFF, 0x7FFF);
            sceWaveAudioSetVolume(1, 0x7FFF, 0x7FFF);
            sceWaveAudioSetVolume(2, 0x7FFF, 0x7FFF);
            if (!sceSsInit(32)) {
                thread = sceKernelCreateThread("sndp thread", sndThreadSndp, 16, 4096, 0, NULL);
                sndThreadId = thread;
                if (thread >= 0 && !sceKernelStartThread(thread, 0, NULL)) {
                    sceWaveStart(18);
                }
            }
        }
    }
}
#else
INCLUDE_ASM(sndInit);
#endif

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

static inline u32 sndCheckSeForBank(s32 slot, s32 note)
{
    u32 voice;
    u32 kind;

    if (slot == 0 && note >= 256) {
        note -= 256;
        slot = 1;
    }
    voice = 0;
    if (sndBankBuf[slot]) {
        sndNoteKey = note + (slot << 8);
        sceKernelWaitSemaCB(sndSema, 1, NULL);
        if (slot != 0) {
            kind = 1;
            if (slot != 2) {
                kind = 2;
                if (slot != 3) {
                    kind = 3;
                    if ((u32)(slot - 4) >= 0xC) {
                        kind = 4;
                        if ((u32)(slot - 16) >= 0x10) {
                            kind = 0;
                        }
                    }
                }
            }
        } else {
            kind = 0;
        }
        voice = sceSsGetVoice(kind, sndNoteKey);
        sceKernelSignalSema(sndSema, 1);
    }
    return voice;
}

u32 sndCheckSe(s32 slot, s32 note)
{
    return sndCheckSeForBank(slot, note);
}

INCLUDE_ASM(sndBindBankData);

#ifdef NON_MATCHING
/* 9 of 40 words differ: 9 words off (4 reg); scheduling of ssId addr/prologue, Hex-Rays shape tried */
void sndFreeBank(s32 slot, s32 freeBuf)
{
    s32 i = slot;
    u32 *ssId = (u32 *)&sndBankSsId[slot];
    void **buf = (void **)&sndBankBuf[slot];

    if (*buf) {
        sceSsUnbindSoundData(*ssId);
        if (freeBuf) {
            if (*buf) {
                sysMemFree_0(*buf);
            }
        }
        sndBankBuf[i] = 0;
        sndBankLoadedId[i] = 0;
    }
}
#else
INCLUDE_ASM(sndFreeBank);
#endif

INCLUDE_ASM(sndCheckEventBgm);
INCLUDE_ASM(sndClearSeFades);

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

INCLUDE_ASM(sndEnd);
INCLUDE_ASM(sndGetBgmId);

void sndWaitStream(s32 ch)
{
    do {
        sysWaitFrame(0);
    } while (sndStreamCheckActive(ch));
}

s32 sndInitWork(void)
{
    u32 **buf;
    s32 *id;

    sndInitWorkUnreadC = 1;
    buf = sndBankBuf;
    id = sndBankLoadedId;
    sndInitWorkUnreadB = 0;
    sndInitWorkUnread = 0;
    sndInitWorkUnreadD[0] = 0;
    do {
        *buf++ = NULL;
        *id++ = 0;
    } while (buf != sndBankBuf + 66);
    memset(sndSeFadeList, 0, sizeof(sndSeFadeList));
    sndSeVolume = 3200;
    return sceSsSetEffectParam((const sceSsSetEffectParamWorkB_t *)
            ((u32)&sndEffectParam + __builtin_offsetof(sndEffectParamFile_t, effect))) == 0;
}

void sndInitSystemSe(void)
{
    u32 size;
    void *pack;
    void *data;
    void *body;

    do {
        sysWaitFrame(0);
    } while (fileUpdateLoadByIdAlloc(0x32C9, &pack, &size, 0, 231280) != 1);
    packGetEntry(pack, 0, &data, sndBankHeadSize);
    packGetEntry(pack, 1, &body, &sndBankBodySize);
    sndBankBuf[0] = data;
    sndBankHead[0] = data;
    sndBankBody[0] = body;
    sndBankState[0] = 0;
    sndBankSsId[0] = sceSsBindSoundData(&sndBankSsData, (s32)data, (s32)body);
    sndBankBuf[0] = pack;
    packGetEntry(pack, 2, &data, sndBankHeadSize);
    packGetEntry(pack, 3, &body, &sndBankBodySize);
    sndBankHead[1] = data;
    sndBankBody[1] = body;
    sndBankBuf[1] = data;
    sndBankState[1] = 0;
    sndBankSsId[1] = sceSsBindSoundData(&sndSystemSeWork, (s32)data, (s32)body);
    sndBankBuf[1] = pack;
}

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

#ifdef NON_MATCHING
/* 202 of 197 words differ: nonmatch 202: compiles; playSeWork +4 word gap noted earlier; structure off by ~13 words */
s32 sndPlaySe(s32 a1, s32 a2)
{
    s32 key;
    s32 bank;
    s32 result;
    s32 voices;
    s32 vol;
    s32 voice;
    s32 left;
    s32 level;
    s32 rightvol;
    s32 r[3];
    char prog;

    key = a2;
    bank = a1;
    if (!a1 && a2 >= 256) {
        key = a2 - 256;
        bank = 1;
    }
    result = 0;
    if (sndBankBuf[bank]) {
        playSeWork[2] = 127;
        playSeWork[3] = 64;
        playSeWork[4] = 0;
        playSeWork[5] = 0;
        playSeWork[6] = 0;
        playSeWork[7] = 0;
        playSeWork[1] = 64;
        sndNoteKey = key + (bank << 8);
        playSeWork[0] = 127;
        sceKernelWaitSemaCB(sndSema, 1, NULL);
        if (bank) {
            prog = 1;
            if (bank != 2) {
                prog = 2;
                if (bank != 3) {
                    prog = 3;
                    if ((u32)(bank - 4) >= 0xC) {
                        prog = 4;
                        if ((u32)(bank - 16) >= 0x10) {
                            prog = 0;
                        }
                    }
                }
            }
        } else {
            prog = 0;
        }
        voices = sceSsNoteOn(sndBankSsId[bank], prog, key, 0x40, 0, playSeWork, sndNoteKey);
        sceKernelSignalSema(sndSema, 1);
        level = sndSeVolume;
        vol = 0;
        if (sysGetConfig(3) && level) {
            vol = level * sysGetConfig(3) / 4;
        }
        voice = 0;
        while (1) {
            while (!(voices & (1 << voice))) {
                voice++;
                result = 1;
                if (voice == 32) {
                    return result;
                }
            }
            sceKernelWaitSemaCB(sndSema, 1, NULL);
            sceSsVoiceGetSendLevel(voice, &rightvol, &r[0]);
            left = rightvol;
            if (sysGetConfig(3)) {
                if (left) {
                    rightvol = left * sysGetConfig(3) / 4;
                } else {
                    rightvol = 0;
                }
            } else {
                rightvol = 0;
            }
            left = r[0];
            if (sysGetConfig(3) && left) {
                r[0] = left * sysGetConfig(3) / 4;
            } else {
                r[0] = 0;
            }
            if (sndSeVolume != 3200) {
                if (rightvol) {
                    rightvol = rightvol * sndSeVolume / 3200;
                }
                if (r[0]) {
                    r[0] = sndSeVolume * r[0] / 3200;
                }
            }
            sceKernelSignalSema(sndSema, 1);
            sceKernelWaitSemaCB(sndSema, 1, NULL);
            sceSasSetVolume(voice++, vol, vol, rightvol, r[0]);
            sceKernelSignalSema(sndSema, 1);
            result = 1;
            if (voice == 32) {
                return result;
            }
        }
    }
    return result;
}
#else
INCLUDE_ASM(sndPlaySe);
#endif

INCLUDE_ASM(sndPlayExtraVoice);
INCLUDE_ASM(sndPlayEventBankSe);

#ifdef NON_MATCHING
/* 2 of 53 words differ: 2 words reloc-only (hi sndEventSeSlots/sndBankLoadedId addend form), code identical */
void sndPlayEventSe(s32 id)
{
    s32 i;

    if (fldLocation.sndEventSoundOn && !cmbGetExitEvent()) {
        sndPlaySe(33, id);
        return;
    }
    if (id == 12636) {
        sndSeVolume >>= 3;
    }
    for (i = 33; i < 65; i++) {
        if (sndEventSeSlots[i - 33] != NULL && id == sndBankLoadedId[i]) {
            if (i >= 0) {
                sndPlaySe(i, 0);
            }
            break;
        }
    }
    sndSeVolume = 3200;
}
#else
INCLUDE_ASM(sndPlayEventSe);
#endif

s32 sndPlayTimeaSe(s32 note)
{
    return sndPlaySe(16, note);
}

s32 sndPlayVelvetSe(s32 note)
{
    return sndPlaySe(16, note);
}

INCLUDE_ASM(sndPlayCasinoSe);
INCLUDE_ASM(sndSetBgmVolume);
INCLUDE_ASM(sndPlayUnitSe);
INCLUDE_ASM(sndPlayVoice);
INCLUDE_ASM(sndApplySeVolume);
INCLUDE_ASM(sndCheckVoice);

#ifdef NON_MATCHING
/* Unit ID scan induction and register allocation differ (32 words off) */
u32 sndCheckUnitSe(s16 id, u8 note)
{
    s32 key = note;
    s16 slot;
    s32 index;

    if ((u16)(id - 160) < 59) {
        slot = sndAltUnitSlotTable[key][1];
    } else {
        slot = sndUnitSlotTable[key][1];
    }
    index = sndRegisterUnitVoiceIndex(id);
    slot += (s16)index;
    return sndCheckSeForBank(slot, key);
}
#else
INCLUDE_ASM(sndCheckUnitSe);
#endif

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

    if (fldLocation.sndEventSoundOn) {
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
/* 173 of 187 words differ: retest */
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

#ifdef NON_MATCHING
/* One word shorter: shared scan end and the free-entry clear in the branch delay slot. */
s32 sndFadeSe(s32 slot, s32 note, s32 vol, s32 frames)
{
    s32 key = (slot << 8) + note;
    s32 baseSlot;
    s32 target;
    s32 moved;
    s32 checkSlot;
    s32 checkNote;
    u32 voice;
    u32 voices;
    s32 cur;
    s32 scaled;
    s32 scaledTarget;
    s32 volume;
    s32 result;
    sndSeFade_t *fade;

    if (sysGetConfig(3) == 0) {
        if (slot == 0 && note >= 256) {
            note -= 256;
            slot = 1;
        }
        sndFadeStopNote(slot, note);
        return 0;
    }

    baseSlot = slot == 0;
    moved = baseSlot & (note >= 256);
    checkSlot = slot;
    checkNote = note;
    if (!moved) {
        goto checkBank;
    }
    checkNote = note - 256;
    checkSlot = 1;
checkBank:
    if (sndBankBuf[checkSlot]) {
        goto haveBank;
    }
failed:
    result = 0;
done:
    return result;

haveBank:
    sndNoteKey = checkNote + (checkSlot << 8);
    sceKernelWaitSemaCB(sndSema, 1, NULL);
    voices = sceSsGetVoice(sndFadeVoiceBank(checkSlot), sndNoteKey);
    sceKernelSignalSema(sndSema, 1);
    if (!voices) {
        goto failed;
    }
    if (!sndFadeKeyAvailable(key)) {
        goto failed;
    }
    target = vol << 12 >> 7;
    fade = sndFadeFindFree();
    if (!fade) {
        goto failed;
    }

    memset(fade, 0, sizeof(*fade));
    voice = 0;
    if (!baseSlot) {
        voice = sndFadeNonzeroVoiceBank(slot);
    }
    sceKernelWaitSemaCB(sndSema, 1, NULL);
    voices = sceSsGetVoice(voice, key);
    sceKernelSignalSema(sndSema, 1);
    cur = sndFadeReadVoiceLevel(voices, fade);
    scaled = 0;
    if (sysGetConfig(3)) {
        if (cur) {
            scaled = cur * sysGetConfig(3) / 4;
        }
    }
    fade->vol = scaled;
    volume = sndSeVolume;
    if (volume != 3200) {
        if (scaled) {
            fade->vol = scaled * volume / 3200;
        }
    }
    fade->target = target;
    scaledTarget = 0;
    if (sysGetConfig(3) != 0) {
        if (target != 0) {
            goto scaleTarget;
        }
    }
targetReady:
    cur = fade->vol;
    fade->target = scaledTarget;
    fade->bank = slot;
    fade->note = note;
    if (cur == scaledTarget) {
        goto stopVoice;
    }
    if (cur < scaledTarget) {
        goto rising;
    }
    result = 1;
    fade->step = -((cur - scaledTarget) / frames);
    goto done;

rising:
    result = 1;
    fade->step = (scaledTarget - cur) / frames;
    goto done;

scaleTarget:
    scaledTarget = target * sysGetConfig(3) / 4;
    goto targetReady;

stopVoice:
    if (moved) {
        note -= 256;
        slot = 1;
    }
    if (sndBankBuf[slot]) {
        SceUID sema = sndSema;
        sndNoteKey = (slot << 8) + note;
        sceKernelWaitSemaCB(sema, 1, NULL);
        if (slot == 0) {
            voice = 0;
        } else {
            switch (slot) {
            case 2:
                voice = 1;
                break;
            case 3:
                voice = 2;
                break;
            default:
                if ((u32)(slot - 4) < 12) {
                    voice = 3;
                } else if ((u32)(slot - 16) < 16) {
                    voice = 4;
                } else {
                    voice = 0;
                }
                break;
            }
        }
        sceSsNoteOff(voice, 0x40, sndNoteKey);
        sceKernelSignalSema(sndSema, 1);
    }
    return 0;
}
#else
INCLUDE_ASM(sndFadeSe);
#endif

INCLUDE_ASM(sndFadeEventBankSe);
INCLUDE_ASM(sndFadeOutTimeaSe);
INCLUDE_ASM(sndStopCasinoSe);
INCLUDE_ASM(sndStopVelvetSe);
INCLUDE_ASM(sndStopAllEventSe);

s32 sndStopFirstEventSe(void)
{
    u32 **banks = sndBankBuf;
    s32 result;

    if ((u32)(result = (s32)banks[33]) == 0) {
        return result;
    }
    sndStopEventBankNote(0);
    if ((u32)(result = (s32)banks[33]) == 0) {
        return result;
    }
    sndStopEventBankNote(1);
    if ((u32)(result = (s32)banks[33]) == 0) {
        return result;
    }
    sndStopEventBankNote(2);
    if ((u32)(result = (s32)banks[33]) == 0) {
        return result;
    }
    sndStopEventBankNote(3);
    if ((u32)(result = (s32)banks[33]) == 0) {
        return result;
    }
    sndStopEventBankNote(4);
    if ((u32)(result = (s32)banks[33]) == 0) {
        return result;
    }
    sndStopEventBankNote(5);
    if ((u32)(result = (s32)banks[33]) == 0) {
        return result;
    }
    return sndStopEventBankNote(6);
}

INCLUDE_ASM(sndStopVoice);

void sndBindSeBank(s32 index, u32 *a2)
{
    void *data;

    if (sndBankBuf[index] != NULL) {
        sceSsUnbindSoundData(sndBankSsId[index]);
        if (sndBankBuf[index] != NULL) {
            sysMemFree_0(sndBankBuf[index]);
        }
        sndBankLoadedId[index] = 0;
    }
    sndBankBuf[index] = a2;
    packGetEntry(a2, 0, &data, sndBankHeadSize);
    sndBankHead[index] = data;
    packGetEntry(sndBankBuf[index], 1, &data, &sndBankBodySize);
    sndBankBody[index] = data;
    packGetEntry(sndBankBuf[index], 2, &data, &sndBankStateSize);
    sndBankState[index] = data;
    sndBankSsId[index] = sceSsBindSoundData(&sndBankSsData[index], sndBankHead[index], sndBankBody[index]);
}

INCLUDE_ASM(sndLoadExtraVoiceBank);
INCLUDE_ASM(sndLoadCasinoBank);

void sndLoadFieldBank(s32 id)
{
    s32 offset = sndFieldFileTable[id][0];
    s32 size = sndFieldFileTable[id][1] - offset;
    u32 loaded;
    void *buf;

    do {
        sysWaitFrame(0);
    } while (fileUpdateLoadByIdAlloc(0x138A, &buf, &loaded, offset, size) != 1);
    sndBindSeBank(32, buf);
    sndBankLoadedId[32] = id;
}

#ifdef NON_MATCHING
/* 3 aligned register diffs: table base uses v0 instead of v1 */
void sndLoadVoiceBank(s16 pos, s32 kind)
{
    enum { filesPerPosition = 9 };
    sndVoiceEntry_t *voice = &sndVoiceTable[kind];
    s32 bank = voice->bank;
    s16 slot;
    s16 fileIndex = voice->fileIndex;
    s32 stopSlot;
    const sndVoiceFileSpan_t *span;
    const sndVoiceFileSpan_t *fileTable = sndVoiceFileTable;
    s32 start, size;
    u32 loaded;
    void *buf;

    slot = sndVoiceBankSlot(bank, pos);
    if (sndBankBuf[slot] != NULL &&
        (u32)sndBankLoadedId[slot] == (u32)(fileIndex + 1)) {
        return;
    }
    if (slot == 0 && bank >= 256) {
        bank -= 256;
        stopSlot = 1;
    } else {
        stopSlot = slot;
    }
    sndFadeStopNote(stopSlot, bank);

    /* Voice positions are one-based. */
    span = &fileTable[(pos - 1) * filesPerPosition + fileIndex];
    start = span->start;
    size = span->end - start;
    do {
        sysWaitFrame(0);
    } while (fileUpdateLoadByIdAlloc(0x3F0, &buf, &loaded, start, size) != 1);
    sndBindSeBank(slot, buf);
    sndBankLoadedId[slot] = fileIndex + 1;
}
#else
INCLUDE_ASM(sndLoadVoiceBank);
#endif

INCLUDE_ASM(sndBindBank);
INCLUDE_ASM(sndLoadBtlBank);

void sndFreeBanks(void)
{
    if (sndBankBuf[2]) {
        sceSsUnbindSoundData(sndBankSsId[2]);
        if (sndBankBuf[2]) {
            sysMemFree_0(sndBankBuf[2]);
        }
        sndBankBuf[2] = 0;
        sndBankLoadedId[2] = 0;
    }
    if (sndBankBuf[3]) {
        sceSsUnbindSoundData(sndBankSsId[3]);
        if (sndBankBuf[3]) {
            sysMemFree_0(sndBankBuf[3]);
        }
        sndBankBuf[3] = 0;
        sndBankLoadedId[3] = 0;
    }
    if (sndBankBuf[4]) {
        sceSsUnbindSoundData(sndBankSsId[4]);
        if (sndBankBuf[4]) {
            sysMemFree_0(sndBankBuf[4]);
        }
        sndBankBuf[4] = 0;
        sndBankLoadedId[4] = 0;
    }
    if (sndBankBuf[5]) {
        sceSsUnbindSoundData(sndBankSsId[5]);
        if (sndBankBuf[5]) {
            sysMemFree_0(sndBankBuf[5]);
        }
        sndBankBuf[5] = 0;
        sndBankLoadedId[5] = 0;
    }
    if (sndBankBuf[6]) {
        sceSsUnbindSoundData(sndBankSsId[6]);
        if (sndBankBuf[6]) {
            sysMemFree_0(sndBankBuf[6]);
        }
        sndBankBuf[6] = 0;
        sndBankLoadedId[6] = 0;
    }
    if (sndBankBuf[7]) {
        sceSsUnbindSoundData(sndBankSsId[7]);
        if (sndBankBuf[7]) {
            sysMemFree_0(sndBankBuf[7]);
        }
        sndBankBuf[7] = 0;
        sndBankLoadedId[7] = 0;
    }
    if (sndBankBuf[8]) {
        sceSsUnbindSoundData(sndBankSsId[8]);
        if (sndBankBuf[8]) {
            sysMemFree_0(sndBankBuf[8]);
        }
        sndBankBuf[8] = 0;
        sndBankLoadedId[8] = 0;
    }
    if (sndBankBuf[9]) {
        sceSsUnbindSoundData(sndBankSsId[9]);
        if (sndBankBuf[9]) {
            sysMemFree_0(sndBankBuf[9]);
        }
        sndBankBuf[9] = 0;
        sndBankLoadedId[9] = 0;
    }
    if (sndBankBuf[10]) {
        sceSsUnbindSoundData(sndBankSsId[10]);
        if (sndBankBuf[10]) {
            sysMemFree_0(sndBankBuf[10]);
        }
        sndBankBuf[10] = 0;
        sndBankLoadedId[10] = 0;
    }
    if (sndBankBuf[11]) {
        sceSsUnbindSoundData(sndBankSsId[11]);
        if (sndBankBuf[11]) {
            sysMemFree_0(sndBankBuf[11]);
        }
        sndBankBuf[11] = 0;
        sndBankLoadedId[11] = 0;
    }
    if (sndBankBuf[12]) {
        sceSsUnbindSoundData(sndBankSsId[12]);
        if (sndBankBuf[12]) {
            sysMemFree_0(sndBankBuf[12]);
        }
        sndBankBuf[12] = 0;
        sndBankLoadedId[12] = 0;
    }
    if (sndBankBuf[13]) {
        sceSsUnbindSoundData(sndBankSsId[13]);
        if (sndBankBuf[13]) {
            sysMemFree_0(sndBankBuf[13]);
        }
        sndBankBuf[13] = 0;
        sndBankLoadedId[13] = 0;
    }
    if (sndBankBuf[14]) {
        sceSsUnbindSoundData(sndBankSsId[14]);
        if (sndBankBuf[14]) {
            sysMemFree_0(sndBankBuf[14]);
        }
        sndBankBuf[14] = 0;
        sndBankLoadedId[14] = 0;
    }
    if (sndBankBuf[15]) {
        sceSsUnbindSoundData(sndBankSsId[15]);
        if (sndBankBuf[15]) {
            sysMemFree_0(sndBankBuf[15]);
        }
        sndBankBuf[15] = 0;
        sndBankLoadedId[15] = 0;
    }
    if (sndBankBuf[16]) {
        sceSsUnbindSoundData(sndBankSsId[16]);
        if (sndBankBuf[16]) {
            sysMemFree_0(sndBankBuf[16]);
        }
        sndBankBuf[16] = 0;
        sndBankLoadedId[16] = 0;
    }
    if (sndBankBuf[17]) {
        sceSsUnbindSoundData(sndBankSsId[17]);
        if (sndBankBuf[17]) {
            sysMemFree_0(sndBankBuf[17]);
        }
        sndBankBuf[17] = 0;
        sndBankLoadedId[17] = 0;
    }
    if (sndBankBuf[18]) {
        sceSsUnbindSoundData(sndBankSsId[18]);
        if (sndBankBuf[18]) {
            sysMemFree_0(sndBankBuf[18]);
        }
        sndBankBuf[18] = 0;
        sndBankLoadedId[18] = 0;
    }
    if (sndBankBuf[19]) {
        sceSsUnbindSoundData(sndBankSsId[19]);
        if (sndBankBuf[19]) {
            sysMemFree_0(sndBankBuf[19]);
        }
        sndBankBuf[19] = 0;
        sndBankLoadedId[19] = 0;
    }
    if (sndBankBuf[20]) {
        sceSsUnbindSoundData(sndBankSsId[20]);
        if (sndBankBuf[20]) {
            sysMemFree_0(sndBankBuf[20]);
        }
        sndBankBuf[20] = 0;
        sndBankLoadedId[20] = 0;
    }
    if (sndBankBuf[21]) {
        sceSsUnbindSoundData(sndBankSsId[21]);
        if (sndBankBuf[21]) {
            sysMemFree_0(sndBankBuf[21]);
        }
        sndBankBuf[21] = 0;
        sndBankLoadedId[21] = 0;
    }
    if (sndBankBuf[22]) {
        sceSsUnbindSoundData(sndBankSsId[22]);
        if (sndBankBuf[22]) {
            sysMemFree_0(sndBankBuf[22]);
        }
        sndBankBuf[22] = 0;
        sndBankLoadedId[22] = 0;
    }
    if (sndBankBuf[23]) {
        sceSsUnbindSoundData(sndBankSsId[23]);
        if (sndBankBuf[23]) {
            sysMemFree_0(sndBankBuf[23]);
        }
        sndBankBuf[23] = 0;
        sndBankLoadedId[23] = 0;
    }
    if (sndBankBuf[24]) {
        sceSsUnbindSoundData(sndBankSsId[24]);
        if (sndBankBuf[24]) {
            sysMemFree_0(sndBankBuf[24]);
        }
        sndBankBuf[24] = 0;
        sndBankLoadedId[24] = 0;
    }
    if (sndBankBuf[25]) {
        sceSsUnbindSoundData(sndBankSsId[25]);
        if (sndBankBuf[25]) {
            sysMemFree_0(sndBankBuf[25]);
        }
        sndBankBuf[25] = 0;
        sndBankLoadedId[25] = 0;
    }
    if (sndBankBuf[26]) {
        sceSsUnbindSoundData(sndBankSsId[26]);
        if (sndBankBuf[26]) {
            sysMemFree_0(sndBankBuf[26]);
        }
        sndBankBuf[26] = 0;
        sndBankLoadedId[26] = 0;
    }
    if (sndBankBuf[27]) {
        sceSsUnbindSoundData(sndBankSsId[27]);
        if (sndBankBuf[27]) {
            sysMemFree_0(sndBankBuf[27]);
        }
        sndBankBuf[27] = 0;
        sndBankLoadedId[27] = 0;
    }
    if (sndBankBuf[28]) {
        sceSsUnbindSoundData(sndBankSsId[28]);
        if (sndBankBuf[28]) {
            sysMemFree_0(sndBankBuf[28]);
        }
        sndBankBuf[28] = 0;
        sndBankLoadedId[28] = 0;
    }
    if (sndBankBuf[29]) {
        sceSsUnbindSoundData(sndBankSsId[29]);
        if (sndBankBuf[29]) {
            sysMemFree_0(sndBankBuf[29]);
        }
        sndBankBuf[29] = 0;
        sndBankLoadedId[29] = 0;
    }
    if (sndBankBuf[30]) {
        sceSsUnbindSoundData(sndBankSsId[30]);
        if (sndBankBuf[30]) {
            sysMemFree_0(sndBankBuf[30]);
        }
        sndBankBuf[30] = 0;
        sndBankLoadedId[30] = 0;
    }
    if (sndBankBuf[31]) {
        sceSsUnbindSoundData(sndBankSsId[31]);
        if (sndBankBuf[31]) {
            sysMemFree_0(sndBankBuf[31]);
        }
        sndBankBuf[31] = 0;
        sndBankLoadedId[31] = 0;
    }
    if (sndBankBuf[32]) {
        sceSsUnbindSoundData(sndBankSsId[32]);
        if (sndBankBuf[32]) {
            sysMemFree_0(sndBankBuf[32]);
        }
        sndBankBuf[32] = 0;
        sndBankLoadedId[32] = 0;
    }
    if (sndBankBuf[33]) {
        sceSsUnbindSoundData(sndBankSsId[33]);
        if (sndBankBuf[33]) {
            sysMemFree_0(sndBankBuf[33]);
        }
        sndBankBuf[33] = 0;
        sndBankLoadedId[33] = 0;
    }
    if (sndBankBuf[34]) {
        sceSsUnbindSoundData(sndBankSsId[34]);
        if (sndBankBuf[34]) {
            sysMemFree_0(sndBankBuf[34]);
        }
        sndBankBuf[34] = 0;
        sndBankLoadedId[34] = 0;
    }
    if (sndBankBuf[35]) {
        sceSsUnbindSoundData(sndBankSsId[35]);
        if (sndBankBuf[35]) {
            sysMemFree_0(sndBankBuf[35]);
        }
        sndBankBuf[35] = 0;
        sndBankLoadedId[35] = 0;
    }
    if (sndBankBuf[36]) {
        sceSsUnbindSoundData(sndBankSsId[36]);
        if (sndBankBuf[36]) {
            sysMemFree_0(sndBankBuf[36]);
        }
        sndBankBuf[36] = 0;
        sndBankLoadedId[36] = 0;
    }
    if (sndBankBuf[37]) {
        sceSsUnbindSoundData(sndBankSsId[37]);
        if (sndBankBuf[37]) {
            sysMemFree_0(sndBankBuf[37]);
        }
        sndBankBuf[37] = 0;
        sndBankLoadedId[37] = 0;
    }
    if (sndBankBuf[38]) {
        sceSsUnbindSoundData(sndBankSsId[38]);
        if (sndBankBuf[38]) {
            sysMemFree_0(sndBankBuf[38]);
        }
        sndBankBuf[38] = 0;
        sndBankLoadedId[38] = 0;
    }
    if (sndBankBuf[39]) {
        sceSsUnbindSoundData(sndBankSsId[39]);
        if (sndBankBuf[39]) {
            sysMemFree_0(sndBankBuf[39]);
        }
        sndBankBuf[39] = 0;
        sndBankLoadedId[39] = 0;
    }
    if (sndBankBuf[40]) {
        sceSsUnbindSoundData(sndBankSsId[40]);
        if (sndBankBuf[40]) {
            sysMemFree_0(sndBankBuf[40]);
        }
        sndBankBuf[40] = 0;
        sndBankLoadedId[40] = 0;
    }
    if (sndBankBuf[41]) {
        sceSsUnbindSoundData(sndBankSsId[41]);
        if (sndBankBuf[41]) {
            sysMemFree_0(sndBankBuf[41]);
        }
        sndBankBuf[41] = 0;
        sndBankLoadedId[41] = 0;
    }
    if (sndBankBuf[42]) {
        sceSsUnbindSoundData(sndBankSsId[42]);
        if (sndBankBuf[42]) {
            sysMemFree_0(sndBankBuf[42]);
        }
        sndBankBuf[42] = 0;
        sndBankLoadedId[42] = 0;
    }
    if (sndBankBuf[43]) {
        sceSsUnbindSoundData(sndBankSsId[43]);
        if (sndBankBuf[43]) {
            sysMemFree_0(sndBankBuf[43]);
        }
        sndBankBuf[43] = 0;
        sndBankLoadedId[43] = 0;
    }
    if (sndBankBuf[44]) {
        sceSsUnbindSoundData(sndBankSsId[44]);
        if (sndBankBuf[44]) {
            sysMemFree_0(sndBankBuf[44]);
        }
        sndBankBuf[44] = 0;
        sndBankLoadedId[44] = 0;
    }
    if (sndBankBuf[45]) {
        sceSsUnbindSoundData(sndBankSsId[45]);
        if (sndBankBuf[45]) {
            sysMemFree_0(sndBankBuf[45]);
        }
        sndBankBuf[45] = 0;
        sndBankLoadedId[45] = 0;
    }
    if (sndBankBuf[46]) {
        sceSsUnbindSoundData(sndBankSsId[46]);
        if (sndBankBuf[46]) {
            sysMemFree_0(sndBankBuf[46]);
        }
        sndBankBuf[46] = 0;
        sndBankLoadedId[46] = 0;
    }
    if (sndBankBuf[47]) {
        sceSsUnbindSoundData(sndBankSsId[47]);
        if (sndBankBuf[47]) {
            sysMemFree_0(sndBankBuf[47]);
        }
        sndBankBuf[47] = 0;
        sndBankLoadedId[47] = 0;
    }
    if (sndBankBuf[48]) {
        sceSsUnbindSoundData(sndBankSsId[48]);
        if (sndBankBuf[48]) {
            sysMemFree_0(sndBankBuf[48]);
        }
        sndBankBuf[48] = 0;
        sndBankLoadedId[48] = 0;
    }
    if (sndBankBuf[49]) {
        sceSsUnbindSoundData(sndBankSsId[49]);
        if (sndBankBuf[49]) {
            sysMemFree_0(sndBankBuf[49]);
        }
        sndBankBuf[49] = 0;
        sndBankLoadedId[49] = 0;
    }
    if (sndBankBuf[50]) {
        sceSsUnbindSoundData(sndBankSsId[50]);
        if (sndBankBuf[50]) {
            sysMemFree_0(sndBankBuf[50]);
        }
        sndBankBuf[50] = 0;
        sndBankLoadedId[50] = 0;
    }
    if (sndBankBuf[51]) {
        sceSsUnbindSoundData(sndBankSsId[51]);
        if (sndBankBuf[51]) {
            sysMemFree_0(sndBankBuf[51]);
        }
        sndBankBuf[51] = 0;
        sndBankLoadedId[51] = 0;
    }
    if (sndBankBuf[52]) {
        sceSsUnbindSoundData(sndBankSsId[52]);
        if (sndBankBuf[52]) {
            sysMemFree_0(sndBankBuf[52]);
        }
        sndBankBuf[52] = 0;
        sndBankLoadedId[52] = 0;
    }
    if (sndBankBuf[53]) {
        sceSsUnbindSoundData(sndBankSsId[53]);
        if (sndBankBuf[53]) {
            sysMemFree_0(sndBankBuf[53]);
        }
        sndBankBuf[53] = 0;
        sndBankLoadedId[53] = 0;
    }
    if (sndBankBuf[54]) {
        sceSsUnbindSoundData(sndBankSsId[54]);
        if (sndBankBuf[54]) {
            sysMemFree_0(sndBankBuf[54]);
        }
        sndBankBuf[54] = 0;
        sndBankLoadedId[54] = 0;
    }
    if (sndBankBuf[55]) {
        sceSsUnbindSoundData(sndBankSsId[55]);
        if (sndBankBuf[55]) {
            sysMemFree_0(sndBankBuf[55]);
        }
        sndBankBuf[55] = 0;
        sndBankLoadedId[55] = 0;
    }
    if (sndBankBuf[56]) {
        sceSsUnbindSoundData(sndBankSsId[56]);
        if (sndBankBuf[56]) {
            sysMemFree_0(sndBankBuf[56]);
        }
        sndBankBuf[56] = 0;
        sndBankLoadedId[56] = 0;
    }
    if (sndBankBuf[57]) {
        sceSsUnbindSoundData(sndBankSsId[57]);
        if (sndBankBuf[57]) {
            sysMemFree_0(sndBankBuf[57]);
        }
        sndBankBuf[57] = 0;
        sndBankLoadedId[57] = 0;
    }
    if (sndBankBuf[58]) {
        sceSsUnbindSoundData(sndBankSsId[58]);
        if (sndBankBuf[58]) {
            sysMemFree_0(sndBankBuf[58]);
        }
        sndBankBuf[58] = 0;
        sndBankLoadedId[58] = 0;
    }
    if (sndBankBuf[59]) {
        sceSsUnbindSoundData(sndBankSsId[59]);
        if (sndBankBuf[59]) {
            sysMemFree_0(sndBankBuf[59]);
        }
        sndBankBuf[59] = 0;
        sndBankLoadedId[59] = 0;
    }
    if (sndBankBuf[60]) {
        sceSsUnbindSoundData(sndBankSsId[60]);
        if (sndBankBuf[60]) {
            sysMemFree_0(sndBankBuf[60]);
        }
        sndBankBuf[60] = 0;
        sndBankLoadedId[60] = 0;
    }
    if (sndBankBuf[61]) {
        sceSsUnbindSoundData(sndBankSsId[61]);
        if (sndBankBuf[61]) {
            sysMemFree_0(sndBankBuf[61]);
        }
        sndBankBuf[61] = 0;
        sndBankLoadedId[61] = 0;
    }
    if (sndBankBuf[62]) {
        sceSsUnbindSoundData(sndBankSsId[62]);
        if (sndBankBuf[62]) {
            sysMemFree_0(sndBankBuf[62]);
        }
        sndBankBuf[62] = 0;
        sndBankLoadedId[62] = 0;
    }
    if (sndBankBuf[63]) {
        sceSsUnbindSoundData(sndBankSsId[63]);
        if (sndBankBuf[63]) {
            sysMemFree_0(sndBankBuf[63]);
        }
        sndBankBuf[63] = 0;
        sndBankLoadedId[63] = 0;
    }
    if (sndBankBuf[64]) {
        sceSsUnbindSoundData(sndBankSsId[64]);
        if (sndBankBuf[64]) {
            sysMemFree_0(sndBankBuf[64]);
        }
        sndBankBuf[64] = 0;
        sndBankLoadedId[64] = 0;
    }
}

INCLUDE_ASM(sndFreeAllBanks);
INCLUDE_ASM(sndLoadUnitBank);
INCLUDE_ASM(sndLoadComBank);
INCLUDE_ASM(sndLoadBtlBanks);

void sndFreeFieldBank(void)
{
    if (sndBankBuf[32] != 0) {
        sceSsUnbindSoundData(sndBankSsId[32]);
        if (sndBankBuf[32] != 0)
            sysMemFree_0((void *)sndBankBuf[32]);
        sndBankBuf[32] = 0;
        sndBankLoadedId[32] = 0;
    }
}

INCLUDE_ASM(sndFreeSubBanks);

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

#ifdef NON_MATCHING
/* 174 of 190 words differ: retest */
void sndLoadEventBanks(s16 eventId)
{
    u32 size;
    void *pack;
    void *head;
    void *body;
    s32 i;
    s32 n;
    s32 slot;
    s32 start;
    s32 len;
    u16 *p;
    u16 id;
    u16 bank;
    s32 *file;

    for (i = 0; i < 32; i++) {
        if (sndEventSeSlots[i] != NULL) {
            sceSsUnbindSoundData(sndBankSsId[i + 33]);
            if (sndEventSeSlots[i] != NULL) {
                sysMemFree_0(sndEventSeSlots[i]);
            }
            sndEventSeSlots[i] = NULL;
            sndBankLoadedId[i + 33] = 0;
        }
    }
    if (fldLocation.sndEventSoundOn && !cmbGetExitEvent()) {
        do {
            sysWaitFrame(0);
        } while (fileUpdateLoadByIdAlloc(0x32C8, &pack, &size, 0, 0x1D7F0) != 1);
        sndBindSeBank(33, pack);
        return;
    }
    id = sndEventBankList[0];
    bank = sndEventBankList[1];
    if (id == 0xFFFF) {
        return;
    }
    p = &sndEventBankList[2];
    n = 0;
    do {
        if (id != (u16)eventId) {
            goto next;
        }
        for (i = 0; i < 32; i++) {
            if (sndEventSeSlots[i] != NULL && sndBankLoadedId[i + 33] == bank) {
                goto next;
            }
        }
        file = &((s32 *)sndEventSeFileTable)[(bank & 0xFFF) * 2];
        start = file[0];
        if (start == 0) {
            goto next;
        }
        len = file[1] - start;
        slot = (s16)(n + 33);
        if (n == 32) {
            goto next;
        }
        do {
            sysWaitFrame(0);
        } while (fileUpdateLoadByIdAlloc(0x1B5A, &pack, &size, start, len) != 1);
        packGetEntry(pack, 0, &head, sndBankHeadSize);
        packGetEntry(pack, 1, &body, &sndBankBodySize);
        sndBankHead[slot] = (s32)head;
        n++;
        sndBankBody[slot] = (s32)body;
        sndBankBuf[slot] = head;
        sndBankState[slot] = 0;
        sndBankSsId[slot] = sceSsBindSoundData(&sndBankSsData + slot, (s32)head, (s32)body);
        sndBankLoadedId[slot] = bank;
        sndBankBuf[slot] = pack;
    next:
        id = p[0];
        bank = p[1];
        p += 2;
    } while (id != 0xFFFF);
}
#else
INCLUDE_ASM(sndLoadEventBanks);
#endif

#ifdef NON_MATCHING
/* 147 of 149 words differ: functionally complete; target reads sndEventSoundOn via fldLocation base (+0x2474), ours separate lui: stack/regs shift everything */
s32 sndRequestEventSound(s32 id, s32 vol)
{
    s32 bgm;
    s32 cur;
    s32 idx;
    s32 i;

    if (fldLocation.sndEventSoundOn && !cmbGetExitEvent()) {
        if (id < 288) {
            return sndStreamRequestWait(id, 0, 0x8000);
        }
        return id < 288;
    }
    if (id < 0) {
        return id - 4096;
    }
    if ((u32)(id - 4096) < 0x803) {
        bgm = fldGetMapBgmId(id);
        if (bgm < 0) {
            return bgm;
        }
    } else {
        idx = id & 0x1FF;
        if (idx >= 0x171) {
            idx = 0;
        }
        bgm = sndEventBgmTable[idx];
        if ((u32)(bgm + 3) < 2) {
            if (bgm == -2) {
                sndLoadEventBanks(fldLocation.eflwEventId);
            }
            if (id == 12636 && vol >= 0x4000) {
                for (i = 33; i < 65; i++) {
                    if (sndEventSeSlots[i - 33] != NULL && sndBankLoadedId[i] == 12636) {
                        if (i >= 0) {
                            s32 r;

                            sndSeVolume >>= 3;
                            r = sndFadeSe(i, 0, 127, 60);
                            sndSeVolume = 3200;
                            return r;
                        }
                        break;
                    }
                }
            }
            sndPlayEventSe(id);
            sndSeVolume = 3200;
            return 147718144;
        }
        if (bgm < 0) {
            return -2;
        }
    }
    if (sndStreamCheckActive(0)) {
        cur = sndStreamGetIndex(0);
        if (sysGetConfig(1)) {
            idx = bgm + 144;
            if ((u32)bgm >= 0x90) {
                idx = bgm;
            }
        } else {
            idx = bgm - 144;
            if ((u32)(bgm - 144) >= 0x90) {
                idx = bgm;
            }
        }
        if (idx == cur) {
            return (s32)sndStreamFadeVolume(vol, 10, 0);
        }
    }
    return sndPlayBgm(bgm, 0, vol);
}
#else
INCLUDE_ASM(sndRequestEventSound);
#endif

void sndPlayEventSoundVol(s32 id, s32 vol)
{
    sndRequestEventSound(id, vol);
}

void sndPlayEventSound(s32 id)
{
    sndRequestEventSound(id, 0x8000);
}

#ifdef NON_MATCHING
/* 35 words off; same size, with BGM table lookup scheduling and cold tail order differences */
void sndControlEventSound(s32 id, s32 fade, s32 vol, s32 time)
{
    s32 level = 0;
    s32 index;
    s32 bank;
    s32 bgmIndex;
    void **slot;
    s32 *loadedId;
    u32 voice;

    if (vol != 0) {
        level = (s32)((u32)vol << 15) / 127;
    }
    bgmIndex = id & 0xFFF;
    if ((id & 0xF000) == 0x1000) {
        goto stream;
    }
    if (bgmIndex < 0x171) {
        goto bgm;
    }
search:
    slot = sndEventSeSlots;
    loadedId = &sndBankLoadedId[33];
    index = 0;
    do {
        bank = index + 33;
        if (*slot++ != NULL && id == *loadedId) {
            goto found;
        }
        ++loadedId;
    } while (++index != 32);
    return;

found:
    if (bank < 0) {
        return;
    }
    if (fade != 0) {
        sndFadeSe(bank, 0, vol, time);
        return;
    }
    sndNoteKey = bank << 8;
    sceKernelWaitSemaCB(sndSema, 1, NULL);
    voice = 0;
    if (bank == 0) {
        goto noteOff;
    }
    voice = 1;
    if (bank == 2) {
        goto noteOff;
    }
    voice = 2;
    if (bank == 3) {
        goto noteOff;
    }
    voice = 3;
    if ((u32)(index + 29) < 12) {
        goto noteOff;
    }
    voice = (u32)(index + 17) < 16 ? 4 : 0;
noteOff:
    sceSsNoteOff(voice, 0x40, sndNoteKey);
    sceKernelSignalSema(sndSema, 1);
    return;

bgm:
    if (__builtin_expect(sndEventBgmTable[bgmIndex] < 0, 0)) {
        goto search;
    }
    if (__builtin_expect(vol != 0, 0)) {
        goto changeVolume;
    }
    if (__builtin_expect(fade == 0, 0)) {
        goto stop;
    }
    sndStreamStopFade(0);
    return;
stream:
    if (vol == 0) {
        goto stop;
    }
changeVolume:
    if (sndStreamCheckActive(0) == 0) {
        goto request;
    }
    sndStreamFadeVolume(level, time, 0);
    return;
stop:
    sndStreamStop(0);
    return;
request:
    sndRequestEventSound(id, level);
}
#else
INCLUDE_ASM(sndControlEventSound);
#endif

void sndFadeEventSound(s32 id, s32 vol, s32 time)
{
    sndControlEventSound(id, 1, vol, time);
}

void sndStopEventSound(s32 id)
{
    sndControlEventSound(id, 0, 0, 0);
}

void sndFreeSeBank()
{
  if (sndBankBuf[33])
  {
    sceSsUnbindSoundData(sndBankSsId[33]);
    if (sndBankBuf[33])
      sysMemFree_0(sndBankBuf[33]);
    sndBankBuf[33] = 0;
    sndBankLoadedId[33] = 0;
  }
}

INCLUDE_ASM(sndLoadEventBank);

#ifdef NON_MATCHING
/* loop-invariant addresses, register allocation and bind setup scheduling (52 words differ) */
void sndLoadCommonEventBanks(void)
{
    void **slot = sndEventSeSlots;
    s32 *loaded = &sndBankLoadedId[33];
    void **end = sndEventSeSlots + 32;
    s32 *ssId = &sndBankSsId[33];
    u16 id;
    u16 file;
    const sndCommonEventBank_t *entry;
    s32 (*files)[2];
    s32 count;

    do {
        if (*slot != NULL) {
            sceSsUnbindSoundData(*ssId);
            if (*slot != NULL) {
                sysMemFree_0(*slot);
            }
            *slot = NULL;
            *loaded = 0;
        }
        slot++;
        loaded++;
        ssId++;
    } while (slot != end);

    id = sndCommonBankList->id;
    file = sndCommonBankList->file;
    if (id == 0xFFFF) {
        return;
    }
    files = sndEventSeFileTable;
    entry = sndCommonEventBanksTable;
    count = 0;
    do {
        const s32 *range = files[file & 0xFFF];
        s32 start = range[0];
        if (start != 0) {
            s32 length = range[1] - start;
            s16 bank = count + 33;
            if (count != 32) {
                u32 size;
                void *pack;
                void *head;
                void *body;
                sceSsBindSoundDataWork_t *work;
                u32 **buffer;
                s32 ss;
                do {
                    sysWaitFrame(0);
                } while (fileUpdateLoadByIdAlloc(0x1B5A, &pack, &size, start, length) != 1);
                packGetEntry(pack, 0, &head, sndBankHeadSize);
                packGetEntry(pack, 1, &body, &sndBankBodySize);
                work = &sndBankSsData[bank];
                buffer = &sndBankBuf[bank];
                sndBankState[bank] = NULL;
                count++;
                *buffer = sndBankHead[bank] = head;
                sndBankBody[bank] = body;
                ss = sceSsBindSoundData(work, head, body);
                sndBankSsId[bank] = ss;
                sndBankLoadedId[bank] = id;
                *buffer = pack;
            }
        }
        id = entry->id;
        file = entry->file;
        entry++;
    } while (id != 0xFFFF);
}
#else
INCLUDE_ASM(sndLoadCommonEventBanks);
#endif
