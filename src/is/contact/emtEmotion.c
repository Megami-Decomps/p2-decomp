#include "common.h"
#include "battle/btlAct.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "contact/comCmd.h"
#include "contact/emtEmotion.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "effect/efcStagnantAir.h"
#include "gte/gteMatrix.h"
#include "lib/libc/libc.h"
#include "quest/qstTopMenu.h"
#include "section/bss_0001.h"
#include "status/stsStatus.h"

/* Unroll the recursive list check before calling the public entry point again. */
#define EMT_CHECK_TASKS_ACTIVE_BODY(nextCheck)                                 \
    s32 active = 0;                                                           \
    if (task != NULL) {                                                       \
        s32 type = task->type;                                                \
        if (type == 0) {                                                      \
            active = 0;                                                       \
        } else {                                                              \
            active = 1;                                                       \
            if (type == 5) {                                                  \
                active = 0;                                                   \
            }                                                                 \
        }                                                                     \
        task = task->next;                                                    \
        if (task != NULL) {                                                   \
            active |= nextCheck(task);                                        \
        }                                                                     \
    }                                                                         \
    return active;

static inline void emtStageTranslateMatrix(MATRIX *mat, s16 z, s16 x)
{
    emtStage_t *stage = &emtStage;
    s32 direction = stage->direction;
    u32 centerX = (s32)stage->centerX;
    u32 centerZ = (s32)stage->centerZ;

    switch (direction) {
    case 0:
        centerZ = (s16)(centerZ + z);
        centerX = (s16)(centerX + x);
        break;
    case 1:
        centerZ = (s16)(centerZ - x);
        centerX = (s16)(centerX - z);
        break;
    case 2:
        centerZ = (s16)(centerZ - z);
        centerX = (s16)(centerX - x);
        break;
    case 3:
        centerZ = (s16)(centerZ + x);
        centerX = (s16)(centerX + z);
        break;
    }
    mat->t[2] = -((s32)centerZ * 8);
    mat->t[0] = (s32)centerX * 8;
    mat->t[1] = 0;
}
static inline void emtSetStageMatrixImpl(s16 x, s16 z, emtStageMatrix_t *mat, s8 dir)
{
    s32 *translation = mat->matrix.t;
    s32 direction;

    mat->basis[0] = 4096;
    mat->basis[1] = 0;
    mat->basis[2] = 4096;
    mat->basis[4] = 4096;
    mat->basis[3] = 0;
    translation[0] = 0;
    translation[1] = 0;
    translation[2] = 0;
    direction = emtStage.direction;
    if (direction == 1 || direction == 3) {
        if (dir == 1 || dir == 3) {
            dir = (dir + 2) % 4;
        }
    }
    SetRotMatrixY(((direction + dir + 2) % 4) * 1024, &mat->matrix);
    emtStageTranslateMatrix(&mat->matrix, z, x);
}

static inline __attribute__((always_inline)) s32 emtCheckRemainingTasks(emtTask_t *task)
{
    if (task != NULL) {
        return emtCheckTasksActive(task);
    }
    return 0;
}
static inline __attribute__((always_inline)) s32 emtCheckTask8(emtTask_t *task)
{
    EMT_CHECK_TASKS_ACTIVE_BODY(emtCheckRemainingTasks)
}
static inline __attribute__((always_inline)) s32 emtCheckTask7(emtTask_t *task)
{
    EMT_CHECK_TASKS_ACTIVE_BODY(emtCheckTask8)
}
static inline __attribute__((always_inline)) s32 emtCheckTask6(emtTask_t *task)
{
    EMT_CHECK_TASKS_ACTIVE_BODY(emtCheckTask7)
}
static inline __attribute__((always_inline)) s32 emtCheckTask5(emtTask_t *task)
{
    EMT_CHECK_TASKS_ACTIVE_BODY(emtCheckTask6)
}
static inline __attribute__((always_inline)) s32 emtCheckTask4(emtTask_t *task)
{
    EMT_CHECK_TASKS_ACTIVE_BODY(emtCheckTask5)
}
static inline __attribute__((always_inline)) s32 emtCheckTask3(emtTask_t *task)
{
    EMT_CHECK_TASKS_ACTIVE_BODY(emtCheckTask4)
}
static inline __attribute__((always_inline)) s32 emtCheckTask2(emtTask_t *task)
{
    EMT_CHECK_TASKS_ACTIVE_BODY(emtCheckTask3)
}
static inline __attribute__((always_inline)) s32 emtCheckTask1(emtTask_t *task)
{
    EMT_CHECK_TASKS_ACTIVE_BODY(emtCheckTask2)
}

