#include "common.h"
#include "gte/gteRotMatrix.h"

INCLUDE_ASM(gteSinCos);
INCLUDE_ASM(gteRotMatrixOrder);

u16 *RotMatrixZYX(s16 *p0, u16 *p1)
{
    gteRotMatrixOrder(8, p0, p1);
    return p1;
}

u16 *RotMatrixZXY(s16 *p0, u16 *p1)
{
    gteRotMatrixOrder(7, p0, p1);
    return p1;
}

u16 *RotMatrixYZX(s16 *p0, u16 *p1)
{
    gteRotMatrixOrder(6, p0, p1);
    return p1;
}

u16 *RotMatrixYXZ(s16 *p0, u16 *p1)
{
    gteRotMatrixOrder(5, p0, p1);
    return p1;
}

u16 *RotMatrixXZY(s16 *p0, u16 *p1)
{
    gteRotMatrixOrder(4, p0, p1);
    return p1;
}

u16 *RotMatrix(s16 *p0, u16 *p1)
{
    gteRotMatrixOrder(3, p0, p1);
    return p1;
}

s32 *RotMatrixZ(s32 p0, s32 *p1)
{
    gteSinCos(2, p0, p1);
    return p1;
}

s32 *RotMatrixY(s32 p0, s32 *p1)
{
    gteSinCos(1, p0, p1);
    return p1;
}

INCLUDE_ASM(RotMatrixX);
