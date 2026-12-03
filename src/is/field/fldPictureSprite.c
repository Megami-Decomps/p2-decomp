#include "common.h"
#include "field/fldPictureSprite.h"

INCLUDE_ASM(fldDrawPictureSprite);

void j_fldDrawPictureSprite(sysFlushWork_t *unkWork89B43D8, u32 a2, s32 a3, s32 a4)
{
    fldDrawPictureSprite(unkWork89B43D8, a2, a3, a4);
}

void fldDrawPictureSpriteArgM1(sysFlushWork_t *unkWork89B43D8, u32 a2, s32 a3)
{
    fldDrawPictureSprite(unkWork89B43D8, a2, a3, -1);
}

INCLUDE_ASM(fldDrawPictureSpriteDefault);

void fldDrawPictureSpriteArg0ArgM1(sysFlushWork_t *a1, u32 a2)
{
    fldDrawPictureSprite(a1, a2, 0, -1);
}
