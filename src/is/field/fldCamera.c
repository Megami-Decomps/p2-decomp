#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "contact/emtEmotion.h"
#include "effect/efcBufu.h"
#include "effect/efcOhm.h"
#include "effect/efcSummonGuards.h"
#include "facility/fclPersona.h"
#include "field/fldCamera.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "gte/gteMatrix.h"
#include "section/bss_0001.h"

INCLUDE_ASM(fldCameraInit);

#ifdef NON_MATCHING
/* 8 of 11 words differ: header ok; target loads w,x,y,z into v1,a1.. in a different register order */
void fldCameraUpdateSet(s32 *a1)
{
    s32 x = a1[0];
    s32 y = a1[1];
    s32 z = a1[2];
    s32 w = a1[3];

    dbgCameraMode.dbgHitEditMenuWork[3] = w;
    dbgCameraMode.dbgHitEditMenuWork[0] = x;
    dbgCameraMode.dbgHitEditMenuWork[1] = y;
    dbgCameraMode.dbgHitEditMenuWork[2] = z;
}
#else
INCLUDE_ASM(fldCameraUpdateSet);
#endif

INCLUDE_DATA(lit_F100_08c12868);
INCLUDE_DATA(lit_Fm100_08c1286c);
INCLUDE_DATA(lit_F1em06_08c12870);
INCLUDE_ASM(fldCameraUpdate);

void fldCameraCalcRotY(void)
{
    fldCameraWork_t *cam = &dbgCameraMode;
    s32 value = cam->fldCameraInitFlagD;
    s32 x = cam->eye[0];
    s32 y = -cam->eye[1];
    s32 z = cam->eye[2];
    s32 targetX = cam->eyeB[0];
    s32 targetY = -cam->eyeB[1];
    s32 targetZ = cam->eyeB[2];
    f32 eyeX = (f32)x / 100.0f;
    f32 eyeY = (f32)y / 100.0f;
    f32 eyeZ = (f32)z / -100.0f;
    f32 centerX = (f32)targetX / 100.0f;
    f32 centerY = (f32)targetY / 100.0f;
    f32 centerZ = (f32)targetZ / -100.0f;
    s32 dx, dy, dz;
    s32 dist;
    s32 angle, view;

    cam->center[0] = x;
    cam->val = value;
    cam->center[1] = y;
    cam->center[2] = z;
    cam->centerB[0] = targetX;
    cam->centerB[1] = targetY;
    cam->centerB[2] = targetZ;
    if (eyeZ == centerZ) {
        eyeZ += 0.000001f;
    }
    mapSetViewEye(eyeX, eyeY, eyeZ);
    mapSetViewCenter(centerX, centerY, centerZ);
    dy = cam->centerB[1] - cam->center[1];
    dx = cam->centerB[0] - cam->center[0];
    dz = cam->centerB[2] - cam->center[2];
    dist = SquareRoot0(dx * dx + dy * dy + dz * dz);
    cam->fldCameraUpdateValueB = (s32)((u32)cam->zoomDist << 12) / dist;
    angle = ratan2((u32)(cam->center[0] - cam->centerB[0]) << 12,
                   (u32)(cam->center[2] - cam->centerB[2]) << 12);
    if (angle < 0) {
        angle += 4096;
    }
    view = (angle + 256) / 512 + 4;
    cam->fldCameraRotY = (angle + 2048) % 4096;
    fldCameraView[0] = view % 8;
}

INCLUDE_ASM(fldGetCameraRotY);
INCLUDE_DATA(dbgEventBgTable);
INCLUDE_ASM(fldCameraWaitView);
INCLUDE_ASM(fldCameraStepTurn);