static inline void emtPlaceESpot(s32 x, s32 z, emtSpot_t *spot)
{
    emtStage_t *stage = &emtStage;
    s16 centerZ = stage->centerZ;
    s16 centerX = stage->centerX;

    switch (stage->direction) {
    case 1:
        centerZ -= x;
        centerX -= z;
        break;
    case 0:
        centerZ += z;
        centerX += x;
        break;
    case 2:
        centerX -= x;
        centerZ -= z;
        break;
    case 3:
        centerX += z;
        centerZ += x;
        break;
    }
    spot->matrix.t[0] = centerX * 8;
    spot->matrix.t[2] = -centerZ * 8;
    spot->matrix.t[1] = 0;
    emtSpotInitTable[spot->kind](spot);
}

INCLUDE_ASM(emtInitTaskPool);

#ifdef NON_MATCHING
/* 4 of 4 words differ: nonmatch 4: retail has a dead lw of emtTaskSpeed into v0 before the sw (a read with no use, not written in C without a dummy); header is s32[1], wrote [0] */
void emtSetTaskSpeed(s32 speed)
{
    emtTaskSpeed[0] = speed;
}
#else
INCLUDE_ASM(emtSetTaskSpeed);
#endif

INCLUDE_ASM(emtAddTask);
INCLUDE_ASM(emtUpdateTasks);

void emtUpdateTasksNop(void)
{
}

void emtClearTaskPoolPreNop(void)
{
}

s32 emtUpdateTasksRet0(void)
{
    return 0;
}

void emtUpdateTasksNopB(void)
{
}

void emtClearTaskPool(void)
{
    emtTask_t *task;

    emtTaskSpeed[0] = 1;
    for (task = emtTaskPool; task != &emtTaskPool[8]; task++) {
        task->next = NULL;
        task->prev = NULL;
        task->done = 0;
        task->type = 0;
        task->timer = 0;
    }
    comTaskList = NULL;
}

INCLUDE_ASM(emtFreeTasks);

s32 emtCheckTasksActive(emtTask_t *task)
{
    EMT_CHECK_TASKS_ACTIVE_BODY(emtCheckTask1)
}

#undef EMT_CHECK_TASKS_ACTIVE_BODY

INCLUDE_ASM(emtClearEmotions);
INCLUDE_ASM(emtAddEmotion);
INCLUDE_ASM(emtGetEmotion);

void emtGetEmotionNop(void)
{
}

s32 emtGetEmotionRet0(void)
{
    return 0;
}

void emtGetEmotionRatioPreNop(void)
{
}

INCLUDE_ASM(emtGetEmotionRatio);
INCLUDE_ASM(emtGetEmotionMax);
INCLUDE_ASM(emtInitEmotions);

void emtInitEmotionsNop(void)
{
}

INCLUDE_ASM(emtOpenMes);
INCLUDE_ASM(emtCloseFaceWindow);
INCLUDE_ASM(emtShowFaceWindow);

s32 emtGetReaction(void)
{
    return emtReaction;
}

INCLUDE_ASM(emtSetMesKeyFlags);
INCLUDE_ASM(emtCloseMes);
INCLUDE_ASM(emtUpdateMesWindow);
INCLUDE_ASM(emtSetThresholdTable);
INCLUDE_ASM(emtCallBtlFunc);

