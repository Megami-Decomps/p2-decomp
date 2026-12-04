#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "debug/dbgModelMenu.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "event/evtModel.h"
#include "field/fldAutoMap.h"
#include "gte/gteMatrix.h"
#include "gte/gteRotMatrix.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "lib/libm/libm.h"
#include "menu/menuCommon.h"
#include "menu/mmpAnalyzeMember.h"
#include "section/bss_0001.h"

static inline u32 gteBlendAlpha(u32 color, u32 alphaShift)
{
    u8 r = color;
    u8 g = color >> 8;
    u8 b = color >> 16;
    u8 a = color >> alphaShift;

    if ((b | (r | g)) == 0)
        a = 0;
    return r | (g << 8) | (b << 16) | ((u32)a << 24);
}

INCLUDE_ASM(shopBuildCardList);

void sysGetCardCountPreNop(void)
{
}

INCLUDE_DATA(cmpItemListBuf);

void sysGetCardCountPreNopInit(void)
{
    memset(cmpItemListBuf, -1, 0x200);
}

s16 *cmpGetItemListBuf(void)
{
    return &cmpItemListBuf;
}

INCLUDE_ASM(sysGetCardCount);
INCLUDE_ASM(cmpConsumableToggleMode);
INCLUDE_ASM(cmpGetConsumableMode_0);

INCLUDE_DATA(cmpCardSelectKindValueB);

#ifdef NON_MATCHING
/* Loop induction, setup scheduling and register allocation (101 words differ; 132 vs 131 words) */
void cmpCardSelectKind(u8 kind)
{
    u32 limits[4];
    u8 selected;
    u32 count;
    cmpCardRec_t *card;
    s16 *owned;
    s16 *list;
    u32 i;

    cmpCardBuf[0] = kind;
    memset(cmpItemListBuf, -1, sizeof(cmpItemListBuf));
    selected = cmpCardBuf[0];
    memcpy(limits, cmpCardSelectKindValueB, sizeof(limits));
    count = limits[selected];
    if (count >= 2) {
        card = cmpCardTable;
        owned = &sysGameWork.cardCount[1];
        list = cmpItemListBuf + 1;
        i = 1;
        for (; i < count; ++i, ++card, ++owned) {
            cmpItemListBuf[0] = 0;
            switch (selected) {
            case 0:
                if (card->kind != 0x60 || !sysGameWork.cardSeen[i - 1])
                    break;
                if (i == 0x16) {
                    if (sysGameWork.flags[0x31] & 1)
                        *list++ = 0x2016;
                } else {
                    *list++ = i | 0x2000;
                }
                break;
            case 1: {
                s16 quantity = *owned;
                if (quantity != 0 && card->kind == 0x61) {
                    *list++ = i | 0x2000;
                    if (quantity >= 100)
                        *owned = 99;
                }
                break;
            }
            case 2: {
                s16 quantity = *owned;
                if (quantity != 0 && card->kind == 0x62) {
                    *list++ = i | 0x2000;
                    if (quantity >= 100)
                        *owned = 99;
                }
                break;
            }
            case 3: {
                s16 specialQuantity = *owned;
                if (specialQuantity != 0) {
                    u8 flavor = card->kind;
                    if (flavor == 0x63) {
                        *list++ = i | 0x2000;
                        if (specialQuantity >= 100)
                            *owned = flavor;
                    }
                }
                break;
            }
            }
        }
    }
}
#else
INCLUDE_ASM(cmpCardSelectKind);
#endif

INCLUDE_ASM(cmpCardBuildList);

void cmpConsumableToggleModeNop(void)
{
}

void stsSetupDemonPreNop(void)
{
}

INCLUDE_ASM(mmpAnalyzeLoadEnemyEntry);
INCLUDE_ASM(mmpAnalyzeGetListValue);
INCLUDE_ASM(mmpAnalyzeGetEntryRec);
INCLUDE_ASM(stsSetupDemon);

s32 cmpGetAnalyzeEntryCount(void)
{
    return cmpAnalyzeEntryCount;
}

INCLUDE_ASM(itemFindArcanaByIndex);
INCLUDE_DATA(mmpAnalyzeFlag);
INCLUDE_DATA(mmpAnalyzeWork);
INCLUDE_DATA(D_08CE5E4C);
INCLUDE_DATA(mmpAnalyzeEnemyBufA);
INCLUDE_DATA(mmpAnalyzeEnemyBufB);
INCLUDE_DATA(D_08CE8458);
INCLUDE_DATA(D_08CE8F08);
INCLUDE_DATA(mmpAnalyzeEnemyId);
INCLUDE_DATA(cmpAnalyzeEntryCount);

INCLUDE_ASM(mmpAnalyzeLoadEnemy);
INCLUDE_DATA(mmpAnalyzeFreeBufB);

INCLUDE_ASM(mmpAnalyzeFree);
INCLUDE_ASM(mmpAnalyzeDrawPicture);
INCLUDE_ASM(mmpAnalyzeCountAnalyzed);
INCLUDE_DATA(mmpAnalyzeSprObjId);
INCLUDE_DATA(mmpAnalyzeInitListValueB);
INCLUDE_DATA(D_08CE907D);
INCLUDE_DATA(mmpAnalyzeInitListBufD);
INCLUDE_DATA(mmpAnalyzeListMode);

INCLUDE_ASM(mmpAnalyzeInitList);

void mmpAnalyzeFreeNop(void)
{
}

void sysFindMemberByPersonaPreNop(void)
{
}

INCLUDE_ASM(sysFindMemberByPersona);

void shopRequestMenu(void)
{
    fldLocation.sysGameResetStateValueB[0] = 1;
}

INCLUDE_ASM(itemGetPersonaId);

s32 itemGetPersonaIdRet0(void)
{
    return 0;
}

INCLUDE_ASM(itemGetPersonaMax);
INCLUDE_ASM(itemFindPersona);
INCLUDE_ASM(itemRemovePersona);
INCLUDE_ASM(itemFindPersonaIndex);
INCLUDE_ASM(itemFindFreePersona);
INCLUDE_ASM(itemAddPersona);
INCLUDE_ASM(MulMatrix);
INCLUDE_ASM(ApplyMatrix);

#ifdef NON_MATCHING
/* 35 of 34 words differ: retest */
VECTOR *ApplyMatrixLV(MATRIX *m, VECTOR *v0, VECTOR *v1)
{
    v1->vx = (m->m[0][0] * v0->vx + m->m[1][0] * v0->vy + m->m[2][0] * v0->vz) >> 12;
    v1->vy = (m->m[0][1] * v0->vx + m->m[1][1] * v0->vy + m->m[2][1] * v0->vz) >> 12;
    v1->vz = (m->m[0][2] * v0->vx + m->m[1][2] * v0->vy + m->m[2][2] * v0->vz) >> 12;
    return v1;
}
#else
INCLUDE_ASM(ApplyMatrixLV);
#endif

