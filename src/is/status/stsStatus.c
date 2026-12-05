#include "common.h"
#include "battle/btlBgTable22.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlMain.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/frmForm.h"
#include "casino/bjBlackjack.h"
#include "effect/efcGry.h"
#include "effect/efcSealsRaid.h"
#include "event/evtScript.h"
#include "facility/fclPersona.h"
#include "field/fldAutoMap.h"
#include "field/fldQuest.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "menu/menuWin.h"
#include "quest/qstDraw.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"
#include "status/stsStatus.h"
#include "system/sysMain.h"

static inline void stsGetEnemyResist(s32 unit, s32 *resist)
{
    sysGameRec_t *status = stsStatusUnit + unit;
    *resist = datGetEnemyRec(status->id & 0xFFF)->resist;
    datGetEnemyRec(status->id & 0xFFF);
}

void stsSetupStatusObjsCore(u8 unit, s8 kind)
{
    s32 resist;
    s32 index = unit;
    s16 hpMax;
    s32 *classObj;

    switch ((u8)kind) {
    case 0:
        stsGetEnemyResist(index, &resist);
        break;
    case 1:
        resist = (u8)datGetResistId(stsStatusUnit[index].id);
        break;
    case 2:
        resist = (u8)datGetResistId(sysGameWork.table[stsStatusUnit[index].persona].id & 0x7FFF);
        break;
    default:
        resist = 0;
        break;
    }
    hpMax = stsStatusUnit[index].hpMax;
    if (hpMax == -1) {
        goto empty;
    }
    classObj = &stsStatusClassObj[index];
    if (*classObj == -1) {
        *classObj = evtMesWinCreate(evtMesGetEntry((evtMesGetEntryWork_t *)0x8018E200, resist), -320, 42);
    }
    stsStatusEmptyObj[index] = NULL;
    return;
empty:
    stsStatusEmptyObj[index] = evtMesTextCreateEvent(evtMesGetEntry((evtMesGetEntryWork_t *)0x801BF100, 0), 4, 47, 1, 1);
    stsStatusClassObj[index] = hpMax;
}

INCLUDE_ASM(stsDrawStatusResist);

void stsDrawStatusResistNop(void)
{
}

void stsDrawStatusBasicPreNop(void)
{
}

