#include "common.h"
#include "font/fontStrWidth.h"
#include "lib/crt/crt0.h"
#include "lib/sceGu/sceGuSetCallback2.h"
#include "movie/movPlayer.h"

INCLUDE_ASM(fontSetColorCode);
INCLUDE_ASM(fontSetColorCodeCalc);
INCLUDE_ASM(fontGetStrWidth);

#ifdef NON_MATCHING
/* 33 of 35 words differ: loop rotation: retail counter starts 1 and keeps saveCodeMapTable lui inside loop; tried for/index, for/ptr, while, Hex-Rays do-while; best while form */
s32 fontGetEventStrWidth(u16 *a1, s16 a2, s32 a3)
{
    u16 *p = a1;
    s32 width = 0;
    s32 i = 0;
    s32 c;
    s16 code;
    s32 w;

    while (i < a3 && (c = *p) != a2) {
        if (!(c & 0x1000)) {
            code = saveCodeMapTable[c];
            w = 17;
            if (code == -32448)
                w = 14;
            else if ((u16)(code + 192) >= 0x22)
                w = 14;
            width += w;
        }
        p++;
        i++;
    }
    return width;
}
#else
INCLUDE_ASM(fontGetEventStrWidth);
#endif

INCLUDE_ASM(fontGetEventStrWidthDraw);
