#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlOrder.h"
#include "battle/btlPersona.h"
#include "battle/btlPreload.h"
#include "battle/btlProject.h"
#include "battle/frmForm.h"
#include "casino/bngBingo.h"
#include "dungeon/cmbMap.h"
#include "effect/efcField01.h"
#include "effect/efcGry.h"
#include "effect/efcHolyArk.h"
#include "effect/efcHolySword.h"
#include "effect/efcOhm.h"
#include "effect/efcSealsRaid.h"
#include "event/evtModelList.h"
#include "event/evtTkEffect.h"
#include "field/fldQuest.h"
#include "gte/gteMatrix.h"
#include "lib/libc/libc.h"
#include "menu/menuCommon.h"
#include "section/bss_0001.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"

static inline evtTkEffectNode_t *evtTkEffectFindNode(evtTkEffectNode_t *node, s16 id)
{
    for (; node != NULL; node = node->next) {
        if (node->id == id)
            return node;
    }
    return NULL;
}

void evtTkEffectPoolInit(evtTkEffectPool_t *a1)
{
    evtTkEffectNode_t *freeNodes;

    evtTkEffectPoolArg = a1;
    evtTkEffectPool = a1;
    freeNodes = evtPoolInit(a1->nodes, 0x300, 24);
    a1->valueJ = -1;
    a1->pool = freeNodes;
    a1->valueD = 320;
    a1->valueE = 256;
    a1->valueG = 490;
    a1->valueI = a1->bufI;
    a1->valueH = a1->bufH;
    a1->tail = &a1->sentinel;
    a1->valueF = 0;
    a1->head = NULL;
}

#ifdef NON_MATCHING
/* 73 real diffs: animation block placement, saved registers, and projection store scheduling */
void evtDrawTkEffects(void)
{
    evtTkEffectPool_t *pool = evtTkEffectPool;
    s16 scale = dbgCameraMode.fldCameraUpdateValueB;
    evtTkEffectNode_t *prev = &pool->sentinel;
    evtTkEffectNode_t *cur;
    s32 flag;
    s32 otz;
    s16 xy[2];

    for (cur = pool->head; cur != NULL; prev = cur, cur = cur->next) {
        sprObj_t *sprites = fldCharaSprPool->obj;
        sprObj_t *obj = &sprites[cur->sprIndex];
        s32 prio;
        u16 x, y;
        evtTkEffectNode_t *node;

        gteRtpsMapClip(cur->x, cur->y, cur->z);
        gte_stsxy(xy);
        gte_stflg(&flag);
        gte_stszotz(&otz);
        prio = otz * 4 - 8;
        x = xy[0];
        y = xy[1];
        obj->x = x;
        obj->y = y;
        obj->prio = prio;
        obj->scale = scale;
        otz = prio;
        node = cur;
        if (obj->frame >= obj->sprAnimEntry->frameCount - 1)
            goto animationEnded;

    checkFlags:
        if (node->flags & 2) {
            *node->owner = 3;
            sprObjFree(cur->sprIndex);
            evtPoolFree(&cur, &pool->tail, &pool->pool, prev, sizeof(evtTkEffectNode_t));
        }
        continue;

    animationEnded:
        if (node->state == 0) {
            node->flags |= 2;
        } else if (node->state == 1) {
            obj->sprAnimEntryIndex = -1;
            sprObjSetAnim(cur->sprIndex, 0, otz);
        }
        node = cur;
        goto checkFlags;
    }
}
#else
INCLUDE_ASM(evtDrawTkEffects);
#endif

INCLUDE_ASM(evtTkEffectFind);

INCLUDE_DATA(evtTkEffectFileOffsetTable);