#ifdef NON_MATCHING
/* 696 real diffs: block layout, scheduling and saved registers; one aligned literal relocation */
void stsDrawStatusBasic(u32 layer, s32 x, s32 y, u8 unit, u8 kind, s32 full, s32 alpha)
{
    u32 opacity = (u32)alpha << 24;
    u32 barColor = opacity | 0x27E072;
    u32 maxColor = opacity | 0x524DF7;
    u32 white;
    s16 id;
    s32 exp;
    s32 element;
    u32 level;
    s32 nameX;
    s32 nameY;
    s16 textY;
    s32 levelY;
    char *arcana;

    if (kind >= 2) {
        const sysGameRec_t *persona = &sysGameWork.table[stsStatusUnit[unit].persona];
        u16 personaId = persona->id;
        const datChar_t *character = &datCharTable[personaId & 0xFFF];

        exp = persona->exp;
        id = personaId & 0x7FFF;
        element = character->sysHalfBytes.b[0] & 0xF;
        level = (u8)character->level;
    } else {
        const sysGameRec_t *status = &stsStatusUnit[unit];
        u16 statusId = status->id;

        id = statusId & 0x7FFF;
        exp = status->exp;
        element = datCharTable[statusId & 0xFFF].sysHalfBytes.b[0] & 0xF;
        level = status->level;
    }

    nameX = x + 0x38;
    nameY = y + 1;
    if (kind != 0)
        goto personaName;
    if ((u16)id >= 0xA0) {
        char *name = datGetName(5, id - 0xA0);

        white = opacity | 0xFFFFFF;
        textY = nameY;
        fontDrawStr(name, nameX, textY, 14, 19, layer, white, -1, 255);
        if (!frmCheckSpecialId(id)) {
            goto enemyArcana;
        }
    } else {
        char *name = datGetName(0, id);

        white = opacity | 0xFFFFFF;
        textY = nameY;
        fontDrawStr(name, nameX, textY, 14, 19, layer, white, -1, 255);
        if (!frmCheckSpecialId(id)) {
            goto enemyArcana;
        }
    }
    fontDrawStr(datGetName(21, 11), x + 0x125, textY, 14, 19, layer, white, -1, 255);
    goto drawLevel;

enemyArcana:
    arcana = datGetName(19, datGetArcana(id, 0));
    white = opacity | 0xFFFFFF;
drawArcana:
    fontDrawStr(arcana, x + 0x102, textY, 14, 19, layer, white, -1, 255);
drawLevel:
    levelY = y + 22;
    menuDrawDigitsColor(level, layer, x + 0x47, levelY, white);
    if (kind == 0) {
        goto drawEnemy;
    }

    {
        s32 rankX = x + 0x9D;
        s32 rank;
        s32 charIndex;
        s32 barX, barY;
        u32 table;
        s32 nextRank;
        const sysGameRec_t *entry;
        u32 count;

        fontDrawStr(datGetName(20, element + 1), x + 0x118, y + 0x27, 14, 19, layer, opacity | 0x4CCEFF, -1, 255);
        menuDrawDigitsColor(stsStatusUnit[unit].sp, layer, rankX, y + 0x29, white);
        rank = (s8)stsStatusUnit[unit].statusUnitFlags;
        if (rank >= 0) {
            if (rank >= 8) {
                drawCmdCreateSprite(0x74, layer, maxColor, 0.0f, 0.0f, 24.0f, 10.0f, x + 0x8F, y + 0x17);
                charIndex = id & 0xFFF;
                if ((s8)stsStatusUnit[unit].statusUnitFlags < 0) {
                    goto drawStockMark;
                }
                goto drawExp;
            }
            menuDrawDigitsColor(rank, layer, rankX, levelY, white);
        } else {
            s32 digitX = x + 0x8E;
            f32 digitY = levelY;
            s32 digits = 3;

            do {
                digits--;
                drawCmdCreateSprite(0x2D, layer, white, 112.0f, 0.0f, 8.0f, 12.0f, digitX, digitY);
                digitX += 8;
            } while (digits != 0);
        }
        if ((s8)stsStatusUnit[unit].statusUnitFlags < 0) {
            goto drawStockMark;
        }
        charIndex = id & 0xFFF;

    drawExp:
        barY = y + 24;
        barX = x + 0xD8;
        table = 0;
        do {
            if (table != 0)
                goto findInStock;
            count = itemGetPersonaCarryMax();
            entry = sysGameWork.table;
        searchTable:
            if (count != 0) {
                u32 i = 0;

                do {
                    if ((entry->flags & 1) && (entry->id & 0xFFF) == charIndex) {
                        nextRank = (u8)(entry->statusUnitFlags + 1);
                        goto foundRank;
                    }
                    entry++;
                } while (++i < count);
            }
        } while (++table < 2);
        nextRank = 0;
        goto foundRank;

    findInStock:
        count = itemGetPersonaStockMax();
        entry = sysGameWork.sysGameRecTable;
        goto searchTable;

    foundRank:
        if ((s8)stsStatusUnit[unit].statusUnitFlags < 8) {
            s32 group = datCharTable[charIndex].sysHalfBytesB.b[1] & 7;
            s32 thresholdIndex = group * 7 + nextRank - 2;
            /* A missing rank can select either of the final zero entries in the preceding table. */
            s32 threshold = thresholdIndex >= 0 ? ((const u8 *)&stsRankExpTable)[thresholdIndex] : btlMemberAttackAttr[8 + thresholdIndex];
            s32 remaining = threshold - exp - 1;
            s32 edgeX = barX;
            f32 edgeY = barY;
            s32 frame;
            f32 blink;
            s32 blinkAmount;
            u32 blinkColor;

            if (exp > 0) {
                s32 width = exp * 3;

                drawCmdCreateSprite(0x84, layer, barColor, 0.0f, 0.0f, width, 8.0f, barX, edgeY);
                edgeX += width;
            }
            frame = (u32)sysTaskFrameCount % 23;
            if (frame < 8) {
                blink = (f32)frame * 3.75f;
            } else {
                blink = 2.0f * (15.0f - ((f32)frame - 8.0f));
            }
            blinkAmount = blink + 50.0f;
            blinkColor = menuGetBlinkColorCalc(&blinkAmount, barColor, alpha * 100 / 255);
            drawCmdCreateSprite(0x84, layer, blinkColor, 0.0f, 0.0f, 3.0f, 8.0f, edgeX, edgeY);
            if (remaining > 0) {
                drawCmdCreateSprite(0x84, layer, opacity, 0.0f, 0.0f, remaining * 3, 8.0f, edgeX + 3, edgeY);
            }
        } else {
            drawCmdCreateSprite(0x84, layer, maxColor, 0.0f, 0.0f, 128.0f, 8.0f, barX, barY);
        }
    }

drawStockMark:
    if (full && (s8)stsStatusUnit[unit].statusUnitFlags > 0) {
        drawCmdCreateSprite(0x6D, layer, white, (4 - fldLocation.cmpSetStatusPersonaIdValueB) * 11, 0.0f, 11.0f, 11.0f, x + 0x14C, y + 4);
    }
    return;

drawEnemy:
    {
        s32 rightX = 4 - x;
        s32 digitX;
        f32 digitY;
        u32 hpColor;
        u32 count;
        u32 i;
        u16 contractId;

        drawCmdCreateSprite(0x3E, layer, white, 72.0f, 0.0f, 16.0f, 16.0f, rightX + 0x1B7, 152.0f);
        hpColor = opacity | 0x51C484;
        digitX = rightX + 0x1C6;
        digitY = y + 0x7F;
        if (stsStatusUnit[unit].hpMax != -1) {
            if (id == 12 || datGetEnemyRec(id & 0xFFF)->hp >= 1000) {
                s32 n = 3;

                do {
                    n--;
                    drawCmdCreateSprite(0x6B, layer, hpColor, 84.0f, 0.0f, 7.0f, 11.0f, digitX, digitY);
                    digitX += 7;
                } while (n != 0);
            } else {
                const char *digits = sysSplitDigits(datGetEnemyRec(id & 0xFFF)->hp);
                s32 visible = 0;
                s32 digit;

                for (digit = 2; digit >= 0; digit--, digitX += 7) {
                    if (digit == 0 || visible || digits[digit] != 0) {
                        drawCmdCreateSprite(0x6B, layer, hpColor, (f32)((u8)digits[digit] * 7) + 0.0f, 0.0f, 7.0f, 11.0f, digitX, digitY);
                        visible = 1;
                    }
                }
            }
        } else {
            s32 n = 0;

            do {
                drawCmdCreateSprite(0x6B, layer, hpColor, 84.0f, 0.0f, 7.0f, 11.0f, digitX, digitY);
                n++;
                digitX += 7;
            } while (n != 3);
        }
        count = sysGameWork.cancelCount;
        if (count != 0) {
            contractId = (u16)stsStatusUnit[unit].id | 0x8000;
            if (contractId != sysGameWork.cancelIds) {
                const u16 *entry = &sysGameWork.contractIds[1];

                for (i = 1; i < count; i++, entry++) {
                    if (contractId == *entry) {
                        goto drawContract;
                    }
                }
                return;
            }
        drawContract:
            drawCmdCreateSprite(0x6E, layer, white, 0.0f, 0.0f, 38.0f, 14.0f, rightX + 0x162, y + 0x7D);
        }
    }
    return;

personaName: {
        char *name = datGetName(2, id);

        white = opacity | 0xFFFFFF;
        textY = nameY;
        fontDrawStr(name, nameX, textY, 14, 19, layer, white, -1, 255);
        arcana = datGetName(19, datGetArcana(id, 1));
        goto drawArcana;
    }
}
#else
INCLUDE_ASM(stsDrawStatusBasic);
#endif

