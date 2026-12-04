#include "common.h"
#include "battle/btlCmdMenu.h"
#include "battle/btlEffectCalc.h"
#include "battle/btlOrder.h"
#include "battle/btlProject.h"
#include "event/eflwBranchFunc.h"
#include "event/evtModel.h"
#include "section/bss_0001.h"
#include "system/sysMain.h"

INCLUDE_ASM(btlPlayColorFadeEnd);
INCLUDE_ASM(eflwBranchFuncTableDrawId0);

#ifdef NON_MATCHING
/* scratch address materialization, quad stores and scaling schedule (25 aligned differences) */
void eflwBranchFuncTableDrawId1(void)
{
    GuVertexCV16 vertices[4];
    eflwBranchFadePrim_t *packet;
    s32 r, g;
    s32 width = 480, height = 272;
    u32 red, alpha, green;
    s32 tint;

    btlSetCmdWindowCursorNopBSet();
    packet = &eflwBranchFuncTableDrawId0ValueB;
    red = 0x1668;
    green = 0x468;
    tint = -0x7E8;
    alpha = 0x17E8;
    do {
        u32 color;
        s32 amount;
        u8 redEdge, greenEdge;
        s32 redBase, greenBase;

        btlGetScratchBufSetC(&packet->scratch);
        btlGetScratchBufNopESet(packet, 1);
        amount = tint > 0 ? tint : 0;
        g = (amount * 1504) >> 16;
        r = (amount * 7648) >> 16;
        color = (u8)r | ((u32)(u8)g << 8);
        redEdge = (red >> 12) & 255;
        packet->quad.r2 = redEdge;
        color |= ((alpha >> 12) & 255) << 24;
        packet->quad.r3 = redEdge;
        packet->quad.x1 = 320;
        packet->quad.y2 = 240;
        greenEdge = (green >> 12) & 255;
        packet->quad.x3 = 320;
        redBase = r & 255;
        packet->quad.y3 = 240;
        greenBase = g & 255;
        packet->quad.g3 = greenEdge;
        red += 0x1668;
        green += 0x468;
        tint += 24;
        alpha += 0x17E8;
        packet->quad.r1 = redBase;
        packet->quad.g1 = greenBase;
        packet->quad.g2 = greenEdge;
        packet->quad.r0 = redBase;
        packet->quad.g0 = greenBase;
        vertices[0].color = color;
        vertices[1].color = color;
        vertices[2].color = color;
        vertices[3].color = color;
        packet->quad.b2 = 0;
        packet->quad.b3 = 0;
        packet->quad.b0 = 0;
        packet->quad.b1 = 0;
        packet->quad.x0 = 0;
        packet->quad.y0 = 0;
        packet->quad.y1 = 0;
        packet->quad.x2 = 0;
        vertices[0].x = 0;
        vertices[0].y = 0;
        vertices[1].x = width;
        vertices[1].y = 0;
        vertices[2].x = 0;
        vertices[2].y = height;
        vertices[3].x = width;
        vertices[3].y = height;
        vertices[3].z = 0;
        vertices[2].z = 0;
        vertices[1].z = 0;
        vertices[0].z = 0;
        drawCmdCreatePolyG4(drawFadeLayer, vertices);
        sysWaitFrame(0);
    } while (red != 0xEF778);
    btlPlayColorFadeEnd(r, g, 0);
}
#else
INCLUDE_ASM(eflwBranchFuncTableDrawId1);
#endif
