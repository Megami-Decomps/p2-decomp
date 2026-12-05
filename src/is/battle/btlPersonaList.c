#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlPersonaList.h"
#include "battle/btlPreload.h"
#include "battle/btlText.h"
#include "field/fldQuest.h"
#include "section/bss_0001.h"

void btlPersonaListInitLayout(s32 arg)
{
    btlTextWorkUpdateWorkF_t *text;
    btlPersonaListLayout_t *layout;
    s32 count;
    void *next;
    s32 y = 12;
    btlInitCmdWindowWork_t *window;

    btlPersonaListWork = &btlPersonaListWorkBuf;
    btlRetLayoutArgAddSetG(0, 0, 0, btlPersonaListLayoutBuf);
    btlInitTextWorkSet(0, 53, 70, &btlPersonaListWork->buf);
    text = btlPersonaListWork->textCommands;
    do {
        text = btlInitTextWorkSetB(0, 0, 1, btlPersonaListInitLayoutValueB,
                                  135, y, 1, 128, 128, 128, 0, text);
        text = btlInitTextWorkSetB(0, 0, 1, NULL, 24, y, 1, 128, 128, 128, 0, text);
        text = btlInitTextWorkSetB(0, 0, 0, NULL, 11, y, 1, 128, 128, 128, 0, text);
        y += 13;
    } while (y != 142);

    layout = btlPersonaListWork->valueC;
    count = 5;
    do {
        layout = btlRetLayoutArgAddSetH(0, 0x78D0, 128, 128, 128, 194, 0, 14, 12, 232, 0, layout);
    } while (--count);
    btlRetLayoutArg4Add8(0, 0, 1, 31, layout);

    window = &btlPersonaListWork->bufB;
    /* The original retains the countdowns for these two empty ranges. */
    count = 3;
    while (--count) {
    }
    next = btlInitTextWorkSet(0, 12, 190, window);
    count = 2;
    while (--count) {
    }
    btlRetLayoutArg4Add8(0, 0, 1, 31, next);
    btlRetLayoutArgAddSetF(0, &btlPersonaListWork->bufC);
}

INCLUDE_ASM(btlSetupPersonaListProc);
INCLUDE_ASM(btlSetupPersonaListSet);
INCLUDE_ASM(btlSetupPersonaListProcB);
INCLUDE_ASM(btlSetupPersonaList);
INCLUDE_ASM(btlPersonaListOpen);