#ifdef NON_MATCHING
/* 44 of 36 words differ: 44 vs 36 words: mult/madd chain scheduling differs (retail starts each chain with mult, mtlo for the carried sum); proto fix MATRIX/SVECTOR */
SVECTOR *ApplyMatrixSV(MATRIX *m, SVECTOR *v0, SVECTOR *v1)
{
    s32 vy;
    s32 vx;
    s32 vz;
    s32 m02;
    s32 m21;
    s32 m22;
    s32 t;
    s32 u;

    vy = v0->vy;
    vx = v0->vx;
    vz = v0->vz;
    m02 = m->m[0][2];
    m21 = m->m[2][1];
    m22 = m->m[2][2];
    t = vy * m->m[1][1] + vx * m->m[0][1];
    u = vy * m->m[1][2];
    v1->vx = (m->m[1][0] * vy + m->m[0][0] * vx + m->m[2][0] * vz) >> 12;
    v1->vz = (u + vx * m02 + vz * m22) >> 12;
    v1->vy = (t + vz * m21) >> 12;
    return v1;
}
#else
INCLUDE_ASM(ApplyMatrixSV);
#endif

MATRIX *gteLoadRotMatrix(SVECTOR *r, MATRIX *m)
{
    RotMatrix(r, m);
    gteRotMatrix = *m;
    return m;
}

INCLUDE_ASM(gteLoadRotMatrixProc);

MATRIX *fldSetRotMatrixYXZ(SVECTOR *r, MATRIX *m)
{
    RotMatrixYXZ(r, m);
    gteRotMatrix = *m;
    return m;
}

MATRIX *gteLoadRotMatrixZYX(s16 *p0, MATRIX *p1)
{
    RotMatrixZYX(p0, p1);
    gteRotMatrix = *p1;
    return p1;
}

#ifdef NON_MATCHING
/* 14 of 29 words differ: gteRotMatrix[0..7] stores (pseudocode dword_8E62170.. as indices 1-6, 7=188); only load order differs (target 0,7,1..6, ours 0,6,7..); temps and direct forms tried */
s32 *SetRotMatrixX(s16 p0, s32 *p1)
{
    s32 v2, v3, v4, v5, v6, v7, v8, v9;

    RotMatrixX(p0 & 0xFFF, p1);
    v2 = p1[0];
    v3 = p1[7];
    v4 = p1[1];
    v5 = p1[2];
    v6 = p1[3];
    v7 = p1[4];
    v8 = p1[5];
    v9 = p1[6];
    gteRotMatrix[0] = v2;
    gteRotMatrix[7] = v3;
    gteRotMatrix[1] = v4;
    gteRotMatrix[2] = v5;
    gteRotMatrix[3] = v6;
    gteRotMatrix[4] = v7;
    gteRotMatrix[5] = v8;
    gteRotMatrix[6] = v9;
    return p1;
}
#else
INCLUDE_ASM(SetRotMatrixX);
#endif

MATRIX *SetRotMatrixY(s32 p0, MATRIX *p1)
{
    RotMatrixY(p0 & 0xFFF, p1);
    gteRotMatrix = *p1;
    return p1;
}

INCLUDE_ASM(SetRotMatrixZ);

MATRIX *TransMatrix(MATRIX *m, VECTOR *v)
{
    m->t[0] = v->vx;
    m->t[1] = v->vy;
    m->t[2] = v->vz;
    return m;
}

#ifdef NON_MATCHING
/* 49 of 50 words differ: header proto fine; scheduling differs (same store order, hoisted loads differ); not tuned */
MATRIX *ScaleMatrix(MATRIX *m, VECTOR *v)
{
    m->m[2][0] = (v->vx * m->m[2][0]) >> 12;
    m->m[2][1] = (v->vy * m->m[2][1]) >> 12;
    m->m[2][2] = (v->vz * m->m[2][2]) >> 12;
    m->m[0][0] = (m->m[0][0] * v->vx) >> 12;
    m->m[1][0] = (v->vx * m->m[1][0]) >> 12;
    m->m[0][1] = (m->m[0][1] * v->vy) >> 12;
    m->m[1][1] = (v->vy * m->m[1][1]) >> 12;
    m->m[0][2] = (m->m[0][2] * v->vz) >> 12;
    m->m[1][2] = (v->vz * m->m[1][2]) >> 12;
    return m;
}
#else
INCLUDE_ASM(ScaleMatrix);
#endif

#ifdef NON_MATCHING
/* 49 of 50 words differ: 49/50 off; sequential a1[i]=(a2[k]*a1[i])>>12 in asm store order 2,5,8,0,3,6,1,4,7 schedules loads differently; hex-rays temp form also off */
s16 *ScaleMatrixL(s16 *a1, s32 *a2)
{
    a1[2] = (a2[0] * a1[2]) >> 12;
    a1[5] = (a2[1] * a1[5]) >> 12;
    a1[8] = (a2[2] * a1[8]) >> 12;
    a1[0] = (a1[0] * a2[0]) >> 12;
    a1[3] = (a1[3] * a2[1]) >> 12;
    a1[6] = (a1[6] * a2[2]) >> 12;
    a1[1] = (a2[0] * a1[1]) >> 12;
    a1[4] = (a2[1] * a1[4]) >> 12;
    a1[7] = (a2[2] * a1[7]) >> 12;
    return a1;
}
#else
INCLUDE_ASM(ScaleMatrixL);
#endif

void SetRotMatrix(MATRIX *m)
{
    gteRotMatrix = *m;
}

#ifdef NON_MATCHING
/* 20 of 19 words differ: gap closed; 20/19: retail loads+stores word 7 first, v0=base (no move); tried Hex-Rays locals, MATRIX struct copy probe, local dst ptr; likely needs a typed 0x20 struct proto */
s32 *SetLightMatrix(s32 *a1)
{
    s32 *dst = gteLightMatrix;
    s32 m7 = a1[7];
    s32 m0 = a1[0];
    s32 m1 = a1[1];
    s32 m2 = a1[2];
    s32 m3 = a1[3];
    s32 m4 = a1[4];
    s32 m5 = a1[5];
    s32 m6 = a1[6];

    dst[7] = m7;
    dst[0] = m0;
    dst[1] = m1;
    dst[2] = m2;
    dst[3] = m3;
    dst[4] = m4;
    dst[5] = m5;
    dst[6] = m6;
    return dst;
}
#else
INCLUDE_ASM(SetLightMatrix);
#endif

INCLUDE_ASM(SetColorMatrix);

#ifdef NON_MATCHING
/* 3 of 9 words differ: retail loads a1[6] once into v0 and returns it, the store to 8 comes before jr. Reloading a1[6] for the return gives 3 words; with a result local, 6 words (register order). Try a result var in the stores order sw 0,4,8 with return last */
s32 SetTransMatrix(u32 *a1)
{
    gteTrans.vx = a1[5];
    gteTrans.vy = a1[6];
    gteTrans.vz = a1[7];
    return a1[6];
}
#else
INCLUDE_ASM(SetTransMatrix);
#endif