#ifdef NON_MATCHING
/* 48 aligned diffs: delta registers and step arithmetic scheduling; distance uses the retail unscaled deltas and double conversion */
void fldCameraSetCenter(s32 a1, s32 a2, s32 a3, s32 a4, fldCameraSetCenterWork_t *a5)
{
    fldCameraMove_t *m = &fldCameraSetCenterValueB;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 dist;
    s32 sum;
    s16 speed;
    fldCameraSetCenterWork_t *next;

    if (m->work != NULL) {
        m->work->value = 3;
    }
    m->work = a5;
    if (a4 < 0) {
        return;
    }
    if (a4 == 0) {
        dbgCameraMode.dbgHitEditMenuWork[0] = a1;
        dbgCameraMode.dbgHitEditMenuWork[1] = a2;
        dbgCameraMode.dbgHitEditMenuWork[2] = a3;
        return;
    }
    if (dbgCameraMode.dbgHitEditMenuWork[0] == a1 && dbgCameraMode.dbgHitEditMenuWork[1] == a2 && dbgCameraMode.dbgHitEditMenuWork[2] == a3) {
        a5->value = 3;
        return;
    }
    dx = a1 - dbgCameraMode.dbgHitEditMenuWork[0];
    dy = a2 - dbgCameraMode.dbgHitEditMenuWork[1];
    dz = a3 - dbgCameraMode.dbgHitEditMenuWork[2];
    sum = dy * dy + dx * dx + dz * dz;
    dx = (u32)dx << 12;
    dy = (u32)dy << 12;
    dz = (u32)dz << 12;
    dist = SquareRoot0((s32)(double)sum) << 12;
    dz /= a4;
    m->dist = dist;
    speed = m->speed;
    next = m->work;
    m->pos[0] = dbgCameraMode.dbgHitEditMenuWork[0] << 12;
    m->pos[1] = dbgCameraMode.dbgHitEditMenuWork[1] << 12;
    m->pos[2] = dbgCameraMode.dbgHitEditMenuWork[2] << 12;
    m->to[0] = a1;
    m->to[1] = a2;
    m->to[2] = a3;
    dist /= a4;
    dx /= a4;
    dy /= a4;
    m->step[2] = dz * speed;
    m->distStep = dist * speed;
    m->step[0] = dx * speed;
    m->step[1] = dy * speed;
    next->value = 2;
    dbgCameraMode.procA = fldCameraStepMove;
}
#else
INCLUDE_ASM(fldCameraSetCenter);
#endif

void fldCameraFocus(s32 a1, s32 a2, s32 a3, s16 a4, s32 a5, u8 *a6)
{
    VECTOR offset;
    MATRIX m;

    m = mapDrawModelValueD;
    m.m[0][0] = 4096;
    m.m[0][1] = 0;
    m.m[0][2] = 0;
    m.m[1][0] = 0;
    m.m[1][1] = 4096;
    m.m[1][2] = 0;
    m.m[2][0] = 0;
    m.m[2][1] = 0;
    m.m[2][2] = 4096;
    PushMatrix();
    SetRotMatrixY(dbgCameraMode.fldCameraRotY, &m);
    ApplyMatrixLV(&m, &cmbFocusOffsetTable[a4], &offset);
    PopMatrix();
    fldCameraSetCenter(offset.vx + a1, offset.vy + a2, offset.vz + a3, a5, a6);
}

INCLUDE_ASM(fldCameraStartZoom);
INCLUDE_ASM(fldCameraUpdateZoom);
INCLUDE_ASM(fldSetCameraView);

#ifdef NON_MATCHING
/* 37 aligned diffs: saved arguments and scheduling of fixed-point divisions and stores */
void fldCameraStartMove(s32 dx, s32 dy, s32 dz, s32 frames, fldCameraSetCenterWork_t *status)
{
    fldCameraMove_t *move = &fldCameraSetCenterValueB;
    fldCameraSetCenterWork_t *previous = move->work;
    s32 distance;
    s32 stepX, stepY, stepZ, stepDistance;
    s32 x, y, z;
    s16 speed;
    fldCameraSetCenterWork_t *active;

    if (previous != NULL) {
        previous->value = 3;
    }
    move->work = status;
    if ((dx | dy | dz) == 0) {
        status->value = 3;
        return;
    }
    if (frames < 0) {
        return;
    }
    if (frames == 0) {
        dbgCameraMode.dbgPadMoveVec[0] = dx;
        dbgCameraMode.dbgPadMoveVec[1] = dy;
        dbgCameraMode.dbgPadMoveVec[2] = dz;
        return;
    }

    distance = (u32)SquareRoot0(dx * dx + dy * dy + dz * dz) << 12;
    stepZ = (s32)((u32)dz << 12) / frames;
    move->dist = distance;
    speed = move->speed;
    x = dbgCameraMode.dbgHitEditMenuWork[0];
    y = dbgCameraMode.dbgHitEditMenuWork[1];
    z = dbgCameraMode.dbgHitEditMenuWork[2];
    active = move->work;
    move->pos[0] = (u32)x << 12;
    move->pos[1] = (u32)y << 12;
    move->pos[2] = (u32)z << 12;
    move->to[0] = dx + x;
    move->to[1] = dy + y;
    move->to[2] = dz + z;
    stepDistance = distance / frames;
    stepX = (s32)((u32)dx << 12) / frames;
    stepY = (s32)((u32)dy << 12) / frames;
    move->step[2] = stepZ * speed;
    move->distStep = stepDistance * speed;
    move->step[0] = stepX * speed;
    move->step[1] = stepY * speed;
    active->value = 2;
    dbgCameraMode.procA = fldCameraStepMove;
}
#else
INCLUDE_ASM(fldCameraStartMove);
#endif

