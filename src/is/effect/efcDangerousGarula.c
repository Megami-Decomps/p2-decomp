#include "common.h"
#include "battle/btlOrder.h"
#include "effect/efcDangerousGarula.h"
#include "lib/crt/crt0.h"
#include "section/bss_0001.h"

INCLUDE_ASM(efcDangerousGarulaInitCore_374);

s32 efcDangerousGarulaUpdateCore_374(efcGarulaUpdateCore374Work_t *a1)
{
    s32 idx;
    sprObj_t *p;

    idx = a1->sprObj;
    p = &fldCharaSprPool->obj[idx];
    if (!p->sprObjCreateState || p->sprObjCreateState == 3) {
        sprObjFree(idx);
        return -1;
    }
    p->scale = a1->scale;
    ((void (*)(sprObj_t *, s32 *, u32))efcDangerousGarulaSys_374->checkRunningNop)(
        p, efcDangerousGarulaPos_374, 0);
    return 0;
}

INCLUDE_ASM(efcDangerousGarulaInitDebris_374);
INCLUDE_ASM(efcDangerousGarulaUpdateDebris_374);
INCLUDE_ASM(efcDangerousGarulaInitBlast_374);
INCLUDE_ASM(efcDangerousGarulaUpdateBlast_374);
INCLUDE_ASM(efcSkillDangerousGarula_374);
INCLUDE_ASM(efcDangerousGarulaInitCore_375);

s32 efcDangerousGarulaUpdateCore_375(efcGarulaUpdateCore374Work_t *a1)
{
    s32 idx;
    sprObj_t *p;

    idx = a1->sprObj;
    p = &fldCharaSprPool->obj[idx];
    if (!p->sprObjCreateState || p->sprObjCreateState == 3) {
        sprObjFree(idx);
        return -1;
    }
    p->scale = a1->scale;
    ((void (*)(sprObj_t *, s32 *, u32))efcDangerousGarulaSys_375->checkRunningNop)(
        p, efcDangerousGarulaPos_375, 0);
    return 0;
}

INCLUDE_ASM(efcDangerousGarulaInitDebris_375);
INCLUDE_ASM(efcDangerousGarulaUpdateDebris_375);
INCLUDE_ASM(efcDangerousGarulaInitBlast_375);
INCLUDE_ASM(efcDangerousGarulaUpdateBlast_375);
INCLUDE_ASM(efcSkillDangerousGarula_375);
INCLUDE_ASM(efcDangerousGarulaInitCore_376);

s32 efcDangerousGarulaUpdateCore_376(efcGarulaUpdateCore376Work_t *a1)
{
    s32 idx;
    sprObj_t *p;

    idx = a1->sprObj;
    p = &fldCharaSprPool->obj[idx];
    if (!p->sprObjCreateState || p->sprObjCreateState == 3) {
        sprObjFree(idx);
        return -1;
    }
    p->scale = a1->scale;
    ((void (*)(sprObj_t *, s32 *, u32))efcDangerousGarulaSys_376->checkRunningNop)(
        p, efcDangerousGarulaPos_376, 0);
    return 0;
}

INCLUDE_ASM(efcDangerousGarulaInitDebris_376);
INCLUDE_ASM(efcDangerousGarulaUpdateDebris_376);
INCLUDE_ASM(efcDangerousGarulaInitBlast_376);
INCLUDE_ASM(efcDangerousGarulaUpdateBlast_376);
INCLUDE_ASM(efcSkillDangerousGarula_376);
INCLUDE_ASM(efcGreatMagnusInitCore_377);
INCLUDE_ASM(efcGreatMagnusInitDebris_377);
INCLUDE_ASM(efcGreatMagnusUpdateDebris_377);
INCLUDE_ASM(efcGreatMagnusInitBlast_377);
INCLUDE_ASM(efcGreatMagnusUpdateBlast_377);
INCLUDE_ASM(efcSkillGreatMagnus_377);
INCLUDE_ASM(efcGreatMagnusUpdateCore_377);
INCLUDE_ASM(efcGreatMagnusInitCore_378);
INCLUDE_ASM(efcGreatMagnusInitDebris_378);
INCLUDE_ASM(efcGreatMagnusUpdateDebris_378);
INCLUDE_ASM(efcGreatMagnusInitBlast_378);
INCLUDE_ASM(efcGreatMagnusUpdateBlast_378);
INCLUDE_ASM(efcSkillGreatMagnus_378);
INCLUDE_ASM(efcGreatMagnusUpdateCore_378);
INCLUDE_ASM(efcGreatMagnusInitCore_379);
INCLUDE_ASM(efcGreatMagnusInitDebris_379);
INCLUDE_ASM(efcGreatMagnusUpdateDebris_379);
INCLUDE_ASM(efcGreatMagnusInitBlast_379);
INCLUDE_ASM(efcGreatMagnusUpdateBlast_379);
INCLUDE_ASM(efcSkillGreatMagnus_379);
INCLUDE_ASM(efcGreatMagnusUpdateCore_379);
INCLUDE_ASM(efcHyperZiongaInitBolt_380);
INCLUDE_ASM(efcHyperZiongaInitBlast_380);
INCLUDE_ASM(efcHyperZiongaUpdateBlast_380);
INCLUDE_ASM(efcSkillHyperZionga_380);
INCLUDE_ASM(efcHyperZiongaUpdateBolt_380);
INCLUDE_ASM(efcHyperZiongaInitBolt_381);
INCLUDE_ASM(efcHyperZiongaInitBlast_381);
INCLUDE_ASM(efcHyperZiongaUpdateBlast_381);
INCLUDE_ASM(efcSkillHyperZionga_381);
INCLUDE_ASM(efcHyperZiongaUpdateBolt_381);
INCLUDE_ASM(efcHyperZiongaInitBolt_382);
INCLUDE_ASM(efcHyperZiongaInitBlast_382);
INCLUDE_ASM(efcHyperZiongaUpdateBlast_382);
INCLUDE_ASM(efcSkillHyperZionga_382);
INCLUDE_ASM(efcHyperZiongaUpdateBolt_382);
INCLUDE_ASM(efcWondrousAquesInitCore_383);
INCLUDE_ASM(efcWondrousAquesInitBlast_383);

#ifdef NON_MATCHING
/* 2 of 18 words differ: lui of the global is scheduled before addiu of rec; rec via local and &obj->rec tried */
s32 efcWondrousAquesUpdateBlast_383(efcBlastCore_t *obj)
{
    s32 rec;

    rec = (s32)&obj->rec;
    efcWondrousAquesPos_383 = rec;
    utlPoolUpdate(&obj->core);
    if (utlPoolCount(&obj->core))
        return 0;
    return -1;
}
#else
INCLUDE_ASM(efcWondrousAquesUpdateBlast_383);
#endif

INCLUDE_ASM(efcSkillWondrousAques_383);
INCLUDE_ASM(efcWondrousAquesUpdateCore_383);
INCLUDE_ASM(efcWondrousAquesInitCore_384);
INCLUDE_ASM(efcWondrousAquesInitBlast_384);
INCLUDE_ASM(efcWondrousAquesUpdateBlast_384);
INCLUDE_ASM(efcSkillWondrousAques_384);
INCLUDE_ASM(efcWondrousAquesUpdateCore_384);
INCLUDE_ASM(efcWondrousAquesInitCore_385);
INCLUDE_ASM(efcWondrousAquesInitBlast_385);
INCLUDE_ASM(efcWondrousAquesUpdateBlast_385);
INCLUDE_ASM(efcSkillWondrousAques_385);
INCLUDE_ASM(efcWondrousAquesUpdateCore_385);