#ifdef NON_MATCHING
/* 73 of 95 words differ: header gap: gte*Matrix(Save) are MATRIX (struct copy loads last word first); s32[8] elementwise copy, trans last */
void PushMatrix(void)
{
    gteRotMatrixSave[0] = gteRotMatrix[0];
    gteRotMatrixSave[1] = gteRotMatrix[1];
    gteRotMatrixSave[2] = gteRotMatrix[2];
    gteRotMatrixSave[3] = gteRotMatrix[3];
    gteRotMatrixSave[4] = gteRotMatrix[4];
    gteRotMatrixSave[5] = gteRotMatrix[5];
    gteRotMatrixSave[6] = gteRotMatrix[6];
    gteRotMatrixSave[7] = gteRotMatrix[7];
    gteLightMatrixSave[0] = gteLightMatrix[0];
    gteLightMatrixSave[1] = gteLightMatrix[1];
    gteLightMatrixSave[2] = gteLightMatrix[2];
    gteLightMatrixSave[3] = gteLightMatrix[3];
    gteLightMatrixSave[4] = gteLightMatrix[4];
    gteLightMatrixSave[5] = gteLightMatrix[5];
    gteLightMatrixSave[6] = gteLightMatrix[6];
    gteLightMatrixSave[7] = gteLightMatrix[7];
    gteColorMatrixSave[0] = gteColorMatrix[0];
    gteColorMatrixSave[1] = gteColorMatrix[1];
    gteColorMatrixSave[2] = gteColorMatrix[2];
    gteColorMatrixSave[3] = gteColorMatrix[3];
    gteColorMatrixSave[4] = gteColorMatrix[4];
    gteColorMatrixSave[5] = gteColorMatrix[5];
    gteColorMatrixSave[6] = gteColorMatrix[6];
    gteColorMatrixSave[7] = gteColorMatrix[7];
    gteTransSave = gteTrans;
}
#else
INCLUDE_ASM(PushMatrix);
#endif

void PopMatrix(void)
{
    gteRotMatrix = gteRotMatrixSave;
    gteLightMatrix = gteLightMatrixSave;
    gteColorMatrix = gteColorMatrixSave;
    gteTrans = gteTransSave;
}

void ReadRotMatrix(MATRIX *m)
{
    *m = gteRotMatrix;
}

INCLUDE_ASM(gteReadTrans);

#ifdef NON_MATCHING
/* 15 of 19 words differ: gap closed; 15/19 locals draft (w7 loaded 2nd in retail, a1); MATRIX struct-copy cast probe 12/19; shape likely a typed block copy, same as SetLightMatrix */
s32 *ReadColorMatrix(s32 *a1)
{
    s32 m0 = gteColorMatrix[0];
    s32 m7 = gteColorMatrix[7];
    s32 m1 = gteColorMatrix[1];
    s32 m2 = gteColorMatrix[2];
    s32 m3 = gteColorMatrix[3];
    s32 m4 = gteColorMatrix[4];
    s32 m5 = gteColorMatrix[5];
    s32 m6 = gteColorMatrix[6];

    a1[7] = m7;
    a1[0] = m0;
    a1[1] = m1;
    a1[2] = m2;
    a1[3] = m3;
    a1[4] = m4;
    a1[5] = m5;
    a1[6] = m6;
    return gteColorMatrix;
}
#else
INCLUDE_ASM(ReadColorMatrix);
#endif

void gteReadTransNop(void)
{
}

void SetGeomOffset(s32 a1, s32 a2)
{
    gteOfx = a1;
    gteOfy = a2;
}

void gteSetH(s32 h)
{
    gteH = h;
}

INCLUDE_ASM(ReadGeomOffset);

s32 gteGetH(void)
{
    return gteH;
}

#ifdef NON_MATCHING
/* 6 of 9 words differ: retail loads z, pos, count as lhu (unsigned locals) and stores vz first, then vx, vy; gcc keeps the lhu order differently and stores vx first (6 words, 3 register). Proto: retail returns nothing, header says s32 (proto_fixes row needed for void) */
void gte_ldv0(fldPlayerMove_t *a1)
{
    u16 z;
    u16 pos;
    u16 count;

    z = a1->z;
    pos = a1->pos;
    count = a1->count;
    gteV0.vz = z;
    gteV0.vx = pos;
    gteV0.vy = count;
}
#else
INCLUDE_ASM(gte_ldv0);
#endif

INCLUDE_ASM(gte_rtps);

void gte_stsxy(s16 *a1)
{
    u16 x = gteSxy2[0];
    u16 y = gteSxy2[1];

    a1[0] = x;
    a1[1] = y;
}

void gte_stsz(u32 *a1)
{
    *a1 = gteSz0;
}

INCLUDE_ASM(RotTrans);
INCLUDE_ASM(RotTransSV);

void gteGetHNop(void)
{
}

s32 NormalClip(s32 flags, s32 flags2, s32 flags3)
{
    s32 x2, y2, x1, y0, y1, x0;

    x0 = flags & 0xFFFF;
    y0 = (flags >> 16) & 0xFFFF;
    y1 = (flags2 >> 16) & 0xFFFF;
    x1 = flags2 & 0xFFFF;
    y2 = (flags3 >> 16) & 0xFFFF;
    x2 = flags3 & 0xFFFF;
    if (x0 & 0x8000)
        x0 |= 0xFFFF0000;
    if (x1 & 0x8000)
        x1 |= 0xFFFF0000;
    if (x2 & 0x8000)
        x2 |= 0xFFFF0000;
    if (y0 & 0x8000)
        y0 |= 0xFFFF0000;
    if (y1 & 0x8000)
        y1 |= 0xFFFF0000;
    if (y2 & 0x8000)
        y2 |= 0xFFFF0000;
    return x0 * y1 + x1 * y2 + x2 * y0 - x0 * y2 - x1 * y0 - x2 * y1;
}

INCLUDE_ASM(OuterProduct0);

s32 gteGetHRet0(void)
{
    return 0;
}

s32 gteGetHRet0B(void)
{
    return 0;
}

INCLUDE_ASM(VectorNormal);
INCLUDE_ASM(VectorNormalSS);

s32 SquareRoot0(s32 a)
{
    return sqrt(a);
}

INCLUDE_DATA(rcossin_tbl);
INCLUDE_DATA(rcossin_tblUnused);

u16 rcosRaw(s32 angle)
{
    return rcossin_tbl[2 * (angle & 0xFFF) + 1];
}

INCLUDE_ASM(rsinRaw);
INCLUDE_DATA(lit_F4096_08c11bf0);

INCLUDE_ASM(csqrt);