INCLUDE_ASM(stsDrawStatusCardFullAlpha);
INCLUDE_ASM(stsDrawStatusCardFull);
INCLUDE_ASM(stsDrawStatusCardAlpha);
INCLUDE_ASM(stsDrawStatusCard);

void stsDrawStatusCardNop(void)
{
}

void stsDrawStatusParamsAlphaPreNop(void)
{
}

void stsDrawStatusCardNopB(void)
{
}

void stsDrawStatusCardNopC(void)
{
}

void stsDrawStatusCardNopD(void)
{
}

void stsDrawStatusCardNopE(void)
{
}

void stsDrawStatusCardNopF(void)
{
}

void stsDrawStatusCardNopG(void)
{
}

void stsDrawStatusCardNopH(void)
{
}

INCLUDE_ASM(stsDrawStatusParamsCore);
INCLUDE_ASM(stsDrawStatusParamsAlpha);
INCLUDE_ASM(stsDrawStatusParams);
INCLUDE_ASM(stsDrawStatusPersonalityCore);
INCLUDE_ASM(stsDrawStatusPersonalityAlpha);
INCLUDE_ASM(stsDrawStatusPersonality);
INCLUDE_ASM(stsSetStatusHelp);

void stsSetStatusHelpNop(void)
{
}

void stsBuildSkillListPreNop(void)
{
}