s32 evtTkEffectLoadFile(evtTkEffectLoadFileWorkB_t *a1, evtTkEffectLoadFileWork_t *a2)
{
    evtTkEffectPool_t *pool;
    u16 *clut;
    void *tex;
    char *gim;
    size_t size[4];
    s32 index = (s16)a1->state - 1;

    pool = evtTkEffectPool;
    switch (index) {
    case 0: {
        void *dst = pool->valueI;
        a2->data = dst;
        memcpy(dst, fileBnpGetEntry(0), fileBnpGetEntrySize(0));
        fileBnpFreeEntry(0);
        break;
    }
    case 1: {
        void *dst = pool->valueH;
        a2->data = dst;
        memcpy(dst, fileBnpGetEntry(1), fileBnpGetEntrySize(1));
        fileBnpFreeEntry(1);
        break;
    }
    case 2:
        fileBnpFreeEntry(2);
        break;
    case 3:
        fileBnpFreeEntry(3);
        break;
    case 4:
        a2->state = ((u32)pool->valueE << 16) | (u16)pool->valueD;
        break;
    case 5:
        a2->state = ((u32)pool->valueG << 16) | pool->valueF;
        tex = fileBnpGetEntry(4);
        clut = fileBnpGetEntry(5);
        gim = sysCreateGimAlloc(tex, 0x100, 0x100, clut, 256, 1, size);
        drawLoadPicture(16 * (pool->valueE / 256) + pool->valueD / 64 + 242, gim, size[0]);
        sysMemFree(gim);
        fileBnpFreeEntry(4);
        fileBnpFreeEntry(5);
        break;
    default:
        return 0;
    }
    return 0;
}

INCLUDE_DATA(evtTkEffectBnpTable);
INCLUDE_DATA(evtTkEffectBnpTable_47);
INCLUDE_DATA(evtTkEffectBnpTable_46);
INCLUDE_DATA(evtTkEffectBnpTable_45);
INCLUDE_DATA(evtTkEffectBnpTable_44);
INCLUDE_DATA(evtTkEffectBnpTable_43);
INCLUDE_DATA(evtTkEffectBnpTable_42);
INCLUDE_DATA(evtTkEffectBnpTable_41);
INCLUDE_DATA(evtTkEffectBnpTable_40);
INCLUDE_DATA(evtTkEffectBnpTable_39);
INCLUDE_DATA(evtTkEffectBnpTable_38);
INCLUDE_DATA(evtTkEffectBnpTable_37);
INCLUDE_DATA(evtTkEffectBnpTable_36);
INCLUDE_DATA(evtTkEffectBnpTable_35);
INCLUDE_DATA(evtTkEffectBnpTable_34);
INCLUDE_DATA(evtTkEffectBnpTable_33);
INCLUDE_DATA(evtTkEffectBnpTable_32);
INCLUDE_DATA(evtTkEffectBnpTable_31);
INCLUDE_DATA(evtTkEffectBnpTable_30);
INCLUDE_DATA(evtTkEffectBnpTable_29);
INCLUDE_DATA(evtTkEffectBnpTable_28);
INCLUDE_DATA(evtTkEffectBnpTable_27);
INCLUDE_DATA(evtTkEffectBnpTable_26);
INCLUDE_DATA(evtTkEffectBnpTable_25);
INCLUDE_DATA(evtTkEffectBnpTable_24);
INCLUDE_DATA(evtTkEffectBnpTable_23);
INCLUDE_DATA(evtTkEffectBnpTable_22);
INCLUDE_DATA(evtTkEffectBnpTable_21);
INCLUDE_DATA(evtTkEffectBnpTable_20);
INCLUDE_DATA(evtTkEffectBnpTable_19);
INCLUDE_DATA(evtTkEffectBnpTable_18);
INCLUDE_DATA(evtTkEffectBnpTable_17);
INCLUDE_DATA(evtTkEffectBnpTable_16);
INCLUDE_DATA(evtTkEffectBnpTable_15);
INCLUDE_DATA(evtTkEffectBnpTable_14);
INCLUDE_DATA(evtTkEffectBnpTable_13);
INCLUDE_DATA(evtTkEffectBnpTable_12);
INCLUDE_DATA(evtTkEffectBnpTable_11);
INCLUDE_DATA(evtTkEffectBnpTable_10);
INCLUDE_DATA(evtTkEffectBnpTable_9);
INCLUDE_DATA(evtTkEffectBnpTable_8);
INCLUDE_DATA(evtTkEffectBnpTable_7);
INCLUDE_DATA(evtTkEffectBnpTable_6);
INCLUDE_DATA(evtTkEffectBnpTable_5);
INCLUDE_DATA(evtTkEffectBnpTable_4);
INCLUDE_DATA(evtTkEffectBnpTable_3);
INCLUDE_DATA(evtTkEffectBnpTable_2);
INCLUDE_DATA(evtTkEffectBnpTable_1);
INCLUDE_DATA(evtTkEffectBnpTable_0);