INCLUDE_DATA(ratan_tbl);

#ifdef NON_MATCHING
/* 126 of 126 words differ: full C from pseudocode with goto fold; target branch order differs (compares a1<=0 via copy), all words shifted */
s32 ratan2(s32 a1, s32 a2)
{
    s32 den;
    s32 num;
    s32 base;
    s32 neg;
    s32 res;
    s32 ang;

    den = a2;
    if (a1 > 0) {
        if (a2 > 0) {
            if (a1 < a2) {
                num = a1;
                base = 0;
                neg = 1;
            } else {
                if (a1 == a2) return 512;
                den = a1;
                num = a2;
                neg = 0;
                base = 0x4000;
            }
        } else if (a2 == 0) {
            return 1024;
        } else {
            den = -a2;
            if (den >= a1) {
                if (den == a1) return 1536;
                num = a1;
                base = 0x8000;
                neg = 0;
            } else {
                num = den;
                base = 0x4000;
                den = a1;
                neg = 1;
            }
        }
    } else if (a1 == 0) {
        if (a2 < 0) return 2048;
        return 0;
    } else {
        s32 n1 = -a1;
        if (a2 < 0) {
            den = -a2;
            if (n1 < den) {
                num = n1;
                neg = 1;
                base = -0x8000;
            } else if (den < n1) {
                num = den;
                neg = 0;
                den = n1;
                base = -0x4000;
            } else {
                ang = -100663296;
                goto fold;
            }
        } else if (a2 == 0) {
            ang = -67108864;
            goto fold;
        } else if (a2 < n1) {
            num = a2;
            neg = 1;
            den = n1;
            base = -0x4000;
        } else if (n1 < a2) {
            num = n1;
            neg = 0;
            base = 0;
        } else {
            ang = -33554432;
            goto fold;
        }
    }
    if (den == 0) return 0;
    res = ((1000 * num / (u32)den) << 12) / 0x7D00;
    if (neg) {
        res = base + ratan_tbl[res];
    } else {
        res = base - ratan_tbl[res];
    }
    if (res > 0) return res >> 4;
    if (res >= 0) return res;
    ang = res << 12;
fold:
    res = ang + 0x10000000;
    if (res < 0) res = ang + 268500991;
    return res >> 16;
}
#else
INCLUDE_ASM(ratan2);
#endif

#ifdef NON_MATCHING
/* 6 of 9 words differ: nonmatch 6: loads and stores in the target order but gcc gives vz the a3 register and orders vx, vy stores as sh 0 then 2; local declaration order does not change it. Sonnet: try the stores with the vz store last or a SVECTOR copy */
void gte_ldv1(SVECTOR *v)
{
    u16 vy;
    u16 vx;
    u16 vz;

    vz = v->vz;
    vx = v->vx;
    vy = v->vy;
    gteV1.vz = vz;
    gteV1.vx = vx;
    gteV1.vy = vy;
}
#else
INCLUDE_ASM(gte_ldv1);
#endif

INCLUDE_ASM(gte_ldv2);

void gte_ldv3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2)
{
    gteV0.vx = v0->vx;
    gteV0.vy = v0->vy;
    gteV0.vz = v0->vz;
    gteV1.vx = v1->vx;
    gteV1.vy = v1->vy;
    gteV1.vz = v1->vz;
    gteV2.vx = v2->vx;
    gteV2.vy = v2->vy;
    gteV2.vz = v2->vz;
}

INCLUDE_ASM(gte_ldv3c);

void gte_ldrgb(CVECTOR *c)
{
    gteRgb = *c;
}

INCLUDE_ASM(gte_ldlv0);
INCLUDE_ASM(gte_ldclmv);

void gte_ldsxy0(s16 *sxy)
{
    u16 v1;
    u16 v2;

    v1 = sxy[1];
    v2 = sxy[0];
    gteSxy0[1] = v1;
    gteSxy0[0] = v2;
}

void gte_ldsxy1(s16 *sxy)
{
    u16 v1;
    u16 v2;

    v1 = sxy[1];
    v2 = sxy[0];
    gteSxy1[1] = v1;
    gteSxy1[0] = v2;
}

void gte_ldsxy2(s16 *sxy)
{
    u16 v1;
    u16 v2;

    v1 = sxy[1];
    v2 = sxy[0];
    gteSxy2[1] = v1;
    gteSxy2[0] = v2;
}

INCLUDE_ASM(gte_ldsxy3);
INCLUDE_ASM(gte_rtpt);

#ifdef NON_MATCHING
/* 70 of 70 words differ: nonmatch: retail copies gteRotMatrix words 0..4 (20 bytes) into a stack local first and reads m from it (mult/madd chain with mtlo); C reads the global directly, 60 vs 70 words */
void gte_rt(void)
{
    s32 v0;
    s32 v1;
    s32 v2;

    v0 = gteV0.vy * gteRotMatrix.m[1][1] + gteV0.vx * gteRotMatrix.m[1][0] + gteV0.vz * gteRotMatrix.m[1][2];
    gteIr[1] = gteTrans.vy + (v0 >> 12);
    gteMac[1] = gteTrans.vy + (v0 >> 12);
    v1 = gteV0.vy * gteRotMatrix.m[2][1] + gteV0.vx * gteRotMatrix.m[2][0] + gteV0.vz * gteRotMatrix.m[2][2];
    gteIr[2] = gteTrans.vz + (v1 >> 12);
    v2 = gteRotMatrix.m[0][1] * gteV0.vy + gteRotMatrix.m[0][0] * gteV0.vx + gteRotMatrix.m[0][2] * gteV0.vz;
    gteMac[2] = gteTrans.vz + (v1 >> 12);
    gteIr[0] = (v2 >> 12) + gteTrans.vx;
    gteMac[0] = (v2 >> 12) + gteTrans.vx;
}
#else
INCLUDE_ASM(gte_rt);
#endif

void rsinRawNop(void)
{
}

void gteInitDepthScalePreNop(void)
{
}

INCLUDE_ASM(gte_nclip);

void gte_avsz3(void)
{
    gteOtz[0] = (gteSz0 + gteSz1 + gteSz2) / 12;
}

void gte_avsz4(void)
{
    gteOtz[0] = (gteSz0 + gteSz1 + gteSz2 + gteSz3[0]) / 16;
}

void gte_stsxy0(s16 *sxy)
{
    u16 v1;

    v1 = gteSxy0[0];
    sxy[1] = gteSxy0[1];
    *sxy = v1;
}

INCLUDE_ASM(gte_stsxy1);
INCLUDE_ASM(gte_stsxy2);

void gte_stsxy3_f3(POLY_F3 *p)
{
    p->x0 = gteSxy0[0];
    p->y0 = gteSxy0[1];
    p->x1 = gteSxy1[0];
    p->y1 = gteSxy1[1];
    p->x2 = gteSxy2[0];
    p->y2 = gteSxy2[1];
}