INCLUDE_ASM(fldCameraStartRotate);
INCLUDE_ASM(fldCameraStepRotate);

#ifdef NON_MATCHING
/* 33 of 40 words differ: load/store order and return reg differ; header ok (fldCameraMove_t, dbgCameraMode.procA) */
s32 fldCameraStepMove(void)
{
    fldCameraMove_t *m = &fldCameraSetCenterValueB;
    s32 result;

    result = (m->pos[1] + m->step[1]) >> 12;
    dbgCameraMode.dbgHitEditMenuWork[0] = (m->pos[0] + m->step[0]) >> 12;
    dbgCameraMode.dbgHitEditMenuWork[1] = result;
    dbgCameraMode.dbgHitEditMenuWork[2] = (m->pos[2] + m->step[2]) >> 12;
    m->dist -= m->distStep;
    m->pos[0] += m->step[0];
    m->pos[1] += m->step[1];
    m->pos[2] += m->step[2];
    if (m->dist <= 0) {
        dbgCameraMode.dbgHitEditMenuWork[0] = m->to[0];
        dbgCameraMode.dbgHitEditMenuWork[1] = m->to[1];
        dbgCameraMode.dbgHitEditMenuWork[2] = m->to[2];
        m->work->value = 3;
        dbgCameraMode.procA = NULL;
        return 3;
    }
    return result;
}
#else
INCLUDE_ASM(fldCameraStepMove);
#endif

#ifdef NON_MATCHING
/* 10 of 16 words differ: header ok; scheduling of lh/lw loads and store order */
void fldCameraSetOffset(s16 *a1)
{
    dbgCameraMode.offsetAdd[0] = dbgCameraMode.dbgHitEditMenuWork[0] - a1[0];
    dbgCameraMode.offsetAdd[1] = dbgCameraMode.dbgHitEditMenuWork[1] - a1[1];
    dbgCameraMode.offsetAdd[2] = dbgCameraMode.dbgHitEditMenuWork[2] - a1[2];
    dbgCameraMode.fldCameraOffsetPtr = a1;
}
#else
INCLUDE_ASM(fldCameraSetOffset);
#endif

s32 fldGetDirFromVector(s32 a1, s32 a2)
{
    s32 v = ratan2(a1 << 12, a2 << 12);

    if (v < 0) {
        v += 0x1000;
    }
    return ((v + 128) / 512 + 4) % 8;
}

#ifdef NON_MATCHING
/* 5 of 109 words differ: retest */
s32 *dbgRotVecY(u32 *a1, s32 *a2, s16 a3)
{
    VECTOR v;
    MATRIX m;

    v.vx = a1[0] << 12;
    v.vy = a1[1] << 12;
    v.vz = a1[2] << 12;
    m = mapDrawModelValueD;
    m.m[0][0] = 4096;
    m.m[0][1] = 0;
    m.m[0][2] = 0;
    m.m[1][0] = 0;
    m.m[1][1] = 4096;
    m.m[1][2] = 0;
    m.m[2][0] = 0;
    m.m[2][1] = 0;
    m.m[2][2] = 4096;
    PushMatrix();
    SetRotMatrixY(a3, (s32 *)&m);
    ApplyMatrixLV(&m, &v, (VECTOR *)a2);
    PopMatrix();
    if (a2[0] < 0) {
        a2[0] = (a2[0] - 2048) / 4096;
    } else {
        a2[0] = (a2[0] + 2048) / 4096;
    }
    if (a2[2] < 0) {
        a2[2] = (a2[2] - 2048) / 4096;
    } else {
        a2[2] = (a2[2] + 2048) / 4096;
    }
    return a2;
}
#else
INCLUDE_ASM(dbgRotVecY);
#endif

void dbgClearCameraModeSet()
{
  dbgCameraMode.mode = 1;
}

INCLUDE_ASM(dbgClearCameraModeUpdate);
INCLUDE_ASM(dbgClearCameraModeSetB);

void dbgClearCameraMode()
{
  dbgCameraMode.mode = 0;
}

INCLUDE_ASM(dbgGetPadMoveVec);
INCLUDE_ASM(fldCameraGetZoom);
INCLUDE_DATA(dbgEventBgFlag);
INCLUDE_DATA(cmbFocusOffsetTable);
INCLUDE_ASM(dbgEventBgRotateCamera);
