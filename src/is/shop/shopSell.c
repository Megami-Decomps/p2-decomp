#include "common.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"
#include "shop/shopSell.h"

INCLUDE_ASM(shopSellBuildList);
INCLUDE_ASM(shopSellRunState);

void shopSellStartInit(void)
{
}

void shopSellStartUpdate(void)
{
    shopSellState = 1;
}

void shopSellStateInitNopId6(void)
{
}

#ifdef NON_MATCHING
/* 1 of 5 words differ: nonmatch 1: only the lui pairing differs (retail HI16 has no LO16 in unit, ours pairs +1ce8). Same case as the idiom 'lui [hi X lo +far]'; void return (proto_fixes row) */
void shopSellExitUpdate(void)
{
    shopSellState = 7;
    menuSetMoneyDelta(0);
}
#else
INCLUDE_ASM(shopSellExitUpdate);
#endif

void shopSellStateInitNopId1(void)
{
}

s32 shopSellCloseInit(void)
{
    return menuPanelMoveInit(&shopSellListMove, 11, 63, -485, 63, 1, 0, 4);
}

INCLUDE_ASM(shopSellCloseUpdate);

void shopSellInputInit(void)
{
}

INCLUDE_ASM(shopSellStartDecide);
INCLUDE_ASM(shopSellWaitDecide);
INCLUDE_ASM(shopSellOpenInit);

void shopSellWaitUpdate(void)
{
    shopSellState = 2;
}

INCLUDE_ASM(shopSellInit);
INCLUDE_ASM(shopSellOpenUpdate);
INCLUDE_ASM(shopSellEndInit);
INCLUDE_ASM(shopDrawSell);
INCLUDE_ASM(shopSellInput);