void gte_stsxy3_g3(POLY_G3 *p)
{
    p->x0 = gteSxy0[0];
    p->y0 = gteSxy0[1];
    p->x1 = gteSxy1[0];
    p->y1 = gteSxy1[1];
    p->x2 = gteSxy2[0];
    p->y2 = gteSxy2[1];
}

void gte_stsxy3_ft3(POLY_FT3 *p)
{
    p->x0 = gteSxy0[0];
    p->y0 = gteSxy0[1];
    p->x1 = gteSxy1[0];
    p->y1 = gteSxy1[1];
    p->x2 = gteSxy2[0];
    p->y2 = gteSxy2[1];
}

void gte_stsxy3_gt3(POLY_GT3 *p)
{
    p->x0 = gteSxy0[0];
    p->y0 = gteSxy0[1];
    p->x1 = gteSxy1[0];
    p->y1 = gteSxy1[1];
    p->x2 = gteSxy2[0];
    p->y2 = gteSxy2[1];
}

void gte_stsxy3_f4(POLY_F4 *p)
{
    p->x0 = gteSxy0[0];
    p->y0 = gteSxy0[1];
    p->x1 = gteSxy1[0];
    p->y1 = gteSxy1[1];
    p->x2 = gteSxy2[0];
    p->y2 = gteSxy2[1];
}

void gte_stsxy3_g4(POLY_G4 *p)
{
    p->x0 = gteSxy0[0];
    p->y0 = gteSxy0[1];
    p->x1 = gteSxy1[0];
    p->y1 = gteSxy1[1];
    p->x2 = gteSxy2[0];
    p->y2 = gteSxy2[1];
}

void gte_stsxy3_ft4(POLY_FT4 *p)
{
    p->x0 = gteSxy0[0];
    p->y0 = gteSxy0[1];
    p->x1 = gteSxy1[0];
    p->y1 = gteSxy1[1];
    p->x2 = gteSxy2[0];
    p->y2 = gteSxy2[1];
}

void gte_stsxy3_gt4(POLY_GT4 *p)
{
    p->x0 = gteSxy0[0];
    p->y0 = gteSxy0[1];
    p->x1 = gteSxy1[0];
    p->y1 = gteSxy1[1];
    p->x2 = gteSxy2[0];
    p->y2 = gteSxy2[1];
}

void gte_stflg(s32 *flag)
{
    *flag = 0;
}

void gte_stsz3(s32 *sz0, s32 *sz1, s32 *sz2)
{
    *sz0 = gteSz0;
    *sz1 = gteSz1;
    *sz2 = gteSz2;
}

void gte_stsz3c(s32 *sz)
{
    sz[0] = gteSz0;
    sz[1] = gteSz1;
    sz[2] = gteSz2;
}

void gte_stsz4c(s32 *sz)
{
    sz[0] = gteSz0;
    sz[1] = gteSz1;
    sz[2] = gteSz2;
    sz[3] = gteSz3[0];
}

void gte_stszotz(s32 *otz)
{
    *otz = gteOtz[0];
}

void gte_stotz(s32 *otz)
{
    *otz = gteOtz[0];
}

void gte_stopz(s32 *opz)
{
    *opz = gteOpz[0];
}

INCLUDE_ASM(gte_stlvl);

#ifdef NON_MATCHING
/* 3 of 11 words differ: nonmatch 3: pad stored first in asm, ours stores vz first; gteMac[0..3] indices */
void gte_stlvnl(VECTOR *v)
{
  s32 v1;
  s32 v2;
  s32 v3;

  v1 = gteMac[0];
  v2 = gteMac[1];
  v3 = gteMac[2];
  v->pad = gteMac[3];
  v->vx = v1;
  v->vy = v2;
  v->vz = v3;
}
#else
INCLUDE_ASM(gte_stlvnl);
#endif

void gte_stsv(SVECTOR *v)
{
    v->vx = gteMac[0];
    v->vy = gteMac[1];
    v->vz = gteMac[2];
}

void rsinRawNopB(void)
{
}

void gte_strgb(CVECTOR *c)
{
    *c = gteRgb;
}

INCLUDE_DATA(gteDepthScale);

void gteInitDepthScale(void)
{
    gteDepthScale = 0.275f;
}

void gteSetDepthScale(f32 scale)
{
    gteDepthScale = scale;
}

INCLUDE_DATA(lit_F240_08c11bf8);
INCLUDE_DATA(lit_F2048_08c11bfc);
INCLUDE_DATA(lit_F1808_08c11c00);
INCLUDE_DATA(D_08C11C04);
INCLUDE_DATA(lit_F1912_08c11c08);

#ifdef NON_MATCHING
/* 110 of 156 words differ: px/py hoisted before the w/z test helped (150->110); left: proj load order, tail branch shape (bc1tl), lit_F* relocs (header_gaps) */
s32 gteTransPersGum(s16 *sxy, s16 *sz, f32 x, f32 y, f32 z)
{
    f32 vz;
    f32 ex;
    f32 ey;
    f32 ez;
    f32 ew;
    f32 px;
    f32 py;
    f32 pz;
    f32 pw;

    vz = -z;
    ex = x * sysGuViewMatrix.x.x + y * sysGuViewMatrix.y.x + vz * sysGuViewMatrix.z.x + sysGuViewMatrix.w.x;
    ey = x * sysGuViewMatrix.x.y + y * sysGuViewMatrix.y.y + vz * sysGuViewMatrix.z.y + sysGuViewMatrix.w.y;
    ez = x * sysGuViewMatrix.x.z + y * sysGuViewMatrix.y.z + vz * sysGuViewMatrix.z.z + sysGuViewMatrix.w.z;
    ew = x * sysGuViewMatrix.x.w + y * sysGuViewMatrix.y.w + vz * sysGuViewMatrix.z.w + sysGuViewMatrix.w.w;
    pw = ex * sysGuProjMatrix.x.w + ey * sysGuProjMatrix.y.w + ez * sysGuProjMatrix.z.w + ew * sysGuProjMatrix.w.w;
    pz = ex * sysGuProjMatrix.x.z + ey * sysGuProjMatrix.y.z + ez * sysGuProjMatrix.z.z + ew * sysGuProjMatrix.w.z;
    py = ex * sysGuProjMatrix.x.y + ey * sysGuProjMatrix.y.y + ez * sysGuProjMatrix.z.y + ew * sysGuProjMatrix.w.y;
    px = ex * sysGuProjMatrix.x.x + ey * sysGuProjMatrix.y.x + ez * sysGuProjMatrix.z.x + ew * sysGuProjMatrix.w.x;
    if (pw > 0.0f && pz >= 0.0f) {
        sxy[1] = py * D_08C11C04 / pw + 2048.0f - 1912.0f;
        sxy[0] = px * 240.0f / pw + 2048.0f - 1808.0f;
        if (sxy[1] >= -96 && sxy[1] <= 416 && sxy[0] >= -96 && sxy[0] < 609) {
            if (pz == 0.0f)
                *sz = 0;
            else
                *sz = pz * gteDepthScale;
            return 1;
        }
    }
    gteFlag |= 0x80000000;
    return 0;
}
#else
INCLUDE_ASM(gteTransPersGum);
#endif

