#include "common.h"
#include "battle/btlActEffect.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "camp/cmpTop.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "contact/comSelect.h"
#include "contact/emtEmotion.h"
#include "debug/dbgHit.h"
#include "debug/dbgModelMenu.h"
#include "dungeon/cmbMap.h"
#include "effect/efcBufu.h"
#include "effect/efcEclipseMirror.h"
#include "effect/efcGry.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcSummonGuards.h"
#include "encount/encRoll.h"
#include "event/eflwBranchFunc.h"
#include "event/evtModel.h"
#include "event/evtScript.h"
#include "facility/fclPersona.h"
#include "field/fldAutoMap.h"
#include "field/fldGroup.h"
#include "field/fldMain.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "gte/gteMatrix.h"
#include "lib/crt/crt0.h"
#include "lib/libc/libc.h"
#include "lib/sceGum/sceGum.h"
#include "lib/sceGum/sceGumScale.h"
#include "menu/menuCommon.h"
#include "menu/menuPartyStatus.h"
#include "menu/menuWin.h"
#include "menu/mmpAnalyzeMember.h"
#include "quest/qstDraw.h"
#include "quest/qstEditor.h"
#include "section/bss_0001.h"
#include "sound/sndControl.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"
#include "lib/libm/libm.h"
#include "lib/sceGu/sceGuSetCallback2.h"

typedef u16 fldMapFrameVertex_t[3];
static inline __attribute__((always_inline)) void fldPlayWarpSound(void)
{
    fldLocation_t *location = &fldLocation;
    s32 x = location->x / 2;
    s32 y = location->y / 2;
    u8 width = location->field_5;
    s32 cell = x + y * width;
    s32 tile = fldMapWork->setupFloorTiles[cell];
    u8 sound = fldUpdateSceneValueB[0];
    s32 selected = (tile >> 8) & 3;
    if (selected != sound) {
        fldUpdateSceneValueB[0] = selected;
    }
    sound = fldUpdateSceneValueB[0];
    sndPlaySe(0, fldMapSeTable[location->map][sound] + 266);
}

static inline void fldFloorResolve16(u16 **slot, fldMapLink_t link)
{
    if (FLD_MAP_LINK_IS_NONE(link)) {
        *slot = (u16 *)link;
    } else {
        *slot = (u16 *)(link + FLD_MAP_LINK_FROM_PTR(sysModeFieldIndex.floorEntryTable));
    }
}
static inline void fldFloorResolve8(u8 **slot, fldMapLink_t link)
{
    if (FLD_MAP_LINK_IS_NONE(link)) {
        *slot = (u8 *)link;
    } else {
        *slot = (u8 *)(link + FLD_MAP_LINK_FROM_PTR(sysModeFieldIndex.floorEntryTable));
    }
}

static inline __attribute__((always_inline)) s32 fldTransformLoadedPolys(fldMapObj_t *obj, fldDrawObjPrimsWork_t *prims)
{
    u16 *poly = (void *)prims->polys;
    SVECTOR *verts = prims->verts;
    s32 count = prims->timer;
    s32 vertexCount = prims->frame;

    while (count) {
        cmbDrawRotPolyF3Work_t *header = (void *)poly;

        switch (header->objFlags & 0xFD) {
        case 0x20:
            cmbTransformPolyF3(poly, verts, 1, obj);
            poly += sizeof(cmbDrawRotPolyF3Work_t) / sizeof(*poly);
            count--;
            break;
        case 0x24:
            cmbTransformPolyFT3(poly, verts, 1, obj);
            poly += sizeof(cmbDrawRotPolyFT3Work_t) / sizeof(*poly);
            count--;
            break;
        case 0x28:
            cmbTransformPolyF4(poly, verts, 1, obj);
            poly += sizeof(cmbDrawRotPolyF4Work_t) / sizeof(*poly);
            count--;
            break;
        case 0x2C:
            cmbTransformPolyFT4(poly, verts, 1, obj);
            poly += sizeof(cmbDrawRotPolyFT4Work_t) / sizeof(*poly);
            count--;
            break;
        }
    }
    return vertexCount;
}
static inline __attribute__((always_inline)) void fldLoadCellObjTransform(fldMapObj_t *obj, const u16 *tile, s32 x, s32 z)
{
    obj->rot.vx = 0;
    obj->rot.vy = (*tile >> 14) << 10;
    obj->pos = x * 512;
    obj->matrix.t[0] = obj->pos;
    obj->matrix.t[1] = 0;
    obj->posY = 0;
    obj->matrix.t[2] = z;
    obj->posZ = z;
    obj->rot.vz = 0;
    gteLoadRotMatrix(&obj->rot, &obj->matrix);
}
static inline __attribute__((always_inline)) void fldRotateMapObjOffset(SVECTOR *rot, VECTOR *pos)
{
    MATRIX m;

    gteLoadRotMatrix(rot, &m);
    m.t[0] = pos->vx;
    m.t[1] = pos->vy;
    m.t[2] = pos->vz;
    /* ApplyMatrixLV reads only the three vector components, not VECTOR's pad. */
    ApplyMatrixLV(&m, (VECTOR *)(void *)m.t, pos);
}

static inline __attribute__((always_inline)) void fldPlayerInputDirection(s32 dir)
{
    s32 facing = (fldLocation.dir + dir) & 7;
    s32 previous = cmbPlayerSprPos.fldPlayerDir;

    if (previous != facing) {
        s32 diff = facing - previous;
        s32 turn = diff > -diff ? diff : -diff;
        s32 oppositeTurn = 8 - turn;
        s32 sign = diff > 0 ? 1 : -1;

        if ((u32)(diff + 3) >= 7)
            sign = -sign;
        turn = turn < oppositeTurn ? turn : oppositeTurn;
        if (sign == fldTurnSign || fldTurnSign == 0) {
            fldTurnAngle += turn * 8;
        } else {
            s32 angle = turn * 8;

            if (angle == fldTurnAngle) {
                fldTurnAngle = 0;
                fldPlayerTurnTarget[0] = (fldPlayerTurnTarget[0] + 256) & 0xE00;
                sign = 0;
            } else if (fldTurnAngle < angle) {
                fldTurnAngle = angle - fldTurnAngle;
            } else {
                fldTurnAngle -= angle;
                sign = -sign;
            }
        }
        fldTurnSign = sign;
        cmbPlayerSprPos.fldPlayerDir = facing;
    }
    cmbPlayerSprPos.cmbPlayerSprFlags |= 0x80000100 | dir;
    cmbPlayerSprPos.cmbPlayerSprDir = dir;
}

static inline u32 fldSetupFloorFlagSet(u16 id)
{
    return sysGameWork.flags[id >> 5] & (1U << (id & 31));
}

INCLUDE_DATA(fldMapWorkSize);
INCLUDE_DATA(fldMapWorkMode);
INCLUDE_DATA(fldMapHdrMode);
INCLUDE_DATA(fldMapWork);
INCLUDE_DATA(fldMapHdr);

INCLUDE_ASM(fldAllocMapWork);

void fldFreeMapWork(void)
{
    s32 timeout;

    if (fldMapHdrMode == 1 && fldMapHdr) {
        sysMemFree(fldMapHdr);
    }
    if (fldMapWork) {
        sysMemFree(fldMapWork);
    }
    fldMapHdr = NULL;
    fldMapWork = NULL;
    if (fldMemBuf) {
        sysMemFree(fldMemBuf);
        fldMemBuf = NULL;
    }
    if (fldMapWorkPtr) {
        sysMemFree(fldMapWorkPtr);
        fldMapWorkPtr = NULL;
    }
    fldQuestMapData = 0;
    if (fldMapHdrBuf) {
        sysMemFree(fldMapHdrBuf);
    }
    fldMapHdrBuf = NULL;
    if (fldFloorData) {
        sysMemFree(fldFloorData);
    }
    fldFloorData = NULL;
    timeout = 60;
    do {
        sysWaitFrame(0);
        timeout--;
    } while ((sndCheckSe(32, 0) || sndCheckSe(32, 1) || sndCheckSe(32, 2)) && timeout);
    sndFreeBank(32, 1);
    cmbFreeEffectTex();
}

fldMapHdr_t *fldGetMapHdr(void)
{
    return fldMapHdr;
}

fldMapWork_t *fldGetMapWork(void)
{
    return fldMapWork;
}

INCLUDE_ASM(fldSetupTempMapBuf);

#ifdef NON_MATCHING
/* 18 of 20 words differ: 2D cell[layer][...] folds the -1 into the lhu offset; flat u16 cell with u32 layer local matches (header gap row, tmp/fldGetCellRoom.flat.c) */
s32 fldGetCellRoom(s32 floor, s32 x, s32 y)
{
    u32 layer = fldCurMapHdr.hdr->layerCount - floor - 1;

    return fldFloorData->cell[layer][y * 96 + x] & 0x1F;
}
#else
INCLUDE_ASM(fldGetCellRoom);
#endif

INCLUDE_ASM(fldGetFloorRooms);

void fldClearTexPages(void)
{
    fldTexPage_t *p = fldTexPageTable;
    u32 *t = fldTextureTable;

    do {
        p->ent[0].mem = 0;
        p->ent[1].mem = 0;
        p->ent[2].mem = 0;
        p->ent[3].mem = 0;
        p++;
        *t++ = 0;
    } while (p != fldTexPageTable + sizeof(fldTexPageTable) / sizeof(*p));
}

INCLUDE_ASM(fldSaveTexPages);
INCLUDE_ASM(fldRestoreTexPages);

s32 fldGetTexPagePicture(u16 page, u32 flags, u16 v)
{
    return fldTexPageTable[page].ent[((v - 256) / 128) * 2 + ((flags >> 5) & 1)].mem;
}

#ifdef NON_MATCHING
/* 45 of 50 words differ: redraft vs fldTexPage_t ent[4]: 45/50 off, sched/reg alloc differs (target computes ent offset via sll before fldTexPageTable lui) */
void fldSetTexPage(void *picture, s32 page, u32 flags, s32 v)
{
    u32 slot = ((flags >> 5) & 1) + 2 * ((u32)(v - 256) >> 7);
    fldTexPage_t *tex = &fldTexPageTable[page];

    tex->ent[slot].mem = (s32)picture;
    if (slot == 0) {
        tex->ent[2].mem = (s32)picture;
        tex->ent[2].y = 0;
        tex->ent[0].x = 0;
        tex->ent[0].y = 0;
        tex->ent[2].x = 0;
    } else if (slot == 1) {
        tex->ent[3].mem = (s32)picture;
        tex->ent[3].x = -64;
        tex->ent[3].y = 0;
        tex->ent[1].x = -64;
        tex->ent[1].y = 0;
    } else if (slot == 2) {
        tex->ent[2].y = -128;
        tex->ent[2].x = 0;
    } else if (slot == 3) {
        tex->ent[3].y = -128;
        tex->ent[3].x = -64;
    }
}
#else
INCLUDE_ASM(fldSetTexPage);
#endif

#ifdef NON_MATCHING
/* 40 of 47 words differ: tv fields u16 loads ok; retail ext $x,7,9 for v>>7 (srl emitted); 12*a2 scheduling differs; 38 words */
s32 fldApplyTexPageFT4(drawCmd_t *a1, s32 a2)
{
    u16 v = a1->tv[0].v;
    u32 u = (u16)a1->tv[0].u;
    s32 v5 = ((u >> 6) & 1) + 2 * ((v >> 7) & 0x1FF);
    GuVertexTV16 *v6 = &a1->tv[1];
    GuVertexTV16 *v7 = &a1->tv[2];
    GuVertexTV16 *v8 = &a1->tv[3];
    fldTexPageTableRec_t *v9 = (fldTexPageTableRec_t *)&fldTexPageTable[12 * a2 + 3 * v5];
    if (v5) {
        s16 value = v9->value;
        u16 v11 = a1->tv[1].u;
        u16 v12 = a1->tv[2].u;
        a1->tv[0].u = value + u;
        s16 v13 = value + v12;
        s16 speed = v9->speed;
        u16 v15 = a1->tv[3].u;
        a1->tv[1].u = value + v11;
        s16 v16 = value + v15;
        a1->tv[0].v = speed + v;
        u16 v17 = v6->v;
        a1->tv[3].u = v16;
        v6->v = speed + v17;
        u16 v18 = v7->v;
        a1->tv[2].u = v13;
        v7->v = speed + v18;
        v8->v += speed;
    }
    return v9->mem;
}
#else
INCLUDE_ASM(fldApplyTexPageFT4);
#endif

#ifdef NON_MATCHING
/* 42 of 47 words differ: retest */
s32 fldApplyTexPageGT4(GuVertexTCV16 *vtx, s32 page)
{
    GuVertexTCV16 *v1;
    GuVertexTCV16 *v2;
    GuVertexTCV16 *v3;
    fldTexPageEnt_t *ent;
    s32 quad;
    s16 du;
    s16 dv;

    quad = (vtx->u >> 6 & 1) + (vtx->v >> 7) * 2;
    v1 = &vtx[1];
    v2 = &vtx[2];
    v3 = &vtx[3];
    ent = &fldTexPageTable[page].ent[quad];
    if (quad) {
        du = ent->x;
        vtx->u += du;
        v1->u += du;
        v2->u += du;
        v3->u += du;
        dv = ent->y;
        vtx->v += dv;
        v1->v += dv;
        v2->v += dv;
        v3->v += dv;
    }
    return ent->mem;
}
#else
INCLUDE_ASM(fldApplyTexPageGT4);
#endif

#ifdef NON_MATCHING
/* 30 of 40 words differ: uses fldTexPageEnt_t ent x/y, no gap now; 30 words (14 reg-only): retail ext v0,t2,7,9 for v>>7 where ours gives srl; ent address/loads schedule differs; tried local temps in Hex-Rays order, plain += */
s32 fldApplyTexPageFT3(drawCmd_t *a1, s32 a2)
{
    u16 v;
    u32 u;
    s32 q;
    GuVertexTV16 *v6;
    GuVertexTV16 *v7;
    fldTexPageEnt_t *ent;
    s16 x;
    u16 tu1;
    u16 tu2;
    s16 y;
    u16 tv1;

    v = a1->tv[0].v;
    u = a1->tv[0].u;
    q = ((u >> 6) & 1) + 2 * (v >> 7);
    v6 = &a1->tv[1];
    v7 = &a1->tv[2];
    ent = &fldTexPageTable[a2].ent[q];
    if (q != 0) {
        x = ent->x;
        tu1 = a1->tv[1].u;
        tu2 = a1->tv[2].u;
        a1->tv[0].u = x + u;
        y = ent->y;
        a1->tv[2].u = x + tu2;
        a1->tv[0].v = y + v;
        tv1 = v6->v;
        a1->tv[1].u = x + tu1;
        v6->v = y + tv1;
        v7->v += y;
    }
    return ent->mem;
}
#else
INCLUDE_ASM(fldApplyTexPageFT3);
#endif

#ifdef NON_MATCHING
/* 37 of 40 words differ: same shape as FT3 on u16 *uv; same ext vs srl and schedule diff */
s32 fldApplyTexPageGT3(u16 *uv, s32 page)
{
    u16 v;
    u32 u;
    s32 q;
    u16 *v6;
    u16 *v7;
    fldTexPageEnt_t *ent;
    s16 x;
    u16 u1;
    u16 u2;
    s16 y;
    u16 v1;

    v = uv[1];
    u = uv[0];
    q = ((u >> 6) & 1) + 2 * (v >> 7);
    v6 = uv + 8;
    v7 = uv + 16;
    ent = &fldTexPageTable[page].ent[q];
    if (q != 0) {
        x = ent->x;
        u1 = uv[8];
        u2 = uv[16];
        uv[0] = x + u;
        y = ent->y;
        uv[16] = x + u2;
        uv[1] = y + v;
        v1 = v6[1];
        uv[8] = x + u1;
        v6[1] = y + v1;
        v7[1] += y;
    }
    return ent->mem;
}
#else
INCLUDE_ASM(fldApplyTexPageGT3);
#endif

s32 fldGetTexture(u16 index)
{
    return fldTextureTable[index];
}

void fldSetTexture(u16 index, s32 picture)
{
    fldTextureTable[index] = picture;
}

INCLUDE_ASM(fldFreeTextures);

#ifdef NON_MATCHING
/* 69 of 71 words differ: table walk with row ptr + col switch; frame/regalloc differs from target (s8/s7 loop counters), shape of switch not found */
void fldInvertTexPages(s32 arg)
{
    s32 row;
    s32 col;
    u32 *head;
    u32 *p;
    u32 next;

    head = fldTexPageTable;
    for (row = 0; row < 64; row++, head += 12) {
        p = head;
        col = 0;
        do {
            if (*p == 0) {
                col++;
            } else {
                switch (col) {
                case 1:
                    if (*head == head[3]) {
                        col = 2;
                        goto next_slot;
                    }
                    break;
                case 2:
                    if (*head == head[6]) {
                        col = 3;
                        goto next_slot;
                    }
                    break;
                case 3:
                    next = head[9];
                    if (*head == next || next == head[3]) {
                        col = 4;
                        goto next_slot;
                    }
                    break;
                }
                col++;
                drawInvertPicturePalette(*p);
            }
        next_slot:
            p += 3;
        } while (col != 4);
    }
}
#else
INCLUDE_ASM(fldInvertTexPages);
#endif

INCLUDE_ASM(fldTintTexPages);
INCLUDE_ASM(fldGetMapBgm);
INCLUDE_ASM(fldSetBattleField);
INCLUDE_ASM(fldSaveLocation);

s32 fldGetLocationArg()
{
  return cmbPlayerSprPos.fldPlayerDir;
}

INCLUDE_ASM(fldUpdatePlayerTurn);

#ifdef NON_MATCHING
/* 25 of 31 words differ: retest */
s32 fldCheckAnalogTilt(void)
{
    return (u32)sysPadGetAnalogX() < 0x50
        || (u32)sysPadGetAnalogX() >= 0xB1
        || (u32)sysPadGetAnalogY() < 0x50
        || (u32)sysPadGetAnalogY() >= 0xB1;
}
#else
INCLUDE_ASM(fldCheckAnalogTilt);
#endif

s32 fldGetAnalogMin(void)
{
    return 80;
}

s32 fldGetAnalogMax(void)
{
    return 176;
}

s32 fldCheckDrawMapIcon(void)
{
    u8 map = fldLocation.map;

    if (map == 3 || map == 20 || map == 31)
        return 0;
    if (map != 5)
        return 1;
    if (sysGameWork.flags[8] & 0x40000000)
        return 0;
    return 1;
}

void fldCheckTurnInput(void)
{
    s32 reverse = sysGetConfig(7);
    s32 left;
    s32 right;

    left = reverse == 0 ? -1 : 1;
    right = reverse == 0 ? 1 : -1;
    if (fldPlayerTurnReq[0] == 2 || fldPlayerTurnReq[0] == -2) {
        return;
    }
    if (fldPlayerTurnHold[0]) {
        if (!sysPadCheckHeld(256) && !sysPadCheckHeld(512)) {
            fldPlayerTurnHold[0] = 0;
        }
        return;
    }
    if (sysPadCheckHeld(256) && sysPadCheckHeld(512)) {
        if (fldInitPlayerValueB.rot[1] < 2048) {
            fldPlayerTurnReq[0] = -2;
        } else {
            fldPlayerTurnReq[0] = 2;
        }
        fldPlayerTurnCount[0] = 0;
        return;
    }
    if (sysPadCheckHeld(256) && fldPlayerTurnReq[0] != right) {
        fldPlayerTurnReq[0] = right;
        fldPlayerTurnCount[0] = 6 - fldPlayerTurnCount[0];
        return;
    }
    if (sysPadCheckHeld(512)) {
        if ((u32)left == (u32)fldPlayerTurnReq[0]) {
            return;
        }
        fldPlayerTurnReq[0] = left;
        fldPlayerTurnCount[0] = 6 - fldPlayerTurnCount[0];
    }
}

