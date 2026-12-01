#include "common.h"
#include "field/fldPictureSprite.h"

INCLUDE_ASM(fldDrawPictureSprite);

void j_fldDrawPictureSprite(fldDrawPictureSpriteWork_t *unkWork89B43D8, u32 a2, s32 a3, s32 a4)
{
    fldDrawPictureSprite(unkWork89B43D8, a2, a3, a4);
}

void fldDrawPictureSpriteArgM1(fldDrawPictureSpriteWork_t *unkWork89B43D8, u32 a2, s32 a3)
{
    fldDrawPictureSprite(unkWork89B43D8, a2, a3, -1);
}

INCLUDE_ASM(func_089B4998);
INCLUDE_ASM(fldDrawPictureSpriteArg0ArgM1);