s32 gteRtptGum(void)
{
    s32 ret;

    gteFlag = 0;
    ret = gteTransPersGum(gteSxy0, &gteSz0, gteV0.vx, gteV0.vy, gteV0.vz);
    if (ret) {
        ret = gteTransPersGum(gteSxy1, &gteSz1, gteV1.vx, gteV1.vy, gteV1.vz);
        if (ret)
            return gteTransPersGum(gteSxy2, &gteSz2, gteV2.vx, gteV2.vy, gteV2.vz);
    }
    return ret;
}

void gteRtpsGum(void)
{
    gteFlag = 0;
    if (gteTransPersGum(gteSxy2, gteSz3, gteV0.vx, gteV0.vy, gteV0.vz) != 0) {
        gteSz0 = gteSz3[0];
        gteOtz[0] = gteSz3[0];
    }
}

void gteRtpsGumQuad(void)
{
    gteFlag = 0;
    gteTransPersGum(gteSxy2, gteSz3, gteV0.vx, gteV0.vy, gteV0.vz);
}

INCLUDE_DATA(lit_F240_08c11c0c);
INCLUDE_DATA(lit_F2048_08c11c10);
INCLUDE_DATA(lit_F1808_08c11c14);
INCLUDE_DATA(D_08C11C18);
INCLUDE_DATA(gteTransPersMapTable);

#ifdef NON_MATCHING
/* 116 of 152 words differ: same as mapTransPers: FPU reg allocation (f2/f3, f6/f7/f8) in view/proj sums; lit_F240/2048/1808 relocs (header_gaps) */
s32 gteTransPersMap(s16 *sxy, s16 *sz, f32 x, f32 y, f32 z)
{
    f32 vx;
    f32 vy;
    f32 vz;
    f32 ex;
    f32 ey;
    f32 ez;
    f32 ew;
    f32 px;
    f32 py;
    f32 pz;
    f32 pw;

    vx = mapVertexScale * x;
    vy = -mapVertexScale * y;
    vz = -mapVertexScale * z;
    ex = vx * sysGuViewMatrix.x.x + vy * sysGuViewMatrix.y.x + vz * sysGuViewMatrix.z.x + sysGuViewMatrix.w.x * mapProjW;
    ey = vx * sysGuViewMatrix.x.y + vy * sysGuViewMatrix.y.y + vz * sysGuViewMatrix.z.y + mapProjW * sysGuViewMatrix.w.y;
    ez = vx * sysGuViewMatrix.x.z + vy * sysGuViewMatrix.y.z + vz * sysGuViewMatrix.z.z + mapProjW * sysGuViewMatrix.w.z;
    ew = vx * sysGuViewMatrix.x.w + vy * sysGuViewMatrix.y.w + vz * sysGuViewMatrix.z.w + mapProjW * sysGuViewMatrix.w.w;
    pw = ex * sysGuProjMatrix.x.w + ey * sysGuProjMatrix.y.w + ez * sysGuProjMatrix.z.w + ew * sysGuProjMatrix.w.w;
    px = ex * sysGuProjMatrix.x.x + ey * sysGuProjMatrix.y.x + ez * sysGuProjMatrix.z.x + ew * sysGuProjMatrix.w.x;
    py = ex * sysGuProjMatrix.x.y + ey * sysGuProjMatrix.y.y + ez * sysGuProjMatrix.z.y + ew * sysGuProjMatrix.w.y;
    pz = ex * sysGuProjMatrix.x.z + ey * sysGuProjMatrix.y.z + ez * sysGuProjMatrix.z.z + ew * sysGuProjMatrix.w.z;
    if (pw > 0.0f && pz >= 0.0f) {
        *sz = (s32)pz * mapDepthScale;
        sxy[1] = 272 - (s32)(py * D_08C11C18 / pw + 2048.0f - gteTransPersMapTable);
        sxy[0] = px * 240.0f / pw + 2048.0f - 1808.0f;
        return 1;
    }
    gteFlag |= 0x80000000;
    return -1;
}
#else
INCLUDE_ASM(gteTransPersMap);
#endif

INCLUDE_ASM(gteRtptMap);
INCLUDE_ASM(gteRotTransPers3Map);

s32 gteRtpsMap(void)
{
    gteFlag = 0;
    return gteTransPersMap(gteSxy2, &gteSz0, gteV0.vx, gteV0.vy, gteV0.vz);
}

INCLUDE_ASM(gteRotTransPersMap);

void gteRtpsMapClip(f32 x, f32 y, f32 z)
{
    gteFlag = 0;
    if (gteTransPersMap(gteSxy2, gteSz3, x, y, z)) {
        if ((u16)(gteSxy2[1] + 128) < 0x211 && gteSxy2[0] >= -128 && gteSxy2[0] < 609) {
            gteSz0 = gteSz3[0];
            gteOtz[0] = gteSz3[0];
        } else {
            gteFlag |= 0x80000000;
        }
    }
}

INCLUDE_ASM(drawCmdSetSemiTrans);
INCLUDE_ASM(gte_stsxy3);
INCLUDE_ASM(gte_stsxy3c);

s32 rsin(s32 angle)
{
  s32 v1;
  v1 = rcossin_tbl[2 * (angle & 0xFFF)];
  if (v1 > 0x7FFF)
    return (v1 & 0xFFF) - 4096;
  return v1;
}

s32 rcos(s32 angle)
{
  s32 v1;
  v1 = rcossin_tbl[2 * (angle & 0xFFF) + 1];
  if (v1 > 0x7FFF)
    return (v1 & 0xFFF) - 4096;
  return v1;
}

void gte_SetTransMatrix(MATRIX *m)
{
    gteTrans.vx = m->t[0];
    gteTrans.vy = m->t[1];
    gteTrans.vz = m->t[2];
}

#ifdef NON_MATCHING
/* 10 of 19 words differ: loads a[7] first then a[0..6]; ordered locals fix the order but the 7th and 8th locals take t4/a1 swapped; declaration order did not change it */
void gte_SetRotMatrix(s32 *a1)
{
    s32 v0, v1, v2, v3, v4, v5, v7, v6;

    v7 = a1[7];
    v0 = a1[0];
    v1 = a1[1];
    v2 = a1[2];
    v3 = a1[3];
    v4 = a1[4];
    v5 = a1[5];
    v6 = a1[6];
    gteRotMatrix[7] = v7;
    gteRotMatrix[0] = v0;
    gteRotMatrix[1] = v1;
    gteRotMatrix[2] = v2;
    gteRotMatrix[3] = v3;
    gteRotMatrix[4] = v4;
    gteRotMatrix[5] = v5;
    gteRotMatrix[6] = v6;
}
#else
INCLUDE_ASM(gte_SetRotMatrix);
#endif