INCLUDE_ASM(fldCheckMapBit);
INCLUDE_ASM(fldUpdateTurnAngle);
INCLUDE_ASM(fldPlayWarpSe);

void fldPlayWarpSeNop(void)
{
}

void fldRotateByPlayerDirPreNop(void)
{
}

s32 fldPlayWarpSeRet0(void)
{
    return 0;
}

MATRIX *fldRotateByPlayerDir(MATRIX *mat)
{
    s32 dir = ((u16)fldInitPlayerValueB.dirRot.vy >> 9) & 7;
    fldDirTable_t table = fldDirTable;

    return fldSetRotMatrixYXZ(&table.rot[dir], mat);
}

INCLUDE_DATA(lit_F30_08c12b64);

#ifdef NON_MATCHING
/* 21 of 69 words differ: retest */
void fldSetCameraFromPlayer(void)
{
    SVECTOR rot;
    VECTOR out;
    MATRIX m;
    VECTOR in;
    s32 cx;
    s32 cy;
    s32 cz;

    rot.vx = -fldInitPlayerValueB.rot[0];
    rot.vy = fldInitPlayerValueB.rot[1];
    rot.vz = fldInitPlayerValueB.rot[2];
    gteLoadRotMatrix(&rot, &m);
    in.vx = fldInitPlayerValueB.view.mat.t[0];
    in.vy = fldInitPlayerValueB.view.mat.t[1];
    in.vz = -fldInitPlayerValueB.view.mat.t[2];
    ApplyMatrixLV(&m, &in, &out);
    cx = fldInitPlayerValueB.camOffset[0];
    cy = fldInitPlayerValueB.camOffset[1];
    cz = -fldInitPlayerValueB.camOffset[2];
    out.vz = -(out.vz + fldInitPlayerValueB.camOffset[2]);
    out.vx += cx;
    out.vy += cy;
    if (out.vz == cz)
        out.vz = cz + 1;
    mapSetViewEye(out.vx, out.vy, out.vz);
    mapSetViewCenter(cx, cy, cz);
    sysGuSetFov(30.0f);
}
#else
INCLUDE_ASM(fldSetCameraFromPlayer);
#endif
INCLUDE_ASM(fldInitCoords);
INCLUDE_ASM(fldSetObjFrame);

void fldDrawObjPrims(fldMapObj_t *obj, void *mat, s32 mode, s32 a4, s32 a5)
{
    fldDrawObjPrimsWork_t *prims;
    SVECTOR *verts;
    SVECTOR *objValue;
    u8 *poly;
    s32 n;
    s32 skip;
    s32 count;

    prims = obj->prims;
    objValue = prims->objValue;
    n = prims->timer;
    poly = prims->polys;
    verts = prims->verts;
    if (n == 0)
        return;
    skip = a4 == 3 && a5 == 0x14;
    count = n;
    while (n != 0) {
        switch (poly[3] & 0xFD) {
        case 0x2C:
            cmbDrawObjPolyFT4((cmbDrawObjPolyFT4Work_t *)poly, verts, objValue, fldPrimPtr, 1, mode, mat, obj);
            n--;
            poly += 32;
            break;
        case 0x24:
            if (fldLocation.mapFloor != 13)
                goto drawFT3;
            if (!skip)
                goto drawFT3;
            if ((u32)n == (u32)count - 1 || (u32)n == (u32)count - 2 || (u32)n == (u32)count - 3)
                goto nextFT3;
        drawFT3:
            cmbDrawObjPolyFT3((cmbDrawObjPolyFT3Work_t *)poly, verts, objValue, fldPrimPtr, 1, mode, mat, obj);
        nextFT3:
            n--;
            poly += 24;
            break;
        case 0x28:
            cmbDrawRotPolyF4((cmbDrawRotPolyF3Work_t *)poly, verts, objValue, fldPrimPtr, 1, mode, mat, obj);
            n--;
            poly += 20;
            break;
        case 0x20:
            cmbDrawRotPolyF3((cmbDrawRotPolyF3Work_t *)poly, verts, objValue, fldPrimPtr, 1, mode, mat, obj);
            n--;
            poly += 16;
            break;
        }
    }
}

void fldDrawObjPrimsNop(void)
{
}

INCLUDE_ASM(fldGetPlayerCoordField50);
INCLUDE_ASM(fldGetPlayerCoordField50_0);
INCLUDE_ASM(fldEndMapView);

void fldSetQuestMapData(void *data)
{
    fldQuestMapData = data;
}

#ifdef NON_MATCHING
/* 2 of 28 words differ: retest */
s32 fldReloadQuestFloor(void)
{
    if (!fldLocation.sndEventSoundOn) {
        return 0;
    }
    fldReloadQuest(fldGetQuestId(), 1);
    mapRequestReload();
    cmbStopFree();
    cmbCharaEventCount = 0;
    cmbStartScript(fldGetQuestPack(), 0);
    return 1;
}
#else
INCLUDE_ASM(fldReloadQuestFloor);
#endif

INCLUDE_ASM(fldSetQuestChunkKind);

s32 fldGetQuestChunkKind(void)
{
    return fldQuestChunkKind[0];
}

void fldSetQuestChunkValue(s32 value)
{
    fldQuestChunkValue = value;
}

s32 fldGetQuestChunkValue(void)
{
    return fldQuestChunkValue;
}

INCLUDE_ASM(fldSetQuestEncState);

void fldClearQuestEncState(void)
{
    fldQuestEncState = 0;
}

s32 fldGetQuestEncState(void)
{
    return fldQuestEncState;
}

INCLUDE_ASM(fldResetQuestState);
INCLUDE_ASM(fldCheckItemTaken);
INCLUDE_ASM(fldSetItemTaken);

INCLUDE_DATA(cmbLoadScriptProcBuf);
INCLUDE_DATA(fldDirTable);

#ifdef NON_MATCHING
/* 81 of 87 words differ: retest */
s32 cmbLoadScriptProc(s32 a1, cmbLoadScriptProcBuf_t *a2)
{
    s32 i;
    u8 *src;
    char *dst;
    u16 id;

    if (!fldLocation.sndEventSoundOn) {
        return 0;
    }
    for (i = 0; i < 42; i++) {
        a2[i] = cmbLoadScriptProcBuf[i];
    }
    src = fldQuestMapData + a1 * 0x38 + 208;
    dst = (char *)a2 + a2[1].y;
    do {
        id = (src[0] << 8) + src[1];
        dst[0] = src[0];
        dst[1] = src[1];
        src += 2;
        dst += 2;
    } while (id != 0xFFFF);
    mapRequestReload();
    return 1;
}
#else
INCLUDE_ASM(cmbLoadScriptProc);
#endif

INCLUDE_ASM(mapGetCurFloorName);
INCLUDE_ASM(evtGetCurPlaceLongName);
INCLUDE_DATA(mapFloorNames);
INCLUDE_DATA(mapFloorName_KarukozakaHigh1FArea1);
INCLUDE_DATA(mapFloorName_KarukozakaHigh1FArea2);
INCLUDE_DATA(mapFloorName_KarukozakaHigh1FArea3);
INCLUDE_DATA(mapFloorName_KarukozakaHigh2FArea1);
INCLUDE_DATA(mapFloorName_KarukozakaHigh2FArea2);
INCLUDE_DATA(mapFloorName_KarukozakaHigh3FArea1);
INCLUDE_DATA(mapFloorName_KarukozakaHigh3FArea2);
INCLUDE_DATA(mapFloorName_KarukozakaHigh4FArea1);
INCLUDE_DATA(mapFloorName_KarukozakaHigh4FArea2);
INCLUDE_DATA(mapFloorName_KarukozakaHighRooftopId672);
INCLUDE_DATA(mapFloorName_KarukozakaHigh1F);
INCLUDE_DATA(mapFloorName_KarukozakaHigh2F);
INCLUDE_DATA(mapFloorName_KarukozakaHigh3F);
INCLUDE_DATA(mapFloorName_KarukozakaHigh4F);
INCLUDE_DATA(mapFloorName_KarukozakaHighRooftopId656);
INCLUDE_DATA(mapFloorName_StHermelinHigh1FArea1);
INCLUDE_DATA(mapFloorName_StHermelinHigh1FArea2);
INCLUDE_DATA(mapFloorName_StHermelinHigh1FArea3);
INCLUDE_DATA(mapFloorName_StHermelinHigh1FArea4);
INCLUDE_DATA(mapFloorName_StHermelinHigh1FArea5);
INCLUDE_DATA(mapFloorName_StHermelinHigh2FArea1);
INCLUDE_DATA(mapFloorName_StHermelinHigh2FArea2);
INCLUDE_DATA(mapFloorName_StHermelinHigh2FArea3);
INCLUDE_DATA(mapFloorName_StHermelinHigh2FArea4);
INCLUDE_DATA(mapFloorName_StHermelinHigh3FId643);
INCLUDE_DATA(mapFloorName_StHermelinHighGymArea1);
INCLUDE_DATA(mapFloorName_StHermelinHighGymArea2);
INCLUDE_DATA(mapFloorName_StHermelinHighGymArea3);
INCLUDE_DATA(mapFloorName_StHermelinHigh1F);
INCLUDE_DATA(mapFloorName_StHermelinHigh2F);
INCLUDE_DATA(mapFloorName_StHermelinHigh3FId625);
INCLUDE_DATA(mapFloorName_StHermelinHighGym);
INCLUDE_DATA(mapFloorName_MtKatatsumuriPeakArea1Id611);
INCLUDE_DATA(mapFloorName_MtKatatsumuriPeakArea2Id610);
INCLUDE_DATA(mapFloorName_MtKatatsumuriPeakArea3Id609);
INCLUDE_DATA(mapFloorName_MtKatatsumuriPeakArea4Id608);
INCLUDE_DATA(mapFloorName_CaracolB6FId594);
INCLUDE_DATA(mapFloorName_CaracolB5FId593);
INCLUDE_DATA(mapFloorName_CaracolB4FId592);
INCLUDE_DATA(mapFloorName_CaracolB3FId578);
INCLUDE_DATA(mapFloorName_CaracolB2FId577);
INCLUDE_DATA(mapFloorName_CaracolB1FId576);
INCLUDE_DATA(mapFloorName_AquariusTemple3F);
INCLUDE_DATA(mapFloorName_TaurusTemple3F);
INCLUDE_DATA(mapFloorName_ScorpioTemple3F);
INCLUDE_DATA(mapFloorName_LeoTemple3F);
INCLUDE_DATA(mapFloorName_SilverRiverId500);
INCLUDE_DATA(mapFloorName_SilverRiverId499);
INCLUDE_DATA(mapFloorName_SilverRiverId498);
INCLUDE_DATA(mapFloorName_SilverRiverId497);
INCLUDE_DATA(mapFloorName_SilverRiverId496);
INCLUDE_DATA(mapFloorName_CaracolB6FId482);
INCLUDE_DATA(mapFloorName_CaracolB5FId481);
INCLUDE_DATA(mapFloorName_CaracolB4FId480);
INCLUDE_DATA(mapFloorName_KasugayamaHighB1FId468);
INCLUDE_DATA(mapFloorName_KasugayamaHigh1FId467);
INCLUDE_DATA(mapFloorName_KasugayamaHigh2FId466);
INCLUDE_DATA(mapFloorName_KasugayamaHigh3FId465);
INCLUDE_DATA(mapFloorName_KasugayamaHigh4FId464);
INCLUDE_DATA(mapFloorName_InsideXibalbaB9FId450);
INCLUDE_DATA(mapFloorName_InsideXibalbaB8FId449);
INCLUDE_DATA(mapFloorName_InsideXibalbaB7FId448);
INCLUDE_DATA(mapFloorName_InsideXibalbaB9FId434);
INCLUDE_DATA(mapFloorName_InsideXibalbaB8FId433);
INCLUDE_DATA(mapFloorName_InsideXibalbaB7FId432);
INCLUDE_DATA(mapFloorName_MtKatatsumuriPeakArea1Id419);
INCLUDE_DATA(mapFloorName_MtKatatsumuriPeakArea2Id418);
INCLUDE_DATA(mapFloorName_MtKatatsumuriPeakArea3Id417);
INCLUDE_DATA(mapFloorName_MtKatatsumuriPeakArea4Id416);
INCLUDE_DATA(mapFloorName_MtKatatsumuriDetourArea1);
INCLUDE_DATA(mapFloorName_MtKatatsumuriDetourArea2);
INCLUDE_DATA(mapFloorName_MtKatatsumuriDetourArea3);
INCLUDE_DATA(mapFloorName_MtKatatsumuriDetourArea4);
INCLUDE_DATA(mapFloorName_MtKatatsumuriDetourArea5);
INCLUDE_DATA(mapFloorName_MtKatatsumuriDetourArea6);
INCLUDE_DATA(mapFloorName_MtKatatsumuriDetourArea7);
INCLUDE_DATA(mapFloorName_MtKatatsumuriDetourArea8);
INCLUDE_DATA(mapFloorName_MtKatatsumuriDetourArea9);
INCLUDE_DATA(mapFloorName_OutdoorConcertHall1FId384);
INCLUDE_DATA(mapFloorName_InsideXibalbaB9FId370);
INCLUDE_DATA(mapFloorName_InsideXibalbaB8FId369);
INCLUDE_DATA(mapFloorName_InsideXibalbaB7FId368);
INCLUDE_DATA(mapFloorName_AbandonedFactoryB1FWaste2);
INCLUDE_DATA(mapFloorName_AbandonedFactoryB1FWaste1);
INCLUDE_DATA(mapFloorName_AbandonedFactoryB1FControlRoom);
INCLUDE_DATA(mapFloorName_AbandonedFactory1FControlRoom);
INCLUDE_DATA(mapFloorName_AbandonedFactory1FStorage);
INCLUDE_DATA(mapFloorName_AbandonedFactory1FFactory2);
INCLUDE_DATA(mapFloorName_AbandonedFactory1FFactory1);
INCLUDE_DATA(mapFloorName_AbandonedFactory1FService);
INCLUDE_DATA(mapFloorName_AbandonedFactory1FHiddenWalkway);
INCLUDE_DATA(mapFloorName_AbandonedFactoryB1FHiddenRoom);
INCLUDE_DATA(mapFloorName_AbandonedFactory1FWalkway);
INCLUDE_DATA(mapFloorName_AbandonedFactory2FWalkway);
INCLUDE_DATA(mapFloorName_AbandonedFactory2FOffice);
INCLUDE_DATA(mapFloorName_AbandonedFactory2FExecutiveRoom);
INCLUDE_DATA(mapFloorName_InsideXibalbaB6F);
INCLUDE_DATA(mapFloorName_InsideXibalbaB5F);
INCLUDE_DATA(mapFloorName_InsideXibalbaB4F);
INCLUDE_DATA(mapFloorName_InsideXibalbaB3F);
INCLUDE_DATA(mapFloorName_InsideXibalbaB2F);
INCLUDE_DATA(mapFloorName_InsideXibalbaB1F);
INCLUDE_DATA(mapFloorName_SilverRiverId325);
INCLUDE_DATA(mapFloorName_SilverRiverId324);
INCLUDE_DATA(mapFloorName_SilverRiverId323);
INCLUDE_DATA(mapFloorName_SilverRiverId322);
INCLUDE_DATA(mapFloorName_SilverRiverId321);
INCLUDE_DATA(mapFloorName_SilverRiverId320);
INCLUDE_DATA(mapFloorName_AquariusTemple1F);
INCLUDE_DATA(mapFloorName_AquariusTemple2F);
INCLUDE_DATA(mapFloorName_TaurusTemple1F);
INCLUDE_DATA(mapFloorName_TaurusTemple2F);
INCLUDE_DATA(mapFloorName_ScorpioTemple1F);
INCLUDE_DATA(mapFloorName_ScorpioTemple2F);
INCLUDE_DATA(mapFloorName_LeoTemple1F);
INCLUDE_DATA(mapFloorName_LeoTemple2F);
INCLUDE_DATA(mapFloorName_CaracolB3FId242);
INCLUDE_DATA(mapFloorName_CaracolB2FId241);
INCLUDE_DATA(mapFloorName_CaracolB1FId240);
INCLUDE_DATA(mapFloorName_MtKatatsumuriPathArea1);
INCLUDE_DATA(mapFloorName_MtKatatsumuriPathArea2);
INCLUDE_DATA(mapFloorName_MtKatatsumuriPathArea3);
INCLUDE_DATA(mapFloorName_MtKatatsumuriPathArea4);
INCLUDE_DATA(mapFloorName_MtKatatsumuriPathArea5);
INCLUDE_DATA(mapFloorName_MtKatatsumuriPathArea6);
INCLUDE_DATA(mapFloorName_MtKatatsumuriPathArea7);
INCLUDE_DATA(mapFloorName_MtKatatsumuriPathArea8);
INCLUDE_DATA(mapFloorName_MtKatatsumuriPathArea9);
INCLUDE_DATA(mapFloorName_MtKatatsumuriPathArea10);
INCLUDE_DATA(mapFloorName_MtKatatsumuriPathArea11);
INCLUDE_DATA(mapFloorName_MtKatatsumuriPathArea12);
INCLUDE_DATA(mapFloorName_MtIwatoB4F);
INCLUDE_DATA(mapFloorName_MtIwatoB3F);
INCLUDE_DATA(mapFloorName_MtIwatoB2F);
INCLUDE_DATA(mapFloorName_MtIwatoB1F);
INCLUDE_DATA(mapFloorName_AerospaceMuseum1F);
INCLUDE_DATA(mapFloorName_AerospaceMuseum2F);
INCLUDE_DATA(mapFloorName_AerospaceMuseum3F);
INCLUDE_DATA(mapFloorName_AerospaceMuseum4F);
INCLUDE_DATA(mapFloorName_AerospaceMuseum5F);
INCLUDE_DATA(mapFloorName_GOLD1F);
INCLUDE_DATA(mapFloorName_GOLD2F);
INCLUDE_DATA(mapFloorName_GOLD3F);
INCLUDE_DATA(mapFloorName_SmileHirasaka1F);
INCLUDE_DATA(mapFloorName_SmileHirasaka2F);
INCLUDE_DATA(mapFloorName_SmileHirasaka3F);
INCLUDE_DATA(mapFloorName_SmileHirasaka4F);
INCLUDE_DATA(mapFloorName_SmileHirasakaB1F);
INCLUDE_DATA(mapFloorName_OutdoorConcertHall1FId128);
INCLUDE_DATA(mapFloorName_AobaParkSouth);
INCLUDE_DATA(mapFloorName_AobaParkNorth);
INCLUDE_DATA(mapFloorName_GigaMacho4F);
INCLUDE_DATA(mapFloorName_GigaMacho5F);
INCLUDE_DATA(mapFloorName_GigaMacho1F);
INCLUDE_DATA(mapFloorName_GigaMacho2F);
INCLUDE_DATA(mapFloorName_GigaMacho3F);
INCLUDE_DATA(mapFloorName_Mu1F);
INCLUDE_DATA(mapFloorName_Mu2F);
INCLUDE_DATA(mapFloorName_Mu3F);
INCLUDE_DATA(mapFloorName_Mu4F);
INCLUDE_DATA(mapFloorName_AirRaidShelter);
INCLUDE_DATA(mapFloorName_KasugayamaHighB1FId36);
INCLUDE_DATA(mapFloorName_KasugayamaHigh1FId35);
INCLUDE_DATA(mapFloorName_KasugayamaHigh2FId34);
INCLUDE_DATA(mapFloorName_KasugayamaHigh3FId33);
INCLUDE_DATA(mapFloorName_KasugayamaHigh4FId32);
INCLUDE_DATA(mapFloorName_Zodiac1F);
INCLUDE_DATA(mapFloorName_Zodiac2F);
INCLUDE_DATA(mapFloorName_Zodiac3F);
INCLUDE_DATA(mapFloorName_SevenSistersHigh1F);
INCLUDE_DATA(mapFloorName_SevenSistersHigh2F);
INCLUDE_DATA(mapFloorName_SevenSistersHigh3F);
INCLUDE_DATA(mapFloorName_SevenSistersHigh4F);
INCLUDE_DATA(mapCurFloorNameTable);
INCLUDE_DATA(mapCurFloorName_KarukozakaHigh1FArea1);
INCLUDE_DATA(mapCurFloorName_KarukozakaHigh1FArea2);
INCLUDE_DATA(mapCurFloorName_KarukozakaHigh1FArea3);
INCLUDE_DATA(mapCurFloorName_KarukozakaHigh2FArea1);
INCLUDE_DATA(mapCurFloorName_KarukozakaHigh2FArea2);
INCLUDE_DATA(mapCurFloorName_KarukozakaHigh3FArea1);
INCLUDE_DATA(mapCurFloorName_KarukozakaHigh3FArea2);
INCLUDE_DATA(mapCurFloorName_KarukozakaHigh4FArea1);
INCLUDE_DATA(mapCurFloorName_KarukozakaHigh4FArea2);
INCLUDE_DATA(mapCurFloorName_KarukozakaHighRooftopId672);
INCLUDE_DATA(mapCurFloorName_KarukozakaHigh1F);
INCLUDE_DATA(mapCurFloorName_KarukozakaHigh2F);
INCLUDE_DATA(mapCurFloorName_KarukozakaHigh3F);
INCLUDE_DATA(mapCurFloorName_KarukozakaHigh4F);
INCLUDE_DATA(mapCurFloorName_KarukozakaHighRooftopId656);
INCLUDE_DATA(mapCurFloorName_StHermelinHigh1FArea1);
INCLUDE_DATA(mapCurFloorName_StHermelinHigh1FArea2);
INCLUDE_DATA(mapCurFloorName_StHermelinHigh1FArea3);
INCLUDE_DATA(mapCurFloorName_StHermelinHigh1FArea4);
INCLUDE_DATA(mapCurFloorName_StHermelinHigh1FArea5);
INCLUDE_DATA(mapCurFloorName_StHermelinHigh2FArea1);
INCLUDE_DATA(mapCurFloorName_StHermelinHigh2FArea2);
INCLUDE_DATA(mapCurFloorName_StHermelinHigh2FArea3);
INCLUDE_DATA(mapCurFloorName_StHermelinHigh2FArea4);
INCLUDE_DATA(mapCurFloorName_StHermelinHigh3FId643);
INCLUDE_DATA(mapCurFloorName_StHermelinHighGymArea1);
INCLUDE_DATA(mapCurFloorName_StHermelinHighGymArea2);
INCLUDE_DATA(mapCurFloorName_StHermelinHighGymArea3);
INCLUDE_DATA(mapCurFloorName_StHermelinHigh1F);
INCLUDE_DATA(mapCurFloorName_StHermelinHigh2F);
INCLUDE_DATA(mapCurFloorName_StHermelinHigh3FId625);
INCLUDE_DATA(mapCurFloorName_StHermelinHighGym);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriPeakArea1Id611);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriPeakArea2Id610);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriPeakArea3Id609);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriPeakArea4Id608);
INCLUDE_DATA(mapCurFloorName_CaracolB6FId594);
INCLUDE_DATA(mapCurFloorName_CaracolB5FId593);
INCLUDE_DATA(mapCurFloorName_CaracolB4FId592);
INCLUDE_DATA(mapCurFloorName_CaracolB3FId578);
INCLUDE_DATA(mapCurFloorName_CaracolB2FId577);
INCLUDE_DATA(mapCurFloorName_CaracolB1FId576);
INCLUDE_DATA(mapCurFloorName_AquariusTemple3F);
INCLUDE_DATA(mapCurFloorName_TaurusTemple3F);
INCLUDE_DATA(mapCurFloorName_ScorpioTemple3F);
INCLUDE_DATA(mapCurFloorName_LeoTemple3F);
INCLUDE_DATA(mapCurFloorName_SilverRiverId500);
INCLUDE_DATA(mapCurFloorName_SilverRiverId499);
INCLUDE_DATA(mapCurFloorName_SilverRiverId498);
INCLUDE_DATA(mapCurFloorName_SilverRiverId497);
INCLUDE_DATA(mapCurFloorName_SilverRiverId496);
INCLUDE_DATA(mapCurFloorName_CaracolB6FId482);
INCLUDE_DATA(mapCurFloorName_CaracolB5FId481);
INCLUDE_DATA(mapCurFloorName_CaracolB4FId480);
INCLUDE_DATA(mapCurFloorName_KasugayamaHighB1FId468);
INCLUDE_DATA(mapCurFloorName_KasugayamaHigh1FId467);
INCLUDE_DATA(mapCurFloorName_KasugayamaHigh2FId466);
INCLUDE_DATA(mapCurFloorName_KasugayamaHigh3FId465);
INCLUDE_DATA(mapCurFloorName_KasugayamaHigh4FId464);
INCLUDE_DATA(mapCurFloorName_XibalbaB9FId450);
INCLUDE_DATA(mapCurFloorName_XibalbaB8FId449);
INCLUDE_DATA(mapCurFloorName_XibalbaB7FId448);
INCLUDE_DATA(mapCurFloorName_XibalbaB9FId434);
INCLUDE_DATA(mapCurFloorName_XibalbaB8FId433);
INCLUDE_DATA(mapCurFloorName_XibalbaB7FId432);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriPeakArea1Id419);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriPeakArea2Id418);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriPeakArea3Id417);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriPeakArea4Id416);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriDetourArea1);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriDetourArea2);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriDetourArea3);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriDetourArea4);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriDetourArea5);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriDetourArea6);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriDetourArea7);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriDetourArea8);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriDetourArea9);
INCLUDE_DATA(mapCurFloorName_OutdoorConcertHallId384);
INCLUDE_DATA(mapCurFloorName_XibalbaB9FId370);
INCLUDE_DATA(mapCurFloorName_XibalbaB8FId369);
INCLUDE_DATA(mapCurFloorName_XibalbaB7FId368);
INCLUDE_DATA(mapCurFloorName_AbandonedFactoryB1FWaste2);
INCLUDE_DATA(mapCurFloorName_AbandonedFactoryB1FWaste1);
INCLUDE_DATA(mapCurFloorName_AbandonedFactoryB1FControlRoom);
INCLUDE_DATA(mapCurFloorName_AbandonedFactory1FControlRoom);
INCLUDE_DATA(mapCurFloorName_AbandonedFactory1FStorage);
INCLUDE_DATA(mapCurFloorName_AbandonedFactory1FFactory2);
INCLUDE_DATA(mapCurFloorName_AbandonedFactory1FFactory1);
INCLUDE_DATA(mapCurFloorName_AbandonedFactory1FService);
INCLUDE_DATA(mapCurFloorName_AbandonedFactory1FHiddenWalkway);
INCLUDE_DATA(mapCurFloorName_AbandonedFactoryB1FHiddenRoom);
INCLUDE_DATA(mapCurFloorName_AbandonedFactory1FWalkway);
INCLUDE_DATA(mapCurFloorName_AbandonedFactory2FWalkway);
INCLUDE_DATA(mapCurFloorName_AbandonedFactory2FOffice);
INCLUDE_DATA(mapCurFloorName_AbandonedFactory2FExecutiveRoom);
INCLUDE_DATA(mapCurFloorName_XibalbaB6F);
INCLUDE_DATA(mapCurFloorName_XibalbaB5F);
INCLUDE_DATA(mapCurFloorName_XibalbaB4F);
INCLUDE_DATA(mapCurFloorName_XibalbaB3F);
INCLUDE_DATA(mapCurFloorName_XibalbaB2F);
INCLUDE_DATA(mapCurFloorName_XibalbaB1F);
INCLUDE_DATA(mapCurFloorName_SilverRiverId325);
INCLUDE_DATA(mapCurFloorName_SilverRiverId324);
INCLUDE_DATA(mapCurFloorName_SilverRiverId323);
INCLUDE_DATA(mapCurFloorName_SilverRiverId322);
INCLUDE_DATA(mapCurFloorName_SilverRiverId321);
INCLUDE_DATA(mapCurFloorName_SilverRiverId320);
INCLUDE_DATA(mapCurFloorName_AquariusTemple1F);
INCLUDE_DATA(mapCurFloorName_AquariusTemple2F);
INCLUDE_DATA(mapCurFloorName_TaurusTemple1F);
INCLUDE_DATA(mapCurFloorName_TaurusTemple2F);
INCLUDE_DATA(mapCurFloorName_ScorpioTemple1F);
INCLUDE_DATA(mapCurFloorName_ScorpioTemple2F);
INCLUDE_DATA(mapCurFloorName_LeoTemple1F);
INCLUDE_DATA(mapCurFloorName_LeoTemple2F);
INCLUDE_DATA(mapCurFloorName_CaracolB3FId242);
INCLUDE_DATA(mapCurFloorName_CaracolB2FId241);
INCLUDE_DATA(mapCurFloorName_CaracolB1FId240);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriPathArea1);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriPathArea2);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriPathArea3);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriPathArea4);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriPathArea5);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriPathArea6);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriPathArea7);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriPathArea8);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriPathArea9);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriPathArea10);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriPathArea11);
INCLUDE_DATA(mapCurFloorName_MtKatatsumuriPathArea12);
INCLUDE_DATA(mapCurFloorName_MtIwatoB4F);
INCLUDE_DATA(mapCurFloorName_MtIwatoB3F);
INCLUDE_DATA(mapCurFloorName_MtIwatoB2F);
INCLUDE_DATA(mapCurFloorName_MtIwatoB1F);
INCLUDE_DATA(mapCurFloorName_AerospaceMuseum1F);
INCLUDE_DATA(mapCurFloorName_AerospaceMuseum2F);
INCLUDE_DATA(mapCurFloorName_AerospaceMuseum3F);
INCLUDE_DATA(mapCurFloorName_AerospaceMuseum4F);
INCLUDE_DATA(mapCurFloorName_AerospaceMuseum5F);
INCLUDE_DATA(mapCurFloorName_GOLD1F);
INCLUDE_DATA(mapCurFloorName_GOLD2F);
INCLUDE_DATA(mapCurFloorName_GOLD3F);
INCLUDE_DATA(mapCurFloorName_SmileHirasaka1F);
INCLUDE_DATA(mapCurFloorName_SmileHirasaka2F);
INCLUDE_DATA(mapCurFloorName_SmileHirasaka3F);
INCLUDE_DATA(mapCurFloorName_SmileHirasaka4F);
INCLUDE_DATA(mapCurFloorName_SmileHirasakaB1F);
INCLUDE_DATA(mapCurFloorName_OutdoorConcertHallId128);
INCLUDE_DATA(mapCurFloorName_AobaParkSouthSide);
INCLUDE_DATA(mapCurFloorName_AobaParkNorthSide);
INCLUDE_DATA(mapCurFloorName_GigaMacho4F);
INCLUDE_DATA(mapCurFloorName_GigaMacho5F);
INCLUDE_DATA(mapCurFloorName_GigaMacho1F);
INCLUDE_DATA(mapCurFloorName_GigaMacho2F);
INCLUDE_DATA(mapCurFloorName_GigaMacho3F);
INCLUDE_DATA(mapCurFloorName_Mu1F);
INCLUDE_DATA(mapCurFloorName_Mu2F);
INCLUDE_DATA(mapCurFloorName_Mu3F);
INCLUDE_DATA(mapCurFloorName_Mu4F);
INCLUDE_DATA(mapCurFloorName_KasugayamaHighBombShelter);
INCLUDE_DATA(mapCurFloorName_KasugayamaHighB1FId36);
INCLUDE_DATA(mapCurFloorName_KasugayamaHigh1FId35);
INCLUDE_DATA(mapCurFloorName_KasugayamaHigh2FId34);
INCLUDE_DATA(mapCurFloorName_KasugayamaHigh3FId33);
INCLUDE_DATA(mapCurFloorName_KasugayamaHigh4FId32);
INCLUDE_DATA(mapCurFloorName_Zodiac1F);
INCLUDE_DATA(mapCurFloorName_Zodiac2F);
INCLUDE_DATA(mapCurFloorName_Zodiac3F);
INCLUDE_DATA(mapCurFloorName_SevenSistersHigh1F);
INCLUDE_DATA(mapCurFloorName_SevenSistersHigh2F);
INCLUDE_DATA(mapCurFloorName_SevenSistersHigh3F);
INCLUDE_DATA(mapCurFloorName_SevenSistersHigh4F);