void stsSetStatusHelpNopB(void)
{
}

void stsSetStatusHelpNopC(void)
{
}

void stsSetStatusHelpNopD(void)
{
}

void stsSetStatusHelpNopE(void)
{
}

INCLUDE_ASM(stsBuildSkillList);

void stsBuildSkillListNop(void)
{
}

void stsDrawStatusEquipAlphaPreNop(void)
{
}

void stsBuildSkillListNopB(void)
{
}

void stsBuildSkillListNopC(void)
{
}

INCLUDE_ASM(stsDrawStatusEquipCore);

void stsDrawStatusEquipAlpha(u8 unit, u8 kind, u32 layer, s32 x, s32 y, s32 alphaPercent)
{
    stsDrawStatusEquipCore(unit, kind, layer, x, y, alphaPercent);
}

INCLUDE_ASM(stsDrawStatusEquip);

void stsDrawStatusEquipNop(void)
{
}

datSkill stsGetFirstSkillId(u8 unit)
{
    return stsSkillList[8 * unit];
}

void stsGetFirstSkillIdNop(void)
{
}

INCLUDE_ASM(stsSetSkillRowColor);

s32 stsCheckSkillHelpMoving(void)
{
    return stsSkillHelpState == 0 || stsSkillHelpState == 2;
}

INCLUDE_ASM(stsDrawSkillHelp);
INCLUDE_ASM(stsUpdateSkillCursor);
INCLUDE_ASM(stsResetSkillCursor);

void stsResetSkillCursorNop(void)
{
}

void stsSetSkillHelpOpenPreNop(void)
{
}

void stsResetSkillCursorNopB(void)
{
}

void stsResetSkillCursorNopC(void)
{
}

void stsResetSkillCursorNopD(void)
{
}

void stsResetSkillCursorNopE(void)
{
}

INCLUDE_ASM(stsSetSkillHelpOpen);
INCLUDE_ASM(stsSetupStatusObjs);
INCLUDE_ASM(stsDrawSkillListCore);

u32 stsDrawSkillListAlpha(u32 layer, s32 x, s32 y, u8 unit, s32 alphaPercent)
{
    return stsDrawSkillListCore(layer, x, y, unit, alphaPercent);
}

INCLUDE_ASM(stsDrawSkillList);
INCLUDE_ASM(stsDrawSkillListColorCore);

s32 stsDrawSkillListColorAlpha(u32 layer, s32 x, s32 y, u8 unit, s32 alphaPercent, s32 mode)
{
    return stsDrawSkillListColorCore(layer, x, y, unit, alphaPercent, mode);
}

INCLUDE_ASM(stsDrawSkillListColor);

void stsDrawSkillListColorNop(void)
{
}

void perBuildPartyListPreNop(void)
{
}

void perBuildPartyList(void)
{
    sysGameRec_t *member = sysGameWork.member;
    s32 n;
    s32 i;

    memset(&perPartyList, 0, sizeof(perPartyList));
    for (i = 0, n = 0; i < 6; i++, member++) {
        if (member->flags & 0x10) {
            perPartyList.slot[n++] = i;
            perPartyList.count++;
        }
    }
}

void perBuildPartyListNop(void)
{
}
