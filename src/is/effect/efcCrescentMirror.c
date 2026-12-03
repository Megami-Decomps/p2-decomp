#include "common.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "effect/efcCrescentMirror.h"
#include "gte/gteMatrix.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"

INCLUDE_ASM(efcSkillDiamondDust);
INCLUDE_ASM(efcDiamondDustInitHit);

s32 efcDiamondDustUpdateHit(efcObj_t *obj)
{
    return -1;
}

INCLUDE_ASM(efcDiamondDustHitMain);
INCLUDE_ASM(efcDiamondDustInitShard);
INCLUDE_ASM(efcDiamondDustEmitParticle);
INCLUDE_ASM(efcDiamondDustUpdateShard);
INCLUDE_ASM(efcCrescentMirrorInitModel);

s32 efcCrescentMirrorUpdateModel(efcCrescentMirrorModel_t *a1)
{
    s32 v1;
    s32 v2;

    v1 = btlCheckEffectSlotUsed(a1->index);
    v2 = -1;
    if (v1)
        return 0;
    return v2;
}

INCLUDE_ASM(efcCrescentMirrorInitMirror);
INCLUDE_ASM(efcCrescentMirrorUpdateMirror);

#ifdef NON_MATCHING
/* 56 of 72 words differ: compiles: header fn ptr types, rec[g][i]; was nonmatch before header change */
s32 efcCrescentMirrorUpdateShardSlow(s16 *a1)
{
    s32 v2;
    s32 v3;
    sprObj_t *v4;
    s16 v6;
    s32 v7;
    s32 v8;
    s16 v9;
    s16 v10;
    efcSys_t *v11;
        u16 v13[8];

    v2 = a1[6];
    v3 = a1[1];
    v4 = &fldCharaSprPool->obj[v2];
    if (v3 >= 9 || !fldCharaSprPool->obj[v2].sprObjCreateState || fldCharaSprPool->obj[v2].sprObjCreateState == 3) {
        sprObjFree(v2);
        return -1;
    } else {
        v6 = rsin(((896 * v3) >> 3) + 1024);
        v7 = a1[8];
        v8 = v6 * a1[10];
        v9 = a1[1] << 8;
        v13[1] = ((v6 * a1[9]) >> 12) - 64;
        v13[2] = v8 >> 12;
        v13[0] = (v7 * v6) >> 12;
        v10 = rsin(v9);
        v11 = efcCrescentMirrorShardSys;
        v4->fade = v10;
        v4->scale = a1[7];
        v11->checkRunningNopB(v4, &v11->rec[0][0].efcRec44S24, v13);
        return 0;
    }
}
#else
INCLUDE_ASM(efcCrescentMirrorUpdateShardSlow);
#endif

#ifdef NON_MATCHING
/* 55 of 69 words differ: compiles: header fn ptr types, rec[g][i]; was nonmatch before header change */
s32 efcCrescentMirrorUpdateShardFast(s16 *a1)
{
    s32 v2;
    s32 v3;
    sprObj_t *v4;
    s16 v6;
    s32 v7;
    s32 v8;
    s16 v9;
    s16 v10;
    efcSys_t *v11;
        u16 v13[8];

    v2 = a1[6];
    v3 = a1[1];
    sprObj_t *obj = fldCharaSprPool->obj;
    v4 = &obj[v2];
    if (v3 >= 9 || !fldCharaSprPool->obj[v2].sprObjCreateState || fldCharaSprPool->obj[v2].sprObjCreateState == 3) {
        sprObjFree(v2);
        return -1;
    } else {
        v6 = rsin((u16)v3 << 7);
        v7 = a1[8];
        v8 = v6 * a1[10];
        v9 = a1[1] << 8;
        v13[1] = ((v6 * a1[9]) >> 12) - 64;
        v13[2] = v8 >> 12;
        v13[0] = (v7 * v6) >> 12;
        v10 = rsin(v9);
        v11 = efcCrescentMirrorShardSys;
        v4->fade = v10;
        v4->scale = a1[7];
        v11->checkRunningNopB(v4, &v11->rec[0][0].efcRec44S24, v13);
        return 0;
    }
}
#else
INCLUDE_ASM(efcCrescentMirrorUpdateShardFast);
#endif

INCLUDE_ASM(efcSkillCrescentMirror);
INCLUDE_ASM(efcCrescentMirrorInitShard);
INCLUDE_ASM(efcCrescentMirrorUpdateShard);
INCLUDE_ASM(efcCrescentMirrorHitMain);
INCLUDE_ASM(efcCrescentMirrorInitShardSlow);
INCLUDE_ASM(efcCrescentMirrorInitShardFast);
