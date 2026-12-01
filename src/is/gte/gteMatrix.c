#include "common.h"
#include "gte/gteMatrix.h"
#include "gte/gteRotMatrix.h"
#include "lib/crt/crt0.h"
#include "section/bss_0001.h"

INCLUDE_ASM(shopBuildCardList);

void sysGetCardCountPreNop(void)
{
}

INCLUDE_ASM(sysGetCardCountPreNopInit);
INCLUDE_ASM(cmpGetItemListBuf);
INCLUDE_ASM(sysGetCardCount);
INCLUDE_ASM(cmpConsumableToggleMode);
INCLUDE_ASM(cmpGetConsumableMode_0);
INCLUDE_ASM(cmpCardSelectKind);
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
INCLUDE_ASM(mmpAnalyzeLoadEnemy);
INCLUDE_ASM(mmpAnalyzeFree);
INCLUDE_ASM(mmpAnalyzeDrawPicture);
INCLUDE_ASM(mmpAnalyzeCountAnalyzed);
INCLUDE_ASM(mmpAnalyzeInitList);

void mmpAnalyzeFreeNop(void)
{
}

void sysFindMemberByPersonaPreNop(void)
{
}

INCLUDE_ASM(sysFindMemberByPersona);
INCLUDE_ASM(shopRequestMenu);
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
INCLUDE_ASM(ApplyMatrixLV);
INCLUDE_ASM(ApplyMatrixSV);

