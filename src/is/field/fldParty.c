#include "common.h"
#include "field/fldParty.h"
#include "section/bss_0001.h"

static inline sysGameRec_t *getMemberRec(s16 id) {
    sysGameRec_t *rec = fldLocation.btlMemberRecTable;
    s32 i;
    for (i = 0; i < 6; i++, rec++) {
        if (rec->id == id) {
            return rec;
        }
    }
    return NULL;
}

s32 fldGetMemberRecCalc(s16 id, s16 kind) {
    sysGameRec_t *rec = getMemberRec(id);
    s32 ret;

    switch (kind) {
    case 0:
        ret = (s8)rec->level;
        break;
    case 1:
        ret = rec->exp;
        break;
    case 2:
        ret = rec->expNext;
        break;
    case 3:
        ret = rec->hp;
        break;
    case 4:
        ret = rec->hpMax;
        break;
    case 5:
        ret = rec->sp;
        break;
    case 6:
        ret = rec->spMax;
        break;
    case 7:
        ret = (s8)rec->stats[0];
        break;
    case 8:
        ret = (s8)rec->stats[1];
        break;
    case 9:
        ret = (s8)rec->stats[2];
        break;
    case 10:
        ret = (s8)rec->stats[3];
        break;
    case 11:
        ret = (s8)rec->stats[4];
        break;
    case 12:
        ret = (s16)rec->battleStats[0];
        break;
    case 13:
        ret = rec->rates[0];
        break;
    case 14:
        ret = (s16)rec->battleStats[1];
        break;
    case 15:
        ret = rec->rates[1];
        break;
    case 16:
        ret = (s16)rec->battleStats[2];
        break;
    case 17:
        ret = (s16)rec->battleStats[3];
        break;
    case 18:
        ret = (s8)rec->cmdMaskTableIndex;
        break;
    case 19:
        ret = (s8)rec->statusUnitFlags;
        break;
    }
    return ret;
}
