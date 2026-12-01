#include "common.h"
#include "font/fontStrWidth.h"
#include "lib/crt/crt0.h"
#include "lib/sceGu/sceGuSetCallback2.h"
#include "movie/movPlayer.h"
#include "section/bss_0001.h"

#ifdef NON_MATCHING
/* 77 of 78 words differ: correct C switch; retail jump table lit_Jtbl only matches in a data unit, default returns 0 */
u32 fontSetColorCode(s16 a1, u32 *a2)
{
    u32 rgb;
    u32 result;

    switch (a1) {
    case -224:
    case -223:
    case -211:
    case -210:
    case -209:
    case -208:
    case -207:
    case -206:
    case -205:
    case -204:
    case -203:
    case -202:
        rgb = 0xFFFFFF;
        break;
    case -222:
    case -213:
        rgb = 0xFF99;
        break;
    case -221:
        rgb = 0xFFFF;
        break;
    case -220:
        rgb = 0xFFFF32;
        break;
    case -219:
        rgb = 0x5C0DFF;
        break;
    case -218:
        rgb = 0xE6E6E6;
        break;
    case -217:
        rgb = 0x27E072;
        break;
    case -216:
        rgb = 0;
        break;
    case -215:
        rgb = 0xFF8419;
        break;
    case -214:
        rgb = 0xFF52FF;
        break;
    case -212:
        rgb = 0x157B35;
        break;
    default:
        return 0;
    }
    result = (*a2 & 0xFF000000) | rgb;
    *a2 = result;
    return result;
}
#else
INCLUDE_ASM(fontSetColorCode);
#endif

INCLUDE_ASM(fontSetColorCodeCalc);

#ifdef NON_MATCHING
/* 117 of 134 words differ: 107 of 134 words: block layout differs (retail duplicates the loop head and the 14/17 width tail); tried for and while(c != a2) loops */
s32 fontGetStrWidth(char *a1, s16 a2, s32 a3)
{
    s32 max = -1;
    s32 width;
    s32 i;
    s16 c;

    if (a3 <= 0) {
        return max;
    }
    width = 0;
    i = 0;
    while ((c = (a1[0] << 8) + (u8)a1[1]) != a2) {
        if ((u16)(c + 0xC0) < 0x22) {
            a1 += 2;
            width += 17;
        } else if ((u16)(c + 0xF0) < 3) {
            if (c == -239) {
                width += fontGetStrWidth((char *)sysGameWork.heroFirstName, -1, 255);
            } else if (c == -238) {
                width += fontGetStrWidth((char *)sysGameWork.heroLastName, -1, 255);
            } else if (c == -240) {
                width += fontGetStrWidth((char *)sysGameWork.heroNickname, -1, 255);
            }
            a1 += 2;
        } else if ((u16)(c + 0xFD) < 2) {
            if (max < width) {
                max = width;
            }
            a1 += 2;
            width = 0;
        } else {
            if ((u16)(c + 0xE0) < 0x17) {
                a1 += 2;
            }
            a1 += 2;
            if (c == -0x7EC0 || (u16)(c + 0xC0) >= 0x22) {
                width += 14;
            } else {
                width += 17;
            }
        }
        if (++i == a3) {
            return max;
        }
    }
    if (max < width) {
        max = width;
    }
    return max;
}
#else
INCLUDE_ASM(fontGetStrWidth);
#endif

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