void emtCallBtlFuncNop(s32 a1)
{
}

s32 emtEnableInFlag(void)
{
    return btlHideTextWork(1);
}

void emtCloseHelpWindow(void)
{
}

INCLUDE_ASM(emtInitStage);
INCLUDE_ASM(emtUpdateSpot);
INCLUDE_ASM(emtSetSpotSpeed);

void emtOpenHelpWindow(void)
{
    frmClearEnableMap();
}

INCLUDE_ASM(func_0897D8E0);

#ifdef NON_MATCHING
/* Independent offset multiplies are scheduled before the two divides; quotient temporaries differ (13 words). */
void emtFindFreePos(emtPosition_t *pos, s16 dist, s16 size)
{
    enum { GRID_SIZE = 5, GRID_X, GRID_Z };
    s16 candidate[16]; /* Grid-test work area; the callee writes its result in the first pair. */
    s32 x, z;
    s32 angle, length, radius;
    s32 i;
    s16 scaledZ, scaledX;

    candidate[GRID_SIZE] = size / 8;
    x = (s16)(pos->x - emtStage.centerX);
    z = (s16)(pos->z - emtStage.centerZ);
    if (x != 0) {
        goto compute;
    }
    if (z == 0) {
        goto useDirection;
    }

compute:
    angle = ratan2(z, x);
    length = csqrt(((u32)(x * x) + (u32)(z * z)) << 12) >> 12;
    scaledZ = z * dist / length;
    scaledX = x * dist / length;
    radius = csqrt(((u32)(scaledX * scaledX) + (u32)(scaledZ * scaledZ)) << 12) >> 12;
    i = 0;
    do {
        s32 sign = (i & 1) ? 1 : -1;
        s32 step = sign * (i / 2);
        s32 sample = angle + step * 113;
        s32 sampleZ;

        i++;
        candidate[GRID_X] = ((radius * rcos(sample)) >> 12) + emtStage.centerX;
        sampleZ = ((radius * rsin(sample)) >> 12) + (u16)emtStage.centerZ;
        candidate[GRID_X] += 70;
        candidate[GRID_Z] = sampleZ + 70;
    } while (emtFindFreePosProc(candidate) != 1 && i != 36);

    pos->x = candidate[GRID_X] - 70;
    pos->z = candidate[GRID_Z] - 70;
    return;

useDirection: {
        const emtPosition_t *dir = &emtDirVecTable[(emtStage.direction + 2) & 3];
        z = dir->z;
        x = dir->x;
        goto compute;
    }
}
#else
INCLUDE_ASM(emtFindFreePos);
#endif

INCLUDE_ASM(emtGetCirclePos);
INCLUDE_ASM(emtGetStageOffset);
INCLUDE_ASM(emtAddDirOffset);
INCLUDE_ASM(emtGetStageCenter);
INCLUDE_ASM(emtGetStageDir);
INCLUDE_ASM(emtConvertDir);
INCLUDE_ASM(func_0897DDE8);
INCLUDE_ASM(func_0897DE28);
INCLUDE_ASM(emtCreateSpotModels);
INCLUDE_ASM(emtUpdateSpotModels);
INCLUDE_ASM(emtFreeSpotModels);
INCLUDE_ASM(emtGetStagePos);
INCLUDE_ASM(emtFreeSpots);

#ifdef NON_MATCHING
/* Coordinate register allocation and load order differ (21 words); control flow and size match. */
void emtSetStageMatrix(emtStageMatrix_t *mat, s8 dir, s16 x, s16 z)
{
    emtSetStageMatrixImpl(x, z, mat, dir);
}
#else
INCLUDE_ASM(emtSetStageMatrix);
#endif

