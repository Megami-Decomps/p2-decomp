#include "common.h"
#include "debug/dbgMenu.h"
#include "lib/sceGiq/sceGiq.h"
#include "system/sysBoot.h"
#include "system/sysMain.h"

INCLUDE_ASM(btlCmdMenuTopSlideUpdate);
INCLUDE_ASM(btlCmdMenuTopSlideUpdateProc);
INCLUDE_ASM(btlFusionCondSlideUpdateProc);
INCLUDE_ASM(btlFusionCondSlideUpdate);
INCLUDE_ASM(btlCmdMenuFusionSlideUpdate);
INCLUDE_ASM(btlCmdMenuFusionWaitOpen);
INCLUDE_ASM(btlCmdMenuOrderWaitOpen);
INCLUDE_ASM(btlCmdMenuFormationWaitOpen);
INCLUDE_ASM(comCmdDIALOGUEProc);
INCLUDE_ASM(dbgGetMenuShowFlagProc);

s32 dbgGetMenuShowFlag(void)
{
    return dbgMenuShowFlag;
}

INCLUDE_ASM(fileLoadPackRetry);

s32 btlLoadPictureFile(u32 *a1, s32 index, s32 a3)
{
    return drawLoadPictureFile(a1, index, a3);
}

void drawGetPictureSize(s32 *w, s32 *h, s32 index)
{
    sceGiqImage_t *image;

    image = sceGiqPictureGetImage(drawGetPictureEntry(index));
    *w = sceGiqImageGetWidth(image, 0);
    *h = sceGiqImageGetHeight(image, 0);
}

INCLUDE_ASM(dbgDrawStr);
INCLUDE_ASM(dbgGetDungeonEntry);
INCLUDE_ASM(dbgCharViewLoadEntry);
INCLUDE_ASM(dbgMenuUpdateLoad);
INCLUDE_ASM(dbgEditorUpdateDraw);
INCLUDE_ASM(dbgEditorUpdate);
INCLUDE_ASM(dbgLoadMenuPicture);
INCLUDE_ASM(dbgMenuInit);
INCLUDE_ASM(drawLoadPictureFileRetry);
INCLUDE_ASM(dbgBgmVoiceUpdate);
INCLUDE_ASM(dbgCharViewUpdate);
INCLUDE_ASM(dbgDungeonViewUpdate);
INCLUDE_ASM(dbgEventBgUpdate);
INCLUDE_ASM(dbgMmpUpdate);
INCLUDE_ASM(dbgMenuUpdate);
INCLUDE_ASM(dbgBattleMenuDraw);
INCLUDE_ASM(dbgTimLoadFileDraw);
INCLUDE_ASM(dbgTimLoadFileDrawB);
INCLUDE_ASM(dbgTimLoadFile);
INCLUDE_ASM(dbgTimUpdate);
INCLUDE_ASM(dbgTimDrawSpriteDraw);
INCLUDE_ASM(dbgTimDrawSprite);
INCLUDE_ASM(dbgTimDrawSpriteDrawB);
INCLUDE_ASM(dbgTimInit);
INCLUDE_ASM(dbgTimDraw);
INCLUDE_ASM(sndStopStreamDraw);
INCLUDE_ASM(sndStopStreamProc);
INCLUDE_ASM(sndStopStreamCalc);

void sndStopStream(s32 ch)
{
    sndStreamStop(ch);
}

void sndStopStreamFade(s32 ch)
{
    sndStreamStopFade(ch);
}

s32 btlStreamCheckActive(s32 ch)
{
    return sndStreamCheckActive(ch);
}
