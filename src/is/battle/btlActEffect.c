#include "common.h"
#include "battle/btlActEffect.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "casino/bjBlackjack.h"
#include "casino/bngBingo.h"
#include "contact/emtEmotion.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "field/fldQuest.h"
#include "field/mapRoom.h"
#include "menu/mmpAnalyzeMember.h"
#include "sound/sndControl.h"
#include "title/ttlScreen.h"

#ifdef NON_MATCHING
/* Free-slot scan and store scheduling (14 aligned diffs) */
s32 btlStartActEffectNopProc(void *const *buffers, s16 radius, s16 *parts, s16 *texture,
    const MATRIX *matrix, s32 flags)
{
    struct {
        union {
            u32 word;
            u8 bytes[4];
        } edges;
        efcStripPoint_t points[5];
    } profile;
    efcWorkPool_t *pool = efcWorkPool;
    efcInitWorkPoolWorkB_t *effect;
    s16 negative;
    s32 count;
    s32 i, result;
    s32 j;
    u16 part0, part1, part2;
    void *buffer0, *buffer1;

    profile.edges.word = lit_InitFuncIs08969174_08c00644;
    negative = -radius;
    count = pool->effectCount;
    profile.points[0].x = 0;
    profile.points[0].y = 0;
    profile.points[1].x = negative;
    profile.points[1].y = 0;
    profile.points[2].x = radius;
    profile.points[2].y = 0;
    profile.points[3].x = 0;
    profile.points[3].y = negative;
    profile.points[4].x = 0;
    profile.points[4].y = radius;

    effect = pool->effects;
    if (__builtin_expect(count <= 0, 0)) {
        goto full;
    }
    i = 0;
    efcInitWorkPoolWorkB_t *next = effect + 1;
    efcInitWorkPoolWorkB_t *probe = next;
    u32 used;
    if (__builtin_expect((effect->flags & 2) == 0, 0)) {
        goto init;
    }
scan:
    ++i;
    effect = next;
    if (i == count) {
        goto scanned;
    }
    ++next;
    used = ((u32)probe->flags >> 1) & 1;
    ++probe;
    if (used) {
        goto scan;
    }
scanned:
    if (i >= count) {
        goto full;
    }
init:
    effect->scale = 4096;
    effect->valueG = 0;
    part0 = parts[0];
    buffer0 = buffers[0];
    effect->flags = flags | 0xA;
    effect->valueB = part0;
    part1 = parts[1];
    effect->drawBuffers[0] = buffer0;
    effect->buf = part1;
    part2 = parts[2];
    buffer1 = buffers[1];
    effect->stripMatrix = matrix;
    effect->drawBuffers[1] = buffer1;
    effect->valueC = part2;
    effect->valueD = 0;
    effect->bufC = NULL;

    j = 0;
    do {
        effect->valueD += (u16)parts[j];
    } while (++j != 3);
    effect->valueE = 5;
    for (j = 0; j < 5; j++) {
        effect->stripPoints[j] = profile.points[j];
    }
    effect->valueF = 4;
    {
        const u8 *edge = profile.edges.bytes;
        const u8 *end = edge + sizeof(profile.edges.bytes);

        j = 0;
        do {
            effect->stripEdges[j++] = *edge++;
        } while (edge != end);
    }
    result = i;
    if (texture != NULL) {
        effect->valueH = texture[0];
        effect->flags |= 4;
        effect->flags3 = texture[1];
        effect->valueI = texture[2];
        effect->valueJ = texture[3];
        effect->valueK = texture[4];
        effect->valueL = texture[5];
    }
    return result;
full:
    return -1;
}
#else
INCLUDE_ASM(btlStartActEffectNopProc);
#endif

INCLUDE_ASM(btlStartActEffectNopProcB);

void btlStartActEffectNop(void)
{
}