#ifdef NON_MATCHING
/* Different intermediate matrix base and coordinate register allocation (14 aligned words). */
void emtSetFSpot(s32 idx, s16 x, s16 z, s16 model, s16 r, s16 g, s16 b, s16 frames)
{
    emtStage_t *stage = &emtStage;
    s32 slotOffset = idx * (s32)sizeof(emtFSpot_t);
    u8 *slotBase = (u8 *)stage + slotOffset;
    emtFSpot_t *spot = (emtFSpot_t *)(slotBase + __builtin_offsetof(emtStage_t, fieldSpots));
    emtStageMatrix_t *transform;
    MATRIX *matrix;
    s16 centerX, centerZ;
    s16 dx = x;
    s16 dz = z;
    s32 green = g;
    s32 blue = b;
    s32 time = frames;
    s32 *translation;

    if (spot->flags & 1) {
        return;
    }
    transform = &stage->fieldSpots[idx].transform;
    matrix = &transform->matrix;
    translation = matrix->t;
    spot->flags |= 1;
    transform->basis[0] = 4096;
    transform->basis[2] = 4096;
    transform->basis[4] = 4096;
    transform->basis[1] = 0;
    transform->basis[3] = 0;
    matrix->t[0] = 0;
    translation[1] = 0;
    translation[2] = 0;
    SetRotMatrixY(((emtStage.direction + 2) & 3) << 10, matrix);
    centerX = stage->centerX;
    centerZ = stage->centerZ;
    switch (emtStage.direction) {
    case 0:
        centerZ = (s16)(dz + centerZ);
        centerX = (s16)(dx + centerX);
        break;
    case 1:
        centerZ = (s16)(centerZ - dx);
        centerX = (s16)(centerX - dz);
        break;
    case 2:
        centerZ = (s16)(centerZ - dz);
        centerX = (s16)(centerX - dx);
        break;
    case 3:
        centerZ = (s16)(dx + centerZ);
        centerX = (s16)(dz + centerX);
        break;
    }
    matrix->t[0] = centerX * 8;
    matrix->t[2] = -(centerZ * 8);
    matrix->t[1] = 0;
    emtStage.fieldSpots[idx].effect = comAddSpotEffect(model * 8, r, green, blue, matrix, time);
}
#else
INCLUDE_ASM(emtSetFSpot);
#endif

#ifdef NON_MATCHING
/* 41 words differ: entry and dispatch register allocation, matrix and parameter store schedule */
void emtSetESpot(s16 kind, s16 x, s16 z, s16 p6, s16 p8, s16 frames)
{
    emtSpot_t *spot = &emtSpot;
    union emtSpotMatrixView_tag *matrix = &D_08CFCABC;

    if (spot->flags & 1) {
        return;
    }
    spot->flags |= 1;
    spot->kind = kind;
    spot->p6 = p6;
    spot->p8 = p8;
    spot->frames = frames;
    D_08CFCABC.words[0] = 4096;
    matrix->words[1] = 0;
    matrix->words[2] = 4096;
    D_08CFCAC8[0] = 0;
    matrix->words[4] = 4096;
    spot->matrix.t[0] = 0;
    spot->matrix.t[1] = 0;
    spot->matrix.t[2] = 0;
    SetRotMatrixY(((emtStage.direction + 2) & 3) << 10, &matrix->matrix);
    emtPlaceESpot(x, z, spot);
}
#else
INCLUDE_ASM(emtSetESpot);
#endif

void emtResetCameraSpeed(void)
{
    emtCameraSpeed = 1;
}

INCLUDE_ASM(emtMoveCamera);

s32 emtSetCameraSpeed(s32 speed)
{
    s32 old = emtCameraSpeed;

    emtCameraSpeed = speed;
    return old;
}

INCLUDE_ASM(emtGetItemParam);

void emtGetItemParamNop(void)
{
}

s32 emtGetItemParamRet0(void)
{
    return 0;
}

void emtFindPartyCasePreNop(void)
{
}

INCLUDE_ASM(emtFindPartyCase);