INCLUDE_ASM(drawCmdSetSemiTransProc);

#ifdef NON_MATCHING
/* 109 of 133 words differ: retest */
MATRIX *gteSetPrimBlendProc(MATRIX *a1, MATRIX *a2, MATRIX *a3)
{
    s16 m[3][3];
    MATRIX r;
    s32 tx = a2->t[0];
    s32 ty = a2->t[1];
    s32 tz = a2->t[2];
    s32 i;
    s32 j;
    s32 k;

    r = *a1;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            s32 sum = 0;
            for (k = 0; k < 3; k++) {
                sum += r.m[i][k] * a2->m[k][j];
            }
            m[i][j] = sum >> 12;
        }
    }
    __builtin_memcpy(r.m, m, sizeof(m));
    *a3 = r;
    a3->t[0] = ((ty * a1->m[1][0] + tx * a1->m[0][0] + tz * a1->m[2][0]) >> 12) + a1->t[0];
    a3->t[1] = ((ty * a1->m[1][1] + tx * a1->m[0][1] + tz * a1->m[2][1]) >> 12) + a1->t[1];
    a3->t[2] = ((ty * a1->m[1][2] + tx * a1->m[0][2] + tz * a1->m[2][2]) >> 12) + a1->t[2];
    return a3;
}
#else
INCLUDE_ASM(gteSetPrimBlendProc);
#endif

#ifdef NON_MATCHING
/* Vertex-loop strength reduction and register scheduling (46 words differ) */
void gteSetPrimBlend(u16 mode, drawCmd_t *cmd, s32 count)
{
    cmd->blend_src = 10;
    cmd->blend_dst = 10;
    switch (mode) {
    case 0:
        cmd->blend_src = 6;
        cmd->blend_dst = 3;
        cmd->blend_op = 0;
        if (count != 0) {
            const GuVertexTCV16 *vertex = cmd->vtx.tcv;
            s32 i = 0;

            if (count > 0) {
                do {
                    u32 color = gteBlendAlpha(vertex->color, 25);
                    cmd->vtx.tcv[i++].color = color;
                } while (++vertex, count != i);
            }
        } else {
            cmd->color = gteBlendAlpha(cmd->color, 25);
        }
        return;
    case 1:
        cmd->blend_src = 6;
        cmd->blend_dst = 5;
        cmd->blend_op = 0;
        if (count != 0) {
            const GuVertexTCV16 *vertex = cmd->vtx.tcv;
            s32 i = 0;

            if (count > 0) {
                do {
                    u32 color = gteBlendAlpha(vertex->color, 24);
                    cmd->vtx.tcv[i++].color = color;
                } while (++vertex, count != i);
            }
        } else {
            cmd->color = gteBlendAlpha(cmd->color, 24);
        }
        return;
    case 2:
        cmd->blend_srcfix = -1;
        cmd->blend_op = mode;
        cmd->blend_dstfix = -1;
        return;
    case 3: {
        u32 color = cmd->color;
        s32 g2 = ((color >> 8) & 255) * 2;
        s32 r2 = (color & 255) * 2;
        s32 b2 = ((color >> 16) & 255) * 2;
        u8 g = 63, r = 63, b = 63;
        u8 a = color >> 24;

        if (g2 < 256)
            g = (u32)g2 >> 2;
        if (r2 < 256)
            r = (u32)r2 >> 2;
        if (b2 < 256)
            b = (u32)b2 >> 2;

        cmd->color = r | (g << 8) | (b << 16) | ((u32)a << 24);
        cmd->blend_srcfix = -1;
        cmd->blend_dstfix = -1;
        cmd->blend_op = 0;
        return;
    }
    }
}
#else
INCLUDE_ASM(gteSetPrimBlend);
#endif

#ifdef NON_MATCHING
/* basis copy, multiply accumulator scheduling and register allocation (126 words differ; 128 vs 125 words) */
s32 gteRotTransPers(const SVECTOR *vertex, s16 *screen, u32 *depthCue, u32 *flag)
{
    MATRIX rotation;
    s16 x, y, z;
    s32 tx, ty, tz;
    s32 h, offsetX, offsetY;
    s32 sx, sy, depth;
    s16 depthQuarter;

    __builtin_memcpy(&rotation, &gteRotMatrix, __builtin_offsetof(MATRIX, t));
    y = vertex->vy;
    x = vertex->vx;
    z = vertex->vz;
    tx = ((rotation.m[0][1] * y + rotation.m[0][0] * x + rotation.m[0][2] * z) >> 12) + gteTrans.vx;
    ty = ((y * rotation.m[1][1] + x * rotation.m[1][0] + z * rotation.m[1][2]) >> 12) + gteTrans.vy;
    tz = ((y * rotation.m[2][1] + x * rotation.m[2][0] + z * rotation.m[2][2]) >> 12) + gteTrans.vz;
    h = gteH;
    offsetX = gteOfx;
    offsetY = gteOfy;
    gteV0.vz = z;
    gteV0.vy = y;
    if (tz == 0) {
        tz = 1;
    }
    gteFlag = 0;
    sx = (tx * h) / tz;
    gteV0.vx = x;
    *flag = 0;
    *depthCue = 0;
    sy = (ty * h) / tz;
    depth = tz > -tz ? tz : -tz;
    gteSz3[0] = depth;
    gteSz0 = depth;
    depthQuarter = depth / 4;
    gteOtz[0] = depthQuarter;
    gteSxy2[0] = sx + offsetX;
    screen[0] = sx + offsetX;
    gteSxy2[1] = sy + offsetY;
    screen[1] = sy + offsetY;
    return depthQuarter;
}
#else
INCLUDE_ASM(gteRotTransPers);
#endif

void gteRotTransPersNop(void)
{
}

void gteSetProjectionPreNop(void)
{
}

void gteSetProjectionPreNopUpdate(u32 *a1)
{
    u32 *base;
    u32 *p;
    s32 count;
    s32 i;

    if (a1[0] == 0) {
        count = a1[1];
        a1[0] = 1;
        base = a1 + 2;
        p = a1 + 1;
        for (i = 0; i < count; i++) {
            p[1] += (u32)base;
            p[3] += (u32)base;
            p[5] += (u32)base;
            p += 7;
        }
    }
}

void gteSetProjection(s32 h)
{
    gteSetH(h);
    SetGeomOffset(240, 136);
}

s32 gteSetProjectionRet0(s32 id, GsF_LIGHT *light)
{
    return 0;
}

void gteSetProjectionNop(s32 a1)
{
}

void fldSetPrimPtrPreNop(void)
{
}

