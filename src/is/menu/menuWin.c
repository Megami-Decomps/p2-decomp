#include "common.h"
#include "lib/sceGiq/sceGiq.h"
#include "menu/menuWin.h"
#include "section/bss_0001.h"
#include "system/sysMain.h"

INCLUDE_ASM(datGetName);

#ifdef NON_MATCHING
/* 66 of 66 words differ: frame 48 vs ours 64: retail loop uses count s18=end-first and first+count compare, 7 saved regs; i != end form uses 8 */
void drawLoadPictureRangeById(u16 id, s32 a2, s32 first, s32 end, s32 base)
{
    s32 slot;
    s32 i;
    u32 *buf;
    u32 size[3];

    do {
        sysWaitFrame(0);
    } while (fileUpdateLoadByIdAlloc(id, (void **)&buf, size, 0, a2) != 1);
    slot = first + base;
    if (first < end) {
        i = first;
        do {
            sysWaitFrame(0);
            drawFreePicture(slot);
            drawLoadPictureFile(buf, slot++, i++);
        } while (i != end);
    }
    fileFreeBuf(buf);
}
#else
INCLUDE_ASM(drawLoadPictureRangeById);
#endif

#ifdef NON_MATCHING
/* 49 of 54 words differ: retail has null-result exit as trailing block (beqz in delay with lw ra); ours emits exit inline; if(result)/return NULL tried */
u8 *drawLoadPictureRangeByIdDraw(s32 index)
{
    u8 *result;
    sceGiqImage_t *palette;
    char *clut;
    u32 *dst;
    u32 *src;
    s32 n;

    result = (u8 *)drawGetPictureEntry(index);
    if (result != NULL) {
        palette = sceGiqPictureGetPalette((sceGiqPicture_t *)result);
        sceGiqImageGetWidth(palette, 0);
        sceGiqImageGetHeight(palette, 0);
        clut = sysMemZalloc(0x800);
        src = (u32 *)sceGiqPictureGetPalettePixels((sceGiqPicture_t *)drawGetPictureEntry(index), 0, 0);
        dst = (u32 *)clut;
        n = 256;
        do {
            n--;
            *dst = *src;
            dst[256] = (*src++ & 0xFF000000) | 0xFFFFFF;
            dst++;
        } while (n);
        return drawSetPictureClut(index, (s32)clut, 256, 2);
    }
    return NULL;
}
#else
INCLUDE_ASM(drawLoadPictureRangeByIdDraw);
#endif

void sysGameInitLoad(void)
{
  drawLoadPictureRangeById(0xE, 1184960, 0, 51, 6);
  drawLoadPictureRangeById(8, 324672, 0, 43, 58);
  drawLoadPictureRangeById(4, 582384, 0, 33, 102);
  drawLoadPictureRangeById(0xB, 46272, 0, 10, 136);
  drawLoadPictureRangeById(7, 145424, 0, 47, 147);
  drawLoadPictureRangeById(0x11, 3760, 0, 4, 195);
  drawLoadPictureRangeById(0xF, 23856, 0, 14, 200);
  drawLoadPictureRangeById(5, 69376, 0, 3, 215);
  drawLoadPictureRangeById(2, 207072, 0, 21, 219);
  drawLoadPictureRangeByIdDraw(94);
  drawLoadPictureRangeByIdDraw(95);
  drawLoadPictureRangeByIdDraw(96);
  drawLoadPictureRangeByIdDraw(97);
  drawLoadPictureRangeByIdDraw(98);
  drawLoadPictureRangeByIdDraw(99);
}

INCLUDE_ASM(menuResetWork);
INCLUDE_ASM(menuGetWin);
INCLUDE_ASM(menuGetWinUpdate);
