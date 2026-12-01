#include "common.h"
#include "lib/sceSs/sceSs.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysMain.h"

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
INCLUDE_ASM(sndStopSe);
INCLUDE_ASM(sndEnd);
INCLUDE_ASM(sndGetBgmId);
INCLUDE_ASM(sndWaitStream);
INCLUDE_ASM(sndInitWork);
INCLUDE_ASM(sndInitSystemSe);
INCLUDE_ASM(sndLoadVelvetBank);
INCLUDE_ASM(sndLoadTimeaBank);
INCLUDE_ASM(sndPlayBgm);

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
INCLUDE_ASM(sndCheckEventSound);
INCLUDE_ASM(sndUpdateSeFades);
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