#ifdef NON_MATCHING
/* 14 of 28 words differ: gteRotMatrix[0..7] stores (pseudocode dword_8E62170.. as indices 1-6, 7=188); only load order differs (target 0,7,1..6, ours 0,6,7..); temps and direct forms tried */
s32 *gteLoadRotMatrix(s16 *p0, s32 *p1)
{
    s32 v2, v3, v4, v5, v6, v7, v8, v9;

    RotMatrix(p0, (u16 *)p1);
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
INCLUDE_ASM(gteLoadRotMatrix);
#endif

INCLUDE_ASM(gteLoadRotMatrixProc);
INCLUDE_ASM(fldSetRotMatrixYXZ);
INCLUDE_ASM(gteLoadRotMatrixZYX);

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

INCLUDE_ASM(SetRotMatrixY);
INCLUDE_ASM(SetRotMatrixZ);
INCLUDE_ASM(TransMatrix);
INCLUDE_ASM(ScaleMatrix);
INCLUDE_ASM(ScaleMatrixL);
INCLUDE_ASM(SetRotMatrix);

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
INCLUDE_ASM(SetTransMatrix);
INCLUDE_ASM(PushMatrix);
INCLUDE_ASM(PopMatrix);
INCLUDE_ASM(ReadRotMatrix);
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

INCLUDE_ASM(SetGeomOffset);

void gteSetH(s32 h)
{
    gteH = h;
}

INCLUDE_ASM(ReadGeomOffset);

s32 gteGetH(void)
{
    return gteH;
}

INCLUDE_ASM(gte_ldv0);
INCLUDE_ASM(gte_rtps);
INCLUDE_ASM(gte_stsxy);
INCLUDE_ASM(gte_stsz);
INCLUDE_ASM(RotTrans);
INCLUDE_ASM(RotTransSV);

void gteGetHNop(void)
{
}

INCLUDE_ASM(NormalClip);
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
INCLUDE_ASM(SquareRoot0);
INCLUDE_ASM(rcosRaw);
INCLUDE_ASM(rsinRaw);
INCLUDE_ASM(csqrt);
INCLUDE_ASM(ratan2);
INCLUDE_ASM(gte_ldv1);
INCLUDE_ASM(gte_ldv2);
INCLUDE_ASM(gte_ldv3);
INCLUDE_ASM(gte_ldv3c);
INCLUDE_ASM(gte_ldrgb);
INCLUDE_ASM(gte_ldlv0);
INCLUDE_ASM(gte_ldclmv);
INCLUDE_ASM(gte_ldsxy0);
INCLUDE_ASM(gte_ldsxy1);
INCLUDE_ASM(gte_ldsxy2);
INCLUDE_ASM(gte_ldsxy3);
INCLUDE_ASM(gte_rtpt);
INCLUDE_ASM(gte_rt);

void rsinRawNop(void)
{
}

void gteInitDepthScalePreNop(void)
{
}

INCLUDE_ASM(gte_nclip);
INCLUDE_ASM(gte_avsz3);
INCLUDE_ASM(gte_avsz4);
INCLUDE_ASM(gte_stsxy0);
INCLUDE_ASM(gte_stsxy1);
INCLUDE_ASM(gte_stsxy2);
INCLUDE_ASM(gte_stsxy3_f3);

void gte_stsxy3_g3(POLY_G3 *p)
{
    p->x0 = gteSxy0[0];
    p->y0 = gteSxy0[1];
    p->x1 = gteSxy1[0];
    p->y1 = gteSxy1[1];
    p->x2 = gteSxy2[0];
    p->y2 = gteSxy2[1];
}

INCLUDE_ASM(gte_stsxy3_ft3);
INCLUDE_ASM(gte_stsxy3_gt3);
INCLUDE_ASM(gte_stsxy3_f4);
INCLUDE_ASM(gte_stsxy3_g4);
INCLUDE_ASM(gte_stsxy3_ft4);
INCLUDE_ASM(gte_stsxy3_gt4);
INCLUDE_ASM(gte_stflg);
INCLUDE_ASM(gte_stsz3);
INCLUDE_ASM(gte_stsz3c);
INCLUDE_ASM(gte_stsz4c);
INCLUDE_ASM(gte_stszotz);
INCLUDE_ASM(gte_stotz);
INCLUDE_ASM(gte_stopz);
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

INCLUDE_ASM(gte_stsv);

void rsinRawNopB(void)
{
}

INCLUDE_ASM(gte_strgb);
INCLUDE_ASM(gteInitDepthScale);
INCLUDE_ASM(gteSetDepthScale);
INCLUDE_ASM(gteTransPersGum);
INCLUDE_ASM(gteRtptGum);
INCLUDE_ASM(gteRtpsGum);
INCLUDE_ASM(gteRtpsGumQuad);
INCLUDE_ASM(gteTransPersMap);
INCLUDE_ASM(gteRtptMap);
INCLUDE_ASM(gteRotTransPers3Map);

s32 gteRtpsMap(void)
{
    gteFlag = 0;
    return gteTransPersMap(gteSxy2, &gteSz0, gteV0.vx, gteV0.vy, gteV0.vz);
}

INCLUDE_ASM(gteRotTransPersMap);
INCLUDE_ASM(gteRtpsMapClip);
INCLUDE_ASM(drawCmdSetSemiTrans);
INCLUDE_ASM(gte_stsxy3);
INCLUDE_ASM(gte_stsxy3c);

s32 rsin(s16 flags)
{
  s32 v1;
  v1 = rcossin_tbl[2 * (flags & 0xFFF)];
  if (v1 > 0x7FFF)
    return (v1 & 0xFFF) - 4096;
  return v1;
}

INCLUDE_ASM(rcos);
INCLUDE_ASM(gte_SetTransMatrix);
INCLUDE_ASM(gte_SetRotMatrix);
INCLUDE_ASM(drawCmdSetSemiTransProc);
INCLUDE_ASM(gteSetPrimBlendProc);
INCLUDE_ASM(gteSetPrimBlend);
INCLUDE_ASM(gteRotTransPers);

void gteRotTransPersNop(void)
{
}

void gteSetProjectionPreNop(void)
{
}

INCLUDE_ASM(gteSetProjectionPreNopUpdate);
INCLUDE_ASM(gteSetProjection);

s32 gteSetProjectionRet0(s32 a1, s32 a2)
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

void fldSetPrimPtr(s32 a1)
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

INCLUDE_ASM(fldSetPrimPtrNopWProc);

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

INCLUDE_ASM(fldSetPrimPtrNopAQProc);

s32 fldSetPrimPtrRet0E(void)
{
    return 0;
}

INCLUDE_ASM(fldSetPrimPtrRetESet);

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

INCLUDE_ASM(fldSwapPrimBufProc);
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

s32 fldGetPrimPtr(void)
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

INCLUDE_ASM(fldGetPrimPtrNopHGet);
INCLUDE_ASM(gteSinDeg);
INCLUDE_ASM(gteCosDeg);
INCLUDE_ASM(gteCosDegProc);
