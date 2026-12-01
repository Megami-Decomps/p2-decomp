#include "common.h"
#include "gte/gteRotMatrix.h"

INCLUDE_ASM(gteSinCos);

#ifdef NON_MATCHING
/* 1 of 449 words differ: retest */
void gteRotMatrixOrder(s32 p0, s16 *p1, MATRIX *out)
{
    MATRIX x, y, z, tmp;
    s32 r, c, k, sum;

    x.m[0][0] = 4096;
    x.m[0][1] = 0;
    x.m[0][2] = 0;
    x.m[1][0] = 0;
    x.m[1][1] = 4096;
    x.m[1][2] = 0;
    x.m[2][0] = 0;
    x.m[2][1] = 0;
    x.m[2][2] = 4096;
    y.m[0][0] = 4096;
    y.m[0][1] = 0;
    y.m[0][2] = 0;
    y.m[1][0] = 0;
    y.m[1][1] = 4096;
    y.m[1][2] = 0;
    y.m[2][0] = 0;
    y.m[2][1] = 0;
    y.m[2][2] = 4096;
    z.m[0][0] = 4096;
    z.m[0][1] = 0;
    z.m[0][2] = 0;
    z.m[1][0] = 0;
    z.m[1][1] = 4096;
    z.m[1][2] = 0;
    z.m[2][0] = 0;
    z.m[2][1] = 0;
    z.m[2][2] = 4096;
    tmp.m[0][0] = 4096;
    tmp.m[0][1] = 0;
    tmp.m[0][2] = 0;
    tmp.m[1][0] = 0;
    tmp.m[1][1] = 4096;
    tmp.m[1][2] = 0;
    tmp.m[2][0] = 0;
    tmp.m[2][1] = 0;
    tmp.m[2][2] = 4096;
    gteSinCos(0, p1[0], &x);
    gteSinCos(1, p1[1], &y);
    gteSinCos(2, p1[2], &z);
    switch (p0) {
    case 3:
        for (r = 0; r < 3; r++) {
            for (c = 0; c < 3; c++) {
                sum = 0;
                for (k = 0; k < 3; k++)
                    sum += x.m[r][k] * y.m[k][c];
                tmp.m[r][c] = sum >> 12;
            }
        }
        for (r = 0; r < 3; r++) {
            for (c = 0; c < 3; c++) {
                sum = 0;
                for (k = 0; k < 3; k++)
                    sum += tmp.m[r][k] * z.m[k][c];
                out->m[r][c] = sum >> 12;
            }
        }
        break;
    case 4:
        for (r = 0; r < 3; r++) {
            for (c = 0; c < 3; c++) {
                sum = 0;
                for (k = 0; k < 3; k++)
                    sum += x.m[r][k] * z.m[k][c];
                tmp.m[r][c] = sum >> 12;
            }
        }
        for (r = 0; r < 3; r++) {
            for (c = 0; c < 3; c++) {
                sum = 0;
                for (k = 0; k < 3; k++)
                    sum += tmp.m[r][k] * y.m[k][c];
                out->m[r][c] = sum >> 12;
            }
        }
        break;
    case 5:
        for (r = 0; r < 3; r++) {
            for (c = 0; c < 3; c++) {
                sum = 0;
                for (k = 0; k < 3; k++)
                    sum += y.m[r][k] * x.m[k][c];
                tmp.m[r][c] = sum >> 12;
            }
        }
        for (r = 0; r < 3; r++) {
            for (c = 0; c < 3; c++) {
                sum = 0;
                for (k = 0; k < 3; k++)
                    sum += tmp.m[r][k] * z.m[k][c];
                out->m[r][c] = sum >> 12;
            }
        }
        break;
    case 6:
        for (r = 0; r < 3; r++) {
            for (c = 0; c < 3; c++) {
                sum = 0;
                for (k = 0; k < 3; k++)
                    sum += y.m[r][k] * z.m[k][c];
                tmp.m[r][c] = sum >> 12;
            }
        }
        for (r = 0; r < 3; r++) {
            for (c = 0; c < 3; c++) {
                sum = 0;
                for (k = 0; k < 3; k++)
                    sum += tmp.m[r][k] * x.m[k][c];
                out->m[r][c] = sum >> 12;
            }
        }
        break;
    case 7:
        for (r = 0; r < 3; r++) {
            for (c = 0; c < 3; c++) {
                sum = 0;
                for (k = 0; k < 3; k++)
                    sum += z.m[r][k] * x.m[k][c];
                tmp.m[r][c] = sum >> 12;
            }
        }
        for (r = 0; r < 3; r++) {
            for (c = 0; c < 3; c++) {
                sum = 0;
                for (k = 0; k < 3; k++)
                    sum += tmp.m[r][k] * y.m[k][c];
                out->m[r][c] = sum >> 12;
            }
        }
        break;
    case 8:
        for (r = 0; r < 3; r++) {
            for (c = 0; c < 3; c++) {
                sum = 0;
                for (k = 0; k < 3; k++)
                    sum += z.m[r][k] * y.m[k][c];
                tmp.m[r][c] = sum >> 12;
            }
        }
        for (r = 0; r < 3; r++) {
            for (c = 0; c < 3; c++) {
                sum = 0;
                for (k = 0; k < 3; k++)
                    sum += tmp.m[r][k] * x.m[k][c];
                out->m[r][c] = sum >> 12;
            }
        }
        break;
    }
}
#else
INCLUDE_ASM(gteRotMatrixOrder);
#endif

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

s32 *RotMatrixX(s32 p0, s32 *p1)
{
    gteSinCos(0, p0, p1);
    return p1;
}