void gteSetProjectionNopB(void)
{
}

void gteSetProjectionNopC(void)
{
}

void fldSetPrimPtr(cmbAddPrimWork_t *a1)
{
    fldPrimPtr = a1;
}

void fldSetPrimPtrNop(void)
{
}

void gteSetRotTransMatrixPreNop(void)
{
}

void fldSetPrimPtrNopB(void)
{
}

void fldSetPrimPtrNopC(void)
{
}

void fldSetPrimPtrNopD(void)
{
}

void fldSetPrimPtrNopE(void)
{
}

void fldSetPrimPtrNopF(void)
{
}

void fldSetPrimPtrNopG(void)
{
}

void fldSetPrimPtrNopH(void)
{
}

void fldSetPrimPtrNopI(void)
{
}

void fldSetPrimPtrNopJ(void)
{
}

void fldSetPrimPtrNopK(void)
{
}

void fldSetPrimPtrNopL(void)
{
}

void fldSetPrimPtrNopM(void)
{
}

void fldSetPrimPtrNopN(void)
{
}

void fldSetPrimPtrNopO(void)
{
}

void fldSetPrimPtrNopP(void)
{
}

void fldSetPrimPtrNopQ(void)
{
}

void fldSetPrimPtrNopR(void)
{
}

void fldSetPrimPtrNopS(void)
{
}

void fldSetPrimPtrNopT(void)
{
}

void fldSetPrimPtrNopU(void)
{
}

void fldSetPrimPtrNopV(s32 a1, s32 a2, mapPrimWork_t *a3)
{
}

s32 fldSetPrimPtrRet0(void)
{
    return 0;
}

s32 gteSetRotTransMatrixPreRet0(void)
{
    return 0;
}

void fldSetPrimPtrNopW(void)
{
}

#ifdef NON_MATCHING
/* retail copies each s16 pair with one lw/sw; field stores give lh/sh pairs */
void fldSetPrimPtrNopWProc(u32 *tim, GsIMAGE *image)
{
    u32 flags = *tim;
    sysTimBlock_t *block = (sysTimBlock_t *)(tim + 1);

    image->pmode = flags;
    if (flags & 8) {
        image->clut = (u32 *)(block + 1);
        image->cx = block->x;
        image->cy = block->y;
        image->cw = block->w;
        image->ch = block->h;
        block = (sysTimBlock_t *)((u8 *)block + (block->size & ~3));
    } else {
        image->cx = 0;
        image->cy = 0;
        image->cw = 0;
        image->ch = 0;
        image->clut = NULL;
    }
    image->pixel = (u32 *)(block + 1);
    image->px = block->x;
    image->py = block->y;
    image->pw = block->w;
    image->ph = block->h;
}
#else
INCLUDE_ASM(fldSetPrimPtrNopWProc);
#endif

void fldSetPrimPtrNopX(void)
{
}

s32 fldSetPrimPtrRet0B(void)
{
    return 0;
}

void fldSetPrimPtrNopY(void)
{
}

void fldSetPrimPtrNopZ(void)
{
}

void fldSetPrimPtrNopAA(void)
{
}

s32 fldSetPrimPtrRet0C(void)
{
    return 0;
}

void fldSetPrimPtrNopAB(void)
{
}

void fldSetPrimPtrNopAC(void)
{
}

void fldSetPrimPtrNopAD(void)
{
}

void fldSetPrimPtrNopAE(void)
{
}

void fldSetPrimPtrNopAF(void)
{
}

void fldSetPrimPtrNopAG(void)
{
}

void fldSetPrimPtrNopAH(void)
{
}

void fldSetPrimPtrNopAI(void)
{
}

void fldSetPrimPtrNopAJ(void)
{
}

void fldSetPrimPtrNopAK(void)
{
}

s32 fldSetPrimPtrRet0D(void)
{
    return 0;
}

INCLUDE_ASM(fldSetPrimPtrRetDProc);

void fldSetPrimPtrNopAL(void)
{
}

void fldSetPrimPtrNopAM(void)
{
}

void fldSetPrimPtrNopAN(void)
{
}

void fldSetPrimPtrNopAO(void)
{
}

void fldSetPrimPtrNopAP(void)
{
}

void fldSetPrimPtrNopAQ(void)
{
}

INCLUDE_DATA(fldSetPrimPtrNopAQProcValue);

INCLUDE_ASM(fldSetPrimPtrNopAQProc);

s32 fldSetPrimPtrRet0E(void)
{
    return 0;
}

void fldSetPrimPtrRetESet(fldDrawObjPrimsWork_t *a1, fldMapObj_t *a2, s32 a3)
{
    a2->prims = &a1[a3];
}

void fldSetPrimPtrNopAR(void)
{
}

void fldSetPrimPtrNopAS(void)
{
}

void fldSetPrimPtrNopAT(void)
{
}

void fldSetPrimPtrNopAU(void)
{
}

void fldSetPrimPtrNopAV(void)
{
}

s32 fldSetPrimPtrRet0F(void)
{
    return 0;
}

s32 fldSetPrimPtrRet0G(void)
{
    return 0;
}

s32 fldSwapPrimBufProc(fldPrimBufState_t *a1)
{
    fldSetPrimPtrNopAQProcValue = *a1;
    return 0;
}

INCLUDE_ASM(gteSetRotTransMatrix);

void gteSetRotTransMatrixNop(void)
{
}

void fldGetPrimPtrPreNop(void)
{
}

s32 gteSetRotTransMatrixRet0(void)
{
    return 0;
}

void gteSetRotTransMatrixNopB(void)
{
}

void gteSetRotTransMatrixNopC(void)
{
}

void gteSetRotTransMatrixNopD(void)
{
}

cmbAddPrimWork_t *fldGetPrimPtr(void)
{
    return fldPrimPtr;
}

void fldGetPrimPtrNop(void)
{
}

void gteSinDegPreNop(void)
{
}

void fldGetPrimPtrNopB(void)
{
}

void fldGetPrimPtrNopC(void)
{
}

void fldGetPrimPtrNopD(void)
{
}

void fldGetPrimPtrNopE(void)
{
}

void fldGetPrimPtrNopF(void)
{
}

s32 fldGetPrimPtrRet0(void)
{
    return 0;
}

void fldGetPrimPtrNopG(void)
{
}

INCLUDE_ASM(fldGetPrimPtrNopGSet);

void fldGetPrimPtrNopH(void)
{
}

INCLUDE_DATA(D_08C11C20);

INCLUDE_ASM(fldGetPrimPtrNopHGet);
INCLUDE_DATA(gteDegToRad);
INCLUDE_DATA(gteAngleUnit);

INCLUDE_ASM(gteSinDeg);
INCLUDE_DATA(D_08C11C2C);
INCLUDE_DATA(D_08C11C30);

INCLUDE_ASM(gteCosDeg);
INCLUDE_ASM(gteCosDegProc);