INCLUDE_ASM(mapGetFloorName);

s16 *evtGetCurPlaceName(void)
{
    if (fldLocation.sndEventSoundOn && !cmbGetExitEvent()) {
        return qstMapNames[mapGetRoomId()];
    }
    if (sysGameWork.eventId < 397) {
        return evtPlaceNames[sysGameWork.eventId];
    }
    return NULL;
}

INCLUDE_ASM(fldGetRoomMapName);

s16 *qstGetMapName(u16 index)
{
    return qstMapNames[index];
}

INCLUDE_ASM(fldGetMapBgmId);
INCLUDE_ASM(sndGetBgmIdCore);
INCLUDE_ASM(fldTimerTick);

void fldTimerStop()
{
  fldLocation.fldTimerRunning = 0;
}

void fldPauseTimer()
{
  fldLocation.fldTimerRunning = 2;
}

void fldStartTimer()
{
  fldLocation.fldTimerRunning = 1;
}

s32 fldGetTimerFrames()
{
  return fldLocation.fldTimerFrames;
}

void fldTimerStartMove(s32 a1)
{
    if (fldLocation.fldTimerRunning) {
        switch (a1) {
        case 1:
            fldTimerMode = a1;
            menuMoveStart(&fldTimerMove, 351, 8, 351, 8, 1, 0, 4);
            break;
        case 2:
            fldTimerMode = 0;
            break;
        case 3:
            if (fldTimerMode != 3) {
                menuMoveStart(&fldTimerMove, 480, 8, 351, 8, 1, 0, 8);
                fldTimerFlag = 1;
            }
            break;
        case 4:
            if (fldTimerMode != 4) {
                menuPanelMoveInit(&fldTimerMove, 351, 8, 480, 8, 1, 0, 4);
                fldTimerFlag = 1;
            }
            break;
        }
        fldTimerMode = a1;
    }
}

void fldTimerUpdateMove(void)
{
    if (fldLocation.fldTimerRunning && fldTimerFlag) {
        if (menuMoveUpdate(5, &fldTimerMove) == 0) {
            fldTimerFlag = 0;
        }
    }
}

void fldTimerDraw(void)
{
    s32 alpha;
    s32 x;
    s32 y;
    s32 frame;
    s32 color;
    u32 sec;
    s16 sx;
    s16 sy;

    if (!fldLocation.fldTimerRunning || !fldTimerMode) {
        return;
    }
    alpha = (s16)(fldTimerMove.alpha >> 16);
    x = (s16)(fldTimerMove.x >> 16);
    y = (s16)(fldTimerMove.y >> 16);
    sx = x;
    sy = y;
    frame = ((204 * alpha / 100) << 24) | 0x1010D8;
    menuDrawRect(27, sx, sy, 129, 17, (204 * alpha / 100) << 24, (204 * alpha / 100) << 24, frame, frame);
    color = ((255 * alpha / 100) << 24) | 0xFFFFFF;
    drawCmdCreateSprite(50, 27, color, 0.0f, 0.0f, 64.0f, 16.0f, x + 3, y + 1);
    sec = (u32)fldLocation.fldTimerFrames % 60;
    menuDrawDigitChars((u8 *)sysSplitDigits((u32)fldLocation.fldTimerFrames / 60) + 2, 27, sx + 70, sy + 3, 3, 0, 1, color);
    if ((u32)sysTaskFrameCount % 60 >= 31) {
        menuDrawDigit(11, 27, sx + 97, sy + 2, color);
    }
    menuDrawDigitChars((u8 *)sysSplitDigits(sec) + 1, 27, sx + 107, sy + 3, 2, 1, 1, color);
    menuDrawLine(27, sx, sy, sx + 129, sy, frame, frame);
    menuDrawLine(27, sx, sy + 17, sx + 129, sy + 17, frame, frame);
}

INCLUDE_ASM(encGetStepRate);
INCLUDE_ASM(fldInitPlayerPos);

#ifdef NON_MATCHING
/* 87 of 102 words differ: correct C incl. 0x316/13/25 special case; target tail-duplicates the bit-set code 3 times, ours merges (87 vs 102 words) */
void fldMapMarkCell(s32 x, s32 y)
{
    s32 cell;
    s32 test;
    u8 *bits;

    cell = fldMapWork->cells[x + y * fldLocation.cellWidth];
    if (fldLocation.mapFloor == 0x316 && x == 13 && y == 25) {
        test = 0;
    } else {
        test = cell;
    }
    if ((test & 0x7FFF) == 0) {
        bits = &fldMapBits[x / 8 + y * fldMapBitsStride];
        *bits |= fldCellBitMask[x % 8];
        return;
    }
    if ((cell & 0x6000) != 0) {
        if ((cell & 0x6000) != 0x2000) {
            bits = &fldMapBits[x / 8 + y * fldMapBitsStride];
            *bits |= fldCellBitMask[x % 8];
            return;
        }
        if ((cell & 0x1C00) != 0x1400 && (cell & 0x1C00) != 0x1800) {
            bits = &fldMapBits[x / 8 + y * fldMapBitsStride];
            *bits |= fldCellBitMask[x % 8];
        }
    }
}
#else
INCLUDE_ASM(fldMapMarkCell);
#endif

void fldMarkPlayerCell(void)
{
    fldSaveFloorState();
    fldCalcMarkedCell();
    if (fldLocation.sndEventSoundOn && fldLocation.x == 0 && fldLocation.y == 0)
        return;
    if (fldLocation.x >= 0 && fldLocation.x < fldLocation.cellWidth && fldLocation.y >= 0
        && fldLocation.y < fldLocation.cellHeight) {
        fldMapMarkCell(fldLocation.x, fldLocation.y);
        fldMapMarkCell(fldGetMarkedCellX(), fldGetMarkedCellY());
    }
}

INCLUDE_DATA(lit_InitDrawMap_08c00ae8);
INCLUDE_DATA(lit_F0p00024414062_08c12b70);
INCLUDE_DATA(lit_F3p1415927_08c12b74);
INCLUDE_DATA(lit_F180_08c12b78);
INCLUDE_DATA(lit_F1p7647059_08c12b7c);
INCLUDE_DATA(lit_F1_08c12b80);
INCLUDE_DATA(lit_F1000000_08c12b84);

