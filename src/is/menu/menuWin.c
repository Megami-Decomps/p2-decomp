#include "common.h"
#include "lib/sceGiq/sceGiq.h"
#include "menu/menuWin.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"

INCLUDE_DATA(datRumorDescs);
INCLUDE_DATA(datRumorDesc_DummyId72);
INCLUDE_DATA(datRumorDesc_ShiraishiRamenRumor);
INCLUDE_DATA(datRumorDesc_ClairDeLuneRumor);
INCLUDE_DATA(datRumorDesc_WasteTreatmentPlantAtTheFactory);
INCLUDE_DATA(datRumorDesc_HiddenRoomAtTheFactory);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryFlowerId67);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryFlowerId66);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryFlowerId65);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryFlowerId64);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryFlowerId63);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryFlowerId62);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryFlowerId61);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryFistId60);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryFistId59);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryFistId58);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryFistId57);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryFistId56);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryFistId55);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryFistId54);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryCaseId53);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryCaseId52);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryCaseId51);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryCaseId50);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryCaseId49);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryCaseId48);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryCaseId47);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryGunId46);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryGunId45);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryGunId44);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryGunId43);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryGunId42);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryGunId41);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryGunId40);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryKatanaId39);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryKatanaId38);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryKatanaId37);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryKatanaId36);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryKatanaId35);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryKatanaId34);
INCLUDE_DATA(datRumorDesc_RumoredLegendaryKatanaId33);
INCLUDE_DATA(datRumorDesc_SuccubusCanUseSuperMegidoId32);
INCLUDE_DATA(datRumorDesc_SuccubusCanUseSuperMegidoId31);
INCLUDE_DATA(datRumorDesc_SuccubusCanUseSuperMegidoId30);
INCLUDE_DATA(datRumorDesc_SuccubusCanUseAnAmazingSkill);
INCLUDE_DATA(datRumorDesc_DemeterCanUseUltraFreilaId28);
INCLUDE_DATA(datRumorDesc_DemeterCanUseUltraFreilaId27);
INCLUDE_DATA(datRumorDesc_DemeterCanUseUltraFreilaId26);
INCLUDE_DATA(datRumorDesc_DemeterCanUseAnAmazingSkill);
INCLUDE_DATA(datRumorDesc_KanaloaCanUseWondrousAquesId24);
INCLUDE_DATA(datRumorDesc_KanaloaCanUseWondrousAquesId23);
INCLUDE_DATA(datRumorDesc_KanaloaCanUseWondrousAquesId22);
INCLUDE_DATA(datRumorDesc_KanaloaCanUseAnAmazingSkill);
INCLUDE_DATA(datRumorDesc_AnkouCanUseHyperZiongaId20);
INCLUDE_DATA(datRumorDesc_AnkouCanUseHyperZiongaId19);
INCLUDE_DATA(datRumorDesc_AnkouCanUseHyperZiongaId18);
INCLUDE_DATA(datRumorDesc_AnkouCanUseAnAmazingSkill);
INCLUDE_DATA(datRumorDesc_BarbatosCanUseGreatMagnusId16);
INCLUDE_DATA(datRumorDesc_BarbatosCanUseGreatMagnusId15);
INCLUDE_DATA(datRumorDesc_BarbatosCanUseGreatMagnusId14);
INCLUDE_DATA(datRumorDesc_BarbatosCanUseAnAmazingSkill);
INCLUDE_DATA(datRumorDesc_StymphalidesCanUseDynamicGarulaId12);
INCLUDE_DATA(datRumorDesc_StymphalidesCanUseDynamicGarulaId11);
INCLUDE_DATA(datRumorDesc_StymphalidesCanUseDynamicGarulaId10);
INCLUDE_DATA(datRumorDesc_StymphalidesCanUseAnAmazingSkill);
INCLUDE_DATA(datRumorDesc_JackFrostCanUseAtomicBufulaId8);
INCLUDE_DATA(datRumorDesc_JackFrostCanUseAtomicBufulaId7);
INCLUDE_DATA(datRumorDesc_JackFrostCanUseAtomicBufulaId6);
INCLUDE_DATA(datRumorDesc_JackFrostCanUseAnAmazingSkill);
INCLUDE_DATA(datRumorDesc_PyroJackCanUseDynamicAgilaoId4);
INCLUDE_DATA(datRumorDesc_PyroJackCanUseDynamicAgilaoId3);
INCLUDE_DATA(datRumorDesc_PyroJackCanUseDynamicAgilaoId2);
INCLUDE_DATA(datRumorDesc_PyroJackCanUseAnAmazingSkill);
INCLUDE_DATA(datRumorDesc_DummyId0);
INCLUDE_DATA(datRumorNames);
INCLUDE_DATA(datRumorName_DummyId72);
INCLUDE_DATA(datRumorName_ShiraishiRamenRumor);
INCLUDE_DATA(datRumorName_ClairDeLuneRumor);
INCLUDE_DATA(datRumorName_WasteTreatmentPlantAtTheFactory);
INCLUDE_DATA(datRumorName_HiddenRoomAtTheFactory);
INCLUDE_DATA(datRumorName_RumoredLegendaryFlowerId67);
INCLUDE_DATA(datRumorName_RumoredLegendaryFlowerId66);
INCLUDE_DATA(datRumorName_RumoredLegendaryFlowerId65);
INCLUDE_DATA(datRumorName_RumoredLegendaryFlowerId64);
INCLUDE_DATA(datRumorName_RumoredLegendaryFlowerId63);
INCLUDE_DATA(datRumorName_RumoredLegendaryFlowerId62);
INCLUDE_DATA(datRumorName_RumoredLegendaryFlowerId61);
INCLUDE_DATA(datRumorName_RumoredLegendaryFistId60);
INCLUDE_DATA(datRumorName_RumoredLegendaryFistId59);
INCLUDE_DATA(datRumorName_RumoredLegendaryFistId58);
INCLUDE_DATA(datRumorName_RumoredLegendaryFistId57);
INCLUDE_DATA(datRumorName_RumoredLegendaryFistId56);
INCLUDE_DATA(datRumorName_RumoredLegendaryFistId55);
INCLUDE_DATA(datRumorName_RumoredLegendaryFistId54);
INCLUDE_DATA(datRumorName_RumoredLegendaryCaseId53);
INCLUDE_DATA(datRumorName_RumoredLegendaryCaseId52);
INCLUDE_DATA(datRumorName_RumoredLegendaryCaseId51);
INCLUDE_DATA(datRumorName_RumoredLegendaryCaseId50);
INCLUDE_DATA(datRumorName_RumoredLegendaryCaseId49);
INCLUDE_DATA(datRumorName_RumoredLegendaryCaseId48);
INCLUDE_DATA(datRumorName_RumoredLegendaryCaseId47);
INCLUDE_DATA(datRumorName_RumoredLegendaryGunId46);
INCLUDE_DATA(datRumorName_RumoredLegendaryGunId45);
INCLUDE_DATA(datRumorName_RumoredLegendaryGunId44);
INCLUDE_DATA(datRumorName_RumoredLegendaryGunId43);
INCLUDE_DATA(datRumorName_RumoredLegendaryGunId42);
INCLUDE_DATA(datRumorName_RumoredLegendaryGunId41);
INCLUDE_DATA(datRumorName_RumoredLegendaryGunId40);
INCLUDE_DATA(datRumorName_RumoredLegendaryKatanaId39);
INCLUDE_DATA(datRumorName_RumoredLegendaryKatanaId38);
INCLUDE_DATA(datRumorName_RumoredLegendaryKatanaId37);
INCLUDE_DATA(datRumorName_RumoredLegendaryKatanaId36);
INCLUDE_DATA(datRumorName_RumoredLegendaryKatanaId35);
INCLUDE_DATA(datRumorName_RumoredLegendaryKatanaId34);
INCLUDE_DATA(datRumorName_RumoredLegendaryKatanaId33);
INCLUDE_DATA(datRumorName_SuccubusCanUseSuperMegidoId32);
INCLUDE_DATA(datRumorName_SuccubusCanUseSuperMegidoId31);
INCLUDE_DATA(datRumorName_SuccubusCanUseSuperMegidoId30);
INCLUDE_DATA(datRumorName_SuccubusCanUseAnAmazingSkill);
INCLUDE_DATA(datRumorName_DemeterCanUseUltraFreilaId28);
INCLUDE_DATA(datRumorName_DemeterCanUseUltraFreilaId27);
INCLUDE_DATA(datRumorName_DemeterCanUseUltraFreilaId26);
INCLUDE_DATA(datRumorName_DemeterCanUseAnAmazingSkill);
INCLUDE_DATA(datRumorName_KanaloaCanUseWondrousAquesId24);
INCLUDE_DATA(datRumorName_KanaloaCanUseWondrousAquesId23);
INCLUDE_DATA(datRumorName_KanaloaCanUseWondrousAquesId22);
INCLUDE_DATA(datRumorName_KanaloaCanUseAnAmazingSkill);
INCLUDE_DATA(datRumorName_AnkouCanUseHyperZiongaId20);
INCLUDE_DATA(datRumorName_AnkouCanUseHyperZiongaId19);
INCLUDE_DATA(datRumorName_AnkouCanUseHyperZiongaId18);
INCLUDE_DATA(datRumorName_AnkouCanUseAnAmazingSkill);
INCLUDE_DATA(datRumorName_BarbatosCanUseGreatMagnusId16);
INCLUDE_DATA(datRumorName_BarbatosCanUseGreatMagnusId15);
INCLUDE_DATA(datRumorName_BarbatosCanUseGreatMagnusId14);
INCLUDE_DATA(datRumorName_BarbatosCanUseAnAmazingSkill);
INCLUDE_DATA(datRumorName_StymphalidesCanUseDynamicGarulaId12);
INCLUDE_DATA(datRumorName_StymphalidesCanUseDynamicGarulaId11);
INCLUDE_DATA(datRumorName_StymphalidesCanUseDynamicGarulaId10);
INCLUDE_DATA(datRumorName_StymphalidesCanUseAnAmazingSkill);
INCLUDE_DATA(datRumorName_JackFrostCanUseAtomicBufulaId8);
INCLUDE_DATA(datRumorName_JackFrostCanUseAtomicBufulaId7);
INCLUDE_DATA(datRumorName_JackFrostCanUseAtomicBufulaId6);
INCLUDE_DATA(datRumorName_JackFrostCanUseAnAmazingSkill);
INCLUDE_DATA(datRumorName_PyroJackCanUseDynamicAgilaoId4);
INCLUDE_DATA(datRumorName_PyroJackCanUseDynamicAgilaoId3);
INCLUDE_DATA(datRumorName_PyroJackCanUseDynamicAgilaoId2);
INCLUDE_DATA(datRumorName_PyroJackCanUseAnAmazingSkill);
INCLUDE_DATA(datRumorName_DummyId0);
INCLUDE_DATA(datDigitNames);
INCLUDE_DATA(datQuestHelpTexts);
INCLUDE_DATA(datQuestBgNames);
INCLUDE_DATA(datModelNames);
INCLUDE_DATA(datFaceNames);
INCLUDE_DATA(datQuestBgmNames);
INCLUDE_DATA(datCardEffectTexts);
INCLUDE_DATA(datQuestMenuNames);
INCLUDE_DATA(datAilmentTexts);
INCLUDE_DATA(datBtlHelpTexts);
INCLUDE_DATA(datBtlMesTexts);
INCLUDE_DATA(datBtlMenuNames);
INCLUDE_DATA(datElementNames);
INCLUDE_DATA(datStatBonusNames);
INCLUDE_DATA(datArcanaNames);
INCLUDE_DATA(datPartyProfiles);
INCLUDE_DATA(datFusionSpellDescs);
INCLUDE_DATA(datSkillExDescs);
INCLUDE_DATA(datSkillDescs);
INCLUDE_DATA(datSkillNames);
INCLUDE_DATA(datItemDescs);
INCLUDE_DATA(datItemNames);
INCLUDE_DATA(datFoodDescs);
INCLUDE_DATA(datFoodNames);
INCLUDE_DATA(datKeyItemDescs);
INCLUDE_DATA(datKeyItemNames);
INCLUDE_DATA(datCardDescs);
INCLUDE_DATA(datCardNames);
INCLUDE_DATA(datBossNames);
INCLUDE_DATA(datPartyNames);
INCLUDE_DATA(datPersonaDescs);
INCLUDE_DATA(datPersonaNames);
INCLUDE_DATA(datDemonDescs);
INCLUDE_DATA(datDemonNames);
INCLUDE_DATA(menuAffinityGlyph_Weak);
INCLUDE_DATA(menuAffinityGlyph_Resist);
INCLUDE_DATA(menuAffinityGlyph_Absorb);
INCLUDE_DATA(menuAffinityGlyph_Reflect);
INCLUDE_DATA(menuAffinityGlyph_Null);
INCLUDE_DATA(menuAffinityGlyph_None);
INCLUDE_DATA(shopBuyTotal_Mind);
INCLUDE_DATA(menuAffinityGlyph_Nerve);
INCLUDE_DATA(shopBuyTotal_Almighty);
INCLUDE_DATA(shopBuyTotal_Dark);
INCLUDE_DATA(shopBuyTotal_Light);
INCLUDE_DATA(shopBuyTotal_Nuclear);
INCLUDE_DATA(shopBuyTotal_Elec);
INCLUDE_DATA(shopBuyTotal_Ice);
INCLUDE_DATA(shopBuyTotal_Earth);
INCLUDE_DATA(shopBuyTotal_Wind);
INCLUDE_DATA(shopBuyTotal_Water);
INCLUDE_DATA(shopBuyTotal_Fire);
INCLUDE_DATA(menuAffinityGlyph_Tech);
INCLUDE_DATA(shopBuyTotal_Throw);
INCLUDE_DATA(shopBuyTotal_Strike);
INCLUDE_DATA(shopBuyTotal_Missile);
INCLUDE_DATA(shopBuyTotal_Sword);

