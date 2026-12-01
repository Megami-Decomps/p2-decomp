#include "common.h"
#include "lib/sceGu/sceGuSetCallback2.h"
#include "title/ttlMessageDraw.h"

s16 ttlMessageDrawCalc(s16 code)
{
    s16 width;

    if (code == -32448)
        width = 14;
    else if ((u16)(code + 192) < 0x22)
        width = 17;
    else
        width = 14;
    return width;
}
