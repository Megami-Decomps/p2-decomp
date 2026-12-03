#include "common.h"
#include "battle/btlCmdMenu.h"
#include "font/fontStrWidth.h"
#include "menu/menuItem.h"
#include "menu/menuWin.h"

INCLUDE_ASM(cmpConsumableUseProc);
INCLUDE_ASM(perBuildPartyListNopCalc);

void sysHealPartyPreNop(void)
{
}

void sysHealPartyPreNopB(void)
{
}

INCLUDE_ASM(sysHealParty);
INCLUDE_ASM(menuGetItemIconId);
INCLUDE_ASM(fontDrawIconPoint);
INCLUDE_ASM(menuDrawItemNameByKind);

s32 menuDrawItemName(s32 itemId, u32 color, s32 x, s32 y, u32 alpha)
{
    char *Name;

    if (itemId < 4096) {
        Name = (char *)datGetName(12, itemId & 0xFFF);
    } else if (itemId < 0x2000) {
        Name = (char *)datGetName(8, itemId & 0xFFF);
    } else if (itemId < 12288) {
        Name = (char *)datGetName(6, itemId & 0xFFF);
    } else {
        if (itemId >= 0x4000) {
            return 0;
        }
        Name = (char *)datGetName(10, itemId & 0xFFF);
    }
    if (!Name) {
        return 0;
    }
    fontDrawStr(Name, x, y, 14, 14, color, alpha, -1, 24);
    return fontGetStrWidth(Name, -1, 24);
}

INCLUDE_ASM(menuDrawItemKindName);
INCLUDE_ASM(comCatNameProc);
INCLUDE_ASM(comCatName);
INCLUDE_ASM(menuDrawItemNameWithIcon);
INCLUDE_ASM(menuDrawItemIcon);
INCLUDE_ASM(menuDrawItemTypeIconColor);
INCLUDE_ASM(menuDrawItemTypeIcon);
INCLUDE_ASM(menuDrawItemIconNameRight);
INCLUDE_ASM(menuDrawItemKindIconNameRight);
INCLUDE_ASM(comFormatItemName);
INCLUDE_ASM(btlDrawItemIcon);
INCLUDE_ASM(qstDrawItemCount);
INCLUDE_ASM(comGetItemCatPrefix);