#ifdef NON_MATCHING
/* same size; register scheduling, branch layout and literal pool relocations (912 words differ) */
void cmbDrawMap(s32 p0)
{
    ScePspFVector3 scale;
    ScePspFMatrix4 savedView __attribute__((aligned(16)));
    ScePspFMatrix4 savedProjection __attribute__((aligned(16)));
    s32 width, height, left, top;
    s32 row, col, x, y;
    s32 tx, tz;

    savedView = sysGuViewMatrix;
    savedProjection = sysGuProjMatrix;
    width = fldInitPlayerValueB.mapViewW;
    height = fldInitPlayerValueB.mapViewH;
    left = fldLocation.x / 2 - width / 2;
    top = fldLocation.y / 2 - height / 2;
    {
        /* A diagonal view changes the origin and expands the draw window. */
        struct {
            s8 x, y, width, height;
        } margins[4] = {
            {  0, -1, 2, 2 },
            {  0,  0, 2, 2 },
            { -1,  0, 2, 2 },
            { -1, -1, 2, 2 },
        };
        if (fldInitPlayerValueB.rot[1] & 0x3FF) {
            s32 dir = (u8)fldLocation.dir / 2;
            left += margins[dir].x;
            top += margins[dir].y;
            width += margins[dir].width;
            height += margins[dir].height;
        }
    }

    if (fldLocation.map == 12) {
        cmbDrawMapUpdate(&fldFloorCoord);
        sceGumMatrixMode(GU_PROJECTION);
        sceGumPushMatrix();
        sceGumLoadIdentity();
        scale.x = fldFloorCoord.scale.vx * 0.00024414062f;
        scale.y = fldFloorCoord.scale.vy * 0.00024414062f;
        scale.z = fldFloorCoord.scale.vz * 0.00024414062f;
        sceGumPerspective(sysGuGetFovDeg() * 3.1415927f / 180.0f, 1.7647059f, 1.0f, 1000000.0f);
        sceGumScale(&scale);
        sceGumStoreMatrix(&sysGuProjMatrix);
        sceGumPopMatrix();
        sceGumMatrixMode(GU_MODEL);
        sceGumLoadIdentity();
        cmbDrawMapUnread = 0x80000000;
        cmbPrimColor = 0xFF0000FF | ((u8)(D_08E93E08[1] * 255 / 4096) << 8)
                                  | ((u8)(D_08E93E08[2] * 255 / 4096) << 16);
    } else if (fldLocation.map == 40 || fldLocation.map == 42 || fldLocation.map == 43 || fldLocation.map == 44) {
        cmbDrawMapUpdate(&fldFloorCoord);
        sceGumMatrixMode(GU_PROJECTION);
        sceGumPushMatrix();
        sceGumLoadIdentity();
        scale.x = fldFloorCoord.scale.vx * 0.00024414062f;
        scale.y = fldFloorCoord.scale.vy * 0.00024414062f;
        scale.z = fldFloorCoord.scale.vz * 0.00024414062f;
        sceGumPerspective(sysGuGetFovDeg() * 3.1415927f / 180.0f, 1.7647059f, 1.0f, 1000000.0f);
        sceGumScale(&scale);
        sceGumStoreMatrix(&sysGuProjMatrix);
        sceGumPopMatrix();
        sceGumMatrixMode(GU_MODEL);
        sceGumLoadIdentity();
        cmbDrawMapUnread = 0x80000000;
        cmbPrimColor = 0xFF808080;
    } else {
        cmbDrawMapUnread = 0x80000000;
        cmbPrimColor = -1;
    }
    cmbPrimUvInset = 0;
    if (fldLocation.map == 21 || fldLocation.map == 23 || fldLocation.map == 27 || fldLocation.map == 28)
        cmbPrimUvInset = 1;
    cmbUpdateZoom();

    tz = -top * 512;
    for (row = 0, y = top; row < height; row++, y++, tz -= 512) {
        tx = left * 512;
        for (col = 0, x = left; col < width; col++, x++, tx += 512) {
            if (y < 0 || y >= fldLocation.field_6 || x < 0 || x >= fldLocation.field_5) {
                fldDrawObjPrimsWork_t *prims = fldMapMapObjWork.prims;
                fldPrimList_t *list;
                s32 n;
                SVECTOR *verts, *normals;
                u8 *poly;

                fldMapMapObjWork.matrix.t[0] = tx;
                fldMapMapObjWork.matrix.t[1] = 0;
                list = &cmbPrimsWork[fldWarpFadeIndex];
                fldMapMapObjWork.matrix.t[2] = tz;
                n = prims->timer;
                fldMapMapObjWork.mapObjsIndex = -1;
                fldMapMapObjWork.objsIndex = -1;
                verts = prims->verts;
                normals = prims->objValue;
                poly = prims->polys;
                while (n != 0) {
                    switch (((cmbDrawMapWork_t *)poly)->flags2 & 0xFD) {
                    case 0x20:
                        cmbDrawMovePolyF3((cmbDrawRotPolyF3Work_t *)poly, verts, normals, fldPrimPtr, 1, 3, list, &fldMapMapObjWork);
                        n--;
                        poly += sizeof(cmbDrawRotPolyF3Work_t);
                        break;
                    case 0x24:
                        cmbDrawMovePolyFT3((cmbDrawRotPolyFT3Work_t *)poly, verts, normals, fldPrimPtr, 1, 3, list, &fldMapMapObjWork);
                        n--;
                        poly += sizeof(cmbDrawRotPolyFT3Work_t);
                        break;
                    case 0x28:
                        cmbDrawMovePolyF4((cmbDrawRotPolyF4Work_t *)poly, verts, normals, fldPrimPtr, 1, 3, list, &fldMapMapObjWork);
                        n--;
                        poly += sizeof(cmbDrawRotPolyF4Work_t);
                        break;
                    case 0x2C:
                        cmbDrawMovePolyFT4((cmbDrawMovePolyFT4Work_t *)poly, verts, normals, fldPrimPtr, 1, 3, list, &fldMapMapObjWork);
                        n--;
                        poly += sizeof(cmbDrawMovePolyFT4Work_t);
                        break;
                    }
                }
            } else {
                fldMapObj_t *cell = &fldMapWork->cellObjs[x + fldLocation.field_5 * y];
                fldMapObj_t *obj;
                s16 index;

                if (cell->frames != (void *)-1) {
                    fldDrawObjPrims(cell, &cmbPrimsWork[fldWarpFadeIndex], 3, x, y);
                } else {
                    fldDrawObjPrimsWork_t *prims = cell->prims;
                    s32 n = prims->timer;
                    fldPrimList_t *list = &cmbPrimsWork[fldWarpFadeIndex];
                    SVECTOR *verts = prims->verts;
                    SVECTOR *normals = prims->objValue;
                    u8 *poly = prims->polys;

                    while (n != 0) {
                        switch (((cmbDrawMapWork_t *)poly)->flags2 & 0xFD) {
                        case 0x20:
                            cmbDrawRotPolyF3((cmbDrawRotPolyF3Work_t *)poly, verts, normals, fldPrimPtr, 1, 3, list, cell);
                            n--;
                            poly += sizeof(cmbDrawRotPolyF3Work_t);
                            break;
                        case 0x24:
                            cmbDrawRotPolyFT3((cmbDrawRotPolyFT3Work_t *)poly, verts, normals, fldPrimPtr, 1, 3, list, cell);
                            n--;
                            poly += sizeof(cmbDrawRotPolyFT3Work_t);
                            break;
                        case 0x28:
                            cmbDrawRotPolyF4((cmbDrawRotPolyF4Work_t *)poly, verts, normals, fldPrimPtr, 1, 3, list, cell);
                            n--;
                            poly += sizeof(cmbDrawRotPolyF4Work_t);
                            break;
                        case 0x2C:
                            cmbDrawRotPolyFT4((cmbDrawRotPolyFT4Work_t *)poly, verts, normals, fldPrimPtr, 1, 3, list, cell);
                            n--;
                            poly += sizeof(cmbDrawRotPolyFT4Work_t);
                            break;
                        }
                    }
                }

                for (index = cell->objsIndex; index != -1; index = obj->objsIndex) {
                    obj = &fldMapWork->objs[index];
                    if (obj->flags == 0) {
                        fldDrawObjPrims(obj, &cmbPrimsWork[fldWarpFadeIndex], 3, x, y);
                    } else {
                        fldDrawObjPrimsWork_t *prims;
                        s32 n;
                        fldPrimList_t *list;
                        SVECTOR *verts;
                        SVECTOR *normals;
                        u8 *poly;

                        if (obj->flags >= 0 && (obj->flags & 0x7FFFFFFF) == 1) {
                            fldObjCalcMatrixWork_t *coord = obj->ownCoord;
                            s32 done;
                            s32 step = 44;
                            s16 rx, ry, rz;

                            if (fldLocation.map == 30 || fldLocation.map == 37) {
                                if (cell->index == cmbMapBuf[0])
                                    step = 5;
                            }
                            rx = obj->localRot;
                            ry = obj->localRotY;
                            rz = obj->localRotZ;
                            if ((rx | ry | rz) != 0) {
                                s32 dx = 0, dy = 0, dz = 0;
                                done = 0;
                                /* The half-turn marker selects a continuous spin. */
                                if (rx == 0x800 || ry == 0x800 || rz == 0x800) {
                                    if (rx == 0x800)
                                        dx = 88;
                                    if (ry == 0x800)
                                        dy = 88;
                                    if (rz == 0x800)
                                        dz = 88;
                                } else {
                                    if (rx == 0) {
                                        done |= 1;
                                    } else {
                                        dx = step * (rx < 0 ? -1 : 1);
                                        if (dx < 0 ? coord->rot.vx < rx : coord->rot.vx > rx) {
                                            done |= 1;
                                            coord->rot.vx = rx;
                                        }
                                    }
                                    if (ry == 0) {
                                        done |= 2;
                                    } else {
                                        dy = step * (ry < 0 ? -1 : 1);
                                        if (dy < 0 ? coord->rot.vy < ry : coord->rot.vy > ry) {
                                            done |= 2;
                                            coord->rot.vy = ry;
                                        }
                                    }
                                    if (rz == 0) {
                                        done |= 4;
                                    } else {
                                        dz = step * (rz < 0 ? -1 : 1);
                                        if (dz < 0 ? coord->rot.vz < rz : coord->rot.vz > rz) {
                                            done |= 4;
                                            coord->rot.vz = rz;
                                        }
                                    }
                                }
                                coord->rot.vx += dx;
                                coord->rot.vy += dy;
                                coord->rot.vz += dz;
                            } else {
                                s32 px = obj->localPos;
                                s32 py = obj->localPosY;
                                s32 pz = obj->localPosZ;
                                s32 dx, dy, dz;
                                done = 0;
                                if (px == 0) {
                                    dx = 0;
                                    done |= 1;
                                } else {
                                    dx = px < 0 ? -15 : 15;
                                }
                                if (py == 0) {
                                    dy = 0;
                                    done |= 2;
                                } else {
                                    dy = py < 0 ? -15 : 15;
                                }
                                if (pz == 0) {
                                    dz = 0;
                                    done |= 4;
                                } else {
                                    dz = pz < 0 ? -15 : 15;
                                }
                                coord->trans.vx += dx;
                                coord->trans.vy += dy;
                                coord->trans.vz += dz;
                                px = obj->localPos;
                                if (px != 0 && (dx < 0 ? coord->trans.vx <= px : coord->trans.vx >= px)) {
                                    coord->trans.vx = px;
                                    done |= 1;
                                }
                                py = obj->localPosY;
                                if (py != 0 && (dy < 0 ? coord->trans.vy <= py : coord->trans.vy >= py)) {
                                    coord->trans.vy = py;
                                    done |= 2;
                                }
                                pz = obj->localPosZ;
                                if (pz != 0 && (dz < 0 ? coord->trans.vz <= pz : coord->trans.vz >= pz)) {
                                    coord->trans.vz = pz;
                                    done |= 4;
                                }
                                cmbDrawMapSet(coord);
                            }
                            if (done == 7) {
                                obj->flags |= 0x80000000;
                                cmbSelectDrawPromptProc(&coord->rot, &coord->scale, &obj->ownCoord->coord2);
                            } else {
                                cmbSelectDrawPromptProc(&coord->rot, &coord->scale, &obj->ownCoord->coord2);
                            }
                        }

                        prims = obj->prims;
                        n = prims->timer;
                        list = &cmbPrimsWork[fldWarpFadeIndex];
                        verts = prims->verts;
                        normals = prims->objValue;
                        poly = prims->polys;
                        while (n != 0) {
                            switch (((cmbDrawMapWork_t *)poly)->flags2 & 0xFD) {
                            case 0x20:
                                cmbDrawPolyF3((cmbDrawRotPolyF3Work_t *)poly, verts, normals, fldPrimPtr, 1, 3, list, obj);
                                n--;
                                poly += sizeof(cmbDrawRotPolyF3Work_t);
                                break;
                            case 0x24:
                                cmbDrawMatPolyFT3((cmbDrawRotPolyFT3Work_t *)poly, verts, normals, fldPrimPtr, 1, 3, list, obj);
                                n--;
                                poly += sizeof(cmbDrawRotPolyFT3Work_t);
                                break;
                            case 0x28:
                                cmbDrawPolyF4((cmbDrawRotPolyF4Work_t *)poly, verts, normals, fldPrimPtr, 1, 3, list, obj);
                                n--;
                                poly += sizeof(cmbDrawRotPolyF4Work_t);
                                break;
                            case 0x2C:
                                cmbDrawMatPolyFT4((cmbDrawMatPolyFT4WorkB_t *)poly, verts, normals, fldPrimPtr, 1, 3, list, obj);
                                n--;
                                poly += sizeof(cmbDrawMatPolyFT4WorkB_t);
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    if (p0 == 0) {
        s32 rows = fldInitPlayerValueB.mapViewH * 2;
        s32 cols = fldInitPlayerValueB.mapViewW * 2;
        s32 firstX = fldLocation.x - fldInitPlayerValueB.mapViewW;
        s32 firstY = fldLocation.y - fldInitPlayerValueB.mapViewH;
        u8 charY = firstY;

        for (row = 0, y = firstY; row < rows; row++, y++, charY++) {
            for (col = 0, x = firstX; col < cols; col++, x++) {
                if (y >= 0 && y < fldLocation.cellHeight && x >= 0 && x < fldLocation.cellWidth) {
                    u16 tile = fldMapWork->cells[x + y * fldLocation.cellWidth];
                    if ((tile & 0x6000) == 0x2000) {
                        if ((tile & 0x1C00) == 0xC00)
                            cmbUpdateMapChara(tile & 0xFF, x, charY);
                    }
                }
            }
        }
        cmbFreeMapCharas();
    }
    sysGuViewMatrix = savedView;
    sysGuProjMatrix = savedProjection;
    if (fldMapWorkPtr != NULL)
        fldGroupDrawPictures(0);
}
#else
INCLUDE_ASM(cmbDrawMap);
#endif

void fldSwapPrimBuf(void)
{
    fldSwapPrimBufProc(&fldInitPlayerValueB.view);
    fldWarpFadeIndex = fldSetPrimPtrRet0B();
    fldSetPrimPtr((void *)((u8 *)fldMapWork + fldWarpFadeIndex * sizeof(fldMapWork->primBufs[0])
                          + __builtin_offsetof(fldMapWork_t, primBufs)));
    fldSetPrimPtrNopV(0, 0, &fldWarpFadePrims0[fldWarpFadeIndex]);
    fldSetPrimPtrNopV(200, 7, &cmbPrimsWork[fldWarpFadeIndex]);
    fldSetPrimPtrNopV(0, 5, &fldWarpFadeParams[fldWarpFadeIndex]);
    fldSetPrimPtrNopV(0, 3, &fldMapNameBuf[fldWarpFadeIndex]);
    fldSetPrimPtrNopV(0, 1, &fldWarpFadeRecs[fldWarpFadeIndex]);
    fldSetPrimPtrNopV(0, 1, &fldWarpMesBuf[fldWarpFadeIndex]);
    fldSetPrimPtrNopV(0, 1, &fldWarpFadePrims1[fldWarpFadeIndex]);
}

void fldMapViewDraw(void)
{
    fldSwapPrimBuf();
    cmbDrawMap(1);
}

void fldDraw(void)
{
    ScePspFMatrix4 saved;
    GuVertexCV16 v[4];

    if (menuGetBgOn())
        return;
    if (menuGetWinMode() == 2)
        return;
    saved = sysGuProjMatrix;
    if (fldLocation.map == 12 || fldLocation.map == 40 || fldLocation.map == 42 || fldLocation.map == 43
        || fldLocation.map == 44)
        cmbSetProjection();
    fldSwapPrimBuf();
    cmbDrawMap(0);
    cmbDrawPlayerMark();
    cmbDrawCharas();
    sysGuProjMatrix = saved;
    cmbDrawSprites(0);
    if (fldLocation.sndEventSoundOn) {
        s32 map = fldLocation.map;
        s32 x = fldLocation.x;
        s32 y = fldLocation.y;

        if (map != 39 && map != 41 && map != 0)
            goto drawWarp;
        if (y | x)
            goto drawWarp;
        v[0].color = 0xFF000000;
        v[1].color = 0xFF000000;
        v[2].color = 0xFF000000;
        v[0].x = 0;
        v[0].y = 0;
        v[1].x = 480;
        v[1].y = 0;
        v[2].x = 0;
        v[2].y = 272;
        v[3].color = 0xFF000000;
        v[3].x = 480;
        v[3].y = 272;
        v[3].z = 0;
        v[2].z = 0;
        v[1].z = 0;
        v[0].z = 0;
        drawCmdCreatePolyG4(0x98, v);
    }
drawWarp:
    if (fldLoadMapValueF[0])
        fldDngEfctDraw(&fldWarpFadeParams[fldWarpFadeIndex]);
    if (cmbRunMemberScriptFlagB[0])
        return;
    if (!fldLoadMapValueE || !cmbPlayerBusy[0])
        fldTexAnimStep();
    if (!cmbRunMemberScriptFlagB[0] && (!fldLoadMapValueE || !cmbPlayerBusy[0]))
        fldTexAnimApply();
}

INCLUDE_ASM(fldDebugPosSelectCalc);
INCLUDE_ASM(fldLoadMapTextureCalc);
INCLUDE_ASM(fldLoadMapTextureCalcB);
INCLUDE_ASM(fldLoadMapTexture);
INCLUDE_ASM(fldPlayMapBgm);
INCLUDE_ASM(fldUpdateSceneInit);

INCLUDE_DATA(fldWarpCount);
INCLUDE_DATA(fldUpdateSceneValueB);

void fldUpdateScene(void)
{
    s32 index;
    u32 flags;
    s8 count;

    if (menuGetBgOn())
        return;
    if (menuGetWinMode() == 2)
        return;
    cmbUpdateMes(0);
    cmbUpdateScript(fldWarpFadeIndex);
    if (fldSetupFloorFlagB)
        return;
    cmbUpdateSprites(fldWarpFadeIndex);
    if (!fldLoadMapValueE) {
        flags = cmbPlayerSprPos.cmbPlayerSprFlags;
        if (flags & 0x100) {
            count = fldWarpCount[0];
            if (count >= 8) {
                fldPlayWarpSound();
                fldWarpCount[0] = 0;
            } else if (count == 0 && (flags & 0x200)) {
                fldPlayWarpSound();
            }
            fldWarpCount[0]++;
        } else {
            fldWarpCount[0] = 0;
        }
    }
    index = fldWarpFadeIndex;
    cmbSetRoomName(&fldMapNameBuf[index], index);
}

INCLUDE_DATA(lit_InitFuncIs089837e4_08c12b88);
INCLUDE_DATA(lit_InitFuncIs089837e4_08c12b8c);

#ifdef NON_MATCHING
/* 210 of 220 words differ: 210 of 220 words: loop shape differs (retail rotated loops, reads &fldLocation and &fldBitMaskTable from .rodata words lit_InitFuncIs089837e4_08c12b88/8c, so lui/addiu never appears); sceneCount array is at 0x4000 (draft uses +44 on the 0x3FA8 member): header gap */
void fldUpdateSceneUpdate(void)
{
    s32 by;
    s32 bx;
    s32 dy;
    s32 dx;
    s32 x;
    s32 y;
    u16 cell;
    s32 row;
    s32 col;

    for (by = 0; by < fldLocation.field_6; by++) {
        for (bx = 0; bx < fldLocation.field_5; bx++) {
            for (dy = 0; dy < 2; dy++) {
                y = by * 2 + dy;
                for (dx = 0; dx < 2; dx++) {
                    x = bx * 2 + dx;
                    cell = fldMapWork->cells[x + fldLocation.cellWidth * y];
                    if (cell & 0x6000) {
                        continue;
                    }
                    if ((cell & 0x1000) && (fldMapBits[(x / 8) + (s8)y * fldMapBitsStride] & fldBitMaskTable[x % 8])) {
                        fldMapWork->sceneCount[by * fldLocation.field_5 + bx + 44]++;
                        goto next_block;
                    }
                }
            }
next_block:;
        }
    }
    for (row = 0; row < fldLocation.cellHeight; row++) {
        for (col = 0; col < fldLocation.cellWidth; col++) {
            cell = fldMapWork->cells[col + row * fldLocation.cellWidth];
            if (!(cell & 0x6000)) {
                if ((cell & 0xFFF) == 5 && (fldLocation.map == 42 || fldLocation.map == 44)) {
                    fldMapWork->sceneCount[(row / 2) * fldLocation.field_5 + col / 2 + 44] = 16435;
                }
            } else if ((cell & 0x6000) == 0x2000) {
                if ((cell & 0x1C00) == 0x1000 && (sysGameWork.chestOpened[(cell >> 3) & 0x7F] & cmbFlagBitMask[cell & 7])) {
                    fldMapWork->sceneCount[(row / 2) * fldLocation.field_5 + col / 2 + 44]++;
                }
            }
        }
    }
}
#else
INCLUDE_ASM(fldUpdateSceneUpdate);
#endif

INCLUDE_ASM(fldUpdatePlayerPos);
INCLUDE_ASM(fldUpdatePlayerTile);
INCLUDE_ASM(fldInitPlayer);

INCLUDE_DATA(fldMapFloorKind);
INCLUDE_DATA(fldMapSeTable);

#ifdef NON_MATCHING
/* branch layout, scheduling and register allocation (1073 words differ) */
void fldSetupFloor(u32 mode)
{
    s32 room;
    fldMapEvents_t *events;
    u8 part;
    s32 i;
    s32 j;
    s32 order;
    s32 prevPart;
    u8 map;
    u8 kind;
    VECTOR pos;
    SVECTOR rot;
    const s32 *turn;

    cmbPlayerSprPos.cmbPlayerSprFlags = 0;
    cmbExitPending = 0;
    sysModeFieldFlag[0] = 0;
    cmbExitPendingFlag[0] = 0;
    fldSetupFloorFlagB = 0;
    cmbPlayerBusy[0] = 0;
    cmbBattleReq[0] = 0;
    sysGameWork.setupFloorState = 0;
    if (mode == 0) {
        sysGameWork.poisonSteps = 0;
        sysGameWork.spRegenSteps = 0;
        sysGameWork.tickSteps = 0;
        sysGameWork.slideDirTableCount = 0;
        sysGameWork.hitTileY = 0;
        sysGameWork.hitTileX = 0;
        sysGameWork.setupFloorValue = 0;
        sysGameWork.setupFloorValueB = 0;
        goto resetEncounter;
    }
    if (mode == 3) {
resetEncounter:
        fldLocation.sysBattleArea = 0;
        fldLocation.encCount = 0;
        fldLocation.encAreaSetIndex = -1;
    }
    room = mapGetRoomId();
    fldCurMapHdr.floors = fldMapHdr->floors;
    mapTileAttrBase[0] = (u8 *)fldMapHdr;
    fldCurMapHdr.hdr = fldMapHdr;
    {
        s8 x = fldLocation.x;
        if (cmbGetMapFileFlag() != 0 && x == -1) {
            u16 target = room;
            s16 linked = mapGetRoomLink(target, mapExitNo);
            s32 floor = fldCurMapHdr.hdr->layerCount - 1;
            u32 layer;
            if (linked >= 0) {
                room = linked;
                target = linked;
            }
            for (layer = 0; layer < (u32)fldCurMapHdr.hdr->layerCount; layer++, floor--) {
                s32 height;
                s32 width;
                s32 y;
                s32 row;
                events = &fldCurMapHdr.floors[layer];
                height = events->h * 2;
                fldMapEvents = events;
                width = events->w * 2;
                for (y = 0, row = 0; y < height; y++, row += 96) {
                    s32 x;
                    for (x = 0; x < width; x++) {
                        s32 cell = fldFloorData->cell[fldCurMapHdr.hdr->layerCount - floor - 1][x + row] & 0x1F;
                        if (cell != 0 && target == (u16)(cell + mapGetBgGridSizeGet(fldLocation.map, floor) - 1)) {
                            fldLocation.floor = floor;
                            goto foundFloor;
                        }
                    }
                }
            }
        }
    }
foundFloor:
    part = fldCurMapHdr.hdr->floorEntry[fldLocation.floor];
    events = &fldCurMapHdr.floors[part];
    while (fldSetupFloorFlagSet(events->flagId)) {
        part = events->nextFloor;
        events = &fldCurMapHdr.floors[part];
    }
    fldLocation.field_2 = part;
    events = &fldCurMapHdr.floors[(u8)fldLocation.field_2];
    fldMapEvents = events;
    if (FLD_MAP_LINK_IS_OFFSET(events->cmbExit)) {
        events->cmbExit = FLD_MAP_LINK_FROM_PTR(mapTileAttrBase[0] + events->cmbExit);
        events = fldMapEvents;
    }
    if (FLD_MAP_LINK_IS_OFFSET(events->valueD)) {
        events->valueD = FLD_MAP_LINK_FROM_PTR(mapTileAttrBase[0] + events->valueD);
    }
    if (FLD_MAP_LINK_IS_OFFSET(events->hdr)) {
        events->hdr = FLD_MAP_LINK_FROM_PTR(mapTileAttrBase[0] + events->hdr);
    }
    if (FLD_MAP_LINK_IS_OFFSET(events->rooms)) {
        events->rooms = FLD_MAP_LINK_FROM_PTR(mapTileAttrBase[0] + events->rooms);
    }
    {
        s8 x = fldLocation.x;
        if (cmbGetMapFileFlag() != 0 && x == -1) {
            const u16 *blocks = (const u16 *)((const u8 *)fldMapHdr + fldMapEvents->indexB);
            const u16 *tiles = (const u16 *)((const u8 *)fldMapHdr + fldMapEvents->index);
            s32 height = fldMapEvents->h * 2;
            s32 width = fldMapEvents->w * 2;
            u16 target = room;
            s32 floor = fldLocation.floor;
            u16 exitTile = mapExitNo + 0x38;
            s32 x;
            s32 y;
            s32 row;
            for (y = 0, row = 0; y < height; y++, row += 96) {
                const u16 *tile = tiles + y * width;
                for (x = 0; x < width; x++, tile++) {
                    s32 cell = fldFloorData->cell[fldCurMapHdr.hdr->layerCount - floor - 1][x + row] & 0x1F;
                    if (cell != 0 && target == (u16)(cell + mapGetBgGridSizeGet(fldLocation.map, floor) - 1) && (u8)*tile == exitTile) {
                        goto placePlayer;
                    }
                }
            }
            for (y = 0, row = 0; y < height; y++, row += 96) {
                const u16 *tile = tiles + y * width;
                for (x = 0; x < width; x++, tile++) {
                    s32 cell = fldFloorData->cell[fldCurMapHdr.hdr->layerCount - floor - 1][x + row] & 0x1F;
                    if (cell != 0 && target == (u16)(cell + mapGetBgGridSizeGet(fldLocation.map, floor) - 1) && (u8)*tile == 0x38) {
                        goto placePlayer;
                    }
                }
            }
            goto placedPlayer;
placePlayer:
            {
                u32 side = blocks[(y / 2) * (width / 2) + x / 2] >> 8;
                fldLocation.x = x;
                fldLocation.y = y;
                switch (side) {
                case 0:
                    fldLocation.dir = 4;
                    fldLocation.x = x;
                    fldLocation.y = y + 1;
                    break;
                case 0xC0:
                    fldLocation.dir = 2;
                    fldLocation.x = x + 1;
                    fldLocation.y = y;
                    break;
                case 0x40:
                    fldLocation.dir = 6;
                    fldLocation.x = x - 1;
                    fldLocation.y = y;
                    break;
                case 0x80:
                    fldLocation.x = x;
                    fldLocation.y = y - 1;
                    fldLocation.dir = 0;
                    break;
                }
                fldLocation.field_48 = fldLocation.dir;
                cmbPlayerSprPos.fldPlayerDir = fldLocation.dir;
            }
        }
    }
placedPlayer:
    {
        u16 w = fldMapEvents->w;
        u16 h = fldMapEvents->h;
        u8 width = (u8)w * 2;
        u8 height = (u8)h * 2;
        s32 x = fldLocation.x;
        s32 y = fldLocation.y;
        fldLocation.field_5 = w;
        x = x > 0 ? x : 0;
        y = y > 0 ? y : 0;
        fldMapBitsStride = ((width & 7) != 0) + (width >> 3);
        fldLocation.x = x < width ? x : 0;
        fldLocation.y = y < height ? y : 0;
        fldLocation.field_6 = h;
        fldLocation.cellWidth = width;
        fldLocation.cellHeight = height;
        bcopy((const u8 *)fldMapHdr + fldMapEvents->indexB, fldMapWork->setupFloorBuf, (u8)w * (u8)h * 2);
        bcopy((const u8 *)fldMapHdr + fldMapEvents->index, fldMapWork->cells, fldLocation.cellWidth * fldLocation.cellHeight * 2);
    }
    for (i = 1; i < 16; i++) {
        fldSetupFloorValueC[i] = 0xFF;
        fldSetupFloorBufJ[i] = 0xFF;
    }
    order = 0;
    for (i = 0; i < 16; i++, order++) {
        part = fldCurMapHdr.hdr->floorEntry[i];
        if (part != 0xFF) {
            fldSetupFloorBufJ[part] = i;
            events = &fldCurMapHdr.floors[part];
            fldSetupFloorValueC[part] = order;
            if (events->flagId != 0xFFFF) {
                do {
                    s32 alternate = events->nextFloorFlags & 0x7FFF;
                    events = &fldCurMapHdr.floors[alternate];
                    fldSetupFloorBufJ[alternate] = i;
                    if ((s16)events->nextFloorFlags >= 0) {
                        order++;
                    }
                    fldSetupFloorValueC[alternate] = order;
                } while (events->flagId != 0xFFFF && fldSetupFloorFlagSet(events->flagId));
            }
        }
    }
    map = fldLocation.map;
    fldLocation.field_a = i;
    if (map == 5 && (sysGameWork.flags[8] & 0x40000000)) {
        goto privateMapBuf;
    }
    kind = fldMapFloorKind[map];
    if (kind == 0xFF) {
privateMapBuf:
        fldLocation.fldCurMapBuf = fldLocation.fldMapBufStorage;
        fldSetupFloorValueD[0] = 0;
        if (sysGameWork.word != fldLocation.map) {
            sysGameWork.word = fldLocation.map;
            memset(fldLocation.fldMapBufStorage, 0, sizeof(fldLocation.fldMapBufStorage));
        }
    } else if (kind >= 0x80) {
        fldLocation.fldCurMapBuf = sysGameWork.autoMap;
        fldSetupFloorValueD[0] = fldSetupFloorBufG[kind & 0x7F];
    } else if (fldLocation.sndEventSoundOn != 0) {
        if (fldLocation.field_2488 != map) {
            if ((u8)(map - 0x27) < 6) {
                fldLocation.fldCurMapBuf = (u8 *)fldTempMapBuf;
                memset(fldTempMapBuf, 0, sizeof(fldTempMapBuf));
            }
            fldLocation.field_2488 = fldLocation.map;
        } else if ((u8)(map - 0x27) < 6) {
            fldLocation.fldCurMapBuf = (u8 *)fldTempMapBuf;
        }
        fldSetupFloorValueD[0] = 0;
    } else {
        s32 offset = fldSetupFloorBufF[kind];
        u8 owner = sysGameWork.autoMapOwners[kind];
        fldLocation.fldCurMapBuf = sysGameWork.autoMap;
        fldSetupFloorValueD[0] = offset;
        if (map != owner) {
            if (owner == 2 || owner == 29) {
                if (map == 2 || map == 29) {
                    goto selectedMapBuf;
                }
            } else if (owner == 15 || owner == 36) {
                if (map == 15 || map == 36) {
                    goto selectedMapBuf;
                }
            } else if (owner == 30 || owner == 37) {
                if (map == 30 || map == 37) {
                    goto selectedMapBuf;
                }
            } else if (owner == 8 || owner == 24) {
                if (map == 8 || map == 24) {
                    goto selectedMapBuf;
                }
            }
            sysGameWork.autoMapOwners[kind] = map;
            memset(fldLocation.fldCurMapBuf + offset, 0, fldSetupFloorBufE[kind]);
        }
    }
selectedMapBuf:
    map = fldLocation.map;
    if (map == 11) {
        goto scanAttr;
    }
    if (map == 19) {
        goto scanAttr;
    }
    if (map == 35) {
        goto scanAttr;
    }
    if (map == 5) {
        goto scanAttr;
    }
    if (map == 6) {
        goto scanAttr;
    }
    if (map != 7) {
        goto sizeFloorParts;
    }
scanAttr:
    {
        s32 width = fldLocation.cellWidth;
        s32 height = fldLocation.cellHeight;
        u16 *attrs = (u16 *)((u8 *)fldMapHdr + fldMapEvents->cellInfo);
        s32 roomAttr;
        for (i = 0; i < height; i++) {
            for (j = 0; j < width; j++) {
                roomAttr = (attrs[i * width + j] >> 6) & 0x7F;
                if (roomAttr != 0) {
                    goto fillAttr;
                }
            }
        }
        goto sizeFloorParts;
fillAttr:
        for (i = 0; i < fldLocation.cellHeight; i++) {
            for (j = 0; j < fldLocation.cellWidth; j++) {
                u16 *attr = &attrs[i * fldLocation.cellWidth + j];
                if (((*attr >> 6) & 0x7F) == 0) {
                    *attr |= roomAttr << 6;
                }
            }
        }
    }
sizeFloorParts:
    for (i = 0; i < 16; i++) {
        if (fldSetupFloorValueC[i] != 0xFF) {
            events = &fldCurMapHdr.floors[i];
            fldFloorPartSize[i] = (((events->w * 2) + 7) >> 3) * events->h * 2;
        }
    }
    for (prevPart = 0; prevPart < 16; prevPart++) {
        if (fldSetupFloorValueC[prevPart] == 0) {
            break;
        }
    }
    fldFloorPartOffset[prevPart] = 0;
    for (order = 1; order < 16; order++) {
        if (fldSetupFloorValueC[order] != 0xFF) {
            for (i = 0; i < 16; i++) {
                if (fldSetupFloorValueC[i] == order) {
                    break;
                }
            }
            fldFloorPartOffset[i] = fldFloorPartOffset[prevPart] + fldFloorPartSize[prevPart];
            prevPart = i;
        }
    }
    part = fldCurMapHdr.hdr->floorEntry[fldLocation.floor];
    events = &fldCurMapHdr.floors[part];
    while (fldSetupFloorFlagSet(events->flagId)) {
        part = events->nextFloor;
        events = &fldCurMapHdr.floors[part];
    }
    fldMapBits = fldLocation.fldCurMapBuf + fldSetupFloorValueD[0] + fldFloorPartOffset[part];
    fldLocation.visit.offset = fldSetupFloorValueD[0];
    fldLocation.visit.flags = fldSetupFloorValueC;
    fldLocation.visit.partSize = fldFloorPartSize;
    fldLocation.visit.partOffset = fldFloorPartOffset;
    if (mode < 2) {
        s32 x = fldLocation.x;
        s32 y = fldLocation.y;
        fldInitPlayer(x * 256 - (x < 1 ? 0x7F : 0x80), 0, (y >= 0 ? 0x7F : 0x80) - y * 256);
    } else if (mode - 2 < 3) {
        fldInitPlayer(fldLocation.field_c, 0, fldLocation.field_14);
    }
    fldWarpFadePrims0[1].buf = fldSetupFloorBufW;
    cmbPrimsWork[1].buf = fldMapWork->primBuf;
    fldWarpFadeParams[1].buf = fldSetupFloorBufU;
    fldMapNameBuf[0].value = 6;
    fldMapNameBuf[1].buf = fldSetupFloorBufS;
    fldWarpFadePrims0[0].value = 4;
    fldWarpMesBuf[1].buf = fldSetupFloorBufQ;
    fldWarpFadePrims1[1].buf = fldSetupFloorBufO;
    fldWarpFadeRecs[1].buf = fldSetupFloorBufM;
    fldWarpFadePrims0[0].buf = fldSetupFloorBufV;
    fldWarpFadeParams[0].buf = fldSetupFloorBufT;
    fldMapNameBuf[0].buf = fldSetupFloorBufR;
    fldWarpMesBuf[0].buf = fldSetupFloorBufP;
    fldWarpFadePrims1[0].buf = fldSetupFloorBufN;
    fldWarpMesBuf[0].value = 2;
    fldWarpFadeParams[0].value = 2;
    fldWarpFadePrims1[0].value = 1;
    fldWarpFadeRecs[0].value = 1;
    cmbPrimsWork[0].value = 11;
    fldWarpFadeRecs[0].buf = fldSetupFloorBufL;
    fldWarpFadePrims0[1].value = 4;
    cmbPrimsWork[0].buf = fldMapWork;
    cmbPrimsWork[1].value = 11;
    fldWarpFadeParams[1].value = 2;
    fldMapNameBuf[1].value = 6;
    fldWarpMesBuf[1].value = 2;
    fldWarpFadePrims1[1].value = 1;
    fldWarpFadeRecs[1].value = 1;
    pos.vx = 0;
    pos.vy = 0;
    pos.vz = 0;
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    fldObjCalcMatrix(&fldSprBuf, NULL, &pos, &rot);
    fldObjCalcMatrix(&fldCoordBuf, &fldSprBuf.coord2, &pos, &rot);
    fldObjCalcMatrix(&fldFloorCoord, &fldCoordBuf.coord2, &pos, &rot);
    turn = fldSetupFloorBufH[(sysGameWork.inventoryFlags >> 3) & 1];
    fldPlayerTurnStep = 0x55;
    fldPlayerTurnTarget[0] = (cmbPlayerSprPos.fldPlayerDir << 9) & 0xFFF;
    fldPlayerTurned[0] = 1;
    fldPlayerTurnReq[0] = 0;
    fldPlayerTurnHold[0] = 0;
    fldPlayerTurnCount[0] = 0;
    D_08E93E14[3] = turn[3];
    fldTurnSign = 0;
    fldTurnAngle = 0;
    D_08E93E14[0] = turn[0];
    D_08E93E14[1] = turn[1];
    D_08E93E14[2] = turn[2];
}
#else
INCLUDE_ASM(fldSetupFloor);
#endif

INCLUDE_ASM(fldTimerStart);

INCLUDE_DATA(lit_SJp_08c12b90);

#ifdef NON_MATCHING
/* branch layout, register allocation, and literal-pool record offset (743 words differ; 746 vs 764 words) */
void fldLoadMapObjs(fldMapObjPack_t *pack)
{
    fldMapObj_t *cellObjs = fldMapWork->cellObjs;
    fldMapObjTransform_t *transforms = (void *)((u8 *)pack + pack->transformOffset);
    fldDrawObjPrimsWork_t *prims;
    fldMapFrameVertex_t *frame;
    const u16 *tile;
    s32 modelCount;
    s32 groupCount;
    s32 i;
    s32 partIndex;
    s32 anchorIndex;
    s32 coordIndex;
    s32 z;
    s32 y;

    gteSetProjectionPreNopUpdate(&pack->pointersResolved);
    modelCount = pack->count;
    prims = pack->prims;
    fldLoadMapObjsUnread = modelCount;
    i = 0;
    groupCount = 0;
    if (modelCount > 0) {
        fldDrawObjPrimsWork_t *model = prims;
        s32 isPart;

        do {
            isPart = model->flags < 0;
            if (!isPart)
                fldMapObjFlags[groupCount++] = i;
            model++;
            i++;
        } while (i != modelCount);
        if (isPart)
            fldMapObjFlags[groupCount] = i | ~0x7F;
        else
            fldMapObjFlags[groupCount] = -1;
    } else {
        fldMapObjFlags[groupCount] = -1;
    }

    frame = (void *)fldMapWork->objFrameData;
    tile = fldMapWork->setupFloorTiles;
    partIndex = 0;
    anchorIndex = 0;
    coordIndex = 0;
    z = 0;
    for (y = 0; y < fldLocation.field_6; y++, z -= 512) {
        s32 x;

        for (x = 0; x < fldLocation.field_5; x++, tile++) {
            u8 group = (u8)*tile;
            u8 modelIndex = (u8)fldMapObjFlags[group];
            fldMapObj_t *cell = &cellObjs[y * fldLocation.field_5 + x];
            u8 endModel;
            s32 nextModel;
            s32 partCount;
            s32 j;
            s32 vertices;

            if (modelIndex != 0xFF) {
                s32 map;

                cell->index = modelIndex;
                cell->primKind = 0;
                map = fldLocation.map;
                if ((u32)(map - 0x27) < 2 || map == 0x2B) {
                    if ((u32)(modelIndex - 0x4E) < 8 || modelIndex == 0x6F)
                        cell->primKind = 2;
                } else if ((u32)(map - 0x29) < 2 || map == 0x2C) {
                    if ((u32)(modelIndex - 0x2E) < 3 || modelIndex == 0x39)
                        cell->primKind = 2;
                }
                fldSetPrimPtrRetESet(prims, cell, cell->index);
                fldLoadCellObjTransform(cell, tile, x, z);
            } else {
                cell->index = 0;
                fldSetPrimPtrRetESet(prims, cell, 0);
                cell->rot.vx = 0;
                cell->rot.vz = 0;
                cell->rot.vy = (*tile >> 14) << 10;
                cell->pos = x * 512;
                cell->posY = 0;
                cell->posZ = z;
                cell->matrix.t[0] = cell->pos;
                cell->matrix.t[1] = 0;
                cell->matrix.t[2] = z;
                gteLoadRotMatrix(&cell->rot, &cell->matrix);
            }
            if (cell->rot.vy == 0xC00 || cell->rot.vy == 0x400)
                SetRotMatrixY(0x800, &cell->matrix);

            cell->frames = frame;
            vertices = fldTransformLoadedPolys(cell, cell->prims);
            cell->mapObjsIndex = -1;
            cell->coord = &fldSprBuf;
            cell->mapObjsBuf = 0;
            endModel = (u8)fldMapObjFlags[(u8)*tile + 1];
            frame = cell->frames;
            frame += vertices;
            nextModel = cell->index + 1;
            if (endModel == 0xFF || endModel == nextModel) {
                cell->objsIndex = -1;
                continue;
            }
            cell->objsIndex = partIndex;
            partCount = ((u8)fldMapObjFlags[(u8)*tile + 1] & 0x7F) - nextModel;
            for (j = 0; j < partCount; j++, nextModel++) {
                fldMapObj_t *part = &fldMapWork->objs[partIndex + j];
                fldObjCalcMatrixWork_t *anchor;
                fldMapObjTransform_t *transform;
                VECTOR pos;
                SVECTOR rot;
                SVECTOR adjust;

                part->index = (u8)nextModel;
                fldSetPrimPtrRetESet(prims, part, part->index);
                fldMapWork->objs[partIndex + j].primKind = 0;
                fldObjCalcMatrix(&fldMapWork->objCoords[anchorIndex + j], &fldSprBuf.coord2,
                                 &cell->position, &cell->rot);
                part = &fldMapWork->objs[partIndex + j];
                part->mapObjsIndex = anchorIndex + j;
                transform = &transforms[(u32)prims[part->index].flags & 0x7FFFFFFF];
                anchor = &fldMapWork->objCoords[anchorIndex + j];
                part->transform.rot = transform->rot;
                part->transform.pos = transform->pos;
                part->ownCoord = &fldMapWork->mapObjsLoadMapObjsBuf[coordIndex + j];
                if (part->localRot | part->localRotY | part->localRotZ) {
                    pos = transform->pos;
                    rot = fldLoadMapObjsValueD;
                    fldObjCalcMatrix(part->ownCoord, &anchor->coord2, &pos, &rot);
                } else {
                    pos = fldLoadMapObjsValueE;
                    rot = transform->rot;
                    fldObjCalcMatrix(part->ownCoord, &anchor->coord2, &pos, &rot);
                }
                part = &fldMapWork->objs[partIndex + j];
                part->coord = part->ownCoord;
                if ((part->localRot & 0xFFF) == 0x800 ||
                    (part->localRotY & 0xFFF) == 0x800 ||
                    (part->localRotZ & 0xFFF) == 0x800) {
                    VECTOR world;

                    part->localRot &= 0xFFF;
                    part->localRotY &= 0xFFF;
                    part->localRotZ &= 0xFFF;
                    part->flags = 1;
                    adjust.vx = cell->rot.vx;
                    adjust.vy = cell->rot.vy;
                    adjust.vz = cell->rot.vz;
                    fldRotateMapObjOffset(&adjust, &pos);
                    world.vx = anchor->coord2.coord.t[0] + pos.vx;
                    world.vy = anchor->coord2.coord.t[1] + pos.vy;
                    world.vz = anchor->coord2.coord.t[2] + pos.vz;
                    TransMatrix(&fldMapWork->objs[partIndex + j].matrix, &world);
                } else {
                    part->flags = 0;
                    gteLoadRotMatrix(&rot, &part->matrix);
                    if (cell->rot.vy == 0xC00 || cell->rot.vy == 0x400) {
                        adjust.vx = 0;
                        adjust.vy = 0x800;
                        adjust.vz = 0;
                        fldRotateMapObjOffset(&adjust, &pos);
                    }
                    TransMatrix(&fldMapWork->objs[partIndex + j].matrix, &pos);
                    part = &fldMapWork->objs[partIndex + j];
                    gteSetPrimBlendProc(&cell->matrix, &part->matrix, &part->matrix);
                    part = &fldMapWork->objs[partIndex + j];
                    part->rot = cell->rot;
                    part->frames = frame;
                    vertices = fldTransformLoadedPolys(part, part->prims);
                    frame = part->frames;
                    frame += vertices;
                }
                fldMapWork->objs[partIndex + j].objsIndex = partIndex + j + 1;
            }
            if (partCount > 0) {
                partIndex += partCount;
                anchorIndex += partCount;
                coordIndex += partCount;
            }
            /* End the part chain. With no emitted parts, this is the prior record. */
            i = sizeof(fldMapWork->cellObjs) / sizeof(*fldMapWork->cellObjs) + partIndex;
            fldMapWork->allMapObjs[i - 1].objsIndex = -1;
        }
    }

    fldMapMapObjWork.index = (u8)fldMapObjFlags[0];
    fldSetPrimPtrRetESet(prims, &fldMapMapObjWork, fldMapMapObjWork.index);
    fldMapMapObjWork.coord = &fldSprBuf;
    fldMapMapObjWork.rot.vx = 0;
    fldMapMapObjWork.rot.vy = 0;
    fldMapMapObjWork.rot.vz = 0;
    fldMapMapObjWork.mapObjsBuf = 0;
    fldSetCameraFromPlayer();
}
#else
INCLUDE_ASM(fldLoadMapObjs);
#endif

INCLUDE_ASM(fldChangeFloor);
INCLUDE_ASM(cmbLoadExitRoomFloor);

void fldLoadTexPage(sysTim_t *tim, s32 pageIndex)
{
    size_t size;
    GsIMAGE image;
    char *data;
    s32 picture;
    fldTexPage_t *page;
    fldTexPageSource_t cached;
    s32 x, y;
    u32 slot;
    s32 index;

    if (cmbGetMapFileFlag() == 0) {
        goto loadTim;
    }
    page = &fldTexPageTable[pageIndex];
    cached = page->ent[0].source;
    if (cached.mem != 0) {
        goto loadCached;
    }
finish:
    return;

loadCached:
    picture = drawFindFreePictureSlot();
    drawLoadPicture(picture, cached.loadData, 0);
    sysMemFree(cached.loadData);
    page->ent[0].mem = picture;
    page->ent[0].x = 0;
    page->ent[0].y = 0;
    page->ent[2].mem = picture;
    page->ent[2].x = 0;
    page->ent[2].y = 0;
    return;

loadTim:
    data = sysCreateGimFromTex(tim, &size, 8);
    picture = drawFindFreePictureSlot();
    drawLoadPicture(picture, data, size);
    sysMemFree(data);
    fldSetPrimPtrNopWProc(&tim->flags, &image);
    x = image.px;
    y = image.py;
    index = (y / 256) * 16 + x / 64 - 23;
    slot = ((x >> 5) & 1) + (((u32)(y - 256) >> 7) * 2);
    fldTexPageTable[index].ent[slot].mem = picture;

    if (slot == 0) {
        page = &fldTexPageTable[index];
        page->ent[0].x = 0;
        page->ent[0].y = 0;
        page->ent[2].mem = picture;
        page->ent[2].x = 0;
        page->ent[2].y = 0;
        return;
    }
    if (slot == 1) {
        page = &fldTexPageTable[index];
        page->ent[1].x = -64;
        page->ent[1].y = 0;
        page->ent[3].mem = picture;
        page->ent[3].x = -64;
        page->ent[3].y = 0;
        return;
    }
    if (slot == 2) {
        page = &fldTexPageTable[index];
        page->ent[2].x = 0;
        page->ent[2].y = -128;
        return;
    }
    if (slot == 3) {
        page = &fldTexPageTable[index];
        page->ent[3].x = -64;
        page->ent[3].y = -128;
    }
    goto finish;
}

void fldMapViewInit(s32 installDraw)
{
    s32 map;
    fldLocation_t *location;
    fldMapHdr_t *hdr;
    s32 i;
    const u32 textureOffset = __builtin_offsetof(fldMapHdr_t, texPageData);

    fldSetupFloor(0);
    fldUpdateSceneUpdate();
    fldLoadMapObjs((fldMapObjPack_t *)fldMapHdr->objData);
    cmbInitPlayerSpr(cmbPrimsWork, &fldSprBuf);
    map = fldLocation.map;
    if (map == 0x28) goto project;
    if (map == 0x2A) goto project;
    if (map == 0x2B) goto project;
    if (map == 0x2C) {
project:
        fldInitProjectionSteps();
    }
    btlWaitOneFrame(0);
    if (cmbGetMapFileFlag() == 0) {
        fldTexPage_t *page = fldTexPageTable;
        u32 *texture = fldTextureTable;

        cmbPrimUvMask[0] = 0x1F;
        do {
            page->ent[0].mem = 0;
            page->ent[1].mem = 0;
            page->ent[2].mem = 0;
            page->ent[3].mem = 0;
            page++;
            *texture++ = 0;
        } while (page != &fldTexPageTable[64]);
    } else {
        cmbPrimUvMask[0] = 0x3F;
    }
    location = &fldLocation;
    for (i = 0; i < location->field_28[2]; i++) {
        hdr = fldMapHdr;
        s32 offset = hdr->texPageOffsets[i];
        fldLoadTexPage((sysTim_t *)((u8 *)hdr + offset + textureOffset), i);
    }
    btlWaitOneFrame(0);
    if (installDraw) {
        sysCallbackAdd(fldMapViewDraw, 0);
    }
}

void fldAllocMapWorkLarge(void)
{
    fldMapHdrMode = 1;
    fldMapWorkMode = 1;
    fldMapHdr = (fldMapHdr_t *)sysMemZalloc(0x109378);
    fldMapWork = (fldMapWork_t *)sysMemZalloc(0x145C30);
    fldMapWorkSize = 0x145C30;
    fldMemBuf = NULL;
    fldMapWorkPtr = NULL;
    fldQuestMapData = 0;
    fldMapHdrBuf = NULL;
    fldFloorData = NULL;
    cmbCharaEventCount = 0;
    cmbClearEffectTex();
}

INCLUDE_ASM(fldAllocMapWorkSmall);
INCLUDE_ASM(fldWaitFrames);

INCLUDE_DATA(fldMapLoadFlag);
INCLUDE_DATA(cmbFrontEventTable);
INCLUDE_DATA(fldBitMaskTable);
INCLUDE_DATA(fldCellBitMask);
INCLUDE_DATA(fldMapMarkCellValueB);
INCLUDE_DATA(fldSetupFloorBufE);
INCLUDE_DATA(fldSetupFloorBufF);
INCLUDE_DATA(fldSetupFloorBufG);
INCLUDE_DATA(fldSetupFloorBufH);
INCLUDE_DATA(lit_JtblLoadMap_08c00af8);
INCLUDE_DATA(fldLoadMapValueD);
INCLUDE_DATA(fldMapObjFlags);
INCLUDE_DATA(D_08D0048D);
INCLUDE_DATA(cmbMapBuf);
INCLUDE_DATA(fldWarpFadeIndex);
INCLUDE_DATA(fldTurnAngle);
INCLUDE_DATA(fldTurnSign);
INCLUDE_DATA(fldPlayerTurned);
INCLUDE_DATA(fldFloorCoord);
INCLUDE_DATA(fldCoordBuf);
INCLUDE_DATA(fldSprBuf);
INCLUDE_DATA(fldLoadMapObjsUnread);
INCLUDE_DATA(fldFloorPartOffset);
INCLUDE_DATA(fldFloorPartSize);
INCLUDE_DATA(fldSetupFloorValueC);
INCLUDE_DATA(fldSetupFloorBufI);
INCLUDE_DATA(D_08D00702);
INCLUDE_DATA(fldSetupFloorValueD);
INCLUDE_DATA(fldSetupFloorBufJ);
INCLUDE_DATA(fldSetupFloorBufK);
INCLUDE_DATA(fldLoadMapFlagC);
INCLUDE_DATA(encStepRate);
INCLUDE_DATA(fldUpdatePlayerPosBufF);
INCLUDE_DATA(fldMapMapObjWork);
INCLUDE_DATA(sysModeFieldFlag);
INCLUDE_DATA(fldSetupFloorBufL);
INCLUDE_DATA(fldSetupFloorBufM);
INCLUDE_DATA(fldWarpFadeRecs);
INCLUDE_DATA(fldSetupFloorBufN);
INCLUDE_DATA(fldSetupFloorBufO);
INCLUDE_DATA(fldWarpFadePrims1);
INCLUDE_DATA(fldSetupFloorBufP);
INCLUDE_DATA(fldSetupFloorBufQ);
INCLUDE_DATA(fldWarpMesBuf);
INCLUDE_DATA(fldSetupFloorBufR);
INCLUDE_DATA(fldSetupFloorBufS);
INCLUDE_DATA(fldMapNameBuf);
INCLUDE_DATA(fldSetupFloorBufT);
INCLUDE_DATA(fldSetupFloorBufU);
INCLUDE_DATA(fldWarpFadeParams);
INCLUDE_DATA(cmbPrimsWork);
INCLUDE_DATA(D_08D00AFC);
INCLUDE_DATA(fldSetupFloorBufV);
INCLUDE_DATA(fldSetupFloorBufW);
INCLUDE_DATA(fldWarpFadePrims0);

#ifdef NON_MATCHING
/* 120 aligned diffs: cold-block layout, cell-loop scheduling, and retail depth-scale ABI; jump table relocation */
void fldLoadMap(u32 mode)
{
    u8 map;
    s32 fresh;
    struct {
        s16 rect[4];
        SVECTOR rot;
    } setup;

    fldLocation.field_24 = 1;
    drawFadeInit();
    if (mode == 0) {
        u8 initialMap = fldLocation.map;
        s32 available = fldMapLoadFlag[initialMap];
        fldWarpCount[0] = 0;
        fldUpdateSceneValueB[0] = 0;
        if (!available) {
            goto noMapSound;
        }
        if (initialMap != 0) {
            goto otherMapSound;
        }
        if (sysGameWork.flags[8] & 0x2000) {
            cmbTileSeEnable = 0;
            goto applyMapSound;
        }
        if (!(sysGameWork.flags[8] & 0x1000)) {
            goto disableMapSound;
        }
    enableMapSound:
        cmbTileSeEnable = 1;
        goto applyMapSound;

    otherMapSound:
        if (initialMap == 29 && !(sysGameWork.flags[15] & 0x40000)) {
            goto disableMapSound;
        }
        if (fldLocation.mapFloor == 37) {
            if (sysGameWork.flags[17] & 0x20) {
                goto enableMapSound;
            }
            cmbTileSeEnable = 2;
            goto applyMapSound;
        }
        if (fldLocation.mapFloor == 30 && (sysGameWork.flags[14] & 0x8000)) {
            cmbTileSeEnable = 2;
            goto applyMapSound;
        }
        goto enableMapSound;

    disableMapSound:
        cmbTileSeEnable = 0;
        goto applyMapSound;

    noMapSound:
        cmbTileSeEnable = 0;
        sndStopSe(0x20, 0xE);

    applyMapSound:
        if (cmbTileSeEnable == 0) {
            sysGameWork.ambientSe = -1;
            sndStopSe(0x20, 0xE);
        } else if (cmbTileSeEnable == 2) {
            sysGameWork.ambientSe = -1;
        }
        if (sysGameWork.ambientSe != (u32)-1) {
            cmbPlayAmbientSe(sysGameWork.ambientSe, 1, -1);
        }
        if (cmbTileSeEnable != 0) {
            cmbTileSeEnable = 1;
        }

        switch (fldLocation.sysModePrev) {
        case -4:
            mode = 4;
            cmbPlayerSprPos.fldPlayerDir = fldLocation.field_48;
            break;
        case -3:
        case -2:
        case -1:
            mode = 0;
            break;
        case 0:
            mode = 0;
            cmbPlayerSprPos.fldPlayerDir = fldLocation.field_48;
            break;
        case 1:
        case 3:
            mode = 0;
            cmbPlayerSprPos.fldPlayerDir = fldLocation.dir;
            break;
        case 2:
            mode = 3;
            cmbPlayerSprPos.fldPlayerDir = fldLocation.field_48;
            break;
        default:
            mode = 0;
            break;
        }
        if (fldLocation.sndEventSoundOn) {
            s32 chunk;
            if (fldLocation.field_23e4 == 0) {
                switch (fldLocation.dir) {
                case 0:
                    cmbPlayerSprPos.fldPlayerDir = 4;
                    break;
                case 2:
                    cmbPlayerSprPos.fldPlayerDir = 6;
                    break;
                case 4:
                    cmbPlayerSprPos.fldPlayerDir = 0;
                    break;
                case 6:
                    cmbPlayerSprPos.fldPlayerDir = 2;
                    break;
                }
            }
            chunk = fldGetQuestChunkMapFloorCalc();
            if (chunk == 4 || chunk == 7) {
                fldLocation.dir = 1;
            }
            if (fldLocation.field_23e4 == 1) {
                cmbPlayerSprPos.fldPlayerDir = fldLocation.field_23ec;
                fldLocation.dir = fldLocation.field_23e8;
                fldLocation.field_48 = fldLocation.field_23ec;
            } else if (fldLocation.field_23e4 == 2) {
                fldLocation.field_48 = fldLocation.field_23ec;
                cmbPlayerSprPos.fldPlayerDir = fldLocation.field_23ec;
            }
        }
        {
            s32 previousMode = fldLocation.sysModeCurrentHigh;
            fldLocation.sysModeCurrentHigh = -1;
            fldLocation.field_10a8 = previousMode;
        }
        fldLocation.field_23e4 = 0;
    }

    map = fldLocation.map;
    if (map == 37) {
        if (fldLocation.floor == 0 && !(sysGameWork.flags[17] & 0x20)) {
            cmbTileSeEnable = 0;
        } else {
            cmbTileSeEnable = 1;
        }
    } else if (map == 30) {
        if (fldLocation.floor == 0 && (sysGameWork.flags[14] & 0x8000)) {
            cmbTileSeEnable = 0;
        } else {
            cmbTileSeEnable = 1;
        }
    }
    if (!cmbTileSeEnable) {
        sysGameWork.ambientSe = -1;
    }
    if (map == 20 || map == 31) {
        fldLoadMapValueE = 1;
    } else {
        fldLoadMapValueE = 0;
    }

    if (mode == 1) {
        s32 offset = 0x280;
        do {
            u32 *picture = &fldTextureTable[(u16)(offset / 0x40)];
            offset += 0x40;
            if (*picture != 0) {
                drawFreePicture(*picture);
                *picture = 0;
            }
        } while (offset != 0xA80);
    }
    fresh = mode == 0;
    if (fresh || mode == 3 || mode == 4) {
        s32 i;
        if (cmbGetMapFileFlag() == 0) {
            fldTexPage_t *page = fldTexPageTable;
            u32 *texture = fldTextureTable;
            cmbPrimUvMask[0] = 0x1F;
            do {
                page->ent[0].mem = 0;
                page->ent[1].mem = 0;
                page->ent[2].mem = 0;
                page->ent[3].mem = 0;
                page++;
                *texture++ = 0;
            } while (page != &fldTexPageTable[64]);
        } else {
            cmbPrimUvMask[0] = 0x3F;
        }
        for (i = 0; i < fldLocation.field_28[2]; i++) {
            fldMapHdr_t *hdr = fldMapHdr;
            fldLoadTexPage((sysTim_t *)&hdr->texPageData[hdr->texPageOffsets[i]], i);
        }
        btlWaitOneFrame(0);
        fldTexAnimInit();
        fileBnpStartLoad(0x1388, fldMapTextureBnpTable, cmbLoadMapTexCb);
        fileBnpLoadWait();
        btlWaitOneFrame(0);
    }

    fldSetupFloor(mode);
    if (fldLocation.sndEventSoundOn) {
        fldGetQuestDataWork_t *quest = fldGetQuestData();
        fldMapEvents_t *events;
        fldMapHdr_t *hdr;
        fldMapLink_t link;
        s32 rate;
        s32 x, y;

        if (!fresh) {
            if (fldMapHdrBuf != NULL) {
                memset(fldMapHdrBuf, 0, 0x400);
                cmbClearCharas();
            } else {
                fldMapHdrBuf = sysMemZalloc(0x400);
            }
        } else {
            fldMapHdrBuf = sysMemZalloc(0x400);
        }
        events = fldMapEvents;
        link = FLD_MAP_LINK_FROM_PTR(fldMapHdrBuf);
        rate = quest->rate;
        cmbCharaEventCount = 0;
        events->hdr = link;
        hdr = fldMapHdr;
        if (rate != 0) {
            for (y = 0; y < fldLocation.cellHeight; y++) {
                u16 *cells = (void *)((u8 *)hdr + events->cellInfo);
                for (x = 0; x < fldLocation.cellWidth; x++) {
                    cells[x + y * fldLocation.cellWidth] |= 0x40;
                }
            }
        } else {
            for (y = 0; y < fldLocation.cellHeight; y++) {
                u16 *cells = (void *)((u8 *)hdr + events->cellInfo);
                for (x = 0; x < fldLocation.cellWidth; x++) {
                    cells[x + y * fldLocation.cellWidth] &= ~0x40;
                }
            }
        }
    }
    if (mode != 2) {
        cmbLoadMapBanks();
    }

    fldLoadMapFlagC.r = 0x80;
    fldLoadMapFlagC.g = 0x80;
    fldLoadMapFlagC.vx = 0;
    fldLoadMapFlagC.vy = 0;
    fldLoadMapFlagC.vz = 0;
    fldLoadMapFlagC.b = 0x80;
    gteSetProjectionRet0(0, &fldLoadMapFlagC);
    if (fldLocation.map == 12) {
        fldLoadMapValueD[0] = 0x1000;
        fldLoadMapValueD[1] = 0x800;
        fldLoadMapValueD[2] = 0x800;
    } else {
        fldLoadMapValueD[0] = 0x1000;
        fldLoadMapValueD[2] = 0x1000;
        fldLoadMapValueD[1] = 0x1000;
    }
    fldLoadMapValueD[4] = 0;
    D_08E93E08[2] = 0;
    fldLoadMapValueD[3] = 0;
    D_08E93E08[1] = 0;
    fldLoadMapValueD[5] = 0;
    fldLoadMapFlagD = 0;
    D_08E93E08[0] = 0;
    fldLocation.field_20 = 0x100;
    gteSetProjectionNop(0);
    fldUpdateSceneUpdate();
    gteInitDepthScale();

    map = fldLocation.map;
    if (map == 12 || map == 40 || map == 42 || map == 43 || map == 44) {
        /* Retail passes 0.5 as two GPR words, but the linked setter reads f12. */
        gteSetDepthScale(0.5f);
    }
    fldLoadMapObjs((fldMapObjPack_t *)fldMapHdr->objData);
    cmbInitPlayerSpr(cmbPrimsWork, &fldSprBuf);
    fldInitMes(fldWarpMesBuf);
    cmbInitScript(fldWarpMesBuf, fldMapHdr->scriptBuf);
    cmbResetRoom();
    fldInitFloorState();
    fldUpdateMapVisit(0);
    gteInitDepthScale();

    map = fldLocation.map;
    if (map == 3 || map == 13 || map == 14 || map == 20 || map == 25 ||
        map == 26 || map == 31 || map == 38) {
        fldDngEfctInit();
    } else if (map == 12 || map == 40 || map == 42 || map == 43 || map == 44) {
        fldLoadMapValueF[0] = 0;
        fldInitProjectionSteps();
    } else {
        fldLoadMapValueF[0] = 0;
    }
    if (fldLocation.sndEventSoundOn && fldLocation.map == 39 && fldLocation.x == 0 && fldLocation.y == 0) {
        fldLoadMapValueF[0] = 1;
    }
    cmbClearZoom();
    if (fldLocation.sysModePrev == 1 && sysGameWork.pendingExitActive) {
        const cmbExit_t *exit;
        u8 rectX, rectZ, exitRectZ, rect3;
        if (fldLocation.mapFloor != (u16)(sysGameWork.pendingExit >> 8)) {
            for (;;) {
            }
        }
        exit = &FLD_EXITS_FROM_LINK(fldMapEvents->cmbExit)[sysGameWork.pendingExitIndex];
        rectX = exit->rectX;
        rectZ = exit->rectZ;
        exitRectZ = exit->exitRectZ;
        rect3 = exit->rect3;
        setup.rect[0] = rectX;
        setup.rect[1] = rectZ;
        setup.rect[2] = exitRectZ;
        setup.rect[3] = rect3;
        cmbSetMapBitRect(setup.rect);
        sysGameWork.pendingExitActive = 0;
    }
    setup.rot.vx = -fldInitPlayerValueB.rotation.vx;
    setup.rot.vy = 0;
    setup.rot.vz = fldInitPlayerValueB.rotation.vz;
    gteLoadRotMatrix(&setup.rot, &fldInitPlayerValueB.view.mat);
    fldInitPlayerValueB.view.mat.t[0] = 0;
    fldInitPlayerValueB.view.mat.t[2] = fldInitPlayerValueB.viewOffset.vz + fldInitPlayerValueB.viewDist;
    fldInitPlayerValueB.view.mat.t[1] = 0;
    fldUpdatePlayerPos(0);
    cmbRefreshAilmentSpr();
    fldWaitFrames(1);
}
#else
INCLUDE_ASM(fldLoadMap);
#endif

INCLUDE_ASM(fldWarp);
INCLUDE_ASM(fldWarpFade);

#ifdef NON_MATCHING
/* 649 words differ (867 vs 874 total): layout and scheduling/register allocation across eight inlined direction branches; turn-target symbol is split */
void fldPlayerInput(s32 movementOnly)
{
    enum {
        KEY_UP = 2,
        KEY_DOWN = 3,
        KEY_LEFT = 4,
        KEY_RIGHT = 5,
        KEY_RUN = 7,
    };
    char *keys = btlPadKeyState;
    s32 right;
    s32 left;

    if (!movementOnly) {
        if (sysPadCheckTrigger(0x1000)) {
            cmbResetPlayerSpr();
            cmbExitPending = 1;
            return;
        }
        if (sysPadCheckTrigger(0x8000)) {
            u8 map = fldLocation.map;

            if (map != 3 && map != 20 && map != 31 && (map != 5 || !(sysGameWork.flags[8] & 0x40000000))) {
                cmbResetPlayerSpr();
                cmbExitPending = 2;
                return;
            }
        }
    }

    if ((u32)sysPadGetAnalogX() < 80 || (u32)sysPadGetAnalogX() >= 177 ||
        (u32)sysPadGetAnalogY() < 80 || (u32)sysPadGetAnalogY() >= 177) {
        if (sysPadGetAnalogX() == 0 || sysPadGetAnalogX() == 255 || sysPadGetAnalogY() == 0 || sysPadGetAnalogY() == 255)
            keys[KEY_RUN] |= 1;
        keys[KEY_UP] &= ~1;
        keys[KEY_DOWN] &= ~1;
        keys[KEY_LEFT] &= ~1;
        keys[KEY_RIGHT] &= ~1;
        if ((u32)sysPadGetAnalogX() < 80)
            keys[KEY_LEFT] |= 1;
        else if ((u32)sysPadGetAnalogX() >= 177)
            keys[KEY_RIGHT] |= 1;
        if ((u32)sysPadGetAnalogY() < 80)
            keys[KEY_UP] |= 1;
        else if ((u32)sysPadGetAnalogY() >= 177)
            keys[KEY_DOWN] |= 1;
    }

    if (keys[KEY_RUN] & 1) {
        cmbPlayerSprPos.runState = 1;
        cmbPlayerSprPos.cmbPlayerSprFlags |= 0x200;
        fldPlayerMoveMode = 1;
    } else {
        cmbPlayerSprPos.runState = 0;
        cmbPlayerSprPos.cmbPlayerSprFlags &= ~0x200;
        fldPlayerMoveMode = 0;
    }

    right = keys[KEY_RIGHT] & 1;
    if (right) {
        if (keys[KEY_UP] & 1) {
            s16 step = fldPlayerMoveParamTable[fldPlayerMoveMode + 3];

            fldInitPlayerValueB.move.vector.vx += step;
            fldInitPlayerValueB.move.vector.vz += step;
            fldPlayerInputDirection(1);
            goto updateTurn;
        }
        if (keys[KEY_DOWN] & 1) {
            s16 step = fldPlayerMoveParamTable[fldPlayerMoveMode + 3];

            fldInitPlayerValueB.move.vector.vx += step;
            fldInitPlayerValueB.move.vector.vz -= step;
            fldPlayerInputDirection(3);
            goto updateTurn;
        }
    }
    left = keys[KEY_LEFT] & 1;
    if (!left) {
        if (keys[KEY_UP] & 1) {
            fldInitPlayerValueB.move.vector.vz += fldPlayerMoveParamTable[fldPlayerMoveMode];
            fldPlayerInputDirection(0);
            goto updateTurn;
        }
    } else {
        if (keys[KEY_DOWN] & 1) {
            s16 step = fldPlayerMoveParamTable[fldPlayerMoveMode + 3];

            fldInitPlayerValueB.move.vector.vx -= step;
            fldInitPlayerValueB.move.vector.vz -= step;
            fldPlayerInputDirection(5);
            goto updateTurn;
        }
        if (keys[KEY_UP] & 1) {
            s16 step = fldPlayerMoveParamTable[fldPlayerMoveMode + 3];

            fldInitPlayerValueB.move.vector.vx -= step;
            fldInitPlayerValueB.move.vector.vz += step;
            fldPlayerInputDirection(7);
            goto updateTurn;
        }
    }
    if (keys[KEY_DOWN] & 1) {
        fldInitPlayerValueB.move.vector.vz -= fldPlayerMoveParamTable[fldPlayerMoveMode];
        fldPlayerInputDirection(4);
    } else if (right) {
        fldInitPlayerValueB.move.vector.vx += fldPlayerMoveParamTable[fldPlayerMoveMode];
        fldPlayerInputDirection(2);
    } else if (left) {
        fldInitPlayerValueB.move.vector.vx -= fldPlayerMoveParamTable[fldPlayerMoveMode];
        fldPlayerInputDirection(6);
    }

updateTurn:
    fldCheckTurnInput();
    if (cmbPlayerSprPos.runState == 2) {
        fldPlayerMoveMode = 0;
        cmbPlayerSprPos.runState = 0;
    }
}
#else
INCLUDE_ASM(fldPlayerInput);
#endif

INCLUDE_ASM(cmbUpdatePlayerMove);
INCLUDE_ASM(cmbUpdatePlayerFrame);

INCLUDE_DATA(sysModeFieldInitValueB);
INCLUDE_DATA(sysModeFieldInitTable);

#ifdef NON_MATCHING
/* branch layout, register allocation and scheduling (719 words differ; 773 vs 782 words) */
void sysModeFieldInit(s32 mode)
{
    enum { MAP_SCRIPT_OFFSET = 0x80000 };
    fldLocation_t *loc = &fldLocation;
    sysGameWork_t *game = &sysGameWork;
    fldGroupWork_t *group;
    s32 map;
    u32 bgm;

    cmbPlayerMarkOn = 0;
    cmbLastProcTile = 0;
    cmbClearExitEvent();
    drawFreeScenePictures();
    evtWorkAllocMes();
    evtMesClearChars();
    evtResetPartyPanelDelay();
    group = (void *)sysMemZalloc(sizeof(*group));
    fldMapWorkPtr = group;
    fldInitGroupWork(group, NULL, 0, 320, 256);
    cmbEventReq = 0;
    fldLoadMap(0);
    sysFlushPendingFrames();
    if (loc->id >= 0) {
        cmbSaveMesArg();
        cmbLoadScript((u8 *)fldMapHdr + MAP_SCRIPT_OFFSET, loc->id, 1, 0);
    }
    fldReloadQuestFloor();
    map = loc->map;
    if (!loc->sndEventSoundOn) {
        if (map < 0 || map >= 45)
            map = 0;
        if (map == 4) {
            if (game->flags[0] & 0x20000000)
                bgm = 0x33;
            else
                bgm = fldMapBgmTable[map];
        } else if (map == 5) {
            if (game->flags[8] & 0x40000000)
                bgm = 0x34;
            else
                bgm = fldMapBgmTable[map];
        } else {
            if (map == 0 && (game->flags[24] & 0x400)) {
                sndPlayBgmDefault(0x10, 0);
                goto startAmbient;
            }
            bgm = fldMapBgmTable[map];
        }
        sndPlayBgmDefault(bgm, 0);
startAmbient:
        if (loc->map == 12)
            sndPlaySe(0x20, 12);
    } else {
        fldPlayMapBgm(0);
    }
    if (!loc->sndEventSoundOn) {
        fldWaitFrames(1);
        loc->field_24 = 0;
        drawFadeInBlack(16);
        do {
            fldWaitFrames(1);
        } while (drawFadeGetState() != 0);
    } else {
        loc->field_24 = 0;
    }
    fldMarkPlayerCell();
    if (fldLoadMapValueE && !cmbPlayerBusy[0]) {
        sndPlaySe(0x20, 12);
        sndPlaySe(0x20, 13);
    }
    if (loc->id >= 0) {
        void *script = (u8 *)fldMapHdr + MAP_SCRIPT_OFFSET;

        cmbStartScript(script, 0);
        loc->id = -1;
    }
    sysCallbackAdd(fldDraw, 0);
    menuResetWork();
    if (!loc->sndEventSoundOn) {
        menuSetPartyMoveStatusMode(1);
        menuSetWinMode(2, 1);
        menuPlaceNameSetMode(3);
    }

    while (cmbExitPending != -1) {
        if (cmbEventReq) {
            drawFadeOutBlack(16);
            drawFadeWait();
            if (loc->field_247c != -1) {
                fldLoadQuest(loc->field_247c);
                loc->field_23f0 = 0;
                if (!fldCheckQuestReturn()) {
                    fldStartQuest(loc->field_247c);
                    loc->sysModeTransFunc = fldLoadMapWait;
                    loc->sysModeTransId = 0x2E3;
                    loc->sysModeRequest = 0;
                    cmbEventReq = 0;
                } else {
                    fldStartQuest(loc->field_247c);
                    cmbEventReq = 0;
                }
            } else {
                qstExitQuest(1);
                fldFreeStartEvent();
                cmpExitCode = 0;
            }
            break;
        }
        if (fldSetupFloorFlagB) {
            fldSetupFloorFlagB = 0;
            cmbRunExit(&cmbSavedExit, 2);
            continue;
        }
        if (cmbUpdatePlayerMove())
            break;
        switch (cmbExitPending) {
        case -1:
            goto cleanup;
        case 1: {
            s32 z = fldInitPlayerValueB.camOffset[2];
            s32 x = fldInitPlayerValueB.camOffset[0];
            s32 y = fldInitPlayerValueB.camOffset[1];
            s32 playerDir = cmbPlayerSprPos.fldPlayerDir;
            s32 encCount = loc->encCount;
            u32 fieldMap = loc->map;
            u32 floor = loc->floor;
            s32 tileX = loc->x;
            s32 tileY = loc->y;
            s32 valueH = loc->field_18;
            u32 dir = loc->dir;

            game->playerDir = playerDir;
            game->encCount = encCount;
            game->locMap = fieldMap;
            game->locFloor = floor;
            game->locX = tileX;
            game->locY = tileY;
            game->playerX = x;
            game->playerY = y;
            game->playerZ = z;
            game->saveLocationValueH = valueH;
            game->locDir = dir;
            loc->field_c = x;
            loc->field_10 = y;
            loc->field_14 = z;
            game->modeId = 0;
            menuSetWinMode(3, 0);
            menuPlaceNameSetMode(2);
            cmpStart();
campFrame:
            if (!cmbPlayerBusy[0]) {
campIdleFrame:
                btlWaitOneFrame(0);
                btlUpdatePadKeyState();
                menuWinUpdateAll();
                if (menuCheckFirstWinActive())
                    goto campFrame;
            } else {
                do {
                    fldUpdateWarpFade(&fldWarpFadeRecs[fldWarpFadeIndex]);
                    btlWaitOneFrame(0);
                    btlUpdatePadKeyState();
                    menuWinUpdateAll();
                    if (!menuCheckFirstWinActive())
                        goto finishCamp;
                } while (cmbPlayerBusy[0]);
                goto campIdleFrame;
            }
finishCamp:
            menuSetPartyMoveStatusMode(1);
            menuSetWinMode(2, 1);
            menuPlaceNameSetMode(3);
            menuCheckFirstWinActiveProc();
            if (cmpExitCode == 1) {
                loc->sysModeRequest = -4;
                cmbExitPending = -1;
                cmpExitCode = 0;
            } else if (cmpExitCode == 2) {
                loc->sysModeRequest = 4;
                cmbExitPending = -1;
                fldFreeStartEventProc();
                cmpExitCode = 0;
            } else {
                cmbPlayerBusy[0] = 0;
                cmbExitPending = 0;
                cmbSetMapBitNop(game->ambientSe, -1);
            }
            continue;
        }
        case 2: {
            s32 z = fldInitPlayerValueB.camOffset[2];
            s32 x = fldInitPlayerValueB.camOffset[0];
            s32 y = fldInitPlayerValueB.camOffset[1];

            loc->field_14 = z;
            loc->field_c = x;
            loc->field_10 = y;
            menuSetPartyMoveStatusMode(3);
            menuPlaceNameSetMode(4);
            fldStartEditPos();
editFrame:
            if (!cmbPlayerBusy[0]) {
editIdleFrame:
                btlWaitOneFrame(0);
                btlUpdatePadKeyState();
                menuWinUpdateAll();
                if (menuGetWinMode() == 2)
                    goto editFrame;
            } else {
                do {
                    fldUpdateWarpFade(&fldWarpFadeRecs[fldWarpFadeIndex]);
                    btlWaitOneFrame(0);
                    btlUpdatePadKeyState();
                    menuWinUpdateAll();
                    if (menuGetWinMode() != 2)
                        goto finishEdit;
                } while (cmbPlayerBusy[0]);
                goto editIdleFrame;
            }
finishEdit:
            menuSetPartyMoveStatusMode(2);
            menuSetWinMode(2, 1);
            menuPlaceNameSetMode(3);
            cmbExitPending = 0;
            cmbSetMapBitNop(game->ambientSe, -1);
            continue;
        }
        default:
            break;
        }

        if (!cmbScriptState) {
            s16 step = encStepRate[0];
            s32 count;
            s32 flagId;
            const s32 *flagCursor;

            count = game->tickSteps + step;
            game->tickSteps = count;
            if (count >= 0x100) {
                game->tickSteps = count - 0x100;
                game->fieldStepTicks += 2;
            }
            count = game->spRegenSteps + step;
            game->spRegenSteps = count;
            if (count >= 0x300) {
                game->spRegenSteps = count - 0x300;
                cmbRegenPartySp();
            }
            count = game->poisonSteps + step;
            game->poisonSteps = count;
            if (count >= 0x800) {
                game->poisonSteps = count - 0x800;
                cmbUpdatePoison();
            }
            for (flagId = sysModeFieldInitValueB, flagCursor = sysModeFieldInitTable;
                 flagId != -1; flagId = *flagCursor++) {
                s32 wordIndex = flagId / 32;
                u32 mask = 1U << (flagId & 31);
                u32 flags = game->flags[wordIndex];

                if (flags & mask) {
                    count = game->flagClearSteps + step;
                    game->flagClearSteps = count;
                    if (count > 0x2FFFF) {
                        game->flags[wordIndex] = flags & ~mask;
                        game->flagClearSteps = 0;
                    }
                }
            }
            if ((game->flags[2] & 0x01000000) || (game->flags[2] & 0x08000000)) {
                count = game->avoidSteps + step;
                game->avoidSteps = count;
                if (count > 0xFFFF) {
                    game->avoidSteps = 0;
                    fldEndEncAvoid();
                    game->flags[2] &= ~0x09000000;
                }
            }
            if ((game->flags[43] & 0x40000000) || (s32)game->flags[43] < 0) {
                count = game->rateSteps + step;
                game->rateSteps = count;
                if (count > 0xFFFF) {
                    game->rateSteps = 0;
                    fldEndEncRate();
                    game->flags[43] &= 0x3FFFFFFF;
                }
            }
            cmbUpdateMemberTimers(step);
            cmbRefreshAilmentSpr();

            if (!cmbScriptState) {
                s32 savedCount;
                s32 questEncounter;

                if (cmbBattleReq[0]) {
                    savedCount = loc->encCount;
                    loc->encCount = 0;
                    if (encCheckStep(0x7FFF) == 1)
                        goto startBattle;
                    goto clearBattleRequest;
                }
                if (!loc->sndEventSoundOn) {
                    const u16 *cells = (const void *)((const u8 *)fldMapHdr + fldMapEvents->cellInfo);
                    s32 tile = loc->x + loc->y * loc->cellWidth;

                    loc->sysBattleArea = (cells[tile] >> 6) & 0x7F;
                    questEncounter = 0;
                } else {
                    fldGetQuestDataWork_t *quest = fldGetQuestData();

                    loc->sysBattleArea = quest->battleArea + 0x4F;
                    sysSetDifficulty(1);
                    if ((u32)(loc->map - 0x27) < 2 || loc->map == 0x2B)
                        fldSetBattleFieldId(6);
                    else
                        fldSetBattleFieldId(0x1C);
                    if (!quest->rate || !quest->battleArea)
                        goto testExit;
                    questEncounter = 1;
                }
                step = encStepRate[0];
                if (game->flags[43] & 0x40000000)
                    step >>= 1;
                else if ((s32)game->flags[43] < 0)
                    step *= 2;
                savedCount = 0;
                if (questEncounter) {
                    encForceGroup = -1;
                    encForceSet = -1;
                }
                if (encCheckStep(step) == 1) {
startBattle: {
                        void *frame = sysFrameTexBuf;

                        drawResetFadeScaleProc(frame);
                        loc->field_1120 = cmbPlayerSprPos.cmbPlayerSprDir;
                        loc->sysModeRequest = 0x1002;
                        loc->sysModeTransId = 0x2E2;
                        loc->sysModeTransFunc = fldPlayEncounterTransitionArg1Arg0;
                        cmbExitPending = -1;
                    }
                }
clearBattleRequest:
                if (cmbBattleReq[0]) {
                    loc->encCount = savedCount;
                    cmbBattleReq[0] = 0;
                }
            }
testExit:
            if (cmbExitPending == -1) {
                s32 dir = cmbPlayerSprPos.fldPlayerDir;
                s32 z = fldInitPlayerValueB.camOffset[2];
                s32 x = fldInitPlayerValueB.camOffset[0];
                s32 y = fldInitPlayerValueB.camOffset[1];

                loc->field_14 = z;
                loc->field_23ec = dir;
                loc->field_c = x;
                loc->field_10 = y;
                loc->field_48 = dir;
                sndFadeOutPreNop();
                sysModeFieldFlag[0] = 0;
                fldWaitFrames(3);
                break;
            }
        }
        evtUpdatePartyPanel();
        fldUpdateScene();
        if (cmbPlayerBusy[0])
            fldUpdateWarpFade(&fldWarpFadeRecs[fldWarpFadeIndex]);
        btlWaitOneFrame(0);
        btlUpdatePadKeyState();
        if (cmbExitPending != -1 && !cmbScriptState && loc->fldTimerRunning &&
            !loc->field_10d0 && !loc->fldTimerFrames) {
            void *frame = sysFrameTexBuf;

            drawResetFadeScaleProc(frame);
            loc->field_116a = 0x8D;
            btlSetCmdWindowCursorNopCRun();
            cmbExitPending = -1;
        }
    }

cleanup:
    if (loc->map != 12)
        sndStopSe(0x20, 14);
    if (!drawGetFadeBusy()) {
        drawFadeOutBlack(16);
        drawFadeWait();
    }
    sndStopSe(0x20, 12);
    sndStopSe(0x20, 13);
    evtWorkFreeMes();
    sysCallbackRemove(fldDraw);
    menuSetPartyMoveStatusMode(0);
    menuSetWinMode(3, 1);
    menuPlaceNameSetMode(2);
    drawFreeScenePictures();
    menuResetWork();
}
#else
INCLUDE_ASM(sysModeFieldInit);
#endif

void dbgMenuUpdateProc(void)
{
    sysModeFieldInit(1);
    fldFreeMapWork();
}

void sysModeField(void)
{
    sysModeFieldInit(0);
    fldFreeMapWork();
}

INCLUDE_ASM(fldUpdateTurnInput);
INCLUDE_ASM(fldBuildMapTiles);

#ifdef NON_MATCHING
/* 26 of 31 words differ: register allocation/load order differs; fldPlayerDir is its own symbol at 08e90368 (= cmbPlayerSprPos+0x3c), draft uses cmbPlayerSprPos.fldPlayerDir */
void fldSaveFloorState(void)
{
    sysModeFieldIndex.floors = fldCurMapHdr.hdr->floors;
    sysModeFieldIndex.map = fldLocation.map;
    sysModeFieldIndex.floor = fldLocation.floor;
    sysModeFieldIndex.x = fldLocation.x;
    sysModeFieldIndex.y = fldLocation.y;
    sysModeFieldIndex.visit = fldLocation.visit;
    sysModeFieldIndex.floorCount = fldLocation.field_a;
    sysModeFieldIndex.dir = cmbPlayerSprPos.fldPlayerDir;
    sysModeFieldIndex.floorEntryTable = fldCurMapHdr.hdr;
}
#else
INCLUDE_ASM(fldSaveFloorState);
#endif

INCLUDE_ASM(fldInitFloorState);
INCLUDE_ASM(fldUpdateMapVisitProc);

#ifdef NON_MATCHING
/* 18 real diffs: register allocation and xB store versus bounds-check order */
void fldCalcMarkedCell(void)
{
    u16 attr = cmbMapWork.cellAttrs[sysModeFieldIndex.x + (s8)sysModeFieldIndex.y * cmbMapWork.width];
    u16 flags = attr & 0x6000;
    s8 cell = attr & 0xF;
    u32 kind = (u32)cell >> 2;
    u32 sub = (u32)cell & 3;
    s32 row = 1;
    s32 kindValid = kind < 3;
    u32 dz;
    u32 dx;
    fldCalcMarkedCellWork_t *rec;

    sysModeFieldIndex.xB = sysModeFieldIndex.x;
    sysModeFieldIndex.yB = sysModeFieldIndex.y;
    if (flags == 0x6000) {
        s32 xOffset = (u32)(sysModeFieldIndex.x - 1) << 8;
        s32 yOffset = (u32)((s8)sysModeFieldIndex.y - 1) << 8;
        s32 zDelta = -fldInitPlayerValueB.camOffset[2] - yOffset;
        s32 xDelta = fldInitPlayerValueB.camOffset[0] - xOffset;

        /* Divide by 128 toward zero before narrowing the camera coordinates. */
        if (xDelta < 0) {
            xDelta += 127;
        }
        if (zDelta < 0) {
            zDelta += 127;
        }
        dz = (u8)((u32)zDelta >> 7);
        dx = (u8)((u32)xDelta >> 7);
        if (dx >= 2) {
            dx = 1;
        }
        if (dz >= 2) {
            dz = 1;
        }
        if (kindValid && sub < 4) {
            if (sysModeFieldIndex.id != 0x122A000A) {
                row = dz;
            }
            rec = &fldMarkedCellOffsets[kind][sub][row][dx];
            sysModeFieldIndex.xB = sysModeFieldIndex.x + rec->value;
            sysModeFieldIndex.yB = sysModeFieldIndex.y + rec->valueB;
        }
    }
}
#else
INCLUDE_ASM(fldCalcMarkedCell);
#endif

INCLUDE_DATA(fldVisitBitMasks);
INCLUDE_DATA(sysModeFieldBitMasks);

#ifdef NON_MATCHING
/* 0 of 134 words differ: code and relocation targets match, but prx check-prx fails (.rel.text has 6 fewer entries than retail) */
void fldUnpackVisitBits(u8 *packed)
{
    s32 bytesPerRow;
    s32 y;
    s32 x;
    s32 i;
    u8 *dst;
    u8 *mask;
    u8 bits;
    s32 y0;
    s32 y1;
    s32 x0;
    s32 x1;
    s32 yy;
    s32 xx;
    u8 *src;

    memset(fldVisitGrid, 0, 0x3400);
    bytesPerRow = (cmbMapWork.width >> 3) + ((cmbMapWork.width & 7) != 0);
    for (y = 0; y < cmbMapWork.height; y++) {
        src = packed + y * bytesPerRow;
        dst = fldVisitGrid[y];
        for (i = 0; i < bytesPerRow; i++) {
            bits = *src++;
            for (mask = fldVisitBitMasks; mask != &fldVisitBitMasks[8]; mask++) {
                if (bits & *mask) {
                    *dst = 1;
                }
                dst++;
            }
        }
    }
    for (y = 0; y < cmbMapWork.height; y++) {
        for (x = 0; x < cmbMapWork.width; x++) {
            if ((fldVisitGrid[y][x] & 1) && (cmbMapWork.cellTiles[x + y * cmbMapWork.width] & 0x3F) != 0x3D) {
                y1 = y + 4;
                if (y1 >= cmbMapWork.height) {
                    y1 = cmbMapWork.height - 1;
                }
                x1 = x + 4;
                if (x1 >= cmbMapWork.width) {
                    x1 = cmbMapWork.width - 1;
                }
                y0 = y - 4;
                if (y0 < 0) {
                    y0 = 0;
                }
                x0 = x - 4;
                if (x0 < 0) {
                    x0 = 0;
                }
                for (yy = y0; yy <= y1; yy++) {
                    for (xx = x0; xx <= x1; xx++) {
                        fldVisitGrid[yy][xx] |= 2;
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM(fldUnpackVisitBits);
#endif

INCLUDE_DATA(cmbExitRoomByField);
INCLUDE_DATA(fldBuildMapTilesBuf);
INCLUDE_DATA(fldBuildMapTilesBufUnused);
INCLUDE_DATA(fldBuildMapTilesBufUnusedB);
INCLUDE_DATA(fldBuildMapTilesBufUnusedC);
INCLUDE_DATA(fldCalcMarkedCellBuf);
INCLUDE_DATA(fldMarkedCellOffsets);
INCLUDE_DATA(cmbLoadExitRoomBufC);
INCLUDE_DATA(cmbLoadExitRoomBufD);
INCLUDE_DATA(cmbExitRoomOffsets);
INCLUDE_DATA(cmbExitRoomCounts);
INCLUDE_DATA(cmbLoadExitRoomValueE);
INCLUDE_DATA(cmbLoadExitRoomValueF);
INCLUDE_DATA(cmbLoadExitRoomValueG);

INCLUDE_ASM(cmbLoadExitRoom);

fldGetFloorInfoWork_t *cmbGetMapWork(void)
{
    return &cmbMapWork;
}

fldFloorState_t *sysGetModeFieldIndex(void)
{
    return &sysModeFieldIndex;
}

s32 fldGetMarkedCellX(void)
{
    return sysModeFieldIndex.xB;
}

s32 fldGetMarkedCellY(void)
{
    return sysModeFieldIndex.yB;
}

void cmbSaveMapWork(void)
{
    cmbMapWorkBackup = cmbMapWork;
}

void cmbRestoreMapWork(void)
{
    cmbMapWork = cmbMapWorkBackup;
}

INCLUDE_DATA(fldFloorVisited);

INCLUDE_ASM(fldClearFloorVisited);

s32 menuDrawAreaMapCalc(u16 a1)
{
    fldMapLink_t link;
    u16 id;

    link = cmbMapWork.rec->hdr;
    if (FLD_MAP_LINK_IS_OFFSET(link)) {
        link += FLD_MAP_LINK_FROM_PTR(sysModeFieldIndex.floorEntryTable);
    }
    id = FLD_EVENTS_FROM_LINK(link)[a1 & 0x3FF].flag;
    return (sysGameWork.flags[id >> 5] & (1 << id)) == 0;
}

INCLUDE_DATA(fldGetFloorInfoBuf);

#ifdef NON_MATCHING
/* 64 words differ: link-resolution registers and wrapped floor scan order */
void fldGetFloorInfo(fldGetFloorInfoWork_t *work, u8 floor)
{
    fldMapEvents_t *rec;
    s32 next;
    u8 f;
    u32 link;
    s32 count;
    s32 i;
    s32 delta;

    next = sysModeFieldIndex.floorEntryTable->floorEntry[floor];
    rec = &sysModeFieldIndex.floors[next];
    while ((s32)(1u << (rec->flagId & 31)) & (s32)sysGameWork.flags[rec->flagId >> 5]) {
        next = rec->nextFloor;
        rec = &sysModeFieldIndex.floors[next];
    }
    f = next;
    work->floor = f;
    rec = sysModeFieldIndex.floors;
    rec += f;
    link = rec->cellInfo;
    work->rec = rec;
    fldFloorResolve16(&work->cellTiles, link);
    rec = work->rec;
    fldFloorResolve16(&work->cellAttrs, rec->index);
    fldFloorResolve8(&work->floorValue, rec->rooms);
    fldFloorResolve8(&work->value, rec->indexB);
    fldFloorResolve8(&work->floorState, rec->hdr);
    fldFloorResolve8(&work->index, rec->cmbExit);
    work->width = (u8)rec->w * 2;
    work->height = (u8)rec->h * 2;

    for (i = floor - 1; i >= 0; i--) {
        if (!fldFloorVisited[i]) {
            break;
        }
    }
    if (i < 0) {
        goto belowWrap;
    }
    delta = i - floor;
belowDone:
    work->unvisitedBelow = delta;

    count = sysModeFieldIndex.floorCount;
    i = floor + 1;
    {
        s32 above;
        for (above = i; above < count; ++above) {
            if (!fldFloorVisited[above]) {
                work->unvisitedAbove = above - floor;
                return;
            }
        }
    }
    {
        s32 above;
        delta = 0;
        for (above = 0; above < i; ++above) {
            if (!fldFloorVisited[above]) {
                delta = above - floor;
                break;
            }
        }
        work->unvisitedAbove = delta;
        return;
    }

belowWrap:
    {
        s32 below;
        delta = 0;
        count = sysModeFieldIndex.floorCount;
        for (below = count - 1; floor - 1 < below; below--) {
            if (!fldFloorVisited[below]) {
                delta = below - floor;
                break;
            }
        }
        goto belowDone;
    }
}
#else
INCLUDE_ASM(fldGetFloorInfo);
#endif

#ifdef NON_MATCHING
/* nested byte scan branch layout and register allocation (22 aligned differences) */
void fldUpdateFloorVisited(void)
{
    fldGetFloorInfoWork_t info;
    sysGameWork_t *game = &sysGameWork;
    fldFloorState_t *state = &sysModeFieldIndex;
    u8 *visited = fldFloorVisited;
    s32 floor;

    for (floor = 0; floor < state->floorCount; floor++, visited++) {
        s32 entry;
        u16 flag;
        s32 flagOffset;
        const u32 *flagWord;
        fldMapEvents_t *floors;
        fldMapEvents_t *rec;
        s32 stride;
        s32 height;
        s32 y;
        const u8 *bits;
        u8 empty = 1;

        fldGetFloorInfo(&info, floor);
        floors = state->floors;
        entry = state->floorEntryTable->floorEntry[floor];
        rec = &floors[entry];
        flag = rec->flagId;
        flagOffset = (flag >> 5) * (s32)sizeof(game->flags[0]);
        flagWord = (const u32 *)((s32)game + flagOffset + (s32)__builtin_offsetof(sysGameWork_t, flags));
        if ((s32)*flagWord & (s32)(1u << (flag & 31))) {
            do {
                entry = rec->nextFloor;
                rec = &floors[entry];
                flag = rec->flagId;
            } while ((s32)game->flags[flag >> 5] & (s32)(1u << (flag & 31)));
        }

        bits = fldLocation.fldCurMapBuf + state->visit.offset + state->visit.partOffset[entry];
        stride = (info.width >> 3) + ((info.width & 7) != 0);
        height = info.height;
        for (y = 0; y < height; y++) {
            const u8 *cell = bits + y * stride;
            s32 x;
            for (x = 0; x < stride; x++, cell++) {
                if (*cell != 0) {
                    empty = 0;
                    goto store;
                }
            }
        }
store:
        *visited = empty;
    }
}
#else
INCLUDE_ASM(fldUpdateFloorVisited);
#endif

INCLUDE_DATA(fldFindFloorEntryFlagD);
INCLUDE_DATA(fldFindFloorEntryFlagE);
INCLUDE_DATA(fldFindFloorEntryUnread);
INCLUDE_DATA(cmbMapWorkBackup);
INCLUDE_DATA(cmbMapWork);
INCLUDE_DATA(sysModeFieldIndex);

INCLUDE_ASM(fldFindFloorEntry);
INCLUDE_DATA(fldUpdateMapVisitBufB);

INCLUDE_ASM(fldUpdateMapVisit);

void sysRunRequestLoad(void)
{
    cmbLoadExitRoom();
    fldUpdateMapVisit(0);
    fldWaitDebugWarpDraw();
}

INCLUDE_ASM(fldSelectFloorStep);
INCLUDE_ASM(fldBuildCurFloor);
INCLUDE_ASM(fldLoadMapWait);