INCLUDE_ASM(evtTkEffectStartLoad);

evtTkEffectNode_t *evtTkEffectStart(s32 id, s16 x, s16 y, s16 z, s32 state, u8 *owner)
{
    evtTkEffectPool_t *pool = evtTkEffectPool;
    evtTkEffectNode_t *node;
    evtTkEffectNode_t **tail = &pool->tail;
    sprPool_t *sprites;
    s32 texX, texY, slot;
    s16 *anim;
    s32 shortId = (s16)id;

    node = evtTkEffectFindNode(pool->head, shortId);
    if (node != NULL) {
        *node->owner = 3;
        *owner = 2;
        node->owner = owner;
        node->x = x;
        node->y = y;
        node->z = z;
        node->state = state;
        node->flags = 0;
        return node;
    }

    node = *tail;
    node->next = evtPoolAlloc(1, &pool->pool, sizeof(*node));
    *tail = (*tail)->next;
    (*tail)->next = NULL;
    node = *tail;
    node->state = state;
    node->y = y;
    (*tail)->flags = 0;
    node->z = z;
    node->id = shortId;
    node->x = x;
    *owner = 2;
    node = *tail;
    anim = pool->valueI;
    node->owner = owner;
    node->sprIndex = cmbCreateSprObj(&pool->spritePos, &pool->spriteAttr, anim, pool->valueH);
    node = *tail;
    texY = pool->valueE;
    texX = pool->valueD;
    slot = texY / 256 * 16 + texX / 64 + 242;
    sprites = fldCharaSprPool;
    sprites->obj[node->sprIndex].slot = slot;
    sprites->obj[node->sprIndex].x = 512;
    sprites->obj[node->sprIndex].y = 0;
    sprObjSetAnim(node->sprIndex, 0, 0);
    return *tail;
}

INCLUDE_ASM(evtTkEffectStop);

INCLUDE_DATA(evtTkEffectLoadFlagB);
INCLUDE_DATA(evtTkEffectPoolArg);
INCLUDE_DATA(evtTkEffectPool);

void evtTkEffectLoad(s32 index, u8 *a2)
{
    u32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s16 *v7;

    v2 = evtTkEffectBuf[index][1];
    v3 = evtTkEffectFileOffsetTable[2 * index];
    v4 = v2 + 2047;
    v5 = v2 + 4094;
    if (v4 < 0) {
        v4 = v5;
    }
    evtTkEffectPool->valueJ = index;
    evtTkEffectLoadFlagB[3] = 6;
    evtTkEffectLoadFlagB[2] = v4 >> 11;
    evtTkEffectLoadFlagB[1] = 0;
    evtTkEffectLoadFlagB[0] = 0;
    v7 = evtTkEffectBnpTable[index];
    fileBnpStartLoadAt(18, v7, evtTkEffectLoadFile, v3 / 2048);
    fileBnpLoadWait();
    *a2 = 3;
}

INCLUDE_ASM(evtTkEffectCreate);

sysGameRec_t *fldGetMemberRec(s16 a1)
{
    sysGameRec_t *rec;
    s32 i;

    rec = fldLocation.btlMemberRecTable;
    for (i = 0; i < 6; i++) {
        if (rec->id == a1) {
            return rec;
        }
        rec++;
    }
    return NULL;
}
