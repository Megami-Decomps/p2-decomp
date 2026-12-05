#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPreload.h"
#include "battle/frmForm.h"
#include "camp/cmpSkill.h"
#include "casino/bjBlackjack.h"
#include "effect/efcOhm.h"
#include "font/fontStrWidth.h"
#include "menu/menuCommon.h"
#include "menu/menuItem.h"
#include "menu/menuWin.h"
#include "quest/qstEditor.h"
#include "system/sysMain.h"

static inline s32 menuItemSpecialIconIndex(s32 itemId)
{
    if (itemId < 76)
        return 1;
    if (itemId < 95)
        return 4;
    if (itemId < 116)
        return 5;
    if (itemId < 210)
        return 6;
    if (itemId < 271)
        return 7;
    if (itemId < 327)
        return 9;
    if (itemId < 386)
        return 10;
    if (itemId < 444)
        return 8;
    if (itemId < 474)
        return 11;
    if (itemId < 504)
        return 12;
    if (itemId < 571)
        return 13;
    if (itemId < 645)
        return 14;
    if (itemId < 0x1000)
        return 15;
    if (itemId < 0x2000)
        return 2;
    if (itemId < 0x3000)
        return 3;
    return itemId < 0x4000 ? 16 : -1;
}

static inline s32 qstItemIconIndex(s32 itemId)
{
    if (itemId == 74 || itemId < 49)
        return 0;
    return menuItemSpecialIconIndex(itemId);
}

INCLUDE_ASM(cmpConsumableUseProc);
INCLUDE_ASM(perBuildPartyListNopCalc);

void sysHealPartyPreNop(void)
{
}

void sysHealPartyPreNopB(void)
{
}

INCLUDE_DATA(sysHealPartyBuf);
INCLUDE_DATA(sysHealPartyBufB);
INCLUDE_DATA(cmpConsumableUseProcBuf);
INCLUDE_DATA(cmpConsumableUseProcBufB);
INCLUDE_DATA(sysHealPartyBufC);
INCLUDE_DATA(sysHealPartyBufD);

INCLUDE_ASM(sysHealParty);
INCLUDE_ASM(menuGetItemIconId);
INCLUDE_DATA(menuIconPointTable);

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
INCLUDE_DATA(lit_InitCatName_08bf5748);
INCLUDE_DATA(comCmdCatBuf);
INCLUDE_DATA(btlPoint);

INCLUDE_ASM(comCatName);
INCLUDE_DATA(D_08C11B28);

INCLUDE_ASM(menuDrawItemNameWithIcon);
INCLUDE_DATA(lit_F16_08c11b2c);

INCLUDE_ASM(menuDrawItemIcon);
INCLUDE_DATA(lit_F16_08c11b30);

s32 menuDrawItemTypeIconColor(s32 itemId, u32 layer, s32 x, s32 y, u32 color)
{
    u32 iconColor = color;
    s32 icon;
    f32 size, left, top;

    iconColor &= 0xFF000000;
    iconColor |= 0x00FFFFFF;
    if (__builtin_expect(itemId == 74, 0)) {
        goto ordinaryIcon;
    }
    if (__builtin_expect(itemId < 49, 0)) {
        goto ordinaryIcon;
    }
    icon = menuItemSpecialIconIndex(itemId);

drawIcon:
    size = lit_F16_08c11b30;
    left = x;
    top = y;
    btlPoint = &menuIconPointTable[icon];
    drawCmdCreateSprite(10, layer, iconColor, 0.0f, 0.0f, size, size, left, top);
    drawCmdCreateSprite(9, layer - 1, iconColor, (f32)btlPoint->x, (f32)btlPoint->y,
                        size, size, left, top);
    return menuDrawItemKindName(itemId, layer, x + 20, y, color) + 20;

ordinaryIcon:
    icon = 0;
    goto drawIcon;
}

INCLUDE_DATA(lit_F16_08c11b34);

s32 menuDrawItemTypeIcon(s32 itemId, u32 layer, s32 x, s32 y, u32 color)
{
    s32 icon;
    f32 size, left, top;

    if (__builtin_expect(itemId == 74, 0)) {
        goto ordinaryIcon;
    }
    if (__builtin_expect(itemId < 49, 0)) {
        goto ordinaryIcon;
    }
    icon = menuItemSpecialIconIndex(itemId);

drawIcon:
    size = lit_F16_08c11b34;
    left = x;
    top = y;
    btlPoint = &menuIconPointTable[icon];
    drawCmdCreateSprite(10, layer, color, 0.0f, 0.0f, size, size, left, top);
    drawCmdCreateSprite(9, layer - 1, color, (f32)btlPoint->x, (f32)btlPoint->y,
                        size, size, left, top);
    return menuDrawItemName(itemId, layer, x + 20, y, color) + 20;

ordinaryIcon:
    icon = 0;
    goto drawIcon;
}

INCLUDE_DATA(lit_F16_08c11b38);

INCLUDE_ASM(menuDrawItemIconNameRight);
INCLUDE_DATA(lit_F16_08c11b3c);

INCLUDE_ASM(menuDrawItemKindIconNameRight);

u8 *comFormatItemName(s16 itemId)
{
    s32 id = itemId;
    s32 kind;
    u8 *prefix;
    u8 *name;

    if (id == 74 || id < 49) {
        kind = 0;
    } else {
        kind = menuItemSpecialIconIndex(id);
    }
    /* Callers supply valid item IDs below 0x4000. */
    prefix = comItemCatPrefixes[kind];

    if (id < 0x1000) {
        name = (u8 *)datGetName(12, id & 0xfff);
    } else if (id < 0x2000) {
        name = (u8 *)datGetName(8, id & 0xfff);
    } else if (id < 0x3000) {
        name = (u8 *)datGetName(6, id & 0xfff);
    } else if (id < 0x4000) {
        name = (u8 *)datGetName(10, id & 0xfff);
    } else {
        name = NULL;
    }
    menuStrCat(comCmdCatBuf, prefix, name);
    return comCmdCatBuf;
}

INCLUDE_DATA(lit_F16_08c11b40);

INCLUDE_ASM(btlDrawItemIcon);

s32 qstDrawItemCount(s32 itemId, s32 count, u32 layer, s32 x, s32 y, u32 color)
{
    s32 icon = qstItemIconIndex(itemId);
    btlPoint_t *point = &menuIconPointTable[icon];
    s32 v = point->y;
    s32 vOffset, u;
    s32 endX, nameWidth, width, countX;

    btlPoint = point;
    vOffset = v + 64;
    u = 48;
    if (vOffset < 112) {
        v = vOffset;
        u = 0;
    }
    u += point->x;
    drawCmdCreateSprite(9, layer - 1, color, (f32)u, (f32)v, 16.0f, 16.0f, (f32)x, (f32)y);
    endX = x + 16;
    nameWidth = menuDrawItemName(itemId, layer, endX, y, color);
    endX += nameWidth;
    {
        u16 glyph[2] = { 0x3E00, 0xFFFF };
        width = nameWidth + 44;
        fontDrawStr((char *)glyph, endX, y, 14, 14, layer, color, -1, 1);
    }
    countX = endX + 14;
    if (count >= 10) {
        countX = endX + 28;
        width = nameWidth + 58;
    }
    fontDrawNumber(count, layer, countX, y, color);
    return width;
}

INCLUDE_ASM(comGetItemCatPrefix);