char *datGetName(s32 a1, s32 index)
{
    s32 v3;

    switch (a1) {
    case 0:
        if (index >= 160) {
            return NULL;
        }
        return datDemonNames[index];
    case 1:
        if (index >= 145) {
            return NULL;
        }
        return datDemonDescs[index];
    case 2:
        if (index >= 150) {
            return NULL;
        }
        return datPersonaNames[index];
    case 3:
        if (index >= 150) {
            return NULL;
        }
        return datPersonaDescs[index];
    case 4:
        if (index >= 8) {
            return NULL;
        }
        return datPartyNames[index];
    case 5:
        if (index >= 64) {
            return NULL;
        }
        return datBossNames[index];
    case 6:
        if (index >= 125) {
            return NULL;
        }
        return datCardNames[index];
    case 7:
        if (index >= 125) {
            return NULL;
        }
        return datCardDescs[index];
    case 8:
        if (index >= 46) {
            return NULL;
        }
        return datKeyItemNames[index];
    case 9:
        if (index >= 46) {
            return NULL;
        }
        return datKeyItemDescs[index];
    case 10:
        if (index >= 49) {
            return NULL;
        }
        return datFoodNames[index];
    case 11:
        if (index >= 49) {
            return NULL;
        }
        return datFoodDescs[index];
    case 12:
        if (index >= 714) {
            return NULL;
        }
        return datItemNames[index];
    case 13:
        if (index >= 714) {
            return NULL;
        }
        return datItemDescs[index];
    case 14:
        if (index >= 401) {
            return NULL;
        }
        return datSkillNames[index];
    case 15:
        v3 = index - 368;
        if (index < 368) {
            if (index >= 256) {
                return NULL;
            }
            return datSkillDescs[index];
        }
        if (v3 >= 32) {
            return NULL;
        }
        return datSkillExDescs[v3];
    case 16:
        if (index >= 112) {
            return NULL;
        }
        return datFusionSpellDescs[index];
    case 17:
        if (index >= 32) {
            return NULL;
        }
        return datSkillExDescs[index];
    case 18:
        if (index >= 14) {
            return NULL;
        }
        return datPartyProfiles[index];
    case 19:
        if (index >= 34) {
            return NULL;
        }
        return datArcanaNames[index];
    case 20:
        if (index >= 6) {
            return NULL;
        }
        return datStatBonusNames[index];
    case 21:
        if (index >= 66) {
            return NULL;
        }
        return datElementNames[index];
    case 22:
        if (index >= 128) {
            return NULL;
        }
        return datBtlMenuNames[index];
    case 23:
        if (index >= 16) {
            return NULL;
        }
        return datBtlMesTexts[index];
    case 24:
        if (index >= 44) {
            return NULL;
        }
        return datBtlHelpTexts[index];
    case 25:
        if (index >= 13) {
            return NULL;
        }
        return datAilmentTexts[index];
    case 26:
        if (index >= 157) {
            return NULL;
        }
        return datQuestMenuNames[index];
    case 27:
        if (index >= 125) {
            return NULL;
        }
        return datCardEffectTexts[index];
    case 28:
        if (index >= 65) {
            return NULL;
        }
        return datQuestBgmNames[index];
    case 29:
        if (index >= 102) {
            return NULL;
        }
        return datFaceNames[index];
    case 30:
        if (index >= 134) {
            return NULL;
        }
        return datModelNames[index];
    case 31:
        if (index >= 31) {
            return NULL;
        }
        return datQuestBgNames[index];
    case 32:
        if (index >= 106) {
            return NULL;
        }
        return datQuestHelpTexts[index];
    case 33:
        if (index >= 11) {
            return NULL;
        }
        return datDigitNames[index];
    case 34:
        if (index >= 73) {
            return NULL;
        }
        return datRumorNames[index];
    case 35:
        if (index >= 73) {
            return NULL;
        }
        return datRumorDescs[index];
    default:
        return NULL;
    }
}

