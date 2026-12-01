#include "common.h"
#include "event/evtModel.h"
#include "field/fldCmdMovie2evt.h"
#include "field/fldGroup.h"
#include "section/bss_0001.h"

void fldCmd_MOVIE2EVT(s32 *args, u8 *state) {
    sysRequestMovieReturnEvent(args[0]);
    *state = 3;
}

void fldCmd_TITLE(s32 *args, u8 *state) {
    sysRequestTitle();
    *state = 3;
}

/* sysGameWork_t has flags[54] over 0x2E48-0x2F20, but these words are accessed as halfwords. */
typedef struct {
    u8 pad_0[0x2F18];
    s16 field_2f18;
    s16 field_2f1a;
} sysGameWorkHalves_t;

void fldCmd_KSHO_CHK(s32 *args, u8 *state) {
    scrVarBank_t *bank = &scrWork->bank;

    if ((sysGameWork.flags[27] & 0x10000) || (sysGameWork.flags[27] & 0x20000) ||
        (sysGameWork.flags[27] & 0x40000)) {
        bank->vars[args[0]] = 1;
    } else {
        bank->vars[args[0]] = 0;
    }
    *state = 3;
}

void fldCmdTableSetId137(s32 *args, u8 *state) {
    ((sysGameWorkHalves_t *)&sysGameWork)->field_2f18 = (s8)sysGameWork.itemCount[0x4A];
    ((sysGameWorkHalves_t *)&sysGameWork)->field_2f1a = 0;
    sysGameWork.itemCount[0x4A] = 0;
    *state = 3;
}

void fldCmd_GETACT(s32 *args, u8 *state) {
    scrWork->bank.vars[args[0]] = fldCheckActRoll();
    *state = 3;
}