INCLUDE_DATA(D_08BF9B0C);

#ifdef NON_MATCHING
/* 66 of 66 words differ: frame 48 vs ours 64: retail loop uses count s18=end-first and first+count compare, 7 saved regs; i != end form uses 8 */
void drawLoadPictureRangeById(u16 id, s32 a2, s32 first, s32 end, s32 base)
{
    s32 slot;
    s32 i;
    u32 *buf;
    u32 size[3];

    do {
        sysWaitFrame(0);
    } while (fileUpdateLoadByIdAlloc(id, (void **)&buf, size, 0, a2) != 1);
    slot = first + base;
    if (first < end) {
        i = first;
        do {
            sysWaitFrame(0);
            drawFreePicture(slot);
            drawLoadPictureFile(buf, slot++, i++);
        } while (i != end);
    }
    fileFreeBuf(buf);
}
#else
INCLUDE_ASM(drawLoadPictureRangeById);
#endif

#ifdef NON_MATCHING
/* 7 of 54 words differ: retail has null-result exit as trailing block (beqz in delay with lw ra); ours emits exit inline; if(result)/return NULL tried */
u8 *drawLoadPictureRangeByIdDraw(s32 index)
{
    u8 *result;
    sceGiqImage_t *palette;
    char *clut;
    u32 *dst;
    u32 *src;
    s32 n;

    result = (u8 *)drawGetPictureEntry(index);
    if (result != NULL) {
        palette = sceGiqPictureGetPalette((sceGiqPicture_t *)result);
        sceGiqImageGetWidth(palette, 0);
        sceGiqImageGetHeight(palette, 0);
        clut = sysMemZalloc(0x800);
        src = (u32 *)sceGiqPictureGetPalettePixels((sceGiqPicture_t *)drawGetPictureEntry(index), 0, 0);
        dst = (u32 *)clut;
        n = 256;
        do {
            n--;
            *dst = *src;
            dst[256] = (*src++ & 0xFF000000) | 0xFFFFFF;
            dst++;
        } while (n);
        return drawSetPictureClut(index, (s32)clut, 256, 2);
    }
    return NULL;
}
#else
INCLUDE_ASM(drawLoadPictureRangeByIdDraw);
#endif

void sysGameInitLoad(void)
{
  drawLoadPictureRangeById(0xE, 1184960, 0, 51, 6);
  drawLoadPictureRangeById(8, 324672, 0, 43, 58);
  drawLoadPictureRangeById(4, 582384, 0, 33, 102);
  drawLoadPictureRangeById(0xB, 46272, 0, 10, 136);
  drawLoadPictureRangeById(7, 145424, 0, 47, 147);
  drawLoadPictureRangeById(0x11, 3760, 0, 4, 195);
  drawLoadPictureRangeById(0xF, 23856, 0, 14, 200);
  drawLoadPictureRangeById(5, 69376, 0, 3, 215);
  drawLoadPictureRangeById(2, 207072, 0, 21, 219);
  drawLoadPictureRangeByIdDraw(94);
  drawLoadPictureRangeByIdDraw(95);
  drawLoadPictureRangeByIdDraw(96);
  drawLoadPictureRangeByIdDraw(97);
  drawLoadPictureRangeByIdDraw(98);
  drawLoadPictureRangeByIdDraw(99);
}

INCLUDE_ASM(menuResetWork);
INCLUDE_ASM(menuGetWin);
INCLUDE_ASM(menuGetWinUpdate);
